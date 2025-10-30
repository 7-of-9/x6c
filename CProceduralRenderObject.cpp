#include "CProceduralRenderObject.h"

/*
 *
 * Construction / Destruction:
 *
 */
	CProceduralRenderObject::CProceduralRenderObject()
	{
		m_nBaseX7LTs = 0 ;
		m_pX7LTs = NULL ;
		m_dwFVF = 0 ;
		
		m_nRSs = 0 ;
		for (int i = 0 ; i < 8 ; i ++)
		{
			m_ntvRS[i].dwNumVertices = 0 ;
			m_ntvRS[i].dwNumIndices = 0 ;
			m_ntvRS[i].pUnlitVertices = NULL ;
			m_ntvRS[i].pLitVertices = NULL ;
			m_ntvRS[i].pIndices = NULL ;
			m_ntvRS[i].pMesh = NULL ;
			m_ntvRS[i].vBBoxMin = D3DXVECTOR3(0, 0, 0) ;
			m_ntvRS[i].vBBoxMax = D3DXVECTOR3(0, 0, 0) ;
			m_ntvRS[i].vCenter = D3DXVECTOR3(0, 0, 0) ;
			D3DUtil_InitMaterial(m_ntvRS[i].mtrlMaterial, 1, 1, 1) ;
		}

		D3DXMatrixIdentity(&m_matWorld) ;
	}
	CProceduralRenderObject::~CProceduralRenderObject()
	{
		if (m_pX7LTs)
		{
			X7LT *p, *p2 ;

			p = m_pX7LTs ;
			while (p->pNext)
			{
				p2 = (X7LT*)p->pNext ;
				free(p) ;
				p = p2 ;
			}
			free(p) ;
			m_pX7LTs = NULL ;
		}
		
		for (int i = 0 ; i < m_nRSs ; i ++)
		{
			if (m_ntvRS[i].pUnlitVertices)
			{
				delete m_ntvRS[i].pUnlitVertices ;
				m_ntvRS[i].pUnlitVertices = NULL ;
			}
			if (m_ntvRS[i].pLitVertices)
			{
				delete m_ntvRS[i].pLitVertices ;
				m_ntvRS[i].pLitVertices = NULL ;
			}
			if (m_ntvRS[i].pIndices)
			{
				delete m_ntvRS[i].pIndices ;
				m_ntvRS[i].pIndices = NULL ;
			}
		}
		InvalidateDeviceObjects() ;
	}

