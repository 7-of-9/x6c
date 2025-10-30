#define STRICT



#include "x7.h"
#include "resource.h"




//-----------------------------------------------------------------------------
// Name: WinMain()
// Desc: Entry point to the program. Initializes everything, and goes into a
//       message-processing loop. Idle time is used to render the scene.
//-----------------------------------------------------------------------------
INT WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, INT)
{
    Cx7 d3dApp ;

    if (FAILED(d3dApp.Create(hInst)))
        return 0 ;

    return d3dApp.Run() ;
}




//-----------------------------------------------------------------------------
// Name: Cx7()
// Desc: Constructor
//-----------------------------------------------------------------------------
Cx7::Cx7()
{
//
// D3DFrame Member Overrides:
// 
    m_strWindowTitle    = _T("x7.c") ;
    m_bUseDepthBuffer   = TRUE ;
    m_dwCreationWidth   = 640 ;
    m_dwCreationHeight  = 480 ;

//
// Application State:
//
	m_bInGameSelector = FALSE ;
	m_bLoadingGame = FALSE ;
	m_bInGame = FALSE ;
	
//
// Object Instances:
//
	m_pTestRace = NULL ;
	m_pTextures = NULL ;
	m_pStatsFont = NULL ;
	m_pUserInput = NULL ;
	m_pGameSelector = NULL ;

//
// Timing and Performance Counters:
//
	m_fHiResFPS = 0 ;
	m_fPPF = 0 ;
	m_fMTS = 0 ;

//
// Top-level Display Settings:
//
	m_bWireframe = FALSE ;
}




//-----------------------------------------------------------------------------
// Name: OneTimeSceneInit()
// Desc: Called during initial app startup, this function performs all the
//       permanent initialization of device-independent scene objects, i.e.
//		 X7LTs and indexed data (NOT VBs & IBs), and peripheral objects.
//-----------------------------------------------------------------------------
HRESULT Cx7::OneTimeSceneInit()
{
	m_pStatsFont = new CD3DFont(_T("Arial"), 10) ;
	if (!m_pStatsFont)
		Msg("Cx7::OneTimeSceneInit(): new m_pStatsFont == NULL") ;

	m_bLoadingGame = TRUE ;

    BeginThreadProc() ;

	return S_OK ;
}



DWORD Cx7::ThreadProc()
{
	m_pUserInput = new CUserInput(m_hWnd) ;
	if (!m_pUserInput)
		Msg("Cx7::OneTimeSceneInit(): new m_pUserInput == NULL") ;

	m_pGameSelector = new CGameSelector ;
	if (!m_pGameSelector)
		Msg("Cx7::OneTimeSceneInit(): new m_pGameSelector == NULL") ;

	m_pTextures = new CTextures ;
	if (!m_pTextures)
		Msg("Cx7::OneTimeSceneInit(): new m_pTextures == NULL") ;

	m_pTestRace = new CRace ;
	if (!m_pTestRace)
		Msg("Cx7::OneTimeSceneInit(): new m_pTestRace == NULL") ;
	
	if (m_pTestRace)
		if (m_pTestRace->RestoreDeviceObjects(m_pD3D, m_pd3dDevice) != S_OK)
			Msg("Cx7::RestoreDeviceObjects: m_pTestRace->RestoreDeviceObjects() != S_OK") ;

	/*if (m_pStatsFont)
		if (m_pStatsFont->RestoreDeviceObjects() != S_OK)
			Msg("Cx7::RestoreDeviceObjects: m_pStatsFont->RestoreDeviceObjects() != S_OK") ;*/

	if (m_pTextures)
		if (m_pTextures->RestoreDeviceObjects(m_pD3D, m_pd3dDevice) != S_OK)
			Msg("Cx7::RestoreDeviceObjects: m_pTextures->RestoreDeviceObjects() != S_OK") ;

	//MessageBox(NULL, "ThreadProc all done", "", MB_OK) ;

	m_bLoadingGame = FALSE ;
	m_bInGame = TRUE ;

	return 0 ;
}



//-----------------------------------------------------------------------------
// Name: FrameMove()
// Desc: Called once per frame, the call is the entry point for animating
//       the scene.
//-----------------------------------------------------------------------------
HRESULT Cx7::FrameMove()
{
	if (m_pUserInput)
	{
		m_pUserInput->PollKeyboard() ;
		m_pUserInput->PollMouse() ;

		if (m_pUserInput->m_bF11)
			m_bWireframe = TRUE ;

		if (m_pUserInput->m_bF12)
			m_bWireframe = FALSE ;
	}

	if (m_pTestRace)
		m_pTestRace->FrameMove(m_pd3dDevice, m_pUserInput, m_fFPS/*m_fHiResFPS*/, &m_matProj, &m_vpViewport) ;

    return S_OK ;
}




