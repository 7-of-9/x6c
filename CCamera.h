#ifndef __CCamera__
#define __CCamera__

#include <D3DX8Math.h>

#include "x7_primitives.h"
#include "x7_utils.h"

#include "CUserInput.h"

class CCamera
{
	
public:
//
// Construction / Destruction:
//
	CCamera() ;
	~CCamera() ;

//
// Camera Data:
//
	SetViewMatrix(LPDIRECT3DDEVICE8 pDev) ;

	D3DXVECTOR3 m_vEyePt, m_vLookAtPt, m_vUpVec ;
	D3DXMATRIX  m_matView ;

	D3DXVECTOR3 m_vMouseRelativeXAxis ;
	D3DXVECTOR3 m_vMouseRelativeYAxis ;
	float		m_fMouseLockCurRot ;

//
// Manual Changes:
//
	SetManualFromInput(LPDIRECT3DDEVICE8 pDev, CUserInput *pInput, float fFPS) ;
	
//
// Presets:
//
	SetPresetFromInput(LPDIRECT3DDEVICE8 pDev, CUserInput *pInput) ;
} ;

#endif


