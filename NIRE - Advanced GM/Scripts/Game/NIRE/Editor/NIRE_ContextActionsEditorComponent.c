modded class SCR_ContextActionsEditorComponentClass
{
	protected ref SCR_EditorActionList m_NIREPlayerActions;

	override int GetActions(out notnull array<SCR_BaseEditorAction> outActions)
	{
		// Constructors can run before Vanilla sorts its list; append on the first actual read.
		if (!m_NIREPlayerActions)
		{
			Resource resource = BaseContainerTools.LoadContainer("{B7D10E0000000202}Configs/NIRE/PlayerContextActions.conf");
			if (!resource || !resource.IsValid())
				return super.GetActions(outActions);
			m_NIREPlayerActions = SCR_EditorActionList.Cast(BaseContainerTools.CreateInstanceFromContainer(resource.GetResource().ToBaseContainer()));
			if (m_NIREPlayerActions)
			{
				foreach (SCR_BaseEditorAction action : m_NIREPlayerActions.m_Actions)
				{
					bool alreadyAdded = false;
					foreach (SCR_BaseEditorAction existing : m_ActionsSorted)
					{
						if (existing.Type() == action.Type())
						{
							alreadyAdded = true;
							break;
						}
					}
					if (!alreadyAdded)
						m_ActionsSorted.Insert(action);
				}
			}
		}
		return super.GetActions(outActions);
	}
}
