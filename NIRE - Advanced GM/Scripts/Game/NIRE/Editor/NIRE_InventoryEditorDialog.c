modded enum ChimeraMenuPreset
{
	NIRE_InventoryEditor
}

enum NIRE_EInventoryCategory
{
	WEAPONS,
	AMMUNITION,
	CLOTHING,
	MEDICAL,
	EXPLOSIVES,
	EQUIPMENT
}

class NIRE_InventoryItemButton : MUI_Button
{
	NIRE_InventoryEditorDialog m_Dialog;
	ResourceName m_Prefab;
	override void OnClicked()
	{
		super.OnClicked();
		if (m_Dialog)
			m_Dialog.SelectItem(m_Prefab, GetText());
	}
}

class NIRE_InventoryCategoryButton : MUI_Button
{
	NIRE_InventoryEditorDialog m_Dialog;
	NIRE_EInventoryCategory m_Category;
	override void OnClicked()
	{
		super.OnClicked();
		if (m_Dialog)
			m_Dialog.SelectCategory(m_Category);
	}
}

// Item browser follows Inventory Boxes: arsenal categories, faction filter, search, preview and quantity.
class NIRE_InventoryEditorDialog : MUI_MenuBase
{
	protected static int s_iPlayerID;
	protected int m_iPlayerID;
	protected RplId m_CharacterID;
	protected bool m_bWaiting = true;
	protected bool m_bAvailable;
	protected ResourceName m_SelectedPrefab;
	protected NIRE_EInventoryCategory m_Category;
	protected int m_iFaction;
	protected ref MUI_Label m_Message;
	protected ref MUI_Label m_SelectedName;
	protected ref MUI_ScrollView m_CatalogList;
	protected ref MUI_TextField m_Search;
	protected ref MUI_TextField m_Quantity;
	protected ref MUI_Button m_Add;
	protected ref MUI_Button m_Faction;
	protected ref MUI_Panel m_PreviewHost;
	protected Widget m_PreviewRoot;
	protected ItemPreviewWidget m_Preview;
	protected ref array<SCR_EntityCatalogEntry> m_Entries = new array<SCR_EntityCatalogEntry>();
	protected ref array<string> m_FactionNames = {WidgetManager.Translate("#NIREAGM-AllFactions")};
	protected ref array<ref set<ResourceName>> m_FactionItems = new array<ref set<ResourceName>>();
	protected ref set<ResourceName> m_GeneralItems = new set<ResourceName>();

	static void OpenForPlayer(int playerID)
	{
		s_iPlayerID = playerID;
		MenuBase menu = GetGame().GetMenuManager().OpenMenu(ChimeraMenuPreset.NIRE_InventoryEditor);
		if (!menu)
			SCR_HintManagerComponent.ShowCustomHint(WidgetManager.Translate("#NIREAGM-AddItemFailed"), WidgetManager.Translate("#NIREAGM-AddItem"), 5);
	}

	override void OnMenuOpen()
	{
		m_iPlayerID = s_iPlayerID;
		NIRE_PlayerInventoryMenu parent = NIRE_PlayerInventoryMenu.GetNIREMenu();
		if (parent && parent.GetTargetPlayerID() == m_iPlayerID)
			m_CharacterID = parent.GetTargetCharacterID();
		else
			m_CharacterID = RplId.Invalid();
		super.OnMenuOpen();
		m_PreviewRoot = GetGame().GetWorkspace().CreateWidgets("{B7D10E0000000403}UI/layouts/NIRE_InventoryPreview.layout", GetRootWidget());
		if (m_PreviewRoot)
		{
			m_Preview = ItemPreviewWidget.Cast(m_PreviewRoot.FindAnyWidget("ItemPreview"));
			m_PreviewRoot.SetVisible(false);
		}
		SCR_PlayersManagerEditorComponent players = GetPlayers();
		if (players)
			players.NIRE_RequestInventory(m_iPlayerID);
		else if (m_Message)
			m_Message.SetText(WidgetManager.Translate("#NIREAGM-ConnectionMissing"));
	}

