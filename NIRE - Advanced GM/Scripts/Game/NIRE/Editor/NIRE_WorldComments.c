[ComponentEditorProps(category: "GameScripted/NIRE", description: "Shared Game Master comment")]
class NIRE_WorldCommentComponentClass : SCR_EditableCommentComponentClass
{
}

class NIRE_WorldComments
{
	static const int MAX_COMMENTS = 128;
	static const int MAX_TEXT = 240;

	static bool CanManage(SCR_EditorManagerEntity editor)
	{
		return editor && editor.IsOpened() && ((!editor.IsLimited() && (editor.GetModes() & EEditorMode.EDIT)) || SCR_Global.IsAdmin(editor.GetPlayerID()));
	}

	static bool IsValidText(string text, int priority)
	{
		text.TrimInPlace();
		return !text.IsEmpty() && text.Length() <= MAX_TEXT && priority >= 0 && priority <= 2
			&& !text.Contains("<") && !text.Contains(">") && !text.StartsWith("#")
			&& !text.Contains("\n") && !text.Contains("\r") && !text.Contains("\t");
	}

	static string PriorityName(int priority)
	{
		switch (priority)
		{
			case 0: return WidgetManager.Translate("#NIREAGM-PriorityLow");
			case 2: return WidgetManager.Translate("#NIREAGM-PriorityHigh");
		}
		return WidgetManager.Translate("#NIREAGM-PriorityMedium");
	}

	static Color PriorityColor(int priority)
	{
		switch (priority)
		{
			case 0: return Color.FromSRGBA(255, 165, 0, 255);
			case 2: return Color.FromSRGBA(239, 68, 68, 255);
		}
		return Color.FromSRGBA(230, 92, 0, 255);
	}

	static string Location(vector position)
	{
		return WidgetManager.Translate("#NIREAGM-CommentPosition", string.Format("%1", Math.Round(position[0])), string.Format("%1", Math.Round(position[2])), string.Format("%1", Math.Round(position[1])));
	}
}

class NIRE_WorldCommentComponent : SCR_EditableCommentComponent
{
	protected static ref set<NIRE_WorldCommentComponent> s_Comments = new set<NIRE_WorldCommentComponent>();
	protected static int s_iRevision;

	[RplProp(onRplName: "NIRE_OnDataChanged")]
	protected string m_sText;

	[RplProp(onRplName: "NIRE_OnDataChanged")]
	protected string m_sCreator;

	[RplProp(onRplName: "NIRE_OnDataChanged")]
	protected int m_iPriority;

	protected ref ScriptInvoker m_NIREOnReset = new ScriptInvoker();

	static void GetComments(out notnull array<NIRE_WorldCommentComponent> comments)
	{
		comments.Clear();
		foreach (NIRE_WorldCommentComponent comment : s_Comments)
		{
			if (comment && comment.GetOwner())
				comments.Insert(comment);
		}
	}

	static int GetRevision()
	{
		return s_iRevision;
	}

	static int GetCount()
	{
		return s_Comments.Count();
	}

	string GetComment()
	{
		return m_sText;
	}

	string GetCreator()
	{
		return m_sCreator;
	}

	int GetPriority()
	{
		return m_iPriority;
	}

	override string GetDisplayName()
	{
		return m_sText;
	}

	override void ApplyTo(TextWidget textWidget)
	{
		super.ApplyTo(textWidget);
		textWidget.SetColor(NIRE_WorldComments.PriorityColor(m_iPriority));
	}

	override void ApplyTo(ImageWidget iconWidget)
	{
		super.ApplyTo(iconWidget);
		iconWidget.SetColor(NIRE_WorldComments.PriorityColor(m_iPriority));
	}

	override Color GetColor()
	{
		return NIRE_WorldComments.PriorityColor(m_iPriority);
	}

	override ScriptInvoker GetOnUIReset()
	{
		return m_NIREOnReset;
	}

