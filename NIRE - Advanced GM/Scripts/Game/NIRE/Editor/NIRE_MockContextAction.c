// Test-only action that fills the context menu so the multi-column layout can be checked.
// Loaded from Configs/NIRE/MockContextActions.conf, see NIRE_SHOW_MOCK_ACTIONS.
[BaseContainerProps(), SCR_BaseContainerCustomTitleUIInfo("m_Info")]
class NIRE_MockContextAction : SCR_BaseContextAction
{
	override bool CanBeShown(SCR_EditableEntityComponent hoveredEntity, notnull set<SCR_EditableEntityComponent> selectedEntities, vector cursorWorldPosition, int flags)
	{
		return true;
	}

	override bool CanBePerformed(SCR_EditableEntityComponent hoveredEntity, notnull set<SCR_EditableEntityComponent> selectedEntities, vector cursorWorldPosition, int flags)
	{
		return true;
	}

	override void Perform(SCR_EditableEntityComponent hoveredEntity, notnull set<SCR_EditableEntityComponent> selectedEntities, vector cursorWorldPosition, int flags, int param = -1)
	{
		Print("NIRE mock context action: " + GetInfo().GetName(), LogLevel.NORMAL);
	}
}
