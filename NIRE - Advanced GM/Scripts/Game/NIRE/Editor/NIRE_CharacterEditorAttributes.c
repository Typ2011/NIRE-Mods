[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class NIRE_InvisibleEditorAttribute : SCR_BaseEditorAttribute
{
	override SCR_BaseEditorAttributeVar ReadVariable(Managed item, SCR_AttributesManagerEditorComponent manager)
	{
		SCR_ChimeraCharacter character = NIRE_EditorTargets.GetCharacter(item);
		if (!character || !NIRE_EditorTargets.CanEdit(manager))
			return null;
		return SCR_BaseEditorAttributeVar.CreateBool(ConvertVisibility(character.NIRE_IsInvisible()));
	}

	override void WriteVariable(Managed item, SCR_BaseEditorAttributeVar var, SCR_AttributesManagerEditorComponent manager, int playerID)
	{
		SCR_ChimeraCharacter character = NIRE_EditorTargets.GetCharacter(item);
		if (character && var && NIRE_EditorTargets.CanWrite(manager, playerID))
			character.NIRE_SetInvisible(ConvertVisibility(var.GetBool()));
	}

	protected bool ConvertVisibility(bool value)
	{
		return value;
	}
}

[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class NIRE_VisibleEditorAttribute : NIRE_InvisibleEditorAttribute
{
	override protected bool ConvertVisibility(bool value)
	{
		return !value;
	}
}

[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class NIRE_InvulnerableEditorAttribute : SCR_BaseEditorAttribute
{
	override SCR_BaseEditorAttributeVar ReadVariable(Managed item, SCR_AttributesManagerEditorComponent manager)
	{
		SCR_ChimeraCharacter character = NIRE_EditorTargets.GetCharacter(item);
		if (!character || !NIRE_EditorTargets.CanEdit(manager) || !character.GetDamageManager())
			return null;
		return SCR_BaseEditorAttributeVar.CreateBool(ConvertDamageProtection(character.NIRE_IsInvulnerable()));
	}

	override void WriteVariable(Managed item, SCR_BaseEditorAttributeVar var, SCR_AttributesManagerEditorComponent manager, int playerID)
	{
		SCR_ChimeraCharacter character = NIRE_EditorTargets.GetCharacter(item);
		if (character && character.GetDamageManager() && var && NIRE_EditorTargets.CanWrite(manager, playerID))
			character.NIRE_SetInvulnerable(ConvertDamageProtection(var.GetBool()));
	}

	protected bool ConvertDamageProtection(bool value)
	{
		return value;
	}
}

[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class NIRE_VulnerableEditorAttribute : NIRE_InvulnerableEditorAttribute
{
	override protected bool ConvertDamageProtection(bool value)
	{
		return !value;
	}
}
