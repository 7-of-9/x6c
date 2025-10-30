/*
 *
 * x6
 * CRenderObject.cpp
 *
 * Maintains a linked list of primitives and provides base rendering methods.
 *
 */

#include "stdio.h"
#include "stdlib.h"

#include ".\D3DFrame\D3DApp.h"
#include ".\D3DFrame\D3DUtil.h"
#include ".\D3DFrame\D3DMath.h"

#include "CollisionDetectorA.h"
#include "CRenderObject.h"

#include "tex.h"

//
// TODO:
//
//	define custom FVF format: same as D3DLVERTEX but with vertex normals.
//  this will allow the track (and other RenderObjects) to be colourful AND lit by D3D.
//
//

 
/*
 *
 * Adds a single base X4LT to the RenderObject's double linked-list.
 *
 */
	x4lt *CRenderObject::AddTriangle(D3DVERTEX *pVerts, D3DCOLOR *pColors, D3DCOLOR *pSpecularColors, unsigned ndxTex, BOOL bIncludeInCDNet)
	{
		x4lt *pLast, *pNew ;
		
	//
	// First triangle in the linked list needs special attention:
	//
		if (!m_pPolys)
		{
			m_pPolys = (x4lt*)malloc (sizeof (x4lt)) ;
			if (m_pPolys == NULL)
			{
				Msg("alloc failure1") ;
				return NULL ;
			}
			m_pPolys->pPrevious = NULL ;
			m_pPolys->pNext = NULL ;
			m_pPolys->bColors = m_pPolys->bSpecularColors = FALSE ;
			pNew = m_pPolys ;
		}
	//
	// All others follow the same pattern:
	//
		else
		{
			pLast = GetLastTriangle () ;
			pLast->pNext = (x4lt*)malloc (sizeof (x4lt)) ;
			if (pLast->pNext == NULL)
			{
				Msg("alloc failure2") ;
				return NULL ;
			}
			pNew = (x4lt*)pLast->pNext ;
			pNew->pPrevious = pLast ;
			pNew->pNext = NULL ;
			pNew->bColors = pNew->bSpecularColors = FALSE ;
		}
		
	//
	// pNew is now the target address for the new vertex data:
	//
		for (int i = 0 ; i < 3 ; i ++)
		{
			memcpy ((D3DVERTEX*)&(pNew->Points[i]),
					(D3DVERTEX*)&(pVerts[i]),
					sizeof(D3DVERTEX)) ;
			
			if (pColors)
			{
				pNew->Colors[i] = pColors[i] ;
				pNew->bColors = TRUE ;
			}

			if (pSpecularColors)
			{		
				pNew->SpecularColors[i] = pSpecularColors[i] ;
				pNew->bSpecularColors = TRUE ;
			}
		}
		pNew->ndxTex = ndxTex ;
		pNew->flag = 0 ;
		pNew->bIncludeInCDNet = bIncludeInCDNet ;

		pFastLastTriangle = GetLastTriangle() ;

		m_nPolys ++ ;

		return pNew ;
	}

/*
 *
 * Returns a pointer to the last polygon in the linked-list.
 *
 */
	x4lt *CRenderObject::GetLastTriangle (void)
	{
		x4lt *p ;

		p = m_pPolys ;
		while (p->pNext)
			p = (x4lt*)p->pNext ;
		
		return p ;
	}

/*
 *
 * Returns a pointer to the first triangle in the linked-list.
 *
 */
	x4lt *CRenderObject::GetFirstTriangle (void)
	{
		return m_pPolys ;
	}

/*
 *
 * Initializes the linked-list.
 *
 */
	void CRenderObject::OneTimeInit (void)
	{
		m_pPolys = NULL ;
		m_nPolys = 0 ;
		for (int i = 0 ; i < 8 ; i ++)
		{
			m_ntvRS[i].pVertices = NULL ;
			m_ntvRS[i].pVB = NULL ;
			m_ntvRS[i].pLitVertices = NULL ;
			m_ntvRS[i].pHWVertices = NULL ;
			m_ntvRS[i].pIndices = NULL ;
			m_ntvRS[i].dwNumVertices = 0 ; 
			m_ntvRS[i].dwNumIndices = 0 ; 
			m_ntvRS[i].ndxTex = 0 ;
		}
		m_nRenderStates = 0 ;
		m_dwNumVerticesBS = 0 ;
		
		vXAxis = D3DVECTOR(1,0,0) ;
		vYAxis = D3DVECTOR(0,1,0) ;
		vZAxis = D3DVECTOR(0,0,1) ;
	}

/*
 *
 * Kills the linked-list.
 *
 */
	void CRenderObject::Release(void)
	{
		x4lt *p ;
		x4lt *q ;
		
//MessageBox(NULL, "CRenderObject::Release 1", "", MB_OK) ;
		if (!m_pVerticesBS)
			free(m_pVerticesBS) ;
		
//MessageBox(NULL, "CRenderObject::Release 2", "", MB_OK) ;
		if (!m_pIndicesBS)
			free(m_pIndicesBS) ;

//MessageBox(NULL, "CRenderObject::Release 3", "", MB_OK) ;
		if (!m_pPolys)
			return ;

//MessageBox(NULL, "CRenderObject::Attempting to free base X4LTs", "", MB_OK) ;

		p = GetLastTriangle () ;
		while (p)
		{
			q = (x4lt *)p->pPrevious ;
 			free (p) ;
			p = q ;
		}
		m_pPolys = NULL ;

//MessageBox(NULL, "CRenderObject::Release 5", "", MB_OK) ;

		for (int i = 0 ; i < 8 ; i ++)
		{
			if (m_ntvRS[i].pVertices)
				delete [] m_ntvRS[i].pVertices ;
			if (m_ntvRS[i].pLitVertices)
				delete [] m_ntvRS[i].pLitVertices ;
			if (m_ntvRS[i].pIndices)
				delete [] m_ntvRS[i].pIndices ;
			m_ntvRS[i].pVertices = NULL ;
			m_ntvRS[i].pLitVertices = NULL ;
			m_ntvRS[i].pIndices = NULL ;
			m_ntvRS[i].dwNumVertices = 0 ; 
			m_ntvRS[i].dwNumIndices = 0 ; 
			m_ntvRS[i].ndxTex = 0 ;
		}
		m_nRenderStates = 0 ;

//MessageBox(NULL, "CRenderObject::Release 6", "", MB_OK) ;

	}

/*
 *
 * Returns the number of base triangular X4LT primitives in the linked-list.
 *
 */
	unsigned CRenderObject::GetTriangleCount (void)
	{
		return m_nPolys ;
	}
	
/*
 *
 * Sets up vectors representing the object's bounding sphere.
 *
 * NOTE: these points are maintained by all methods which modify the object's geometry.
 *
 */
#define BS_MAX_VS 2048

	HRESULT CRenderObject::MakeBoundingSphere(void)
	{
	//
	// Define a maximum no. of sphere vertices, and allocate enough memory
	// for unindexed access.
	//
		m_pVerticesBS = (D3DLVERTEX*)malloc(sizeof(D3DLVERTEX) * BS_MAX_VS) ;
		if (!m_pVerticesBS)
			return S_FALSE ;
		
		m_pIndicesBS  = (WORD*)malloc(sizeof(WORD) * BS_MAX_VS * 3) ;
		if (!m_pIndicesBS)
			return S_FALSE ;
	
	//
	// Determine requried radius:
	//
		float radius ;

		if (m_fWidth > m_fHeight && m_fWidth > m_fDepth)
			radius = m_fWidth / 2 ;
		if (m_fHeight > m_fWidth && m_fHeight > m_fDepth)
			radius = m_fHeight / 2 ;
		if (m_fDepth > m_fHeight && m_fDepth > m_fWidth)
			radius = m_fDepth / 2 ;
		
		m_fRadiusBS = radius * 1.0f ;

	//
	// Make local indexed sphere:
	//
		if (CreateBoundingSphere ( m_pVerticesBS,
							      &m_dwNumVerticesBS,
								   m_pIndicesBS,
 								  &m_dwNumIndicesBS,
								  m_fRadiusBS,
								  12) != S_OK)
		  return S_FALSE ;

	//
	// Move from 0,0,0 to vCenter!
	//
		Translate(vCenter.x, vCenter.y, vCenter.z, FALSE, FALSE, FALSE, TRUE) ;
		
		return S_OK ;
	}

/*
 *
 * Returns the object's maximal/minimal points in the x, y and z-planes.
 * Also computes the geometric center of the object.
 *
 * NOTE: these points are maintained by all methods which modify the object's geometry.
 *
 */
	void CRenderObject::GetBoundaries(BOOL bIndexedVerts)
	{
		x4lt *p = GetLastTriangle(); //pFastLastTriangle ;
		D3DVECTOR v1, v2 ;

		//if (!bIndexedVerts)

		{
			v1 = D3DVECTOR (p->Points[0].x, p->Points[0].y, p->Points[0].z) ;
			v2 = D3DVECTOR (p->Points[0].x, p->Points[0].y, p->Points[0].z) ;
			while (p)
			{
				for (int i = 0 ; i < 3 ; i ++)
				{
					if (p->Points[i].x < v1.x) v1.x = p->Points[i].x ;
					if (p->Points[i].y > v1.y) v1.y = p->Points[i].y ;
					if (p->Points[i].z > v1.z) v1.z = p->Points[i].z ;

					if (p->Points[i].x > v2.x) v2.x = p->Points[i].x ;
					if (p->Points[i].y < v2.y) v2.y = p->Points[i].y ;
					if (p->Points[i].z < v2.z) v2.z = p->Points[i].z ;
				}
				p = (x4lt *)p->pPrevious ;
			}
		}
		
		//else
		{
			if (m_nRenderStates > 0)
			{
				if (m_dwFVF == D3DFVF_VERTEX)
				{
					v1 = D3DVECTOR (m_ntvRS[0].pVertices[0].x,
									m_ntvRS[0].pVertices[0].y,
									m_ntvRS[0].pVertices[0].z) ;
					v2 = v1 ;
				}
				if (m_dwFVF == D3DFVF_LVERTEX)
				{
					v1 = D3DVECTOR (m_ntvRS[0].pLitVertices[0].x,
									m_ntvRS[0].pLitVertices[0].y,
									m_ntvRS[0].pLitVertices[0].z) ;
					v2 = v1 ;
				}
				if (m_dwFVF == MYFVF_HWVERTEX)
				{
					v1 = D3DVECTOR (m_ntvRS[0].pHWVertices[0].x,
									m_ntvRS[0].pHWVertices[0].y,
									m_ntvRS[0].pHWVertices[0].z) ;
					v2 = v1 ;
				}
				for (unsigned i = 0 ; i < m_nRenderStates ; i ++)
					for (unsigned v = 0 ; v < m_ntvRS[i].dwNumVertices ; v ++)
					{
						if (m_dwFVF == MYFVF_HWVERTEX)
						{
							if (m_ntvRS[i].pHWVertices[v].x < v1.x) v1.x = m_ntvRS[i].pHWVertices[v].x ;
							if (m_ntvRS[i].pHWVertices[v].y > v1.y) v1.y = m_ntvRS[i].pHWVertices[v].y ;
							if (m_ntvRS[i].pHWVertices[v].z > v1.z) v1.z = m_ntvRS[i].pHWVertices[v].z ;

							if (m_ntvRS[i].pHWVertices[v].x > v2.x) v2.x = m_ntvRS[i].pHWVertices[v].x ;
							if (m_ntvRS[i].pHWVertices[v].y < v2.y) v2.y = m_ntvRS[i].pHWVertices[v].y ;
							if (m_ntvRS[i].pHWVertices[v].z < v2.z) v2.z = m_ntvRS[i].pHWVertices[v].z ;
						}
						if (m_dwFVF == D3DFVF_VERTEX)
						{
							if (m_ntvRS[i].pVertices[v].x < v1.x) v1.x = m_ntvRS[i].pVertices[v].x ;
							if (m_ntvRS[i].pVertices[v].y > v1.y) v1.y = m_ntvRS[i].pVertices[v].y ;
							if (m_ntvRS[i].pVertices[v].z > v1.z) v1.z = m_ntvRS[i].pVertices[v].z ;

							if (m_ntvRS[i].pVertices[v].x > v2.x) v2.x = m_ntvRS[i].pVertices[v].x ;
							if (m_ntvRS[i].pVertices[v].y < v2.y) v2.y = m_ntvRS[i].pVertices[v].y ;
							if (m_ntvRS[i].pVertices[v].z < v2.z) v2.z = m_ntvRS[i].pVertices[v].z ;
						}
						if (m_dwFVF == D3DFVF_LVERTEX)
						{
							if (m_ntvRS[i].pLitVertices[v].x < v1.x) v1.x = m_ntvRS[i].pLitVertices[v].x ;
							if (m_ntvRS[i].pLitVertices[v].y > v1.y) v1.y = m_ntvRS[i].pLitVertices[v].y ;
							if (m_ntvRS[i].pLitVertices[v].z > v1.z) v1.z = m_ntvRS[i].pLitVertices[v].z ;

							if (m_ntvRS[i].pLitVertices[v].x > v2.x) v2.x = m_ntvRS[i].pLitVertices[v].x ;
							if (m_ntvRS[i].pLitVertices[v].y < v2.y) v2.y = m_ntvRS[i].pLitVertices[v].y ;
							if (m_ntvRS[i].pLitVertices[v].z < v2.z) v2.z = m_ntvRS[i].pLitVertices[v].z ;
						}
					}
			}
		}
		
		vBoundaryBoxTL = v1 ;
		vBoundaryBoxBR = v2 ;

		vCenter = vAABBCenter = (vBoundaryBoxTL - vBoundaryBoxBR) / 2 + vBoundaryBoxBR ;
		
		m_fWidth = (float)fabs(vBoundaryBoxBR.x - vBoundaryBoxTL.x) ;
		m_fHeight= (float)fabs(vBoundaryBoxTL.y - vBoundaryBoxBR.y) ;
		m_fDepth = (float)fabs(vBoundaryBoxTL.z - vBoundaryBoxBR.z) ;
	
		if (m_fWidth < m_fHeight && m_fWidth < m_fDepth)
			m_fSmallestDimension = m_fWidth ;

		if (m_fHeight < m_fWidth && m_fHeight < m_fDepth)
			m_fSmallestDimension = m_fHeight ;
		
		if (m_fDepth < m_fHeight && m_fDepth < m_fWidth)
			m_fSmallestDimension = m_fDepth ;
	}

