modded enum ChimeraMenuPreset
{
	NIRE_PlayerInventory
}

// Reuses the installed inventory menu and layout without possessing the target character.
class NIRE_PlayerInventoryMenu : SCR_InventoryMenuUI
{
	protected static int s_iTargetPlayerID;
	protected int m_iTargetPlayerID;
	protected RplId m_TargetCharacterID;
	protected bool m_bNIREClosing;
	protected bool m_bNIREReady;
	protected bool m_bNIREWaiting = true;
	protected Widget m_NIREActions;
	protected TextWidget m_NIREStatus;
	protected RplId m_NIRESelectedID;
	protected bool m_bNIRERemovalConfirmed;

	static void OpenForPlayer(int playerID)
	{
		NIRE_FreeTeleport.Cancel();
		SCR_EditorManagerEntity editor = SCR_EditorManagerEntity.GetInstance();
		if (!NIRE_InventoryEditing.CanEdit(editor))
		{
			SCR_HintManagerComponent.ShowCustomHint(WidgetManager.Translate("#NIREAGM-InvAccessDenied"), WidgetManager.Translate("#NIREAGM-EditInventory"), 5);
			return;
		}
		if (!NIRE_InventoryEditing.GetInventory(playerID))
		{
			SCR_HintManagerComponent.ShowCustomHint(WidgetManager.Translate("#NIREAGM-InvMenuUnavailable"), WidgetManager.Translate("#NIREAGM-EditInventory"), 5);
			return;
		}
		s_iTargetPlayerID = playerID;
		MenuBase menu = GetGame().GetMenuManager().OpenMenu(ChimeraMenuPreset.NIRE_PlayerInventory);
		if (!menu)
			SCR_HintManagerComponent.ShowCustomHint(WidgetManager.Translate("#NIREAGM-InvVanillaFailed"), WidgetManager.Translate("#NIREAGM-EditInventory"), 5);
	}

	static NIRE_PlayerInventoryMenu GetNIREMenu()
	{
		return NIRE_PlayerInventoryMenu.Cast(GetGame().GetMenuManager().FindMenuByPreset(ChimeraMenuPreset.NIRE_PlayerInventory));
	}

	int GetTargetPlayerID() { return m_iTargetPlayerID; }
	RplId GetTargetCharacterID() { return m_TargetCharacterID; }
	bool IsNIREReady() { return m_bNIREReady; }

	protected override bool Init()
	{
		m_iTargetPlayerID = s_iTargetPlayerID;
		m_TargetCharacterID = NIRE_InventoryEditing.GetCharacterID(m_iTargetPlayerID);
		m_widget = GetRootWidget();
		m_Player = NIRE_TeleportPlayers.GetCharacter(m_iTargetPlayerID);
		if (!m_widget || !m_Player || !m_TargetCharacterID.IsValid())
			return false;

		Widget loading = m_widget.FindAnyWidget("LoadingOverlay");
		if (loading)
		{
			loading.SetVisible(true);
			m_LoadingOverlay = SCR_LoadingOverlay.Cast(loading.FindHandler(SCR_LoadingOverlay));
		}
		ChimeraWorld world = ChimeraWorld.CastFrom(m_Player.GetWorld());
		if (!world)
			return false;
		m_pPreviewManager = world.GetItemPreviewManager();
		if (!m_pPreviewManager)
		{
			Resource preview = Resource.Load(m_ItemPreviewManagerPrefab);
			if (preview && preview.IsValid())
				GetGame().SpawnEntityPrefabLocal(preview, world);
			m_pPreviewManager = world.GetItemPreviewManager();
		}
		m_CharController = SCR_CharacterControllerComponent.Cast(m_Player.GetCharacterController());
		if (!m_CharController || m_CharController.GetLifeState() != ECharacterLifeState.ALIVE)
			return false;
		m_InventoryManager = SCR_InventoryStorageManagerComponent.Cast(m_Player.FindComponent(SCR_InventoryStorageManagerComponent));
		m_StorageManager = SCR_CharacterInventoryStorageComponent.Cast(m_Player.FindComponent(SCR_CharacterInventoryStorageComponent));
		if (!m_InventoryManager || !m_StorageManager)
			return false;
		m_pWeaponStorageComp = EquipedWeaponStorageComponent.Cast(m_StorageManager.GetWeaponStorage());
		if (!m_pWeaponStorageComp)
			return false;

		m_CharController.m_OnLifeStateChanged.Insert(LifeStateChanged);
		SCR_BaseGameMode gameMode = SCR_BaseGameMode.Cast(GetGame().GetGameMode());
		if (gameMode)
			gameMode.GetOnControllableDeleted().Insert(OnControllableDeleted);
		m_InventoryManager.m_OnItemAddedInvoker.Insert(OnItemAddedListener);
		m_InventoryManager.m_OnItemRemovedInvoker.Insert(OnItemRemovedListener);
		Widget footer = m_widget.FindAnyWidget("Footer");
		if (footer)
			m_pNavigationBar = SCR_NavigationBarUI.Cast(footer.FindHandler(SCR_NavigationBarUI));

		// Keep the native empty/loot navigation handler, but never change the target's vicinity radius or item of interest.
		m_pVicinity = SCR_CharacterVicinityComponent.Cast(m_Player.FindComponent(SCR_CharacterVicinityComponent));
		m_wStoragesContainer = GridLayoutWidget.Cast(m_widget.FindAnyWidget("StorageGrid"));
		m_wTotalWeightText = TextWidget.Cast(m_widget.FindAnyWidget("TotalWeightText"));
		m_wDragDropContainer = FrameWidget.Cast(m_widget.FindAnyWidget("DragDropContainer"));
		if (m_wDragDropContainer)
		{
			m_pDragDropFrameSlotUI = SCR_SlotUIComponent.Cast(m_wDragDropContainer.FindHandler(SCR_SlotUIComponent));
			m_pDragDropPreviewImage = ItemPreviewWidget.Cast(m_wDragDropContainer.FindAnyWidget("item"));
		}
		m_wAttachmentPointsContainer = m_widget.FindAnyWidget("AttachmentPoints");
		m_bNIREReady = true;
		return true;
	}