	override void BuildUI(notnull MUI_Runtime runtime)
	{
		ref MUI_ThemeData theme = MUI_ThemeData.CreateUplink();
		theme.Panel = Color.FromRGBA(17, 15, 18, 255);
		theme.Deep = Color.FromRGBA(7, 7, 10, 255);
		theme.DeepFrost = Color.FromRGBA(12, 11, 14, 250);
		theme.PanelAlt = Color.FromRGBA(25, 22, 27, 255);
		theme.Field = Color.FromRGBA(19, 18, 23, 255);
		theme.Accent = Color.FromRGBA(242, 116, 27, 255);
		theme.AccentDark = Color.FromRGBA(125, 54, 15, 255);
		theme.Cyan = theme.Accent;
		theme.Button = Color.FromRGBA(28, 24, 29, 255);
		theme.ButtonHover = Color.FromRGBA(58, 36, 27, 255);
		theme.ButtonPress = Color.FromRGBA(84, 43, 23, 255);
		theme.Border = Color.FromRGBA(89, 55, 34, 255);
		runtime.SetTheme(theme);

		ref MUI_Panel overlay = runtime.CreatePanel("item_picker_overlay");
		overlay.MakeOverlay();
		ref MUI_Card card = runtime.CreateCard("item_picker");
		card.SetWidth(1040);
		card.SetPadding(24);
		card.SetGap(12);
		card.SetAlign(0.5, 0.5);
		ref MUI_Row header = runtime.CreateRow("header");
		header.SetGap(12);
		ref NIRE_TeleportPumpkin pumpkin = new NIRE_TeleportPumpkin();
		runtime.Adopt(pumpkin);
		header.AddChild(pumpkin);
		ref MUI_Label title = runtime.CreateLabel(WidgetManager.Translate("#NIREAGM-AddItemTitle", GetGame().GetPlayerManager().GetPlayerName(m_iPlayerID)), "title");
		title.SetBold(true);
		title.SetFontSize(24);
		title.SetFillWidth();
		header.AddChild(title);
		card.AddChild(header);

		ref MUI_Row tabs = runtime.CreateRow("categories");
		tabs.SetGap(6);
		ref array<string> labels = {WidgetManager.Translate("#NIREAGM-CatWeapons"), WidgetManager.Translate("#NIREAGM-CatAmmo"), WidgetManager.Translate("#NIREAGM-CatClothing"), WidgetManager.Translate("#NIREAGM-CatMedical"), WidgetManager.Translate("#NIREAGM-CatExplosives"), WidgetManager.Translate("#NIREAGM-CatEquipment")};
		for (int i = 0; i < labels.Count(); i++)
		{
			ref NIRE_InventoryCategoryButton tab = new NIRE_InventoryCategoryButton();
			runtime.Adopt(tab);
			tab.m_Dialog = this;
			tab.m_Category = i;
			tab.SetText(labels[i]);
			tab.SetWidth(158);
			tabs.AddChild(tab);
		}
		card.AddChild(tabs);
		ref MUI_Row filters = runtime.CreateRow("filters");
		filters.SetGap(12);
		filters.SetHeight(74);
		m_Search = runtime.CreateTextField(WidgetManager.Translate("#NIREAGM-SearchItem"), "search");
		m_Search.SetWidth(720);
		m_Search.GetOnChanged().Insert(PopulateCatalog);
		filters.AddChild(m_Search);
		m_Faction = runtime.CreateButton(WidgetManager.Translate("#NIREAGM-AllFactions"), "faction");
		m_Faction.SetWidth(260);
		m_Faction.SetAlign(0, 1);
		m_Faction.GetOnClicked().Insert(NextFaction);
		filters.AddChild(m_Faction);
		card.AddChild(filters);

		ref MUI_Row body = runtime.CreateRow("body");
		body.SetGap(20);
		m_CatalogList = runtime.CreateScrollView("catalog_items");
		m_CatalogList.SetViewportHeight(320);
		m_CatalogList.SetWidth(712);
		body.AddChild(m_CatalogList);
		ref MUI_Panel previewColumn = runtime.CreatePanel("preview_column");
		previewColumn.SetFill(Color.FromInt(0));
		previewColumn.SetWidth(260);
		previewColumn.SetGap(8);
		m_PreviewHost = runtime.CreatePanel("preview_host");
		m_PreviewHost.SetWidth(260);
		m_PreviewHost.SetHeight(260);
		m_PreviewHost.SetFill(theme.Field);
		previewColumn.AddChild(m_PreviewHost);
		m_SelectedName = runtime.CreateLabel(WidgetManager.Translate("#NIREAGM-SelectItem"), "selected_name");
		m_SelectedName.SetFillWidth();
		previewColumn.AddChild(m_SelectedName);
		body.AddChild(previewColumn);
		card.AddChild(body);

		ref MUI_Row actions = runtime.CreateRow("actions");
		actions.SetGap(12);
		actions.SetHeight(74);
		m_Quantity = runtime.CreateTextField(WidgetManager.Translate("#NIREAGM-QuantityField"), "quantity");
		m_Quantity.SetWidth(180);
		m_Quantity.SetText("1");
		actions.AddChild(m_Quantity);
		m_Add = runtime.CreateButton(WidgetManager.Translate("#NIREAGM-Add"), "add");
		m_Add.MakeAccent();
		m_Add.SetWidth(380);
		m_Add.SetAlign(0, 1);
		m_Add.GetOnClicked().Insert(AddSelected);
		m_Add.SetEnabled(false);
		actions.AddChild(m_Add);
		ref MUI_Button close = runtime.CreateButton(WidgetManager.Translate("#NIREAGM-BackToInventory"), "close");
		close.SetWidth(408);
		close.SetAlign(0, 1);
		close.GetOnClicked().Insert(OnMUIBack);
		actions.AddChild(close);
		card.AddChild(actions);
		m_Message = runtime.CreateLabel(WidgetManager.Translate("#NIREAGM-InvCheckingAccess"), "message");
		m_Message.SetMuted(true);
		card.AddChild(m_Message);
		overlay.AddChild(card);
		runtime.SetRoot(overlay);
		NIRE_InventoryEditing.GetCatalogEntries(m_Entries);
		LoadFactions();
		PopulateCatalog();
	}