/*
 *
 * Sets up 36 vectors (3*2*6 faces) representing the object's axis-aligend bounding box.
 *
 * NOTE: these points are maintained by all methods which modify the object's geometry.
 *
 */
	void CRenderObject::GetAABB (D3DVECTOR *vs)
	{
		vs [0] = D3DVECTOR (vBoundaryBoxTL.x, vBoundaryBoxTL.y, vBoundaryBoxTL.z) ; 
		vs [1] = D3DVECTOR (vBoundaryBoxBR.x, vBoundaryBoxTL.y, vBoundaryBoxTL.z) ; 
		vs [2] = D3DVECTOR (vBoundaryBoxBR.x, vBoundaryBoxTL.y, vBoundaryBoxBR.z) ; 
		vs [3] = D3DVECTOR (vBoundaryBoxTL.x, vBoundaryBoxTL.y, vBoundaryBoxTL.z) ; 
		vs [4] = D3DVECTOR (vBoundaryBoxBR.x, vBoundaryBoxTL.y, vBoundaryBoxBR.z) ; 
		vs [5] = D3DVECTOR (vBoundaryBoxTL.x, vBoundaryBoxTL.y, vBoundaryBoxBR.z) ; 

		vs [6] = D3DVECTOR (vBoundaryBoxTL.x, vBoundaryBoxBR.y, vBoundaryBoxTL.z) ; 
		vs [7] = D3DVECTOR (vBoundaryBoxBR.x, vBoundaryBoxBR.y, vBoundaryBoxTL.z) ; 
		vs [8] = D3DVECTOR (vBoundaryBoxBR.x, vBoundaryBoxBR.y, vBoundaryBoxBR.z) ; 
		vs [9] = D3DVECTOR (vBoundaryBoxTL.x, vBoundaryBoxBR.y, vBoundaryBoxTL.z) ; 
		vs[10] = D3DVECTOR (vBoundaryBoxBR.x, vBoundaryBoxBR.y, vBoundaryBoxBR.z) ; 
		vs[11] = D3DVECTOR (vBoundaryBoxTL.x, vBoundaryBoxBR.y, vBoundaryBoxBR.z) ; 

		vs[12] = D3DVECTOR (vBoundaryBoxTL.x, vBoundaryBoxTL.y, vBoundaryBoxBR.z) ; 
		vs[13] = D3DVECTOR (vBoundaryBoxBR.x, vBoundaryBoxTL.y, vBoundaryBoxBR.z) ; 
		vs[14] = D3DVECTOR (vBoundaryBoxBR.x, vBoundaryBoxBR.y, vBoundaryBoxBR.z) ; 
		vs[15] = D3DVECTOR (vBoundaryBoxTL.x, vBoundaryBoxTL.y, vBoundaryBoxBR.z) ; 
		vs[16] = D3DVECTOR (vBoundaryBoxBR.x, vBoundaryBoxBR.y, vBoundaryBoxBR.z) ; 
		vs[17] = D3DVECTOR (vBoundaryBoxTL.x, vBoundaryBoxBR.y, vBoundaryBoxBR.z) ; 

		vs[18] = D3DVECTOR (vBoundaryBoxTL.x, vBoundaryBoxTL.y, vBoundaryBoxTL.z) ; 
		vs[19] = D3DVECTOR (vBoundaryBoxBR.x, vBoundaryBoxTL.y, vBoundaryBoxTL.z) ; 
		vs[20] = D3DVECTOR (vBoundaryBoxBR.x, vBoundaryBoxBR.y, vBoundaryBoxTL.z) ; 
		vs[21] = D3DVECTOR (vBoundaryBoxTL.x, vBoundaryBoxTL.y, vBoundaryBoxTL.z) ; 
		vs[22] = D3DVECTOR (vBoundaryBoxBR.x, vBoundaryBoxBR.y, vBoundaryBoxTL.z) ; 
		vs[23] = D3DVECTOR (vBoundaryBoxTL.x, vBoundaryBoxBR.y, vBoundaryBoxTL.z) ; 

		vs[24] = D3DVECTOR (vBoundaryBoxTL.x, vBoundaryBoxTL.y, vBoundaryBoxTL.z) ; 
		vs[25] = D3DVECTOR (vBoundaryBoxTL.x, vBoundaryBoxTL.y, vBoundaryBoxBR.z) ; 
		vs[26] = D3DVECTOR (vBoundaryBoxTL.x, vBoundaryBoxBR.y, vBoundaryBoxBR.z) ; 
		vs[27] = D3DVECTOR (vBoundaryBoxTL.x, vBoundaryBoxTL.y, vBoundaryBoxTL.z) ; 
		vs[28] = D3DVECTOR (vBoundaryBoxTL.x, vBoundaryBoxBR.y, vBoundaryBoxBR.z) ; 
		vs[29] = D3DVECTOR (vBoundaryBoxTL.x, vBoundaryBoxBR.y, vBoundaryBoxTL.z) ; 

		vs[30] = D3DVECTOR (vBoundaryBoxBR.x, vBoundaryBoxTL.y, vBoundaryBoxTL.z) ; 
		vs[31] = D3DVECTOR (vBoundaryBoxBR.x, vBoundaryBoxTL.y, vBoundaryBoxBR.z) ; 
		vs[32] = D3DVECTOR (vBoundaryBoxBR.x, vBoundaryBoxBR.y, vBoundaryBoxBR.z) ; 
		vs[33] = D3DVECTOR (vBoundaryBoxBR.x, vBoundaryBoxTL.y, vBoundaryBoxTL.z) ;
		vs[34] = D3DVECTOR (vBoundaryBoxBR.x, vBoundaryBoxBR.y, vBoundaryBoxBR.z) ;
		vs[35] = D3DVECTOR (vBoundaryBoxBR.x, vBoundaryBoxBR.y, vBoundaryBoxTL.z) ;
	}


/*
 *
 * Scale the object, by the specified amount.
 *
 */
	void CRenderObject::Scale(float f, BOOL bIndexedVerts)
	{
		if (!bIndexedVerts)
		{
			x4lt *p = GetLastTriangle(); //pFastLastTriangle ;
			while (p)
			{
				for (int i = 0 ; i < 3 ; i ++)
				{
					p->Points[i].x *= f ;
					p->Points[i].y *= f ;
					p->Points[i].z *= f ;
				}
				p = (x4lt *)p->pPrevious ;
			}
		}
		else
		{
			for (unsigned i = 0 ; i < m_nRenderStates ; i ++)
				for (unsigned v = 0 ; v < m_ntvRS[i].dwNumVertices ; v ++)
				{
					if (m_dwFVF == MYFVF_HWVERTEX)
					{
						m_ntvRS[i].pHWVertices[v].x *= f ;
						m_ntvRS[i].pHWVertices[v].y *= f ;
						m_ntvRS[i].pHWVertices[v].z *= f ;
					}
					if (m_dwFVF == D3DFVF_VERTEX)
					{
						m_ntvRS[i].pVertices[v].x *= f ;
						m_ntvRS[i].pVertices[v].y *= f ;
						m_ntvRS[i].pVertices[v].z *= f ;
					}
					if (m_dwFVF == D3DFVF_LVERTEX)
					{
						m_ntvRS[i].pLitVertices[v].x *= f ;
						m_ntvRS[i].pLitVertices[v].y *= f ;
						m_ntvRS[i].pLitVertices[v].z *= f ;
					}
				}
		}

		GetBoundaries(bIndexedVerts) ;

		for (unsigned v = 0 ; v < m_dwNumVerticesBS ; v ++)
		{
			m_pVerticesBS[v].x *= f ;
			m_pVerticesBS[v].y *= f ;
			m_pVerticesBS[v].z *= f ;
		}

		m_fWidth  *= f ;
		m_fHeight *= f ;
		m_fDepth  *= f ;
		
		m_fRadiusBS *= f ;
	}

