#ifndef __CProgressiveLODFileRenderObject__
#define __CProgressiveLODFileRenderObject__

	#include <D3DX8Math.h>

	#include "x7_primitives.h"
	#include "x7_utils.h"

	#include "CTextures.h"

class CProgressiveLODFileRenderObject
{
public:

//
// Construction / Destruction:
//
	 CProgressiveLODFileRenderObject() ;
	~CProgressiveLODFileRenderObject() ;

	char					 m_szFile[256] ;
	DWORD					 m_dwFVF ;
	LPD3DXPMESH				 m_pPMesh ;
    D3DMATERIAL8*			 m_mtrlMeshMaterials ;
    DWORD					 m_dwNumMaterials ;
    LPD3DXBUFFER			 m_pAdjacencyBuffer ;

	D3DXVECTOR3				 m_vBBoxMin, m_vBBoxMax, m_vCenter ;

//
// D3DX Mesh and PMesh Creation Layer:
//
	HRESULT MakeMesh_PMesh(LPDIRECT3D8 pD3D, LPDIRECT3DDEVICE8 pDev) ;

//
// World Matrix:
//
	D3DXMATRIX m_matWorld ;

//
// Meta data:
//
	ProjectBBox() ;

//
// D3DFrame Event Hooks:
//
	HRESULT RestoreDeviceObjects(LPDIRECT3D8 pD3D, LPDIRECT3DDEVICE8 pDev) ;
	HRESULT	InvalidateDeviceObjects() ;

//
// Render Methods:
//
	HRESULT Render(LPDIRECT3DDEVICE8 pDev, CTextures *pTex, unsigned long *ulPolyCount) ;
} ;

#endif