	void InitializeComment(string text, string creator, int priority)
	{
		if (!IsServer())
			return;
		m_sText = text;
		m_sCreator = creator;
		m_iPriority = priority;
		Replication.BumpMe();
		NIRE_OnDataChanged();
	}

	protected void NIRE_OnDataChanged()
	{
		s_iRevision++;
		m_NIREOnReset.Invoke();
		Refresh();
	}

	override void OnPostInit(IEntity owner)
	{
		super.OnPostInit(owner);
		if (SCR_Global.IsEditMode(owner))
			return;
		s_Comments.Insert(this);
		s_iRevision++;
	}

	override void OnDelete(IEntity owner)
	{
		s_Comments.RemoveItem(this);
		s_iRevision++;
		super.OnDelete(owner);
	}
}

// Keep the native comment presentation inside authorized editor modes.
modded class SCR_CommentEditableEntityUIComponent
{
	override void OnInit(SCR_EditableEntityComponent entity, SCR_UIInfo info, SCR_EditableEntityBaseSlotUIComponent slot)
	{
		if (NIRE_WorldCommentComponent.Cast(entity) && !NIRE_WorldComments.CanManage(SCR_EditorManagerEntity.GetInstance()))
		{
			GetWidget().SetVisible(false);
			return;
		}
		super.OnInit(entity, info, slot);
	}

	override void OnRefresh(SCR_EditableEntityBaseSlotUIComponent slot)
	{
		super.OnRefresh(slot);
		if (NIRE_WorldCommentComponent.Cast(GetEntity()) && !NIRE_WorldComments.CanManage(SCR_EditorManagerEntity.GetInstance()))
			GetWidget().SetVisible(false);
	}
}

