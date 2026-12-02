modded enum ChimeraMenuPreset
{
	NIRE_Comments
}

class NIRE_CommentSelectButton : MUI_Button
{
	RplId m_CommentID;
	NIRE_CommentsDialog m_Dialog;
	int m_iPriority;

	override void OnClicked()
	{
		super.OnClicked();
		if (m_Dialog)
			m_Dialog.SelectComment(m_CommentID);
	}
	override void PaintForeground(MUI_RenderSurface surface)
	{
		super.PaintForeground(surface);
		surface.FillRect(DrawX() + 2, DrawY() + 8, 3, 22, MUI_ColorUtil.Fade(NIRE_WorldComments.PriorityColor(m_iPriority), GetDrawOpacity()), 1);
	}
}

class NIRE_CommentsDialog : MUI_MenuBase
{
	protected static bool s_bCreate;
	protected static vector s_vPosition;
	protected static RplId s_EditID;
	protected bool m_bCreate;
	protected bool m_bWaiting;
	protected bool m_bConfirmDelete;
	protected vector m_vPosition;
	protected int m_iPriority = 1;
	protected int m_iRevision = -1;
	protected RplId m_SelectedID;
	protected RplId m_EditID;
	protected string m_sInitialText;
	protected Widget m_PriorityRoot;
	protected ref MUI_Panel m_PriorityHost;
	protected ref MUI_TextField m_Text;
	protected ref MUI_Label m_Message;
	protected ref MUI_Label m_Detail;
	protected ref MUI_ScrollView m_List;
	protected XComboBoxWidget m_Priority;
	protected ref MUI_Button m_Save;
	protected ref MUI_Button m_Delete;
	protected ref MUI_Button m_Focus;

	static void Open(bool create = false, vector position = vector.Zero)
	{
		s_bCreate = create;
		s_vPosition = position;
		s_EditID = RplId.Invalid();
		Show();
	}

	static void OpenForEdit(NIRE_WorldCommentComponent comment)
	{
		if (!comment || comment.HasEntityFlag(EEditableEntityFlag.NON_INTERACTIVE))
			return;
		s_bCreate = true;
		s_vPosition = comment.GetOwner().GetOrigin();
		s_EditID = Replication.FindItemId(comment);
		Show();
	}

	protected static void Show()
	{
		if (!NIRE_WorldComments.CanManage(SCR_EditorManagerEntity.GetInstance()) || GetGame().GetMenuManager().FindMenuByPreset(ChimeraMenuPreset.NIRE_Comments))
			return;
		NIRE_FreeTeleport.Cancel();
		if (!GetGame().GetMenuManager().OpenMenu(ChimeraMenuPreset.NIRE_Comments))
			SCR_HintManagerComponent.ShowCustomHint(WidgetManager.Translate("#NIREAGM-CommentMenuFailed"), WidgetManager.Translate("#NIREAGM-Comments"), 5);
	}

	override void OnMenuOpen()
	{
		m_bCreate = s_bCreate;
		m_vPosition = s_vPosition;
		m_EditID = s_EditID;
		m_SelectedID = RplId.Invalid();
		m_iPriority = 1;
		m_sInitialText = string.Empty;
		m_bWaiting = false;
		m_bConfirmDelete = false;
		m_iRevision = -1;
		NIRE_WorldCommentComponent comment = NIRE_WorldCommentComponent.Cast(Replication.FindItem(m_EditID));
		if (comment)
		{
			m_iPriority = comment.GetPriority();
			m_sInitialText = comment.GetComment();
		}
		super.OnMenuOpen();
		if (m_bCreate && GetRootWidget())
		{
			m_PriorityRoot = GetGame().GetWorkspace().CreateWidgets("{B7D10E0000000630}UI/layouts/NIRE_CommentPriority.layout", GetRootWidget());
			if (m_PriorityRoot)
				m_Priority = XComboBoxWidget.Cast(m_PriorityRoot.FindAnyWidget("Priority"));
			if (!m_Priority)
			{
				m_Save.SetEnabled(false);
				m_Message.SetText(WidgetManager.Translate("#NIREAGM-PriorityLoadFailed"));
				return;
			}
			for (int priority = 0; priority < 3; priority++)
				m_Priority.AddItem(NIRE_WorldComments.PriorityName(priority));
			m_Priority.SetCurrentItem(m_iPriority);
		}
	}

