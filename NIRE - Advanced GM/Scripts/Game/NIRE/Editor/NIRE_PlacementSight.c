enum NIRE_EPlacementSightResult
{
	OK,
	UNAVAILABLE,
	ACCESS_DENIED,
	INVALID_POSITION
}

class NIRE_PlacementSight
{
	static bool CanCheck(SCR_EditorManagerEntity editor)
	{
		return editor && editor.IsOpened() && !editor.IsLimited() && (editor.GetModes() & EEditorMode.EDIT);
	}

	static bool IsFinitePosition(vector position)
	{
		for (int axis = 0; axis < 3; axis++)
		{
			if (position[axis] != position[axis] || Math.AbsFloat(position[axis]) > 1000000)
				return false;
		}
		return true;
	}

	static bool IsValidSamples(array<vector> points)
	{
		if (!points || points.IsEmpty() || points.Count() > 6)
			return false;
		foreach (vector point : points)
		{
			if (!IsFinitePosition(point) || vector.DistanceSq(point, points[0]) > 1000000)
				return false;
		}
		return true;
	}

	static vector ToWorld(vector matrix[4], vector local)
	{
		return matrix[3] + matrix[0] * local[0] + matrix[1] * local[1] + matrix[2] * local[2];
	}

	static void BuildSamples(vector matrix[4], vector minimum, vector maximum, out array<vector> points)
	{
		points.Clear();
		vector center = (minimum + maximum) * 0.5;
		// Flat props still need a point above the ground instead of a ray terminating inside terrain.
		center[1] = Math.Max(center[1], minimum[1] + 0.1);
		points.Insert(ToWorld(matrix, center));
		vector point = center;
		point[1] = Math.Max(maximum[1], minimum[1] + 0.2);
		points.Insert(ToWorld(matrix, point));
		point = center;
		point[0] = minimum[0];
		points.Insert(ToWorld(matrix, point));
		point[0] = maximum[0];
		points.Insert(ToWorld(matrix, point));
		point = center;
		point[2] = minimum[2];
		points.Insert(ToWorld(matrix, point));
		point[2] = maximum[2];
		points.Insert(ToWorld(matrix, point));
	}

	static bool SameSamples(array<vector> left, array<vector> right)
	{
		if (!left || !right || left.Count() != right.Count())
			return false;
		for (int i = 0; i < left.Count(); i++)
		{
			if (vector.DistanceSq(left[i], right[i]) > 0.0625)
				return false;
		}
		return true;
	}

	static void ExcludeCharacter(IEntity entity, array<IEntity> excluded)
	{
		if (!entity)
			return;
		excluded.Insert(entity);
		IEntity child = entity.GetChildren();
		while (child)
		{
			ExcludeCharacter(child, excluded);
			child = child.GetSibling();
		}
	}

	static bool HasLineOfSight(BaseWorld world, vector eye, vector target, array<IEntity> excluded)
	{
		if (!world || !IsFinitePosition(eye) || !IsFinitePosition(target))
			return false;
		if (vector.DistanceSq(eye, target) < 0.01)
			return true;
		ref TraceParam trace = new TraceParam();
		trace.Start = eye;
		trace.End = target;
		// Same blocking geometry used by the installed native AI visibility trace.
		trace.TargetLayers = EPhysicsLayerDefs.FireGeometry;
		trace.Flags = TraceFlags.ENTS | TraceFlags.WORLD | TraceFlags.ANY_CONTACT;
		trace.ExcludeArray = excluded;
		return world.TraceMove(trace, null) >= 1;
	}

	static void FindObservers(array<vector> points, out array<int> visiblePlayers, out int unknownPlayers)
	{
		visiblePlayers.Clear();
		unknownPlayers = 0;
		ref array<int> players = new array<int>();
		GetGame().GetPlayerManager().GetPlayers(players);
		BaseWorld world = GetGame().GetWorld();
		foreach (int playerID : players)
		{
			ChimeraCharacter character = ChimeraCharacter.Cast(GetGame().GetPlayerManager().GetPlayerControlledEntity(playerID));
			if (!character || !character.GetCharacterController() || character.GetCharacterController().IsDead())
			{
				unknownPlayers++;
				continue;
			}
			ref array<IEntity> excluded = new array<IEntity>();
			ExcludeCharacter(character, excluded);
			vector eye = character.EyePosition();
			foreach (vector point : points)
			{
				if (!HasLineOfSight(world, eye, point, excluded))
					continue;
				visiblePlayers.Insert(playerID);
				break;
			}
		}
	}
}

