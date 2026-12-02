class NIRE_CatalogFavoriteButton : ScriptedWidgetComponent
{
	protected Widget m_Button;
	protected ResourceName m_Prefab;
	protected SCR_ContentBrowserEditorComponent m_Catalog;

	void Initialize(Widget button, ResourceName prefab, SCR_ContentBrowserEditorComponent catalog)
	{
		m_Button = button;
		m_Prefab = prefab;
		m_Catalog = catalog;
		SCR_ModularButtonComponent nativeButton = SCR_ModularButtonComponent.Cast(button.FindHandler(SCR_ModularButtonComponent));
		if (nativeButton)
			nativeButton.SetToggled(NIRE_CatalogFavorites.Contains(prefab), false, true);
	}

	static bool IsFavoriteClick(Widget widget)
	{
		while (widget)
		{
			if (widget.FindHandler(NIRE_CatalogFavoriteButton))
				return true;
			widget = widget.GetParent();
		}
		return false;
	}

	override bool OnClick(Widget w, int x, int y, int button)
	{
		if (button != 0 || !m_Catalog || m_Prefab.IsEmpty())
			return false;
		if (!NIRE_CatalogFavorites.Toggle(m_Prefab))
		{
			SCR_HintManagerComponent.ShowCustomHint(WidgetManager.Translate("#NIREAGM-FavoriteSaveFailed"), WidgetManager.Translate("#NIREAGM-Favorites"), 5);
			return true;
		}
		SCR_ModularButtonComponent nativeButton = SCR_ModularButtonComponent.Cast(m_Button.FindHandler(SCR_ModularButtonComponent));
		if (nativeButton)
			nativeButton.SetToggled(NIRE_CatalogFavorites.Contains(m_Prefab), false, true);
		// Refresh after dispatch so removing a favorite never deletes the active click handler.
		GetGame().GetCallqueue().CallLater(m_Catalog.NIRE_RefreshFavorites, 0, false);
		return true;
	}
}

modded class SCR_AssetCardFrontUIComponent
{
	override void InitCard(int prefabID, SCR_UIInfo info, ResourceName prefab, SCR_UIInfo blockingBudgetInfo = null, SCR_ContentBrowserEditorComponent contentBrowser = null)
	{
		super.InitCard(prefabID, info, prefab, blockingBudgetInfo, contentBrowser);
		if (!contentBrowser || contentBrowser.NIRE_GetFavoritesTabIndex() < 0 || !GetButtonWidget() || prefab.IsEmpty())
			return;
		Widget overlay = GetButtonWidget().FindAnyWidget("Overlay");
		if (!overlay || overlay.FindAnyWidget("NIRECatalogFavorite"))
			return;
		Widget root = GetGame().GetWorkspace().CreateWidgets("{B7D10E0000000701}UI/layouts/NIRE_CatalogFavorite.layout", overlay);
		if (!root)
			return;
		Widget button = root.FindAnyWidget("NIREFavoriteButton");
		if (!button)
			return;
		NIRE_CatalogFavoriteButton handler = NIRE_CatalogFavoriteButton.Cast(button.FindHandler(NIRE_CatalogFavoriteButton));
		if (handler)
			handler.Initialize(button, prefab, contentBrowser);
	}
}

modded class SCR_ContentBrowserEditorUIComponent
{
	override void OnCardLMB(Widget assetWidget)
	{
		if (GetGame().GetInputManager().GetLastUsedInputDevice() == EInputDeviceType.MOUSE && NIRE_CatalogFavoriteButton.IsFavoriteClick(WidgetManager.GetWidgetUnderCursor()))
			return;
		super.OnCardLMB(assetWidget);
	}
}