	override void BuildUI(notnull MUI_Runtime runtime)
	{
		ref MUI_ThemeData theme = MUI_ThemeData.CreateUplink();
		theme.Panel = Color.FromSRGBA(13, 21, 33, 255);
		theme.PanelAlt = Color.FromSRGBA(20, 32, 47, 255);
		theme.Field = Color.FromSRGBA(8, 16, 27, 255);
		theme.Accent = Color.FromSRGBA(53, 198, 181, 255);
		theme.AccentDark = Color.FromSRGBA(18, 86, 91, 255);
		theme.Text = Color.FromSRGBA(235, 243, 250, 255);
		theme.TextMuted = Color.FromSRGBA(145, 167, 190, 255);
		theme.Cyan = theme.Accent;
		theme.Button = Color.FromSRGBA(23, 38, 55, 255);
		theme.ButtonHover = Color.FromSRGBA(33, 57, 76, 255);
		theme.Border = Color.FromSRGBA(48, 72, 93, 255);
		runtime.SetTheme(theme);

		ref MUI_Panel overlay = runtime.CreatePanel("comments_overlay");
		overlay.MakeOverlay();
		ref MUI_Card card = runtime.CreateCard("comments");
		card.SetWidth(1000);
		card.SetPadding(24);
		card.SetGap(12);
		card.SetAlign(0.5, 0.5);
		ref MUI_Label eyebrow = runtime.CreateLabel(WidgetManager.Translate("#NIREAGM-CommentsEyebrow"), "eyebrow");
		eyebrow.SetFontSize(12);
		eyebrow.SetColor(theme.Accent);
		card.AddChild(eyebrow);
		string heading = WidgetManager.Translate("#NIREAGM-CommentList");
		if (m_bCreate)
			heading = WidgetManager.Translate("#NIREAGM-CommentPlace");
		if (m_EditID.IsValid())
			heading = WidgetManager.Translate("#NIREAGM-CommentEdit");
		ref MUI_Label title = runtime.CreateLabel(heading, "title");
		title.SetFontSize(26);
		title.SetBold(true);
		card.AddChild(title);
		m_Message = runtime.CreateLabel(WidgetManager.Translate("#NIREAGM-CommentShared"), "message");
		m_Message.SetMuted(true);
		card.AddChild(m_Message);

		if (m_bCreate)
		{
			ref MUI_Label location = runtime.CreateLabel(NIRE_WorldComments.Location(m_vPosition), "location");
			card.AddChild(location);
			m_Text = runtime.CreateTextField(WidgetManager.Translate("#NIREAGM-CommentField"), "comment_text");
			m_Text.SetFillWidth();
			card.AddChild(m_Text);
			m_Text.SetText(m_sInitialText);
			ref MUI_Label priorityLabel = runtime.CreateLabel(WidgetManager.Translate("#NIREAGM-Priority"), "priority_label");
			priorityLabel.SetMuted(true);
			card.AddChild(priorityLabel);
			m_PriorityHost = runtime.CreatePanel("priority_host");
			m_PriorityHost.SetWidth(220);
			m_PriorityHost.SetHeight(36);
			m_PriorityHost.SetFill(theme.Field);
			card.AddChild(m_PriorityHost);
			string saveLabel = WidgetManager.Translate("#NIREAGM-CommentPlace");
			if (m_EditID.IsValid())
				saveLabel = WidgetManager.Translate("#NIREAGM-SaveChanges");
			m_Save = runtime.CreateButton(saveLabel, "save");
			m_Save.MakeAccent();
			m_Save.SetFillWidth();
			m_Save.GetOnClicked().Insert(CreateComment);
			card.AddChild(m_Save);
		}
		else
		{
			ref MUI_Label columns = runtime.CreateLabel(WidgetManager.Translate("#NIREAGM-CommentColumns"), "columns");
			columns.SetFontSize(12);
			columns.SetMuted(true);
			card.AddChild(columns);
			m_List = runtime.CreateScrollView("comments_list");
			m_List.SetFillWidth();
			m_List.SetViewportHeight(320);
			m_List.SetGap(8);
			card.AddChild(m_List);
			m_Detail = runtime.CreateLabel(WidgetManager.Translate("#NIREAGM-CommentSelectHint"), "detail");
			m_Detail.SetWidth(952);
			m_Detail.SetFontSize(14);
			card.AddChild(m_Detail);
			ref MUI_Row actions = runtime.CreateRow("actions");
			actions.SetGap(12);
			m_Focus = runtime.CreateButton(WidgetManager.Translate("#NIREAGM-GoToPosition"), "focus");
			m_Focus.SetWidth(470);
			m_Focus.SetEnabled(false);
			m_Focus.GetOnClicked().Insert(FocusComment);
			actions.AddChild(m_Focus);
			m_Delete = runtime.CreateButton(WidgetManager.Translate("#NIREAGM-Delete"), "delete");
			m_Delete.SetWidth(470);
			m_Delete.SetEnabled(false);
			m_Delete.GetOnClicked().Insert(DeleteComment);
			actions.AddChild(m_Delete);
			card.AddChild(actions);
		}
		ref MUI_Button close = runtime.CreateButton(WidgetManager.Translate("#NIREAGM-Close"), "close");
		close.SetFillWidth();
		close.GetOnClicked().Insert(OnMUIBack);
		card.AddChild(close);
		overlay.AddChild(card);
		runtime.SetRoot(overlay);
		if (!m_bCreate)
			Populate();
	}

