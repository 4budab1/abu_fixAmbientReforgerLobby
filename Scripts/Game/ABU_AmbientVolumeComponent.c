modded class PS_GameModeCoop
{
	protected float m_fABU_StoredSFXVolume = 1.0;
	protected bool m_bABU_VolumeStored = false;
	protected bool m_bABU_IsMuted = false;
	protected bool m_bABU_Initialized = false;
	protected bool m_bABU_EarplugsWasMuted = false;

	override void EOnInit(IEntity owner)
	{
		super.EOnInit(owner);
		GetGame().GetCallqueue().CallLater(ABU_Initialize, 500, false);
	}

	protected void ABU_Initialize()
	{
		if (m_bABU_Initialized)
			return;

		m_bABU_Initialized = true;
		ABU_CheckAndMuteState(GetState());
	}

	override void OnGameStateChanged()
	{
		super.OnGameStateChanged();
		ABU_CheckAndMuteState(GetState());
	}

	override void OnPlayerConnected(int playerId)
	{
		super.OnPlayerConnected(playerId);

		int localPlayerId = GetGame().GetPlayerController().GetPlayerId();
		if (playerId != localPlayerId)
			return;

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
		}
	}

	protected WCS_Earplugs_System ABU_GetEarplugsSystem()
	{
		return WCS_Earplugs_System.Cast(GetGame().GetWorld().FindSystem(WCS_Earplugs_System));
	}

	protected void ABU_StoreAndMuteVolume()
	{
		if (m_bABU_IsMuted)
			return;

		WCS_Earplugs_System earplugs = ABU_GetEarplugsSystem();
		if (earplugs)
		{
			m_bABU_EarplugsWasMuted = earplugs.bMuted;
			if (earplugs.bMuted)
			{
				AudioSystem.SetMasterVolume(AudioSystem.SFX, earplugs.SFX_DefaultVolume);
				earplugs.bMuted = false;
			}
			m_fABU_StoredSFXVolume = AudioSystem.GetMasterVolume(AudioSystem.SFX);
		}
		else
		{
			m_fABU_StoredSFXVolume = AudioSystem.GetMasterVolume(AudioSystem.SFX);
		}

		m_bABU_VolumeStored = true;
		m_bABU_IsMuted = true;
		AudioSystem.SetMasterVolume(AudioSystem.SFX, 0.0);
	}

	protected void ABU_RestoreVolume()
	{
		if (!m_bABU_VolumeStored || !m_bABU_IsMuted)
			return;

		AudioSystem.SetMasterVolume(AudioSystem.SFX, m_fABU_StoredSFXVolume);
		m_bABU_IsMuted = false;

		WCS_Earplugs_System earplugs = ABU_GetEarplugsSystem();
		if (earplugs && m_bABU_EarplugsWasMuted)
		{
			GetGame().GetCallqueue().CallLater(ABU_RestoreEarplugsState, 100, false);
		}
	}

	protected void ABU_RestoreEarplugsState()
	{
		WCS_Earplugs_System earplugs = ABU_GetEarplugsSystem();
		if (!earplugs)
			return;

		earplugs.bMuted = true;
		AudioSystem.SetMasterVolume(AudioSystem.SFX, earplugs.EarplugsVolume);
	}
}
