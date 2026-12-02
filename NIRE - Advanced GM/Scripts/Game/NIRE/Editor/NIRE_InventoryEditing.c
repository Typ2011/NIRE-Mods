enum NIRE_EInventoryResult
{
	SUCCESS,
	ACCESS_DENIED,
	TARGET_UNAVAILABLE,
	CHARACTER_CHANGED,
	ITEM_NOT_OWNED,
	ITEM_LOCKED,
	ITEM_NOT_ALLOWED,
	NO_SPACE,
	OPERATION_FAILED,
	BUSY
}

class NIRE_InventoryEditing
{
	static bool CanEdit(SCR_EditorManagerEntity editor)
	{
		return editor && editor.IsOpened() && !editor.IsLimited() && (editor.GetModes() & EEditorMode.EDIT);
	}

	static InventoryStorageManagerComponent GetInventory(int playerID)
	{
		if (playerID <= 0)
			return null;
		SCR_ChimeraCharacter character = NIRE_TeleportPlayers.GetCharacter(playerID);
		if (!character || !character.GetCharacterController() || character.GetCharacterController().IsDead())
			return null;
		return InventoryStorageManagerComponent.Cast(character.FindComponent(InventoryStorageManagerComponent));
	}

	static RplId GetCharacterID(int playerID)
	{
		SCR_ChimeraCharacter character = NIRE_TeleportPlayers.GetCharacter(playerID);
		if (!character)
			return RplId.Invalid();
		RplComponent replication = RplComponent.Cast(character.FindComponent(RplComponent));
		if (!replication)
			return RplId.Invalid();
		return replication.Id();
	}

	static bool OwnsItem(InventoryStorageManagerComponent inventory, IEntity item)
	{
		if (!inventory || !item || !inventory.Contains(item))
			return false;
		InventoryItemComponent component = InventoryItemComponent.Cast(item.FindComponent(InventoryItemComponent));
		// Check the actual slot ancestry as well; managed vicinity storages are not the player's inventory.
		for (int depth = 0; component && depth < 32; depth++)
		{
			InventoryStorageSlot slot = component.GetParentSlot();
			if (!slot || !slot.GetStorage())
				return false;
			IEntity owner = slot.GetStorage().GetOwner();
			if (owner == inventory.GetOwner())
				return true;
			if (!owner)
				return false;
			component = InventoryItemComponent.Cast(owner.FindComponent(InventoryItemComponent));
		}
		return false;
	}

	static SCR_EntityCatalogEntry GetAllowedEntry(ResourceName prefab)
	{
		SCR_EntityCatalogManagerComponent catalogs = SCR_EntityCatalogManagerComponent.GetInstance();
		if (!catalogs || prefab.IsEmpty() || prefab.Length() > 512)
			return null;
		SCR_EntityCatalogEntry entry = catalogs.GetEntryWithPrefabFromAnyCatalog(EEntityCatalogType.ITEM, prefab);
		if (!entry)
			return null;
		Resource resource = Resource.Load(prefab);
		if (!resource || !resource.IsValid() || !SCR_ComponentHelper.GetInventoryItemComponentSource(SCR_BaseContainerTools.FindEntitySource(resource)))
			return null;
		return entry;
	}

	static void GetCatalogEntries(out array<SCR_EntityCatalogEntry> entries)
	{
		entries.Clear();
		SCR_EntityCatalogManagerComponent manager = SCR_EntityCatalogManagerComponent.GetInstance();
		if (!manager)
			return;
		ref array<SCR_EntityCatalog> catalogs = new array<SCR_EntityCatalog>();
		SCR_EntityCatalog general = manager.GetEntityCatalogOfType(EEntityCatalogType.ITEM, false);
		if (general)
			catalogs.Insert(general);
		ref array<Faction> factions = new array<Faction>();
		if (GetGame().GetFactionManager())
			GetGame().GetFactionManager().GetFactionsList(factions);
		foreach (Faction faction : factions)
		{
			SCR_Faction scrFaction = SCR_Faction.Cast(faction);
			if (!scrFaction)
				continue;
			SCR_EntityCatalog catalog = scrFaction.GetFactionEntityCatalogOfType(EEntityCatalogType.ITEM, false);
			if (catalog)
				catalogs.Insert(catalog);
		}
		ref set<ResourceName> seen = new set<ResourceName>();
		foreach (SCR_EntityCatalog catalog : catalogs)
		{
			ref array<SCR_EntityCatalogEntry> items = new array<SCR_EntityCatalogEntry>();
			catalog.GetEntityList(items);
			foreach (SCR_EntityCatalogEntry item : items)
			{
				if (!item || !item.IsEnabled() || item.GetPrefab().IsEmpty() || seen.Contains(item.GetPrefab()))
					continue;
				seen.Insert(item.GetPrefab());
				entries.Insert(item);
			}
		}
	}

