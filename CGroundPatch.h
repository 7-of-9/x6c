#ifndef __CGroundPatch__
#define __CGroundPatch__

#include <D3DX8Math.h>

#include "x7_primitives.h"
#include "x7_utils.h"
#include "tex.h"

#include "CUserInput.h"
#include "CProceduralRenderObject.h"

#define PATCH_MAX_LOD_SQ		16
#define PATCH_MAX_LOD_LEVELS	5

class CGroundPatch
{
public:

//
// Construction / Destruction:
//
	CGroundPatch(LPD3DXVECTOR3 pvTL, float fWidth, float fDepth, float *pfHeightmap, unsigned long ulNextRowHeightmapDelta, unsigned long ulMaxExtent) ;
	~CGroundPatch() ;

//
// Terrain Generator:
//
	HRESULT CreateFastPatch(int nPatchSQ, LPD3DXVECTOR3 pvTL, float fWidth, float fDepth, CProceduralRenderObject *pRO, float *pfHeightmap, unsigned long ulNextRowHeightmapDelta, unsigned long ulMaxExtent) ;
	CProceduralRenderObject *m_pPatchLOD[PATCH_MAX_LOD_LEVELS] ;

//
// D3DFrame Event Hooks:
//
	HRESULT RestoreDeviceObjects(LPDIRECT3D8 pD3D, LPDIRECT3DDEVICE8 pDev) ;
	HRESULT	InvalidateDeviceObjects() ;
    HRESULT Render(LPDIRECT3DDEVICE8 pDev, CTextures *pTex, unsigned long *pulPolyCount, int nLOD) ;
    HRESULT FrameMove(LPDIRECT3DDEVICE8 pDev, CUserInput *pInput, float fFPS) ;
} ;

#endif