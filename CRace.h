#ifndef __CRace__
#define __CRace__

#include <D3DX8Math.h>

#include "x7_primitives.h"
#include "x7_utils.h"

	#include "CRaceTrack.h"
	#include "CGround.h"
	#include "CFighter.h"
	#include "CSkyDome.h"
	#include "CTextures.h"
	#include "CUserInput.h"
	#include "CCamera.h"


class CRace
{
	
public:
	CRaceTrack *m_pTrack ;
	CGround *m_pGround ;
	CSkyDome *m_pSky ;
	CCamera *m_pCamera ;
	CFighter *m_pFighter ;

//
// Construction / Destruction:
//
	CRace() ;
	~CRace() ;

//
// D3DFrame Event Hooks:
//
	HRESULT RestoreDeviceObjects(LPDIRECT3D8 pD3D, LPDIRECT3DDEVICE8 pDev) ;
	HRESULT	InvalidateDeviceObjects() ;
    HRESULT Render(LPDIRECT3DDEVICE8 pDev, CTextures *pTex, unsigned long *pulPolyCount) ;
    HRESULT FrameMove(LPDIRECT3DDEVICE8 pDev, CUserInput *pInput, float fFPS, D3DXMATRIX *pmatProj, D3DVIEWPORT8 *pVP) ;
} ;

#endif