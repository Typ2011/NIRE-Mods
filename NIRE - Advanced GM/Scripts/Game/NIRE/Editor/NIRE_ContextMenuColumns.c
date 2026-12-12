// Vanilla builds one vertical list and only flips it above/left of the cursor when it overflows.
// With many mods the list can be taller than the screen. Spread the buttons over up to four columns instead.
modded class SCR_ContextMenuActionsEditorUIComponent
{
	protected static const ResourceName NIRE_COLUMNS_LAYOUT = "{B7D10E0000000A01}UI/layouts/NIRE/NIRE_ContextMenuColumns.layout";
	protected static const int NIRE_MAX_COLUMNS = 4;
	// Gap kept between the menu and the top/bottom screen edge, in reference-resolution pixels.
	protected static const int NIRE_SCREEN_MARGIN = 60;

	protected Widget m_wNIREColumns;
	protected int m_iNIREBaseSizeX = -1;
	protected int m_iNIREBaseSizeY;
	protected int m_iNIREMenuHeight;

	override protected void PopulateContextMenu(vector cursorWorldPosition)
	{
		super.PopulateContextMenu(cursorWorldPosition);

		if (m_iNIREBaseSizeX < 0)
		{
			m_iNIREBaseSizeX = m_ButtonPrefabSizeX;
			m_iNIREBaseSizeY = m_ButtonPrefabSizeY;
		}
		m_ButtonPrefabSizeX = m_iNIREBaseSizeX;
		m_ButtonPrefabSizeY = m_iNIREBaseSizeY;
		m_iNIREMenuHeight = 0;

		int count = m_ButtonActions.Count();
		float screenWidth, screenHeight;
		m_WorkSpace.GetScreenSize(screenWidth, screenHeight);
		int usableHeight = m_WorkSpace.DPIUnscale(screenHeight) - 2 * NIRE_SCREEN_MARGIN;

		int rows = Math.Max(1, usableHeight / m_iNIREBaseSizeY);
		if (count <= rows)
			return;

		if (!m_wNIREColumns)
		{
			Widget parent = m_VLayout.GetParent();
			if (parent)
				m_wNIREColumns = m_WorkSpace.CreateWidgets(NIRE_COLUMNS_LAYOUT, parent);
			if (!m_wNIREColumns)
				return;
		}

		// Never exceed the available columns; the last column takes any remainder.
		int columns = Math.Min(NIRE_MAX_COLUMNS, (count + rows - 1) / rows);
		rows = (count + columns - 1) / columns;

		array<Widget> buttons = {};
		Widget child = m_VLayout.GetChildren();
		while (child)
		{
			buttons.Insert(child);
			child = child.GetSibling();
		}

		foreach (int i, Widget button : buttons)
		{
			int column = Math.Min(i / rows, columns - 1);
			Widget target = m_wNIREColumns.FindAnyWidget("Col" + column);
			if (!target)
				continue;
			target.AddChild(button);
			// Hide the divider under the last button of each column.
			if (i % rows == rows - 1 || i == count - 1)
			{
				Widget divider = button.FindAnyWidget("Stripe");
				if (divider)
					divider.SetVisible(false);
			}
		}

		// OpenContextMenu sizes the menu as buttons * height; report the real column size instead.
		m_ButtonPrefabSizeX = m_iNIREBaseSizeX * columns;
		m_ButtonPrefabSizeY = (rows * m_iNIREBaseSizeY + count - 1) / count;
		m_iNIREMenuHeight = rows * m_iNIREBaseSizeY;
	}

	override protected void OpenContextMenu()
	{
		super.OpenContextMenu();

		// Vanilla moves an overflowing menu up by its full height, which can push it off the top.
		if (m_iNIREMenuHeight > 0 && m_ContextMenu)
		{
			float screenWidth, screenHeight;
			m_WorkSpace.GetScreenSize(screenWidth, screenHeight);
			screenHeight = m_WorkSpace.DPIUnscale(screenHeight);
			float y = Math.Clamp(FrameSlot.GetPosY(m_ContextMenu), NIRE_SCREEN_MARGIN, Math.Max(NIRE_SCREEN_MARGIN, screenHeight - m_iNIREMenuHeight - NIRE_SCREEN_MARGIN));
			FrameSlot.SetPosY(m_ContextMenu, y);
		}
	}

	override protected void RemoveButtonWidgets()
	{
		super.RemoveButtonWidgets();

		if (!m_wNIREColumns)
			return;

		Widget column = m_wNIREColumns.GetChildren();
		while (column)
		{
			Widget button = column.GetChildren();
			while (button)
			{
				button.RemoveFromHierarchy();
				button = column.GetChildren();
			}
			column = column.GetSibling();
		}
	}
}