modded class SCR_PlayersManagerEditorComponent
{
	protected int m_NIRELastCommentChange;

	void NIRE_CreateComment(vector position, string text, int priority)
	{
		Rpc(NIRE_CreateCommentServer, position, text, priority);
	}

	void NIRE_UpdateComment(RplId id, string text, int priority)
	{
		Rpc(NIRE_UpdateCommentServer, id, text, priority);
	}

	void NIRE_DeleteComment(RplId id)
	{
		Rpc(NIRE_DeleteCommentServer, id);
	}

	protected bool NIRE_CanChangeComments()
	{
		if (!NIRE_WorldComments.CanManage(GetManager()))
			return false;
		int now = System.GetTickCount();
		if (m_NIRELastCommentChange != 0 && now - m_NIRELastCommentChange < 300)
			return false;
		m_NIRELastCommentChange = now;
		return true;
	}

	[RplRpc(RplChannel.Reliable, RplRcver.Server)]
	protected void NIRE_CreateCommentServer(vector position, string text, int priority)
	{
		text.TrimInPlace();
		if (!NIRE_CanChangeComments())
		{
			Rpc(NIRE_CommentResultOwner, "#NIREAGM-CommentNoPermission");
			return;
		}
		if (!NIRE_WorldComments.IsValidText(text, priority) || !NIRE_TeleportPlayers.IsValidPosition(position))
		{
			Rpc(NIRE_CommentResultOwner, "#NIREAGM-CommentInvalid");
			return;
		}
		if (NIRE_WorldCommentComponent.GetCount() >= NIRE_WorldComments.MAX_COMMENTS)
		{
			Rpc(NIRE_CommentResultOwner, "#NIREAGM-CommentLimit");
			return;
		}
		Resource prefab = Resource.Load("{B7D10E0000000600}Prefabs/NIRE/WorldComment.et");
		if (!prefab || !prefab.IsValid())
		{
			Rpc(NIRE_CommentResultOwner, "#NIREAGM-CommentPrefabMissing");
			return;
		}
		EntitySpawnParams spawn = new EntitySpawnParams();
		spawn.TransformMode = ETransformMode.WORLD;
		spawn.Transform[3] = position;
		IEntity entity = GetGame().SpawnEntityPrefab(prefab, GetGame().GetWorld(), spawn);
		NIRE_WorldCommentComponent comment;
		if (entity)
			comment = NIRE_WorldCommentComponent.Cast(entity.FindComponent(NIRE_WorldCommentComponent));
		if (!comment)
		{
			if (entity)
				RplComponent.DeleteRplEntity(entity, false);
			Rpc(NIRE_CommentResultOwner, "#NIREAGM-CommentCreateFailed");
			return;
		}
		string creator = GetGame().GetPlayerManager().GetPlayerName(GetManager().GetPlayerID());
		creator.Replace("<", "(");
		creator.Replace(">", ")");
		comment.InitializeComment(text, creator, priority);
		Rpc(NIRE_CommentResultOwner, string.Empty);
	}

	[RplRpc(RplChannel.Reliable, RplRcver.Server)]
	protected void NIRE_UpdateCommentServer(RplId id, string text, int priority)
	{
		text.TrimInPlace();
		if (!NIRE_CanChangeComments())
		{
			Rpc(NIRE_CommentResultOwner, "#NIREAGM-CommentNoPermission");
			return;
		}
		if (!NIRE_WorldComments.IsValidText(text, priority))
		{
			Rpc(NIRE_CommentResultOwner, "#NIREAGM-CommentInvalidPriority");
			return;
		}
		NIRE_WorldCommentComponent comment = NIRE_WorldCommentComponent.Cast(Replication.FindItem(id));
		if (!comment || comment.HasEntityFlag(EEditableEntityFlag.NON_INTERACTIVE))
		{
			Rpc(NIRE_CommentResultOwner, "#NIREAGM-CommentDeletedOrProtected");
			return;
		}
		comment.InitializeComment(text, comment.GetCreator(), priority);
		Rpc(NIRE_CommentResultOwner, string.Empty);
	}

	[RplRpc(RplChannel.Reliable, RplRcver.Server)]
	protected void NIRE_DeleteCommentServer(RplId id)
	{
		if (!NIRE_CanChangeComments())
		{
			Rpc(NIRE_CommentResultOwner, "#NIREAGM-CommentNoPermission");
			return;
		}
		NIRE_WorldCommentComponent comment = NIRE_WorldCommentComponent.Cast(Replication.FindItem(id));
		if (!comment || comment.HasEntityFlag(EEditableEntityFlag.NON_INTERACTIVE) || !comment.Delete(true, false))
		{
			Rpc(NIRE_CommentResultOwner, "#NIREAGM-CommentAlreadyDeleted");
			return;
		}
		Rpc(NIRE_CommentResultOwner, string.Empty);
	}

	[RplRpc(RplChannel.Reliable, RplRcver.Owner)]
	protected void NIRE_CommentResultOwner(string error)
	{
		NIRE_CommentsDialog dialog = NIRE_CommentsDialog.Cast(GetGame().GetMenuManager().FindMenuByPreset(ChimeraMenuPreset.NIRE_Comments));
		if (dialog)
			dialog.OnResult(error);
		else if (!error.IsEmpty())
			SCR_HintManagerComponent.ShowCustomHint(WidgetManager.Translate(error), WidgetManager.Translate("#NIREAGM-Comments"), 5);
	}
}

// Preserve the native double-click movement guard and all actions for other entities.
[InheritedAttribute()]
modded class SCR_OpenAttributeWindowContextAction
{
	override void Perform(SCR_EditableEntityComponent hoveredEntity, notnull set<SCR_EditableEntityComponent> selectedEntities, vector cursorWorldPosition, int flags, int param = -1)
	{
		NIRE_WorldCommentComponent comment = NIRE_WorldCommentComponent.Cast(hoveredEntity);
		if (!comment)
		{
			super.Perform(hoveredEntity, selectedEntities, cursorWorldPosition, flags, param);
			return;
		}
		if (!DidCursorMoveDuringDoubleClick() && !comment.HasEntityFlag(EEditableEntityFlag.NON_INTERACTIVE) && NIRE_WorldComments.CanManage(SCR_EditorManagerEntity.GetInstance()))
			NIRE_CommentsDialog.OpenForEdit(comment);
	}
}
