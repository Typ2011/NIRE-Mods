modded class SCR_PlayerController
{
	[RplProp()]
	protected SCR_EGroupRole m_eNIREPlayerRole = SCR_EGroupRole.NONE;

	SCR_EGroupRole NIRE_GetPlayerRole()
	{
		return m_eNIREPlayerRole;
	}

	void NIRE_SetPlayerRole(SCR_EGroupRole role)
	{
		if (Replication.IsClient())
			return;
		if (role != SCR_EGroupRole.NONE && role != SCR_EGroupRole.TRANSPORT && role != SCR_EGroupRole.MEDIC && role != SCR_EGroupRole.ENGINEER)
			return;
		m_eNIREPlayerRole = role;
		Replication.BumpMe();
	}
}

modded class SCR_ChimeraCharacter
{
	override bool HasRole(notnull array<SCR_EGroupRole> roles)
	{
		int playerID = GetGame().GetPlayerManager().GetPlayerIdFromControlledEntity(this);
		// Prefixed name: other mods add a member called "player" to SCR_ChimeraCharacter, which shadows a plain local.
		SCR_PlayerController nirePlayerController = SCR_PlayerController.Cast(GetGame().GetPlayerManager().GetPlayerController(playerID));
		if (nirePlayerController && nirePlayerController.NIRE_GetPlayerRole() != SCR_EGroupRole.NONE && roles.Contains(nirePlayerController.NIRE_GetPlayerRole()))
			return true;
		return super.HasRole(roles);
	}
}

[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class NIRE_PlayerRoleEditorAttribute : SCR_BaseFloatValueHolderEditorAttribute
{
	protected SCR_PlayerController GetPlayer(Managed item)
	{
		SCR_EditableEntityComponent editable = SCR_EditableEntityComponent.Cast(item);
		if (!editable || editable.GetPlayerID() <= 0)
			return null;
		return SCR_PlayerController.Cast(GetGame().GetPlayerManager().GetPlayerController(editable.GetPlayerID()));
	}

	override SCR_BaseEditorAttributeVar ReadVariable(Managed item, SCR_AttributesManagerEditorComponent manager)
	{
		SCR_PlayerController player = GetPlayer(item);
		if (!player || !NIRE_EditorTargets.CanEdit(manager))
			return null;
		int index = ConvertValueToIndex(player.NIRE_GetPlayerRole());
		if (index < 0)
			return null;
		return SCR_BaseEditorAttributeVar.CreateInt(index);
	}

	override void WriteVariable(Managed item, SCR_BaseEditorAttributeVar var, SCR_AttributesManagerEditorComponent manager, int playerID)
	{
		SCR_PlayerController player = GetPlayer(item);
		if (!player || !var || !NIRE_EditorTargets.CanWrite(manager, playerID))
			return;
		float value;
		if (!ConvertIndexToValue(var.GetInt(), value))
			return;
		player.NIRE_SetPlayerRole(value);
	}
}