/*
 *
 * Translates the object thru world-space by a specified amount in the x, y and z-planes.
 *
 */
	void CRenderObject::Translate(float x, float y, float z, BOOL bUnIndexedVerts, BOOL bIndexedVerts, BOOL bAABB, BOOL bBS)
	{
		D3DVECTOR v1 ;

		if (bUnIndexedVerts || bIndexedVerts)
			TranslateVector (&vCenter, x, y, z) ;

		if (bUnIndexedVerts)
		{
			x4lt *p = GetLastTriangle(); //pFastLastTriangle ;
			while (p)
			{
				for (int i = 0 ; i < 3 ; i ++)
				{
					p->Points[i].x += x ;
					p->Points[i].y += y ;
					p->Points[i].z += z ;
				}
				p = (x4lt *)p->pPrevious ;
			}
		}

		if (bIndexedVerts)
		{
			for (unsigned i = 0 ; i < m_nRenderStates ; i ++)
				for (unsigned v = 0 ; v < m_ntvRS[i].dwNumVertices ; v ++)
				{
					if (m_dwFVF == MYFVF_HWVERTEX)
					{
						v1.x = m_ntvRS[i].pHWVertices[v].x ;
						v1.y = m_ntvRS[i].pHWVertices[v].y ;
						v1.z = m_ntvRS[i].pHWVertices[v].z ;
						TranslateVector (&v1, x, y, z) ;
						m_ntvRS[i].pHWVertices[v].x = v1.x ;
						m_ntvRS[i].pHWVertices[v].y = v1.y ;
						m_ntvRS[i].pHWVertices[v].z = v1.z ;
					}
					if (m_dwFVF == D3DFVF_VERTEX)
					{
						v1.x = m_ntvRS[i].pVertices[v].x ;
						v1.y = m_ntvRS[i].pVertices[v].y ;
						v1.z = m_ntvRS[i].pVertices[v].z ;
						TranslateVector (&v1, x, y, z) ;
						m_ntvRS[i].pVertices[v].x = v1.x ;
						m_ntvRS[i].pVertices[v].y = v1.y ;
						m_ntvRS[i].pVertices[v].z = v1.z ;
					}
					if (m_dwFVF == D3DFVF_LVERTEX)
					{
						v1.x = m_ntvRS[i].pLitVertices[v].x ;
						v1.y = m_ntvRS[i].pLitVertices[v].y ;
						v1.z = m_ntvRS[i].pLitVertices[v].z ;
						TranslateVector (&v1, x, y, z) ;
						m_ntvRS[i].pLitVertices[v].x = v1.x ;
						m_ntvRS[i].pLitVertices[v].y = v1.y ;
						m_ntvRS[i].pLitVertices[v].z = v1.z ;
					}
				}
		}

		if (bAABB)
		{
			TranslateVector (&vBoundaryBoxTL, x, y, z) ;
			TranslateVector (&vBoundaryBoxBR, x, y, z) ;
			TranslateVector (&vAABBCenter, x, y, z) ;
		}

		if (bBS)
		{
			for (unsigned v = 0 ; v < m_dwNumVerticesBS ; v ++)
			{
				m_pVerticesBS[v].x += x ;
				m_pVerticesBS[v].y += y ;
				m_pVerticesBS[v].z += z ;
			}
		}
	}

/*
 *
 * Rotates object in the z-plane around point o, by n degrees.
 *
 */
	void CRenderObject::RotateZ (D3DVECTOR o, float n, BOOL bIndexedVerts)
	{
		D3DVECTOR o2 = D3DVECTOR(0,0,0) ;
		D3DVECTOR v1 ;
		
		if (!bIndexedVerts)
		{
			x4lt	  *p = GetLastTriangle(); //pFastLastTriangle ;
			while (p)
			{
				for (int i = 0 ; i < 3 ; i ++)
				{
					v1.x = p->Points[i].x ;
					v1.y = p->Points[i].y ;
					v1.z = p->Points[i].z ;
					RotateVectorZ (&v1, n, &o) ;
					p->Points[i].x = v1.x ;
					p->Points[i].y = v1.y ;
					p->Points[i].z = v1.z ;

					v1.x = p->Points[i].nx ;
					v1.y = p->Points[i].ny ;
					v1.z = p->Points[i].nz ;
					RotateVectorZ (&v1, n, &o2) ;
					p->Points[i].nx = v1.x ;
					p->Points[i].ny = v1.y ;
					p->Points[i].nz = v1.z ;
				}
				p = (x4lt *)p->pPrevious ;
			}
		}
		else
		{
			for (unsigned i = 0 ; i < m_nRenderStates ; i ++)
				for (unsigned v = 0 ; v < m_ntvRS[i].dwNumVertices ; v ++)
				{
					if (m_dwFVF == MYFVF_HWVERTEX)
					{
						v1.x = m_ntvRS[i].pHWVertices[v].x ;
						v1.y = m_ntvRS[i].pHWVertices[v].y ;
						v1.z = m_ntvRS[i].pHWVertices[v].z ;
						RotateVectorZ (&v1, n, &o) ;
						m_ntvRS[i].pHWVertices[v].x = v1.x ;
						m_ntvRS[i].pHWVertices[v].y = v1.y ;
						m_ntvRS[i].pHWVertices[v].z = v1.z ;

						v1.x = m_ntvRS[i].pHWVertices[v].nx ;
						v1.y = m_ntvRS[i].pHWVertices[v].ny ;
						v1.z = m_ntvRS[i].pHWVertices[v].nz ;
						RotateVectorZ (&v1, n, &o2) ;
						m_ntvRS[i].pHWVertices[v].nx = v1.x ;
						m_ntvRS[i].pHWVertices[v].ny = v1.y ;
						m_ntvRS[i].pHWVertices[v].nz = v1.z ;
					}
					if (m_dwFVF == D3DFVF_VERTEX)
					{
						v1.x = m_ntvRS[i].pVertices[v].x ;
						v1.y = m_ntvRS[i].pVertices[v].y ;
						v1.z = m_ntvRS[i].pVertices[v].z ;
						RotateVectorZ (&v1, n, &o) ;
						m_ntvRS[i].pVertices[v].x = v1.x ;
						m_ntvRS[i].pVertices[v].y = v1.y ;
						m_ntvRS[i].pVertices[v].z = v1.z ;

						v1.x = m_ntvRS[i].pVertices[v].nx ;
						v1.y = m_ntvRS[i].pVertices[v].ny ;
						v1.z = m_ntvRS[i].pVertices[v].nz ;
						RotateVectorZ (&v1, n, &o2) ;
						m_ntvRS[i].pVertices[v].nx = v1.x ;
						m_ntvRS[i].pVertices[v].ny = v1.y ;
						m_ntvRS[i].pVertices[v].nz = v1.z ;
					}
					if (m_dwFVF == D3DFVF_LVERTEX)
					{
						v1.x = m_ntvRS[i].pLitVertices[v].x ;
						v1.y = m_ntvRS[i].pLitVertices[v].y ;
						v1.z = m_ntvRS[i].pLitVertices[v].z ;
						RotateVectorZ (&v1, n, &o) ;
						m_ntvRS[i].pLitVertices[v].x = v1.x ;
						m_ntvRS[i].pLitVertices[v].y = v1.y ;
						m_ntvRS[i].pLitVertices[v].z = v1.z ;
					}
				}
		}

		GetBoundaries(bIndexedVerts) ;

		RotateVectorZ(&vZAxis, n, &o2) ;
		RotateVectorZ(&vXAxis, n, &o2) ;
		RotateVectorZ(&vYAxis, n, &o2) ;

		// shouldn't need to rotate bounding sphere:
		for (unsigned v = 0 ; v < m_dwNumVerticesBS ; v ++)
		{
			v1.x = m_pVerticesBS[v].x ;
			v1.y = m_pVerticesBS[v].y ;
			v1.z = m_pVerticesBS[v].z ;
			RotateVectorZ (&v1, n, &o) ;
			m_pVerticesBS[v].x = v1.x ; 
			m_pVerticesBS[v].y = v1.y ; 
			m_pVerticesBS[v].z = v1.z ;
		}
	}

/*
 * 
 * Move To
 *
 */
	/*void CRenderObject::MoveTo(D3DVECTOR *vNewCenter)
	{
		float dx = vCenter.x - vNewCenter->x ;
		float dy = vCenter.y - vNewCenter->y ;
		float dz = vCenter.z - vNewCenter->z ;
		Translate(-dx, -dy, -dz, FALSE, TRUE, TRUE, TRUE) ;
	}*/


/*
 *
 * Rotates object in the y-plane around point o, by n degrees.
 *
 */
	void CRenderObject::RotateY(D3DVECTOR o, float n, BOOL bIndexedVerts)
	{
		D3DVECTOR o2 = D3DVECTOR(0,0,0) ;
		D3DVECTOR v1 ;
		x4lt	  *p = GetLastTriangle(); //pFastLastTriangle ;

		if (!bIndexedVerts)
		{
			while (p)
			{
				for (int i = 0 ; i < 3 ; i ++)
				{
					v1.x = p->Points[i].x ;
					v1.y = p->Points[i].y ;
					v1.z = p->Points[i].z ;
					RotateVectorY (&v1, n, &o) ;
					p->Points[i].x = v1.x ;
					p->Points[i].y = v1.y ;
					p->Points[i].z = v1.z ;

					v1.x = p->Points[i].nx ;
					v1.y = p->Points[i].ny ;
					v1.z = p->Points[i].nz ;
					RotateVectorY (&v1, n, &o2) ;
					p->Points[i].nx = v1.x ;
					p->Points[i].ny = v1.y ;
					p->Points[i].nz = v1.z ;
				}
				p = (x4lt *)p->pPrevious ;
			}
		}
		else
		{
			for (unsigned i = 0 ; i < m_nRenderStates ; i ++)
				for (unsigned v = 0 ; v < m_ntvRS[i].dwNumVertices ; v ++)
				{
					if (m_dwFVF == MYFVF_HWVERTEX)
					{
						v1.x = m_ntvRS[i].pHWVertices[v].x ;
						v1.y = m_ntvRS[i].pHWVertices[v].y ;
						v1.z = m_ntvRS[i].pHWVertices[v].z ;
						RotateVectorY (&v1, n, &o) ;
						m_ntvRS[i].pHWVertices[v].x = v1.x ;
						m_ntvRS[i].pHWVertices[v].y = v1.y ;
						m_ntvRS[i].pHWVertices[v].z = v1.z ;

						v1.x = m_ntvRS[i].pHWVertices[v].nx ;
						v1.y = m_ntvRS[i].pHWVertices[v].ny ;
						v1.z = m_ntvRS[i].pHWVertices[v].nz ;
						RotateVectorY (&v1, n, &o2) ;
						m_ntvRS[i].pHWVertices[v].nx = v1.x ;
						m_ntvRS[i].pHWVertices[v].ny = v1.y ;
						m_ntvRS[i].pHWVertices[v].nz = v1.z ;
					}
					if (m_dwFVF == D3DFVF_VERTEX)
					{
						v1.x = m_ntvRS[i].pVertices[v].x ;
						v1.y = m_ntvRS[i].pVertices[v].y ;
						v1.z = m_ntvRS[i].pVertices[v].z ;
						RotateVectorY (&v1, n, &o) ;
						m_ntvRS[i].pVertices[v].x = v1.x ;
						m_ntvRS[i].pVertices[v].y = v1.y ;
						m_ntvRS[i].pVertices[v].z = v1.z ;

						v1.x = m_ntvRS[i].pVertices[v].nx ;
						v1.y = m_ntvRS[i].pVertices[v].ny ;
						v1.z = m_ntvRS[i].pVertices[v].nz ;
						RotateVectorY (&v1, n, &o2) ;
						m_ntvRS[i].pVertices[v].nx = v1.x ;
						m_ntvRS[i].pVertices[v].ny = v1.y ;
						m_ntvRS[i].pVertices[v].nz = v1.z ;
					}
					if (m_dwFVF == D3DFVF_LVERTEX)
					{
						v1.x = m_ntvRS[i].pLitVertices[v].x ;
						v1.y = m_ntvRS[i].pLitVertices[v].y ;
						v1.z = m_ntvRS[i].pLitVertices[v].z ;
						RotateVectorY (&v1, n, &o) ;
						m_ntvRS[i].pLitVertices[v].x = v1.x ;
						m_ntvRS[i].pLitVertices[v].y = v1.y ;
						m_ntvRS[i].pLitVertices[v].z = v1.z ;
					}
				}
		}

		GetBoundaries(bIndexedVerts) ;

		RotateVectorY(&vYAxis, n, &o2) ;
		RotateVectorY(&vXAxis, n, &o2) ;
		RotateVectorY(&vZAxis, n, &o2) ;

		// shouldn't need to rotate bounding sphere:
		for (unsigned v = 0 ; v < m_dwNumVerticesBS ; v ++)
		{
			v1.x = m_pVerticesBS[v].x ;
			v1.y = m_pVerticesBS[v].y ;
			v1.z = m_pVerticesBS[v].z ;
			RotateVectorY (&v1, n, &o) ;
			m_pVerticesBS[v].x = v1.x ; 
			m_pVerticesBS[v].y = v1.y ; 
			m_pVerticesBS[v].z = v1.z ;
		}
	}