/*
 *
 * Base X7LT Layer:
 *
 */
	X7LT *CProceduralRenderObject::AddX7LT(
								 UNCOLOREDVERTEX	*pVerts,
								 D3DCOLOR		*pColors,
								 D3DCOLOR		*pSpecularColors,
								 unsigned long	 ndxTex,
								 BOOL			 bIncludeInCDNet
								)
	{
		X7LT *pLast, *pNew ;
		
	//
	// First triangle in the linked list needs special attention:
	//
		if (!m_pX7LTs)
		{
			m_pX7LTs = (X7LT*)malloc(sizeof(X7LT)) ;
			if (m_pX7LTs == NULL)
			{
				Msg("alloc failure1") ;
				return NULL ;
			}
			m_pX7LTs->pPrevious = NULL ;
			m_pX7LTs->pNext = NULL ;
			m_pX7LTs->bColors = m_pX7LTs->bSpecularColors = FALSE ;
			pNew = m_pX7LTs ;
		}
	//
	// All others follow the same pattern:
	//
		else
		{
			pLast = LastX7LT() ;
			pLast->pNext = (X7LT*)malloc(sizeof(X7LT)) ;
			if (pLast->pNext == NULL)
			{
				Msg("alloc failure2") ;
				return NULL ;
			}
			pNew = (X7LT*)pLast->pNext ;
			pNew->pPrevious = pLast ;
			pNew->pNext = NULL ;
			pNew->bColors = pNew->bSpecularColors = FALSE ;
		}
		
	//
	// pNew is now the target address for the new vertex data:
	//
		for (int i = 0 ; i < 3 ; i ++)
		{
			memcpy((UNCOLOREDVERTEX*)&(pNew->Points[i]),
				   (UNCOLOREDVERTEX*)&(pVerts[i]),
					sizeof(UNCOLOREDVERTEX)) ;
			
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

		m_pFastLastX7LT = LastX7LT() ;
		m_nBaseX7LTs ++ ;

		return pNew ;
	}
	X7LT *CProceduralRenderObject::LastX7LT()
	{
		X7LT *p ;

		p = m_pX7LTs ;
		while (p->pNext)
			p = (X7LT*)p->pNext ;
		
		return p ;
	}
	X7LT *CProceduralRenderObject::FirstX7LT()
	{
		return m_pX7LTs ;
	}

	void CProceduralRenderObject::ScaleX7LTs(float s)
	{
		X7LT *p ;

		p = m_pX7LTs ;
		while (p)
		{
			for (int i = 0 ; i < 3 ; i ++)
			{
				p->Points[i].x *= s ;
				p->Points[i].y *= s ;
				p->Points[i].z *= s ;
			}
			p = (X7LT*)p->pNext ;
		}
	}
	void CProceduralRenderObject::RotateX7LTsY(float n, LPD3DXVECTOR3 pvO)
	{
		X7LT *p ;

		p = m_pX7LTs ;
		while (p)
		{
			for (int i = 0 ; i < 3 ; i ++)
			{
				D3DXVECTOR3 v ;
				
				v = D3DXVECTOR3(p->Points[i].x, p->Points[i].y, p->Points[i].z) ;
				RotateVectorY(&v, n, pvO) ;
				p->Points[i].x = v.x ;
				p->Points[i].y = v.y ;
				p->Points[i].z = v.z ;

				v = D3DXVECTOR3(p->Points[i].nx, p->Points[i].ny, p->Points[i].nz) ;
				RotateVectorY(&v, n, pvO) ;
				p->Points[i].nx = v.x ;
				p->Points[i].ny = v.y ;
				p->Points[i].nz = v.z ;
			}
			p = (X7LT*)p->pNext ;
		}
	}

/*
 *
 * Creates a list of distinct vertices and the indices for drawing as triangle lists.
 *
 */
	HRESULT CProceduralRenderObject::IndexToList(void)
	{
		unsigned	 i, j ;
		X7LT		*pTri ;
		BOOL		 bVertIsAlreadyThere ;

	//
	// Sanity check.
	// 
		if (m_dwFVF == 0)
		{
			Msg("CProceduralRenderObject::IndexToList(): m_dwFVF == 0") ;
		}

		m_pFastLastX7LT = LastX7LT() ;
		
		GetDistinctRenderStates() ;

	//
	// For each distinct render state, go get all the verts, & index them.
	//
		for (int nRS = 0 ; nRS < m_nRSs ; nRS ++)
		{
			m_ntvRS[nRS].bStrip = FALSE ;
			m_ntvRS[nRS].bList  = TRUE  ; 

		//
		// This will alloc. **WAY** too much memory for p[Lit]Vertices, but WTF!
		//
			if (m_dwFVF == MYFVF_UNCOLOREDVERTEX)
				m_ntvRS[nRS].pUnlitVertices = new UNCOLOREDVERTEX[m_nBaseX7LTs * 3] ;
			if (m_dwFVF == MYFVF_COLOREDVERTEX)
				m_ntvRS[nRS].pLitVertices = new COLOREDVERTEX[m_nBaseX7LTs * 3] ;
			if (m_dwFVF == MYFVF_COLOREDVERTEXWITHNORMAL)
				m_ntvRS[nRS].pLitVerticesWithNormals = new COLOREDVERTEXWITHNORMAL[m_nBaseX7LTs * 3] ;
			m_ntvRS[nRS].pIndices = new WORD [m_nBaseX7LTs * 3] ;
		
		//
		// Get distinct vertices, and put into pUnlitVertices:
		//
			pTri = FirstX7LT() ;
			while (pTri)
			{
				if (pTri->ndxTex != m_ntvRS[nRS].ndxTex)
				{
					pTri = (X7LT*)pTri->pNext ;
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
				// If not, insert it into pUnlitVertices:
				//
					if (bVertIsAlreadyThere == FALSE)
					{
						AddIndexedVertex(m_ntvRS[nRS].dwNumVertices, pTri, i, nRS) ;
						m_ntvRS[nRS].dwNumVertices ++ ;
					}
				}
				pTri = (X7LT*)pTri->pNext ;
			}
			
		//
		// Now we've got all the distinct vertices, go through each triangle's verts.
		// and determine which index to use.
		//
			pTri = FirstX7LT() ;
			while (pTri)
			{
				if (pTri->ndxTex != m_ntvRS[nRS].ndxTex)
				{
					pTri = (X7LT*)pTri->pNext ;
					continue ;
				}
				for (i = 0 ; i < 3 ; i ++)
					for (j = 0 ; j < m_ntvRS[nRS].dwNumVertices ; j ++)
						if (CompareIndexedVertex(j, pTri, i, nRS))
							m_ntvRS[nRS].pIndices[m_ntvRS[nRS].dwNumIndices++] = j ;

				pTri = (X7LT*)pTri->pNext ;
			}
		}

		return S_OK ;
	}
/*
 *
 * IndexToList helper functions.
 *
 */
	void CProceduralRenderObject::GetDistinctRenderStates(void)
	{
		X7LT	*pTri ;
		BOOL     bTexIsAlreadyThere ;
		unsigned ndxDistinctTex[8] ;
		unsigned nDistinctTex = 0 ;

		pTri = FirstX7LT() ;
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

			pTri = (X7LT*)pTri->pNext ;
		}
		m_nRSs = nDistinctTex ;
	}
	BOOL CProceduralRenderObject::CompareIndexedVertex(unsigned ndx, X7LT *tri, int v, int nRS)
	{
		if (m_dwFVF == MYFVF_UNCOLOREDVERTEX)
		{
			if (m_ntvRS[nRS].pUnlitVertices[ndx].x == tri->Points[v].x &&
				m_ntvRS[nRS].pUnlitVertices[ndx].y == tri->Points[v].y &&
				m_ntvRS[nRS].pUnlitVertices[ndx].z == tri->Points[v].z &&
				m_ntvRS[nRS].pUnlitVertices[ndx].tu1 == tri->Points[v].tu1 &&
				m_ntvRS[nRS].pUnlitVertices[ndx].tv1 == tri->Points[v].tv1)
				return TRUE ;
		}
		if (m_dwFVF == MYFVF_COLOREDVERTEX)
		{
			if (m_ntvRS[nRS].pLitVertices[ndx].x == tri->Points[v].x &&
				m_ntvRS[nRS].pLitVertices[ndx].y == tri->Points[v].y &&
				m_ntvRS[nRS].pLitVertices[ndx].z == tri->Points[v].z &&
				m_ntvRS[nRS].pLitVertices[ndx].tu1 == tri->Points[v].tu1 &&
				m_ntvRS[nRS].pLitVertices[ndx].tv1 == tri->Points[v].tv1 &&
				m_ntvRS[nRS].pLitVertices[ndx].color == tri->Colors[v])
				return TRUE ;
		}
		if (m_dwFVF == MYFVF_COLOREDVERTEXWITHNORMAL)
		{
			if (m_ntvRS[nRS].pLitVerticesWithNormals[ndx].x == tri->Points[v].x &&
				m_ntvRS[nRS].pLitVerticesWithNormals[ndx].y == tri->Points[v].y &&
				m_ntvRS[nRS].pLitVerticesWithNormals[ndx].z == tri->Points[v].z &&
				m_ntvRS[nRS].pLitVerticesWithNormals[ndx].tu1 == tri->Points[v].tu1 &&
				m_ntvRS[nRS].pLitVerticesWithNormals[ndx].tv1 == tri->Points[v].tv1 &&
				m_ntvRS[nRS].pLitVerticesWithNormals[ndx].nx == tri->Points[v].nx &&
				m_ntvRS[nRS].pLitVerticesWithNormals[ndx].ny == tri->Points[v].ny &&
				m_ntvRS[nRS].pLitVerticesWithNormals[ndx].nz == tri->Points[v].nz &&
				m_ntvRS[nRS].pLitVerticesWithNormals[ndx].color == tri->Colors[v])
				return TRUE ;
		}
		return FALSE ;
	}
	void CProceduralRenderObject::AddIndexedVertex(unsigned ndx, X7LT *tri, int v, int nRS)
	{
		if (m_dwFVF == MYFVF_UNCOLOREDVERTEX)
		{
			memcpy ((UNCOLOREDVERTEX*)&(m_ntvRS[nRS].pUnlitVertices[ndx]),
					(UNCOLOREDVERTEX*)&tri->Points[v],
					sizeof(UNCOLOREDVERTEX)) ;
		}

		if (m_dwFVF == MYFVF_COLOREDVERTEX)
		{
			COLOREDVERTEX *lv = &(m_ntvRS[nRS].pLitVertices[ndx]) ;
			lv->color = tri->Colors[v] ;
			lv->specular = tri->SpecularColors[v] ;
			lv->tu1 = tri->Points[v].tu1 ;
			lv->tv1 = tri->Points[v].tv1 ;
			lv->x = tri->Points[v].x ;
			lv->y = tri->Points[v].y ;
			lv->z = tri->Points[v].z ;
		}

		if (m_dwFVF == MYFVF_COLOREDVERTEXWITHNORMAL)
		{
			COLOREDVERTEXWITHNORMAL *lvn = &(m_ntvRS[nRS].pLitVerticesWithNormals[ndx]) ;
			lvn->color = tri->Colors[v] ;
			lvn->specular = tri->SpecularColors[v] ;
			lvn->tu1 = tri->Points[v].tu1 ;
			lvn->tv1 = tri->Points[v].tv1 ;
			lvn->x = tri->Points[v].x ;
			lvn->y = tri->Points[v].y ;
			lvn->z = tri->Points[v].z ;
			lvn->nx = tri->Points[v].nx ;
			lvn->ny = tri->Points[v].ny ;
			lvn->nz = tri->Points[v].nz ;
		}
	}

