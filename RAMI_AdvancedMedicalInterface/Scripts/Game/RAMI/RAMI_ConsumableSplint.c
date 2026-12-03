[BaseContainerProps()]
class RAMI_ConsumableSplint : SCR_ConsumableBandage
{
	void RAMI_ConsumableSplint()
	{
		m_eConsumableType = SCR_EConsumableType.NONE;
	}

	override bool CanApplyEffect(notnull IEntity target, notnull IEntity user, out SCR_EConsumableFailReason failReason)
	{
		// AMI supplies the selected limb to the bandage animation.
		return false;
	}

	override bool CanApplyEffectToHZ(notnull IEntity target, notnull IEntity user, ECharacterHitZoneGroup group, out SCR_EConsumableFailReason failReason = SCR_EConsumableFailReason.NONE)
	{
		SCR_ChimeraCharacter patient = SCR_ChimeraCharacter.Cast(target);
		SCR_ChimeraCharacter medic = SCR_ChimeraCharacter.Cast(user);
		if (!patient || !patient.GetCharacterController() || patient.GetCharacterController().GetLifeState() == ECharacterLifeState.DEAD
			|| !medic || !medic.GetCharacterController() || medic.GetCharacterController().GetLifeState() != ECharacterLifeState.ALIVE
			|| !SCR_PlayerController.RAMI_IsTreatmentPairInRange(user, target))
			return false;

		SCR_CharacterDamageManagerComponent damageManager = SCR_CharacterDamageManagerComponent.Cast(patient.GetDamageManager());
		return damageManager && damageManager.RAMI_CanApplySplint(group);
	}

	override void ApplyEffect(notnull IEntity target, notnull IEntity user, IEntity item, ItemUseParameters animParams)
	{
		if (!item)
			return;

		InventoryItemComponent itemComponent = InventoryItemComponent.Cast(item.FindComponent(InventoryItemComponent));
		if (itemComponent)
			itemComponent.RequestUserLock(user, false);

		if (!Replication.IsServer() || !animParams)
			return;

		SCR_ChimeraCharacter patient = SCR_ChimeraCharacter.Cast(target);
		if (!patient)
			return;

		SCR_CharacterDamageManagerComponent damageManager = SCR_CharacterDamageManagerComponent.Cast(patient.GetDamageManager());
		if (!damageManager)
			return;

		ECharacterHitZoneGroup region = damageManager.FindAssociatedHitZoneGroup(animParams.GetIntParam());
		SCR_EConsumableFailReason failReason;
		if (!CanApplyEffectToHZ(target, user, region, failReason))
			return;

		SCR_InventoryStorageManagerComponent storage = SCR_InventoryStorageManagerComponent.Cast(user.FindComponent(SCR_InventoryStorageManagerComponent));
		PlayerManager playerManager = GetGame().GetPlayerManager();
		string authorName = playerManager.GetPlayerName(playerManager.GetPlayerIdFromControlledEntity(user));
		if (authorName.IsEmpty())
			authorName = "N/A";

		damageManager.RAMI_ApplySplint(region, item, storage, authorName, SCR_PlayerController.RAMI_IsQualifiedMedic(SCR_ChimeraCharacter.Cast(user)));
	}
}