/*
 *
 * Rotates object in the x-plane around point o, by n degrees.
 *
 */
	void CRenderObject::RotateX (D3DVECTOR o, float n, BOOL bIndexedVerts)
	{
		D3DVECTOR o2 = D3DVECTOR(0,0,0) ;
		D3DVECTOR v1 ;
		
		if (!bIndexedVerts)
		{
			x4lt	  *p = GetLastTriangle(); //pFastLastTriangle ;
			while (p)
			{
				for (int i = 0 ; i < 3 ; i ++)
				{
					v1.x = p->Points[i].x ;
					v1.y = p->Points[i].y ;
					v1.z = p->Points[i].z ;
					RotateVectorX (&v1, n, &o) ;
					p->Points[i].x = v1.x ;
					p->Points[i].y = v1.y ;
					p->Points[i].z = v1.z ;
					
					v1.x = p->Points[i].nx ;
					v1.y = p->Points[i].ny ;
					v1.z = p->Points[i].nz ;
					RotateVectorX (&v1, n, &o2) ;
					p->Points[i].nx = v1.x ;
					p->Points[i].ny = v1.y ;
					p->Points[i].nz = v1.z ;
				}
				p = (x4lt *)p->pPrevious ;
			}
		}
		else
		{
			for (unsigned i = 0 ; i < m_nRenderStates ; i ++)
				for (unsigned v = 0 ; v < m_ntvRS[i].dwNumVertices ; v ++)
				{
					if (m_dwFVF == MYFVF_HWVERTEX)
					{
						v1.x = m_ntvRS[i].pHWVertices[v].x ;
						v1.y = m_ntvRS[i].pHWVertices[v].y ;
						v1.z = m_ntvRS[i].pHWVertices[v].z ;
						RotateVectorX (&v1, n, &o) ;
						m_ntvRS[i].pHWVertices[v].x = v1.x ;
						m_ntvRS[i].pHWVertices[v].y = v1.y ;
						m_ntvRS[i].pHWVertices[v].z = v1.z ;

						v1.x = m_ntvRS[i].pHWVertices[v].nx ;
						v1.y = m_ntvRS[i].pHWVertices[v].ny ;
						v1.z = m_ntvRS[i].pHWVertices[v].nz ;
						RotateVectorX (&v1, n, &o2) ;
						m_ntvRS[i].pHWVertices[v].nx = v1.x ;
						m_ntvRS[i].pHWVertices[v].ny = v1.y ;
						m_ntvRS[i].pHWVertices[v].nz = v1.z ;
					}
					if (m_dwFVF == D3DFVF_VERTEX)
					{
						v1.x = m_ntvRS[i].pVertices[v].x ;
						v1.y = m_ntvRS[i].pVertices[v].y ;
						v1.z = m_ntvRS[i].pVertices[v].z ;
						RotateVectorX (&v1, n, &o) ;
						m_ntvRS[i].pVertices[v].x = v1.x ;
						m_ntvRS[i].pVertices[v].y = v1.y ;
						m_ntvRS[i].pVertices[v].z = v1.z ;

						v1.x = m_ntvRS[i].pVertices[v].nx ;
						v1.y = m_ntvRS[i].pVertices[v].ny ;
						v1.z = m_ntvRS[i].pVertices[v].nz ;
						RotateVectorX (&v1, n, &o2) ;
						m_ntvRS[i].pVertices[v].nx = v1.x ;
						m_ntvRS[i].pVertices[v].ny = v1.y ;
						m_ntvRS[i].pVertices[v].nz = v1.z ;
					}
					if (m_dwFVF == D3DFVF_LVERTEX)
					{
						v1.x = m_ntvRS[i].pLitVertices[v].x ;
						v1.y = m_ntvRS[i].pLitVertices[v].y ;
						v1.z = m_ntvRS[i].pLitVertices[v].z ;
						RotateVectorX (&v1, n, &o) ;
						m_ntvRS[i].pLitVertices[v].x = v1.x ;
						m_ntvRS[i].pLitVertices[v].y = v1.y ;
						m_ntvRS[i].pLitVertices[v].z = v1.z ;
					}
				}
		}

		GetBoundaries(bIndexedVerts) ;

		RotateVectorX(&vXAxis, n, &o2) ;
		RotateVectorX(&vYAxis, n, &o2) ;
		RotateVectorX(&vZAxis, n, &o2) ;

		// shouldn't need to rotate bounding sphere: WTF
		for (unsigned v = 0 ; v < m_dwNumVerticesBS ; v ++)
		{
			v1.x = m_pVerticesBS[v].x ;
			v1.y = m_pVerticesBS[v].y ;
			v1.z = m_pVerticesBS[v].z ;
			RotateVectorX (&v1, n, &o) ;
			m_pVerticesBS[v].x = v1.x ; 
			m_pVerticesBS[v].y = v1.y ; 
			m_pVerticesBS[v].z = v1.z ; 
		}
	}

/*
 *
 * Rotates object in an arbitrary plane around point o, by n degrees.
 *
 */
	void CRenderObject::RotateArb(D3DVECTOR o, float n, D3DVECTOR plane, BOOL bIndexedVerts)
	{
		D3DVECTOR o2 = D3DVECTOR(0,0,0) ;
		D3DVECTOR v1 ;
		
		if (!bIndexedVerts)
		{
			x4lt	  *p = GetLastTriangle(); //pFastLastTriangle ;
			while (p)
			{
				for (int i = 0 ; i < 3 ; i ++)
				{
					v1.x = p->Points[i].x ;
					v1.y = p->Points[i].y ;
					v1.z = p->Points[i].z ;
					RotateVectorArb (&v1, n, &o, &plane) ;
					p->Points[i].x = v1.x ;
					p->Points[i].y = v1.y ;
					p->Points[i].z = v1.z ;
					
					v1.x = p->Points[i].nx ;
					v1.y = p->Points[i].ny ;
					v1.z = p->Points[i].nz ;
					RotateVectorArb (&v1, n, &o2, &plane) ;
					p->Points[i].nx = v1.x ;
					p->Points[i].ny = v1.y ;
					p->Points[i].nz = v1.z ;
				}
				p = (x4lt *)p->pPrevious ;
			}
		}
		else
		{
			for (unsigned i = 0 ; i < m_nRenderStates ; i ++)
				for (unsigned v = 0 ; v < m_ntvRS[i].dwNumVertices ; v ++)
				{
					if (m_dwFVF == MYFVF_HWVERTEX)
					{
						v1.x = m_ntvRS[i].pHWVertices[v].x ;
						v1.y = m_ntvRS[i].pHWVertices[v].y ;
						v1.z = m_ntvRS[i].pHWVertices[v].z ;
						RotateVectorArb (&v1, n, &o, &plane) ;
						m_ntvRS[i].pHWVertices[v].x = v1.x ;
						m_ntvRS[i].pHWVertices[v].y = v1.y ;
						m_ntvRS[i].pHWVertices[v].z = v1.z ;

						v1.x = m_ntvRS[i].pHWVertices[v].nx ;
						v1.y = m_ntvRS[i].pHWVertices[v].ny ;
						v1.z = m_ntvRS[i].pHWVertices[v].nz ;
						RotateVectorArb (&v1, n, &o2, &plane) ;
						m_ntvRS[i].pHWVertices[v].nx = v1.x ;
						m_ntvRS[i].pHWVertices[v].ny = v1.y ;
						m_ntvRS[i].pHWVertices[v].nz = v1.z ;
					}
					if (m_dwFVF == D3DFVF_VERTEX)
					{
						v1.x = m_ntvRS[i].pVertices[v].x ;
						v1.y = m_ntvRS[i].pVertices[v].y ;
						v1.z = m_ntvRS[i].pVertices[v].z ;
						RotateVectorArb (&v1, n, &o, &plane) ;
						m_ntvRS[i].pVertices[v].x = v1.x ;
						m_ntvRS[i].pVertices[v].y = v1.y ;
						m_ntvRS[i].pVertices[v].z = v1.z ;

						v1.x = m_ntvRS[i].pVertices[v].nx ;
						v1.y = m_ntvRS[i].pVertices[v].ny ;
						v1.z = m_ntvRS[i].pVertices[v].nz ;
						RotateVectorArb (&v1, n, &o2, &plane) ;
						m_ntvRS[i].pVertices[v].nx = v1.x ;
						m_ntvRS[i].pVertices[v].ny = v1.y ;
						m_ntvRS[i].pVertices[v].nz = v1.z ;
					}
					if (m_dwFVF == D3DFVF_LVERTEX)
					{
						v1.x = m_ntvRS[i].pLitVertices[v].x ;
						v1.y = m_ntvRS[i].pLitVertices[v].y ;
						v1.z = m_ntvRS[i].pLitVertices[v].z ;
						RotateVectorArb (&v1, n, &o, &plane) ;
						m_ntvRS[i].pLitVertices[v].x = v1.x ;
						m_ntvRS[i].pLitVertices[v].y = v1.y ;
						m_ntvRS[i].pLitVertices[v].z = v1.z ;
					}
				}
		}

		GetBoundaries(bIndexedVerts) ;

		RotateVectorArb(&vXAxis, n, &o2, &plane) ;
		RotateVectorArb(&vYAxis, n, &o2, &plane) ;
		RotateVectorArb(&vZAxis, n, &o2, &plane) ;

		// shouldn't have to do this.
		for (unsigned v = 0 ; v < m_dwNumVerticesBS ; v ++)
		{
			v1.x = m_pVerticesBS[v].x ;
			v1.y = m_pVerticesBS[v].y ;
			v1.z = m_pVerticesBS[v].z ;
			RotateVectorArb (&v1, n, &o, &plane) ;
			m_pVerticesBS[v].x = v1.x ; 
			m_pVerticesBS[v].y = v1.y ; 
			m_pVerticesBS[v].z = v1.z ; 
		}
	}


