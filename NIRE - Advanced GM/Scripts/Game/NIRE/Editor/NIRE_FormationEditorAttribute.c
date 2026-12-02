[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class NIRE_FormationEditorAttribute : SCR_BaseFloatValueHolderEditorAttribute
{
	override SCR_BaseEditorAttributeVar ReadVariable(Managed item, SCR_AttributesManagerEditorComponent manager)
	{
		SCR_AIGroup group = NIRE_EditorTargets.GetGroup(item);
		if (!group || group.IsSlave() || !NIRE_EditorTargets.CanEdit(manager))
			return null;
		SCR_AIGroupSettingsComponent settings = SCR_AIGroupSettingsComponent.Cast(group.FindComponent(SCR_AIGroupSettingsComponent));
		AIFormationComponent formation = AIFormationComponent.Cast(group.FindComponent(AIFormationComponent));
		if (!settings || !formation || !formation.GetFormation())
			return null;

		SCR_EAIGroupFormation value;
		SCR_AIGroupFormationSettingBase setting = SCR_AIGroupFormationSettingBase.Cast(settings.GetCurrentSetting(SCR_AIGroupFormationSettingBase));
		if (setting)
			value = setting.GetFormation(0, SCR_EAIGroupFormation.Wedge);
		else
		{
			string name = formation.GetFormation().GetName();
			bool found;
			for (int i = SCR_EAIGroupFormation.Wedge; i <= SCR_EAIGroupFormation.StaggeredColumn; i++)
			{
				if (typename.EnumToString(SCR_EAIGroupFormation, i) == name)
				{
					value = i;
					found = true;
					break;
				}
			}
			if (!found)
				return null;
		}
		int index = ConvertValueToIndex(value);
		if (index < 0)
			return null;
		return SCR_BaseEditorAttributeVar.CreateInt(index);
	}

	override void WriteVariable(Managed item, SCR_BaseEditorAttributeVar var, SCR_AttributesManagerEditorComponent manager, int playerID)
	{
		SCR_AIGroup group = NIRE_EditorTargets.GetGroup(item);
		if (!group || group.IsSlave() || !var || !NIRE_EditorTargets.CanWrite(manager, playerID))
			return;
		float value;
		if (!ConvertIndexToValue(var.GetInt(), value) || value < SCR_EAIGroupFormation.Wedge || value > SCR_EAIGroupFormation.StaggeredColumn)
			return;
		SCR_AIGroupSettingsComponent settings = SCR_AIGroupSettingsComponent.Cast(group.FindComponent(SCR_AIGroupSettingsComponent));
		AIFormationComponent formation = AIFormationComponent.Cast(group.FindComponent(AIFormationComponent));
		if (!settings || !formation)
			return;
		SCR_EAIGroupFormation formationValue = value;
		string name = typename.EnumToString(SCR_EAIGroupFormation, formationValue);
		if (!formation.SetFormation(name))
			return;
		settings.AddSetting(SCR_AIGroupFormationSetting.Create(SCR_EAISettingOrigin.EDITOR, formationValue), false, true);

		AIGroupMovementComponent movement = AIGroupMovementComponent.Cast(group.FindComponent(AIGroupMovementComponent));
		if (!movement)
			return;
		int handler = 0;
		while (movement.GetMoveHandlerAgentCount(handler) != -1)
		{
			movement.SetFormationDefinition(handler, name);
			handler++;
		}
	}
}
