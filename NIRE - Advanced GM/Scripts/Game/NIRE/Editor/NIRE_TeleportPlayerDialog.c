modded enum ChimeraMenuPreset
{
	NIRE_TeleportPlayer
}

class NIRE_TeleportTargetButton : MUI_Button
{
	int m_iPlayerID;
	NIRE_TeleportPlayerDialog m_Dialog;

	override void OnClicked()
	{
		super.OnClicked();
		if (m_Dialog)
			m_Dialog.SelectPlayer(m_iPlayerID);
	}
}

class NIRE_TeleportPumpkin : MUI_Node
{
	void NIRE_TeleportPumpkin()
	{
		SetWidth(40);
		SetHeight(40);
	}

	override void PaintForeground(MUI_RenderSurface surface)
	{
		super.PaintForeground(surface);
		float x = DrawX();
		float y = DrawY();
		float opacity = GetDrawOpacity();
		Color orange = MUI_ColorUtil.Fade(Color.FromSRGBA(240, 122, 32, 255), opacity);
		Color dark = MUI_ColorUtil.Fade(Color.FromSRGBA(24, 12, 8, 255), opacity);
		Color stem = MUI_ColorUtil.Fade(Color.FromSRGBA(107, 126, 69, 255), opacity);
		surface.FillRect(x + 17, y + 3, 5, 9, stem, 2);
		surface.FillRect(x + 3, y + 11, 18, 24, orange, 9);
		surface.FillRect(x + 19, y + 11, 18, 24, orange, 9);
		surface.FillRect(x + 11, y + 9, 18, 28, orange, 9);
		surface.DrawLine(x + 11, y + 20, x + 15, y + 17, dark, 3);
		surface.DrawLine(x + 25, y + 17, x + 29, y + 20, dark, 3);
		surface.DrawLine(x + 11, y + 28, x + 15, y + 31, dark, 2);
		surface.DrawLine(x + 15, y + 31, x + 20, y + 28, dark, 2);
		surface.DrawLine(x + 20, y + 28, x + 25, y + 31, dark, 2);
		surface.DrawLine(x + 25, y + 31, x + 29, y + 28, dark, 2);
	}
}

class NIRE_TeleportPlayerDialog : MUI_MenuBase
{
	protected static int s_iSourcePlayerID;
	protected int m_iSourcePlayerID;
	protected bool m_bFactionScope;
	protected bool m_bWaiting;
	protected ref MUI_Label m_Message;
	protected ref MUI_ScrollView m_List;
	protected ref MUI_Button m_GroupButton;
	protected ref MUI_Button m_FactionButton;
	protected ref MUI_Button m_FreeButton;

	static void OpenForPlayer(int playerID)
	{
		NIRE_FreeTeleport.Cancel();
		s_iSourcePlayerID = playerID;
		MenuBase menu = GetGame().GetMenuManager().OpenMenu(ChimeraMenuPreset.NIRE_TeleportPlayer);
		if (!menu)
			SCR_HintManagerComponent.ShowCustomHint(WidgetManager.Translate("#NIREAGM-TeleportDialogFailed"), WidgetManager.Translate("#NIREAGM-Teleport"), 5);
	}

	override void OnMenuOpen()
	{
		m_iSourcePlayerID = s_iSourcePlayerID;
		super.OnMenuOpen();
	}