/*
 *
 * Applies an arbitrary matrix multiplication to all verts.
 *
 */
	void CRenderObject::ArbMatrixMult(D3DMATRIX *m, BOOL bIndexedVerts)
	{
		D3DVECTOR v1 ;
		x4lt *p = pFastLastTriangle ;

		Msg("CRenderObject::ArbMatrixMult() - TBI!!!") ;

		if (!bIndexedVerts)
			Msg("CRenderObject::ArbMatrixMult() - something asked for un-indexed operation. Can't do it!!!") ;

		for (unsigned i = 0 ; i < m_nRenderStates ; i ++)
			for (unsigned v = 0 ; v < m_ntvRS[i].dwNumVertices ; v ++)
			{
				if (m_dwFVF == MYFVF_HWVERTEX)
				{
					v1.x = m_ntvRS[i].pVertices[v].x ;
					v1.y = m_ntvRS[i].pVertices[v].y ;
					v1.z = m_ntvRS[i].pVertices[v].z ;
					MultVectorArb(&v1, m) ;
					m_ntvRS[i].pVertices[v].x = v1.x ;
					m_ntvRS[i].pVertices[v].y = v1.y ;
					m_ntvRS[i].pVertices[v].z = v1.z ;

					// should this be?
					/*v1.x = m_ntvRS[i].pHWVertices[v].nx ;
					v1.y = m_ntvRS[i].pHWVertices[v].ny ;
					v1.z = m_ntvRS[i].pHWVertices[v].nz ;
					MultVectorArb(&v1, m) ;
					m_ntvRS[i].pHWVertices[v].nx = v1.x ;
					m_ntvRS[i].pHWVertices[v].ny = v1.y ;
					m_ntvRS[i].pHWVertices[v].nz = v1.z ;*/
				}
				if (m_dwFVF == D3DFVF_VERTEX)
				{
					v1.x = m_ntvRS[i].pVertices[v].x ;
					v1.y = m_ntvRS[i].pVertices[v].y ;
					v1.z = m_ntvRS[i].pVertices[v].z ;
					MultVectorArb(&v1, m) ;
					m_ntvRS[i].pVertices[v].x = v1.x ;
					m_ntvRS[i].pVertices[v].y = v1.y ;
					m_ntvRS[i].pVertices[v].z = v1.z ;

					// should this be?
					/*v1.x = m_ntvRS[i].pVertices[v].nx ;
					v1.y = m_ntvRS[i].pVertices[v].ny ;
					v1.z = m_ntvRS[i].pVertices[v].nz ;
					MultVectorArb(&v1, m) ;
					m_ntvRS[i].pVertices[v].nx = v1.x ;
					m_ntvRS[i].pVertices[v].ny = v1.y ;
					m_ntvRS[i].pVertices[v].nz = v1.z ;*/
				}
				if (m_dwFVF == D3DFVF_LVERTEX)
				{
					v1.x = m_ntvRS[i].pLitVertices[v].x ;
					v1.y = m_ntvRS[i].pLitVertices[v].y ;
					v1.z = m_ntvRS[i].pLitVertices[v].z ;
					MultVectorArb(&v1, m) ;
					m_ntvRS[i].pLitVertices[v].x = v1.x ;
					m_ntvRS[i].pLitVertices[v].y = v1.y ;
					m_ntvRS[i].pLitVertices[v].z = v1.z ;
				}
			}

		GetBoundaries(bIndexedVerts) ;
		
		// the calling code must maintin the RenderObject's vXY and ZAxis members...
	}

/*
 *
 * Averages the normal vectors of common vertices.
 *
 * NOTE: VERY inefficient. Doesn't seem to effect GFX.
 *
 */
	void CRenderObject::AverageNormals(void)
	{
		x4lt *p = (x4lt*)GetFirstTriangle() ;
		while (p)
		{
			for (int v = 0 ; v < 3 ; v ++)
			{
			//
			// Find all vertices common with this one (max. 4)
			//
				int nCommonVerts = 0 ;
				D3DVECTOR vCommonNormals[4] ;
				x4lt *q = (x4lt*)GetFirstTriangle() ;

				while (q)
				{
					for (int v2 = 0 ; v2 < 3 ; v2 ++)
					{
						if (q->Points[v2].x == p->Points[v].x &&
							q->Points[v2].y == p->Points[v].y &&
							q->Points[v2].z == p->Points[v].z)
						{
							vCommonNormals[nCommonVerts].x = q->Points[0].nx ;
							vCommonNormals[nCommonVerts].y = q->Points[0].ny ;
							vCommonNormals[nCommonVerts].z = q->Points[0].nz ;

							nCommonVerts ++ ;
							if (nCommonVerts == 4)
								break ;
						}
					}

					if (nCommonVerts == 4)
						q = NULL ;
					else
						q = (x4lt*)q->pNext ;
				}

			//
			// Average common vertices' normal vectors:
			//
				D3DVECTOR vAverageNormal = D3DVECTOR(0, 0, 0) ;
				
				for (int i = 0 ; i < nCommonVerts ; i ++)
				{
					vAverageNormal.x += vCommonNormals[i].x ;
					vAverageNormal.y += vCommonNormals[i].y ;
					vAverageNormal.z += vCommonNormals[i].z ;
				}

				vAverageNormal.x /= (float)nCommonVerts ;
				vAverageNormal.y /= (float)nCommonVerts ;
				vAverageNormal.z /= (float)nCommonVerts ;

			//
			// Write average values back to memory:
			//
				p->Points[v].nx = vAverageNormal.x ;
				p->Points[v].ny = vAverageNormal.y ;
				p->Points[v].nz = vAverageNormal.z ;
				q = (x4lt*)GetFirstTriangle() ;
				while (q)
				{
					for (int v2 = 0 ; v2 < 3 ; v2 ++)
					{
						if (q->Points[v2].x == p->Points[v].x &&
							q->Points[v2].y == p->Points[v].y &&
							q->Points[v2].z == p->Points[v].z)
						{
							q->Points[v2].nx = vAverageNormal.x ;
							q->Points[v2].ny = vAverageNormal.y ;
							q->Points[v2].nz = vAverageNormal.z ;
						}
					}
					q = (x4lt*)q->pNext ;
				}
			}

			p = (x4lt*)p->pNext ;
		}
	}
	
/*
 *
 * Creates a list of distinct vertices and the indices for drawing w/ D3DPT_TRIANGLELIST.
 *
 */
	HRESULT CRenderObject::IndexToList(void)
	{
		unsigned	 i, j ;
		x4lt		*pTri ;
		BOOL		 bVertIsAlreadyThere ;

		pFastLastTriangle = GetLastTriangle() ;
		
		GetDistinctRenderStates() ;

	//
	// For each distinct render state, go get all the verts, & index them.
	//
		for (unsigned nRS = 0 ; nRS < m_nRenderStates ; nRS ++)
		{
			m_ntvRS[nRS].bStrip = FALSE ;
			m_ntvRS[nRS].bList  = TRUE  ; 

		//
		// This will alloc. **WAY** too much memory for p[Lit]Vertices, but WTF!
		//
			if (m_dwFVF == D3DFVF_VERTEX)
				m_ntvRS[nRS].pVertices = new D3DVERTEX [GetTriangleCount() * 3] ;
			if (m_dwFVF == D3DFVF_LVERTEX)
				m_ntvRS[nRS].pLitVertices = new D3DLVERTEX [GetTriangleCount() * 3] ;
			if (m_dwFVF == MYFVF_HWVERTEX)
				m_ntvRS[nRS].pHWVertices = new MYHWVERTEX [GetTriangleCount() * 3] ;
			m_ntvRS[nRS].pIndices = new WORD [GetTriangleCount() * 3] ;
		
		//
		// Get distinct vertices, and put into pVertices:
		//
			pTri = GetFirstTriangle() ;
			while (pTri)
			{
				if (pTri->ndxTex != m_ntvRS[nRS].ndxTex)
				{
					pTri = (x4lt*)pTri->pNext ;
					continue ;
				}

				for (i = 0 ; i < 3 ; i ++)
				{
				//
				// Do we already have this vertex?
				//
					bVertIsAlreadyThere = FALSE ;
					for (j = 0 ; j < m_ntvRS[nRS].dwNumVertices ; j ++)
						if (CompareIndexedVertex(j, pTri, i, nRS))
						{
							bVertIsAlreadyThere = TRUE ;
							break ;
						}

				//
				// If not, insert it into pVertices:
				//
					if (bVertIsAlreadyThere == FALSE)
					{
						AddIndexedVertex (m_ntvRS[nRS].dwNumVertices, pTri, i, nRS) ;
						m_ntvRS[nRS].dwNumVertices ++ ;
					}
				}
				pTri = (x4lt*)pTri->pNext ;
			}
			
		//
		// Now we've got all the distinct vertices, go through each triangle's verts.
		// and determine which index to use.
		//
			pTri = GetFirstTriangle() ;
			while (pTri)
			{
				if (pTri->ndxTex != m_ntvRS[nRS].ndxTex)
				{
					pTri = (x4lt*)pTri->pNext ;
					continue ;
				}
				for (i = 0 ; i < 3 ; i ++)
					for (j = 0 ; j < m_ntvRS[nRS].dwNumVertices ; j ++)
						if (CompareIndexedVertex(j, pTri, i, nRS))
							m_ntvRS[nRS].pIndices [m_ntvRS[nRS].dwNumIndices ++] = j ;

				pTri = (x4lt*)pTri->pNext ;
			}
		}

		return S_OK ;
	}

/*
 *
 * Makes a list of distinct vertices and indices for drawing w/ D3DPT_TRIANGLESTRIP.
 *
 * BROKEN
 *
 */