/*
 *
 * D3DX Mesh and PMesh Layer:
 *
 */
	HRESULT CProceduralRenderObject::MakeMesh_PMesh(LPDIRECT3D8 pD3D, LPDIRECT3DDEVICE8 pDev)
	{
		HRESULT hr ;
		
		for (int nRS = 0 ; nRS < m_nRSs ; nRS ++)
		{
		//
		// Create an empty mesh:
		//
			hr = D3DXCreateMeshFVF(m_ntvRS[nRS].dwNumIndices / 3,
								   m_ntvRS[nRS].dwNumVertices,
								   D3DXMESH_WRITEONLY,
								   m_dwFVF,
								   pDev,
								   &m_ntvRS[nRS].pMesh) ;
			if (FAILED(hr))
			{
				m_ntvRS[nRS].pMesh = NULL ;
				Msg("CProceduralRenderObject::MakeMesh_PMesh: FAILED(D3DXCreateMeshFVF(...)) == TRUE") ;
				return hr ;
			}

		//
		// Fill the mesh's VB:
		//
			BYTE *pVerts ;
			hr = m_ntvRS[nRS].pMesh->LockVertexBuffer(0, &pVerts) ;
			if (FAILED(hr))
			{
				Msg("CProceduralRenderObject::MakeMesh_PMesh: FAILED(pMesh->LockVertexBuffer(...)) == TRUE") ;
				return hr ;
			}

			if (m_dwFVF == MYFVF_UNCOLOREDVERTEX)
				memcpy(pVerts, m_ntvRS[nRS].pUnlitVertices, sizeof(UNCOLOREDVERTEX) * m_ntvRS[nRS].dwNumVertices) ;

			if (m_dwFVF == MYFVF_COLOREDVERTEX)
				memcpy(pVerts, m_ntvRS[nRS].pLitVertices, sizeof(COLOREDVERTEX) * m_ntvRS[nRS].dwNumVertices) ;

			if (m_dwFVF == MYFVF_COLOREDVERTEXWITHNORMAL)
				memcpy(pVerts, m_ntvRS[nRS].pLitVerticesWithNormals, sizeof(COLOREDVERTEXWITHNORMAL) * m_ntvRS[nRS].dwNumVertices) ;

			m_ntvRS[nRS].pMesh->UnlockVertexBuffer() ;

		//
		// Fill the mesh's IB:
		//
			BYTE *pIndices ;
			hr = m_ntvRS[nRS].pMesh->LockIndexBuffer(0, &pIndices) ;
			if (FAILED(hr))
			{
				Msg("CProceduralRenderObject::MakeMesh_PMesh: FAILED(pMesh->LockIndexBuffer(...)) == TRUE") ;
				return hr ;
			}

			memcpy(pIndices, m_ntvRS[nRS].pIndices, sizeof(WORD) * m_ntvRS[nRS].dwNumIndices) ;

			m_ntvRS[nRS].pMesh->UnlockIndexBuffer() ;

		//
		// Compute normals as required:
		//
			if (m_dwFVF == MYFVF_UNCOLOREDVERTEX)
			{
				if (FAILED(D3DXComputeNormals(m_ntvRS[nRS].pMesh)))
				{
					Msg("CProceduralRenderObject::MakeMesh_PMesh: FAILED(D3DXComputeNormals) == TRUE") ;
					return E_FAIL ;
				}
			}

		//
		// Get meta-data:
		//
			D3DXVECTOR3 v ;
			for (DWORD i = 0 ; i < m_ntvRS[nRS].dwNumVertices ; i ++)
			{
				if (m_dwFVF == MYFVF_UNCOLOREDVERTEX)
				{
					v.x = m_ntvRS[nRS].pUnlitVertices[i].x ;
					v.y = m_ntvRS[nRS].pUnlitVertices[i].y ;
					v.z = m_ntvRS[nRS].pUnlitVertices[i].z ;
				}
				if (m_dwFVF == MYFVF_COLOREDVERTEX)
				{
					v.x = m_ntvRS[nRS].pLitVertices[i].x ;
					v.y = m_ntvRS[nRS].pLitVertices[i].y ;
					v.z = m_ntvRS[nRS].pLitVertices[i].z ;
				}
				if (m_dwFVF == MYFVF_COLOREDVERTEXWITHNORMAL)
				{
					v.x = m_ntvRS[nRS].pLitVerticesWithNormals[i].x ;
					v.y = m_ntvRS[nRS].pLitVerticesWithNormals[i].y ;
					v.z = m_ntvRS[nRS].pLitVerticesWithNormals[i].z ;
				}

				if (v.x < m_ntvRS[nRS].vBBoxMin.x)
					m_ntvRS[nRS].vBBoxMin.x = v.x ;
				if (v.y < m_ntvRS[nRS].vBBoxMin.y)
					m_ntvRS[nRS].vBBoxMin.y = v.y ;
				if (v.z < m_ntvRS[nRS].vBBoxMin.z)
					m_ntvRS[nRS].vBBoxMin.z = v.z ;

				if (v.x > m_ntvRS[nRS].vBBoxMax.x)
					m_ntvRS[nRS].vBBoxMax.x = v.x ;
				if (v.y > m_ntvRS[nRS].vBBoxMax.y)
					m_ntvRS[nRS].vBBoxMax.y = v.y ;
				if (v.z > m_ntvRS[nRS].vBBoxMax.z)
					m_ntvRS[nRS].vBBoxMax.z = v.z ;

				m_ntvRS[nRS].vBBox[0] = m_ntvRS[nRS].vBBoxMin ;
				m_ntvRS[nRS].vBBox[1] = D3DXVECTOR3(m_ntvRS[nRS].vBBoxMin.x, m_ntvRS[nRS].vBBoxMax.y, m_ntvRS[nRS].vBBoxMin.z) ;
				m_ntvRS[nRS].vBBox[2] = D3DXVECTOR3(m_ntvRS[nRS].vBBoxMax.x, m_ntvRS[nRS].vBBoxMin.y, m_ntvRS[nRS].vBBoxMin.z) ;
				m_ntvRS[nRS].vBBox[3] = D3DXVECTOR3(m_ntvRS[nRS].vBBoxMax.x, m_ntvRS[nRS].vBBoxMax.y, m_ntvRS[nRS].vBBoxMin.z) ;
				
				m_ntvRS[nRS].vBBox[4] = D3DXVECTOR3(m_ntvRS[nRS].vBBoxMin.x, m_ntvRS[nRS].vBBoxMin.y, m_ntvRS[nRS].vBBoxMax.z) ;
				m_ntvRS[nRS].vBBox[5] = D3DXVECTOR3(m_ntvRS[nRS].vBBoxMin.x, m_ntvRS[nRS].vBBoxMax.y, m_ntvRS[nRS].vBBoxMax.z) ;
				m_ntvRS[nRS].vBBox[6] = D3DXVECTOR3(m_ntvRS[nRS].vBBoxMax.x, m_ntvRS[nRS].vBBoxMin.y, m_ntvRS[nRS].vBBoxMax.z) ;
				m_ntvRS[nRS].vBBox[7] = m_ntvRS[nRS].vBBoxMax ;

				m_ntvRS[nRS].vCenter.x = (m_ntvRS[nRS].vBBoxMax.x - m_ntvRS[nRS].vBBoxMin.x) / 2 + m_ntvRS[nRS].vBBoxMin.x ;
				m_ntvRS[nRS].vCenter.y = (m_ntvRS[nRS].vBBoxMax.y - m_ntvRS[nRS].vBBoxMin.y) / 2 + m_ntvRS[nRS].vBBoxMin.y ;
				m_ntvRS[nRS].vCenter.z = (m_ntvRS[nRS].vBBoxMax.z - m_ntvRS[nRS].vBBoxMin.z) / 2 + m_ntvRS[nRS].vBBoxMin.z ;
			}
		}
		
		return S_OK ;
	}