class NIRE_PlacementSightIndicator
{
	protected static int s_iSequence;
	protected Widget m_Root;
	protected TextWidget m_Status;
	protected TextWidget m_Players;
	protected int m_iSequence;
	protected int m_iLastSend;
	protected int m_iLastReply;
	protected bool m_bPending;
	protected bool m_bHasReply;
	protected ref array<vector> m_Query = new array<vector>();

	static vector GetHintPosition(vector cursor, float screenWidth, float screenHeight)
	{
		float x = cursor[0] + 20;
		float y = cursor[1] + 20;
		if (x + 620 > screenWidth)
			x = cursor[0] - 640;
		if (y + 84 > screenHeight)
			y = cursor[1] - 104;
		return Vector(Math.Clamp(x, 0, Math.Max(0, screenWidth - 620)), Math.Clamp(y, 0, Math.Max(0, screenHeight - 84)), 0);
	}

	void Update(SCR_BasePreviewEntity preview, SCR_PlayersManagerEditorComponent players)
	{
		if (!preview || !players)
		{
			Hide();
			return;
		}
		SCR_MenuEditorComponent menu = SCR_MenuEditorComponent.Cast(SCR_BaseEditorComponent.GetInstance(SCR_MenuEditorComponent));
		if (!menu || !menu.GetMenu() || !menu.GetMenuComponent() || !menu.GetMenuComponent().GetHideableWidget())
			return;
		if (!m_Root)
		{
			m_Root = GetGame().GetWorkspace().CreateWidgets("{B7D10E0000000501}UI/layouts/NIRE_PlacementSight.layout", menu.GetMenuComponent().GetHideableWidget());
			if (!m_Root)
				return;
			m_Status = TextWidget.Cast(m_Root.FindAnyWidget("SightStatus"));
			m_Players = TextWidget.Cast(m_Root.FindAnyWidget("SightPlayers"));
		}
		SCR_CursorEditorUIComponent cursor = SCR_CursorEditorUIComponent.Cast(menu.GetMenu().GetRootComponent().FindComponent(SCR_CursorEditorUIComponent));
		if (cursor)
		{
			WorkspaceWidget workspace = GetGame().GetWorkspace();
			vector position = GetHintPosition(cursor.GetCursorPos(), workspace.DPIUnscale(workspace.GetWidth()), workspace.DPIUnscale(workspace.GetHeight()));
			FrameSlot.SetPos(m_Root, position[0], position[1]);
		}
		vector matrix[4];
		preview.GetWorldTransform(matrix);
		vector minimum, maximum;
		preview.GetPreviewBounds(minimum, maximum);
		ref array<vector> points = new array<vector>();
		NIRE_PlacementSight.BuildSamples(matrix, minimum, maximum, points);
		int now = System.GetTickCount();
		bool moved = !NIRE_PlacementSight.SameSamples(points, m_Query);
		if (moved || !m_bHasReply || now - m_iLastReply > 1500)
		{
			m_Status.SetText(WidgetManager.Translate("#NIREAGM-SightChecking"));
			m_Status.SetColorInt(0xFFCCCCCC);
			m_Players.SetText(WidgetManager.Translate("#NIREAGM-SightClearEnough"));
		}
		// Only one pending query; never treat a missing or stale answer as a concealed position.
		if (now - m_iLastSend < 500 || (m_bPending && now - m_iLastSend < 1500))
			return;
		s_iSequence++;
		m_iSequence = s_iSequence;
		m_iLastSend = now;
		m_bPending = true;
		m_Query.Copy(points);
		players.NIRE_RequestPlacementSight(m_iSequence, points);
	}

