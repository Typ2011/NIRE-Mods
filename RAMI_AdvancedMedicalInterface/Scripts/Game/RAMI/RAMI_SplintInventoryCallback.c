class RAMI_SplintInventoryCallback : ScriptedInventoryOperationCallback
{
	protected SCR_CharacterDamageManagerComponent m_DamageManager;
	protected ECharacterHitZoneGroup m_Region;
	protected string m_AuthorName;
	protected bool m_HealImmediately;

	void RAMI_SplintInventoryCallback(SCR_CharacterDamageManagerComponent damageManager, ECharacterHitZoneGroup region, string authorName, bool healImmediately)
	{
		m_DamageManager = damageManager;
		m_Region = region;
		m_AuthorName = authorName;
		m_HealImmediately = healImmediately;
	}

	override protected void OnComplete()
	{
		if (m_DamageManager)
			m_DamageManager.RAMI_OnSplintItemDeleted(m_Region, true, m_AuthorName, m_HealImmediately);
	}

	override protected void OnFailed()
	{
		if (m_DamageManager)
			m_DamageManager.RAMI_OnSplintItemDeleted(m_Region, false, m_AuthorName, m_HealImmediately);
	}
}