	override void BuildUI(notnull MUI_Runtime runtime)
	{
		// This palette belongs only to this dialog's runtime, not to other Mike's UI menus.
		ref MUI_ThemeData theme = MUI_ThemeData.CreateUplink();
		theme.Overlay = Color.FromSRGBA(0, 0, 0, 205);
		theme.Panel = Color.FromSRGBA(12, 12, 15, 255);
		theme.PanelAlt = Color.FromSRGBA(20, 18, 23, 255);
		theme.Deep = Color.FromSRGBA(7, 7, 10, 255);
		theme.DeepFrost = Color.FromSRGBA(10, 10, 13, 250);
		theme.Header = Color.FromSRGBA(17, 14, 19, 255);
		theme.Field = Color.FromSRGBA(10, 10, 13, 255);
		theme.FieldFocus = Color.FromSRGBA(27, 20, 17, 255);
		theme.Border = Color.FromSRGBA(89, 53, 33, 255);
		theme.Accent = Color.FromSRGBA(186, 73, 16, 255);
		theme.AccentDark = Color.FromSRGBA(65, 27, 12, 255);
		theme.Cyan = Color.FromSRGBA(241, 139, 52, 255);
		theme.CyanDim = Color.FromSRGBA(101, 50, 24, 255);
		theme.Text = Color.FromSRGBA(245, 240, 234, 255);
		theme.TextMuted = Color.FromSRGBA(173, 163, 155, 255);
		theme.Button = Color.FromSRGBA(25, 23, 28, 255);
		theme.ButtonHover = Color.FromSRGBA(47, 32, 24, 255);
		theme.ButtonPress = theme.Accent;
		theme.Glow = Color.FromSRGBA(220, 105, 28, 32);
		theme.Grid = Color.FromSRGBA(112, 76, 138, 14);
		theme.Sheen = Color.FromSRGBA(255, 183, 102, 35);
		runtime.SetTheme(theme);

		ref MUI_Panel overlay = runtime.CreatePanel("teleport_overlay");
		overlay.MakeOverlay();
		ref MUI_Card card = runtime.CreateCard("teleport");
		card.SetWidth(640);
		card.SetPadding(20);
		card.SetGap(12);
		card.SetAlign(0.5, 0.5);
		card.SetIntro(0, 0.18, 8);
		ref MUI_Row header = runtime.CreateRow("header");
		header.SetGap(12);
		ref NIRE_TeleportPumpkin pumpkin = new NIRE_TeleportPumpkin();
		runtime.Adopt(pumpkin);
		header.AddChild(pumpkin);
		ref MUI_Panel headline = runtime.CreatePanel("headline");
		headline.SetWidth(548);
		headline.SetGap(3);
		headline.SetFill(Color.FromInt(0));
		ref MUI_Label season = runtime.CreateLabel("HALLOWEEN  /  NIRE", "season");
		season.SetFontSize(12);
		season.SetBold(true);
		season.SetColor(theme.Cyan);
		headline.AddChild(season);
		ref MUI_Label title = runtime.CreateLabel(WidgetManager.Translate("#NIREAGM-Teleport"), "title");
		title.SetFontSize(24);
		title.SetBold(true);
		headline.AddChild(title);
		header.AddChild(headline);
		card.AddChild(header);
		m_Message = runtime.CreateLabel(WidgetManager.Translate("#NIREAGM-ChooseFor", GetGame().GetPlayerManager().GetPlayerName(m_iSourcePlayerID)), "message");
		m_Message.SetMuted(true);
		card.AddChild(m_Message);

		ref MUI_Row columns = runtime.CreateRow("columns");
		columns.SetGap(16);
		ref MUI_Panel options = runtime.CreatePanel("options");
		options.SetWidth(283);
		options.SetGap(10);
		options.SetFill(Color.FromInt(0));
		m_GroupButton = runtime.CreateButton(WidgetManager.Translate("#NIREAGM-OwnGroup"), "group");
		m_GroupButton.SetFillWidth();
		m_GroupButton.GetOnClicked().Insert(ShowGroup);
		m_FactionButton = runtime.CreateButton(WidgetManager.Translate("#NIREAGM-AllPlayers"), "faction");
		m_FactionButton.SetFillWidth();
		m_FactionButton.GetOnClicked().Insert(ShowFaction);
		m_FreeButton = runtime.CreateButton(WidgetManager.Translate("#NIREAGM-FreeTeleport"), "free");
		m_FreeButton.SetFillWidth();
		m_FreeButton.GetOnClicked().Insert(StartFreeTeleport);
		options.AddChild(m_GroupButton);
		options.AddChild(m_FactionButton);
		options.AddChild(m_FreeButton);
		columns.AddChild(options);

		ref MUI_Panel divider = runtime.CreatePanel("divider");
		divider.SetWidth(1);
		divider.SetHeight(280);
		divider.SetRadius(0);
		divider.SetFill(Color.FromSRGBA(222, 113, 36, 125));
		columns.AddChild(divider);
		m_List = runtime.CreateScrollView("players");
		m_List.SetWidth(283);
		m_List.SetViewportHeight(280);
		m_List.SetGap(8);
		columns.AddChild(m_List);
		card.AddChild(columns);
		ref MUI_Button close = runtime.CreateButton(WidgetManager.Translate("#NIREAGM-Close"), "close");
		close.SetFillWidth();
		close.GetOnClicked().Insert(OnMUIBack);
		card.AddChild(close);
		overlay.AddChild(card);
		runtime.SetRoot(overlay);
		ShowGroup();
	}

