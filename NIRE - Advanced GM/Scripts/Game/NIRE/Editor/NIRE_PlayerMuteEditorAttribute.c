modded class SCR_PlayerController
{
	[RplProp(condition: RplCondition.OwnerOnly, onRplName: "NIRE_OnVoiceMuteChanged")]
	protected WorldTimestamp m_NIREVoiceMuteUntil;

	protected Widget m_NIREVoiceMuteNotice;
	protected TextWidget m_NIREVoiceMuteText;

	void NIRE_SetVoiceMute(int minutes)
	{
		if (Replication.IsClient() || (minutes != -1 && minutes != 5 && minutes != 15 && minutes != 30 && minutes != 60))
			return;

		ChimeraWorld world = GetGame().GetWorld();
		WorldTimestamp now = world.GetServerTimestamp();
		if (minutes == -1)
			m_NIREVoiceMuteUntil = now;
		else
			m_NIREVoiceMuteUntil = now.PlusSeconds(minutes * 60);
		Replication.BumpMe();
		if (this == GetGame().GetPlayerController())
			NIRE_OnVoiceMuteChanged();
	}

	int NIRE_GetVoiceMuteSeconds()
	{
		if (!m_NIREVoiceMuteUntil)
			return 0;

		ChimeraWorld world = GetGame().GetWorld();
		WorldTimestamp now = world.GetServerTimestamp();
		if (!m_NIREVoiceMuteUntil.Greater(now))
			return 0;

		return Math.Ceil(m_NIREVoiceMuteUntil.DiffMilliseconds(now) * 0.001);
	}

	protected void NIRE_OnVoiceMuteChanged()
	{
		ScriptCallQueue queue = GetGame().GetCallqueue();
		queue.Remove(NIRE_UpdateVoiceMuteNotice);
		queue.CallLater(NIRE_UpdateVoiceMuteNotice, 250, true);
	}

	protected void NIRE_UpdateVoiceMuteNotice()
	{
		int seconds = NIRE_GetVoiceMuteSeconds();
		if (!seconds || this != GetGame().GetPlayerController())
		{
			GetGame().GetCallqueue().Remove(NIRE_UpdateVoiceMuteNotice);
			if (m_NIREVoiceMuteNotice)
				m_NIREVoiceMuteNotice.RemoveFromHierarchy();
			m_NIREVoiceMuteNotice = null;
			m_NIREVoiceMuteText = null;
			return;
		}

		WorkspaceWidget workspace = GetGame().GetWorkspace();
		if (!m_NIREVoiceMuteNotice && workspace)
		{
			m_NIREVoiceMuteNotice = workspace.CreateWidgets("{B7D10E0000000801}UI/layouts/NIRE_VoiceMuteNotice.layout");
			if (m_NIREVoiceMuteNotice)
				m_NIREVoiceMuteText = TextWidget.Cast(m_NIREVoiceMuteNotice.FindAnyWidget("Countdown"));
		}

		if (m_NIREVoiceMuteText)
		{
			int minutes = seconds / 60;
			seconds = seconds % 60;
			string secondsText = seconds.ToString();
			if (seconds < 10)
				secondsText = "0" + secondsText;
			m_NIREVoiceMuteText.SetTextFormat("#NIREAGM-VoiceMuteNotice", minutes, secondsText);
		}
	}

	void ~SCR_PlayerController()
	{
		if (GetGame())
			GetGame().GetCallqueue().Remove(NIRE_UpdateVoiceMuteNotice);
		if (m_NIREVoiceMuteNotice)
			m_NIREVoiceMuteNotice.RemoveFromHierarchy();
	}
}

modded class SCR_VONController
{
	protected bool NIRE_IsLocalVoiceMuted()
	{
		SCR_PlayerController localController = SCR_PlayerController.Cast(GetGame().GetPlayerController());
		return localController && localController.NIRE_GetVoiceMuteSeconds() > 0;
	}

	override protected bool ActivateVON(notnull SCR_VONEntry entry, EVONTransmitType transmitType = EVONTransmitType.NONE)
	{
		if (NIRE_IsLocalVoiceMuted())
			return false;

		return super.ActivateVON(entry, transmitType);
	}

	override protected void SetVONProximityToggle(bool activate)
	{
		if (!activate || !NIRE_IsLocalVoiceMuted())
			super.SetVONProximityToggle(activate);
	}

	override void Update(float timeSlice)
	{
		if (m_bIsActive && NIRE_IsLocalVoiceMuted())
		{
			SetVONProximityToggle(false);
			if (m_bIsActive)
				DeactivateVON();
		}

		super.Update(timeSlice);
	}
}

[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class NIRE_PlayerMuteEditorAttribute : SCR_BaseFloatValueHolderEditorAttribute
{
	protected SCR_PlayerController GetTargetPlayer(Managed item)
	{
		SCR_ChimeraCharacter character = NIRE_EditorTargets.GetCharacter(item);
		if (!character)
			return null;

		PlayerManager players = GetGame().GetPlayerManager();
		int targetId = players.GetPlayerIdFromControlledEntity(character);
		if (targetId <= 0)
			return null;

		return SCR_PlayerController.Cast(players.GetPlayerController(targetId));
	}

	override SCR_BaseEditorAttributeVar ReadVariable(Managed item, SCR_AttributesManagerEditorComponent manager)
	{
		if (!NIRE_EditorTargets.CanEdit(manager) || !GetTargetPlayer(item))
			return null;

		return SCR_BaseEditorAttributeVar.CreateInt(0);
	}

	override void WriteVariable(Managed item, SCR_BaseEditorAttributeVar var, SCR_AttributesManagerEditorComponent manager, int playerID)
	{
		if (!var || !NIRE_EditorTargets.CanWrite(manager, playerID))
			return;

		float minutes;
		if (!ConvertIndexToValue(var.GetInt(), minutes) || minutes == 0)
			return;

		SCR_PlayerController target = GetTargetPlayer(item);
		if (target)
			target.NIRE_SetVoiceMute(minutes);
	}
}
