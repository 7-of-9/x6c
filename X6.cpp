
//--------------------------------------
// (c) 1999 - 2001 Awesome Entertainment
//--------------------------------------

/* 
 * x6
 * x6.cpp
 *
 * Based on Microsoft D3D Framework code.
 *
 */

//
// TODO:
//
// 1. position indicator (1,2 etc.)
// 2. dynamic track map
// 5. get track multi-texture working.
//

#include "x6.h"






//-----------------------------------------------------------------------------
// Name: WinMain()
// Desc: Entry point to the program. Initializes everything, and goes into a
//       message-processing loop. Idle time is used to render the scene.
//-----------------------------------------------------------------------------
INT WINAPI WinMain( HINSTANCE hInst, HINSTANCE, LPSTR strCmdLine, INT )
{
    CAwesomeApp d3dApp;
	
	if( FAILED( d3dApp.Create( hInst, strCmdLine ) ) )
        return 0;

    return d3dApp.Run();
}




//-----------------------------------------------------------------------------
// Name: CAwesomeApp()
// Desc: Application constructor. Sets attributes for the app.
//-----------------------------------------------------------------------------
CAwesomeApp::CAwesomeApp():CD3DApplication()
{
	int i ;
	
//
// Instantiate support classes.
//
	m_pRegistry = new CRegistry ;
	m_pText = new CGDIFonts ;
	m_pTextures = new CTextures ;

	strcpy(m_szInit, "[App. Constructor...]") ;

//
// Initialize performance range monitors.
//
	m_fMinimalFPS = 1000.0f ;
	m_fMaximalFPS = 0.0f ;

//
// Get one-off best lap time from registry.
//
	char sz[64] ;
	sz[0] = NULL ;
	m_pRegistry->RegRead("BestLap", sz) ;
	if (sz[0])
		m_fAllTimeLocalBestLapTimeS = (float)atof(sz) ;
	else
		m_fAllTimeLocalBestLapTimeS = 0.0f ;

	if (m_fAllTimeLocalBestLapTimeS == 0)
		m_fAllTimeLocalBestLapTimeS = 10000 ;
	sprintf(sz, "%0.2f", m_fAllTimeLocalBestLapTimeS) ;


	m_Fighters = new CFighter [N_MAX_USER_SHIPS + N_MAX_COMP_SHIPS] ;


	bShowWaitingFor2P = FALSE ;


	m_strWindowTitle		 = TEXT("x6.8")  ;
	m_fnConfirmDevice		 = NULL			 ;
	m_bAppUseZBuffer		 = TRUE			 ;
    m_dwDepthBufferType		 = D3DZB_TRUE	 ;
    m_bAppUseStereo			 = TRUE			 ;
    m_bShowStats			 = TRUE			 ;

// global env.
	m_bWire					 = FALSE		 ;
	m_bFly					 = FALSE		 ;
	m_nCurFlightPathPoint	 = 0			 ;
	m_bShowCDNet			 = FALSE		 ;
	m_bShowBoundingFPPs		 = FALSE		 ;
	m_bShowBSs				 = FALSE		 ;
	m_bShowAABBs			 = FALSE		 ;
	m_bTrackTrivialRejection = FALSE		 ;
	m_bTrackPlayer			 = TRUE			 ;

	m_dwAmbientLightLevel	 = 0xff222222	 ;
	nInitStage				 = INITSTAGE_FIRST ;
	
	m_fStencilFadeMaxSecs	 = 2.00f ;
	m_fStencilFadeCurSecs	 = m_fStencilFadeMaxSecs ;
	m_ndxStencilFadeTex		 = MISC_TEX_START + 3 ;
	m_bStencilFadeExpand	 = TRUE			 ;
	m_fStencilFadeR			 = 1.0f			 ;
	m_fStencilFadeG			 = 1.0f			 ;
	m_fStencilFadeB			 = 1.0f			 ;
	m_fStencilFadeA			 = 1.0f			 ;
	m_fStencilFadeInitMag	 = 0.0f			 ;
	m_fStencilFadeMaxMag	 = 1.0f			 ;
	m_fStencilFadeRotDegPerSec = 0.0f		 ;

	m_bCustomCameraPos		 = FALSE		 ;
	pftrCameraOn			 = NULL			 ;
	fPeakFrameRate			 = 0			 ;
	fMinFrameRate			 = 1000			 ;
	m_SB = m_DB				 = 1			 ;
	m_fTotalSecsPlayTime	 = 0.0f			 ;

	m_bUI_InProgress		 = TRUE			 ;
	m_bGameInProgress		 = FALSE		 ;
	m_bReceived2PCountdownStart = FALSE		 ;
	m_bCountownInProgress	 = FALSE		 ;
	m_fCountdownSecs		 = 0.0f			 ;
	m_fSecsSinceAppStart	 = 0.0f			 ;
	m_bDone1				 = FALSE		 ;
	m_bDone2				 = FALSE		 ;
	m_bDone3				 = FALSE		 ;
	m_bDone4				 = FALSE		 ;

	m_fSecsSinceLastDanger	 = 0.0f			 ;
	m_fSecsSinceLastGo		 = 0.0f			 ;

// stats
	m_bStatsModel			 = FALSE	   	 ;
	m_bStatsSkyDome			 = FALSE		 ;
	m_bStatsGround			 = FALSE		 ;
	m_bStatsTrack			 = FALSE		 ;
	m_bStatsDevice			 = FALSE		 ;
	
// input
    m_fLMouseCapture		 = FALSE		 ;
	m_fRMouseCapture		 = FALSE		 ;
	m_fArrowLeftCapture		 = FALSE		 ;
	m_fArrowRightCapture	 = FALSE		 ;
	m_fArrowUpCapture		 = FALSE		 ;
	m_fArrowDownCapture		 = FALSE		 ;
	m_fCtrlCapture			 = FALSE		 ;
	m_fShiftCapture			 = FALSE		 ;
	m_fSpaceCapture			 = FALSE		 ;
	m_fDelCapture			 = FALSE		 ;
	m_fInsCapture			 = FALSE		 ;
	m_fEnterCapture			 = FALSE		 ;

// dp
	m_pDP = NULL ;
	m_DPSD.dwSize = (DWORD)sizeof(DPSESSIONDESC2) ;
	m_DPSD.dwFlags = DPSESSION_KEEPALIVE | DPSESSION_MIGRATEHOST /*| DPSESSION_OPTIMIZELATENCY | DPSESSION_DIRECTPLAYPROTOCOL DPSESSION_SECURESERVER*/  ;
	m_DPSD.guidInstance = GUID_NULL ;
	m_DPSD.guidApplication = GUID_NULL ;
	m_DPSD.dwMaxPlayers = N_MAX_USER_SHIPS ;
	m_DPSD.dwCurrentPlayers = 0 ;
	m_DPSD.lpszSessionNameA = "x6" ;
	m_DPSD.lpszPasswordA = "xlr8" ;
	m_DPSD.dwReserved1 = 0 ;
	m_DPSD.dwReserved2 = 0 ;
	
	m_hDPMsgEvent = NULL ;
	m_nDPSessions = 0 ;
	m_nPlayersEnumd = 0 ;
	m_nPlayersMsgs = 0 ;
	m_nMsgID = 0 ;
	m_nInMsgID = 0 ;
	m_bAllPlayersReady = FALSE ;
	for (i = 0 ; i < N_MAX_USER_SHIPS ; i ++)
	{
		m_Fighters[i].m_bActiveUserShip = FALSE ;
		m_Fighters[i].m_bReadyToPlay = FALSE ;
	}


}



//-----------------------------------------------------------------------------
// Name: OneTimeSceneInit()
// Desc: Called during initial app startup, this function performs all the
//       permanent initialization.
//-----------------------------------------------------------------------------
HRESULT CAwesomeApp::OneTimeSceneInit()
{
	return AVI_OneTimeSceneInit() ;
}




