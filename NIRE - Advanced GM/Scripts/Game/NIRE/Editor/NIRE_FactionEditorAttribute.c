[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class NIRE_FactionEditorAttribute : SCR_BasePresetsEditorAttribute
{
	protected override void CreatePresets()
	{
		m_aValues.Clear();
		FactionManager factions = GetGame().GetFactionManager();
		if (!factions)
			return;
		array<Faction> list = {};
		factions.GetFactionsList(list);
		foreach (Faction faction : list)
		{
			if (!faction)
				continue;
			SCR_EditorAttributeFloatStringValueHolder entry = new SCR_EditorAttributeFloatStringValueHolder();
			entry.SetName(faction.GetFactionName());
			entry.SetFloatValue(factions.GetFactionIndex(faction));
			m_aValues.Insert(entry);
		}
	}

	protected Faction GetTargetFaction(Managed item)
	{
		SCR_AIGroup group = SCR_AIGroup.Cast(NIRE_EditorTargets.GetEntity(item));
		if (group)
		{
			if (group.IsPlayable() || group.IsSlave() || group.GetPlayerCount() > 0)
				return null;
			return group.GetFaction();
		}
		SCR_ChimeraCharacter character = NIRE_EditorTargets.GetCharacter(item);
		if (!character)
			return null;
		return character.GetFaction();
	}

	override SCR_BaseEditorAttributeVar ReadVariable(Managed item, SCR_AttributesManagerEditorComponent manager)
	{
		if (!NIRE_EditorTargets.CanEdit(manager))
			return null;
		Faction faction = GetTargetFaction(item);
		FactionManager factions = GetGame().GetFactionManager();
		if (!faction || !factions)
			return null;
		CreatePresets();
		int index = ConvertValueToIndex(factions.GetFactionIndex(faction));
		if (index < 0)
			return null;
		return SCR_BaseEditorAttributeVar.CreateInt(index);
	}

	override void WriteVariable(Managed item, SCR_BaseEditorAttributeVar var, SCR_AttributesManagerEditorComponent manager, int playerID)
	{
		if (!var || !NIRE_EditorTargets.CanWrite(manager, playerID) || !GetTargetFaction(item))
			return;
		CreatePresets();
		float factionIndex;
		if (!ConvertIndexToValue(var.GetInt(), factionIndex))
			return;
		FactionManager factions = GetGame().GetFactionManager();
		if (!factions)
			return;
		Faction faction = factions.GetFactionByIndex(factionIndex);
		if (!faction)
			return;

		SCR_AIGroup group = SCR_AIGroup.Cast(NIRE_EditorTargets.GetEntity(item));
		if (group)
		{
			group.SetFaction(faction);
			return;
		}
		SCR_ChimeraCharacter character = NIRE_EditorTargets.GetCharacter(item);
		if (!character || !character.m_pFactionComponent)
			return;
		int targetPlayerID = GetGame().GetPlayerManager().GetPlayerIdFromControlledEntity(character);
		if (targetPlayerID > 0)
		{
			PlayerController controller = GetGame().GetPlayerManager().GetPlayerController(targetPlayerID);
			if (!controller || !SCR_FactionManager.Cast(factions) || !SCR_BaseGameMode.Cast(GetGame().GetGameMode()))
				return;
			SCR_PlayerFactionAffiliationComponent playerFaction = SCR_PlayerFactionAffiliationComponent.Cast(controller.FindComponent(SCR_PlayerFactionAffiliationComponent));
			if (!playerFaction)
				return;
			// GM assignment uses the authoritative path, not a player's join request.
			if (playerFaction.GetAffiliatedFaction() != faction && !playerFaction.SetFaction_S(faction))
				return;
		}
		character.m_pFactionComponent.SetAffiliatedFaction(faction);
	}
}