/*
 *
 * Meta-data:
 *
 */
	CProceduralRenderObject::GetBBoxVisibilityFlags(LPDIRECT3DDEVICE8 pDev, D3DXMATRIX *pmatProj, CCamera *pCam, D3DVIEWPORT8 *pVP)
	{
		/*D3DXVECTOR3 vA, vB, vC ;
		D3DXVECTOR3 vpA, vpB, vpC ;
		D3DXMATRIX matView ;
		D3DXPLANE plnFrustrumPlane ;
		
		D3DXPLANE plnNear, plnLeft, plnRight, plnUp, plnDown ;
		int nRS, i ;

		matView = D3DXMATRIX(pCam->m_matView) ;

	//
	// Get viewing frustrum's near plane:
	//
		vpA = D3DXVECTOR3(0, 0, 0) ;
		vpB = D3DXVECTOR3((float)pVP->Width/2, 0, 0) ;
		vpC = D3DXVECTOR3((float)pVP->Width-1, (float)pVP->Height, 0) ;
		D3DXVec3Unproject(&vA, &vpA, pVP, pmatProj, &matView, &m_matWorld) ; 
		D3DXVec3Unproject(&vB, &vpB, pVP, pmatProj, &matView, &m_matWorld) ; 
		D3DXVec3Unproject(&vC, &vpC, pVP, pmatProj, &matView, &m_matWorld) ; 
		D3DXPlaneFromPoints(&plnNear, &vA, &vB, &vC) ;

	//
	// Get viewing frustrum's left plane:
	//
		vpA = D3DXVECTOR3(0, 0, 0) ;
		vpB = D3DXVECTOR3(0, (float)pVP->Height/2, 0) ;
		vpC = D3DXVECTOR3(0, (float)pVP->Height-1, 0.1f) ;
		D3DXVec3Unproject(&vA, &vpA, pVP, pmatProj, &matView, &m_matWorld) ; 
		D3DXVec3Unproject(&vB, &vpB, pVP, pmatProj, &matView, &m_matWorld) ; 
		D3DXVec3Unproject(&vC, &vpC, pVP, pmatProj, &matView, &m_matWorld) ; 
		D3DXPlaneFromPoints(&plnLeft, &vA, &vB, &vC) ;

	//
	// Get viewing frustrum's right plane:
	//
		vpA = D3DXVECTOR3((float)pVP->Width-1, 0, 0) ;
		vpB = D3DXVECTOR3((float)pVP->Width-1, (float)pVP->Height/2, 0) ;
		vpC = D3DXVECTOR3((float)pVP->Width-1, (float)pVP->Height-1, 0.1f) ;
		D3DXVec3Unproject(&vA, &vpA, pVP, pmatProj, &matView, &m_matWorld) ; 
		D3DXVec3Unproject(&vB, &vpB, pVP, pmatProj, &matView, &m_matWorld) ; 
		D3DXVec3Unproject(&vC, &vpC, pVP, pmatProj, &matView, &m_matWorld) ; 
		D3DXPlaneFromPoints(&plnRight, &vA, &vB, &vC) ;

	//
	// Get viewing frustrum's upper plane:
	//
		vpA = D3DXVECTOR3(0, 0, 0) ;
		vpB = D3DXVECTOR3((float)pVP->Width/2, 0, 0.1f) ;
		vpC = D3DXVECTOR3((float)pVP->Width-1, 0, 0) ;
		D3DXVec3Unproject(&vA, &vpA, pVP, pmatProj, &matView, &m_matWorld) ; 
		D3DXVec3Unproject(&vB, &vpB, pVP, pmatProj, &matView, &m_matWorld) ; 
		D3DXVec3Unproject(&vC, &vpC, pVP, pmatProj, &matView, &m_matWorld) ; 
		D3DXPlaneFromPoints(&plnUp, &vA, &vB, &vC) ;

	//
	// Get viewing frustrum's lower plane:
	//
		vpA = D3DXVECTOR3(0, (float)pVP->Height-1, 0) ;
		vpB = D3DXVECTOR3((float)pVP->Width/2, (float)pVP->Height-1, 0.1f) ;
		vpC = D3DXVECTOR3((float)pVP->Width-1, (float)pVP->Height-1, 0) ;
		D3DXVec3Unproject(&vA, &vpA, pVP, pmatProj, &matView, &m_matWorld) ; 
		D3DXVec3Unproject(&vB, &vpB, pVP, pmatProj, &matView, &m_matWorld) ; 
		D3DXVec3Unproject(&vC, &vpC, pVP, pmatProj, &matView, &m_matWorld) ; 
		D3DXPlaneFromPoints(&plnDown, &vA, &vB, &vC) ;

	//
	// Loop through all of the vBBox[] vectors and test each against each plane.
	//
		for (i = 0 ; i < 8 ; i ++)
		{
			for (nRS = 0 ; nRS < m_nRSs ; nRS ++)
			{
				if (i==1)
				{
					fDE = D3DXPlaneDotCoord(&plnUp, &m_ntvRS[nRS].vBBox[i]) ;
					fDA = plnUp.a ;
					fDB = plnUp.b ;
					fDC = plnUp.c ;
					fDD = plnUp.d ;
				}

				m_ntvRS[nRS].bBBoxInFrontOfNearFrustrumPlane[i] = D3DXPlaneDotCoord(&plnNear, &m_ntvRS[nRS].vBBox[i]) < 0 ;
				m_ntvRS[nRS].bBBoxRightOfLeftFrustrumPlane[i] = D3DXPlaneDotCoord(&plnLeft, &m_ntvRS[nRS].vBBox[i]) < 0 ;
				m_ntvRS[nRS].bBBoxLeftOfRightFrustrumPlane[i] = D3DXPlaneDotCoord(&plnRight, &m_ntvRS[nRS].vBBox[i]) > 0 ;
				m_ntvRS[nRS].bBBoxBelowUpperFrustrumPlane[i] = D3DXPlaneDotCoord(&plnUp, &m_ntvRS[nRS].vBBox[i]) < 0 ;
				m_ntvRS[nRS].bBBoxAboveLowerFrustrumPlane[i] = D3DXPlaneDotCoord(&plnDown, &m_ntvRS[nRS].vBBox[i]) > 0 ;
				m_ntvRS[nRS].bBBoxInFrontOfNearFrustrumPlane[i] = D3DXPlaneDotCoord(&plnNear, &m_ntvRS[nRS].vBBox[i]) < 0 ;
			}
		}
		
	//
	// Results:
	//
		for (nRS = 0 ; nRS < m_nRSs ; nRS ++)
		{
		//
		// Decide if it's visible or not:
		//
			m_ntvRS[nRS].bBBoxAllLeftOfLeft = TRUE ;
			m_ntvRS[nRS].bBBoxAllRightOfRight = TRUE ;
			m_ntvRS[nRS].bBBoxAllAboveUpper = TRUE ;
			m_ntvRS[nRS].bBBoxAllBelowLower = TRUE ;
			m_ntvRS[nRS].bBBoxAllBehindNear = TRUE ;

			for (i = 0 ; i < 8 ; i ++)
			{
				if (m_ntvRS[nRS].bBBoxRightOfLeftFrustrumPlane[i])
					m_ntvRS[nRS].bBBoxAllLeftOfLeft = FALSE ;
				if (m_ntvRS[nRS].bBBoxLeftOfRightFrustrumPlane[i])
					m_ntvRS[nRS].bBBoxAllRightOfRight = FALSE ;
				if (m_ntvRS[nRS].bBBoxBelowUpperFrustrumPlane[i])
					m_ntvRS[nRS].bBBoxAllAboveUpper = FALSE ;
				if (m_ntvRS[nRS].bBBoxAboveLowerFrustrumPlane[i])
					m_ntvRS[nRS].bBBoxAllBelowLower = FALSE ;
				if (m_ntvRS[nRS].bBBoxInFrontOfNearFrustrumPlane[i])
					m_ntvRS[nRS].bBBoxAllBehindNear = FALSE ;
			}
			
			m_ntvRS[nRS].bVisible = TRUE ;

			if (   m_ntvRS[nRS].bBBoxAllLeftOfLeft
				|| m_ntvRS[nRS].bBBoxAllRightOfRight
				|| m_ntvRS[nRS].bBBoxAllAboveUpper
				|| m_ntvRS[nRS].bBBoxAllBelowLower
				|| m_ntvRS[nRS].bBBoxAllBehindNear)
				m_ntvRS[nRS].bVisible = FALSE ;
		}*/

/*
m_matTransform is the view matrix but I must admit I should have found 
a
better name!

Laury MICHEL

"Well, it all started the day before today.  I remember it just like it 
was
yesturday."
  --Moleman from Sam & Max Hit The Road


-----Message d'origine-----
De : Dominic Morris [mailto:dominicmorris2@yahoo.com]
Envoye : lundi 26 mars 2001 16:46
A : Laury Michel
Objet : RE: how to get view frustrum planes


Laury,

thanks very much for this! is m_matTransform the
object's world matrix, or is it the view matrix, or is
it both multiplied together!?

thanks again,
dom

--- Laury Michel <michel@montecristogames.com> wrote:
> The following works fine for me!
>
> void Camera::ComputeFrustum()
> {
>   D3DXMATRIX matClip;
>   D3DXMatrixMultiply(&matClip, &m_matTransform,
> &m_matProjection);
>
> 	// Extract the RIGHT clipping plane
> 	m_frustumRight=D3DXPLANE(
>     matClip._14 - matClip._11,
>     matClip._24 - matClip._21,
>     matClip._34 - matClip._31,
>     matClip._44 - matClip._41);
>
>   // Normalize it
>   D3DXPlaneNormalize(&m_frustumRight,
> &m_frustumRight);
>
> 	// Extract the LEFT clipping plane
> 	m_frustumLeft=D3DXPLANE(
>     matClip._14 + matClip._11,
>     matClip._24 + matClip._21,
>     matClip._34 + matClip._31,
>     matClip._44 + matClip._41);
>
>   // Normalize it
>   D3DXPlaneNormalize(&m_frustumLeft,
> &m_frustumLeft);
>
> 	// Extract the BOTTOM clipping plane
> 	m_frustumBottom=D3DXPLANE(
>     matClip._14 + matClip._12,
>     matClip._24 + matClip._22,
>     matClip._34 + matClip._32,
>     matClip._44 + matClip._42);
>
>   // Normalize it
>   D3DXPlaneNormalize(&m_frustumBottom,
> &m_frustumBottom);
>
> 	// Extract the TOP clipping plane
> 	m_frustumTop=D3DXPLANE(
>     matClip._14 - matClip._12,
>     matClip._24 - matClip._22,
>     matClip._34 - matClip._32,
>     matClip._44 - matClip._42);
>
>   // Normalize it
>   D3DXPlaneNormalize(&m_frustumTop, &m_frustumTop);
>
> 	// Extract the FAR clipping plane
> 	m_frustumFar=D3DXPLANE(
>     matClip._14 - matClip._13,
>     matClip._24 - matClip._23,
>     matClip._34 - matClip._33,
>     matClip._44 - matClip._43);
>
>   // Normalize it
>   D3DXPlaneNormalize(&m_frustumFar, &m_frustumFar);
>
> 	// Extract the NEAR clipping plane.  This is last
> on purpose (see
> pointinfrustum() for reason)
> 	m_frustumNear=D3DXPLANE(
>     matClip._14 + matClip._13,
>     matClip._24 + matClip._23,
>     matClip._34 + matClip._33,
>     matClip._44 + matClip._43);
>
>   // Normalize it
>   D3DXPlaneNormalize(&m_frustumNear,
> &m_frustumNear);
> }
*/


	//-----------------------------------------------
	//  See if this node is in the view frustrum
	//-----------------------------------------------
		D3DXMATRIX matView ;		
		matView = D3DXMATRIX(pCam->m_matView) ;

		for (int nRS = 0 ; nRS < m_nRSs ; nRS ++)
		{
			D3DXVECTOR3 v[8] ;

			int i ;
			D3DXVECTOR4 v4[8] ;

			for (i = 0 ; i < 8 ; i ++)
			{
				v[i] = m_ntvRS[nRS].vBBox[i] ;
				D3DXVec3TransformCoord(&v[i], &v[i], &m_matWorld) ;
				D3DXVec3TransformCoord(&v[i], &v[i], &matView) ;
				D3DXVec3Transform(&v4[i], &v[i], pmatProj) ;
				
				m_ntvRS[nRS].v4[i] = v4[i] ;
				m_ntvRS[nRS].nOut[i] = 0 ;
			}

			m_ntvRS[nRS].bVisible = TRUE ;
			int t;
			t = 0;
			for ( i = 0; i < 8; i++ )
				if (v4[i].z < 0)
				{
					m_ntvRS[nRS].nOut[i] += 1 ;
					t++ ;
				}
			if ( t >= 8 ) m_ntvRS[nRS].bVisible = FALSE ;

			t = 0;
			for ( i = 0; i < 8; i++ )
				if (v4[i].x > v4[i].w)
				{
					m_ntvRS[nRS].nOut[i] += 2 ;
					t++ ;
				}
			if ( t >= 8 ) m_ntvRS[nRS].bVisible = FALSE ;

			t = 0;
			for ( i = 0; i < 8; i++ )
				if ( v4[i].x < -v4[i].w )
				{
					m_ntvRS[nRS].nOut[i] += 4 ;
					t++ ;
				}
			if ( t >= 8 ) m_ntvRS[nRS].bVisible = FALSE ;

			t = 0;
			for ( i = 0; i < 8; i++ )
				if ( v4[i].y > v4[i].w )
				{
					m_ntvRS[nRS].nOut[i] += 8 ;
					t++;
				}
			if ( t >= 8 ) m_ntvRS[nRS].bVisible = FALSE ;

			t = 0;
			for ( i = 0; i < 8; i++ )
				if ( v4[i].y < -v4[i].w )
				{
					m_ntvRS[nRS].nOut[i] += 16 ;
					t++;
				}
			if ( t >= 8 ) m_ntvRS[nRS].bVisible = FALSE ;

		}

	}