//-----------------------------------------------------------------------------
// Name: FrameMove()
// Desc: Called once per frame, the call is the entry point for animating
//       the scene.
//-----------------------------------------------------------------------------
HRESULT CAwesomeApp::FrameMove( FLOAT fTimeKey )
{
	int i ;
	static BOOL bFirstFrameMove = TRUE ;

#ifdef DEBUG_OUTPUT
	OutputDebugString("*************FrameMove: START\n") ;
#endif
	
// RETURN S_OK HERE seems to result in no errors...

	//if (!m_bHasFocus)
	//	return S_OK ;

	bShowWaitingFor2P = !ONEP_GAME && m_nPlayersEnumd < 2 && nInitStage == INITSTAGE_LOADED ;

	if (nInitStage != INITSTAGE_LOADED)
		return S_OK ;

//
// Gaurd framerate.
//
	/*if (HiResFPS > (float)MAX_FPS || HiResFPS < (float)MIN_FPS)
		return S_OK ;*/
	
	m_fSecsSinceAppStart += 1.0f / HiResFPS ;
	m_fTotalSecsPlayTime += 1.0f / HiResFPS ;

// RETURN S_OK HERE seems to result in no errors...

//
// Maintain 3,2,1 signs.
//
	//if (!m_bCountownInProgress)
	{
		if (ONEP_GAME)
			if (m_fSecsSinceAppStart > 2.0f)
				m_bCountownInProgress = TRUE ;
		if (!ONEP_GAME)
		{
			if (m_fSecsSinceAppStart > 10.0f && m_nPlayersEnumd == 2 && m_bAllPlayersReady)
				m_bCountownInProgress = TRUE ;

			if (m_DPCaps.dwFlags & DPCAPS_ISHOST)
				m_bCountownInProgress = m_bReceived2PCountdownStart ;
			else
				if (m_fSecsSinceAppStart > 3.0f && m_nPlayersEnumd == 2 && m_bAllPlayersReady)
				{
					m_bCountownInProgress = TRUE ;

					if (m_pDD && m_nPlayersEnumd > 1)
					{
						GAMEPACK info ;

						info.nMsgID = ++m_nMsgID ;
						info.nMsgType = APPUSERMSG_YOUMUSTSTARTCOUNTDOWN ;

						HRESULT hr = m_pDP->Send(m_DPIDs[0], DPID_ALLPLAYERS, 0, &info, sizeof(info)) ;
						if (hr != DP_OK)
							Msg("player send failed.") ;
					}
				}
		}
	}

#ifdef DEBUG_OUTPUT
	OutputDebugString("*************FrameMove: 1\n") ;
#endif

	if (m_bCountownInProgress)
	{
		m_fCountdownSecs += 1.0f / HiResFPS ;
	
		if (m_fCountdownSecs >= 4.0f)
		{
			m_bGameInProgress = TRUE ;
			m_bCountownInProgress = FALSE ;
		}

		if (m_fCountdownSecs <= 1.0f && m_fStencilFadeCurSecs <= 0.0f && !m_bDone1)
		{
			m_bDone1 = TRUE ;
			m_fStencilFadeMaxSecs	 = 0.25f ;
			m_fStencilFadeCurSecs	 = m_fStencilFadeMaxSecs ;
			m_ndxStencilFadeTex		 = MISC_TEX_START + 8 ;
			m_fStencilFadeR			 = 1.0f	;
			m_fStencilFadeG			 = 1.0f	;
			m_fStencilFadeB			 = 1.0f	;
			m_fStencilFadeA			 = 1.0f	;
			m_bStencilFadeExpand	 = TRUE ;
			m_fStencilFadeInitMag	 = 0.0f	;
			m_fStencilFadeMaxMag	 = +1.0f ;
			m_fStencilFadeRotDegPerSec = 0 ;
		}
		if (m_fCountdownSecs >= 1.0f && m_fCountdownSecs <= 2.0f && m_fStencilFadeCurSecs <= 0.0f && !m_bDone2)
		{
			m_bDone2 = TRUE ;
			m_fStencilFadeMaxSecs	 = 0.25f ;
			m_fStencilFadeCurSecs	 = m_fStencilFadeMaxSecs ;
			m_ndxStencilFadeTex		 = MISC_TEX_START + 7 ;
			m_fStencilFadeR			 = 1.0f	;
			m_fStencilFadeG			 = 1.0f	;
			m_fStencilFadeB			 = 1.0f	;
			m_fStencilFadeA			 = 1.0f	;
			m_bStencilFadeExpand	 = TRUE ;
			m_fStencilFadeInitMag	 = 0.0f	;
			m_fStencilFadeMaxMag	 = +1.0f ;
			m_fStencilFadeRotDegPerSec = 0  ;
		}
		if (m_fCountdownSecs >= 2.0f && m_fCountdownSecs <= 3.0f && m_fStencilFadeCurSecs <= 0.0f && !m_bDone3)
		{
			m_bDone3 = TRUE ;
			m_fStencilFadeMaxSecs	 = 0.25f ;
			m_fStencilFadeCurSecs	 = m_fStencilFadeMaxSecs ;
			m_ndxStencilFadeTex		 = MISC_TEX_START + 6 ;
			m_fStencilFadeR			 = 1.0f	;
			m_fStencilFadeG			 = 1.0f	;
			m_fStencilFadeB			 = 1.0f	;
			m_fStencilFadeA			 = 1.0f	;
			m_bStencilFadeExpand	 = TRUE ;
			m_fStencilFadeInitMag	 = 0.0f	;
			m_fStencilFadeMaxMag	 = +1.0f ;
			m_fStencilFadeRotDegPerSec = 0  ;
		}
		if (m_fCountdownSecs >= 3.0f && m_fCountdownSecs <= 4.0f && m_fStencilFadeCurSecs <= 0.0f && !m_bDone4)
		{
			m_bDone4 = TRUE ;
			m_fStencilFadeMaxSecs	 = 0.15f ;
			m_fStencilFadeCurSecs	 = m_fStencilFadeMaxSecs ;
			m_ndxStencilFadeTex		 = MISC_TEX_START + 9 ;
			m_fStencilFadeR			 = 1.0f	;
			m_fStencilFadeG			 = 1.0f	;
			m_fStencilFadeB			 = 1.0f	;
			m_fStencilFadeA			 = 1.0f	;
			m_bStencilFadeExpand	 = TRUE ;
			m_fStencilFadeInitMag	 = 0.0f	;
			m_fStencilFadeMaxMag	 = 1.0f	;
			m_fStencilFadeRotDegPerSec = 0.0f ;
			nCameraMode = IDM_CAM1 ;
		}
	}

//return S_OK ;
// RETURN S_OK HERE seems to result in no errors... (nearly 12HRS)

//
// Move sky.
//
//
// Move AVIs.
//
	/*************************************************************************************

			causes 'memory could not be written' & KMODE bluescreen

	 DANGERDANGERDANGERDANGERDANGERDANGERDANGERDANGERDANGERDANGERDANGERDANGERDANGERDANGER
	 DANGERDANGERDANGERDANGERDANGERDANGERDANGERDANGERDANGERDANGERDANGERDANGERDANGERDANGER
	 DANGERDANGERDANGERDANGERDANGERDANGERDANGERDANGERDANGERDANGERDANGERDANGERDANGERDANGER
	 *************************************************************************************/
	
 	if (m_SkyDome.GetTriangleCount())
		m_SkyDome.MoveClouds(HiResFPS) ;

		AVI_FrameMove() ;
	
	/*************************************************************************************
	 *************************************************************************************/

#ifdef DEBUG_OUTPUT
	OutputDebugString("*************FrameMove: 2\n") ;
#endif

	
// RETURN S_OK HERE: TESTING.
//	return S_OK ;



//
// Maintain max and min framerates.
//
	if (pftrCameraOn->m_fSpeed > 0)
	{
		if (HiResFPS > fPeakFrameRate)
			fPeakFrameRate = HiResFPS ;
		if (HiResFPS < fMinFrameRate)
			fMinFrameRate = HiResFPS ;
	}

//
// DP
//
	if (m_pDP)
	{
	//
	// Tell other players I am ready to play.
	//
		if (bFirstFrameMove)
		{
			bFirstFrameMove = FALSE ;
			
			GAMEPACK info ;
			info.vCenter = m_Fighters[0].vCenter ;
			info.nMsgID = ++m_nMsgID ;
			info.nMsgType = APPUSERMSG_READYNOTIFY ;
			HRESULT hr = m_pDP->Send(m_DPIDs[0], DPID_ALLPLAYERS, 0, &info, sizeof(info)) ;
			if (hr != DP_OK)
				Msg("player send failed.") ;
		}

	//
	// Enumerate players.
	//
		m_nRemoteShipEnumCounter = 1 ;
		m_nPlayersEnumd = 0 ;
		m_pDP->EnumPlayers(NULL, EnumPlayersCallback, this, DPENUMPLAYERS_ALL) ;

	//
	// Get session caps.
	//
		HRESULT hr ;
		m_DPCaps.dwSize = (DWORD)sizeof(m_DPCaps) ;
		hr = m_pDP->GetCaps(&m_DPCaps, 0) ;
		if (FAILED(hr))
			Msg("err: FrameMove GetCaps()") ;
		/*m_DPPlayerCaps.dwSize = (DWORD)sizeof(m_DPPlayerCaps) ;
		hr = m_pDP->GetPlayerCaps(m_DPIDs[0], &m_DPPlayerCaps, 0) ;
		if (FAILED(hr))
			MessageBox(NULL, "err: FrameMove GetPlayerCaps()", "", MB_OK) ;*/

		DPID from, to ;
		DWORD size = 1024 ;
		char data[1024] ;

	//
	// Retrieve @ act on ALL waiting SYSTEM msgs.
	//
		hr = DP_OK ;
		while (hr == DP_OK)
		{
			hr = m_pDP->Receive(&from, &to, DPRECEIVE_ALL, &data, &size) ;
			if (hr != DP_OK)
			{
				if (hr == DPERR_BUFFERTOOSMALL) Msg("err: FrameMove Receive() == DPERR_BUFFERTOOSMALL") ;
				if (hr != DPERR_NOMESSAGES) Msg("err: FrameMove Receive()") ;
				continue ; 
			}
			if (from == DPID_SYSMSG)
			{
				if (((DPMSG_GENERIC*)data)->dwType == DPSYS_CREATEPLAYERORGROUP)
				{	// players come...

					m_nPlayersMsgs ++ ;
					
					//MessageBox(NULL, "CREATEPLAYER", "", MB_OK) ;

					DPID newplayerid = ((DPMSG_CREATEPLAYERORGROUP*)data)->dpId ;
					
					if (AddUserShip(m_nPlayersMsgs - 1, m_nPlayersMsgs - 1) != S_OK)
						Msg("err: FrameMove() AddUserShip") ;

					//MessageBox(NULL, "CREATEPLAYER OK", "", MB_OK) ;

					m_Fighters[m_nPlayersMsgs - 1].m_DPID = newplayerid ;

					//MessageBox(NULL, "bcreatep", "", MB_OK) ;
				}
				if (((DPMSG_GENERIC*)data)->dwType == DPSYS_DESTROYPLAYERORGROUP)
				{	//...& players go.
					m_nPlayersMsgs -- ;
					for (int i = 1 ; i < N_MAX_USER_SHIPS ; i ++)
						if (m_Fighters[i].m_DPID == ((DPMSG_DESTROYPLAYERORGROUP*)data)->dpId)
						{
							m_Fighters[i].m_bActiveUserShip = FALSE ;
							//m_Fighters[i].Release() ;
						}
				}
				if (((DPMSG_GENERIC*)data)->dwType == DPSYS_HOST)
				{	// We've become the host.
					m_nRemoteShipEnumCounter = 1 ;
					m_nPlayersEnumd = 0 ;
					m_pDP->EnumPlayers(NULL, EnumPlayersCallback, this, DPENUMPLAYERS_ALL) ;
					/*for (int i = 0 ; i < m_nPlayersEnumd ; i ++)
					{
						char sz[256] ;
						sprintf(sz, "player #%d DPID=%d", i, m_DPIDs[i]) ;
						MessageBox(NULL, sz, "", MB_OK) ;
					}*/
					for (i = 0 ; i < N_MAX_USER_SHIPS ; i ++)
					{
						/*char sz[256] ;
						sprintf(sz, "%d DPIDs enumd. m_Fighters[%d]: Active=%d", m_nPlayersEnumd, i, m_Fighters[i].m_bActiveUserShip) ;
						MessageBox(NULL, sz, "", MB_OK) ;*/

						if (m_Fighters[i].m_bActiveUserShip)
						{
							BOOL bThisFightersDPIDIsPresent = FALSE ;

							for (int j = 0 ; j < m_nPlayersEnumd ; j ++)
								if (m_DPIDs[j] == m_Fighters[i].m_DPID)
									bThisFightersDPIDIsPresent = TRUE ;

							if (!bThisFightersDPIDIsPresent)
							{
								//m_nPlayersMsgs -- ;
								//m_Fighters[i].m_bActiveUserShip = FALSE ;
								/*sprintf(sz, "lost host had DPID = %d and was @ ndx# %d", (int)m_Fighters[i].m_DPID, i) ;
								MessageBox(NULL, sz, "", MB_OK) ;*/
							}
						}
					}
				}
				/*if (((DPMSG_GENERIC*)data)->dwType == DPSYS_DELETEPLAYERFROMGROUP)
				{//doesn't seem 2 b called.
					//m_nPlayersMsgs -- ;
					MessageBox(NULL, "DP Sys. Msg. : DPSYS_DELETEPLAYERFROMGROUP", "", MB_OK) ;
				}
				if (((DPMSG_GENERIC*)data)->dwType == DPSYS_SESSIONLOST)
				{//hm...
					MessageBox(NULL, "DP Sys. Msg. : DPSYS_SESSIONLOST", "", MB_OK) ;
				}*/
			}
//
// DP RECEIVE
//
			else
			{
				if (((GAMEPACK*)data)->nMsgType == APPUSERMSG_READYNOTIFY)
				{	
					// someone's ready 2 play!

					// restate our readiness.
					//if (!m_bAllPlayersReady)
					{
						GAMEPACK info ;
						info.vCenter = m_Fighters[0].vCenter ;
						info.nMsgID = ++m_nMsgID ;
						info.nMsgType = APPUSERMSG_READYNOTIFY ;
						if (m_pDP->Send(m_DPIDs[0], DPID_ALLPLAYERS, 0, &info, sizeof(info)) != DP_OK)
							Msg("player send failed.") ;
					}

					// add the new guy!
					for (int i = 1 ; i < N_MAX_USER_SHIPS ; i ++)
					{
						if (m_Fighters[i].m_DPID == from)
							m_Fighters[i].m_bReadyToPlay = TRUE ;
						
						if (m_Fighters[i].GetTriangleCount())
							m_bAllPlayersReady = m_Fighters[i].m_bReadyToPlay ;
					}
				}

				if (((GAMEPACK*)data)->nMsgType == APPUSERMSG_UPDATEPOS)
				{	
					// someone's telling us they've moved!

					BOOL bFound = FALSE ;
					for (int i = 1 ; i < N_MAX_USER_SHIPS ; i ++)
						if (m_Fighters[i].m_DPID == from)
							bFound = TRUE ;
					if (!bFound)
					{
						char sz[256];
						sprintf(sz,"msg. from unknown DPID %lu", (unsigned long)from) ;
						Msg(sz) ;
					}

					for (i = 1 ; i < N_MAX_USER_SHIPS ; i ++)
						if (m_Fighters[i].m_bActiveUserShip && m_Fighters[i].m_DPID == from)
						{
							// this guy has moved:
							m_nInMsgID = (((GAMEPACK*)data)->nMsgID) ;
							m_Fighters[i].MoveTo(&m_vEyePt, &m_vLookAtPt, &(((GAMEPACK*)data)->vCenter)) ;
							m_Fighters[i].SetOrientationY(&m_vEyePt, &m_vLookAtPt, (((GAMEPACK*)data)->fOrientationY)) ;
							m_Fighters[i].SetRollAngle(&m_vEyePt, &m_vLookAtPt, (((GAMEPACK*)data)->fRollAngle)) ;
							m_Fighters[i].m_bExploding = ((GAMEPACK*)data)->bExploding ;
							
							m_Fighters[i].m_ndxFPP2 = ((GAMEPACK*)data)->ndxFPP2 ;
							m_Fighters[i].m_nCurLap = ((GAMEPACK*)data)->nCurLap ;
						}
				}

				if (((GAMEPACK*)data)->nMsgType == APPUSERMSG_YOUAREHIT)
				{
					// someone has hit us, and is informing us of our new velocity.

					m_nInMsgID = (((GAMEPACK*)data)->nMsgID) ;
					m_Fighters[0].m_fVelocityX =  ((GAMEPACK*)data)->vNewVelocity.x ;
					m_Fighters[0].m_fVelocityY =  ((GAMEPACK*)data)->vNewVelocity.y ;
					m_Fighters[0].m_fVelocityZ =  ((GAMEPACK*)data)->vNewVelocity.z ;
				}
				
				if (((GAMEPACK*)data)->nMsgType == APPUSERMSG_YOUAREHITBYMISSILE)
				{
					// someone has shot us, and is informing us.

					m_nInMsgID = (((GAMEPACK*)data)->nMsgID) ;
					m_Fighters[0].m_bHitByExternalMissile = TRUE ;
				}
				
				if (((GAMEPACK*)data)->nMsgType == APPUSERMSG_YOUMUSTSTARTCOUNTDOWN)
				{
					m_bReceived2PCountdownStart = TRUE ;
				}
			}
		}

		if (!m_bAllPlayersReady)
			return S_OK ;
	}

#ifdef DEBUG_OUTPUT
	OutputDebugString("*************FrameMove: 3\n") ;	
#endif

//
// Rotate track lights, slightly.
//
	/*for (int j = 0 ; j < m_Track.nSegments ; j ++)
		for (int i = 0 ; i < m_Track.Segments[j].nLights ; i ++)
		{
			RotateVectorY(&m_Track.Segments[j].lytLights[i].dvPosition, 2.0f,
						 &(m_Track.Segments[j].lytLights[i].dvPosition - D3DVECTOR(0, 0, 1))) ;
		}*/
						  


		
// RETURN S_OK HERE: SEEMS OK




//
// Quantify mouse movement:
//
    GetCursorPos(&m_ptCursor2) ;
	int m_dx = m_ptCursor2.x - m_ptCursor1.x ;
    int m_dy = m_ptCursor2.y - m_ptCursor1.y ;
	
	WINDOWPLACEMENT wp ;
	GetWindowPlacement(m_hWnd, &wp) ;
	
	if (m_fLMouseCapture || m_fRMouseCapture)
	{
		SetCursorPos(wp.rcNormalPosition.left + 50, wp.rcNormalPosition.top + 50) ;
		GetCursorPos(&m_ptCursor1) ;
	}
	else
		memcpy(&m_ptCursor1, &m_ptCursor2, sizeof(POINT)) ;


	
// RETURN S_OK HERE: BLUESCREENED.


	
//
// Traverse pre-calculated flight-path:
//
	static nCurInterpolate = 0 ;
	#define MAX_INTERPOLATE 90

	if (m_bFly)
	{
		D3DVECTOR v1, v2, d, n ;
		unsigned ndx ;

		v1 = m_Track.vFlightPathPoints [m_nCurFlightPathPoint + 0] ;
		ndx = m_Track.GetFPPndx(m_nCurFlightPathPoint, +1) ;
		v2 = m_Track.vFlightPathPoints [ndx] ;
		n = v1 + ((v2 - v1) / MAX_INTERPOLATE) * (float)nCurInterpolate ;
		m_vEyePt	= n + D3DVECTOR (0.0f, 0.4f, 0.0f) ;

		ndx = m_Track.GetFPPndx(m_nCurFlightPathPoint, +5) ;
		v1 = m_Track.vFlightPathPoints [ndx] ;
		ndx = m_Track.GetFPPndx(m_nCurFlightPathPoint, +6) ;
		v2 = m_Track.vFlightPathPoints [ndx] ;
		n = v1 + ((v2 - v1) / MAX_INTERPOLATE) * (float) nCurInterpolate ;
		m_vLookAtPt	= n + D3DVECTOR (0.0f, 0.4f, 0.0f) ;

		SetViewParams (&m_vEyePt, &m_vLookAtPt, &m_vUpVec, 0.1f) ;
		
		nCurInterpolate ++ ;
		if (nCurInterpolate == MAX_INTERPOLATE)
		{
			m_nCurFlightPathPoint ++ ;
			nCurInterpolate = 0 ;
			if (m_nCurFlightPathPoint == m_Track.nFlightPathPoints - 10)
				m_nCurFlightPathPoint = 0 ;
		}

		return S_OK ;
	}
	
//
// Rotate the camera (left and right):
//
	if (m_fCtrlCapture && (m_fArrowLeftCapture || m_fArrowRightCapture))
	{
		D3DMATRIX m0, m1, m2, m ;
		D3DVECTOR vNewLookAtPt ;
		float speed = (m_fArrowLeftCapture ? -0.02f : +0.02f) * (60.0f / HiResFPS) ;

		D3DUtil_SetTranslateMatrix  (m0, -m_vEyePt[0], -m_vEyePt[1], -m_vEyePt[2]) ;
		D3DUtil_SetRotateYMatrix (m1, speed) ;
        D3DUtil_SetTranslateMatrix  (m2, +m_vEyePt[0], +m_vEyePt[1], +m_vEyePt[2]) ;

		D3DUtil_SetIdentityMatrix (m) ;
		D3DMath_MatrixMultiply (m, m, m0) ;
		D3DMath_MatrixMultiply (m, m, m1) ;
		D3DMath_MatrixMultiply (m, m, m2) ;

		D3DMath_VectorMatrixMultiply (vNewLookAtPt, m_vLookAtPt, m) ;
		memcpy (&m_vLookAtPt, &vNewLookAtPt, sizeof(D3DVECTOR)) ;

		SetViewParams (&m_vEyePt, &m_vLookAtPt, &m_vUpVec, 0.1f) ;
		
		m_bCustomCameraPos = TRUE ;

		return S_OK ;
	}
	
//
// Rotate the camera (all planes):
//
    if (m_fRMouseCapture)
    {
        D3DMATRIX mX, mY ;
		D3DVECTOR vNewLookAtPt ;
        
		D3DUtil_SetRotateYMatrix (mX,  m_dx * 0.5f * g_PI / 1024.0f) ;
        D3DUtil_SetRotateXMatrix (mY, -m_dy * 0.5f * g_PI / 1024.0f) ;

		D3DMath_VectorMatrixMultiply (vNewLookAtPt, m_vLookAtPt, mX) ;
		memcpy (&m_vLookAtPt, &vNewLookAtPt, sizeof(D3DVECTOR)) ;
		D3DMath_VectorMatrixMultiply (vNewLookAtPt, m_vLookAtPt, mY) ;
		memcpy (&m_vLookAtPt, &vNewLookAtPt, sizeof(D3DVECTOR)) ;

		SetViewParams (&m_vEyePt, &m_vLookAtPt, &m_vUpVec, 0.1f) ;
		
		m_bCustomCameraPos = TRUE ;
		//return S_OK ;
    }
	else
	{
		m_bCustomCameraPos = FALSE ;
	}

//
// Move the camera (up and down).
//
    if (m_fCtrlCapture && m_fShiftCapture && (m_fArrowUpCapture || m_fArrowDownCapture))
    {
		D3DVECTOR vNewEyePt, vNewLookAtPt ;
		D3DMATRIX m ;
		float dx, dy, dz ;

		dx = 0.0f ;
		dy = (m_fArrowUpCapture ? +.01f : -.01f) * (60.0f / HiResFPS) ;
		dz = 0.0f ;
		
        D3DUtil_SetTranslateMatrix  (m, dx, dy, dz) ;
		D3DMath_VectorMatrixMultiply (vNewEyePt, m_vEyePt, m) ;
		D3DMath_VectorMatrixMultiply (vNewLookAtPt, m_vLookAtPt, m) ;
		memcpy (&m_vEyePt, &vNewEyePt, sizeof(D3DVECTOR)) ;
		memcpy (&m_vLookAtPt, &vNewLookAtPt, sizeof(D3DVECTOR)) ;

		SetViewParams (&m_vEyePt, &m_vLookAtPt, &m_vUpVec, 0.1f) ;
		
		m_bCustomCameraPos = TRUE ;
		
		return S_OK ;
	}

//
// Move the camera (forward and backwards).
//
    if (m_fCtrlCapture && !m_fShiftCapture && (m_fArrowUpCapture || m_fArrowDownCapture))
    {
		D3DVECTOR d = m_vEyePt - m_vLookAtPt, vNewEyePt, vNewLookAtPt ;
		D3DMATRIX m ;
		float dx, dy, dz, speed = (m_fArrowUpCapture ? -.01f : +.01f) * (60.0f / HiResFPS) ;
		
		dx = d.x * speed ;
		dy = d.y * speed ;
		dz = d.z * speed ;
        D3DUtil_SetTranslateMatrix  (m, dx, dy, dz) ;
		D3DMath_VectorMatrixMultiply (vNewEyePt, m_vEyePt, m) ;
		D3DMath_VectorMatrixMultiply (vNewLookAtPt, m_vLookAtPt, m) ;
		memcpy (&m_vEyePt, &vNewEyePt, sizeof(D3DVECTOR)) ;
		memcpy (&m_vLookAtPt, &vNewLookAtPt, sizeof(D3DVECTOR)) ;

		SetViewParams (&m_vEyePt, &m_vLookAtPt, &m_vUpVec, 0.1f) ;
		
		m_bCustomCameraPos = TRUE ;
		
		return S_OK ;
	}

// RETURN S_OK HERE: ?
	//return S_OK ;

//
// Maintain user-controlled ships.
//

	if (AvgFPS > MIN_FPS && AvgFPS < MAX_FPS)
	{
		if (AvgFPS < m_fMinimalFPS)
			m_fMinimalFPS = AvgFPS ;

		if (AvgFPS > m_fMaximalFPS)
			m_fMaximalFPS = AvgFPS ;
	}

#ifdef DEBUG_OUTPUT
	OutputDebugString("*************FrameMove: 4 (User Ship)\n") ;	
#endif

#ifdef DEBUG_EXCLUDE_X6_FRAMEMOVE
#pragma message( "          ********************************")
#pragma message( "          * EXLUDING: X6.CPP FrameMove() *")
#pragma message( "          ********************************")
	return S_OK ;
#endif

	for (i = 0 ; i < N_MAX_USER_SHIPS ; i ++)
	{
		// is ship local?
		if (m_Fighters[i].m_bActiveUserShip && m_Fighters[i].m_DPID == m_DPIDs[0])
		{
				CFighter *pCD_ftrs[N_MAX_COMP_SHIPS + N_MAX_USER_SHIPS] ;
				for (int j = 0, k = 0 ; j < N_MAX_COMP_SHIPS + N_MAX_USER_SHIPS ; j ++)
					if (i != j && (m_Fighters[j].m_bActiveUserShip || m_Fighters[j].m_bActiveComputerShip))
						pCD_ftrs[k++] = &m_Fighters[j] ;
				pCD_ftrs[k++] = NULL ;

				BOOL bCD_ftrs[N_MAX_COMP_SHIPS + N_MAX_USER_SHIPS] ;
				for (j = 0 ; j < N_MAX_COMP_SHIPS + N_MAX_USER_SHIPS ; j ++)
					bCD_ftrs[j] = FALSE ;

				BOOL bCD_MF_ftrs[N_MAX_COMP_SHIPS + N_MAX_USER_SHIPS] ;
				for (j = 0 ; j < N_MAX_COMP_SHIPS + N_MAX_USER_SHIPS ; j ++)
					bCD_MF_ftrs[j] = FALSE ;

			if (m_Fighters[i].m_bUserControl)
			{
				BOOL bShowPainOverlay ;

				/*m_Fighters[i].FrameMove(
rnd() > 0.55f,//( m_bGameInProgress && !m_fCtrlCapture && m_fArrowLeftCapture) ,
rnd() > 0.525f,///( m_bGameInProgress && !m_fCtrlCapture && m_fArrowRightCapture) ,
1,// (!m_Fighters[i].m_bRaceOver && m_bGameInProgress && !m_fCtrlCapture && m_fArrowUpCapture) ,
0,// (!m_Fighters[i].m_bRaceOver && m_bGameInProgress && !m_fCtrlCapture && m_fArrowDownCapture),
!m_Fighters[i].m_bRaceOver && m_bGameInProgress && !m_fCtrlCapture && m_fSpaceCapture,
!m_Fighters[i].m_bRaceOver && m_bGameInProgress && !m_fCtrlCapture && (m_fDelCapture || m_fInsCapture),
!m_Fighters[i].m_bRaceOver && m_bGameInProgress && !m_fCtrlCapture && (m_fLMouseCapture || m_fEnterCapture),
										&m_vEyePt,
										&m_vLookAtPt,
										&m_vUpVec,
										HiResFPS,
										&m_Track,
										m_pd3dDevice,
										&pCD_ftrs[0],
										&bCD_ftrs[0],
										&bCD_MF_ftrs[0],
										m_bGameInProgress,
										&bShowPainOverlay
										) ;*/

				/*m_Fighters[i].FrameMove(
( m_bGameInProgress && !m_fCtrlCapture && m_fArrowLeftCapture), //|| ((m_dx < 0 && (m_fLMouseCapture || m_fRMouseCapture) && !m_fCtrlCapture)),
( m_bGameInProgress && !m_fCtrlCapture && m_fArrowRightCapture), //|| ((m_dx > 0 && (m_fLMouseCapture || m_fRMouseCapture) && !m_fCtrlCapture)),
(!m_Fighters[i].m_bRaceOver && m_bGameInProgress && !m_fCtrlCapture && m_fArrowUpCapture), //|| (m_fLMouseCapture && !m_fCtrlCapture),
(!m_Fighters[i].m_bRaceOver && m_bGameInProgress && !m_fCtrlCapture && m_fArrowDownCapture),
!m_Fighters[i].m_bRaceOver && m_bGameInProgress && !m_fCtrlCapture && m_fSpaceCapture,
!m_Fighters[i].m_bRaceOver && m_bGameInProgress && !m_fCtrlCapture && (m_fDelCapture || m_fInsCapture),
!m_Fighters[i].m_bRaceOver && m_bGameInProgress && !m_fCtrlCapture && (m_fLMouseCapture || m_fEnterCapture),
										&m_vEyePt,
										&m_vLookAtPt,
										&m_vUpVec,
										HiResFPS,
										&m_Track,
										m_pd3dDevice,
										&pCD_ftrs[0],
										&bCD_ftrs[0],
										&bCD_MF_ftrs[0],
										m_bGameInProgress,
										&bShowPainOverlay
										) ;*/

			float ap = m_Fighters[i].AUTOPILOT_ForwardFPPIsOnLeftOrRight(&m_Track) ;
			BOOL bUserInput ;
			bUserInput = m_fArrowLeftCapture || m_fArrowRightCapture || m_fArrowUpCapture || m_fArrowDownCapture ;

				m_Fighters[i].FrameMove(
					!(m_Fighters[i].m_fVelocityX == 0 && m_Fighters[i].m_fVelocityY == 0 && m_Fighters[i].m_fVelocityZ == 0) &&
					(!bUserInput
						? !m_Fighters[i].m_bRaceOver && ap < 0 && ap < -4
						: ( m_bGameInProgress && !m_fCtrlCapture && m_fArrowLeftCapture)
					),

					!(m_Fighters[i].m_fVelocityX == 0 && m_Fighters[i].m_fVelocityY == 0 && m_Fighters[i].m_fVelocityZ == 0) &&
					(!bUserInput
						? !m_Fighters[i].m_bRaceOver && ap > 0 && ap > +4
						: ( m_bGameInProgress && !m_fCtrlCapture && m_fArrowRightCapture)
					),

					(!bUserInput
						? (1 && !m_Fighters[i].m_bRaceOver && m_bGameInProgress)
						: (!m_Fighters[i].m_bRaceOver && m_bGameInProgress && !m_fCtrlCapture && m_fArrowUpCapture)
					),// && m_Fighters[0].m_fSpeed != 0.0f,

					(!bUserInput
						? (0 && !m_Fighters[i].m_bRaceOver && m_bGameInProgress && fabs(ap) > 5 && m_Fighters[i].m_nCollisionHistory > 50)
						: (!m_Fighters[i].m_bRaceOver && m_bGameInProgress && !m_fCtrlCapture && m_fArrowDownCapture)
					),
					(!bUserInput
						? (rnd() < 0.003f)
						: (!m_Fighters[i].m_bRaceOver && m_bGameInProgress && !m_fCtrlCapture && m_fSpaceCapture)
					),

					(!bUserInput
						? FALSE
						: (!m_Fighters[i].m_bRaceOver && m_bGameInProgress && !m_fCtrlCapture && (m_fDelCapture || m_fInsCapture))
					),

					FALSE,
									&m_vEyePt,
									&m_vLookAtPt,
									&m_vUpVec,
									HiResFPS,
									&m_Track,
									m_pd3dDevice,
									&pCD_ftrs[0],
									&bCD_ftrs[0],
									&bCD_MF_ftrs[0],
									m_bGameInProgress,
									&bShowPainOverlay
								) ;

				if (!bUserInput)
				{
					if (rnd() < 0.03f)
					{
						float a = rnd() ;
						if (a < 0.5f)
							nCameraMode = IDM_CAM1 ;
						else if (a < 0.6f)
							nCameraMode = IDM_CAM1 ;
						else if (a < 0.7f)
							nCameraMode = IDM_CAM4 ;
						else if (a < 0.8f)
							nCameraMode = IDM_CAM6 ;
						else if (a < 0.9f)
							nCameraMode = IDM_CAM6 ;
						SetCamera() ;
					}
				}


				for (j = 0 ; j < N_MAX_COMP_SHIPS + N_MAX_USER_SHIPS ; j ++)
				{
					if (bCD_MF_ftrs[j]) // M-F collision
					{
						for (int i = 0 ; i < N_MAX_COMP_SHIPS + N_MAX_USER_SHIPS ; i ++)
				 /*|| (m_fLMouseCapture && !m_fCtrlCapture)*/		{
							if (pCD_ftrs[j] == &m_Fighters[i])
							{
								m_Fighters[i].m_bHitByExternalMissile = TRUE ;
//
// DP SEND
//
								if (m_pDD && m_nPlayersEnumd > 1/* && m_bAllShipsReady*/)
								{
									GAMEPACK info ;

									info.nMsgID = ++m_nMsgID ;
									info.nMsgType = APPUSERMSG_YOUAREHITBYMISSILE ;

									HRESULT hr = m_pDP->Send(m_DPIDs[0], m_Fighters[i].m_DPID, 0, &info, sizeof(info)) ;
									if (hr != DP_OK)
										Msg("player send failed.") ;
								}
							}
						}
					}

					if (bCD_ftrs[j])	// F-F collision
					{
						for (int i = 0 ; i < N_MAX_COMP_SHIPS + N_MAX_USER_SHIPS ; i ++)
						{
							//
							// do we have a collision on a remote user ship?
							// if so, pass the ship's new velocity on to remote pc.
							//
							if (pCD_ftrs[j] == &m_Fighters[i] && m_Fighters[i].m_bActiveUserShip)
							{
//
// DP SEND
//
								if (m_pDD && m_nPlayersEnumd > 1/* && m_bAllShipsReady*/)
								{
									GAMEPACK info ;

									info.nMsgID = ++m_nMsgID ;
									info.nMsgType = APPUSERMSG_YOUAREHIT ;
									info.vNewVelocity = D3DVECTOR(m_Fighters[i].m_fVelocityX,
																  m_Fighters[i].m_fVelocityY,
																  m_Fighters[i].m_fVelocityZ) ;

									HRESULT hr = m_pDP->Send(m_DPIDs[0], m_Fighters[i].m_DPID, 0, &info, sizeof(info)) ;
									if (hr != DP_OK)
										Msg("player send failed.") ;
								}

							}
						}
					}
				}

				if (m_Fighters[i].m_bExploding)
				{
					nCameraMode = IDM_CAM5 ;
				}
				if (m_Fighters[i].m_bResetCamera)
				{
					nCameraMode = IDM_CAM1 ;
				}
				
				// maintain WIN & LOSE indicators
				if ( (ONEP_GAME && N_COMP_SHIPS > 0) ||
				    (!ONEP_GAME && m_nPlayersEnumd > 1))

					if (m_Fighters[i].m_nCurLap == NO_LAPS + 1)
					{
						ComputeRelativePositions() ;

						m_Fighters[i].m_bRaceOver = TRUE ;

						m_Fighters[i].m_bMaintainHUD = FALSE ;
						/*m_Fighters[i].m_fVelocityX = 0.0f ;
						m_Fighters[i].m_fVelocityY = 0.0f ;
						m_Fighters[i].m_fVelocityZ = 0.0f ;*/
						
						/*char sz[256] ;
						sprintf(sz, "Fighter finished. lap = %d pos = %d", m_Fighters[i].m_nCurLap, m_Fighters[i].m_nPos) ;
						MessageBox(NULL, sz, "", MB_OK) ;*/

						if (m_fStencilFadeCurSecs <= 0.0f)
						{
							if (m_Fighters[i].m_nPos == 1)
							{ 
								// WINNER!
								m_fStencilFadeMaxSecs = 0.5f ;
								m_ndxStencilFadeTex = MISC_TEX_START + 12 ;
								m_fStencilFadeCurSecs = m_fStencilFadeMaxSecs ;
								m_bStencilFadeExpand = TRUE ;
								m_fStencilFadeR = 0.0f ;
								m_fStencilFadeG = 0.75f ;
								m_fStencilFadeB = 0.0f ;
								m_fStencilFadeA = 1.0f ;
								m_fStencilFadeInitMag = -0.5f ;
								m_fStencilFadeRotDegPerSec = 0.0f ;
								m_fStencilFadeMaxMag = -1.5f ;
							}
							if (m_Fighters[i].m_nPos != 1)
							{
								// LOSER.
								m_fStencilFadeMaxSecs = 2.0f ;
								m_ndxStencilFadeTex = MISC_TEX_START + 13 ;
								m_fStencilFadeCurSecs = m_fStencilFadeMaxSecs ;
								m_bStencilFadeExpand = TRUE ;
								m_fStencilFadeR = 0.75f ;
								m_fStencilFadeG = 0.0f ;
								m_fStencilFadeB = 0.0f ;
								m_fStencilFadeA = 1.0f ;
								m_fStencilFadeInitMag = -0.5f ;
								m_fStencilFadeRotDegPerSec = 0.0f ;
								m_fStencilFadeMaxMag = -1.5f ;
							}
						}
					}
				
				// maintain PAIN indicator
				if (bShowPainOverlay /*&& m_fStencilFadeCurSecs <= 0.0f*/)
				{
					m_fStencilFadeMaxSecs = 0.2f ;
					m_fStencilFadeCurSecs = m_fStencilFadeMaxSecs ;
					m_ndxStencilFadeTex = -1 ;
					m_fStencilFadeR = 1.0f  ;
					m_fStencilFadeG = 0.0f  ;
					m_fStencilFadeB = 0.0f  ;
					m_fStencilFadeA = 0.5f ;
					m_bStencilFadeExpand = FALSE ;
					m_fStencilFadeInitMag = -0.0f ;
					m_fStencilFadeMaxMag = -0.0f ;
					m_fStencilFadeRotDegPerSec = 0.0f ;
				}

				// maintain danger SHIELD LOW indicator
				/*if (m_Fighters[i].m_fShieldLevel < 0.25f && m_fStencilFadeCurSecs <= 0.0f)
				{
					if (m_fSecsSinceLastDanger < 0.1f)
						m_fSecsSinceLastDanger += 1.0f / HiResFPS ;
					else
					{
						m_fSecsSinceLastDanger = 0.0f ;
						m_fStencilFadeMaxSecs = 2.0f ;
						m_ndxStencilFadeTex = MISC_TEX_START + 14 ;
						m_fStencilFadeCurSecs = m_fStencilFadeMaxSecs ;
						m_bStencilFadeExpand = TRUE ;
						m_fStencilFadeR = 0.75f ;
						m_fStencilFadeG = 0.0f ;
						m_fStencilFadeB = 0.0f ;
						m_fStencilFadeA = 1.0f ;
						m_fStencilFadeInitMag = -0.25f ;
						m_fStencilFadeRotDegPerSec = 0.0f ;
						m_fStencilFadeMaxMag = -0.5f ;
					}
				}*/

				// maintain WRONG WAY indicator
				if (m_Fighters[i].m_fFPPDirection < -3.0f && m_fStencilFadeCurSecs <= 0.0f)
				{
					m_fStencilFadeMaxSecs = 2.0f ;
					m_ndxStencilFadeTex = MISC_TEX_START + 5 ;
					m_fStencilFadeCurSecs = m_fStencilFadeMaxSecs ;
					m_bStencilFadeExpand = TRUE ;
					m_fStencilFadeR = 0.75f ;
					m_fStencilFadeG = 0.0f ;
					m_fStencilFadeB = 0.0f ;
					m_fStencilFadeA = 1.0f ;
					m_fStencilFadeInitMag = -0.5f ;
					m_fStencilFadeRotDegPerSec = 0.0f ;
					m_fStencilFadeMaxMag = -1.5f ;
				}
				else
				{
					// maintain GO indicator
					if (m_Fighters[i].m_fSpeed == 0.0f && m_bGameInProgress)
					{
						if (m_fSecsSinceLastGo < 3.0f)
							m_fSecsSinceLastGo += 1.0f / HiResFPS ;
						else
							if (m_fStencilFadeCurSecs <= 0.0f)
							{
								m_fSecsSinceLastGo = 0.0f ;
								m_fStencilFadeMaxSecs = 0.15f ;
								m_fStencilFadeCurSecs = m_fStencilFadeMaxSecs ;
								m_ndxStencilFadeTex = MISC_TEX_START + 9 ;
								m_fStencilFadeR = 1.0f ;
								m_fStencilFadeG = 1.0f ;
								m_fStencilFadeB = 1.0f ;
								m_fStencilFadeA = 1.0f ;
								m_fStencilFadeRotDegPerSec = 0.0f ;
								m_bStencilFadeExpand	 = TRUE ;
								m_fStencilFadeInitMag	 = 0.0f	;
								m_fStencilFadeMaxMag	 = 1.0f	;
							}
					}
				}
			}

//
// DP SEND
//
			// tell the other players where i am
			if (m_pDD && m_nPlayersEnumd > 1/* && m_bAllShipsReady*/)
			{
				GAMEPACK info ;

				info.vCenter = m_Fighters[0].vCenter ;
				info.bExploding = m_Fighters[0].m_bExploding ;
				info.fOrientationY = m_Fighters[0].m_fOrientationY ;
				info.fRollAngle = m_Fighters[0].m_fRollAngle ;
				
				info.ndxFPP2 = m_Fighters[0].m_ndxFPP2 ;
				info.nCurLap = m_Fighters[0].m_nCurLap ;

				info.nMsgID = ++m_nMsgID ;
				info.nMsgType = APPUSERMSG_UPDATEPOS ;

				HRESULT hr = m_pDP->Send(m_DPIDs[0], DPID_ALLPLAYERS, 0, &info, sizeof(info)) ;
				if (hr != DP_OK)
					Msg("player send failed.") ;
			}
		}
	}
	if (!m_bCustomCameraPos && !m_fRMouseCapture)
		SetCamera() ;


//
// Maintain computer-controlled ships.
//
	
#ifdef DEBUG_OUTPUT
	OutputDebugString("*************FrameMove: 5 (Comp Ships)\n") ;	
#endif

	for (i = N_MAX_USER_SHIPS ; i < N_MAX_USER_SHIPS + N_MAX_COMP_SHIPS ; i ++)
	{
		if (m_Fighters[i].GetTriangleCount())
		{

#ifdef DEBUG_OUTPUT
	OutputDebugString("*************FrameMove: 5.1\n") ;	
#endif
			CFighter *pCD_ftrs[N_MAX_COMP_SHIPS + N_MAX_USER_SHIPS] ;
			for (int j = 0, k = 0 ; j < N_MAX_COMP_SHIPS + N_MAX_USER_SHIPS ; j ++)
				if (i != j && (m_Fighters[j].m_bActiveUserShip || m_Fighters[j].m_bActiveComputerShip))
					pCD_ftrs[k++] = &m_Fighters[j] ;
			pCD_ftrs[k++] = NULL ;

			BOOL bCD_ftrs[N_MAX_COMP_SHIPS + N_MAX_USER_SHIPS] ;
			for (j = 0 ; j < N_MAX_COMP_SHIPS + N_MAX_USER_SHIPS ; j ++)
				bCD_ftrs[j] = FALSE ;

			BOOL bCD_MF_ftrs[N_MAX_COMP_SHIPS + N_MAX_USER_SHIPS] ;
			for (j = 0 ; j < N_MAX_COMP_SHIPS + N_MAX_USER_SHIPS ; j ++)
				bCD_MF_ftrs[j] = FALSE ;

#ifdef DEBUG_OUTPUT
	OutputDebugString("*************FrameMove: 5.2\n") ;	
#endif
			//MessageBox(NULL, "1", "", MB_OK) ;
			float ap = m_Fighters[i].AUTOPILOT_ForwardFPPIsOnLeftOrRight(&m_Track) ;
			BOOL bShowPainOverlay ;

#ifdef DEBUG_OUTPUT
	OutputDebugString("*************FrameMove: 5.3\n") ;	
#endif
				m_Fighters[i].FrameMove(
					!(m_Fighters[i].m_fVelocityX == 0 && m_Fighters[i].m_fVelocityY == 0 && m_Fighters[i].m_fVelocityZ == 0) &&
					!m_Fighters[i].m_bRaceOver && ap < 0 && ap < -4,

					!(m_Fighters[i].m_fVelocityX == 0 && m_Fighters[i].m_fVelocityY == 0 && m_Fighters[i].m_fVelocityZ == 0) &&
					!m_Fighters[i].m_bRaceOver && ap > 0 && ap > +4,

					1 && !m_Fighters[i].m_bRaceOver && m_bGameInProgress && fabs(ap) < 15,// && m_Fighters[0].m_fSpeed != 0.0f,
					0 && !m_Fighters[i].m_bRaceOver && m_bGameInProgress && fabs(ap) > 5 && m_Fighters[i].m_nCollisionHistory > 50,
					FALSE,
					FALSE,
					FALSE,
									&m_vEyePt,
									&m_vLookAtPt,
									&m_vUpVec,
									HiResFPS,
									&m_Track,
									m_pd3dDevice,
									&pCD_ftrs[0],
									&bCD_ftrs[0],
									&bCD_MF_ftrs[0],
									m_bGameInProgress,
									&bShowPainOverlay
								) ;
#ifdef DEBUG_OUTPUT
	OutputDebugString("*************FrameMove: 5.4\n") ;
#endif


				// maintain WIN & LOSE state
				if (m_Fighters[i].m_nCurLap == NO_LAPS + 1)
				{
					m_Fighters[i].m_bRaceOver = TRUE ;
					m_Fighters[i].m_bMaintainHUD = FALSE ;
					/*m_Fighters[i].m_fVelocityX = 0.0f ;
					m_Fighters[i].m_fVelocityY = 0.0f ;
					m_Fighters[i].m_fVelocityZ = 0.0f ;*/
				}

				for (j = 0 ; j < N_MAX_COMP_SHIPS + N_MAX_USER_SHIPS ; j ++)
					if (bCD_ftrs[j])
					{
						for (int i = 0 ; i < N_MAX_COMP_SHIPS + N_MAX_USER_SHIPS ; i ++)
						{
							//
							// do we have a collision on a remote user ship?
							// if so, pass the ship's new velocity on to remote pc.
							//
							if (pCD_ftrs[j] == &m_Fighters[i] && m_Fighters[i].m_bActiveUserShip)
							{
//
// DP SEND
//
								if (m_pDD && m_nPlayersEnumd > 1/* && m_bAllShipsReady*/)
								{
									GAMEPACK info ;

									info.nMsgID = ++m_nMsgID ;
									info.nMsgType = APPUSERMSG_YOUAREHIT ;
									info.vNewVelocity = D3DVECTOR(m_Fighters[i].m_fVelocityX,
																  m_Fighters[i].m_fVelocityY,
																  m_Fighters[i].m_fVelocityZ) ;

									HRESULT hr = m_pDP->Send(m_DPIDs[0], m_Fighters[i].m_DPID, 0, &info, sizeof(info)) ;
									if (hr != DP_OK)
										Msg("player send failed.") ;
								}
							}
						}
					}

#ifdef DEBUG_OUTPUT
	OutputDebugString("*************FrameMove: 5.5\n") ;
#endif
		}
	}

	ComputeRelativePositions() ;

#ifdef DEBUG_OUTPUT
	OutputDebugString("*************FrameMove: 6\n") ;
#endif

//
// Compute track visibility:
//
	for (i = 0 ; i < m_Track.nSegments ; i ++)
		m_Track.Segments[i].ro.GetBSVisibility(m_pd3dDevice) ;

#ifdef DEBUG_OUTPUT
	OutputDebugString("*************FrameMove: 7\n") ;
#endif

//
// Animate the track (objects).
//
	m_Track.FrameMove(m_pd3dDevice, HiResFPS) ;

#ifdef DEBUG_OUTPUT
	OutputDebugString("*************FrameMove: END\n") ;
#endif

    return S_OK ;
}

