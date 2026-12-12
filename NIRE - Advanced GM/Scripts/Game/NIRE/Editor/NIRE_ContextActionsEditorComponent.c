modded class SCR_ContextActionsEditorComponentClass
{
	// Test switch: adds 30 do-nothing actions to check the multi-column context menu. Set to false for release.
	protected static const bool NIRE_SHOW_MOCK_ACTIONS = false;

	protected ref SCR_EditorActionList m_NIREPlayerActions;
	protected ref SCR_EditorActionList m_NIREMockActions;

	override int GetActions(out notnull array<SCR_BaseEditorAction> outActions)
	{
		// Constructors can run before Vanilla sorts its list; append on the first actual read.
		if (!m_NIREPlayerActions)
		{
			m_NIREPlayerActions = NIRELoadActions("{B7D10E0000000202}Configs/NIRE/PlayerContextActions.conf");
			if (!m_NIREPlayerActions)
				return super.GetActions(outActions);
			NIREAppendActions(m_NIREPlayerActions);

			if (NIRE_SHOW_MOCK_ACTIONS)
			{
				m_NIREMockActions = NIRELoadActions("{B7D10E0000000A00}Configs/NIRE/MockContextActions.conf");
				NIREAppendActions(m_NIREMockActions);
			}
		}
		return super.GetActions(outActions);
	}

	protected SCR_EditorActionList NIRELoadActions(ResourceName path)
	{
		Resource resource = BaseContainerTools.LoadContainer(path);
		if (!resource || !resource.IsValid())
			return null;
		return SCR_EditorActionList.Cast(BaseContainerTools.CreateInstanceFromContainer(resource.GetResource().ToBaseContainer()));
	}

	protected void NIREAppendActions(SCR_EditorActionList list)
	{
		if (!list)
			return;
		foreach (SCR_BaseEditorAction action : list.m_Actions)
		{
			// Mock actions share one type, so compare by instance type only for non-mock actions.
			bool alreadyAdded = false;
			if (!NIRE_MockContextAction.Cast(action))
			{
				foreach (SCR_BaseEditorAction existing : m_ActionsSorted)
				{
					if (existing.Type() == action.Type())
					{
						alreadyAdded = true;
						break;
					}
				}
			}
			if (!alreadyAdded)
				m_ActionsSorted.Insert(action);
		}
	}
}