//-----------------------------------------------------------------------------
// Name: Render()
// Desc: Called once per frame, the call is the entry point for 3d
//       rendering. This function sets up render states, clears the
//       viewport, and renders the scene.
//-----------------------------------------------------------------------------
HRESULT Cx7::Render()
{
	static float fStartTimePrevFrame = 0,
				 fStartTimeThisFrame = 0,
				 fFrameInterval = 0 ;
	unsigned long ulPolyCount = 0 ;

//
// Compute HiResFPS:
//
	fStartTimeThisFrame = DXUtil_Timer(TIMER_GETABSOLUTETIME) ;

//
// RenderStates we know and love:
//
	m_pd3dDevice->SetRenderState(D3DRS_FILLMODE, m_bWireframe ? D3DFILL_WIREFRAME : D3DFILL_SOLID) ;
	m_pd3dDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA) ;
	m_pd3dDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA) ;
	m_pd3dDevice->SetRenderState(D3DRS_AMBIENTMATERIALSOURCE, D3DMCS_COLOR1) ;

//
// Render:
//
    if (SUCCEEDED(m_pd3dDevice->BeginScene()))
    {
		if (m_bInGameSelector)
		{
			//...
		}
		
		if (m_bLoadingGame)
		{
			m_pd3dDevice->Clear(0, NULL, D3DCLEAR_TARGET|D3DCLEAR_ZBUFFER, 0x000000ff, 1.0f, 0x000000ff) ;
		}
		
		if (m_bInGame)
		{
			// clear the framebuffer and zbuffer
			m_pd3dDevice->Clear(0, NULL, D3DCLEAR_TARGET|D3DCLEAR_ZBUFFER, 0x00000000, 1.0f, 0x00000000) ;

			// render the race
			m_pTestRace->Render(m_pd3dDevice, m_pTextures, &ulPolyCount) ;
			
			// stats:
			char sz[256] ;
			float y = 0, d = 20 ;
		
			m_pStatsFont->DrawText( 2, y, D3DCOLOR_ARGB(255,0,255,0), m_strFrameStats ); y += d ;
			m_pStatsFont->DrawText( 2, y, D3DCOLOR_ARGB(255,0,255,0), m_strDeviceStats ); y += d ;
			
			y += d ;

			sprintf(sz, "%03.0f FPS", m_fHiResFPS) ;
			m_pStatsFont->DrawText(2, y, D3DCOLOR_ARGB(255,0,255,0), sz) ; y += d ;
			sprintf(sz, "%d PPF", (int)ulPolyCount) ;
			m_pStatsFont->DrawText(2, y, D3DCOLOR_ARGB(255,0,255,0), sz) ; y += d ;
			
			y += d ;

			sprintf(sz, "vEyePt: %0.1f,%0.1f,%0.1f", m_pTestRace->m_pCamera->m_vEyePt.x, m_pTestRace->m_pCamera->m_vEyePt.y, m_pTestRace->m_pCamera->m_vEyePt.z) ;
			m_pStatsFont->DrawText(2, y, D3DCOLOR_ARGB(255,0,255,0), sz) ; y += d ;
			sprintf(sz, "vLookAtPt: %0.1f,%0.1f,%0.1f", m_pTestRace->m_pCamera->m_vLookAtPt.x, m_pTestRace->m_pCamera->m_vLookAtPt.y, m_pTestRace->m_pCamera->m_vLookAtPt.z) ;
			m_pStatsFont->DrawText(2, y, D3DCOLOR_ARGB(255,0,255,0), sz) ; y += d ;
		
			y += d ;

			/*sprintf(sz, "%d/%d segs visible", m_pTestRace->m_pTrack->m_nVisibleSegs, m_pTestRace->m_pTrack->m_nSegs) ;
			m_pStatsFont->DrawText(2, y, D3DCOLOR_ARGB(255,0,255,0), sz) ; y += d ;*/

			if (m_pTestRace->m_pGround)
			{
				sprintf(sz, "%d^2 patches @ max res. %d^2",
					PATCHES_SQ,
					PATCH_MAX_LOD_SQ) ;
				m_pStatsFont->DrawText(2, y, D3DCOLOR_ARGB(255,0,255,0), sz) ; y += d ;
				sprintf(sz, "%d patches visible [heightmap res.: %lu ^2]",
					m_pTestRace->m_pGround->m_nVisiblePatches,
					m_pTestRace->m_pGround->m_ulHeightmapSQ) ;
				m_pStatsFont->DrawText(2, y, D3DCOLOR_ARGB(255,0,255,0), sz) ; y += d ;
			}
		}

		m_pd3dDevice->EndScene() ;
    }

