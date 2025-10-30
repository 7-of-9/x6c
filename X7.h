#ifndef __X7__
#define __X7__

#include <stdio.h>
#include <windows.h>
#include <commdlg.h>

#include <D3DX8.h>
#include ".\D3DFrame\Include\D3DApp.h"
#include ".\D3DFrame\Include\D3DFont.h"
#include ".\D3DFrame\Include\D3DUtil.h"
#include ".\D3DFrame\Include\DXUtil.h"

#include "CRace.h"
#include "CTextures.h"
#include "CUserInput.h"
#include "CGameSelector.h"
#include "CThread.h"

class Cx7 : public CD3DApplication, CThread
{

public:
    HRESULT OneTimeSceneInit() ;
    HRESULT InitDeviceObjects() ;
    HRESULT RestoreDeviceObjects() ;
    HRESULT InvalidateDeviceObjects() ;
    HRESULT DeleteDeviceObjects() ;
    HRESULT Render() ;
    HRESULT FrameMove() ;
    HRESULT FinalCleanup() ;
    LRESULT MsgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) ;

	DWORD	ThreadProc() ;

//
// Construction / Destruction:
//
    Cx7() ;

//
// Application State:
//
	BOOL m_bInGameSelector ;
	BOOL m_bLoadingGame ;
	BOOL m_bInGame ;

//
// Objects:
//
	CRace *m_pTestRace ;
	CTextures *m_pTextures ;
	CD3DFont *m_pStatsFont ;
	CUserInput *m_pUserInput ;
	CGameSelector *m_pGameSelector ;

//
// Performance Counters:
//
	float m_fHiResFPS ;
	float m_fPPF ;
	float m_fMTS ;

//
// Top-level Display Settings:
//
	D3DVIEWPORT8 m_vpViewport ;
	D3DXMATRIX   m_matProj ;
	BOOL	     m_bWireframe ;
} ;


#endif