void CAwesomeApp::ComputeRelativePositions(void)
{
//
// Fighter position determination:
//
	for (int i = 0 ; i < N_MAX_USER_SHIPS + N_MAX_COMP_SHIPS ; i ++)
		if (m_Fighters[i].GetTriangleCount())
		{
			m_Fighters[i].m_fPosMetric = (float)m_Fighters[i].m_nCurLap * (float)m_Track.tdefTest.nTotalFPPs + (float)m_Fighters[i].m_ndxFPP2 ;
			char sz[256] ;
			sprintf(sz, "i=%d pos metric=%0.2f", i, m_Fighters[i].m_fPosMetric) ;
			//if (m_Fighters[i].m_nCurLap > 1)
			//	MessageBox(NULL, "fighter on lap 2!", "", MB_OK) ;
			//MessageBox(NULL, sz, "", MB_OK) ;
		}
	
	// find my pos metrics's relative position (how many fighters are in front of me?)
/*	m_Fighters[0].m_nPos = 1 ;
	for (i = 1 ; i < N_MAX_USER_SHIPS + N_MAX_COMP_SHIPS ; i ++)
	{
		if (m_Fighters[0].m_fPosMetric < m_Fighters[i].m_fPosMetric)
			m_Fighters[0].m_nPos ++ ;
	}*/
	
	for (int j = 0 ; j < N_MAX_USER_SHIPS + N_MAX_COMP_SHIPS ; j ++)
	{
		m_Fighters[j].m_nPos = 1 ;
		for (i = 1 ; i < N_MAX_USER_SHIPS + N_MAX_COMP_SHIPS ; i ++)
		{
			if (m_Fighters[j].m_fPosMetric < m_Fighters[i].m_fPosMetric)
				m_Fighters[j].m_nPos ++ ;
		}
	}
}