	override void OnMenuOpen()
	{
		super.OnMenuOpen();
		if (!m_bNIREReady || m_bNIREClosing)
			return;
		m_NIREActions = GetGame().GetWorkspace().CreateWidgets("{B7D10E0000000402}UI/layouts/NIRE_InventoryActions.layout", m_widget);
		if (m_NIREActions)
		{
			m_NIREStatus = TextWidget.Cast(m_NIREActions.FindAnyWidget("Status"));
			TextWidget title = TextWidget.Cast(m_NIREActions.FindAnyWidget("TargetName"));
			if (title)
				title.SetText(WidgetManager.Translate("#NIREAGM-InventoryOf", GetGame().GetPlayerManager().GetPlayerName(m_iTargetPlayerID)));
			m_NIREActions.AddHandler(new NIRE_InventoryActionsHandler(this));
		}
		SCR_PlayersManagerEditorComponent players = SCR_PlayersManagerEditorComponent.Cast(SCR_BaseEditorComponent.GetInstance(SCR_PlayersManagerEditorComponent));
		if (players)
			players.NIRE_RequestInventory(m_iTargetPlayerID);
	}

	override bool SetOpenStorage() { return false; }

	override void ShowVicinity(bool compact = false)
	{
		super.ShowVicinity(compact);
		Widget loot = m_widget.FindAnyWidget("StorageLootSlot");
		if (loot)
			loot.SetVisible(false);
	}

	override void OnMenuUpdate(float tDelta)
	{
		if (m_bNIREClosing || !m_bNIREReady)
			return;
		if (!NIRE_InventoryEditing.CanEdit(SCR_EditorManagerEntity.GetInstance()) || !NIRE_InventoryEditing.GetInventory(m_iTargetPlayerID) || NIRE_InventoryEditing.GetCharacterID(m_iTargetPlayerID) != m_TargetCharacterID)
		{
			SCR_HintManagerComponent.ShowCustomHint(WidgetManager.Translate("#NIREAGM-InvTargetGone"), WidgetManager.Translate("#NIREAGM-EditInventory"), 5);
			Action_CloseInventory();
			return;
		}
		super.OnMenuUpdate(tDelta);
	}

	// Remote edits must use the GM server requests, never the normal owner's inventory actions.
	override void Action_DragDown() {}
	protected override void Action_EquipItem() {}
	protected override void Action_UseItem() {}
	protected override void Action_MoveBetween() {}
	protected override void Action_SelectItem() { NIRE_SelectItem(); }

