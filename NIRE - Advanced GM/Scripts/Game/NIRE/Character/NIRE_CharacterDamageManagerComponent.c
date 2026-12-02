modded class SCR_CharacterDamageManagerComponent
{
	override bool HijackDamageHandling(notnull BaseDamageContext damageContext)
	{
		SCR_ChimeraCharacter character = SCR_ChimeraCharacter.Cast(GetOwner());
		// Keep engine damage handling and external spawn protection unchanged.
		if (character && character.NIRE_IsInvulnerable() && damageContext.damageValue > 0)
			return true;
		return super.HijackDamageHandling(damageContext);
	}
}
