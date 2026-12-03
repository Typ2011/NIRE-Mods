modded class ArmaReforgerScripted
{
	static const int RAMI_DEFAULT_SPLINT_RECOVERY_SECONDS = 90;
	protected int m_iRAMI_SplintRecoverySeconds;
	protected bool m_bRAMI_MissionHeaderApplied;
	protected bool m_bRAMI_AllowMenuWhileUnconscious;

	override protected void OnMissionSet(MissionHeader mission)
	{
		super.OnMissionSet(mission);
		if (!Replication.IsServer() || m_bRAMI_MissionHeaderApplied)
			return;

		SCR_MissionHeader header = SCR_MissionHeader.Cast(mission);
		if (!header)
			return;

		// As in ACE, retain the first header: later headers can omit server JSON overrides (T172515).
		m_bRAMI_AllowMenuWhileUnconscious = header.m_bAllowToOpenAMIMenuWhileUnconscious;
		m_iRAMI_SplintRecoverySeconds = header.m_iSplintRecoverySeconds;
		m_bRAMI_MissionHeaderApplied = true;

		SCR_BaseGameMode gameMode = SCR_BaseGameMode.Cast(GetGameMode());
		if (gameMode)
			gameMode.RAMI_SetMenuAllowedWhileUnconscious(m_bRAMI_AllowMenuWhileUnconscious);
	}

	bool RAMI_IsMenuAllowedWhileUnconscious()
	{
		// World initialization can precede the first OnMissionSet callback.
		if (!m_bRAMI_MissionHeaderApplied)
		{
			SCR_MissionHeader header = SCR_MissionHeader.Cast(GetMissionHeader());
			if (header)
				return header.m_bAllowToOpenAMIMenuWhileUnconscious;
		}
		return m_bRAMI_AllowMenuWhileUnconscious;
	}

	int RAMI_GetSplintRecoverySeconds()
	{
		int seconds = m_iRAMI_SplintRecoverySeconds;
		if (!m_bRAMI_MissionHeaderApplied)
		{
			SCR_MissionHeader header = SCR_MissionHeader.Cast(GetMissionHeader());
			if (header)
				seconds = header.m_iSplintRecoverySeconds;
		}

		// CallLater accepts a signed millisecond interval.
		if (seconds <= 0 || seconds > 2147483)
			return RAMI_DEFAULT_SPLINT_RECOVERY_SECONDS;

		return seconds;
	}
}
