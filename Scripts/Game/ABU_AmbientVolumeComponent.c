modded class PS_GameModeCoop
{
	protected bool m_bABU_IsMuted = false;
	protected bool m_bABU_EarplugsWasMuted = false;
	protected bool m_bABU_EarplugsSubscribed = false;

	override void OnGameStateChanged()
	{
		ABU_CheckAndMuteState(GetState());

		super.OnGameStateChanged();
	}

	override void EOnInit(IEntity owner)
	{
		super.EOnInit(owner);

		GetGame().GetCallqueue().CallLater(ABU_Initialize, 500, false);
	}

	protected void ABU_Initialize()
	{
		ABU_CheckAndMuteState(GetState());
	}

	protected void ABU_CheckAndMuteState(SCR_EGameModeState state)
	{
		switch (state)
		{
		case SCR_EGameModeState.PREGAME:
		case SCR_EGameModeState.SLOTSELECTION:
		case SCR_EGameModeState.CUTSCENE:
		case SCR_EGameModeState.BRIEFING:
		{
			ABU_StoreAndMuteVolume();
			break;
		}
		case SCR_EGameModeState.GAME:
		{
			ABU_RestoreVolume();
			break;
		}
		case SCR_EGameModeState.DEBRIEFING:
		case SCR_EGameModeState.POSTGAME:
		{
			if (m_bABU_IsMuted)
				ABU_RestoreVolume();
			break;
		}
		}
	}

	protected WCS_Earplugs_System ABU_GetEarplugsSystem()
	{
		return WCS_Earplugs_System.Cast(GetGame().GetWorld().FindSystem(WCS_Earplugs_System));
	}

	protected void ABU_SubscribeEarplugs()
	{
		if (m_bABU_EarplugsSubscribed)
			return;

		WCS_Earplugs_System earplugs = ABU_GetEarplugsSystem();
		if (!earplugs)
			return;

		WCS_Earplugs_System.ConnectEvent(earplugs.OnEarplugsToggled, ABU_OnEarplugsToggled);
		m_bABU_EarplugsSubscribed = true;
	}

	protected void ABU_UnsubscribeEarplugs()
	{
		if (!m_bABU_EarplugsSubscribed)
			return;

		WCS_Earplugs_System earplugs = ABU_GetEarplugsSystem();
		if (!earplugs)
			return;

		WCS_Earplugs_System.DisconnectEvents(earplugs, this);
		m_bABU_EarplugsSubscribed = false;
	}

	[ReceiverAttribute()]
	protected void ABU_OnEarplugsToggled(bool bState)
	{
		if (m_bABU_IsMuted)
			m_bABU_EarplugsWasMuted = bState;
	}

	protected void ABU_StoreAndMuteVolume()
	{
		if (m_bABU_IsMuted)
			return;

		WCS_Earplugs_System earplugs = ABU_GetEarplugsSystem();
		if (earplugs)
		{
			m_bABU_EarplugsWasMuted = earplugs.bMuted;
			ABU_SubscribeEarplugs();
		}

		m_bABU_IsMuted = true;
		AudioSystem.SetMasterVolume(AudioSystem.SFX, 0.0);
	}

	protected void ABU_RestoreVolume()
	{
		if (!m_bABU_IsMuted)
			return;

		ABU_UnsubscribeEarplugs();

		WCS_Earplugs_System earplugs = ABU_GetEarplugsSystem();
		if (earplugs)
		{
			if (m_bABU_EarplugsWasMuted)
			{
				earplugs.bMuted = true;
				earplugs.OnUserSettingsChanged();
			}
			else
			{
				AudioSystem.SetMasterVolume(AudioSystem.SFX, earplugs.SFX_DefaultVolume);
			}
		}
		else
		{
			AudioSystem.SetMasterVolume(AudioSystem.SFX, 1.0);
		}

		m_bABU_IsMuted = false;
	}
}
