class NIRE_AIInvisibility
{
	static bool IsIgnored(IEntity entity)
	{
		while (entity)
		{
			SCR_ChimeraCharacter character = SCR_ChimeraCharacter.Cast(entity);
			if (character)
				return character.NIRE_IsInvisible();
			entity = entity.GetParent();
		}
		return false;
	}

	static BaseTarget Filter(BaseTarget target)
	{
		if (target && IsIgnored(target.GetTargetEntity()))
			return null;
		return target;
	}
}

// Native perception can retain targets detected before the switch.
modded class SCR_AICombatComponent
{
	override void EvaluateWeaponAndTarget(out bool outWeaponEvent, out bool outSelectedTargetChanged,
		out BaseTarget outPrevTarget, out BaseTarget outCurrentTarget,
		out bool outRetreatTargetChanged, out bool outCompartmentChanged)
	{
		super.EvaluateWeaponAndTarget(outWeaponEvent, outSelectedTargetChanged, outPrevTarget, outCurrentTarget, outRetreatTargetChanged, outCompartmentChanged);
		if (m_SelectedTarget && !NIRE_AIInvisibility.Filter(m_SelectedTarget))
		{
			m_SelectedTarget = null;
			m_SelectedTargetVisible = false;
			m_SelectedTargetDestinationPos = vector.Zero;
		}
		if (m_SelectedRetreatTarget && !NIRE_AIInvisibility.Filter(m_SelectedRetreatTarget))
		{
			m_SelectedRetreatTarget = null;
			outRetreatTargetChanged = false;
		}
		outPrevTarget = NIRE_AIInvisibility.Filter(outPrevTarget);
		outCurrentTarget = NIRE_AIInvisibility.Filter(outCurrentTarget);
		outSelectedTargetChanged = outSelectedTargetChanged && outPrevTarget != outCurrentTarget;
	}

	override BaseTarget GetCurrentTarget()
	{
		return NIRE_AIInvisibility.Filter(super.GetCurrentTarget());
	}

	override BaseTarget GetRetreatTarget()
	{
		return NIRE_AIInvisibility.Filter(super.GetRetreatTarget());
	}

	override BaseTarget GetLastSeenEnemy()
	{
		return NIRE_AIInvisibility.Filter(super.GetLastSeenEnemy());
	}

	override BaseTarget GetEndangeringEnemy()
	{
		array<BaseTarget> targets = {};
		m_Perception.GetTargetsList(targets, ETargetCategory.ENEMY);
		foreach (BaseTarget target : targets)
		{
			if (target.IsEndangering() && NIRE_AIInvisibility.Filter(target))
				return target;
		}
		return null;
	}

	override bool IsEnemyKnown(IEntity ent)
	{
		return !NIRE_AIInvisibility.IsIgnored(ent) && super.IsEnemyKnown(ent);
	}
}

modded class SCR_AIGroupPerception
{
	override SCR_AITargetInfo AddOrUpdateTarget(notnull BaseTarget target, out bool outNewTarget)
	{
		if (NIRE_AIInvisibility.IsIgnored(target.GetTargetEntity()))
		{
			outNewTarget = false;
			RemoveTarget(target.GetTargetEntity());
			return null;
		}
		return super.AddOrUpdateTarget(target, outNewTarget);
	}

	override void AddOrUpdateGunshot(notnull IEntity shooter, vector worldPos, Faction faction, float timestamp, bool endangering)
	{
		if (!NIRE_AIInvisibility.IsIgnored(shooter))
			super.AddOrUpdateGunshot(shooter, worldPos, faction, timestamp, endangering);
	}

	protected override void MaintainTargets()
	{
		for (int i = m_aTargetEntities.Count() - 1; i >= 0; i--)
		{
			if (NIRE_AIInvisibility.IsIgnored(m_aTargetEntities[i]))
				RemoveTarget(i);
		}
		super.MaintainTargets();
	}
}