//-----------------------------------------------------------------------------
// Name: Render()
// Desc: Called once per frame, the call is the entry point for 3d
//       rendering. This function sets up render states, clears the
//       viewport, and renders the scene.
//-----------------------------------------------------------------------------
HRESULT CAwesomeApp::Render()
{
	static BOOL bFirst = TRUE ;
	/*static unsigned long ulFrameCount = 0 ;*/
	/*static float fSecsSinceLastShamelessPlug = 0.0f ;*/
		
		nPPF = TTP = 
		nRenderedPolysTrack =
		nRenderedTrackSegs =
		nRenderedPolysTrackObjects = 
		nRenderedTrackObjects = 
		nRenderedPolysModel =
		nRenderedPolysSkyDome =
		nRenderedPolysGround = 0 ;

//
// Clear viewport:
//
	if (m_bAppUseZBuffer)
		m_pd3dDevice->Clear (0, NULL, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER,
							 m_bWire ? 0xffffffff : 0x00000000, 1.0f, 0L) ;
	else
		m_pd3dDevice->Clear (0, NULL, D3DCLEAR_TARGET,
							 m_bWire ? 0xffffffff : 0x00000000, 1.0f, 0L) ;

//
// Set the depth-buffering states:
//
    m_pd3dDevice->SetRenderState (D3DRENDERSTATE_ZWRITEENABLE, TRUE) ;
    m_pd3dDevice->SetRenderState (D3DRENDERSTATE_ZFUNC,		   D3DCMP_LESSEQUAL) ;
    m_pd3dDevice->SetRenderState (D3DRENDERSTATE_ZENABLE,	   m_dwDepthBufferType) ;

//
// Set the fill-mode states:
//
    m_pd3dDevice->SetRenderState (D3DRENDERSTATE_FILLMODE, m_bWire ? D3DFILL_WIREFRAME : D3DFILL_SOLID) ;
	m_pd3dDevice->SetRenderState (D3DRENDERSTATE_AMBIENT, m_dwAmbientLightLevel) ;
	m_pd3dDevice->SetRenderState (D3DRENDERSTATE_NORMALIZENORMALS, TRUE) ;


	/*if (!m_bHasFocus)
		return S_OK ;*/

	if (bFirst)
	{
		m_bDoneFirstRender = TRUE ;
		bFirst = FALSE ;
	}

//
// Render user-interface screens:
//
	if (m_bUI_InProgress)
	{
		HRESULT hr = UI_DoRender() ;
		return hr ;
	}
	else
	{
		HRESULT hr = Game_DoRender() ;
		return hr ;
	}

	return S_OK ;

}




//-----------------------------------------------------------------------------
// Name: InitDeviceObjects()
// Desc: Initialize scene objects.
//-----------------------------------------------------------------------------
HRESULT CAwesomeApp::InitDeviceObjects()
{
	m_pText->Init(GetActiveWindow()) ;


//
// Determine hardware depth-buffering capabilities:
//
    /*m_hMenu = GetMenu( m_hWnd );
    EnableMenuItem( m_hMenu, IDM_USEWBUFFER,    MF_ENABLED );
    EnableMenuItem( m_hMenu, IDM_USEZBUFFER,    MF_ENABLED );
    EnableMenuItem( m_hMenu, IDM_NODEPTHBUFFER, MF_ENABLED );
    CheckMenuItem(  m_hMenu, IDM_USEWBUFFER,    m_dwDepthBufferType == D3DZB_USEW  ? MF_CHECKED : MF_UNCHECKED );
    CheckMenuItem(  m_hMenu, IDM_USEZBUFFER,    m_dwDepthBufferType == D3DZB_TRUE  ? MF_CHECKED : MF_UNCHECKED );
    CheckMenuItem(  m_hMenu, IDM_NODEPTHBUFFER, m_dwDepthBufferType == D3DZB_FALSE ? MF_CHECKED : MF_UNCHECKED );*/

    D3DPRIMCAPS* pdpc = &m_pDeviceInfo->ddDeviceDesc.dpcTriCaps;
    /*if( 0L == ( pdpc->dwRasterCaps & D3DPRASTERCAPS_WBUFFER ) )
        EnableMenuItem( m_hMenu, IDM_USEWBUFFER, MF_GRAYED );*/

//
// Get device description.
//
	m_pd3dDevice->GetCaps(&m_ddDeviceDesc) ;

//
// Get other HW caps
//
	m_bFSAA = m_ddDeviceDesc.dpcTriCaps.dwRasterCaps & D3DPRASTERCAPS_ANTIALIASSORTINDEPENDENT  ;

	m_bHWSupportsMipmaps = m_ddDeviceDesc.dpcTriCaps.dwTextureFilterCaps & (D3DPTFILTERCAPS_MIPNEAREST|D3DPTFILTERCAPS_MIPLINEAR) ;
	

		
//
// Set up texturing render state:
//
    m_pd3dDevice->SetRenderState( D3DRENDERSTATE_ALPHABLENDENABLE, TRUE );
    m_pd3dDevice->SetRenderState( D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA );
    m_pd3dDevice->SetRenderState( D3DRENDERSTATE_DITHERENABLE, TRUE );
    m_pd3dDevice->SetRenderState( D3DRENDERSTATE_SPECULARENABLE, FALSE );
    
	m_pd3dDevice->SetTextureStageState( 0, D3DTSS_MINFILTER, D3DTFN_ANISOTROPIC );
    m_pd3dDevice->SetTextureStageState( 0, D3DTSS_MAGFILTER, D3DTFG_ANISOTROPIC );

	//m_pd3dDevice->SetTextureStageState( 0, D3DTSS_MINFILTER, D3DTFN_LINEAR );
    //m_pd3dDevice->SetTextureStageState( 0, D3DTSS_MAGFILTER, D3DTFG_LINEAR );

	/*m_pd3dDevice->SetTextureStageState( 0, D3DTSS_COLORARG1, D3DTA_TFACTOR );
	m_pd3dDevice->SetTextureStageState( 0, D3DTSS_COLOROP, D3DTOP_DOTPRODUCT3);
	m_pd3dDevice->SetTextureStageState( 0, D3DTSS_COLORARG2, D3DTA_TEXTURE);

    m_pd3dDevice->SetTextureStageState( 1, D3DTSS_MINFILTER, D3DTFN_LINEAR );
    m_pd3dDevice->SetTextureStageState( 1, D3DTSS_MAGFILTER, D3DTFG_LINEAR );
	m_pd3dDevice->SetTextureStageState( 1, D3DTSS_COLORARG1, D3DTA_TFACTOR );
	m_pd3dDevice->SetTextureStageState( 1, D3DTSS_COLOROP, D3DTOP_DOTPRODUCT3);
	m_pd3dDevice->SetTextureStageState( 1, D3DTSS_COLORARG2, D3DTA_TEXTURE);*/
    
	// Set the texture state's for single-texturing mode
    //m_pd3dDevice->SetTextureStageState( 0, D3DTSS_TEXCOORDINDEX, 0 );
    //m_pd3dDevice->SetTextureStageState( 0, D3DTSS_COLORARG1, D3DTA_TEXTURE );
    //m_pd3dDevice->SetTextureStageState( 0, D3DTSS_COLOROP,   D3DTOP_SELECTARG1 );
    //m_pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE );
    //m_pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAOP,   D3DTOP_SELECTARG1 );
	//m_pd3dDevice->SetTextureStageState( 1, D3DTSS_COLOROP,   D3DTOP_DISABLE );
    //m_pd3dDevice->SetTextureStageState( 1, D3DTSS_ALPHAOP,   D3DTOP_DISABLE );


//
// Set the viewing & projection matrices:
//
	m_vEyePt = D3DVECTOR(0, 0, 0) ;
	m_vLookAtPt = D3DVECTOR(0, 0, 1) ;
	m_vUpVec = D3DVECTOR(0, 1, 0) ;
	SetViewParams (&m_vEyePt, &m_vLookAtPt, &m_vUpVec, 0.1f) ;

    D3DMATRIX matProj;
    D3DUtil_SetProjectionMatrix( matProj, g_PI/4, 1.0f, 1.0f, 10000000000.0f );
    m_pd3dDevice->SetTransform( D3DTRANSFORMSTATE_PROJECTION, &matProj );

//
// Set up the lighting mode:
//
    if ((m_pDeviceInfo->ddDeviceDesc.dwVertexProcessingCaps & D3DVTXPCAPS_DIRECTIONALLIGHTS))
	{
	    /*EnableMenuItem (m_hMenu, IDM_LIGHTS, MF_ENABLED) ;*/
		m_pd3dDevice->SetRenderState (D3DRENDERSTATE_LIGHTING, TRUE) ;
	}
	/*else
	    EnableMenuItem (m_hMenu, IDM_LIGHTS, MF_DISABLED) ;*/
		
//
// Check if hardware supports mipmapping:
//
    /*DWORD dwFilterCaps = m_pDeviceInfo->ddDeviceDesc.dpcTriCaps.dwTextureFilterCaps;
    if( dwFilterCaps & (D3DPTFILTERCAPS_MIPNEAREST|D3DPTFILTERCAPS_MIPLINEAR ) )
        m_bHWSupportsMipmaps = TRUE;
	else
        m_bHWSupportsMipmaps = FALSE;*/


//	DeleteDeviceObjects() ;
	/*if (nInitStage == INITSTAGE_LOADED)
	{
		nInitStage = INITSTAGE_DO_TEX ;
		// mt
		m_bInitThreadFinished	 = FALSE		 ;
		m_bDoneFinalCleanup		 = FALSE		 ;
		End() ;
		Begin() ;
	}*/

	
	static b = 0 ;
	if (!b)
	{
		if( FAILED( m_pd3dDevice->EnumTextureFormats( m_pTextures->EnumTextureFormats, NULL ) ) )
	        return E_FAIL;
		b = 1 ;
	}

//
// Load all textures.
//
	m_pTextures->m_pDD = m_pDD ;
	m_pTextures->m_pDeviceInfo = m_pDeviceInfo ;
	m_pTextures->m_pd3dDevice = m_pd3dDevice ;
	m_pTextures->InitAllTex(m_bHWSupportsMipmaps) ;

	m_pDD->GetDeviceIdentifier(&deviceInfo, 0) ;
	/*CheckMenuItem(m_hMenu, IDM_CULL, m_bTrackTrivialRejection ? MF_CHECKED : MF_UNCHECKED) ;*/
	m_bDeviceObjectsReady = TRUE ;

//
// Load AVIs.
//
	AVI_InitDeviceObjects() ;
	
//
// Re-populate VIDMEM vertex buffers:
//
	if (m_Track.nSegments > 0)
	{
		/*for (int i = 0 ; i < m_Track.nSegments ; i ++)
		{

			if (FAILED(m_Track.Segments[i].ro.MakeVB(m_pD3D, m_pd3dDevice)))
				MessageBox(NULL, "failed re-creating VBs", "", MB_OK) ;
		}*/
		/*m_Track.ReleaseTrack() ;
		m_Track.CreateTrack(m_pD3D) ;*/
	}
	
	return S_OK ;
}

//-----------------------------------------------------------------------------
// Name: DeleteDeviceObjects()
// Desc: Called when the app is exitting, or the device is being changed,
//       this function deletes any device dependant objects.
//-----------------------------------------------------------------------------
HRESULT CAwesomeApp::DeleteDeviceObjects ()
{
	AVI_DeleteDeviceObjects() ;
	m_pTextures->ReleaseAllTex() ;

	return S_OK ;
}

//-----------------------------------------------------------------------------
// Name: FinalCleanup()
// Desc: Called before the app exits, this function gives the app the chance
//       to cleanup after itself.
//-----------------------------------------------------------------------------
HRESULT CAwesomeApp::FinalCleanup()
{
	AVI_FinalCleanup() ;

	m_bDoneFinalCleanup = TRUE ;

	m_Track.ReleaseTrack() ;
	
	if (m_pDP)
		m_pDP->Release() ;

	if (m_bCLO_Sound)
		FreeDirectSound() ;

	if (m_Fighters[0].GetTriangleCount() && !m_bCLO_TestTrack && !m_bCLO_RandomTrack)
	{
		if (m_Fighters[0].m_fBestLapTimeS != -1 &&
			m_fAllTimeLocalBestLapTimeS > m_Fighters[0].m_fBestLapTimeS &&
			m_fAllTimeLocalBestLapTimeS != 0)
		{
			char sz[256] ;
			sprintf(sz, "%0.2f", m_Fighters[0].m_fBestLapTimeS) ;
			m_pRegistry->RegWrite("BestLap", sz) ;
		}
	}
	delete [] m_Fighters ;

	delete m_pRegistry ;
	delete m_pText ;
	delete m_pTextures ;
	
	char sz[256] ;
	sprintf(sz, "Min FPS: %0.2f\nMax FPS: %0.2f", m_fMinimalFPS, m_fMaximalFPS) ;
	MessageBox(NULL, sz, "", MB_OK) ;

    return S_OK ;
}











