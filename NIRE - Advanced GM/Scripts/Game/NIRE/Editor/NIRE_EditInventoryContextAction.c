[BaseContainerProps(), SCR_BaseContainerCustomTitleUIInfo("m_Info")]
class NIRE_EditInventoryContextAction : SCR_BaseContextAction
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
		if (CanBePerformed(hoveredEntity, selectedEntities, cursorWorldPosition, flags))
			NIRE_PlayerInventoryMenu.OpenForPlayer(hoveredEntity.GetPlayerID());
	}
}