	protected SCR_PlayersManagerEditorComponent GetPlayers()
	{
		return SCR_PlayersManagerEditorComponent.Cast(SCR_BaseEditorComponent.GetInstance(SCR_PlayersManagerEditorComponent));
	}

	protected void LoadFactions()
	{
		SCR_EntityCatalogManagerComponent catalogs = SCR_EntityCatalogManagerComponent.GetInstance();
		if (!catalogs)
			return;
		AddPrefabs(catalogs.GetEntityCatalogOfType(EEntityCatalogType.ITEM, false), m_GeneralItems);
		ref array<Faction> factions = new array<Faction>();
		if (GetGame().GetFactionManager())
			GetGame().GetFactionManager().GetFactionsList(factions);
		foreach (Faction faction : factions)
		{
			SCR_Faction scrFaction = SCR_Faction.Cast(faction);
			if (!scrFaction)
				continue;
			ref set<ResourceName> items = new set<ResourceName>();
			AddPrefabs(scrFaction.GetFactionEntityCatalogOfType(EEntityCatalogType.ITEM, false), items);
			if (items.IsEmpty())
				continue;
			m_FactionNames.Insert(WidgetManager.Translate(scrFaction.GetFactionName()));
			m_FactionItems.Insert(items);
		}
	}

	protected void AddPrefabs(SCR_EntityCatalog catalog, set<ResourceName> prefabs)
	{
		if (!catalog)
			return;
		ref array<SCR_EntityCatalogEntry> entries = new array<SCR_EntityCatalogEntry>();
		catalog.GetEntityList(entries);
		foreach (SCR_EntityCatalogEntry entry : entries)
		{
			if (entry && entry.IsEnabled())
				prefabs.Insert(entry.GetPrefab());
		}
	}

	static NIRE_EInventoryCategory GetCategory(SCR_EntityCatalogEntry entry)
	{
		SCR_ArsenalItem arsenal = SCR_ArsenalItem.Cast(entry.GetEntityDataOfType(SCR_ArsenalItem));
		if (!arsenal)
			return NIRE_EInventoryCategory.EQUIPMENT;
		SCR_EArsenalItemType type = arsenal.GetItemType();
		if (arsenal.GetItemMode() & SCR_EArsenalItemMode.AMMUNITION)
			return NIRE_EInventoryCategory.AMMUNITION;
		if (type & (SCR_EArsenalItemType.HEADWEAR | SCR_EArsenalItemType.TORSO | SCR_EArsenalItemType.VEST_AND_WAIST | SCR_EArsenalItemType.LEGS | SCR_EArsenalItemType.FOOTWEAR | SCR_EArsenalItemType.HANDWEAR | SCR_EArsenalItemType.BACKPACK | SCR_EArsenalItemType.RADIO_BACKPACK))
			return NIRE_EInventoryCategory.CLOTHING;
		if (type & SCR_EArsenalItemType.HEAL)
			return NIRE_EInventoryCategory.MEDICAL;
		if (type & (SCR_EArsenalItemType.LETHAL_THROWABLE | SCR_EArsenalItemType.NON_LETHAL_THROWABLE | SCR_EArsenalItemType.EXPLOSIVES))
			return NIRE_EInventoryCategory.EXPLOSIVES;
		if (type & (SCR_EArsenalItemType.RIFLE | SCR_EArsenalItemType.PISTOL | SCR_EArsenalItemType.ROCKET_LAUNCHER | SCR_EArsenalItemType.MACHINE_GUN | SCR_EArsenalItemType.SNIPER_RIFLE | SCR_EArsenalItemType.MORTARS))
			return NIRE_EInventoryCategory.WEAPONS;
		return NIRE_EInventoryCategory.EQUIPMENT;
	}

	void SelectCategory(NIRE_EInventoryCategory category)
	{
		m_Category = category;
		PopulateCatalog();
	}

	protected void NextFaction()
	{
		m_iFaction = (m_iFaction + 1) % m_FactionNames.Count();
		m_Faction.SetText(m_FactionNames[m_iFaction]);
		PopulateCatalog();
	}