//-----------------------------------------------------------------------------
// Name: MsgProc()
// Desc: App-specific message proc
//-----------------------------------------------------------------------------
LRESULT CAwesomeApp::MsgProc( HWND hWnd, UINT uMsg, WPARAM wParam,
                                    LPARAM lParam )
{
	switch (uMsg)
	{
		case WM_SIZE:
			m_pText->Init(GetActiveWindow()) ;
			break ;

		case WM_CLOSE:
			if (m_bCLO_ShowFPS)
			{
				/*char sz[256] ;
				sprintf(sz, "Peak FPS: %0.2f\n Min FPS: %0.2f", fPeakFrameRate, fMinFrameRate) ;
				MessageBox(NULL, sz, "", MB_OK) ;*/
			}
			break ;

	    case WM_ACTIVATE:
            if (WA_INACTIVE == wParam)
			{
                m_bHasFocus = FALSE ;
			}
            else
			{
                m_bHasFocus = TRUE ;
			}
            break;
	
		case WM_COMMAND:
	        switch (LOWORD (wParam))
		    {
				case IDM_OPT1:
					if (++m_SB > 13) m_SB = 1 ;
					break ;
				case IDM_OPT2:
					if (++m_DB > 13) m_DB = 1 ;
					break ;

				case IDM_RESET:
					if (m_Fighters[0].GetTriangleCount())
					{
						D3DVECTOR v ;
						v = m_Track.vFlightPathPoints[1] + D3DVECTOR(0,1.5,2) ;
						m_Fighters[0].MoveTo(&m_vEyePt, &m_vLookAtPt, &v) ;
						m_Fighters[0].m_fVelocityX = m_Fighters[0].m_fVelocityY = m_Fighters[0].m_fVelocityZ = 0 ;
					}
					if (m_Fighters[1].GetTriangleCount())
					{
						D3DVECTOR v ;
						v = m_Track.vFlightPathPoints[1] + D3DVECTOR(0,1.5,5) ;
						m_Fighters[1].MoveTo(&m_vEyePt, &m_vLookAtPt, &v) ;
						m_Fighters[1].m_fVelocityX = m_Fighters[1].m_fVelocityY = m_Fighters[1].m_fVelocityZ = 0 ;
					}
					break ;

				case IDM_CAM0:
					nCameraMode = IDM_CAM0 ;
					SetCamera() ;
					break ;
				case IDM_CAM1:
					nCameraMode = IDM_CAM1 ;
					SetCamera() ;
					break ;
				case IDM_CAM2:
					nCameraMode = IDM_CAM2 ;
					SetCamera() ;
					break ;
				case IDM_CAM3:
					nCameraMode = IDM_CAM3 ;
					SetCamera() ;
					break ;
				case IDM_CAM4:
					nCameraMode = IDM_CAM4 ;
					SetCamera() ;
					break ;
				case IDM_CAM5:
					nCameraMode = IDM_CAM5 ;
					SetCamera() ;
					break ;
				case IDM_CAM6:
					nCameraMode = IDM_CAM6 ;
					SetCamera() ;
					break ;

				case IDM_CAMTRACK:
					//MessageBox(NULL, "camtrack", "", MB_OK) ;

					m_bTrackPlayer = !m_bTrackPlayer ;
					pftrCameraOn->m_bMaintainCamera = FALSE ;
					pftrCameraOn->m_bMaintainHUD = FALSE ;
					if (m_bTrackPlayer)
					{
						pftrCameraOn = &m_Fighters[0] ;
						m_bCustomCameraPos = FALSE ;
					}
					else
					{
						pftrCameraOn = &m_Fighters[N_MAX_USER_SHIPS] ;
						m_bCustomCameraPos = TRUE ;
					}
					pftrCameraOn->m_bMaintainCamera = TRUE ;
					pftrCameraOn->m_bMaintainHUD = TRUE ;
					pftrCameraOn->SetCameraBehind(&m_Track, &m_vEyePt, &m_vLookAtPt, 0.0f, m_pd3dDevice) ;
					SetViewParams (&m_vEyePt, &m_vLookAtPt, &m_vUpVec, 0.1f) ;
					break ;

                case IDM_LOADFILE:
                    Pause(TRUE) ;
					m_Fighters[0].ReleaseFighter() ;
					m_Fighters[0].InitFromXFile(NULL, 1, 1, 1, 1) ;
                    Pause(FALSE) ;
                    break;

				case IDM_SHOWAABBS:
					m_bShowAABBs = !m_bShowAABBs ;
					/*CheckMenuItem(m_hMenu, IDM_SHOWAABBS, m_bShowAABBs ? MF_CHECKED : MF_UNCHECKED) ;*/
					break ;

				case IDM_SHOWBOUNDINGSPHERES:
					m_bShowBSs = !m_bShowBSs ;
					/*CheckMenuItem(m_hMenu, IDM_SHOWBOUNDINGSPHERES, m_bShowBSs ? MF_CHECKED : MF_UNCHECKED) ;*/
					break ;

				case IDM_SHOWBOUNDINGFPPS:
					m_bShowBoundingFPPs= !m_bShowBoundingFPPs ;
					/*CheckMenuItem(m_hMenu, IDM_SHOWBOUNDINGFPPS, m_bShowBoundingFPPs ? MF_CHECKED : MF_UNCHECKED) ;*/
					break ;

				case IDM_TRIVALLYREJECTTRACKSEGMENTS:
					m_bTrackTrivialRejection = !m_bTrackTrivialRejection ;
					/*CheckMenuItem(m_hMenu, IDM_TRIVALLYREJECTTRACKSEGMENTS, m_bTrackTrivialRejection ? MF_CHECKED : MF_UNCHECKED) ;*/
					break ;

				case ID_OPTIONS_WIREFRAME:
					m_bWire = !m_bWire ;
					break ;

				case IDM_STATSMODEL:
					m_bStatsModel = !m_bStatsModel ;
					/*CheckMenuItem (m_hMenu, IDM_STATSMODEL, m_bStatsModel ? MF_CHECKED : MF_UNCHECKED) ;*/
					break ;
				case IDM_STATSSKYDOME:
					m_bStatsSkyDome = !m_bStatsSkyDome ;
					/*CheckMenuItem (m_hMenu, IDM_STATSSKYDOME, m_bStatsSkyDome ? MF_CHECKED : MF_UNCHECKED) ;*/
					break ;
				case IDM_STATSGROUND:
					m_bStatsGround = !m_bStatsGround ;
					/*CheckMenuItem (m_hMenu, IDM_STATSGROUND, m_bStatsGround ? MF_CHECKED : MF_UNCHECKED) ;*/
					break ;
				case IDM_STATSTRACK:
					m_bStatsTrack = !m_bStatsTrack ;
					/*CheckMenuItem (m_hMenu, IDM_STATSTRACK, m_bStatsTrack ? MF_CHECKED : MF_UNCHECKED) ;*/
					break ;
				case IDM_STATSDEVICE:
					m_bStatsDevice = !m_bStatsDevice ;
					/*CheckMenuItem (m_hMenu, IDM_STATSDEVICE, m_bStatsDevice ? MF_CHECKED : MF_UNCHECKED) ;*/
					break ;

				case IDM_FLY:
					m_bFly = !m_bFly ;
					/*CheckMenuItem (m_hMenu, IDM_FLY, m_bFly ? MF_CHECKED : MF_UNCHECKED) ;*/
					break ;

				case IDM_CDNET:
					m_bShowCDNet = !m_bShowCDNet ;
					/*CheckMenuItem (m_hMenu, IDM_CDNET, m_bShowCDNet ? MF_CHECKED : MF_UNCHECKED) ;*/
					break ;

	            case IDM_USEWBUFFER:
		            m_dwDepthBufferType = D3DZB_USEW;
					m_bAppUseZBuffer = TRUE ;
			        /*CheckMenuItem( m_hMenu, IDM_USEWBUFFER,    MF_CHECKED   );
				    CheckMenuItem( m_hMenu, IDM_USEZBUFFER,    MF_UNCHECKED );
					CheckMenuItem( m_hMenu, IDM_NODEPTHBUFFER, MF_UNCHECKED );*/
					break;

				case IDM_USEZBUFFER:
					m_dwDepthBufferType = D3DZB_TRUE;
					m_bAppUseZBuffer = TRUE ;
					/*CheckMenuItem( m_hMenu, IDM_USEWBUFFER,    MF_UNCHECKED );
					CheckMenuItem( m_hMenu, IDM_USEZBUFFER,    MF_CHECKED   );
					CheckMenuItem( m_hMenu, IDM_NODEPTHBUFFER, MF_UNCHECKED );*/
		            break;

				case IDM_NODEPTHBUFFER:
					m_dwDepthBufferType = D3DZB_FALSE;
					m_bAppUseZBuffer = FALSE ;
					/*CheckMenuItem( m_hMenu, IDM_USEWBUFFER,    MF_UNCHECKED );
					CheckMenuItem( m_hMenu, IDM_USEZBUFFER,    MF_UNCHECKED );
					CheckMenuItem( m_hMenu, IDM_NODEPTHBUFFER, MF_CHECKED   );*/
					break;
			}
			break ;

		case WM_LBUTTONDOWN:
            //SetCapture (hWnd) ;
            //GetCursorPos (&m_ptCursor1) ;
            m_fLMouseCapture = TRUE ;
            break ;

        case WM_LBUTTONUP:
            //ReleaseCapture () ;
            m_fLMouseCapture = FALSE ;
            break ;

        case WM_RBUTTONDOWN:
            m_fRMouseCapture = TRUE ;
            break ;

        case WM_RBUTTONUP:
            m_fRMouseCapture = FALSE ;
            break ;

		case WM_KEYDOWN:
			switch (wParam)
			{
				case VK_RETURN:
					m_fEnterCapture = TRUE ;
					m_bUI_InProgress = FALSE ;
					break ;

				case VK_DELETE:
					m_fDelCapture = TRUE ;
					break ;

				case VK_INSERT:
					m_fInsCapture = TRUE ;
					break ;

				case VK_F1:
					DoHelp() ;
					break ;

				case VK_F3:
					m_Fighters[0].m_fVelocityX =
					m_Fighters[0].m_fVelocityY = 
					m_Fighters[0].m_fVelocityZ = 0 ;
					m_Fighters[1].m_fVelocityX =
					m_Fighters[1].m_fVelocityY = 

					m_Fighters[1].m_fVelocityZ = 0 ;


					break ;

				case VK_ADD:
					if (m_dwAmbientLightLevel < 0xffffffff)
						m_dwAmbientLightLevel += 0x00111111 ;
					break ;

				case VK_SUBTRACT:
					if (m_dwAmbientLightLevel > 0xff000000)
						m_dwAmbientLightLevel -= 0x00111111 ;
					break ;

				case VK_SHIFT:
					m_fShiftCapture = TRUE ;
					break ;

				case VK_CONTROL:
					m_fCtrlCapture = TRUE ;
					break ;

				case VK_LEFT:
					m_fArrowLeftCapture = TRUE ;
					break ;

				case VK_RIGHT:
					m_fArrowRightCapture = TRUE ;
					break ;

				case VK_DOWN:
					m_fArrowDownCapture = TRUE ;
					break ;

				case VK_UP:
					m_fArrowUpCapture = TRUE ;
					break ;

				case VK_SPACE:
					m_fSpaceCapture = TRUE ;
					break ;
			}
			break ;

		case WM_KEYUP:
			switch (wParam)
			{
				case VK_RETURN:
					m_fEnterCapture = FALSE ;
					break ;

				case VK_INSERT:
					m_fInsCapture = FALSE ;
					break ;

				case VK_DELETE:
					m_fDelCapture = FALSE ;
					break ;

				case VK_CONTROL:
					m_fCtrlCapture = FALSE ;
					break ;

				case VK_F1:
					break ;

				case VK_SHIFT:
					m_fShiftCapture = FALSE ;
					break ;

				case VK_LEFT:
					m_fArrowLeftCapture = FALSE ;
					break ;

				case VK_RIGHT:
					m_fArrowRightCapture = FALSE ;
					break ;

				case VK_DOWN:
					m_fArrowDownCapture = FALSE ;
					break ;

				case VK_UP:
					m_fArrowUpCapture = FALSE ;
					break ;

				case VK_SPACE:
					m_fSpaceCapture = FALSE ;
					break ;
			}
			break ;
    }

    return CD3DApplication::MsgProc (hWnd, uMsg, wParam, lParam) ;
}

