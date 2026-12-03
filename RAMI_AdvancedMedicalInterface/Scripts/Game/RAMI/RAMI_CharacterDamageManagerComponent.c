modded class SCR_CharacterDamageManagerComponent : SCR_DamageManagerComponent
{
	static const ResourceName RAMI_SPLINT_PREFAB = "{2C09B3F112FAD43A}Prefabs/Items/Medicine/Splint_01/Splint_01.et";
	protected ref map<ECharacterHitZoneGroup, int> m_RAMI_SplintEndsAt = new map<ECharacterHitZoneGroup, int>();

	bool RAMI_IsFractured(ECharacterHitZoneGroup group)
	{
		bool isArm = group == ECharacterHitZoneGroup.LEFTARM || group == ECharacterHitZoneGroup.RIGHTARM;
		bool isLeg = group == ECharacterHitZoneGroup.LEFTLEG || group == ECharacterHitZoneGroup.RIGHTLEG;
		if (!isArm && !isLeg)
			return false;

		if (isArm && GetAimingDamage() <= 0)
			return false;

		if (isLeg && GetMovementDamage() <= 0)
			return false;

		array<HitZone> hitZones = {};
		GetAllHitZones(hitZones);
		foreach (HitZone hitZone : hitZones)
		{
			SCR_CharacterHitZone characterHitZone = SCR_CharacterHitZone.Cast(hitZone);
			if (
				characterHitZone
				&& characterHitZone.GetHitZoneGroup() == group
				&& characterHitZone.GetHealth() <= characterHitZone.GetCriticalHealthThreshold()
			)
				return true;
		}

		return false;
	}

	int RAMI_GetSplintTime(ECharacterHitZoneGroup region)
	{
		int endsAt;
		if (!m_RAMI_SplintEndsAt.Find(region, endsAt) || endsAt == -1 || !RAMI_IsFractured(region))
			return 0;

		return Math.Ceil(Math.Max(0, endsAt - System.GetTickCount()) / 1000.0);
	}

	bool RAMI_CanApplySplint(ECharacterHitZoneGroup region)
	{
		return !m_RAMI_SplintEndsAt.Contains(region) && RAMI_IsFractured(region);
	}

	void RAMI_ApplySplint(ECharacterHitZoneGroup region, IEntity item, SCR_InventoryStorageManagerComponent storage, string authorName, bool healImmediately)
	{
		if (!Replication.IsServer() || !storage || !RAMI_CanApplySplint(region) || !SCR_PlayerController.RAMI_ItemMatchesTreatment(item, RAMI_ETreatmentType.SPLINT))
			return;

		array<IEntity> items = {};
		storage.GetItems(items);
		if (!items.Contains(item))
			return;

		m_RAMI_SplintEndsAt.Set(region, -1);
		RAMI_SplintInventoryCallback callback = new RAMI_SplintInventoryCallback(this, region, authorName, healImmediately);
		if (!storage.TryDeleteItem(item, callback))
			m_RAMI_SplintEndsAt.Remove(region);
	}

	void RAMI_OnSplintItemDeleted(ECharacterHitZoneGroup region, bool succeeded, string authorName, bool healImmediately)
	{
		if (!m_RAMI_SplintEndsAt.Contains(region))
			return;

		if (!succeeded || !RAMI_IsFractured(region))
		{
			m_RAMI_SplintEndsAt.Remove(region);
			return;
		}

		RAMI_AddActivity(string.Format("TREATMENT // SPLINT APPLIED // %1 // %2", typename.EnumToString(ECharacterHitZoneGroup, region), authorName));
		if (healImmediately)
		{
			RAMI_FinishSplint(region, -1);
			return;
		}

		ArmaReforgerScripted game = ArmaReforgerScripted.Cast(GetGame());
		int seconds = ArmaReforgerScripted.RAMI_DEFAULT_SPLINT_RECOVERY_SECONDS;
		if (game)
			seconds = game.RAMI_GetSplintRecoverySeconds();
		int durationMs = seconds * 1000;
		int endsAt = System.GetTickCount() + durationMs;
		m_RAMI_SplintEndsAt.Set(region, endsAt);
		GetGame().GetCallqueue().CallLater(RAMI_FinishSplint, durationMs, false, region, endsAt);
	}

	void RAMI_FinishSplint(ECharacterHitZoneGroup region, int endsAt)
	{
		int currentEnd;
		if (!Replication.IsServer() || !m_RAMI_SplintEndsAt.Find(region, currentEnd) || currentEnd != endsAt)
			return;
		m_RAMI_SplintEndsAt.Remove(region);

		SCR_ChimeraCharacter patient = SCR_ChimeraCharacter.Cast(GetOwner());
		if (!patient || !patient.GetCharacterController() || patient.GetCharacterController().GetLifeState() == ECharacterLifeState.DEAD || !RAMI_IsFractured(region))
			return;

		array<HitZone> hitZones = {};
		GetAllHitZones(hitZones);
		foreach (HitZone hitZone : hitZones)
		{
			SCR_CharacterHitZone characterHitZone = SCR_CharacterHitZone.Cast(hitZone);
			if (characterHitZone && characterHitZone.GetHitZoneGroup() == region)
				characterHitZone.SetHealthScaled(1);
		}

		UpdateCharacterGroupDamage(region);
	}

	override protected void OnDamage(notnull BaseDamageContext damageContext)
	{
		super.OnDamage(damageContext);
		if (!Replication.IsServer() || damageContext.damageValue <= 0 || m_RAMI_SplintEndsAt.IsEmpty())
			return;

		SCR_CharacterHitZone hitZone = SCR_CharacterHitZone.Cast(damageContext.struckHitZone);
		if (!hitZone)
			return;

		ECharacterHitZoneGroup region = hitZone.GetHitZoneGroup();
		int endsAt;
		if (m_RAMI_SplintEndsAt.Find(region, endsAt) && endsAt != -1)
			m_RAMI_SplintEndsAt.Remove(region);
	}

	override void SetTourniquettedGroup(ECharacterHitZoneGroup hitZoneGroup, bool setTourniquetted)
	{
		bool wasSet = GetGroupTourniquetted(hitZoneGroup);
		super.SetTourniquettedGroup(hitZoneGroup, setTourniquetted);
		if (!Replication.IsServer() || wasSet == GetGroupTourniquetted(hitZoneGroup))
			return;

		string action = "REMOVED";
		if (setTourniquetted)
			action = "APPLIED";
		RAMI_AddActivity(string.Format("TREATMENT // TOURNIQUET %1 // %2", action, typename.EnumToString(ECharacterHitZoneGroup, hitZoneGroup)));
	}

	protected void RAMI_AddActivity(string message)
	{
		ACE_Medical_MedicationComponent medication = ACE_Medical_MedicationComponent.Cast(GetOwner().FindComponent(ACE_Medical_MedicationComponent));
		if (medication)
			medication.RAMI_AddActivity(message);
	}
}
