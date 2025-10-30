#include "CRace.h"

/*
 *
 * Construction / Destruction:
 *
 */
	CRace::CRace()
	{
	//
	// Object Instances:
	//
		m_pGround = NULL ;
		/*m_pGround = new CGround(20000) ;
		if (!m_pGround)
			Msg("CRace::CRace(): new m_pGround == NULL") ;*/

		m_pSky = NULL ;
		m_pSky = new CSkyDome ;
		if (!m_pSky)
			Msg("CRace::CRace(): new m_pSky == NULL") ;

		m_pTrack = NULL ;
		/*m_pTrack = new CRaceTrack ;
		if (!m_pTrack)
			Msg("CRace::CRace() new m_pTrack == NULL") ;*/

		m_pCamera = NULL ;
		m_pCamera = new CCamera ;
		if (!m_pCamera)
			Msg("CRace::CRace() new m_pCamera == NULL") ;

		m_pFighter = NULL ;
		/*m_pFighter = new CFighter("..\\Resource\\mod\\002.x") ;
		if (!m_pFighter)
			Msg("CRace::CRace() new m_pFighter == NULL") ;*/
	}
	CRace::~CRace()
	{
		SAFE_DELETE(m_pGround) ;
		SAFE_DELETE(m_pSky) ;
		SAFE_DELETE(m_pTrack) ;
		SAFE_DELETE(m_pCamera) ;
		SAFE_DELETE(m_pFighter) ;
	}

/*
 *
 * D3DFrame Event Hooks.
 *
 */
	HRESULT CRace::RestoreDeviceObjects(LPDIRECT3D8 pD3D, LPDIRECT3DDEVICE8 pDev)
	{
		HRESULT hr = S_OK ;
		
		if (m_pGround)
			hr = m_pGround->RestoreDeviceObjects(pD3D, pDev) ;
		
		if (m_pSky)
			hr = m_pSky->RestoreDeviceObjects(pD3D, pDev) ;

		if (m_pTrack)
			hr = m_pTrack->RestoreDeviceObjects(pD3D, pDev) ;

		if (m_pFighter)
			hr = m_pFighter->RestoreDeviceObjects(pD3D, pDev) ;

		return hr ;
	}
	HRESULT	CRace::InvalidateDeviceObjects()
	{
		if (m_pGround)
			m_pGround->InvalidateDeviceObjects() ;

		if (m_pSky)
			m_pSky->InvalidateDeviceObjects() ;

		if (m_pTrack)
			m_pTrack->InvalidateDeviceObjects() ;

		if (m_pFighter)
			m_pFighter->InvalidateDeviceObjects() ;

		return S_OK ;
	}

	HRESULT CRace::Render(LPDIRECT3DDEVICE8 pDev, CTextures *pTex, unsigned long *pulPolyCount)
	{
	//
	// Objects with no need for D3D lighting:
	//
		// no lighting, please
		pDev->SetRenderState(D3DRS_LIGHTING, FALSE) ;
	
		// sky
		if (m_pSky)
		{
			pDev->SetRenderState(D3DRS_CULLMODE, D3DCULL_CW) ;
			m_pSky->Render(pDev, pTex, pulPolyCount, TRUE) ;
			pDev->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW) ;
		}
	
		// ground
		if (m_pGround)
		{
			pDev->SetRenderState(D3DRS_CULLMODE, D3DCULL_CW) ;
			m_pGround->Render(pDev, pTex, pulPolyCount, m_pCamera) ;
			pDev->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW) ;
		}

	//
	// Objects which need D3D lighting:
	//
		// set ambient light state
		pDev->SetRenderState(D3DRS_LIGHTING, TRUE) ;
		pDev->SetRenderState(D3DRS_AMBIENT, 0x00888888) ;

		// track
		if (m_pTrack)
		{
			pDev->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE) ;
			pDev->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE) ;
			m_pTrack->Render(pDev, pTex, pulPolyCount) ;
			pDev->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE) ;
			pDev->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW) ;
		}

		// fighter
		if (m_pFighter)
		{
			m_pFighter->Render(pDev, pTex, pulPolyCount) ;
		}

		return S_OK ;
	}
	HRESULT CRace::FrameMove(LPDIRECT3DDEVICE8 pDev, CUserInput *pInput, float fFPS, D3DXMATRIX *pmatProj, D3DVIEWPORT8 *pVP)
	{
		if (fFPS == 0)
			return S_OK ;

	//
	// Set view matrix:
	//
		if (m_pCamera)
		{
			m_pCamera->SetViewMatrix(pDev) ;
			m_pCamera->SetManualFromInput(pDev, pInput, fFPS) ;
			m_pCamera->SetPresetFromInput(pDev, pInput) ;
		}

	//
	// Setup ground for rendering, based on camera position & orientation:
	//
		if (m_pGround && m_pCamera)
			m_pGround->FrameMove(pDev, pInput, fFPS, m_pCamera, pmatProj, pVP) ;

	//
	// Track visibility determination:
	//
		if (m_pTrack)
			m_pTrack->FrameMove(pDev, pInput, fFPS, m_pCamera, pmatProj, pVP) ;

		return S_OK ;
	}