void CAwesomeApp::RenderStats(void)
{
	int d = 15 ;
	int y = 0, x2 = 180 ;

//
// Draw debug stats:
//
	char buffer[80];

	//if (!m_pDeviceInfo->bWindowed)
	{
		if (m_bCLO_ShowFPS)
		{
			sprintf (buffer, "%s [%0.1f MT/s][%lu P/f @ %0.0f[%0.2f] F/s] [%0.2f P/f/F/s]",
						  m_bCLO_FSAA && m_bFSAA ? "FSAA" : "",
						  TTP / 1000000.0f,
						  nPPF,
						  AvgFPS,
						  HiResFPS,
						  (float)TTP / HiResFPS) ;
			OutputText( 0, y, buffer );	y += d ;
			y += d*2 ;
			
#ifdef DEBUG_OUTPUT
			OutputDebugString(buffer) ;
			OutputDebugString("\n") ;
#endif
		}
	}
	
	
	/*sprintf (buffer, "%d %d", (int)m_fEnterCapture, (int)m_fLMouseCapture) ;
	OutputText( 0, y, buffer );	y += d ;
	y += d*2 ;*/

	/*sprintf (buffer, "%d %d", (int)m_SB, (int)m_DB) ;
	OutputText( 0, y, buffer );	y += d ;
	y += d*2 ;*/

	/*sprintf (buffer, "%0.2f", pftrCameraOn->m_fSecsSinceTurboEngaged) ;
	OutputText( 0, y, buffer );	y += d ;
	y += d*2 ;*/
	
	if (m_pDP)
	{
		/*for (int i = 0 ; i < N_MAX_USER_SHIPS ; i ++)
		{
			sprintf (buffer, "%d: %d %d", i, m_Fighters[i].m_DPID, m_Fighters[i].m_bReadyToPlay) ;
			OutputText( 0, y, buffer );	y += d ;
		}*/

		/*sprintf (buffer, "%lu %lu %s my dpid=%d Ps %d(%d) [%dbaud, %dms est. ping]",
				m_nMsgID,
				m_nInMsgID,
				(m_DPCaps.dwFlags & DPCAPS_ISHOST) ? "HOST" : "",
				(int)m_DPIDs[0],
				(int)m_nPlayersMsgs,
				(int)m_nPlayersEnumd,
				(int)(m_DPCaps.dwHundredBaud * 100),
				(int)(m_DPCaps.dwLatency)
				) ;
		OutputText( 0, y, buffer );	y += d ;
		y += d*2 ;*/
	}

//
// Model:
//
	if (m_bStatsModel && m_Fighters[0].GetTriangleCount())
	{
		sprintf (buffer, "[%0.2f] [%-3.1f,%-3.1f,%-3.1f] [%ld] ",
					pftrCameraOn->AUTOPILOT_ForwardFPPIsOnLeftOrRight(&m_Track),
					pftrCameraOn->vCenter.x, pftrCameraOn->vCenter.y, pftrCameraOn->vCenter.z,
					nRenderedPolysModel	) ;
		OutputText (0, y, buffer) ; y += d ;

		sprintf (buffer, "-----------------------------------------------") ;
		OutputText (0, y, buffer) ; y += d ;

		float MaxInc ;
				
		pftrCameraOn->GetBSVisibility(m_pd3dDevice) ;

		sprintf (buffer, "m_ty") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%0.2f", pftrCameraOn->m_ty) ;
		OutputText (x2, y, buffer) ; y += d ;

		sprintf (buffer, "m_fTargetHeightDelta:") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%0.5f", pftrCameraOn->m_fTargetHeightDelta) ;
		OutputText (x2, y, buffer) ; y += d ;

		sprintf (buffer, "m_fXComp:") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%0.5f", pftrCameraOn->m_fXComp) ;
		OutputText (x2, y, buffer) ; y += d ;

		sprintf (buffer, "m_fZComp:") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%0.5f", pftrCameraOn->m_fZComp) ;
		OutputText (x2, y, buffer) ; y += d ;

		sprintf (buffer, "m_fOrientationY") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%0.2f", pftrCameraOn->m_fOrientationY) ;
		OutputText (x2, y, buffer) ; y += d ;

		sprintf (buffer, "m_fOrientationX") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%0.2f", pftrCameraOn->m_fOrientationX) ;
		OutputText (x2, y, buffer) ; y += d ;
		
		sprintf (buffer, "m_fFPPDirection") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%d", (int)pftrCameraOn->m_fFPPDirection) ;
		OutputText (x2, y, buffer) ; y += d ;

		sprintf (buffer, "m_bVisible") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%d", (int)pftrCameraOn->m_bVisible) ;
		OutputText (x2, y, buffer) ; y += d ;

		sprintf (buffer, "m_dwVisibilityBS") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%lu", (unsigned long)pftrCameraOn->m_dwVisibilityBS) ;
		OutputText (x2, y, buffer) ; y += d ;

		sprintf (buffer, "m_bFighterIsOnTrack:") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%d", pftrCameraOn->m_bFighterIsOnTrack) ;
		OutputText (x2, y, buffer) ; y += d ;

		sprintf (buffer, "m_fAbsDistanceToFPP:") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%0.5f", pftrCameraOn->m_fHorizDistanceToFPP) ;
		OutputText (x2, y, buffer) ; y += d ;

		sprintf (buffer, "m_fHorizDistanceToFPP:") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%0.5f", pftrCameraOn->m_fHorizDistanceToFPP) ;
		OutputText (x2, y, buffer) ; y += d ;

		sprintf (buffer, "m_bRolling") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%s", pftrCameraOn->m_bRolling ? "TRUE" : "FALSE") ;
		OutputText (x2, y, buffer) ; y += d ;

		sprintf (buffer, "m_fRollingAngle:") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%0.2f", pftrCameraOn->m_fRollingAngle) ;
		OutputText (x2, y, buffer) ; y += d ;

		sprintf (buffer, "m_fDirection:") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%0.2f", pftrCameraOn->m_fDirection) ;
		OutputText (x2, y, buffer) ; y += d ;

		sprintf (buffer, "Vel: X,Y,Z:") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%0.2f,%0.2f,%0.2f", pftrCameraOn->m_fVelocityX, pftrCameraOn->m_fVelocityY, pftrCameraOn->m_fVelocityZ ) ;
		OutputText (x2, y, buffer) ; y += d ;
		
		sprintf (buffer, "DetectTrackCollision(...):") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%s", pftrCameraOn->DetectTrackCollision(&m_Track, FALSE) ? "TRUE" : "FALSE") ;
		OutputText (x2, y, buffer) ; y += d ;

		MaxInc = Magnitude(pftrCameraOn->vCenter -
						D3DVECTOR(pftrCameraOn->vCenter.x + pftrCameraOn->m_fVelocityX,
								  pftrCameraOn->vCenter.y + pftrCameraOn->m_fVelocityY,
								  pftrCameraOn->vCenter.z + pftrCameraOn->m_fVelocityZ)) ;

		sprintf (buffer, "m_fSmallestDimension:") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%0.2f", pftrCameraOn->m_fSmallestDimension) ;
		OutputText (x2, y, buffer) ; y += d ;

		sprintf (buffer, "Max Inc./Frame:") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%0.2f", MaxInc) ;
		OutputText (x2, y, buffer) ; y += d ;

		sprintf (buffer, "w,h,d:") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%0.2f,%0.2f,%0.2f", pftrCameraOn->m_fWidth, pftrCameraOn->m_fHeight, pftrCameraOn->m_fDepth) ;
		OutputText (x2, y, buffer) ; y += d ;

		sprintf (buffer, "m_dwNumVerticesBS:") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%d", (int)pftrCameraOn->m_dwNumVerticesBS) ;
		OutputText (x2, y, buffer) ; y += d ;

		sprintf (buffer, "m_fShieldLevel:") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%0.2f", pftrCameraOn->m_fShieldLevel) ;
		OutputText (x2, y, buffer) ; y += d ;
		
		sprintf (buffer, "m_fBoundingFPPi:") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%0.5f", pftrCameraOn->m_fBoundingFPPsI) ;
		OutputText (x2, y, buffer) ; y += d ;
		
		sprintf (buffer, "m_ndxCurSeg:") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%d", pftrCameraOn->m_ndxCurSeg) ;
		OutputText (x2, y, buffer) ; y += d ;

		sprintf (buffer, "m_bPassedCheckpoint:") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%d", pftrCameraOn->m_bPassedCheckpoint) ;
		OutputText (x2, y, buffer) ; y += d ;

		sprintf (buffer, "m_fBestLapTimeS:") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%0.2f", pftrCameraOn->m_fBestLapTimeS) ;
		OutputText (x2, y, buffer) ; y += d ;

		sprintf (buffer, "m_ndxFPP1:") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%d", pftrCameraOn->m_ndxFPP1) ;
		OutputText (x2, y, buffer) ; y += d ;

		sprintf (buffer, "m_ndxFPP2:") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%d", pftrCameraOn->m_ndxFPP2) ;
		OutputText (x2, y, buffer) ; y += d ;
		
		sprintf (buffer, "m_nConsecutiveCollisions:") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%d", pftrCameraOn->m_nConsecutiveCollisions) ;
		OutputText (x2, y, buffer) ; y += d ;
		
		sprintf (buffer, "m_vNormalCD2:") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%0.1f, %0.1f, %0.1f", pftrCameraOn->m_vNormalCD2.x, pftrCameraOn->m_vNormalCD2.y, pftrCameraOn->m_vNormalCD2.z) ;
		OutputText (x2, y, buffer) ; y += d ;

		sprintf (buffer, "m_fRollAngle:") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%0.1f deg.", pftrCameraOn->m_fRollAngle) ;
		OutputText (x2, y, buffer) ; y += d ;
		
		sprintf (buffer, "m_fPitchAngle:") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%0.1f deg.", pftrCameraOn->m_fPitchAngle) ;
		OutputText (x2, y, buffer) ; y += d ;

		sprintf (buffer, "m_fSpeed:") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%0.5f", pftrCameraOn->m_fSpeed) ;
		OutputText (x2, y, buffer) ; y += d ;
		y += d*2 ;
	}

//
// Track:
//
	if (m_bStatsTrack && m_Track.nSegments)
	{
		sprintf (buffer, "TRACK [%lu RendPs, %lu/%lu RendSegs, %lu RendTOs, %lu RendTOPs]",
						  (unsigned long)nRenderedPolysTrack,
						  (unsigned long)nRenderedTrackSegs,
						  (unsigned long)m_Track.nSegments,
						  (unsigned long)nRenderedTrackObjects,
						  (unsigned long)nRenderedPolysTrackObjects) ;
		OutputText (0, y, buffer) ; y += d ;
		sprintf (buffer, "-----------------------------------------------") ;
		OutputText (0, y, buffer) ; y += d ;

		for (int i = 0 ; i < m_Track.nSegments ; i ++)
		{
			unsigned long nMem = 0 ;
			CRenderObject *ro = &m_Track.Segments[i].ro ;
			int s ;

			if (ro->m_dwFVF == D3DFVF_VERTEX)
				s = sizeof(D3DVERTEX) ;
			if (ro->m_dwFVF == D3DFVF_LVERTEX)
				s = sizeof(D3DLVERTEX) ;
			if (ro->m_dwFVF == MYFVF_HWVERTEX)
				s = sizeof(MYHWVERTEX) ;

			for (unsigned j = 0 ; j < ro->m_nRenderStates ; j ++)
			{
				nMem +=
					ro->m_ntvRS[j].dwNumVertices * s ;

				if (ro->m_ntvRS[j].pVB)
					nMem +=
					 	ro->m_ntvRS[j].dwNumVertices * s ;

				nMem +=
					ro->m_ntvRS[j].dwNumIndices * sizeof(WORD) ;
			}
			nMem += ro->GetTriangleCount() * sizeof(x4lt) ;

			sprintf (buffer, "TS %d:", i) ;
			OutputText (0, y, buffer) ;
			sprintf (buffer, "VIS(%d) ndxdVs %lu[%lu] @ %d bytes/v. = %lu KB VB [%lu KB TOT] %d decals",
					(int)ro->m_bVisible,
					(unsigned long)ro->m_ntvRS[0].dwNumVertices,
					(unsigned long)ro->GetTriangleCount() * 3,
					s,
					(unsigned long)((float)s * ro->m_ntvRS[0].dwNumVertices / 1024.0f),
					(unsigned long)((float)nMem / 1024.0f),
					m_Track.Segments[i].nDecals) ;
			OutputText (x2/4, y, buffer) ; y += d ;
		}

		y += d*2 ;
	}

//
// Ground:
//
	if (m_bStatsGround && m_Ground.GetTriangleCount())
	{
		sprintf (buffer, "GROUND [%ld]", nRenderedPolysGround) ;
		OutputText (0, y, buffer) ; y += d ;
		sprintf (buffer, "-----------------------------------------------") ;
		OutputText (0, y, buffer) ; y += d ;

		sprintf (buffer, "FVF:") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%lu",
					(unsigned long)m_Ground.m_dwFVF) ;
		OutputText (x2, y, buffer) ; y += d ;

		sprintf (buffer, ".dwNumVertices:") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%lu",
					(unsigned long)m_Ground.m_ntvRS[0].dwNumVertices) ;
		OutputText (x2, y, buffer) ; y += d ;

		sprintf (buffer, ".pLitVertices:") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%x",
					m_Ground.m_ntvRS[0].pLitVertices) ;
		OutputText (x2, y, buffer) ; y += d ;

		sprintf (buffer, ".pVB:") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%x",
					m_Ground.m_ntvRS[0].pVB) ;
		OutputText (x2, y, buffer) ; y += d ;
		y += d*2 ;
	}

//
// Skydome:
//
	if (m_bStatsSkyDome && m_SkyDome.GetTriangleCount())
	{
		sprintf (buffer, "SKYDOME [%ld]", nRenderedPolysSkyDome) ;
		OutputText (0, y, buffer) ; y += d ;
		sprintf (buffer, "-----------------------------------------------") ;
		OutputText (0, y, buffer) ; y += d ;

		sprintf (buffer, "FVF:") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%lu",(unsigned long)m_SkyDome.m_dwFVF) ;
		OutputText (x2, y, buffer) ; y += d ;

		sprintf (buffer, "r1:") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%0.2f, %0.2f", m_SkyDome.r1) ;
		OutputText (x2, y, buffer) ; y += d ;

		sprintf (buffer, "r2:") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%0.2f, %0.2f", m_SkyDome.r2) ;
		OutputText (x2, y, buffer) ; y += d ;

		y += d*2 ;
	}

//
// D3D Device:
//
	if (m_bStatsDevice)
	{
		sprintf (buffer, "%s [%s]",  deviceInfo.szDriver, deviceInfo.szDescription) ;
		OutputText (0, y, buffer) ; y += d ;
		sprintf (buffer, "-----------------------------------------------") ;
		OutputText (0, y, buffer) ; y += d ;

		sprintf (buffer, "HW T&L:") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%s",
					m_pDeviceInfo->ddDeviceDesc.dwDevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT ? "yes" : "no") ;
		OutputText (x2, y, buffer) ; y += d ;

		sprintf (buffer, "wMaxTextureBlendStages:") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%d",
					(int)m_pDeviceInfo->ddDeviceDesc.wMaxTextureBlendStages) ;
		OutputText (x2, y, buffer) ; y += d ;

		sprintf (buffer, "wMaxSimultaneousTextures:") ;
		OutputText (0, y, buffer) ;
		sprintf (buffer, "%d",
					(int)m_pDeviceInfo->ddDeviceDesc.wMaxSimultaneousTextures) ;
		OutputText (x2, y, buffer) ; y += d ;
		
		y += d*2 ;
	}

	//sprintf (buffer, "%0.2f,%0.2f", m_Fighters[0].m_fVelocityX, m_Fighters[0].m_fVelocityZ) ;
	//OutputText( 0, y, buffer ); y += d ;

	//sprintf (buffer, "%0.2f,%0.2f,%0.2f", m_vEyePt.x, m_vEyePt.y, m_vEyePt.z) ;
	//OutputText( 0, y, buffer ); y += d ;

	
	//sprintf (buffer, "HW max# lights: %lu", (m_pDeviceInfo->ddDeviceDesc.dwMaxActiveLights)) ;
	//OutputText( 0, y, buffer ); y += d ;

	//sprintf (buffer, "HW max tex: %lu,%lu",
	//			m_pDeviceInfo->ddDeviceDesc.dwMaxTextureWidth,
	//			m_pDeviceInfo->ddDeviceDesc.dwMaxTextureHeight) ;
	//OutputText( 0, y, buffer ); y += d ;

	//sprintf (buffer, "HW T&L: %d", (int)(m_pDeviceInfo->ddDeviceDesc.dwDevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT)) ;
	//OutputText( 0, y, buffer ); y += d ;

	//sprintf (buffer, "DEV [%s (%s)]", deviceInfo.szDescription, deviceInfo.szDriver) ;
	//OutputText( 0, y, buffer ); y += d ;
}

HRESULT CAwesomeApp::InitGameObjects()
{
//
// Handle initialization route:
//
	if (nInitStage == INITSTAGE_FIRST)
	{
		strcpy(m_szInit, "[Initializing...]") ;

		srand ((unsigned)time(NULL)) ;

	//
	// Initialize GDI text drawing class.
	//
		m_pText->Init(GetActiveWindow()) ;

	//
	// Cmd lines args.
	//
		if ((strstr(m_szCmdLine, "/?") != NULL))
		{
			DoHelp() ;
		}
		
		m_bCLO_Debug = (strstr(m_szCmdLine, "/debug") != NULL) ;
		g_bDebugMsgs = m_bCLO_Debug ;

		m_bCLO_ShowFPS = (strstr(m_szCmdLine, "/fps") != NULL) ;

		m_bCLO_TestTrack = (strstr(m_szCmdLine, "/tt") != NULL) ;

		m_bCLO_RandomTrack = (strstr(m_szCmdLine, "/rt") != NULL) ;

		m_bCLO_Sound = (strstr(m_szCmdLine, "/s") != NULL) ;

		m_bCLO_FSAA = (strstr(m_szCmdLine, "/fsaa") != NULL) ;

		ONEP_GAME = !(strstr(m_szCmdLine, "/2p") != NULL) ;

		m_bCLO_TrivTrackReject = (strstr(m_szCmdLine, "/tr") != NULL) ;
		m_bTrackTrivialRejection = m_bCLO_TrivTrackReject ;

		if (strstr(m_szCmdLine, "/c") != NULL)
		{
			char sz[256] ;
			sprintf(sz, "%c", m_szCmdLine[0]) ;
			
			if (!ONEP_GAME)
			{
				MessageBox(NULL, "The '/2p' argument is not currently compatible with the '/c' argument. '/c' will be ignored.", "", MB_OK) ;
			}
			else
			{
				N_COMP_SHIPS = atoi(sz) ;
				/*if (N_COMP_SHIPS > 4)
					N_COMP_SHIPS = 4 ;*/
			}
		}
		else
		{
			N_COMP_SHIPS = 0 ;
		}

	//
	// DSound static looped buffer.
	//
		if (m_bCLO_Sound)
		{
			if( FAILED( CoInitialize( NULL ) ) )
			{
				Msg("err: InitGameObjects: CoInitialize()\n\nThis should never happen. Hmm...") ;
			}
			else
			{
				if (InitDirectSound(m_hWnd) != S_OK)
				{
					MessageBox(NULL, "FAIL: InitDirectSound()\n\nTry running without the '/s' command-line parameter, to disable sound system.", "", MB_OK) ;
				}
				else
				{
					float a ;
					
					for (int i = 0 ; i < 10 ; i ++)
						a = rnd() ;
					
					/*char sz[256] ;
					sprintf(sz, "%0.2f", a) ;
					MessageBox(NULL, sz, "", MB_OK) ;*/

					/*if (a <= 0.33f)
						LoadWaveFile(m_hWnd, "..\\wav1\\001.WAV") ;
					else
						if (a <= 0.66f)*/
							LoadWaveFile(m_hWnd, "..\\wav1\\002.WAV") ;
						/*else
							LoadWaveFile(m_hWnd, "..\\wav1\\003.WAV") ;*/

					PlayBuffer(TRUE) ;
				}
			}
		}

	//
	// Track def(s).
	//
		m_Track.pd3dDevice = m_pd3dDevice ;
		m_Track.InitializeTracks(m_bCLO_TestTrack, m_bCLO_RandomTrack) ;

		nInitStage ++ ;
		return S_OK ;
	}
	if (nInitStage == INITSTAGE_DO_LOADTRACK)
	{
		sprintf(m_szInit, "[Generating...] %0.0f%%", (((float)m_Track.nSegments)/(float)m_Track.tdefTest.nSegs)*100.0f) ;
		if (m_Track.nSegments < m_Track.tdefTest.nSegs)
		{
			if (m_Track.CreateTrack(m_pD3D) != S_OK)
				Msg("err: m_Track") ;
		}
		else
			nInitStage ++ ;

		return S_OK ;
	}
	if (nInitStage == INITSTAGE_DO_OBJS)
	{
		// skydome
		if (m_SkyDome.Create(m_pD3D) != S_OK)
			Msg("err: m_SkyDome") ;
		m_SkyDome.Scale(5000.0f, FALSE) ;
		if (m_SkyDome.IndexToList() != S_OK)
			Msg("err: m_SkyDome") ;
		//if (m_SkyDome.MakeVB(m_pD3D, m_pd3dDevice) != S_OK)
		//	MessageBox(NULL, "err: m_SkyDome", "", MB_OK) ;

		// ground
		if (m_Ground.Create(m_pD3D) != S_OK)
			Msg("err: m_Ground") ;
		m_Ground.Translate(-.5, 0, -.5, TRUE, FALSE, TRUE, TRUE) ;
		m_Ground.Scale(10000.0f, FALSE) ;
		if (m_Ground.IndexToList() != S_OK)
			Msg("err: m_Ground") ;
		m_Ground.VaryHeights() ;
		if (m_Ground.MakeVB(m_pD3D, m_pd3dDevice) != S_OK)
			Msg("err: m_Ground") ;

		// computer fighter(s)
		/*for (int i = 1 ; i < 1 + N_COMP_SHIPS ; i ++)
		{
			m_Fighters[i].InitFromXFile("..\\mod1\\dropship.x", rnd(), rnd(), rnd(), 0.95f) ;
			if (m_Fighters[i].IndexToList() != S_OK)
				MessageBox(NULL, "err: m_Fighters", "", MB_OK) ;
			if (m_Fighters[i].MakeBoundingSphere() != S_OK)
				MessageBox(NULL, "err: m_Fighters", "", MB_OK) ;
			m_Fighters[i].ScaleFighter(0.06f) ;
			v = m_Track.vFlightPathPoints[1] + D3DVECTOR(2.0f,1.5,2.0f - ((i+1) * 3.0f)) ;
			m_Fighters[i].MoveTo(&m_vEyePt, &m_vLookAtPt, &v) ;
			m_Fighters[i].m_bMaintainCamera = FALSE ;
			m_Fighters[i].m_bMaintainHUD = FALSE ;
			m_Fighters[i].m_bUserControl = FALSE ;

			m_Fighters[i].m_fBaseMaxSpeedForwards *= 1.3f ;
			m_Fighters[i].m_fEnginePower *= 1.3f ;
		}*/
		
		// DP
		if (ONEP_GAME == FALSE)
		{
			strcpy(m_szInit, "[Connecting...]") ;
			DPlayJoin() ;
			if (m_nDPSessions == 0)
			{
				DPlayInit() ;
				m_nPlayersMsgs = 1 ;
				m_DPID = m_DPIDs[0] ;
			}
			else
			{
				m_DPID = m_DPIDs[0] ;
				m_nPlayersEnumd = m_nPlayersMsgs = 0 ;
				m_nRemoteShipEnumCounter = 1 ;
				m_pDP->EnumPlayers(NULL, EnumPlayersCallback, this, DPENUMPLAYERS_ALL) ;
				m_nPlayersMsgs = m_nPlayersEnumd ;
			}
			/*if (!m_pDP)
			{
				MessageBox(NULL, "FAILED to initialize DirectPlay TCP/IP service provider.\n\nThe application cannot continue... :(", "", MB_OK) ;
				return E_FAIL ;
			}*/

			// 2P local fighter one. always at ndx 0, though not always at grid pos. 0
			/*char sz[256] ;
			sprintf(sz, "Adding local host player @ grid position %d", m_nPlayersMsgs - 1) ;
			MessageBox(NULL, sz, "", MB_OK) ;*/

			if (AddUserShip(0, m_nPlayersMsgs - 1) != S_OK)
				Msg("err: InitGameObjects() AddUserShip (local)") ;
			m_Fighters[0].m_DPID = m_DPIDs[0] ;
			m_Fighters[0].m_bReadyToPlay = TRUE ;

			if (N_MAX_USER_SHIPS == 1)
				m_bAllPlayersReady = TRUE ;

			// remote fighters for existing players. start @ ndx 1
			for (int i = 1 ; i <= m_nPlayersEnumd - 1 ; i ++)
			{
				if (AddUserShip(i, i - 1) !=  S_OK)
					Msg("err: InitGameObjects() AddUserShip (remote)") ;
				m_Fighters[i].m_DPID = m_DPIDs[i] ;
			}
		}
		else
		{
			// 1P local fighter one. always at ndx 0, and at grid pos. 0
			if (AddUserShip(0, 0) != S_OK)
				Msg("err: InitGameObjects() AddUserShip (local 1P)") ;
			m_DPIDs[0] = 1 ;
			m_Fighters[0].m_DPID = m_DPIDs[0] ;
			m_Fighters[0].m_bReadyToPlay = TRUE ;
		}
			
		m_vUpVec = D3DVECTOR(0.0f, 1.0f, 0.0f) ;

		// set camera tracking to local fighter one
		pftrCameraOn = &m_Fighters[0] ;
		nCameraMode = IDM_CAM5 ;
		SetCamera() ;
		pftrCameraOn->m_bMaintainCamera = TRUE ;
		pftrCameraOn->m_bMaintainHUD = TRUE ;
		SetViewParams(&m_vEyePt, &m_vLookAtPt, &m_vUpVec, 0.1f) ;

		// add local computer ships
		for (int i = 0 ; i < N_COMP_SHIPS ; i ++)
			if (AddComputerShip(i + N_MAX_USER_SHIPS, 3 + i) != S_OK)
			{
				Msg("err: InitGameObjects() AddComputerShip ()") ;
				m_Fighters[N_MAX_USER_SHIPS].m_bReadyToPlay = TRUE ;
			}


		nInitStage ++ ;
		return S_OK ;
	}
	/*if (nInitStage == INITSTAGE_DO_TEX)
	{
		strcpy(m_szInit, "[Loading grafx...]") ;
		InitAllTex() ;
		nInitStage ++ ;
		strcpy(m_szInit, "ERR") ;
	}*/

	return S_OK ;
}