	void OnResult(int sequence, array<int> visiblePlayers, int unknownPlayers, NIRE_EPlacementSightResult result, SCR_BasePreviewEntity preview)
	{
		if (!m_Root || sequence != m_iSequence)
			return;
		m_bPending = false;
		vector matrix[4];
		preview.GetWorldTransform(matrix);
		vector minimum, maximum;
		preview.GetPreviewBounds(minimum, maximum);
		ref array<vector> current = new array<vector>();
		NIRE_PlacementSight.BuildSamples(matrix, minimum, maximum, current);
		if (!NIRE_PlacementSight.SameSamples(current, m_Query))
		{
			m_bHasReply = false;
			return;
		}
		m_iLastReply = System.GetTickCount();
		m_bHasReply = true;
		if (result != NIRE_EPlacementSightResult.OK)
		{
			m_Status.SetText(WidgetManager.Translate("#NIREAGM-SightUnavailable"));
			m_Status.SetColorInt(0xFFCCCCCC);
			m_Players.SetText(WidgetManager.Translate("#NIREAGM-SightNoResult"));
			return;
		}
		if (!visiblePlayers || visiblePlayers.IsEmpty())
		{
			if (unknownPlayers > 0)
			{
				m_Status.SetText(WidgetManager.Translate("#NIREAGM-SightIncomplete"));
				m_Status.SetColorInt(0xFFCCCCCC);
				m_Players.SetText(WidgetManager.Translate("#NIREAGM-SightUnknownPlayers", unknownPlayers.ToString()));
				return;
			}
			m_Status.SetText(WidgetManager.Translate("#NIREAGM-SightNone"));
			m_Status.SetColorInt(0xFF9FD29A);
			m_Players.SetText(WidgetManager.Translate("#NIREAGM-SightPreviewOnly"));
			return;
		}
		m_Status.SetText(WidgetManager.Translate("#NIREAGM-SightVisible", visiblePlayers.Count().ToString()));
		m_Status.SetColorInt(0xFFFFAC54);
		string names;
		for (int i = 0; i < visiblePlayers.Count() && i < 3; i++)
		{
			if (i > 0)
				names += ", ";
			names += GetGame().GetPlayerManager().GetPlayerName(visiblePlayers[i]);
		}
		if (visiblePlayers.Count() > 3)
			names += WidgetManager.Translate("#NIREAGM-SightMoreSuffix", (visiblePlayers.Count() - 3).ToString());
		if (unknownPlayers > 0)
			names += WidgetManager.Translate("#NIREAGM-SightUnknownSuffix", unknownPlayers.ToString());
		m_Players.SetText(names);
	}

	void Hide()
	{
		if (m_Root)
			m_Root.RemoveFromHierarchy();
		m_Root = null;
		m_Status = null;
		m_Players = null;
		m_bPending = false;
		m_bHasReply = false;
		m_Query.Clear();
	}

	void ~NIRE_PlacementSightIndicator()
	{
		Hide();
	}
}