	static bool IsQuantityEditable(IEntity item)
	{
		if (!item || !item.GetPrefabData())
			return false;
		BaseWeaponComponent weapon = BaseWeaponComponent.Cast(item.FindComponent(BaseWeaponComponent));
		if (weapon)
			return weapon.GetWeaponType() == EWeaponType.WT_FRAGGRENADE || weapon.GetWeaponType() == EWeaponType.WT_SMOKEGRENADE;
		if (item.FindComponent(BaseMagazineComponent))
			return true;
		SCR_ConsumableItemComponent medicine = SCR_ConsumableItemComponent.Cast(item.FindComponent(SCR_ConsumableItemComponent));
		if (medicine && SCR_ConsumableEffectHealthItems.Cast(medicine.GetConsumableEffect()))
			return true;
		SCR_EntityCatalogEntry entry = GetAllowedEntry(item.GetPrefabData().GetPrefabName());
		if (!entry)
			return false;
		SCR_ArsenalItem arsenal = SCR_ArsenalItem.Cast(entry.GetEntityDataOfType(SCR_ArsenalItem));
		return arsenal && (arsenal.GetItemType() & SCR_EArsenalItemType.HEAL);
	}

	static ResourceName GetQuantityPrefab(InventoryStorageManagerComponent inventory, IEntity item)
	{
		if (!OwnsItem(inventory, item) || !IsQuantityEditable(item) || !item.GetPrefabData())
			return string.Empty;
		return item.GetPrefabData().GetPrefabName();
	}

	static bool IsValidQuantity(int count)
	{
		return count >= 1 && count <= 50;
	}

	static string GetItemName(IEntity item)
	{
		InventoryItemComponent inventoryItem = InventoryItemComponent.Cast(item.FindComponent(InventoryItemComponent));
		if (inventoryItem && inventoryItem.GetUIInfo() && !inventoryItem.GetUIInfo().GetName().IsEmpty())
			return inventoryItem.GetUIInfo().GetName();
		if (item.GetPrefabData())
			return FilePath.StripPath(item.GetPrefabData().GetPrefabName().GetPath());
		return "#NIREAGM-Item";
	}

	static string GetResultText(NIRE_EInventoryResult result)
	{
		switch (result)
		{
			case NIRE_EInventoryResult.ACCESS_DENIED: return WidgetManager.Translate("#NIREAGM-InvAccessDenied");
			case NIRE_EInventoryResult.TARGET_UNAVAILABLE: return WidgetManager.Translate("#NIREAGM-InvTargetUnavailable");
			case NIRE_EInventoryResult.CHARACTER_CHANGED: return WidgetManager.Translate("#NIREAGM-InvCharacterChanged");
			case NIRE_EInventoryResult.ITEM_NOT_OWNED: return WidgetManager.Translate("#NIREAGM-InvItemNotOwned");
			case NIRE_EInventoryResult.ITEM_LOCKED: return WidgetManager.Translate("#NIREAGM-InvItemLocked");
			case NIRE_EInventoryResult.ITEM_NOT_ALLOWED: return WidgetManager.Translate("#NIREAGM-InvItemNotAllowed");
			case NIRE_EInventoryResult.NO_SPACE: return WidgetManager.Translate("#NIREAGM-InvNoSpace");
			case NIRE_EInventoryResult.OPERATION_FAILED: return WidgetManager.Translate("#NIREAGM-InvOperationFailed");
			case NIRE_EInventoryResult.BUSY: return WidgetManager.Translate("#NIREAGM-InvBusy");
		}
		return WidgetManager.Translate("#NIREAGM-InvIdle");
	}
}

