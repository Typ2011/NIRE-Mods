[BaseContainerProps()]
class NIRE_CatalogTabsConfig
{
	[Attribute()]
	ref array<ref SCR_EditorContentBrowserSaveStateDataUI> m_Tabs;
}

class NIRE_CatalogFavorites
{
	static const string PATH = "$profile:NIRE_AdvancedGM_Favorites.json";
	protected static bool s_bLoaded;
	protected static bool s_bWritable = true;
	protected static ref array<ResourceName> s_Prefabs = {};

	static bool IsValidList(array<ResourceName> prefabs)
	{
		if (!prefabs || prefabs.Count() > 1024)
			return false;
		foreach (ResourceName prefab : prefabs)
		{
			if (prefab.IsEmpty() || prefab.Length() > 1024)
				return false;
		}
		return true;
	}

	protected static void Load()
	{
		if (s_bLoaded)
			return;
		s_bLoaded = true;
		if (!FileIO.FileExists(PATH))
			return;
		JsonLoadContext context = new JsonLoadContext();
		ref array<ResourceName> loaded = {};
		if (!context.LoadFromFile(PATH) || !context.ReadValue("prefabs", loaded) || !IsValidList(loaded))
		{
			s_bWritable = false;
			Print("[NIRE] Favoritendatei nicht lesbar; vorhandene Datei wird nicht überschrieben.", LogLevel.ERROR);
			return;
		}
		foreach (ResourceName prefab : loaded)
		{
			if (!s_Prefabs.Contains(prefab))
				s_Prefabs.Insert(prefab);
		}
	}

	static bool Contains(ResourceName prefab)
	{
		Load();
		return s_Prefabs.Contains(prefab);
	}

	static bool Toggle(ResourceName prefab)
	{
		Load();
		if (!s_bWritable || prefab.IsEmpty() || prefab.Length() > 1024)
			return false;
		ref array<ResourceName> next = {};
		next.Copy(s_Prefabs);
		if (next.Contains(prefab))
			next.RemoveItem(prefab);
		else
			next.Insert(prefab);
		if (!IsValidList(next) || !Save(next))
			return false;
		s_Prefabs.Copy(next);
		return true;
	}

	protected static bool Save(array<ResourceName> prefabs)
	{
		JsonSaveContext context = new JsonSaveContext();
		string temporary = PATH + ".tmp";
		string backup = PATH + ".bak";
		if (!context.WriteValue("prefabs", prefabs) || !context.SaveToFile(temporary))
			return false;
		bool hadFile = FileIO.FileExists(PATH);
		if (hadFile && !FileIO.CopyFile(PATH, backup))
			return false;
		if (!FileIO.CopyFile(temporary, PATH))
		{
			if (hadFile && !FileIO.CopyFile(backup, PATH))
				Print("[NIRE] Favoritendatei nicht wiederhergestellt. Sicherung: " + backup, LogLevel.ERROR);
			return false;
		}
		FileIO.DeleteFile(temporary);
		return true;
	}
}

modded class SCR_ContentBrowserEditorComponent
{
	protected int m_NIREFavoritesTabIndex = -1;
	protected bool m_bNIREFavoritesDirty = true;
	protected ref array<int> m_NIREFavoriteIDs = {};

	int NIRE_GetFavoritesTabIndex()
	{
		return m_NIREFavoritesTabIndex;
	}

	bool NIRE_IsFavoritesView()
	{
		return m_NIREFavoritesTabIndex >= 0 && GetBrowserStateIndex() == m_NIREFavoritesTabIndex;
	}

	override void EOnEditorInit()
	{
		SCR_EditorModeEntity mode = SCR_EditorModeEntity.Cast(GetOwner());
		if (mode && mode.GetModeType() == EEditorMode.EDIT && m_aContentBrowserTabStates && m_aContentBrowserTabStates.Count() >= 4)
		{
			Resource resource = BaseContainerTools.LoadContainer("{B7D10E0000000700}Configs/NIRE/CatalogTabs.conf");
			NIRE_CatalogTabsConfig config;
			if (resource && resource.IsValid())
				config = NIRE_CatalogTabsConfig.Cast(BaseContainerTools.CreateInstanceFromContainer(resource.GetResource().ToBaseContainer()));
			if (config && config.m_Tabs && config.m_Tabs.Count() == 5)
			{
				while (m_aContentBrowserTabStates.Count() < 8)
					m_aContentBrowserTabStates.Insert(config.m_Tabs[m_aContentBrowserTabStates.Count() - 4]);
				m_NIREFavoritesTabIndex = m_aContentBrowserTabStates.Count();
				m_aContentBrowserTabStates.Insert(config.m_Tabs[4]);
			}
		}
		super.EOnEditorInit();
	}

	protected override void LoadAllPersistentBrowserState()
	{
		super.LoadAllPersistentBrowserState();
		if (m_NIREFavoritesTabIndex < 0 || !m_bUsePersistentBrowserStates)
			return;
		BaseContainer settings = GetGame().GetGameUserSettings().GetModule("SCR_EditorPersistentData");
		if (!settings)
			return;
		array<ref SCR_EditorContentBrowserSaveStateData> saved;
		settings.Get("m_aSavedContentBrowserStates", saved);
		if (!saved || saved.Count() == m_aContentBrowserTabStates.Count())
			return;
		// Vanilla restores only equal-sized lists; keep existing filters when adding slots.
		array<EEditableEntityLabel> labels = {};
		int count = Math.Min(saved.Count(), m_NIREFavoritesTabIndex);
		for (int index = 0; index < count; index++)
		{
			if (!saved[index])
				continue;
			saved[index].GetLabels(labels);
			m_aContentBrowserTabStates[index].SetLabels(labels, true);
			m_aContentBrowserTabStates[index].SetSearchString(saved[index].GetSearchString());
		}
	}

	override void FilterEntries()
	{
		m_bNIREFavoritesDirty = true;
		super.FilterEntries();
	}

	override int FilterExtendedSlots()
	{
		m_bNIREFavoritesDirty = true;
		return super.FilterExtendedSlots();
	}

	protected void NIRE_EnsureFavoriteView()
	{
		if (!m_bNIREFavoritesDirty)
			return;
		m_bNIREFavoritesDirty = false;
		m_NIREFavoriteIDs.Clear();
		foreach (int prefabID : m_aFilteredPrefabIDs)
		{
			if (NIRE_CatalogFavorites.Contains(GetResourceNamePrefabID(prefabID)))
				m_NIREFavoriteIDs.Insert(prefabID);
		}
	}

	override int GetFilteredPrefabCount()
	{
		if (!NIRE_IsFavoritesView())
			return super.GetFilteredPrefabCount();
		NIRE_EnsureFavoriteView();
		return m_NIREFavoriteIDs.Count();
	}

	override int GetFilteredPrefabID(int index)
	{
		if (!NIRE_IsFavoritesView())
			return super.GetFilteredPrefabID(index);
		NIRE_EnsureFavoriteView();
		if (index < 0 || index >= m_NIREFavoriteIDs.Count())
			return -1;
		return m_NIREFavoriteIDs[index];
	}

	void NIRE_RefreshFavorites()
	{
		m_bNIREFavoritesDirty = true;
		SetPageIndex(0);
		Event_OnBrowserEntriesFiltered.Invoke();
	}
}