modded class SCR_ContentBrowserStateManagerEditorUIComponent
{
	protected override void CreateBrowserStateTabs()
	{
		if (m_ContentBrowserManager && m_ContentBrowserManager.NIRE_GetFavoritesTabIndex() >= 0 && m_BrowserStateTabView)
		{
			// The GM row stretches to its preview; the catalog keeps fixed-width tabs.
			m_BrowserStateTabView.m_fTabWidth = 100;
			if (m_bDisplayContentOnly)
			{
				m_BrowserStateTabView.m_fTabWidth = -1;
				Widget tabs = m_BrowserStateTabView.GetRootWidget().FindAnyWidget("Tabs");
				if (tabs)
					LayoutSlot.SetSizeMode(tabs, LayoutSizeMode.Fill);
				Widget row = m_BrowserStateTabView.GetRootWidget().GetParent();
				if (row)
					AlignableSlot.SetHorizontalAlign(row, LayoutHorizontalAlign.Stretch);
			}
			m_iActiveFiltersVisibleOnTab = 1;
			Widget pagingLeft = m_BrowserStateTabView.GetRootWidget().FindAnyWidget("PagingLeft");
			if (pagingLeft)
				pagingLeft.SetVisible(!m_bDisplayContentOnly);
			Widget pagingRight = m_BrowserStateTabView.GetRootWidget().FindAnyWidget("PagingRight");
			if (pagingRight && pagingRight.GetParent())
			{
				pagingRight.GetParent().SetVisible(!m_bDisplayContentOnly);
				pagingRight.GetParent().SetEnabled(true);
			}
			SizeLayoutWidget tabBar = SizeLayoutWidget.Cast(m_BrowserStateTabView.GetRootWidget().FindAnyWidget("SizeLayout1"));
			if (tabBar)
			{
				tabBar.EnableHeightOverride(true);
				tabBar.SetHeightOverride(52);
			}
		}
		super.CreateBrowserStateTabs();
	}

	protected override void UpdateStateTab(int index, string searchString, notnull array<EEditableEntityLabel> activeLabels)
	{
		super.UpdateStateTab(index, searchString, activeLabels);
		if (!m_ContentBrowserManager || m_ContentBrowserManager.NIRE_GetFavoritesTabIndex() < 0)
			return;
		SCR_TabViewContent tab = m_BrowserStateTabView.GetEntryContent(index);
		if (!tab || !tab.m_ButtonComponent)
			return;
		if (tab.m_wLayout)
		{
			tab.m_wLayout.EnableHeightOverride(true);
			tab.m_wLayout.SetHeightOverride(52);
		}
		Widget root = tab.m_ButtonComponent.GetRootWidget();
		Widget content = root.FindAnyWidget("HorizontalLayout0");
		if (content)
		{
			AlignableSlot.SetHorizontalAlign(content, LayoutHorizontalAlign.Center);
			AlignableSlot.SetVerticalAlign(content, LayoutVerticalAlign.Center);
			AlignableSlot.SetPadding(content, 0, 0, 0, 0);
		}
		Widget label = root.FindAnyWidget(m_sStateTabTextName);
		if (label)
			AlignableSlot.SetPadding(label, 0, 0, 0, 0);
		Widget imageHolder = root.FindAnyWidget("SizeTabImage");
		if (imageHolder)
			AlignableSlot.SetPadding(imageHolder, 0, 0, 0, 0);
		if (index != m_ContentBrowserManager.NIRE_GetFavoritesTabIndex())
			return;
		if (m_bDisplayContentOnly)
			LayoutSlot.SetFillWeight(root, 0.64);
		else if (tab.m_wLayout)
			tab.m_wLayout.SetWidthOverride(64);
		Widget iconHolder = root.FindAnyWidget("SizeTabImage");
		if (iconHolder)
			iconHolder.SetVisible(true);
		ImageWidget icon = ImageWidget.Cast(root.FindAnyWidget(m_sStateTabActiveImageName));
		if (icon)
		{
			icon.LoadImageFromSet(0, "{2EFEA2AF1F38E7F0}UI/Textures/Icons/icons_wrapperUI-64.imageset", "favourite");
			icon.SetVisible(true);
		}
		Widget search = root.FindAnyWidget(m_sStateTabSearchIconName);
		if (search)
			search.SetVisible(false);
		Widget count = root.FindAnyWidget(m_sStateTabLabelAmountName);
		if (count)
			count.SetVisible(false);
		TextWidget text = TextWidget.Cast(root.FindAnyWidget(m_sStateTabTextName));
		if (text)
		{
			text.SetVisible(false);
		}
		Widget filters = root.FindAnyWidget(m_sStateTabActiveFilterHolderName);
		if (filters)
			filters.SetVisible(false);
	}
}
