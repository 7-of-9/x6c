#ifndef __CProceduralRenderObject__
#define __CProceduralRenderObject__

	#include <D3DX8Math.h>
	#include "d3dutil.h"

	#include "x7_primitives.h"
	#include "x7_utils.h"

	#include "CCamera.h"
	#include "CTextures.h"

class CProceduralRenderObject
{
public:

//
// Construction / Destruction:
//
	~CProceduralRenderObject() ;
	 CProceduralRenderObject() ;

//
// Base X7LT Layer:
//
	unsigned long m_nBaseX7LTs ;	
	X7LT *m_pX7LTs ;
	X7LT *m_pFastLastX7LT ;

	X7LT *AddX7LT(UNCOLOREDVERTEX *pVerts, D3DCOLOR *pColors, D3DCOLOR *pSpecularColors, unsigned long ndxTex, BOOL bIncludeInCDNet) ;
	X7LT *LastX7LT() ;
	X7LT *FirstX7LT() ;

	void ScaleX7LTs(float s) ;
	void RotateX7LTsY(float n, LPD3DXVECTOR3 pvO) ;

//
// Indexed Triangle List Layer, w/ pointers to D3DX Mesh Layer:
//
	typedef struct
	{
		BOOL			 bStrip ;
		BOOL			 bList ;
		unsigned		 ndxTex ;
		unsigned		 nPolys ;
		
		UNCOLOREDVERTEX			*pUnlitVertices ;
		COLOREDVERTEX			*pLitVertices ;
		COLOREDVERTEXWITHNORMAL *pLitVerticesWithNormals ;

		WORD			*pIndices ;
		DWORD			 dwNumVertices ;
		DWORD			 dwNumIndices ;

	    D3DMATERIAL8	 mtrlMaterial ;

		LPD3DXMESH		 pMesh ;
		
		D3DXVECTOR3		 vBBoxMin, vBBoxMax, vBBox[8], vCenter ;

		D3DXVECTOR4		 v4[8] ;
		int				 nOut[8] ;

		BOOL			 bVisible ;

	} _INDEXED_VERTS ;
	
	float fDA, fDB, fDC, fDD, fDE ;

	_INDEXED_VERTS m_ntvRS[8] ;
	int m_nRSs ;
	DWORD m_dwFVF ;

	HRESULT IndexToList() ;
	void GetDistinctRenderStates() ;
	BOOL CompareIndexedVertex(unsigned ndx, X7LT *tri, int v, int nRS) ;
	void AddIndexedVertex(unsigned ndx, X7LT *tri, int v, int nRS) ;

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
	GetBBoxVisibilityFlags(LPDIRECT3DDEVICE8 pDev, D3DXMATRIX *pmatProj, CCamera *pCam, D3DVIEWPORT8 *pVP) ;

//
// D3DFrame Event Hooks:
//
	HRESULT RestoreDeviceObjects(LPDIRECT3D8 pD3D, LPDIRECT3DDEVICE8 pDev) ;
	HRESULT	InvalidateDeviceObjects() ;

//
// Render Methods:
//
	HRESULT Render(LPDIRECT3DDEVICE8 pDev, CTextures *pTex, unsigned long *ulPolyCount, BOOL bInternalUseWorldMatrix) ;
} ;

#endif