	protected void Populate()
	{
		if (!m_List || !GetRuntime())
			return;
		m_iRevision = NIRE_WorldCommentComponent.GetRevision();
		m_List.ClearChildren();
		ref array<NIRE_WorldCommentComponent> comments = new array<NIRE_WorldCommentComponent>();
		NIRE_WorldCommentComponent.GetComments(comments);
		int rowIndex;
		for (int priority = 2; priority >= 0; priority--)
		{
			foreach (NIRE_WorldCommentComponent comment : comments)
			{
				if (comment.GetPriority() != priority)
					continue;
				ref MUI_Panel entry = GetRuntime().CreatePanel("comment_entry_" + rowIndex);
				entry.SetFillWidth();
				entry.SetPadding(10);
				entry.SetGap(4);
				ref NIRE_CommentSelectButton button = new NIRE_CommentSelectButton();
				GetRuntime().Adopt(button);
				button.m_Dialog = this;
				button.m_iPriority = priority;
				button.m_CommentID = Replication.FindItemId(comment);
				button.SetFillWidth();
				button.SetText(comment.GetDisplayName());
				entry.AddChild(button);
				ref MUI_Label metadata = GetRuntime().CreateLabel(comment.GetCreator() + "  ·  " + NIRE_WorldComments.Location(comment.GetOwner().GetOrigin()), "comment_meta_" + rowIndex);
				metadata.SetFontSize(13);
				metadata.SetMuted(true);
				entry.AddChild(metadata);
				m_List.AddChild(entry);
				rowIndex++;
			}
		}
		if (comments.IsEmpty())
		{
			ref MUI_Label empty = GetRuntime().CreateLabel(WidgetManager.Translate("#NIREAGM-CommentsEmpty"), "empty");
			empty.SetMuted(true);
			m_List.AddChild(empty);
		}
		if (m_SelectedID.IsValid())
			SelectComment(m_SelectedID);
	}

	void SelectComment(RplId id)
	{
		m_SelectedID = id;
		m_bConfirmDelete = false;
		NIRE_WorldCommentComponent comment = NIRE_WorldCommentComponent.Cast(Replication.FindItem(id));
		bool valid = comment != null;
		m_Focus.SetEnabled(valid && !m_bWaiting);
		m_Delete.SetEnabled(valid && !m_bWaiting);
		m_Delete.SetText(WidgetManager.Translate("#NIREAGM-Delete"));
		if (valid)
			m_Detail.SetText(comment.GetCreator() + " · " + NIRE_WorldComments.Location(comment.GetOwner().GetOrigin()));
		else
			m_Detail.SetText(WidgetManager.Translate("#NIREAGM-CommentGone"));
	}