class NIRE_InventoryOperationCallback : ScriptedInventoryOperationCallback
{
	SCR_PlayersManagerEditorComponent m_Manager;
	int m_iPlayerID;
	int m_iRemaining = 1;
	RplId m_CharacterID;
	ResourceName m_Prefab;
	protected bool m_bFinished;

	void Finish(NIRE_EInventoryResult result)
	{
		if (m_bFinished)
			return;
		m_bFinished = true;
		if (m_Manager)
			m_Manager.NIRE_InventoryOperationFinished(m_iPlayerID, result);
	}

	protected override void OnComplete()
	{
		super.OnComplete();
		if (m_bFinished)
			return;
		m_iRemaining--;
		if (m_iRemaining > 0 && m_Manager)
			GetGame().GetCallqueue().CallLater(m_Manager.NIRE_ContinueInventoryOperation, 0, false, this);
		else
			Finish(NIRE_EInventoryResult.SUCCESS);
	}

	protected override void OnFailed()
	{
		super.OnFailed();
		Finish(NIRE_EInventoryResult.OPERATION_FAILED);
	}
}

modded class SCR_PlayersManagerEditorComponent
{
	protected ref NIRE_InventoryOperationCallback m_NIREInventoryOperation;

	void NIRE_RequestInventory(int playerID)
	{
		Rpc(NIRE_InventoryReadServer, playerID);
	}

	void NIRE_RequestInventoryChange(int playerID, RplId characterID, ResourceName prefab, RplId itemID, bool add, int count = 1)
	{
		Rpc(NIRE_InventoryChangeServer, playerID, characterID, prefab, itemID, add, count);
	}


	void NIRE_RequestInventoryQuantity(int playerID, RplId characterID, RplId itemID, int delta)
	{
		Rpc(NIRE_InventoryQuantityServer, playerID, characterID, itemID, delta);
	}

	[RplRpc(RplChannel.Reliable, RplRcver.Server)]
	protected void NIRE_InventoryQuantityServer(int playerID, RplId characterID, RplId itemID, int delta)
	{
		if (!NIRE_InventoryEditing.CanEdit(GetManager()))
		{
			NIRE_SendInventorySnapshot(playerID, NIRE_EInventoryResult.ACCESS_DENIED);
			return;
		}
		if (!characterID.IsValid() || characterID != NIRE_InventoryEditing.GetCharacterID(playerID))
		{
			NIRE_SendInventorySnapshot(playerID, NIRE_EInventoryResult.CHARACTER_CHANGED);
			return;
		}
		InventoryStorageManagerComponent inventory = NIRE_InventoryEditing.GetInventory(playerID);
		RplComponent replication = RplComponent.Cast(Replication.FindItem(itemID));
		IEntity item;
		if (replication)
			item = replication.GetEntity();
		if (!NIRE_InventoryEditing.OwnsItem(inventory, item))
		{
			NIRE_SendInventorySnapshot(playerID, NIRE_EInventoryResult.ITEM_NOT_OWNED);
			return;
		}
		if ((delta != -1 && delta != 1) || !NIRE_InventoryEditing.IsQuantityEditable(item))
		{
			NIRE_SendInventorySnapshot(playerID, NIRE_EInventoryResult.ITEM_NOT_ALLOWED);
			return;
		}
		InventoryItemComponent component = InventoryItemComponent.Cast(item.FindComponent(InventoryItemComponent));
		if (!component || component.IsLocked())
		{
			NIRE_SendInventorySnapshot(playerID, NIRE_EInventoryResult.ITEM_LOCKED);
			return;
		}
		// Derive the prefab from the owned item on the server; a quantity request cannot substitute a weapon.
		NIRE_InventoryChangeServer(playerID, characterID, item.GetPrefabData().GetPrefabName(), itemID, delta == 1, 1);
	}

	[RplRpc(RplChannel.Reliable, RplRcver.Server)]
	protected void NIRE_InventoryReadServer(int playerID)
	{
		NIRE_SendInventorySnapshot(playerID, NIRE_EInventoryResult.SUCCESS);
	}

	[RplRpc(RplChannel.Reliable, RplRcver.Server)]
	protected void NIRE_InventoryChangeServer(int playerID, RplId characterID, ResourceName prefab, RplId itemID, bool add, int count)
	{
		if (!NIRE_InventoryEditing.CanEdit(GetManager()))
		{
			NIRE_SendInventorySnapshot(playerID, NIRE_EInventoryResult.ACCESS_DENIED);
			return;
		}
		InventoryStorageManagerComponent inventory = NIRE_InventoryEditing.GetInventory(playerID);
		if (!inventory)
		{
			NIRE_SendInventorySnapshot(playerID, NIRE_EInventoryResult.TARGET_UNAVAILABLE);
			return;
		}
		// A dialog from before respawn must never change the new character's loadout.
		if (!characterID.IsValid() || characterID != NIRE_InventoryEditing.GetCharacterID(playerID))
		{
			NIRE_SendInventorySnapshot(playerID, NIRE_EInventoryResult.CHARACTER_CHANGED);
			return;
		}
		if (m_NIREInventoryOperation)
		{
			NIRE_SendInventorySnapshot(playerID, NIRE_EInventoryResult.BUSY);
			return;
		}
		if (!NIRE_InventoryEditing.IsValidQuantity(count) || (!add && count != 1))
		{
			NIRE_SendInventorySnapshot(playerID, NIRE_EInventoryResult.ITEM_NOT_ALLOWED);
			return;
		}
		IEntity item;
		BaseInventoryStorageComponent preferredStorage;
		if (add)
		{
			if (itemID.IsValid())
			{
				RplComponent sourceReplication = RplComponent.Cast(Replication.FindItem(itemID));
				if (sourceReplication)
					item = sourceReplication.GetEntity();
				// Plus duplicates one validated, already owned consumable, including non-catalog loadout variants.
				ResourceName ownedPrefab = NIRE_InventoryEditing.GetQuantityPrefab(inventory, item);
				if (ownedPrefab.IsEmpty() || ownedPrefab != prefab || count != 1)
				{
					NIRE_SendInventorySnapshot(playerID, NIRE_EInventoryResult.ITEM_NOT_ALLOWED);
					return;
				}
				InventoryItemComponent sourceComponent = InventoryItemComponent.Cast(item.FindComponent(InventoryItemComponent));
				if (sourceComponent.IsLocked())
				{
					NIRE_SendInventorySnapshot(playerID, NIRE_EInventoryResult.ITEM_LOCKED);
					return;
				}
				preferredStorage = sourceComponent.GetParentSlot().GetStorage();
				if (!inventory.CanInsertResourceInStorage(prefab, preferredStorage))
					preferredStorage = null;
			}
			else if (!NIRE_InventoryEditing.GetAllowedEntry(prefab))
			{
				NIRE_SendInventorySnapshot(playerID, NIRE_EInventoryResult.ITEM_NOT_ALLOWED);
				return;
			}
			if (!preferredStorage && !inventory.CanInsertResource(prefab))
			{
				NIRE_SendInventorySnapshot(playerID, NIRE_EInventoryResult.NO_SPACE);
				return;
			}
		}
		else
		{
			RplComponent replication = RplComponent.Cast(Replication.FindItem(itemID));
			if (replication)
				item = replication.GetEntity();
			if (!NIRE_InventoryEditing.OwnsItem(inventory, item))
			{
				NIRE_SendInventorySnapshot(playerID, NIRE_EInventoryResult.ITEM_NOT_OWNED);
				return;
			}
			InventoryItemComponent inventoryItem = InventoryItemComponent.Cast(item.FindComponent(InventoryItemComponent));
			if (!inventoryItem || inventoryItem.IsLocked() || !inventoryItem.GetParentSlot() || !inventory.CanRemoveItemFromStorage(item, inventoryItem.GetParentSlot().GetStorage()))
			{
				NIRE_SendInventorySnapshot(playerID, NIRE_EInventoryResult.ITEM_LOCKED);
				return;
			}
		}
		m_NIREInventoryOperation = new NIRE_InventoryOperationCallback();
		m_NIREInventoryOperation.m_Manager = this;
		m_NIREInventoryOperation.m_iPlayerID = playerID;
		m_NIREInventoryOperation.m_iRemaining = count;
		m_NIREInventoryOperation.m_CharacterID = characterID;
		m_NIREInventoryOperation.m_Prefab = prefab;
		bool accepted;
		if (add)
			accepted = inventory.TrySpawnPrefabToStorage(prefab, preferredStorage, cb: m_NIREInventoryOperation);
		else
			accepted = inventory.TryDeleteItem(item, m_NIREInventoryOperation);
		if (!accepted && m_NIREInventoryOperation)
			NIRE_InventoryOperationFinished(playerID, NIRE_EInventoryResult.OPERATION_FAILED);
	}


	void NIRE_ContinueInventoryOperation(NIRE_InventoryOperationCallback callback)
	{
		if (!callback || callback != m_NIREInventoryOperation)
			return;
		if (!NIRE_InventoryEditing.CanEdit(GetManager()))
		{
			callback.Finish(NIRE_EInventoryResult.ACCESS_DENIED);
			return;
		}
		if (callback.m_CharacterID != NIRE_InventoryEditing.GetCharacterID(callback.m_iPlayerID))
		{
			callback.Finish(NIRE_EInventoryResult.CHARACTER_CHANGED);
			return;
		}
		InventoryStorageManagerComponent inventory = NIRE_InventoryEditing.GetInventory(callback.m_iPlayerID);
		if (!inventory)
		{
			callback.Finish(NIRE_EInventoryResult.TARGET_UNAVAILABLE);
			return;
		}
		if (!NIRE_InventoryEditing.GetAllowedEntry(callback.m_Prefab))
		{
			callback.Finish(NIRE_EInventoryResult.ITEM_NOT_ALLOWED);
			return;
		}
		if (!inventory.CanInsertResource(callback.m_Prefab))
		{
			callback.Finish(NIRE_EInventoryResult.NO_SPACE);
			return;
		}
		// Multiple-count native spawning did not reliably finish its batch callbacks in the installed build.
		// Keep one real transaction in flight and recheck target and rights between individual items.
		if (!inventory.TrySpawnPrefabToStorage(callback.m_Prefab, cb: callback))
			callback.Finish(NIRE_EInventoryResult.OPERATION_FAILED);
	}

	void NIRE_InventoryOperationFinished(int playerID, NIRE_EInventoryResult result)
	{
		m_NIREInventoryOperation = null;
		NIRE_SendInventorySnapshot(playerID, result);
	}

	protected void NIRE_SendInventorySnapshot(int playerID, NIRE_EInventoryResult result)
	{
		ref array<RplId> ids = new array<RplId>();
		ref array<string> names = new array<string>();
		RplId characterID = RplId.Invalid();
		if (!NIRE_InventoryEditing.CanEdit(GetManager()))
			result = NIRE_EInventoryResult.ACCESS_DENIED;
		else
		{
			InventoryStorageManagerComponent inventory = NIRE_InventoryEditing.GetInventory(playerID);
			if (!inventory)
				result = NIRE_EInventoryResult.TARGET_UNAVAILABLE;
			else
			{
				characterID = NIRE_InventoryEditing.GetCharacterID(playerID);
				ref array<IEntity> items = new array<IEntity>();
				inventory.GetItems(items);
				foreach (IEntity item : items)
				{
					if (!NIRE_InventoryEditing.OwnsItem(inventory, item))
						continue;
					RplComponent replication = RplComponent.Cast(item.FindComponent(RplComponent));
					if (!replication || !replication.Id().IsValid())
						continue;
					ids.Insert(replication.Id());
					names.Insert(NIRE_InventoryEditing.GetItemName(item));
				}
			}
		}
		Rpc(NIRE_InventorySnapshotOwner, playerID, characterID, ids, names, result);
	}

	[RplRpc(RplChannel.Reliable, RplRcver.Owner)]
	protected void NIRE_InventorySnapshotOwner(int playerID, RplId characterID, array<RplId> ids, array<string> names, NIRE_EInventoryResult result)
	{
		NIRE_PlayerInventoryMenu nativeMenu = NIRE_PlayerInventoryMenu.GetNIREMenu();
		if (nativeMenu)
			nativeMenu.OnInventorySnapshot(playerID, characterID, result);
		NIRE_InventoryEditorDialog menu = NIRE_InventoryEditorDialog.Cast(GetGame().GetMenuManager().FindMenuByPreset(ChimeraMenuPreset.NIRE_InventoryEditor));
		if (menu)
			menu.OnInventorySnapshot(playerID, characterID, ids, names, result);
	}
}