void mp3(void)
{
	// needs dshow.h

/*    IGraphBuilder *pGraph;
    IMediaControl *pMediaControl;
    CoInitialize(NULL);

    // Create the filter graph manager.
    CoCreateInstance(CLSID_FilterGraph, NULL, CLSCTX_INPROC,
                        IID_IGraphBuilder, (void **)&pGraph);
    pGraph->QueryInterface(IID_IMediaControl, (void **)&pMediaControl);

    // Build the graph.
    pGraph->RenderFile(L"d:\\max.mp3", NULL);

    // Run the graph.
    pMediaControl->Run();

    // Block until the user clicks the OK button.
    // The filter graph runs on a separate thread.
    MessageBox(NULL, "Click me to end playback.", "DirectShow", MB_OK);

    // Clean up.
    pMediaControl->Release();
    pGraph->Release();
    CoUninitialize();*/
}


//
// New DP
//
HRESULT CAwesomeApp::DPlayInit()
{
HRESULT hr ;

    if( FAILED( hr = CoInitialize( NULL ) ) )
	{
		Msg("err: DPlayInit CoInitialize()") ;
		return E_FAIL ;
	}
    if( FAILED( hr = CoCreateInstance( CLSID_DirectPlay, NULL, CLSCTX_ALL, 
                                       IID_IDirectPlay4A, (VOID**)&m_pDP ) ) )
	{
		Msg("err: DPlayInit CoCreateInstance(IID_IDirectPlay4A)") ;
		return E_FAIL ;
	}

	m_nDPCons = 0 ;
    if( FAILED( hr = m_pDP->EnumConnections( &g_x6AppGUID, EnumConnectionsCallback, 
                                           this, 0 ) ) )
    {
		Msg("err: DPlayInit EnumConnections()") ;
        SAFE_RELEASE( m_pDP );
		m_pDP = NULL ;
        return E_FAIL ;
    }

    if( FAILED( hr = m_pDP->Open(&m_DPSD, DPOPEN_CREATE)))
	{
		Msg("err: DPlayInit Open()") ;
        SAFE_RELEASE( m_pDP );
		m_pDP = NULL ;
        return E_FAIL ;
	}

    if( FAILED( hr = m_pDP->CreatePlayer(&m_DPIDs[0], NULL, m_hDPMsgEvent, NULL, 0, DPPLAYER_SERVERPLAYER)))
	{
		Msg("err: DPlayInit CreatePlayer()") ;
        SAFE_RELEASE( m_pDP );
		m_pDP = NULL ;
        return E_FAIL ;
	}

	return S_OK ;
}

//
// Join existing DP
//
HRESULT CAwesomeApp::DPlayJoin()
{
HRESULT hr ;

    if( FAILED( hr = CoInitialize( NULL ) ) )
	{
		Msg("err: DPlayInit CoInitialize()") ;
		return E_FAIL ;
	}
    if( FAILED( hr = CoCreateInstance( CLSID_DirectPlay, NULL, CLSCTX_ALL, 
                                       IID_IDirectPlay4A, (VOID**)&m_pDP ) ) )
	{
		Msg("err: DPlayInit CoCreateInstance(IID_IDirectPlay4A)") ;
		return E_FAIL ;
	}

	m_nDPCons = 0 ;
    if( FAILED( hr = m_pDP->EnumConnections( &g_x6AppGUID, EnumConnectionsCallback, 
                                           this, 0 ) ) )
    {
		Msg("err: DPlayInit EnumConnections()") ;
        SAFE_RELEASE( m_pDP );
		m_pDP = NULL ;
        return E_FAIL ;
    }

	if( FAILED( hr = m_pDP->EnumSessions(&m_DPSD, 0, EnumSessionsCallback, this, DPENUMSESSIONS_ALL)))
	{
		Msg("err: DPlayInit EnumSessions()") ;
        SAFE_RELEASE( m_pDP );
		m_pDP = NULL ;
		return E_FAIL ;
	}
	
	if (m_nDPSessions == 0)
	{
	    SAFE_RELEASE( m_pDP );
		m_pDP = NULL ;
		return E_FAIL ;
	}

	m_DPSD.guidInstance = m_guidInstance ;
	if( FAILED( hr = m_pDP->Open(&m_DPSD, DPOPEN_JOIN)))
	{
		Msg("err: DPlayInit Open()") ;
        SAFE_RELEASE( m_pDP );
		m_pDP = NULL ;
        return E_FAIL ;
	}

    if( FAILED( hr = m_pDP->CreatePlayer(&m_DPIDs[0], NULL, m_hDPMsgEvent, NULL, 0, 0)))
	{
		Msg("err: DPlayInit CreatePlayer()") ;
		if (hr == DPERR_INVALIDPARAMS)
			Msg("invalid params") ;

        SAFE_RELEASE( m_pDP );
		m_pDP = NULL ;
        return E_FAIL ;
	}

	return S_OK ;
}

BOOL FAR PASCAL EnumConnectionsCallback( LPCGUID   pguidSP, 
				  		                 VOID*     pConnection, 
										 DWORD     dwConnectionSize, 
										 LPCDPNAME pName, 
										 DWORD     dwFlags, 
										 VOID*     pvContext )
{
    HRESULT       hr;
    VOID*         pConnectionBuffer = NULL;

	// Only use this connection (does this string ever change??)
	if (!strcmp(pName->lpszShortNameA, "Internet TCP/IP Connection For DirectPlay"))
	{
/*char szAddr[32];
strcpy(szAddr, "127.0.0.1") ;
char A[1024];
DWORD As ;
  if (((CAwesomeApp*)pvContext)->m_pDP->CreateAddress(DPAID_ServiceProvider, DPAID_INet, szAddr, strlen(szAddr), A, &As) != DP_OK)
  {
	  MessageBox(NULL, "err1", "", MB_OK) ;
  }

  HRESULT CreateAddress(
  REFGUID guidSP,
  REFGUID guidDataType,
  LPCVOID lpData,
  DWORD dwDataSize,
  LPVOID lpAddress,
  LPDWORD lpdwAddressSize
);
guidDataType dwDataSize Data 
DPAID_ServiceProvider  16  {36E95EE0-8577-11cf-960C-0080C7534E82}  
DPAID_INet  10 (including NULL terminator)  "127.0.0.1"  
*/

		// Test the if the connection is available by attempting to initialize 
		if( FAILED( hr = ((CAwesomeApp*)pvContext)->m_pDP->InitializeConnection( pConnection, 0 ) ) )
			return FALSE; // Unavailable connection, keep enumerating

		// Found a good connection, so save it
		strcpy(((CAwesomeApp*)pvContext)->m_szDPCons[((CAwesomeApp*)pvContext)->m_nDPCons], pName->lpszShortNameA) ;
		((CAwesomeApp*)pvContext)->m_pDPCons[((CAwesomeApp*)pvContext)->m_nDPCons] = pConnection ;
		((CAwesomeApp*)pvContext)->m_nDPCons ++ ;
		
		return FALSE ;	// don't bother to..
	}
    return TRUE;		// ..keep enumerating
}

BOOL FAR PASCAL EnumSessionsCallback( LPCDPSESSIONDESC2 pdpsd, 
                                      DWORD* pdwTimeout, 
                                      DWORD dwFlags, 
                                      VOID* pvContext )
{
    if( dwFlags & DPESC_TIMEDOUT )
        return FALSE; // The enumeration has timed out, so stop the enumeration.
    
	((CAwesomeApp*)pvContext)->m_guidInstance = pdpsd->guidInstance ;
	((CAwesomeApp*)pvContext)->m_nDPSessions ++ ;
    
    return TRUE;
}

BOOL FAR PASCAL EnumPlayersCallback (
									  DPID dpId,
									  DWORD dwPlayerType,
									  LPCDPNAME lpName,
									  DWORD dwFlags,
									  LPVOID lpContext
									)
{
	if (dpId != ((CAwesomeApp*)lpContext)->m_DPID)
	{
		((CAwesomeApp*)lpContext)->m_DPIDs[((CAwesomeApp*)lpContext)->m_nRemoteShipEnumCounter++] = dpId ;

		/*char sz[256];
		sprintf(sz, "enumerated foreign dpid %d", (int)dpId) ;
		MessageBox(NULL, sz, "", MB_OK) ;*/
	}

	((CAwesomeApp*)lpContext)->m_nPlayersEnumd ++ ;
	
	return TRUE ;
}

HRESULT	CAwesomeApp::AddUserShip(int ndx, int nStartPos)
{
	D3DVECTOR v ;
	
	//MessageBox(NULL, "AUS: -1", "", MB_OK) ;

	if (m_Fighters[ndx].GetTriangleCount())
	{
		m_Fighters[ndx].ReleaseFighter() ;

		//MessageBox(NULL, "AUS: ReleaseFighter OK", "", MB_OK) ;
	}

	if (nStartPos == 0)
		m_Fighters[ndx].InitFromXFile("..\\mod1\\dropship.x", 0.8f, 0.7f, 0.6f, 0.7f) ;
	
//MessageBox(NULL, "AUS: 2", "", MB_OK) ;

	if (nStartPos == 1)
		m_Fighters[ndx].InitFromXFile("..\\mod1\\dropship.x", 0, 0, 1, 1.0f) ;

//MessageBox(NULL, "AUS: 3", "", MB_OK) ;

	if (m_Fighters[ndx].IndexToList() != S_OK)
	{
		MessageBox(NULL, "err: m_Fighters[ndx]", "", MB_OK) ;
		return E_FAIL ;
	}

//MessageBox(NULL, "AUS: 4", "", MB_OK) ;

	if (m_Fighters[ndx].MakeBoundingSphere() != S_OK)
	{
		MessageBox(NULL, "err: m_Fighters[ndx]", "", MB_OK) ;
		return E_FAIL ;
	}

//MessageBox(NULL, "AUS: 5", "", MB_OK) ;

	m_Fighters[ndx].ScaleFighter(0.06f) ;

	v = m_Track.vFlightPathPoints[1] - D3DVECTOR(0, 0, (float)nStartPos * 4.0f) ;
	m_Fighters[ndx].MoveTo(&m_vEyePt, &m_vLookAtPt, &v) ;
	m_Fighters[ndx].InitMissiles() ;
	
//MessageBox(NULL, "AUS: 6", "", MB_OK) ;

	m_Fighters[ndx].m_bMaintainCamera = FALSE ;
	m_Fighters[ndx].m_bMaintainHUD = FALSE ;
	m_Fighters[ndx].m_bUserControl = TRUE ;
	m_Fighters[ndx].m_bActiveUserShip = TRUE ;
	m_Fighters[ndx].m_bActiveComputerShip = FALSE ;

	m_Fighters[ndx].m_bExploding = FALSE ;
	m_Fighters[ndx].m_ndxExplosionTex = 0 ;

	return S_OK ;
}

HRESULT	CAwesomeApp::AddComputerShip(int ndx, int nStartPos)
{
	D3DVECTOR v ;
	
	m_Fighters[ndx].InitFromXFile("..\\mod1\\dropship.x", rnd(), rnd(), rnd(), 1.0f) ;

	if (m_Fighters[ndx].IndexToList() != S_OK)
	{
		Msg("err: m_Fighters[ndx]") ;
		return E_FAIL ;
	}

	if (m_Fighters[ndx].MakeBoundingSphere() != S_OK)
	{
		Msg("err: m_Fighters[ndx]") ;
		return E_FAIL ;
	}

	m_Fighters[ndx].ScaleFighter(0.06f) ;
	//v = m_Track.vFlightPathPoints[(nStartPos + 1) * 2] + D3DVECTOR(0, 25, 0) ;
	
	if (nStartPos % 2 == 0)
		v = m_Track.vFlightPathPoints[1] + D3DVECTOR((float)nStartPos * 2.0f , 0, 0) ;
	else
		v = m_Track.vFlightPathPoints[1] - D3DVECTOR((float)nStartPos * 2.0f , 0, 0) ;

	m_Fighters[ndx].MoveTo(&m_vEyePt, &m_vLookAtPt, &v) ;
	m_Fighters[ndx].InitMissiles() ;
	m_Fighters[ndx].m_bMaintainCamera = FALSE ;
	m_Fighters[ndx].m_bMaintainHUD = FALSE ;
	m_Fighters[ndx].m_bUserControl = FALSE ;
	m_Fighters[ndx].m_bActiveComputerShip = TRUE ;
	m_Fighters[ndx].m_bActiveUserShip = FALSE ;

	m_Fighters[ndx].m_bExploding = FALSE ;
	m_Fighters[ndx].m_ndxExplosionTex = 0 ;

	m_Fighters[ndx].m_fBaseMaxSpeedForwards *= /*1.03f*/1.0f + ((rnd() / 7.0f * (float)ndx)) ;
	m_Fighters[ndx].m_fCurMaxSpeedForwards *= /*1.03f*/1.0f + ((rnd() / 7.0f * (float)ndx)) ;

	m_Fighters[ndx].m_fTurboMaxSpeedForwards = m_Fighters[ndx].m_fBaseMaxSpeedForwards ;

	m_Fighters[ndx].m_fRollSpeed *= 10 ;
	m_Fighters[ndx].m_fBaseRollAngle = 120.0f ;
	m_Fighters[ndx].m_fCurRollAngle = 120.0f ;

	m_Fighters[ndx].m_fBaseSteerSpeed *= 2.5f ;
	m_Fighters[ndx].m_fCurSteerSpeed *= 2.5f ;


	/*char sz[256] ;
	sprintf (sz, "m_Fighters[%d] tri count = %d", ndx, m_Fighters[ndx].GetTriangleCount()) ;
	MessageBox(NULL, sz, "", MB_OK) ;*/
	
	return S_OK ;
}



HRESULT CAwesomeApp::AVI_OneTimeSceneInit()
{
	//return S_OK ;

	HRESULT hr ;

    // Create a texture to write the AVI file into
    D3DTextr_CreateEmptyTexture( "VideoTexture", 128, 128, 0,
		                         D3DTEXTR_16BITSPERPIXEL );

    // Initialize the AVI library
    AVIFileInit();

    // Open our AVI file
    if( FAILED( hr = AVIStreamOpenFromFile( &m_paviStream, "..\\avi\\skiing.avi",
                                     streamtypeVIDEO, 0, OF_READ, NULL ) ) )
    {
		// If the file wasn't found, look in the DirectX SDK media path
		CHAR strFullPath[512];
		strcpy( strFullPath, D3DUtil_GetDXSDKMediaPath() );

		strcat( strFullPath, "..\\avi1\\skiing.avi" );

        hr = AVIStreamOpenFromFile( &m_paviStream, strFullPath,
                                    streamtypeVIDEO, 0, OF_READ, NULL );

        // If the AVI was still not found, return failure.
        if( FAILED( hr ) )
        {
            Msg("Can't find SKIING.AVI file.") ;
            return E_FAIL;
        }
    }

    // Load the video stream
    if( NULL == ( m_pgfFrame = AVIStreamGetFrameOpen( m_paviStream, NULL ) ) )
        return E_FAIL;

    // Get the stream info
    if( FAILED( hr = AVIStreamInfo( m_paviStream, &m_psiStreamInfo,
                                    sizeof(AVISTREAMINFO) ) ) )
        return E_FAIL;

    return S_OK;
}

HRESULT CAwesomeApp::AVI_FrameMove()
{
	//return S_OK ;

    AVI_UpdateTexture();
	return S_OK ;
}

HRESULT CAwesomeApp::AVI_InitDeviceObjects()
{
	//return S_OK ;

    D3DTextr_RestoreAllTextures( m_pd3dDevice );
	m_pVidTex[0] = D3DTextr_GetSurface("VideoTexture") ;
	return S_OK ;
}

