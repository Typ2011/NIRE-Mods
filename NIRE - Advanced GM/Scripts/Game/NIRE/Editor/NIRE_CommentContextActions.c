[BaseContainerProps(), SCR_BaseContainerCustomTitleUIInfo("m_Info")]
class NIRE_CreateCommentContextAction : SCR_BaseContextAction
{
	override bool CanBeShown(SCR_EditableEntityComponent hoveredEntity, notnull set<SCR_EditableEntityComponent> selectedEntities, vector cursorWorldPosition, int flags)
	{
		return NIRE_WorldComments.CanManage(SCR_EditorManagerEntity.GetInstance());
	}

	override bool CanBePerformed(SCR_EditableEntityComponent hoveredEntity, notnull set<SCR_EditableEntityComponent> selectedEntities, vector cursorWorldPosition, int flags)
	{
		return CanBeShown(hoveredEntity, selectedEntities, cursorWorldPosition, flags) && NIRE_TeleportPlayers.IsValidPosition(cursorWorldPosition);
	}

	override void Perform(SCR_EditableEntityComponent hoveredEntity, notnull set<SCR_EditableEntityComponent> selectedEntities, vector cursorWorldPosition, int flags, int param = -1)
	{
		if (CanBePerformed(hoveredEntity, selectedEntities, cursorWorldPosition, flags))
			NIRE_CommentsDialog.Open(true, cursorWorldPosition);
	}
}

[BaseContainerProps(), SCR_BaseContainerCustomTitleUIInfo("m_Info")]
class NIRE_CommentListContextAction : SCR_BaseContextAction
{
	override bool CanBeShown(SCR_EditableEntityComponent hoveredEntity, notnull set<SCR_EditableEntityComponent> selectedEntities, vector cursorWorldPosition, int flags)
	{
		return NIRE_WorldComments.CanManage(SCR_EditorManagerEntity.GetInstance());
	}

	override bool CanBePerformed(SCR_EditableEntityComponent hoveredEntity, notnull set<SCR_EditableEntityComponent> selectedEntities, vector cursorWorldPosition, int flags)
	{
		return CanBeShown(hoveredEntity, selectedEntities, cursorWorldPosition, flags);
	}

	override void Perform(SCR_EditableEntityComponent hoveredEntity, notnull set<SCR_EditableEntityComponent> selectedEntities, vector cursorWorldPosition, int flags, int param = -1)
	{
		if (CanBePerformed(hoveredEntity, selectedEntities, cursorWorldPosition, flags))
			NIRE_CommentsDialog.Open();
	}
}