	protected void CreateComment()
	{
		if (m_bWaiting || !m_Priority)
			return;
		m_iPriority = m_Priority.GetCurrentItem();
		string text = m_Text.GetText();
		text.TrimInPlace();
		if (!NIRE_WorldComments.IsValidText(text, m_iPriority))
		{
			m_Message.SetText(WidgetManager.Translate("#NIREAGM-CommentRules"));
			return;
		}
		SCR_PlayersManagerEditorComponent players = SCR_PlayersManagerEditorComponent.Cast(SCR_BaseEditorComponent.GetInstance(SCR_PlayersManagerEditorComponent));
		if (!players)
		{
			m_Message.SetText(WidgetManager.Translate("#NIREAGM-ConnectionMissing"));
			return;
		}
		m_bWaiting = true;
		m_Save.SetEnabled(false);
		m_Message.SetText(WidgetManager.Translate("#NIREAGM-CommentPlacing"));
		m_Priority.SetEnabled(false);
		if (m_EditID.IsValid())
			players.NIRE_UpdateComment(m_EditID, text, m_iPriority);
		else
			players.NIRE_CreateComment(m_vPosition, text, m_iPriority);
	}

	protected void DeleteComment()
	{
		if (m_bWaiting || !m_SelectedID.IsValid())
			return;
		if (!m_bConfirmDelete)
		{
			m_bConfirmDelete = true;
			m_Delete.SetText(WidgetManager.Translate("#NIREAGM-DeleteConfirm"));
			m_Message.SetText(WidgetManager.Translate("#NIREAGM-CommentDeleteConfirm"));
			return;
		}
		SCR_PlayersManagerEditorComponent players = SCR_PlayersManagerEditorComponent.Cast(SCR_BaseEditorComponent.GetInstance(SCR_PlayersManagerEditorComponent));
		if (!players)
		{
			m_Message.SetText(WidgetManager.Translate("#NIREAGM-ConnectionMissing"));
			return;
		}
		m_bWaiting = true;
		m_Delete.SetEnabled(false);
		m_Focus.SetEnabled(false);
		players.NIRE_DeleteComment(m_SelectedID);
	}

	protected void FocusComment()
	{
		NIRE_WorldCommentComponent comment = NIRE_WorldCommentComponent.Cast(Replication.FindItem(m_SelectedID));
		SCR_CameraEditorComponent camera = SCR_CameraEditorComponent.Cast(SCR_BaseEditorComponent.GetInstance(SCR_CameraEditorComponent));
		if (!comment || !camera || !camera.GetCamera())
			return;
		SCR_TeleportToCursorManualCameraComponent teleport = SCR_TeleportToCursorManualCameraComponent.Cast(camera.GetCamera().FindCameraComponent(SCR_TeleportToCursorManualCameraComponent));
		if (!teleport)
			return;
		teleport.TeleportCamera(comment.GetOwner().GetOrigin(), true, false);
		Close();
	}

	void OnResult(string error)
	{
		m_bWaiting = false;
		if (m_bCreate)
		{
			if (error.IsEmpty())
			{
				Close();
				return;
			}
			m_Save.SetEnabled(m_Priority != null);
			if (m_Priority)
				m_Priority.SetEnabled(true);
		}
		else
		{
			SelectComment(m_SelectedID);
			Populate();
		}
		if (error.IsEmpty())
			m_Message.SetText(WidgetManager.Translate("#NIREAGM-CommentDeleted"));
		else
			m_Message.SetText(WidgetManager.Translate(error));
	}

	override void OnMenuUpdate(float tDelta)
	{
		super.OnMenuUpdate(tDelta);
		if (!NIRE_WorldComments.CanManage(SCR_EditorManagerEntity.GetInstance()))
		{
			Close();
			return;
		}
		if (m_PriorityRoot && m_PriorityHost)
		{
			MUI_Rect rect = m_PriorityHost.GetWorldRect();
			FrameSlot.SetPos(m_PriorityRoot, rect.m_fX, rect.m_fY);
			FrameSlot.SetSize(m_PriorityRoot, rect.m_fW, rect.m_fH);
		}
		if (m_EditID.IsValid() && !Replication.FindItem(m_EditID))
		{
			m_Save.SetEnabled(false);
			m_Message.SetText(WidgetManager.Translate("#NIREAGM-CommentDeletedMeanwhile"));
		}
		if (!m_bCreate && m_iRevision != NIRE_WorldCommentComponent.GetRevision())
			Populate();
	}

	override void OnMenuClose()
	{
		m_Priority = null;
		m_PriorityRoot = null;
		super.OnMenuClose();
	}
}