/*
 *
 * D3DFrame Event Hooks. Maintain the device-dependent D3D VBs and IBs, and D3DX Mesh and PMesh Layers.
 *
 */
	HRESULT CProceduralRenderObject::RestoreDeviceObjects(LPDIRECT3D8 pD3D, LPDIRECT3DDEVICE8 pDev)
	{
		HRESULT hr ;

		if ((hr = MakeMesh_PMesh(pD3D, pDev)) != S_OK)
		{
			Msg("CProceduralRenderObject::RestoreDeviceObjects: MakeMesh_PMesh(...) != S_OK") ;
			return hr ;
		}

		return hr ;
	}
	HRESULT	CProceduralRenderObject::InvalidateDeviceObjects()
	{
		for (int i = 0 ; i < m_nRSs ; i ++)
		{
			if (m_ntvRS[i].pMesh)
			{
				m_ntvRS[i].pMesh->Release() ;
				m_ntvRS[i].pMesh = NULL ;
			}
		}

		return S_OK ;
	}

/*
 *
 * Render Methods.
 *
 */
	HRESULT CProceduralRenderObject::Render(LPDIRECT3DDEVICE8 pDev, CTextures *pTex, unsigned long *pulPolyCount, BOOL bInternalUseWorldMatrix)
	{
		if (bInternalUseWorldMatrix)
			pDev->SetTransform(D3DTS_WORLD, &m_matWorld) ;

		for (int i = 0 ; i < m_nRSs ; i ++)
		{
			LPDIRECT3DVERTEXBUFFER8 pVB ;
			LPDIRECT3DINDEXBUFFER8 pIB ;

			m_ntvRS[i].pMesh->GetVertexBuffer(&pVB) ;
			m_ntvRS[i].pMesh->GetIndexBuffer(&pIB) ;

			if (m_dwFVF == MYFVF_UNCOLOREDVERTEX)
				pDev->SetStreamSource(0, pVB, sizeof(UNCOLOREDVERTEX)) ;

			if (m_dwFVF == MYFVF_COLOREDVERTEX)
				pDev->SetStreamSource(0, pVB, sizeof(COLOREDVERTEX)) ;

			if (m_dwFVF == MYFVF_COLOREDVERTEXWITHNORMAL)
				pDev->SetStreamSource(0, pVB, sizeof(COLOREDVERTEXWITHNORMAL)) ;

			pDev->SetIndices(pIB, 0) ;

			pDev->SetVertexShader(m_dwFVF) ;
			pDev->SetTexture(0, pTex->m_pTex[m_ntvRS[i].ndxTex]) ;
			
		//
		// Multiple Texturing Experiment. Fails with COLOREDVERTEXWITHNORMAL
		//
			/*pDev->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_MODULATE);
			pDev->SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
			pDev->SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_CURRENT);
			pDev->SetTexture(1, pTex->m_pTex[GROUND_TEX_START + 0]) ;*/

            pDev->SetMaterial(&m_ntvRS[i].mtrlMaterial) ;
			
			pDev->DrawIndexedPrimitive(
										D3DPT_TRIANGLELIST,
										0,
										m_ntvRS[i].dwNumVertices,
										0,
										m_ntvRS[i].dwNumIndices / 3) ;
			
			pVB->Release() ;
			pIB->Release() ;

			*pulPolyCount += m_ntvRS[i].dwNumIndices / 3 ;
		}
		return S_OK ;
	}
