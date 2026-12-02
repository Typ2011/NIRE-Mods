class NIRE_TeleportPlayers
{
	static SCR_AIGroup GetGroup(int playerID)
	{
		SCR_GroupsManagerComponent groups = SCR_GroupsManagerComponent.GetInstance();
		if (!groups)
			return null;
		return groups.GetPlayerGroup(playerID);
	}

	static SCR_ChimeraCharacter GetCharacter(int playerID)
	{
		return SCR_ChimeraCharacter.Cast(SCR_PossessingManagerComponent.GetPlayerMainEntity(playerID));
	}

	static string GetValidationError(int sourceID, int targetID, bool factionScope = false)
	{
		if (sourceID <= 0 || targetID <= 0 || sourceID == targetID)
			return "#NIREAGM-OtherMember";
		if (!IsTargetInScope(sourceID, targetID, factionScope))
			return "#NIREAGM-TargetOutOfScope";
		SCR_ChimeraCharacter source = GetCharacter(sourceID);
		SCR_ChimeraCharacter target = GetCharacter(targetID);
		if (!source || !target || !source.GetCharacterController() || !target.GetCharacterController() || source.GetCharacterController().IsDead() || target.GetCharacterController().IsDead())
			return "#NIREAGM-AliveRequired";
		// shortcut: vehicle occupants must dismount; add individual dismount handling when needed.
		if (source.GetRootParent() != source || target.GetRootParent() != target)
			return "#NIREAGM-DismountRequired";
		return string.Empty;
	}

	static bool IsTargetInScope(int sourceID, int targetID, bool factionScope)
	{
		if (sourceID <= 0 || targetID <= 0)
			return false;
		if (factionScope)
		{
			Faction faction = SCR_FactionManager.SGetPlayerFaction(sourceID);
			return faction && faction == SCR_FactionManager.SGetPlayerFaction(targetID);
		}
		SCR_AIGroup group = GetGroup(sourceID);
		return group && group.IsPlayerInGroup(targetID);
	}

	static string GetSourceError(int sourceID)
	{
		if (sourceID <= 0)
			return "#NIREAGM-InvalidPlayer";
		SCR_ChimeraCharacter source = GetCharacter(sourceID);
		if (!source || !source.GetCharacterController() || source.GetCharacterController().IsDead())
			return "#NIREAGM-SourceAliveRequired";
		if (source.GetRootParent() != source)
			return "#NIREAGM-DismountRequired";
		return string.Empty;
	}

	static bool IsValidPosition(vector position)
	{
		// Reject NaN, infinities and coordinates outside the supported world range before terrain queries.
		for (int i = 0; i < 3; i++)
		{
			if (position[i] != position[i] || Math.AbsFloat(position[i]) > 1000000)
				return false;
		}
		return SCR_Global.IsPositionWithinTerrainBounds(position);
	}

	static string GetLeaderLabel(int playerID, SCR_AIGroup group)
	{
		if (group && group.GetLeaderID() == playerID)
			return WidgetManager.Translate("#NIREAGM-GroupLeader");
		SCR_ChimeraCharacter character = GetCharacter(playerID);
		if (!character)
			return string.Empty;
		SCR_CallsignCharacterComponent callsign = SCR_CallsignCharacterComponent.Cast(character.FindComponent(SCR_CallsignCharacterComponent));
		if (callsign)
		{
			int number, role;
			callsign.GetCharacterAndRoleCallsign(number, role);
			if (role == ERoleCallsign.SQUAD_LEADER || role == ERoleCallsign.PLAYER_GROUP_LEADER)
				return WidgetManager.Translate("#NIREAGM-TeamLeader");
		}
		if (character.HasLabel({EEditableEntityLabel.ROLE_LEADER}))
			return WidgetManager.Translate("#NIREAGM-TeamLeader");
		return string.Empty;
	}
}

[BaseContainerProps(), SCR_BaseContainerCustomTitleUIInfo("m_Info")]
class NIRE_TeleportPlayerContextAction : SCR_BaseContextAction
{
	override bool CanBeShown(SCR_EditableEntityComponent hoveredEntity, notnull set<SCR_EditableEntityComponent> selectedEntities, vector cursorWorldPosition, int flags)
	{
		return hoveredEntity && hoveredEntity.GetPlayerID() > 0 && !SCR_Enum.HasFlag(flags, EEditorContextActionFlags.LIMITED);
	}

	override bool CanBePerformed(SCR_EditableEntityComponent hoveredEntity, notnull set<SCR_EditableEntityComponent> selectedEntities, vector cursorWorldPosition, int flags)
	{
		return CanBeShown(hoveredEntity, selectedEntities, cursorWorldPosition, flags);
	}

