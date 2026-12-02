modded class SCR_FactionManager
{
	override void UpdatePlayerFaction_S(SCR_PlayerFactionAffiliationComponent playerFactionComponent)
	{
		super.UpdatePlayerFaction_S(playerFactionComponent);
		NIRE_RefreshPlayerFaction(playerFactionComponent.GetPlayerController().GetPlayerId());
	}

	protected override void OnPlayerFactionInfoChanged()
	{
		super.OnPlayerFactionInfoChanged();
		// Refresh only after the replicated player-to-faction map has been rebuilt.
		foreach (SCR_PlayerFactionInfo info : m_aPlayerFactionInfo)
			NIRE_RefreshPlayerFaction(info.GetPlayerId());
	}

	protected void NIRE_RefreshPlayerFaction(int playerID)
	{
		IEntity character = GetGame().GetPlayerManager().GetPlayerControlledEntity(playerID);
		if (character)
		{
			SCR_EditableCharacterComponent editable = SCR_EditableCharacterComponent.Cast(character.FindComponent(SCR_EditableCharacterComponent));
			if (editable)
				editable.OnFactionChanged();
		}
		SCR_PlayerDelegateEditorComponent delegates = SCR_PlayerDelegateEditorComponent.Cast(SCR_BaseEditorComponent.GetInstance(SCR_PlayerDelegateEditorComponent));
		if (!delegates)
			return;
		SCR_EditablePlayerDelegateComponent player = delegates.GetDelegate(playerID);
		if (player)
			player.GetOnUIReset().Invoke();
	}
}

modded class SCR_CharacterFactionAffiliationComponent
{
	protected override void OnFactionChanged(Faction previous, Faction current)
	{
		super.OnFactionChanged(previous, current);
		SCR_EditableCharacterComponent editable = SCR_EditableCharacterComponent.Cast(GetOwner().FindComponent(SCR_EditableCharacterComponent));
		if (editable)
			editable.OnFactionChanged();
	}
}
