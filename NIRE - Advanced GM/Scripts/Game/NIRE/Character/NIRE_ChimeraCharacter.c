modded class SCR_ChimeraCharacter
{
	[RplProp(onRplName: "NIRE_OnInvisibleChanged")]
	protected bool m_bNIREInvisible;

	[RplProp()]
	protected bool m_bNIREInvulnerable;

	protected ref array<IEntity> m_aNIREHiddenEntities = {};
	protected bool m_bNIREPerceivableDisabled;

	bool NIRE_IsInvisible()
	{
		return m_bNIREInvisible;
	}

	bool NIRE_IsInvulnerable()
	{
		return m_bNIREInvulnerable;
	}

	void NIRE_SetInvisible(bool invisible)
	{
		if (Replication.IsClient() || m_bNIREInvisible == invisible)
			return;
		m_bNIREInvisible = invisible;
		Replication.BumpMe();
		NIRE_OnInvisibleChanged();
	}

	void NIRE_SetInvulnerable(bool invulnerable)
	{
		if (Replication.IsClient() || m_bNIREInvulnerable == invulnerable)
			return;
		m_bNIREInvulnerable = invulnerable;
		Replication.BumpMe();
	}

	protected void NIRE_OnInvisibleChanged()
	{
		GetGame().GetCallqueue().Remove(NIRE_UpdateVisibility);
		NIRE_UpdatePerceivable();
		NIRE_UpdateVisibility();
		// shortcut: new attachments can stay visible for 100 ms; use inventory events if noticeable.
		if (m_bNIREInvisible)
			GetGame().GetCallqueue().CallLater(NIRE_UpdateVisibility, 100, true);
	}

	protected void NIRE_UpdatePerceivable()
	{
		if (Replication.IsClient())
			return;
		PerceivableComponent perceivable = PerceivableComponent.Cast(FindComponent(PerceivableComponent));
		if (!perceivable)
			return;
		if (m_bNIREInvisible && perceivable.IsActive())
		{
			perceivable.Deactivate(this);
			m_bNIREPerceivableDisabled = true;
		}
		else if (!m_bNIREInvisible && m_bNIREPerceivableDisabled)
		{
			perceivable.Activate(this);
			m_bNIREPerceivableDisabled = false;
		}
	}

	protected bool NIRE_IsAttached(IEntity entity)
	{
		while (entity)
		{
			if (entity == this)
				return true;
			entity = entity.GetParent();
		}
		return false;
	}

	protected void NIRE_UpdateVisibility()
	{
		NIRE_UpdatePerceivable();
		// Restore only flags this mod cleared, including items detached while hidden.
		for (int i = m_aNIREHiddenEntities.Count() - 1; i >= 0; i--)
		{
			IEntity hidden = m_aNIREHiddenEntities[i];
			if (!hidden || !m_bNIREInvisible || !NIRE_IsAttached(hidden))
			{
				if (hidden)
					hidden.SetFlags(EntityFlags.VISIBLE);
				m_aNIREHiddenEntities.Remove(i);
			}
		}
		if (!m_bNIREInvisible)
			return;

		array<IEntity> hierarchy = {this};
		SCR_EntityHelper.GetHierarchyEntityList(this, hierarchy);
		foreach (IEntity entity : hierarchy)
		{
			if (entity.GetFlags() & EntityFlags.VISIBLE)
			{
				if (!m_aNIREHiddenEntities.Contains(entity))
					m_aNIREHiddenEntities.Insert(entity);
				entity.ClearFlags(EntityFlags.VISIBLE);
			}
		}
	}

	override void EOnInit(IEntity owner)
	{
		super.EOnInit(owner);
		GetGame().GetCallqueue().CallLater(NIRE_OnInvisibleChanged);
	}

	void ~SCR_ChimeraCharacter()
	{
		if (GetGame())
		{
			GetGame().GetCallqueue().Remove(NIRE_OnInvisibleChanged);
			GetGame().GetCallqueue().Remove(NIRE_UpdateVisibility);
			m_bNIREInvisible = false;
			NIRE_UpdateVisibility();
		}
	}
}