#if 0
	HRESULT CRenderObject::IndexToStrip(void)
	{
		unsigned i ;
		x4lt	*pTri, *pPrev, *pNew ;
		int		 vNew ;

		GetDistinctRenderStates() ;

	//
	// For each distinct render state, go get all the verts, & index them.
	//
		for (unsigned nRS = 0 ; nRS < m_nRenderStates ; nRS ++)
		{
			unsigned nTrisAccountedFor = 0 ;

			m_ntvRS[nRS].bStrip = TRUE  ;
			m_ntvRS[nRS].bList  = FALSE ; 

		//
		// This will alloc. **WAY** too much memory for p[Lit]Vertices, but WTF!
		//
			if (m_dwFVF == D3DFVF_VERTEX)
				m_ntvRS[nRS].pVertices = new D3DVERTEX [GetTriangleCount() * 3] ;
			if (m_dwFVF == D3DFVF_LVERTEX)
				m_ntvRS[nRS].pLitVertices = new D3DLVERTEX [GetTriangleCount() * 3] ;
			if (m_dwFVF == MYFVF_HWVERTEX)
				m_ntvRS[nRS].pHWVertices = new MYHWVERTEX [GetTriangleCount() * 3] ;
			m_ntvRS[nRS].pIndices = new WORD [GetTriangleCount() * 3] ;

		//
		// Drop in the first triangle:
		//
			pTri = GetFirstTriangle() ;
			//while (pTri->ndxTex != m_ntvRS[nRS].ndxTex && pTri)
			//	pTri = (x4lt*)pTri->pNext ;
			pPrev = pTri ;
			for (i = 0 ; i < 3 ; i ++)
				AddIndexedVertex(m_ntvRS[nRS].dwNumVertices ++, pTri, i, nRS) ;
			nTrisAccountedFor ++ ;
		
		//
		// Find a triangle that shares two of the previous triangle's vertices:
		//
			//wsprintf(sz, "rs#%d: %d(%d) tris. total", nRS, m_ntvRS[nRS].nPolys, GetTriangleCount()) ;
			//MessageBox(NULL, sz, "", MB_OK) ;


			while (nTrisAccountedFor < m_ntvRS[nRS].nPolys)
			{
				//while (pTri->ndxTex != m_ntvRS[nRS].ndxTex && pTri)
				//	pTri = (x4lt*)pTri->pNext ;

				BOOL bFound = FALSE ;
				int tri = 0 ;
				
				/*pTri = GetFirstTriangle() ;
				sprintf(sz, "All Geom:\n\n") ;
				while (pTri)
				{
					sprintf(sz, "%s#%d: %0.2f,%0.2f,%0.2f\t%0.2f,%0.2f,%0.2f\t%0.2f,%0.2f,%0.2f\n",
							sz,
							tri,
							pTri->Points[0].x,
							pTri->Points[0].y,
							pTri->Points[0].z,
							pTri->Points[1].x,
							pTri->Points[1].y,
							pTri->Points[1].z,
							pTri->Points[2].x,
							pTri->Points[2].y,
							pTri->Points[2].z) ;
					tri ++ ;
					pTri=(x4lt*)pTri->pNext;
				}
				MessageBox(NULL, sz, "", MB_OK) ;*/

				tri = 0 ;
				pTri = GetFirstTriangle() ;
				while (pTri)
				{
					//if (pTri->ndxTex != m_ntvRS[nRS].ndxTex)
					//{
					//	pTri = (x4lt*)pTri->pNext ;
					//	continue ;
					//}

					int nCommonVertices = 0 ;
					for (i = 0 ; i < 3 ; i ++)
 						if (CompareIndexedVertex2(m_ntvRS[nRS].dwNumVertices-1, pTri, i, nRS)
						 || CompareIndexedVertex2(m_ntvRS[nRS].dwNumVertices-2, pTri, i, nRS)
						 || CompareIndexedVertex2(m_ntvRS[nRS].dwNumVertices-3, pTri, i, nRS))
						{
							nCommonVertices ++ ;
						}
					
					/*sprintf(sz, "last three added vertices are:\n%0.1f,%0.1f,%0.1f\n%0.1f,%0.1f,%0.1f\n%0.1f,%0.1f,%0.1f\n\nTri#%d was found to have %d vert(s) in common:\n%0.1f,%0.1f,%0.1f\n%0.1f,%0.1f,%0.1f\n%0.1f,%0.1f,%0.1f\n",
								m_ntvRS[nRS].pVertices[m_ntvRS[nRS].dwNumVertices-1].x,
								m_ntvRS[nRS].pVertices[m_ntvRS[nRS].dwNumVertices-1].y,
								m_ntvRS[nRS].pVertices[m_ntvRS[nRS].dwNumVertices-1].z,
								m_ntvRS[nRS].pVertices[m_ntvRS[nRS].dwNumVertices-2].x,
								m_ntvRS[nRS].pVertices[m_ntvRS[nRS].dwNumVertices-2].y,
								m_ntvRS[nRS].pVertices[m_ntvRS[nRS].dwNumVertices-2].z,
								m_ntvRS[nRS].pVertices[m_ntvRS[nRS].dwNumVertices-3].x,
								m_ntvRS[nRS].pVertices[m_ntvRS[nRS].dwNumVertices-3].y,
								m_ntvRS[nRS].pVertices[m_ntvRS[nRS].dwNumVertices-3].z,
								tri, nCommonVertices,
								pTri->Points[0].x, pTri->Points[0].y, pTri->Points[0].z,
								pTri->Points[1].x, pTri->Points[1].y, pTri->Points[1].z,
								pTri->Points[2].x, pTri->Points[2].y, pTri->Points[2].z) ;
					MessageBox(NULL, sz, "", MB_OK);*/
					
					if (nCommonVertices == 2)
					{
						pNew = pTri ;
						bFound = TRUE ;
						vNew = -1 ;
						for (i = 0 ; i < 3 ; i ++)
						{
							if (!CompareIndexedVertex2(m_ntvRS[nRS].dwNumVertices-1, pTri, i, nRS) &&
								!CompareIndexedVertex2(m_ntvRS[nRS].dwNumVertices-2, pTri, i, nRS) &&
								!CompareIndexedVertex2(m_ntvRS[nRS].dwNumVertices-3, pTri, i, nRS))
							{
								vNew = i ;
								for (unsigned j = 0 ; j < m_ntvRS[nRS].dwNumVertices ; j ++)
									if (CompareIndexedVertex2(j, pTri, vNew, nRS))
									{
										//MessageBox(NULL, "rejected a vert. coz it was already in", "", MB_OK) ;
										bFound = FALSE ;
									}
							}
						}
						if (bFound)
						{
							//sprintf(sz, "F2: %d", tri) ;
							//MessageBox(NULL, sz, "", MB_OK) ;
							break ;
						}
					}

					pTri = (x4lt*)pTri->pNext ;
					tri ++ ;
				}
				
				if (!bFound)
					Msg("hmm(1)...") ;
				if (vNew == -1)
					Msg("hmm(2)...") ;

				AddIndexedVertex(m_ntvRS[nRS].dwNumVertices ++, pNew, vNew, nRS) ;
				nTrisAccountedFor ++ ;
				
				//wsprintf(sz, "added a vertex (tris accounted 4=%d)", nTrisAccountedFor); 
				//MessageBox(NULL, sz, "", MB_OK) ;
			}

			/*wsprintf(sz, "rs#%d: %d tris. accounted for.", nRS, nTrisAccountedFor) ;
			MessageBox(NULL, sz, "", MB_OK) ;

			wsprintf(sz, "Verts:\n") ;
			for (i = 0 ; i < m_ntvRS[nRS].dwNumVertices ; i ++)
				sprintf(sz, "%s %0.2f,%0.2f,%0.2f\n", sz,
								(float)m_ntvRS[nRS].pVertices[i].x,
								(float)m_ntvRS[nRS].pVertices[i].y) ;
			MessageBox(NULL, sz, "", MB_OK) ;*/

		//
		// Now we've got all the distinct vertices, go through each triangle's verts.
		// and determine which index to use.
		//
/*			pTri = GetFirstTriangle() ;
			while (pTri)
			{
				if (pTri->ndxTex != m_ntvRS[nRS].ndxTex)
				{
					pTri = (x4lt*)pTri->pNext ;
					continue ;
				}
				for (i = 0 ; i < 3 ; i ++)
					for (j = 0 ; j < m_ntvRS[nRS].dwNumVertices ; j ++)
						if (CompareIndexedVertex(j, pTri, i, nRS))
							m_ntvRS[nRS].pIndices [m_ntvRS[nRS].dwNumIndices ++] = j ;

				pTri = (x4lt*)pTri->pNext ;
			}*/
			for (i = 0 ; i < nTrisAccountedFor - 1 + 3 ; i ++)
				m_ntvRS[nRS].pIndices [m_ntvRS[nRS].dwNumIndices ++] = i ;
		}

		return S_OK ;
	}
#endif
/*
 *
 * IndexTo... helper functions.
 *
 */
	void CRenderObject::GetDistinctRenderStates(void)
	{
		x4lt	*pTri ;
		BOOL     bTexIsAlreadyThere ;
		unsigned ndxDistinctTex[8] ;
		unsigned nDistinctTex = 0 ;

		pTri = GetFirstTriangle() ;
		while (pTri)
		{
			bTexIsAlreadyThere = FALSE ;
			for (unsigned i = 0 ; i < nDistinctTex ; i ++)
				if (pTri->ndxTex == ndxDistinctTex[i])
				{
					bTexIsAlreadyThere = TRUE ;
					m_ntvRS[i].nPolys ++ ;
					break ;
				}

			if (bTexIsAlreadyThere == FALSE)
			{
				m_ntvRS[nDistinctTex].nPolys = 1 ;
				m_ntvRS[nDistinctTex].ndxTex = pTri->ndxTex ;
				ndxDistinctTex[nDistinctTex ++] = pTri->ndxTex ;
			}

			pTri = (x4lt*)pTri->pNext ;
		}
		m_nRenderStates = nDistinctTex ;
	}
	BOOL CRenderObject::CompareIndexedVertex(unsigned ndx, x4lt *tri, int v, int nRS)
	{
		if (m_dwFVF == D3DFVF_VERTEX)
		{
			if (m_ntvRS[nRS].pVertices[ndx].x == tri->Points[v].x &&
				m_ntvRS[nRS].pVertices[ndx].y == tri->Points[v].y &&
				m_ntvRS[nRS].pVertices[ndx].z == tri->Points[v].z &&
				m_ntvRS[nRS].pVertices[ndx].tu == tri->Points[v].tu &&
				m_ntvRS[nRS].pVertices[ndx].tv == tri->Points[v].tv)
				return TRUE ;
		}
		if (m_dwFVF == MYFVF_HWVERTEX)
		{
			if (m_ntvRS[nRS].pHWVertices[ndx].x == tri->Points[v].x &&
				m_ntvRS[nRS].pHWVertices[ndx].y == tri->Points[v].y &&
				m_ntvRS[nRS].pHWVertices[ndx].z == tri->Points[v].z &&
				m_ntvRS[nRS].pHWVertices[ndx].tu == tri->Points[v].tu &&
				m_ntvRS[nRS].pHWVertices[ndx].tv == tri->Points[v].tv &&
				m_ntvRS[nRS].pHWVertices[ndx].color == tri->Colors[v])
				return TRUE ;
		}
		if (m_dwFVF == D3DFVF_LVERTEX)
		{
			if (m_ntvRS[nRS].pLitVertices[ndx].x == tri->Points[v].x &&
				m_ntvRS[nRS].pLitVertices[ndx].y == tri->Points[v].y &&
				m_ntvRS[nRS].pLitVertices[ndx].z == tri->Points[v].z &&
				m_ntvRS[nRS].pLitVertices[ndx].z == tri->Points[v].z &&
				m_ntvRS[nRS].pLitVertices[ndx].tu == tri->Points[v].tu &&
				m_ntvRS[nRS].pLitVertices[ndx].tv == tri->Points[v].tv &&
				m_ntvRS[nRS].pLitVertices[ndx].color == tri->Colors[v] &&
				m_ntvRS[nRS].pLitVertices[ndx].specular == tri->SpecularColors[v])
				return TRUE ;
		}
		return FALSE ;
	}
	/*BOOL CRenderObject::CompareIndexedVertex2(unsigned ndx, x4lt *tri, int v, int nRS)
	{
		if (m_dwFVF == D3DFVF_VERTEX)
		{
			if (m_ntvRS[nRS].pVertices[ndx].x == tri->Points[v].x &&
				m_ntvRS[nRS].pVertices[ndx].y == tri->Points[v].y &&
				m_ntvRS[nRS].pVertices[ndx].z == tri->Points[v].z)
				return TRUE ;
		}
		if (m_dwFVF == D3DFVF_LVERTEX)
		{
			if (m_ntvRS[nRS].pLitVertices[ndx].x == tri->Points[v].x &&
				m_ntvRS[nRS].pLitVertices[ndx].y == tri->Points[v].y &&
				m_ntvRS[nRS].pLitVertices[ndx].z == tri->Points[v].z)
				return TRUE ;
		}
		return FALSE ;
	}*/
	void CRenderObject::AddIndexedVertex(unsigned ndx, x4lt *tri, int v, int nRS)
	{
		if (m_dwFVF == D3DFVF_VERTEX)
			memcpy ((D3DVERTEX*)&(m_ntvRS[nRS].pVertices[ndx]),
					(D3DVERTEX*)&tri->Points[v],
					sizeof(D3DVERTEX)) ;
		if (m_dwFVF == D3DFVF_LVERTEX)
		{
			D3DLVERTEX *lv = &(m_ntvRS[nRS].pLitVertices[ndx]) ;
			lv->color = tri->Colors[v] ;
			lv->specular = tri->SpecularColors[v] ;
			lv->tu = tri->Points[v].tu ;
			lv->tv = tri->Points[v].tv ;
			lv->x = tri->Points[v].x ;
			lv->y = tri->Points[v].y ;
			lv->z = tri->Points[v].z ;
		}
		if (m_dwFVF == MYFVF_HWVERTEX)
		{
			MYHWVERTEX *lv = &(m_ntvRS[nRS].pHWVertices[ndx]) ;
			lv->color = tri->Colors[v] ;
			lv->tu = tri->Points[v].tu ;
			lv->tv = tri->Points[v].tv ;
			lv->x = tri->Points[v].x ;
			lv->y = tri->Points[v].y ;
			lv->z = tri->Points[v].z ;
			lv->nx = tri->Points[v].nx ;
			lv->ny = tri->Points[v].ny ;
			lv->nz = tri->Points[v].nz ;
		}
	}

