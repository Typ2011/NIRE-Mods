class NIRE_InventoryQuantityUI
{
	static Widget CreateControls(Widget nativeSlot)
	{
		if (!nativeSlot)
			return null;
		// The native SizeLayout root accepts one child only; its existing overlay accepts the extra controls.
		Widget host = nativeSlot.FindWidget("Overlay0");
		if (!host)
			return null;
		SizeLayoutWidget controls = SizeLayoutWidget.Cast(GetGame().GetWorkspace().CreateWidgets("{B7D10E0000000401}UI/layouts/NIRE_InventoryQuantity.layout", host));
		if (controls)
		{
			controls.EnableWidthOverride(true);
			controls.EnableHeightOverride(true);
			controls.SetWidthOverride(40);
			controls.SetHeightOverride(18);
		}
		return controls;
	}
}

class NIRE_InventoryQuantityHandler : ScriptedWidgetEventHandler
{
	protected SCR_InventorySlotUI m_Slot;
	void NIRE_InventoryQuantityHandler(SCR_InventorySlotUI slot) { m_Slot = slot; }

	override bool OnClick(Widget w, int x, int y, int button)
	{
		if (button != 0 || !m_Slot || (w.GetName() != "Plus" && w.GetName() != "Minus"))
			return false;
		SCR_InventoryStorageBaseUI storage = m_Slot.GetStorageUI();
		NIRE_PlayerInventoryMenu menu;
		if (storage)
			menu = NIRE_PlayerInventoryMenu.Cast(storage.GetInventoryMenuHandler());
		InventoryItemComponent item = m_Slot.GetInventoryItemComponent();
		if (menu && item)
		{
			int delta = -1;
			if (w.GetName() == "Plus")
				delta = 1;
			menu.ChangeQuantity(item.GetOwner(), delta);
		}
		return true;
	}

	// Consume mouse presses before the underlying native slot starts selecting or dragging.
	override bool OnMouseButtonDown(Widget w, int x, int y, int button)
	{
		return button == 0 && (w.GetName() == "Plus" || w.GetName() == "Minus");
	}
}

modded class SCR_InventorySlotUI
{
	protected Widget m_NIREQuantity;

	protected void NIRE_UpdateQuantity()
	{
		if (!m_widget || !m_pStorageUI)
			return;
		NIRE_PlayerInventoryMenu menu = NIRE_PlayerInventoryMenu.Cast(m_pStorageUI.GetInventoryMenuHandler());
		bool editable = menu && m_pItem && NIRE_InventoryEditing.OwnsItem(menu.GetInventoryStorageManager(), m_pItem.GetOwner()) && NIRE_InventoryEditing.IsQuantityEditable(m_pItem.GetOwner());
		if (!editable)
		{
			if (m_NIREQuantity)
				m_NIREQuantity.SetVisible(false);
			return;
		}
		if (!m_NIREQuantity)
		{
			m_NIREQuantity = NIRE_InventoryQuantityUI.CreateControls(m_widget);
			if (m_NIREQuantity)
				m_NIREQuantity.AddHandler(new NIRE_InventoryQuantityHandler(this));
		}
		if (m_NIREQuantity)
			m_NIREQuantity.SetVisible(true);
	}

	override void HandlerAttached(Widget w)
	{
		super.HandlerAttached(w);
		if (!m_NIREQuantity)
			NIRE_UpdateQuantity();
	}

	override void SetSlotVisible(bool bVisible)
	{
		super.SetSlotVisible(bVisible);
		if (bVisible)
			NIRE_UpdateQuantity();
	}

	override void Refresh()
	{
		super.Refresh();
		NIRE_UpdateQuantity();
	}

	override void UseItem(IEntity player, SCR_EUseContext context)
	{
		if (m_pStorageUI && NIRE_PlayerInventoryMenu.Cast(m_pStorageUI.GetInventoryMenuHandler()))
			return;
		super.UseItem(player, context);
	}

	override void Destroy()
	{
		m_NIREQuantity = null;
		super.Destroy();
	}
}
