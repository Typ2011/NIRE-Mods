[InheritedAttribute()]
modded class SCR_EntityFactionEditorAttribute
{
	override SCR_BaseEditorAttributeVar ReadVariable(Managed item, SCR_AttributesManagerEditorComponent manager)
	{
		// Characters use the NIRE entry so player registration changes with their faction.
		if (NIRE_EditorTargets.CanEdit(manager) && NIRE_EditorTargets.GetCharacter(item))
			return null;
		return super.ReadVariable(item, manager);
	}
}

[InheritedAttribute()]
modded class SCR_AIGroupFactionEditorAttribute
{
	override SCR_BaseEditorAttributeVar ReadVariable(Managed item, SCR_AttributesManagerEditorComponent manager)
	{
		SCR_AIGroup group = SCR_AIGroup.Cast(NIRE_EditorTargets.GetEntity(item));
		if (NIRE_EditorTargets.CanEdit(manager) && group && !group.IsPlayable() && !group.IsSlave() && group.GetPlayerCount() == 0)
			return null;
		return super.ReadVariable(item, manager);
	}
}