modded class SCR_PreviewEntityEditorComponent
{
	protected static const string NIRE_PLACEMENT_SIGHT_ACTION = "NIRE_TogglePlacementSight";
	protected ref NIRE_PlacementSightIndicator m_NIREPlacementSight;
	protected bool m_bNIREPlacementSightDisabled = true;

	override void EOnEditorActivate()
	{
		super.EOnEditorActivate();
		InputManager input = GetGame().GetInputManager();
		if (input)
			input.AddActionListener(NIRE_PLACEMENT_SIGHT_ACTION, EActionTrigger.DOWN, NIRE_TogglePlacementSight);
	}

	protected void NIRE_TogglePlacementSight()
	{
		if (!NIRE_PlacementSight.CanCheck(GetManager()))
			return;

		m_bNIREPlacementSightDisabled = !m_bNIREPlacementSightDisabled;
		if (m_bNIREPlacementSightDisabled)
			NIRE_ClearPlacementSight();

		string state = WidgetManager.Translate("#NIREAGM-SightOn");
		if (m_bNIREPlacementSightDisabled)
			state = WidgetManager.Translate("#NIREAGM-SightOff");
		SCR_HintManagerComponent.ShowCustomHint(state, WidgetManager.Translate("#NIREAGM-Placement"), 3);
	}

	override void EOnFrame(IEntity owner, float timeSlice)
	{
		super.EOnFrame(owner, timeSlice);
		if (m_bNIREPlacementSightDisabled || !NIRE_PlacementSight.CanCheck(GetManager()) || GetPreviewPrefab().IsEmpty() || !GetPreviewEntity())
		{
			NIRE_ClearPlacementSight();
			return;
		}
		SCR_PlayersManagerEditorComponent players = SCR_PlayersManagerEditorComponent.Cast(SCR_BaseEditorComponent.GetInstance(SCR_PlayersManagerEditorComponent));
		if (!players)
			return;
		if (!m_NIREPlacementSight)
			m_NIREPlacementSight = new NIRE_PlacementSightIndicator();
		m_NIREPlacementSight.Update(GetPreviewEntity(), players);
	}

	void NIRE_ReceivePlacementSight(int sequence, array<int> visiblePlayers, int unknownPlayers, NIRE_EPlacementSightResult result)
	{
		if (m_NIREPlacementSight && NIRE_PlacementSight.CanCheck(GetManager()) && GetPreviewEntity() && !GetPreviewPrefab().IsEmpty())
			m_NIREPlacementSight.OnResult(sequence, visiblePlayers, unknownPlayers, result, GetPreviewEntity());
	}

	protected void NIRE_ClearPlacementSight()
	{
		if (m_NIREPlacementSight)
			m_NIREPlacementSight.Hide();
		m_NIREPlacementSight = null;
	}

	protected override void EOnEditorDeactivate()
	{
		NIRE_StopPlacementSight();
		super.EOnEditorDeactivate();
	}

	override void OnDelete(IEntity owner)
	{
		NIRE_StopPlacementSight();
		super.OnDelete(owner);
	}

	protected void NIRE_StopPlacementSight()
	{
		InputManager input = GetGame().GetInputManager();
		if (input)
			input.RemoveActionListener(NIRE_PLACEMENT_SIGHT_ACTION, EActionTrigger.DOWN, NIRE_TogglePlacementSight);
		NIRE_ClearPlacementSight();
	}
}

modded class SCR_PlayersManagerEditorComponent
{
	protected int m_NIRELastSightQuery;

	void NIRE_RequestPlacementSight(int sequence, array<vector> points)
	{
		Rpc(NIRE_PlacementSightServer, sequence, points);
	}

	[RplRpc(RplChannel.Reliable, RplRcver.Server)]
	protected void NIRE_PlacementSightServer(int sequence, array<vector> points)
	{
		ref array<int> visible = new array<int>();
		if (!NIRE_PlacementSight.CanCheck(GetManager()))
		{
			Rpc(NIRE_PlacementSightOwner, sequence, visible, 0, NIRE_EPlacementSightResult.ACCESS_DENIED);
			return;
		}
		if (!NIRE_PlacementSight.IsValidSamples(points) || !SCR_Global.IsPositionWithinTerrainBounds(points[0]))
		{
			Rpc(NIRE_PlacementSightOwner, sequence, visible, 0, NIRE_EPlacementSightResult.INVALID_POSITION);
			return;
		}
		int now = System.GetTickCount();
		if (now - m_NIRELastSightQuery < 400)
			return;
		m_NIRELastSightQuery = now;
		if (!GetGame().GetWorld() || !GetGame().GetPlayerManager())
		{
			Rpc(NIRE_PlacementSightOwner, sequence, visible, 0, NIRE_EPlacementSightResult.UNAVAILABLE);
			return;
		}
		int unknownPlayers;
		NIRE_PlacementSight.FindObservers(points, visible, unknownPlayers);
		Rpc(NIRE_PlacementSightOwner, sequence, visible, unknownPlayers, NIRE_EPlacementSightResult.OK);
	}

	[RplRpc(RplChannel.Reliable, RplRcver.Owner)]
	protected void NIRE_PlacementSightOwner(int sequence, array<int> visiblePlayers, int unknownPlayers, NIRE_EPlacementSightResult result)
	{
		SCR_PreviewEntityEditorComponent preview = SCR_PreviewEntityEditorComponent.Cast(SCR_BaseEditorComponent.GetInstance(SCR_PreviewEntityEditorComponent));
		if (preview)
			preview.NIRE_ReceivePlacementSight(sequence, visiblePlayers, unknownPlayers, result);
	}
}