HRESULT CAwesomeApp::AVI_DeleteDeviceObjects()
{
	//return S_OK ;

    D3DTextr_InvalidateAllTextures();
	return S_OK;
}


HRESULT CAwesomeApp::AVI_FinalCleanup()
{
	return S_OK ;

    AVIStreamRelease( m_paviStream );
    AVIFileExit();
	return S_OK ;
}

HRESULT CAwesomeApp::AVI_UpdateTexture()
{
	//return S_OK ;

    // Get the texture surface so we can write to it.
    LPDIRECTDRAWSURFACE7 pddsTexture = D3DTextr_GetSurface("VideoTexture");
    if( NULL == pddsTexture )
        return E_FAIL;

    // Lock the surface so we can access it's bits
    DDSURFACEDESC2 ddsd;
    HRESULT hr;
    ddsd.dwSize = sizeof(DDSURFACEDESC2);
    hr = pddsTexture->Lock( NULL, &ddsd, DDLOCK_WAIT | DDLOCK_WRITEONLY, NULL );
    if( FAILED(hr) )
        return hr;

    // Check the surface's pixel format. Depending on the device and hardware
    // we're using, the system could create either 565 or 555 format 16 bit
    // surfaces. This app fuddles with texture bits, so we need to know what
    // format we're writing the AVI images to.
    BOOL bTextureIs565 = (ddsd.ddpfPixelFormat.dwGBitMask==0x7E0)?TRUE:FALSE;

    // Save the start time of the AVI file
    static FLOAT fAVIStartTime = ((FLOAT)clock())/CLOCKS_PER_SEC;

    // Use the clock to find which frame we should be drawing
    FLOAT fCurrTime     = ((FLOAT)clock())/CLOCKS_PER_SEC;
    FLOAT fElapsedTime  = fCurrTime-fAVIStartTime;
    FLOAT fAVITimeScale = ((FLOAT)m_psiStreamInfo.dwRate) / m_psiStreamInfo.dwScale;
    DWORD dwCurrFrame   = (DWORD)( fElapsedTime * fAVITimeScale );

    // If we exceed the AVI length, wrap to the start of the AVI
    if( dwCurrFrame >= m_psiStreamInfo.dwLength )
    {
        fAVIStartTime = ((FLOAT)clock())/CLOCKS_PER_SEC;
        dwCurrFrame   = m_psiStreamInfo.dwStart + 1;
    }

    // Get the current frame of the video
    BITMAPINFO* pbmi;
    if( FAILED( pbmi = (BITMAPINFO*)AVIStreamGetFrame( m_pgfFrame, dwCurrFrame ) ) )
        return E_FAIL;

    // Copy the current frame image to the surface. We recieve the video data
    // as a void pointer to a packed DIB. We have to skip past the header that
    // preceeds the raw video data.
    WORD* pSrc  = (WORD*)( sizeof(BITMAPINFO) + (BYTE*)pbmi );
    WORD* pDest = (WORD*)ddsd.lpSurface;

    // Copy the bits, pixel by pixel. Note that we need to handle the 565 and
    // 555 formats diffrently.
    if( bTextureIs565 )
    {
        for( DWORD i=0; i < 128*128; i++ )
        {
            WORD color = *pSrc++;
            *pDest++ = ((color & 0x1F)|((color & 0xFFE0)<<1));
        }
    }
    else
        memcpy( pDest, pSrc, sizeof(WORD)*128*128 );

    // We're done. Unlock the texture surface and return.
    pddsTexture->Unlock(NULL);

    return S_OK;
}

CAwesomeApp::SetCamera()
{
	switch (nCameraMode)
	{
		case IDM_CAM0:
			m_bCustomCameraPos = FALSE ;
			if (pftrCameraOn)
			{
				pftrCameraOn->SetCameraBirdsEye(&m_Track, &m_vEyePt, &m_vLookAtPt, 2000.0f, m_pd3dDevice) ;
				SetViewParams (&m_vEyePt, &m_vLookAtPt, &m_vUpVec, 0.1f) ;
			}
			break ;

		case IDM_CAM1:
			m_bCustomCameraPos = FALSE ;
			if (pftrCameraOn)
			{
				pftrCameraOn->SetCameraInternal(&m_Track, &m_vEyePt, &m_vLookAtPt, m_pd3dDevice) ;
				SetViewParams (&m_vEyePt, &m_vLookAtPt, &m_vUpVec, 0.1f) ;
			}
			break ;

		case IDM_CAM2:
			m_bCustomCameraPos = FALSE ;
			if (pftrCameraOn)
			{
				pftrCameraOn->SetCameraBehind(&m_Track, &m_vEyePt, &m_vLookAtPt, 0.0f, m_pd3dDevice) ;
				SetViewParams (&m_vEyePt, &m_vLookAtPt, &m_vUpVec, 0.1f) ;
			}
			break ;

		case IDM_CAM3:
			m_bCustomCameraPos = FALSE ;
			if (pftrCameraOn)
			{
				pftrCameraOn->SetCameraBehind(&m_Track, &m_vEyePt, &m_vLookAtPt, 8.0f, m_pd3dDevice) ;
				SetViewParams (&m_vEyePt, &m_vLookAtPt, &m_vUpVec, 0.1f) ;
			}
			break ;

		case IDM_CAM4:
			m_bCustomCameraPos = FALSE ;
			if (pftrCameraOn)
			{
				pftrCameraOn->SetCameraAbove(&m_Track, &m_vEyePt, &m_vLookAtPt, 2.0f, m_pd3dDevice) ;
				SetViewParams (&m_vEyePt, &m_vLookAtPt, &m_vUpVec, 0.1f) ;
			}
			break ;
		
		case IDM_CAM5:
			m_bCustomCameraPos = FALSE ;
			if (pftrCameraOn)
			{
				pftrCameraOn->SetCameraAbove(&m_Track, &m_vEyePt, &m_vLookAtPt, 10.0f, m_pd3dDevice) ;
				SetViewParams (&m_vEyePt, &m_vLookAtPt, &m_vUpVec, 0.1f) ;
			}
			break ;

		case IDM_CAM6:
			m_bCustomCameraPos = FALSE ;
			if (pftrCameraOn)
			{
				pftrCameraOn->SetCameraAbove(&m_Track, &m_vEyePt, &m_vLookAtPt, 40.0f, m_pd3dDevice) ;
				SetViewParams (&m_vEyePt, &m_vLookAtPt, &m_vUpVec, 0.1f) ;
			}
			break ;
	}
}




void CAwesomeApp::DoHelp(void)
{
	char sz[1024] ;	

	sprintf(sz, "x6.8\n\n") ;
	
	sprintf(sz, "%sUsage: x6 [x/c] [/fps] [/tt] [/s] [/2p] [/tr]\n\n", sz) ;
	
	sprintf(sz, "%s[x/c]\n", sz) ;
	sprintf(sz, "%sPlay with 'x' number of computer-controlled ships. 4 maximum. If supplied, this argument must appear first. This argument is not currently compatible with the '/2p' argument.\n\n", sz) ;

	sprintf(sz, "%s[/2p]\n", sz) ;
	sprintf(sz, "%sEnable 2-player LAN game. Run first instance, and OK DirectPlay service provider dialog before running second instance.\n\n", sz) ;

	sprintf(sz, "%s[/fps]\n", sz) ;
	sprintf(sz, "%sShow framerates.\n\n", sz) ;

	sprintf(sz, "%s[/fsaa]\n", sz) ;
	sprintf(sz, "%sEnable full-scene anti-aliasing, if available.\n\n", sz) ;

	sprintf(sz, "%s[/rt]\n", sz) ;
	sprintf(sz, "%sPlay with randomized track. Recommended, but strictly under development!\n\n", sz) ;

	sprintf(sz, "%s[/s]\n", sz) ;
	sprintf(sz, "%sEnable sound system.\n\n", sz) ;

	sprintf(sz, "%s[/tr]\n", sz) ;
	sprintf(sz, "%sTrivially reject track segments (for slower systems).\n\n", sz) ;

	sprintf(sz, "%s[/tt]\n", sz) ;
	sprintf(sz, "%sLoad test-track.\n\n", sz) ;

	sprintf(sz, "%s[/debug]\n", sz) ;
	sprintf(sz, "%sEnable output of debug error messages.\n\n", sz) ;

	MessageBox(NULL, sz, "x6.8", MB_ICONINFORMATION|MB_OK) ;
}

HRESULT CAwesomeApp::Game_DoRender(void)
{
//
// One-time game initialization:
//
	if (nInitStage != INITSTAGE_LOADED || (!ONEP_GAME && m_nPlayersEnumd < 2))
	{	
		if (SUCCEEDED(m_pd3dDevice->BeginScene()))
	    {
			Render2DTexQuad(m_pd3dDevice, m_pTextures->m_pTex, MISC_TEX_START + 1,  0, 0, 1.0f, 1.0f, 0, 1, 1, 1, 1, 0) ;
		}
		
		if (nInitStage != INITSTAGE_LOADED)
		{
			OutputText(0, 0, m_szInit) ;
			
			HDC hDC ;
			if( SUCCEEDED( m_pddsRenderTarget->GetDC(&hDC) ) )
			{
				m_pText->TxtOutCen(m_pText->m_hfBigRomanItalic, GetActiveWindow(), hDC, RGB(0,180,0), "loading...", 0.1f) ;
	            m_pddsRenderTarget->ReleaseDC(hDC);
		    }
				
			InitGameObjects() ;
		}

		m_pd3dDevice->EndScene() ;
		return S_OK ;
	}

//
// In-game per-frame initialization:
//
	/*if (m_bGameInProgress)
	{
		ulFrameCount++ ;
		fSecsSinceLastShamelessPlug += 1.0f / HiResFPS ;
	}*/
	
//
// Shamless plug
//
	/*if (fSecsSinceLastShamelessPlug >= 30.0f && m_fStencilFadeCurSecs <= 0.0f)
	{
		m_fStencilFadeMaxSecs = 0.15f ;
		m_fStencilFadeCurSecs = m_fStencilFadeMaxSecs ;
		m_ndxStencilFadeTex = MISC_TEX_START + 10 ;
		m_bStencilFadeExpand = TRUE ;
		m_fStencilFadeR = 1.0f ;
		m_fStencilFadeG = 1.0f ;
		m_fStencilFadeB = 1.0f ;
		m_fStencilFadeA = 1.0f ;
		m_fStencilFadeInitMag = +0.0f ;
		m_fStencilFadeMaxMag = +1.0f ;
		m_fStencilFadeRotDegPerSec = 0 ;
		fSecsSinceLastShamelessPlug = 0.0f ;
	}*/

	if (SUCCEEDED(m_pd3dDevice->BeginScene()))
    {
		if (m_bFSAA && m_bCLO_FSAA)
		{
			m_pd3dDevice->SetRenderState(D3DRENDERSTATE_ANTIALIAS, D3DANTIALIAS_SORTINDEPENDENT) ;
			m_pd3dDevice->SetRenderState(D3DRENDERSTATE_EDGEANTIALIAS, TRUE) ;
		}

	//
	// Render ground:
	//
		if (m_Ground.GetTriangleCount())
		{
			m_pd3dDevice->SetRenderState(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE) ;
			m_pd3dDevice->SetMaterial(&m_Ground.m_mtrMain) ;
			m_Ground.RenderOptimal(m_pd3dDevice, m_pTextures->m_pTex) ;
			nRenderedPolysGround += m_Ground.GetTriangleCount() ;
		}
	//
	// Render sky:
	//
		m_pd3dDevice->SetRenderState (D3DRENDERSTATE_CULLMODE, D3DCULL_CW) ;
		if (m_SkyDome.GetTriangleCount())
		{
			m_pd3dDevice->SetMaterial (&m_Track.mtrTrack) ;
			m_SkyDome.RenderOptimal(m_pd3dDevice, &m_pTextures->m_pTex[0]) ;
			nRenderedPolysSkyDome += m_SkyDome.GetTriangleCount() ;
		}
	//
	// Render track:
	//
		/*m_pd3dDevice->SetRenderState(D3DRENDERSTATE_SRCBLEND, m_SB) ;
		m_pd3dDevice->SetRenderState(D3DRENDERSTATE_DESTBLEND, m_DB) ;*/

		m_pd3dDevice->SetRenderState(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE) ;
		m_Track.Render(pftrCameraOn->m_ndxCurSeg, 
					   m_pd3dDevice,
					   m_pTextures->m_pTex,
					   m_pVidTex,
					   HiResFPS,
					   &m_vEyePt,
					   &nRenderedPolysTrack,
					   &nRenderedTrackSegs,
					   &nRenderedPolysTrackObjects,
					   &nRenderedTrackObjects,
					   m_bTrackTrivialRejection,
					   m_bShowCDNet,
					   m_bShowCDNet,
					   pftrCameraOn->m_fRollAngle,
					   pftrCameraOn->m_bMaintainInternalCamera) ;
	//
	// Render fighters, computer ones then user ones, then the local primary (for correct HUD x-parancy).
	//
		D3DMATRIX matIdent ;
		
		//D3DUtil_SetIdentityMatrix(matIdent) ;
		//m_pd3dDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &matIdent) ;

		m_pd3dDevice->SetRenderState( D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
		for (int i = 0 ; i < N_MAX_USER_SHIPS + N_MAX_COMP_SHIPS ; i ++)
			if (m_Fighters[i].m_bActiveComputerShip)
				m_Fighters[i].Render(m_pd3dDevice, &m_Track, &m_pTextures->m_pTex[0], &nRenderedPolysModel, FALSE, m_bShowBSs, m_bShowAABBs, nCameraMode == IDM_CAM1 || nCameraMode == IDM_CAM2, NO_LAPS, ONEP_GAME ? (N_COMP_SHIPS + N_USER_SHIPS + m_nPlayersEnumd) : 2, &m_vEyePt, HiResFPS, m_fAllTimeLocalBestLapTimeS) ;
		m_pd3dDevice->SetRenderState( D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);

		for (i = 0 ; i < N_MAX_USER_SHIPS + N_MAX_COMP_SHIPS ; i ++)
			if (m_Fighters[i].m_bActiveUserShip && !m_Fighters[i].m_bMaintainHUD)
				m_Fighters[i].Render(m_pd3dDevice, &m_Track, &m_pTextures->m_pTex[0], &nRenderedPolysModel, FALSE, m_bShowBSs, m_bShowAABBs, nCameraMode == IDM_CAM1 || nCameraMode == IDM_CAM2, NO_LAPS, ONEP_GAME ? (N_COMP_SHIPS + N_USER_SHIPS + m_nPlayersEnumd) : 2, &m_vEyePt, HiResFPS, m_fAllTimeLocalBestLapTimeS) ;
		m_pd3dDevice->SetRenderState( D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);

		for (i = 0 ; i < N_MAX_USER_SHIPS + N_MAX_COMP_SHIPS ; i ++)
			if (m_Fighters[i].m_bActiveUserShip && m_Fighters[i].m_bMaintainHUD)
				m_Fighters[i].Render(m_pd3dDevice, &m_Track, &m_pTextures->m_pTex[0], &nRenderedPolysModel, FALSE, m_bShowBSs, m_bShowAABBs, nCameraMode == IDM_CAM1 || nCameraMode == IDM_CAM2, NO_LAPS, ONEP_GAME ? (N_COMP_SHIPS + N_USER_SHIPS + m_nPlayersEnumd) : 2, &m_vEyePt, HiResFPS, m_fAllTimeLocalBestLapTimeS) ;
		m_pd3dDevice->SetRenderState( D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);

	//
	// Stencil.
 	//
		if (m_fStencilFadeCurSecs > 0.0f)
		{
			float mag ;
			if (m_bStencilFadeExpand)
				mag = 1.0f - (m_fStencilFadeCurSecs / m_fStencilFadeMaxSecs) ;
			else
				mag = 0.0f ;

			char sz[256];
			sprintf(sz, "%0.2f", mag) ;
			//MessageBox(NULL, sz, "", MB_OK) ;

			if (m_ndxStencilFadeTex != -1)
				Render2DTexQuad(m_pd3dDevice, m_pTextures->m_pTex, m_ndxStencilFadeTex, 0, 0, 1.0f, 1.0f, m_fStencilFadeInitMag + (m_fStencilFadeMaxMag * mag), m_fStencilFadeR, m_fStencilFadeG, m_fStencilFadeB, m_fStencilFadeA, m_fStencilFadeRotDegPerSec * m_fStencilFadeCurSecs) ;
			else
				Render2DColQuad(m_pd3dDevice, 0, 0, 1.0f, 1.0f, 0, m_fStencilFadeR, m_fStencilFadeG, m_fStencilFadeB, m_fStencilFadeA, m_fStencilFadeRotDegPerSec * m_fStencilFadeCurSecs) ;

			if (HiResFPS < MAX_FPS && HiResFPS > MIN_FPS)
				m_fStencilFadeCurSecs -= (1.0f / HiResFPS) ;
		}

	/*HDC hDC ;
	if( SUCCEEDED( m_pddsRenderTarget->GetDC(&hDC) ) )
	{
		m_pText->TxtOutCen(m_pText->m_hfBigRomanItalic, GetActiveWindow(), hDC, RGB(0,180,0), "cursor keys to play", 0.1f) ;
	    m_pddsRenderTarget->ReleaseDC(hDC);
	}*/

		m_pd3dDevice->EndScene() ;
    }

//
// Maintain total screen poly count
//
	nPPF = nRenderedPolysTrack +
		   nRenderedPolysModel +
		   nRenderedPolysGround +
		   nRenderedPolysSkyDome +	
		   nRenderedPolysTrackObjects ;
	
	PPF = nPPF ;
	TTP = (unsigned long)(nPPF * HiResFPS) ;

	RenderStats() ;
	
	return S_OK ;
}

HRESULT CAwesomeApp::Game_DoFramemove(void)
{
	return S_OK ;
}

HRESULT CAwesomeApp::UI_DoRender(void)
{
	OutputText(0, 0, "UI_DoRender(): [to be CGameSelector]. Waiting for ENTER.") ;
	return S_OK ;
}

HRESULT CAwesomeApp::UI_DoFramemove(void)
{
	return S_OK ;
}