	protected void ShowGroup()
	{
		if (m_bWaiting)
			return;
		m_bFactionScope = false;
		m_GroupButton.MakeAccent();
		m_FactionButton.MakeDefault();
		PopulatePlayers();
	}

	protected void ShowFaction()
	{
		if (m_bWaiting)
			return;
		m_bFactionScope = true;
		m_GroupButton.MakeDefault();
		m_FactionButton.MakeAccent();
		PopulatePlayers();
	}

	protected void PopulatePlayers()
	{
		MUI_Runtime runtime = GetRuntime();
		if (!runtime || !m_List)
			return;
		m_List.ClearChildren();
		m_List.SetScrollY(0);
		ref array<int> players = new array<int>();
		GetGame().GetPlayerManager().GetPlayers(players);
		foreach (int playerID : players)
		{
			if (!NIRE_TeleportPlayers.IsTargetInScope(m_iSourcePlayerID, playerID, m_bFactionScope))
				continue;
			ref NIRE_TeleportTargetButton button = new NIRE_TeleportTargetButton();
			runtime.Adopt(button);
			button.m_iPlayerID = playerID;
			button.m_Dialog = this;
			string name = GetGame().GetPlayerManager().GetPlayerName(playerID);
			string leader = NIRE_TeleportPlayers.GetLeaderLabel(playerID, NIRE_TeleportPlayers.GetGroup(playerID));
			if (!leader.IsEmpty())
			{
				name += " [" + leader + "]";
				button.GetStyle().m_Text = Color.FromSRGBA(255, 215, 0, 255);
			}
			button.SetText(name);
			button.SetFillWidth();
			button.SetEnabled(playerID != m_iSourcePlayerID);
			m_List.AddChild(button);
		}
		if (m_List.GetChildCount() == 0)
		{
			ref MUI_Label empty = runtime.CreateLabel(WidgetManager.Translate("#NIREAGM-NoPlayers"), "empty");
			m_List.AddChild(empty);
		}
	}

	void SelectPlayer(int playerID)
	{
		if (m_bWaiting)
			return;
		SCR_PlayersManagerEditorComponent players = SCR_PlayersManagerEditorComponent.Cast(SCR_BaseEditorComponent.GetInstance(SCR_PlayersManagerEditorComponent));
		if (!players)
		{
			m_Message.SetText(WidgetManager.Translate("#NIREAGM-ConnectionMissing"));
			return;
		}
		m_bWaiting = true;
		m_Message.SetText(WidgetManager.Translate("#NIREAGM-TeleportWaiting"));
		players.NIRE_RequestTeleport(m_iSourcePlayerID, playerID, m_bFactionScope);
	}

	protected void StartFreeTeleport()
	{
		if (m_bWaiting)
			return;
		NIRE_FreeTeleport.Arm(m_iSourcePlayerID);
		Close();
		SCR_HintManagerComponent.ShowCustomHint(WidgetManager.Translate("#NIREAGM-FreeTeleportHint"), WidgetManager.Translate("#NIREAGM-FreeTeleport"), 5);
	}

	void OnTeleportResult(int sourceID, string error)
	{
		if (sourceID != m_iSourcePlayerID)
			return;
		m_bWaiting = false;
		if (error.IsEmpty())
			Close();
		else
		{
			m_Message.SetText(WidgetManager.Translate(error));
			PopulatePlayers();
		}
	}
}
