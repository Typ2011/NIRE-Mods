class NIRE_FreeTeleport
{
	protected static int s_iSourcePlayerID;
	protected static int s_iReadyAt;

	static void Arm(int playerID)
	{
		s_iSourcePlayerID = playerID;
		// Ignore the click that closed the dialog, including input events later in the same frame.
		s_iReadyAt = System.GetTickCount() + 200;
	}

	static void Cancel()
	{
		s_iSourcePlayerID = 0;
	}

	static bool IsReady()
	{
		return System.GetTickCount() >= s_iReadyAt;
	}

	static int GetSourcePlayerID()
	{
		return s_iSourcePlayerID;
	}
}

modded class SCR_SelectionEditorUIComponent
{
	protected override void EditorSetSelection(float value = 1, EActionTrigger reason = EActionTrigger.DOWN)
	{
		int sourceID = NIRE_FreeTeleport.GetSourcePlayerID();
		if (sourceID <= 0)
		{
			super.EditorSetSelection(value, reason);
			return;
		}
		if (!NIRE_FreeTeleport.IsReady() || IsInputDisabled() || !m_MouseArea || !m_MouseArea.IsMouseOn())
			return;
		vector position;
		if (!m_CursorComponent || !m_CursorComponent.GetCursorWorldPos(position))
		{
			SCR_HintManagerComponent.ShowCustomHint(WidgetManager.Translate("#NIREAGM-FreeTeleportPick"), WidgetManager.Translate("#NIREAGM-FreeTeleport"), 5);
			return;
		}
		SCR_PlayersManagerEditorComponent players = SCR_PlayersManagerEditorComponent.Cast(SCR_BaseEditorComponent.GetInstance(SCR_PlayersManagerEditorComponent));
		NIRE_FreeTeleport.Cancel();
		if (players)
			players.NIRE_RequestFreeTeleport(sourceID, position);
		else
			SCR_HintManagerComponent.ShowCustomHint(WidgetManager.Translate("#NIREAGM-ConnectionMissing"), WidgetManager.Translate("#NIREAGM-FreeTeleport"), 5);
	}

	protected override void OnMenuFocusLost()
	{
		NIRE_FreeTeleport.Cancel();
		super.OnMenuFocusLost();
	}

	override void HandlerDeattached(Widget w)
	{
		NIRE_FreeTeleport.Cancel();
		super.HandlerDeattached(w);
	}
}

// Cancel before opening a new context menu; preserve all original context actions.
modded class SCR_BaseContextMenuEditorUIComponent
{
	protected override void OnOpenActionsMenuDown()
	{
		NIRE_FreeTeleport.Cancel();
		super.OnOpenActionsMenuDown();
	}
}