//
// Compute HiResFPS:
//
	if (fStartTimePrevFrame != 0)
	{
		fFrameInterval = fStartTimeThisFrame - fStartTimePrevFrame ;
		m_fHiResFPS = 1.0f / fFrameInterval ;
		/*char sz[256] ;
		sprintf(sz, "Frame Interval: %0.5f    HiResFPS: %0.1f\n", fFrameInterval, m_fHiResFPS) ;
		OutputDebugString(sz) ;*/
	}
	fStartTimePrevFrame = fStartTimeThisFrame ;

    return S_OK ;
}




//-----------------------------------------------------------------------------
// Name: InitDeviceObjects()
// Desc: Initialize scene objects.
//-----------------------------------------------------------------------------
HRESULT Cx7::InitDeviceObjects()
{
	m_pStatsFont->InitDeviceObjects(m_pd3dDevice) ;

    return S_OK ;
}




//-----------------------------------------------------------------------------
// Name: RestoreDeviceObjects()
// Desc: Initializes device-dependent scene objects (VBs & IBs).
//-----------------------------------------------------------------------------
HRESULT Cx7::RestoreDeviceObjects()
{
//
// (Re)create Device Objects (VBs & IBs for CRenderObject-based objects):
//
	if (m_pStatsFont)
		if (m_pStatsFont->RestoreDeviceObjects() != S_OK)
			Msg("Cx7::RestoreDeviceObjects: m_pStatsFont->RestoreDeviceObjects() != S_OK") ;

	if (!m_bLoadingGame)
	{
		if (m_pTestRace)
			if (m_pTestRace->RestoreDeviceObjects(m_pD3D, m_pd3dDevice) != S_OK)
				Msg("Cx7::RestoreDeviceObjects: m_pTestRace->RestoreDeviceObjects() != S_OK") ;

		if (m_pTextures)
			if (m_pTextures->RestoreDeviceObjects(m_pD3D, m_pd3dDevice) != S_OK)
				Msg("Cx7::RestoreDeviceObjects: m_pTextures->RestoreDeviceObjects() != S_OK") ;
	}

//
// Initialize Projection Matrix:
//
    FLOAT fAspect = m_d3dsdBackBuffer.Width / (FLOAT)m_d3dsdBackBuffer.Height ;
    D3DXMatrixPerspectiveFovLH(&m_matProj, D3DX_PI/4, fAspect, 1.0f, 100000000.0f) ;
    m_pd3dDevice->SetTransform(D3DTS_PROJECTION, &m_matProj) ;

//
// Define the viewport:
//
	m_vpViewport.Width  = (DWORD)(m_d3dsdBackBuffer.Width  * 1.0f) ;
	m_vpViewport.Height = (DWORD)(m_d3dsdBackBuffer.Height * 1.0f) ;
	m_vpViewport.X		= (DWORD)(m_d3dsdBackBuffer.Width  * 0.0f) ;
	m_vpViewport.Y		= (DWORD)(m_d3dsdBackBuffer.Height * 0.0f) ;
	m_vpViewport.MinZ	= 0 ;
	m_vpViewport.MaxZ	= 1 ;
	m_pd3dDevice->SetViewport(&m_vpViewport) ;

	return S_OK ;
}




//-----------------------------------------------------------------------------
// Name: InvalidateDeviceObjects()
// Desc: Destroys device-dependent scene objects (VBs & IBs).
//-----------------------------------------------------------------------------
HRESULT Cx7::InvalidateDeviceObjects()
{
	if (m_pTestRace)
	    m_pTestRace->InvalidateDeviceObjects();

	if (m_pStatsFont)
	    m_pStatsFont->InvalidateDeviceObjects();

	if (m_pTextures)
		m_pTextures->InvalidateDeviceObjects() ;

    return S_OK ;
}




//-----------------------------------------------------------------------------
// Name: DeleteDeviceObjects()
// Desc: Called when the app is exiting, or the device is being changed,
//       this function deletes any device dependent objects.
//-----------------------------------------------------------------------------
HRESULT Cx7::DeleteDeviceObjects()
{
    m_pStatsFont->DeleteDeviceObjects() ;

    return S_OK ;
}




//-----------------------------------------------------------------------------
// Name: FinalCleanup()
//-----------------------------------------------------------------------------
HRESULT Cx7::FinalCleanup()
{
	SAFE_DELETE(m_pStatsFont)
	SAFE_DELETE(m_pTestRace)
	SAFE_DELETE(m_pTextures)
	SAFE_DELETE(m_pUserInput)
	SAFE_DELETE(m_pGameSelector)

    return S_OK ;
}




//-----------------------------------------------------------------------------
// Name: MsgProc()
// Desc: Message proc function to handle key and menu input
//-----------------------------------------------------------------------------
LRESULT Cx7::MsgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	return CD3DApplication::MsgProc(hWnd, uMsg, wParam, lParam) ;
}