	override void OnAction(SCR_InputButtonComponent comp, string action, SCR_InventoryStorageBaseUI pParentStorage = null, int traverseStorageIndex = -1)
	{
		switch (action)
		{
			case "Inventory":
			case "InventoryEscape":
				Action_CloseInventory();
				return;
			case "Inventory_OpenStorage":
			case "Inventory_OpenNewStorage":
			case "Inventory_StepBack":
			case "Inventory_Inspect":
			case "Inventory_Deselect":
				super.OnAction(comp, action, pParentStorage, traverseStorageIndex);
				return;
			case "Inventory_Select":
				NIRE_SelectItem();
				if (m_pFocusedSlotUI && m_pFocusedSlotUI.GetSlotedItemFunction() == ESlotFunction.TYPE_STORAGE)
					super.OnAction(comp, "Inventory_OpenStorage", pParentStorage, traverseStorageIndex);
				return;
		}
	}

	override void NavigationBarUpdate()
	{
		if (!m_pNavigationBar)
			return;
		m_pNavigationBar.SetAllButtonEnabled(false);
		m_pNavigationBar.SetButtonEnabled(BUTTON_BACK, true);
		if (!m_pFocusedSlotUI || !m_pFocusedSlotUI.GetInventoryItemComponent())
			return;
		IEntity item = m_pFocusedSlotUI.GetInventoryItemComponent().GetOwner();
		m_pNavigationBar.SetButtonEnabled(BUTTON_INSPECT, item && CanInspectItemInInventory(item, m_pFocusedSlotUI.GetInventoryItemComponent()));
		m_pNavigationBar.SetButtonEnabled(BUTTON_SELECT, item != null);
		bool container = m_pFocusedSlotUI.GetSlotedItemFunction() == ESlotFunction.TYPE_STORAGE;
		m_pNavigationBar.SetButtonEnabled(BUTTON_OPEN_STORAGE, container);
		m_pNavigationBar.SetButtonEnabled(BUTTON_OPEN_NEW_CONTAINER, container);
		m_pNavigationBar.SetButtonEnabled(BUTTON_STEP_BACK, true);
	}


	protected void NIRE_SelectItem()
	{
		if (m_bNIREWaiting)
			return;
		if (!m_pFocusedSlotUI || !m_pFocusedSlotUI.GetInventoryItemComponent())
			return;
		IEntity item = m_pFocusedSlotUI.GetInventoryItemComponent().GetOwner();
		if (!NIRE_InventoryEditing.OwnsItem(m_InventoryManager, item))
			return;
		RplComponent replication = RplComponent.Cast(item.FindComponent(RplComponent));
		if (!replication)
			return;
		m_NIRESelectedID = replication.Id();
		m_bNIRERemovalConfirmed = false;
		if (m_NIREStatus)
			m_NIREStatus.SetText(WidgetManager.Translate("#NIREAGM-InvSelected", WidgetManager.Translate(NIRE_InventoryEditing.GetItemName(item))));
	}

	void RemoveSelectedItem()
	{
		if (m_bNIREWaiting || !m_NIRESelectedID.IsValid())
			return;
		if (!m_bNIRERemovalConfirmed)
		{
			m_bNIRERemovalConfirmed = true;
			if (m_NIREStatus)
				m_NIREStatus.SetText(WidgetManager.Translate("#NIREAGM-InvConfirmRemove"));
			return;
		}
		SCR_PlayersManagerEditorComponent players = SCR_PlayersManagerEditorComponent.Cast(SCR_BaseEditorComponent.GetInstance(SCR_PlayersManagerEditorComponent));
		if (!players)
			return;
		m_bNIREWaiting = true;
		players.NIRE_RequestInventoryChange(m_iTargetPlayerID, m_TargetCharacterID, string.Empty, m_NIRESelectedID, false);
	}

	void OpenItemPicker()
	{
		if (!m_bNIREWaiting && m_bNIREReady)
			NIRE_InventoryEditorDialog.OpenForPlayer(m_iTargetPlayerID);
	}

	void ChangeQuantity(IEntity item, int delta)
	{
		if (m_bNIREWaiting || !NIRE_InventoryEditing.IsQuantityEditable(item) || !NIRE_InventoryEditing.OwnsItem(m_InventoryManager, item))
			return;
		RplComponent replication = RplComponent.Cast(item.FindComponent(RplComponent));
		SCR_PlayersManagerEditorComponent players = SCR_PlayersManagerEditorComponent.Cast(SCR_BaseEditorComponent.GetInstance(SCR_PlayersManagerEditorComponent));
		if (!replication || !players)
			return;
		m_bNIREWaiting = true;
		if (m_NIREStatus)
			m_NIREStatus.SetText(WidgetManager.Translate("#NIREAGM-InvProcessing"));
		players.NIRE_RequestInventoryQuantity(m_iTargetPlayerID, m_TargetCharacterID, replication.Id(), delta);
	}

