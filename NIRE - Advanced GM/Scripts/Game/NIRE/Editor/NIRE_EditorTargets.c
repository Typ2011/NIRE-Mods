class NIRE_EditorTargets
{
	static bool CanEdit(SCR_AttributesManagerEditorComponent manager)
	{
		if (!manager)
			return false;
		SCR_EditorManagerEntity editor = manager.GetManager();
		return editor && !editor.IsLimited() && (editor.GetModes() & EEditorMode.EDIT);
	}

	static bool CanWrite(SCR_AttributesManagerEditorComponent manager, int playerID)
	{
		if (Replication.IsClient() || !CanEdit(manager))
			return false;
		return manager.GetManager().GetPlayerID() == playerID;
	}

	static IEntity GetEntity(Managed item)
	{
		SCR_EditablePlayerDelegateComponent player = SCR_EditablePlayerDelegateComponent.Cast(item);
		if (player)
			return GetGame().GetPlayerManager().GetPlayerControlledEntity(player.GetPlayerID());
		SCR_EditableEntityComponent editable = SCR_EditableEntityComponent.Cast(item);
		if (editable)
			return editable.GetOwner();
		return null;
	}

	static SCR_ChimeraCharacter GetCharacter(Managed item)
	{
		SCR_ChimeraCharacter character = SCR_ChimeraCharacter.Cast(GetEntity(item));
		if (!character || !character.GetCharacterController() || character.GetCharacterController().IsDead())
			return null;
		return character;
	}

	static SCR_AIGroup GetGroup(Managed item)
	{
		SCR_AIGroup group = SCR_AIGroup.Cast(GetEntity(item));
		if (group)
			return group;
		SCR_ChimeraCharacter character = GetCharacter(item);
		if (character)
			return character.GetCharacterGroup();
		return null;
	}
}
