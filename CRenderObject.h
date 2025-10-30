#include "x4_primitives.h"
#include "x4_utils.h"

#ifndef __RenderObject__
#define __RenderObject__

class CRenderObject
{

protected:

	x4lt	  *m_pPolys ;							// base unindexed polys.
	unsigned   m_nPolys ;

public:
	typedef struct
	{
		BOOL					 bStrip ;
		BOOL					 bList ;
		unsigned				 ndxTex ;
		unsigned				 nPolys ;
		LPDIRECT3DVERTEXBUFFER7  pVB ;
		D3DVERTEX				*pVertices ;
		D3DLVERTEX				*pLitVertices ;
		MYHWVERTEX				*pHWVertices ;
		WORD					*pIndices ;
		DWORD					 dwNumVertices ;
		DWORD					 dwNumIndices ;
	} _INDEXED_TEXED_VERTS ;
	DWORD				 m_dwFVF ;					// tlvertex, myhwvertex or vertex fvf type in m_ntvRS[]
	BOOL				 m_bApplyD3DLightingEngine ;// D3DRENDERSTATE_LIGHTING true/false?
	_INDEXED_TEXED_VERTS m_ntvRS[8] ;				// max. 8 diff. render states
	unsigned			 m_nRenderStates ;

	D3DLVERTEX			*m_pVerticesBS ;			// bounding sphere.
	DWORD				 m_dwNumVerticesBS ;
	WORD				*m_pIndicesBS ;
	DWORD				 m_dwNumIndicesBS ;
	float				 m_fRadiusBS ;
	DWORD				 m_dwVisibilityBS ;			// ComputeSphereVisiblity return values.
	BOOL				 m_bVisible ;
	
	D3DVECTOR			 vBoundaryBoxTL,			// bounding box.
						 vBoundaryBoxBR ;
	D3DVECTOR			 vAABBCenter ;				// center

	D3DVECTOR			 vXAxis,					// maintained by all geom.
						 vYAxis,					// manip. functions
						 vZAxis ;

	D3DVECTOR			 vCenter ;					// center!
	
	float				 m_fWidth,
						 m_fHeight,
						 m_fDepth ;
	
	float				 m_fSmallestDimension ;		// smallest width/depth/height; used in collision detection

	void	 AverageNormals(void) ;
	HRESULT	 IndexToList(void) ;
	HRESULT	 IndexToStrip(void) ;
	void	 GetDistinctRenderStates(void) ;

	BOOL	 CompareIndexedVertex(unsigned ndx, x4lt *tri, int v, int nRS) ;
	BOOL	 CompareIndexedVertex2(unsigned ndx, x4lt *tri, int v, int nRS) ;
	void	 AddIndexedVertex(unsigned ndx, x4lt *tri, int v, int nRS) ;

	HRESULT	 MakeVB (LPDIRECT3D7 pD3D, LPDIRECT3DDEVICE7 pDev) ;

	void	 RenderOptimal (LPDIRECT3DDEVICE7 pd3dDevice, LPDIRECTDRAWSURFACE7 *pTex) ;
	void	 RenderOptimalAVI (LPDIRECT3DDEVICE7 pd3dDevice, LPDIRECTDRAWSURFACE7 *pTex, LPDIRECTDRAWSURFACE7 *pVidTex) ;
	void	 RenderIndexedVBStrip (LPDIRECT3DDEVICE7 pd3dDevice, LPDIRECTDRAWSURFACE7 *pTex) ;
	void	 RenderIndexedVB (LPDIRECT3DDEVICE7 pd3dDevice, LPDIRECTDRAWSURFACE7 *pTex) ;
	void	 RenderIndexed (LPDIRECT3DDEVICE7 pd3dDevice, LPDIRECTDRAWSURFACE7 *pTex) ;
	void	 RenderUnIndexed (LPDIRECT3DDEVICE7 pd3dDevice, LPDIRECTDRAWSURFACE7 *pTex) ;

	void	 OneTimeInit (void) ;
	
	void	 GetBSVisibility(LPDIRECT3DDEVICE7 pd3dDevice) ;
	HRESULT	 MakeBoundingSphere(void) ;

	void	 Release (void) ;
	
	x4lt	 *GetFirstTriangle(void) ;
	x4lt	 *GetLastTriangle(void) ;
	x4lt	 *pFastLastTriangle ;
	x4lt	 *AddTriangle (D3DVERTEX *pVerts, D3DCOLOR *pColor, D3DCOLOR *pSpecularColor, unsigned ndxTex, BOOL bIncludeInCDNet) ;
	unsigned GetTriangleCount (void) ;
	void	 GetAABB (D3DVECTOR *vs) ;

// xfrm, rotate, scale, translate & arb. mat. mult.
// NOTE, these functions work on EITHER ndxd, or un-ndxd vertices.
	void	 ArbMatrixMult(D3DMATRIX *m, BOOL bIndexedVerts) ;
	void	 RotateArb	  (D3DVECTOR o, float n, D3DVECTOR plane, BOOL bIndexedVerts) ;
	void	 RotateX	  (D3DVECTOR o, float n, BOOL bIndexedVerts) ;
	void	 RotateY	  (D3DVECTOR o, float n, BOOL bIndexedVerts) ;
	void	 RotateZ	  (D3DVECTOR o, float n, BOOL bIndexedVerts) ;
	void	 Scale		  (float f, BOOL bIndexedVerts) ;
	void	 Translate	  (float x, float y, float z, BOOL bUnIndexedVerts, BOOL bIndexedVerts, BOOL bAABB, BOOL bBS) ;
	/*void	 MoveTo		  (D3DVECTOR *vNewCenter) ;*/
	
	void	 GetBoundaries(BOOL bIndexedVerts) ;


// bounding sphere.
	HRESULT  CreateBoundingSphere ( D3DLVERTEX* pVertices,
										 DWORD* pdwNumVertices,
										  WORD* pIndices,
										 DWORD* pdwNumIndices,
										 FLOAT  fRadius,
										 DWORD  dwNumRings ) ;

	BOOL	 DetectCollision(
								CRenderObject *ro,
								BOOL bTestAABB
						    ) ;

} ;

#endif // __RenderObject__