/*
 *
 * Makes a nice vertex buffer for the indexed primitives.
 *
 */
	HRESULT CRenderObject::MakeVB(LPDIRECT3D7 pD3D, LPDIRECT3DDEVICE7 pDev)
	{
#ifdef DEBUG_EXCLUDE_VBS
		return S_FALSE ;
#endif
		for (unsigned nRS = 0 ; nRS < m_nRenderStates ; nRS ++)
		{
			//
			// Make VB:
			// 
			if (1)
			{
				D3DVERTEXBUFFERDESC vbdesc;
				ZeroMemory(&vbdesc, sizeof(D3DVERTEXBUFFERDESC)) ;
				vbdesc.dwSize = sizeof(D3DVERTEXBUFFERDESC) ;

				// !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
				// NOTE:
				// NOTE: D3DVBCAPS_SYSTEMMEMORY is for TESTING ONLY!!!!!!!!
				// NOTE:
				//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

//#pragma message( "          **********************************" )
//#pragma message( "          * BUG: Using slow SYSMEM VBs     *" )
//#pragma message( "          **********************************" )

//>>>>>>>>>>>>>>>>>>>>>>>>
				vbdesc.dwCaps        = D3DVBCAPS_WRITEONLY | D3DVBCAPS_SYSTEMMEMORY ; // <<<<<<<<<<<<<<<<<<
				vbdesc.dwFVF         = m_dwFVF ;

				// !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
				// NOTE:
				// NOTE: D3DVBCAPS_SYSTEMMEMORY is for TESTING ONLY!!!!!!!!
				// NOTE:
				//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

				vbdesc.dwNumVertices = m_ntvRS[nRS].dwNumVertices ;
				if (pD3D->CreateVertexBuffer
							(&vbdesc, &(m_ntvRS[nRS].pVB), 0L) != D3D_OK)
					return E_FAIL ;
				
				D3DVERTEX  *pUnlitVerts ;
				D3DLVERTEX *pLitVerts ;
				MYHWVERTEX *pHWVerts ;
				if ( (m_ntvRS[nRS].pVB->Lock(DDLOCK_WRITEONLY|
									   DDLOCK_DISCARDCONTENTS|
									   DDLOCK_NOOVERWRITE,
									   m_dwFVF == D3DFVF_LVERTEX
									   ? (void**)&pLitVerts :
									   m_dwFVF == D3DFVF_VERTEX
									   ? (void**)&pUnlitVerts :
									   m_dwFVF == MYFVF_HWVERTEX
									   ? (void**)&pHWVerts :
									   NULL, NULL)) != D3D_OK)
					return E_FAIL ;

			//
			// Populate VB:
			// 
				for (unsigned i = 0 ; i < m_ntvRS[nRS].dwNumVertices ; i ++)
				{
					if (m_dwFVF == D3DFVF_VERTEX)
					{
						memcpy (pUnlitVerts, &(m_ntvRS[nRS].pVertices[i]), sizeof(D3DVERTEX)) ;
						pUnlitVerts ++ ;
					}
					if (m_dwFVF == D3DFVF_LVERTEX)
					{
						memcpy (pLitVerts, &(m_ntvRS[nRS].pLitVertices[i]), sizeof(D3DLVERTEX)) ;
						pLitVerts ++ ;
					}
					if (m_dwFVF == MYFVF_HWVERTEX)
					{
						memcpy (pHWVerts, &(m_ntvRS[nRS].pHWVertices[i]), sizeof(MYHWVERTEX)) ;
						pHWVerts ++ ;
					}
				}

				if (FAILED (m_ntvRS[nRS].pVB->Unlock()))
					return E_FAIL ;

				if (FAILED (m_ntvRS[nRS].pVB->Optimize(pDev, 0)))
					return E_FAIL ;
			}
			else
				m_ntvRS[nRS].pVB = NULL ;
		}
		
		return S_OK ;
	}

/*
 *
 * Renders combinations of indexed lists/stips and indexed strip/list VBs.
 *
 */
	void CRenderObject::RenderOptimalAVI(LPDIRECT3DDEVICE7 pd3dDevice, LPDIRECTDRAWSURFACE7 *pTex, LPDIRECTDRAWSURFACE7 *pVidTex)
	{
		if (m_dwFVF == MYFVF_HWVERTEX)
		{
			pd3dDevice->SetRenderState(D3DRENDERSTATE_LIGHTING, TRUE) ;
			pd3dDevice->SetRenderState(D3DRENDERSTATE_AMBIENTMATERIALSOURCE, D3DMCS_COLOR1) ;
		}
		if (m_dwFVF == D3DFVF_VERTEX)
		{
			pd3dDevice->SetRenderState(D3DRENDERSTATE_LIGHTING, TRUE) ;
		}
		if (m_dwFVF == D3DFVF_LVERTEX)
		{
			pd3dDevice->SetRenderState(D3DRENDERSTATE_LIGHTING, FALSE) ;
		}

		for (unsigned j = 0 ; j < m_nRenderStates ; j ++)
		{
			if (m_ntvRS[j].ndxTex != VID_TEX_START + 0)
				pd3dDevice->SetTexture(0, m_ntvRS[j].ndxTex != -1 ? pTex[m_ntvRS[j].ndxTex] : NULL) ;
			else
				pd3dDevice->SetTexture(0, pVidTex[0]) ;
			
			if (m_ntvRS[j].pVB != NULL)
			{
				pd3dDevice->DrawIndexedPrimitiveVB
									(m_ntvRS[j].bStrip
									  ? D3DPT_TRIANGLESTRIP
									  : D3DPT_TRIANGLELIST,
									 m_ntvRS[j].pVB,
									 0,
									 m_ntvRS[j].dwNumVertices,
									 m_ntvRS[j].pIndices,
									 m_ntvRS[j].dwNumIndices,
									 0) ;
			}
			else
				pd3dDevice->DrawIndexedPrimitive
									(m_ntvRS[j].bStrip
									  ? D3DPT_TRIANGLESTRIP
									  : D3DPT_TRIANGLELIST,
									 m_dwFVF,
									 m_dwFVF == D3DFVF_LVERTEX 
									 ? (void*)m_ntvRS[j].pLitVertices :
									 m_dwFVF == D3DFVF_VERTEX
									 ? (void*)m_ntvRS[j].pVertices :
									 m_dwFVF == MYFVF_HWVERTEX
									 ? (void*)m_ntvRS[j].pHWVertices :
									 NULL,
									 m_ntvRS[j].dwNumVertices,
									 m_ntvRS[j].pIndices,
									 m_ntvRS[j].dwNumIndices,
									 0) ;
		}
	}

/*
 *
 * Renders combinations of indexed lists/stips and indexed strip/list VBs.
 *
 */
	void CRenderObject::RenderOptimal(LPDIRECT3DDEVICE7 pd3dDevice, LPDIRECTDRAWSURFACE7 *pTex)
	{
		if (m_dwFVF == MYFVF_HWVERTEX)
		{
			pd3dDevice->SetRenderState(D3DRENDERSTATE_LIGHTING, TRUE) ;
			pd3dDevice->SetRenderState(D3DRENDERSTATE_AMBIENTMATERIALSOURCE, D3DMCS_COLOR1) ;
		}
		if (m_dwFVF == D3DFVF_VERTEX)
		{
			pd3dDevice->SetRenderState(D3DRENDERSTATE_LIGHTING, TRUE) ;
		}
		if (m_dwFVF == D3DFVF_LVERTEX)
		{
			pd3dDevice->SetRenderState(D3DRENDERSTATE_LIGHTING, FALSE) ;
		}

		for (unsigned j = 0 ; j < m_nRenderStates ; j ++)
		{
			//if (m_ntvRS[j].ndxTex != VID_TEX_START + 0)
				pd3dDevice->SetTexture(0, m_ntvRS[j].ndxTex != -1 ? pTex[m_ntvRS[j].ndxTex] : NULL) ;
			//else
			//	pd3dDevice->SetTexture(0, D3DTextr_GetSurface("VideoTexture")) ;
			
			if (m_ntvRS[j].pVB != NULL)
			{
				/*pd3dDevice->SetTexture( 1, pTex[0] );
				pd3dDevice->SetTextureStageState( 1, D3DTSS_TEXCOORDINDEX, 1 );
				pd3dDevice->SetTextureStageState( 1, D3DTSS_COLORARG1, D3DTA_TEXTURE );
				pd3dDevice->SetTextureStageState( 1, D3DTSS_COLORARG2, D3DTA_CURRENT ); 
				pd3dDevice->SetTextureStageState( 1, D3DTSS_COLOROP,   D3DTOP_MODULATE );
				pd3dDevice->SetTextureStageState( 1, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE );
				pd3dDevice->SetTextureStageState( 1, D3DTSS_ALPHAOP,   D3DTOP_SELECTARG2 );*/

				pd3dDevice->DrawIndexedPrimitiveVB
									(m_ntvRS[j].bStrip
									  ? D3DPT_TRIANGLESTRIP
									  : D3DPT_TRIANGLELIST,
									 m_ntvRS[j].pVB,
									 0,
									 m_ntvRS[j].dwNumVertices,
									 m_ntvRS[j].pIndices,
									 m_ntvRS[j].dwNumIndices,
									 0) ;
			}
			else
				pd3dDevice->DrawIndexedPrimitive
									(m_ntvRS[j].bStrip
									  ? D3DPT_TRIANGLESTRIP
									  : D3DPT_TRIANGLELIST,
									 m_dwFVF,
									 m_dwFVF == D3DFVF_LVERTEX 
									 ? (void*)m_ntvRS[j].pLitVertices :
									 m_dwFVF == D3DFVF_VERTEX
									 ? (void*)m_ntvRS[j].pVertices :
									 m_dwFVF == MYFVF_HWVERTEX
									 ? (void*)m_ntvRS[j].pHWVertices :
									 NULL,
									 m_ntvRS[j].dwNumVertices,
									 m_ntvRS[j].pIndices,
									 m_ntvRS[j].dwNumIndices,
									 0) ;
		}
	}

/*
 *
 * DrawIndexedPrimitiveVB tri. strip calls.
 *
 */
/*	void CRenderObject::RenderIndexedVBStrip (LPDIRECT3DDEVICE7 pd3dDevice, LPDIRECTDRAWSURFACE7 *pTex)
	{
		if (m_bLit)
			pd3dDevice->SetRenderState (D3DRENDERSTATE_LIGHTING, FALSE) ;

		for (unsigned j = 0 ; j < m_nRenderStates ; j ++)
		{
			pd3dDevice->SetTexture
								(0,
								 m_ntvRS[j].ndxTex != -1
								  ? pTex[m_ntvRS[j].ndxTex]
								  : NULL) ;

			pd3dDevice->DrawIndexedPrimitiveVB
								(D3DPT_TRIANGLESTRIP,
								 m_ntvRS[j].pVB,
								 0, 
								 m_ntvRS[j].dwNumVertices,
								 m_ntvRS[j].pIndices,
								 m_ntvRS[j].dwNumIndices,
								 0) ;

		}

		if (m_bLit)
			pd3dDevice->SetRenderState (D3DRENDERSTATE_LIGHTING, TRUE) ;
	}*/