	protected void PopulateCatalog()
	{
		MUI_Runtime runtime = GetRuntime();
		if (!runtime || !m_CatalogList || !m_Search)
			return;
		m_CatalogList.ClearChildren();
		m_CatalogList.SetScrollY(0);
		string filter = m_Search.GetText();
		filter.ToLower();
		ref array<string> terms = new array<string>();
		filter.Split(" ", terms, true);
		int shown;
		foreach (SCR_EntityCatalogEntry entry : m_Entries)
		{
			if (GetCategory(entry) != m_Category)
				continue;
			ResourceName prefab = entry.GetPrefab();
			if (m_iFaction > 0 && !m_GeneralItems.Contains(prefab) && !m_FactionItems[m_iFaction - 1].Contains(prefab))
				continue;
			string name = WidgetManager.Translate(entry.GetEntityName());
			if (name.IsEmpty())
				name = FilePath.StripPath(prefab.GetPath());
			string haystack = name + " " + prefab.GetPath();
			haystack.ToLower();
			bool matches = true;
			foreach (string term : terms)
			{
				if (!haystack.Contains(term))
					matches = false;
			}
			if (!matches)
				continue;
			ref NIRE_InventoryItemButton button = new NIRE_InventoryItemButton();
			runtime.Adopt(button);
			button.m_Dialog = this;
			button.m_Prefab = prefab;
			button.SetText(name);
			button.SetFillWidth();
			m_CatalogList.AddChild(button);
			shown++;
		}
		if (shown == 0)
			m_CatalogList.AddChild(runtime.CreateLabel(WidgetManager.Translate("#NIREAGM-NoItems"), "empty_catalog"));
	}

	void SelectItem(ResourceName prefab, string name)
	{
		m_SelectedPrefab = prefab;
		m_SelectedName.SetText(name);
		m_Add.SetEnabled(m_bAvailable && !m_bWaiting);
		ChimeraWorld world = GetGame().GetWorld();
		if (m_Preview && world && world.GetItemPreviewManager())
			world.GetItemPreviewManager().SetPreviewItemFromPrefab(m_Preview, prefab);
	}

	protected void AddSelected()
	{
		if (m_bWaiting || !m_bAvailable || m_SelectedPrefab.IsEmpty())
			return;
		int count = m_Quantity.GetText().ToInt();
		if (!NIRE_InventoryEditing.IsValidQuantity(count))
		{
			m_Message.SetText(WidgetManager.Translate("#NIREAGM-QuantityRange"));
			return;
		}
		SCR_PlayersManagerEditorComponent players = GetPlayers();
		if (!players)
			return;
		m_bWaiting = true;
		m_Add.SetEnabled(false);
		m_Message.SetText(WidgetManager.Translate("#NIREAGM-InvAdding"));
		players.NIRE_RequestInventoryChange(m_iPlayerID, m_CharacterID, m_SelectedPrefab, RplId.Invalid(), true, count);
	}

	void OnInventorySnapshot(int playerID, RplId characterID, array<RplId> ids, array<string> names, NIRE_EInventoryResult result)
	{
		if (playerID != m_iPlayerID || !m_Message)
			return;
		m_bWaiting = false;
		// Keep the opening character ID: an old picker must never silently target a respawn.
		m_bAvailable = m_CharacterID.IsValid() && characterID == m_CharacterID && result != NIRE_EInventoryResult.ACCESS_DENIED && result != NIRE_EInventoryResult.TARGET_UNAVAILABLE;
		m_Add.SetEnabled(m_bAvailable && !m_SelectedPrefab.IsEmpty());
		m_Message.SetText(NIRE_InventoryEditing.GetResultText(result));
		if (!m_bAvailable && characterID.IsValid())
			m_Message.SetText(WidgetManager.Translate("#NIREAGM-InvTargetChanged"));
	}

	override void OnMenuUpdate(float tDelta)
	{
		super.OnMenuUpdate(tDelta);
		if (!m_PreviewRoot || !m_PreviewHost)
			return;
		MUI_Rect rect = m_PreviewHost.GetWorldRect();
		FrameSlot.SetPos(m_PreviewRoot, rect.m_fX, rect.m_fY);
		FrameSlot.SetSize(m_PreviewRoot, rect.m_fW, rect.m_fH);
		m_PreviewRoot.SetVisible(!m_SelectedPrefab.IsEmpty());
	}

	override void OnMenuClose()
	{
		ChimeraWorld world = GetGame().GetWorld();
		if (m_Preview && world && world.GetItemPreviewManager())
			world.GetItemPreviewManager().SetPreviewItem(m_Preview, null);
		m_Preview = null;
		m_PreviewRoot = null;
		super.OnMenuClose();
	}
}