	override void Perform(SCR_EditableEntityComponent hoveredEntity, notnull set<SCR_EditableEntityComponent> selectedEntities, vector cursorWorldPosition, int flags, int param = -1)
	{
		if (!CanBePerformed(hoveredEntity, selectedEntities, cursorWorldPosition, flags))
			return;
		NIRE_TeleportPlayerDialog.OpenForPlayer(hoveredEntity.GetPlayerID());
	}
}

modded class SCR_PlayersManagerEditorComponent
{
	void NIRE_RequestTeleport(int sourceID, int targetID, bool factionScope = false)
	{
		Rpc(NIRE_TeleportPlayerServer, sourceID, targetID, factionScope);
	}

	[RplRpc(RplChannel.Reliable, RplRcver.Server)]
	protected void NIRE_TeleportPlayerServer(int sourceID, int targetID, bool factionScope)
	{
		SCR_EditorManagerEntity editor = GetManager();
		if (!editor || !editor.IsOpened() || editor.IsLimited() || !(editor.GetModes() & EEditorMode.EDIT))
		{
			Rpc(NIRE_TeleportResultOwner, sourceID, "#NIREAGM-GMRequired");
			return;
		}
		string error = NIRE_TeleportPlayers.GetValidationError(sourceID, targetID, factionScope);
		if (!error.IsEmpty())
		{
			Rpc(NIRE_TeleportResultOwner, sourceID, error);
			return;
		}
		SCR_ChimeraCharacter target = NIRE_TeleportPlayers.GetCharacter(targetID);
		vector position;
		if (!SCR_WorldTools.FindEmptyTerrainPosition(position, target.GetOrigin(), 2) || !SCR_Global.IsPositionWithinTerrainBounds(position))
		{
			Rpc(NIRE_TeleportResultOwner, sourceID, "#NIREAGM-NoSpace");
			return;
		}
		if (!SCR_Global.TeleportPlayer(sourceID, position))
		{
			Rpc(NIRE_TeleportResultOwner, sourceID, "#NIREAGM-TeleportFailed");
			return;
		}
		Rpc(TeleportPlayerToPositionBroadcast, sourceID, position);
		Rpc(NIRE_TeleportResultOwner, sourceID, string.Empty);
	}

	void NIRE_RequestFreeTeleport(int sourceID, vector position)
	{
		Rpc(NIRE_FreeTeleportServer, sourceID, position);
	}

	[RplRpc(RplChannel.Reliable, RplRcver.Server)]
	protected void NIRE_FreeTeleportServer(int sourceID, vector position)
	{
		SCR_EditorManagerEntity editor = GetManager();
		if (!editor || !editor.IsOpened() || editor.IsLimited() || !(editor.GetModes() & EEditorMode.EDIT))
		{
			Rpc(NIRE_TeleportResultOwner, sourceID, "#NIREAGM-GMRequired");
			return;
		}
		string error = NIRE_TeleportPlayers.GetSourceError(sourceID);
		if (!error.IsEmpty())
		{
			Rpc(NIRE_TeleportResultOwner, sourceID, error);
			return;
		}
		if (!NIRE_TeleportPlayers.IsValidPosition(position))
		{
			Rpc(NIRE_TeleportResultOwner, sourceID, "#NIREAGM-InvalidPosition");
			return;
		}
		// Resolve safe terrain on the server; the client supplies only the clicked destination.
		position[1] = GetGame().GetWorld().GetSurfaceY(position[0], position[2]);
		vector safePosition;
		if (!SCR_WorldTools.FindEmptyTerrainPosition(safePosition, position, 2) || !NIRE_TeleportPlayers.IsValidPosition(safePosition))
		{
			Rpc(NIRE_TeleportResultOwner, sourceID, "#NIREAGM-NoSpaceAtTarget");
			return;
		}
		if (!SCR_Global.TeleportPlayer(sourceID, safePosition))
		{
			Rpc(NIRE_TeleportResultOwner, sourceID, "#NIREAGM-TeleportFailed");
			return;
		}
		Rpc(TeleportPlayerToPositionBroadcast, sourceID, safePosition);
		Rpc(NIRE_TeleportResultOwner, sourceID, string.Empty);
	}

	[RplRpc(RplChannel.Reliable, RplRcver.Owner)]
	protected void NIRE_TeleportResultOwner(int sourceID, string error)
	{
		NIRE_TeleportPlayerDialog dialog = NIRE_TeleportPlayerDialog.Cast(GetGame().GetMenuManager().FindMenuByPreset(ChimeraMenuPreset.NIRE_TeleportPlayer));
		if (dialog)
			dialog.OnTeleportResult(sourceID, error);
		else if (!error.IsEmpty())
			SCR_HintManagerComponent.ShowCustomHint(WidgetManager.Translate(error), WidgetManager.Translate("#NIREAGM-Teleport"), 5);
	}
}