	void OnInventorySnapshot(int playerID, RplId characterID, NIRE_EInventoryResult result)
	{
		if (playerID != m_iTargetPlayerID)
			return;
		m_bNIREWaiting = false;
		m_bNIRERemovalConfirmed = false;
		if (characterID != m_TargetCharacterID || result == NIRE_EInventoryResult.ACCESS_DENIED || result == NIRE_EInventoryResult.TARGET_UNAVAILABLE)
		{
			SCR_HintManagerComponent.ShowCustomHint(NIRE_InventoryEditing.GetResultText(result), WidgetManager.Translate("#NIREAGM-EditInventory"), 5);
			Action_CloseInventory();
			return;
		}
		if (m_NIREStatus)
			m_NIREStatus.SetText(NIRE_InventoryEditing.GetResultText(result));
		if (result != NIRE_EInventoryResult.SUCCESS)
			SCR_HintManagerComponent.ShowCustomHint(NIRE_InventoryEditing.GetResultText(result), WidgetManager.Translate("#NIREAGM-EditInventory"), 5);
		// Slot/stack refresh remains driven by the native replicated item invokers.
	}

	protected override void Action_CloseInventory()
	{
		if (m_bNIREClosing)
			return;
		m_bNIREClosing = true;
		GetGame().GetMenuManager().CloseMenuByPreset(ChimeraMenuPreset.NIRE_InventoryEditor);
		Close();
	}

	override void OnMenuClose()
	{
		GetGame().GetMenuManager().CloseMenuByPreset(ChimeraMenuPreset.NIRE_InventoryEditor);
		GetGame().GetInputManager().RemoveActionListener("Inventory_Drag", EActionTrigger.DOWN, Action_DragDown);
		GetGame().GetInputManager().RemoveActionListener("Inventory", EActionTrigger.DOWN, Action_CloseInventory);
		GetGame().OnInputDeviceIsGamepadInvoker().Remove(OnInputDeviceIsGamepad);
		if (m_CharController)
			m_CharController.m_OnLifeStateChanged.Remove(LifeStateChanged);
		SCR_BaseGameMode gameMode = SCR_BaseGameMode.Cast(GetGame().GetGameMode());
		if (gameMode)
			gameMode.GetOnControllableDeleted().Remove(OnControllableDeleted);
		if (m_InventoryManager)
		{
			m_InventoryManager.m_OnItemAddedInvoker.Remove(OnItemAddedListener);
			m_InventoryManager.m_OnItemRemovedInvoker.Remove(OnItemRemovedListener);
		}
		if (m_pNavigationBar)
			m_pNavigationBar.m_OnAction.Remove(OnAction);
		if (m_CharDamageManager)
		{
			SCR_CharacterBloodHitZone blood = m_CharDamageManager.GetBloodHitZone();
			if (blood)
				blood.GetOnDamageStateChanged().Remove(OnDamageStateChanged);
			m_CharDamageManager.GetOnDamageEffectAdded().Remove(OnDamageStateChanged);
			m_CharDamageManager.GetOnDamageEffectRemoved().Remove(OnDamageStateChanged);
			m_CharDamageManager.GetOnDamageStateChanged().Remove(OnDamageStateChanged);
		}
		if (m_PlayerRenderAttributes)
			m_PlayerRenderAttributes.ResetDeltaRotation();
		if (m_pCharacterWidgetHelper)
			m_pCharacterWidgetHelper.Destroy();
		m_pCharacterWidgetHelper = null;
		HideItemInfo();
		HideDamageInfo();
		if (m_pItemInfo)
			m_pItemInfo.Destroy();
		if (m_pDamageInfo)
			m_pDamageInfo.Destroy();
		m_pItemInfo = null;
		m_pDamageInfo = null;
		m_bNIREReady = false;
		super.OnMenuClose();
	}
}

class NIRE_InventoryActionsHandler : ScriptedWidgetEventHandler
{
	protected NIRE_PlayerInventoryMenu m_Menu;
	void NIRE_InventoryActionsHandler(NIRE_PlayerInventoryMenu menu) { m_Menu = menu; }
	override bool OnClick(Widget w, int x, int y, int button)
	{
		if (button == 0 && w.GetName() == "AddItem")
		{
			m_Menu.OpenItemPicker();
			return true;
		}
		if (button == 0 && w.GetName() == "RemoveItem")
		{
			m_Menu.RemoveSelectedItem();
			return true;
		}
		return false;
	}
}