/*
 *
 * DrawIndexedPrimitiveVB tri. list calls.
 *
 */
	/*void CRenderObject::RenderIndexedVB (LPDIRECT3DDEVICE7 pd3dDevice, LPDIRECTDRAWSURFACE7 *pTex)
	{
		//if (m_bLit)
			//pd3dDevice->SetRenderState (D3DRENDERSTATE_LIGHTING, TRUE) ;

		for (unsigned j = 0 ; j < m_nRenderStates ; j ++)
		{
			pd3dDevice->SetTexture
								(0,
								 m_ntvRS[j].ndxTex != -1
								  ? pTex[m_ntvRS[j].ndxTex]
								  : NULL) ;

			if (m_ntvRS[j].pVB != NULL)
				pd3dDevice->DrawIndexedPrimitiveVB
									(D3DPT_TRIANGLELIST,
									 m_ntvRS[j].pVB,
									 0,
									 m_ntvRS[j].dwNumVertices,
									 m_ntvRS[j].pIndices,
									 m_ntvRS[j].dwNumIndices,
									 D3DDP_WAIT) ;
			else
				MessageBox(NULL, "VB == NULL", "", MB_OK) ;
		}
	}*/

/*
 *
 * Fast, multiple DrawIndexedPrimitive calls with minimized state changes.
 *
 */
	void CRenderObject::RenderIndexed(LPDIRECT3DDEVICE7 pd3dDevice, LPDIRECTDRAWSURFACE7 *pTex)
	{
		for (unsigned j = 0 ; j < m_nRenderStates ; j ++)
		{
			pd3dDevice->SetTexture
								(0,
								 m_ntvRS[j].ndxTex != -1
								  ? pTex[m_ntvRS[j].ndxTex]
								  : NULL) ;

			pd3dDevice->DrawIndexedPrimitive
								(D3DPT_TRIANGLELIST,
								 m_dwFVF,
								 m_dwFVF == D3DFVF_LVERTEX 
								 ? (void*)m_ntvRS[j].pLitVertices :
								 m_dwFVF ==  D3DFVF_VERTEX
								 ? (void*)m_ntvRS[j].pVertices :
								 m_dwFVF == MYFVF_HWVERTEX
								 ? (void*)m_ntvRS[j].pHWVertices :
								 NULL,
								 m_ntvRS[j].dwNumVertices,
								 m_ntvRS[j].pIndices,
								 m_ntvRS[j].dwNumIndices,
								 0) ;
		}
	}
	
/*
 *
 * Slow, multiple DrawPrimitive calls with un-optimized state changes.
 *
 */
	void CRenderObject::RenderUnIndexed(LPDIRECT3DDEVICE7 pd3dDevice, LPDIRECTDRAWSURFACE7 *pTex)
	{
//		pd3dDevice->SetRenderState (D3DRENDERSTATE_LIGHTING, FALSE) ;

		x4lt *tri = GetFirstTriangle() ;
		while (tri)
		{
			pd3dDevice->SetTexture
								(0,
								 tri->ndxTex != -1
								  ? pTex[tri->ndxTex]
								  : NULL) ;

			pd3dDevice->DrawPrimitive (D3DPT_TRIANGLELIST, D3DFVF_VERTEX, tri->Points, 3, 0) ;
			tri = (x4lt*)tri->pNext ;
		}

//		pd3dDevice->SetRenderState (D3DRENDERSTATE_LIGHTING, TRUE) ;
	}


/*
 *
 * Creates a bounding sphere.
 * (from Boids.cpp)
 *
 */
HRESULT CRenderObject::CreateBoundingSphere(D3DLVERTEX* pVertices,
                                                 DWORD* pdwNumVertices,
												  WORD* pIndices,
												 DWORD* pdwNumIndices,
												 FLOAT  fRadius,
												 DWORD  dwNumRings )
{
    // Allocate memory for the vertices and indices
    DWORD      dwNumVertices = (dwNumRings*(2*dwNumRings+1)+2);
    DWORD      dwNumIndices  = 6*(dwNumRings*2)*((dwNumRings-1)+1);
	D3DCOLOR   col = D3DRGBA(1,1,1,0.5) ;
	D3DCOLOR   spec = D3DRGB(0,0,0) ;

    if (dwNumVertices > BS_MAX_VS || dwNumIndices > BS_MAX_VS*3)
		Msg("err: CRenderObject::CreateBoundingSphere") ;
	
	// Counters
    WORD x, y, vtx = 0, index = 0;

    // Angle deltas for constructing the sphere's vertices
    FLOAT fDAng   = g_PI / dwNumRings;
    FLOAT fDAngY0 = fDAng;

    // Make the middle of the sphere
    for( y=0; y<dwNumRings; y++ )
    {
        FLOAT y0 = (FLOAT)cos(fDAngY0);
        FLOAT r0 = (FLOAT)sin(fDAngY0);
        FLOAT tv = (1.0f - y0)/2;

        for( x=0; x<(dwNumRings*2)+1; x++ )
        {
            FLOAT fDAngX0 = x*fDAng;
        
            D3DVECTOR v( r0*(FLOAT)sin(fDAngX0), y0, r0*(FLOAT)cos(fDAngX0) );
            FLOAT tu = 1.0f - x/(dwNumRings*2.0f);

            *pVertices++ = D3DLVERTEX( fRadius*v, col, spec, tu, tv );
            vtx ++;
        }
        fDAngY0 += fDAng;
    }

    for( y=0; y<dwNumRings-1; y++ )
    {
        for( x=0; x<(dwNumRings*2); x++ )
        {
            *pIndices++ = (WORD)( (y+0)*(dwNumRings*2+1) + (x+0) );
            *pIndices++ = (WORD)( (y+1)*(dwNumRings*2+1) + (x+0) );
            *pIndices++ = (WORD)( (y+0)*(dwNumRings*2+1) + (x+1) );
            *pIndices++ = (WORD)( (y+0)*(dwNumRings*2+1) + (x+1) );
            *pIndices++ = (WORD)( (y+1)*(dwNumRings*2+1) + (x+0) ); 
            *pIndices++ = (WORD)( (y+1)*(dwNumRings*2+1) + (x+1) );
            index += 6;
        }
    }
    // Make top and bottom
    D3DVECTOR vy( 0.0f, 1.0f, 0.0f );
    WORD wNorthVtx = vtx;
    *pVertices++ = D3DLVERTEX( fRadius*vy, col, spec, 0.5f, 0.0f );
    vtx++;
    WORD wSouthVtx = vtx;
    *pVertices++ = D3DLVERTEX( -fRadius*vy, col, spec, 0.5f, 1.0f );
    vtx++;

    for( x=0; x<(dwNumRings*2); x++ )
    {
        WORD p1 = wSouthVtx;
        WORD p2 = (WORD)( (y)*(dwNumRings*2+1) + (x+1) );
        WORD p3 = (WORD)( (y)*(dwNumRings*2+1) + (x+0) );

        *pIndices++ = p1;
        *pIndices++ = p3;
        *pIndices++ = p2;
        index += 3;
    }

    for( x=0; x<(dwNumRings*2); x++ )
    {
        WORD p1 = wNorthVtx;
        WORD p2 = (WORD)( (0)*(dwNumRings*2+1) + (x+1) );
        WORD p3 = (WORD)( (0)*(dwNumRings*2+1) + (x+0) );

        *pIndices++ = p1;
        *pIndices++ = p3;
        *pIndices++ = p2;
        index += 3;
    }

    *pdwNumVertices = vtx;
    *pdwNumIndices  = index;

    return S_OK;
}

/*
 *
 */
	void CRenderObject::GetBSVisibility(LPDIRECT3DDEVICE7 pd3dDevice)
	{
		pd3dDevice->ComputeSphereVisibility(&vCenter,
											&((D3DVALUE)m_fRadiusBS),
											1,
											0,
											&m_dwVisibilityBS) ;
		
		m_bVisible = TRUE ;

		if (m_dwVisibilityBS & D3DSTATUS_CLIPINTERSECTIONFRONT)
			m_bVisible = FALSE ;
		if (m_dwVisibilityBS & D3DSTATUS_CLIPINTERSECTIONBACK)
			m_bVisible = FALSE ;

		if (m_dwVisibilityBS & D3DSTATUS_CLIPINTERSECTIONBOTTOM)
			m_bVisible = FALSE ;
		if (m_dwVisibilityBS & D3DSTATUS_CLIPINTERSECTIONTOP)
			m_bVisible = FALSE ;

		if (m_dwVisibilityBS & D3DSTATUS_CLIPINTERSECTIONLEFT)
			m_bVisible = FALSE ;
		if (m_dwVisibilityBS & D3DSTATUS_CLIPINTERSECTIONRIGHT)
			m_bVisible = FALSE ;
		
		if (m_dwVisibilityBS & D3DSTATUS_ZNOTVISIBLE)
			m_bVisible = FALSE ;
	}

/*
 *
 * Tests for collisions between two RenderObjects.
 *
 */
	BOOL CRenderObject::DetectCollision(
											CRenderObject *ro,
											BOOL bTestAABB
									   )
	{
		int collision ;
		D3DVECTOR vAABB1[36] ;
		D3DVECTOR vAABB2[36] ;

		//if (Magnitude(vCenter - f->vCenter) > m_fRadiusBS)
		//	return FALSE ;

	//
	// Get both AABBs:
	//
		    GetAABB(vAABB1) ;
		ro->GetAABB(vAABB2) ;
		
	//
	// Perform test:
	//
		collision = FALSE ;

		for (int i = 0 ; i < 36 ; i += 3)
		{
			float u0[3] = { vAABB2[i+0].x, vAABB2[i+0].y, vAABB2[i+0].z } ;
			float u1[3] = { vAABB2[i+1].x, vAABB2[i+1].y, vAABB2[i+1].z } ;
			float u2[3] = { vAABB2[i+2].x, vAABB2[i+2].y, vAABB2[i+2].z } ;

			for (int j = 0 ; j < 36 ; j += 3)
			{
				float v0[3] = { vAABB1[j+0].x, vAABB1[j+0].y, vAABB1[j+0].z } ;
				float v1[3] = { vAABB1[j+1].x, vAABB1[j+1].y, vAABB1[j+1].z } ;
				float v2[3] = { vAABB1[j+2].x, vAABB1[j+2].y, vAABB1[j+2].z } ;

				if (NoDivTriTriISect (v0, v1, v2, u0, u1, u2))
				{
					/*m_vCD1[0].x = v0[0] ; m_vCD1[0].y = v0[1] ; m_vCD1[0].z = v0[2] ;
					m_vCD1[1].x = v1[0] ; m_vCD1[1].y = v1[1] ; m_vCD1[1].z = v1[2] ;
					m_vCD1[2].x = v2[0] ; m_vCD1[2].y = v2[1] ; m_vCD1[2].z = v2[2] ;
					
					m_vCD2[0].x = u0[0] ; m_vCD2[0].y = u0[1] ; m_vCD2[0].z = u0[2] ;
					m_vCD2[1].x = u1[0] ; m_vCD2[1].y = u1[1] ; m_vCD2[1].z = u1[2] ;
					m_vCD2[2].x = u2[0] ; m_vCD2[2].y = u2[1] ; m_vCD2[2].z = u2[2] ;*/

					/*D3DVECTOR v1, v2 ;
					v1 = m_vCD2[2] - m_vCD2[1] ;
					v2 = m_vCD2[2] - m_vCD2[0] ;
					m_vNormalCD2 = Normalize(CrossProduct(v1, v2)) ;*/
					
					collision = 1 ;
					break ;
				}
			}
		}
		
		return collision ;
	}

