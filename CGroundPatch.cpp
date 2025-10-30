#include "CGroundPatch.h"

/*
 *
 * Construction / Destruction:
 *
 */
	CGroundPatch::CGroundPatch(LPD3DXVECTOR3 pvTL, float fWidth, float fDepth, float *pfHeightmap, unsigned long ulNextRowHeightmapDelta, unsigned long ulMaxExtent)
	{
		int nCurLODPatchSQ = PATCH_MAX_LOD_SQ ;

		for (int i = 0 ; i < PATCH_MAX_LOD_LEVELS ; i ++)
		{
			m_pPatchLOD[i] = NULL ;
			m_pPatchLOD[i] = new CProceduralRenderObject ;
			if (!m_pPatchLOD[i])
				Msg("CGroundPatch::CGroundPatch: new CProceduralRenderObject == NULL") ;

			m_pPatchLOD[i]->m_dwFVF = MYFVF_UNCOLOREDVERTEX ;
			m_pPatchLOD[i]->m_nRSs = 1 ;
	
			CreateFastPatch(nCurLODPatchSQ, pvTL, fWidth, fDepth, m_pPatchLOD[i], pfHeightmap, ulNextRowHeightmapDelta, ulMaxExtent) ;
			
			nCurLODPatchSQ /= 2 ;
		}
	}
	CGroundPatch::~CGroundPatch()
	{
		for (int i = 0 ; i < PATCH_MAX_LOD_LEVELS ; i ++)
			SAFE_DELETE(m_pPatchLOD[i]) ;
	}

/*
 *
 * Terrain Generator.
 *
 */
	HRESULT CGroundPatch::CreateFastPatch(int nPatchSQ, LPD3DXVECTOR3 pvTL, float fWidth, float fDepth, CProceduralRenderObject *pRO, float *pfHeightmap, unsigned long ulNextRowHeightmapDelta, unsigned long ulMaxExtent)
	{
		unsigned nVerts = (nPatchSQ +1) * (nPatchSQ +1) ;
		unsigned nQuads = nPatchSQ * nPatchSQ ;
		
	//
	// Allocate memory for vertices and indices:
	//
		pRO->m_ntvRS[0].ndxTex = GROUND_TEX_START + 1 ;
		pRO->m_ntvRS[0].dwNumVertices = nVerts ;
		pRO->m_ntvRS[0].dwNumIndices = nQuads * 2 * 3 ;
		if (pRO->m_dwFVF == MYFVF_COLOREDVERTEX)
		{
			pRO->m_ntvRS[0].pLitVertices = new COLOREDVERTEX[pRO->m_ntvRS[0].dwNumVertices] ;
			if (!pRO->m_ntvRS[0].pLitVertices)
			{
				Msg("CGroundPatch::CreateFastPatch: new pLitVertices... == NULL") ;
				return E_FAIL ;
			}
		}
		else
		{
			pRO->m_ntvRS[0].pUnlitVertices = new UNCOLOREDVERTEX[pRO->m_ntvRS[0].dwNumVertices] ;
			if (!pRO->m_ntvRS[0].pUnlitVertices)
			{
				Msg("CGroundPatch::CreateFastPatch: new pUnlitVertices... == NULL") ;
				return E_FAIL ;
			}
		}
		pRO->m_ntvRS[0].pIndices = new WORD[pRO->m_ntvRS[0].dwNumIndices] ;
		if (!pRO->m_ntvRS[0].pIndices)
		{
			Msg("CGroundPatch::CreateFastPatch: new pIndices... == NULL") ;
			return E_FAIL ;
		}

	//
	// Build list of distinct vertices:
	//
		int   nX = 0, nY = 0 ;
		float fX, fY ;
		for (unsigned nVert = 0 ; nVert < nVerts ; nVert ++)
		{
			float r = 255, g = 255, b = 255 ;

			int nHeightmapDelta = PATCH_MAX_LOD_SQ / nPatchSQ ;

			if (nVert % (nPatchSQ +1) == 0)
			{
				nX = 0 ;
				if (nVert > 0)
				{
					nY++ ;
					// drop down one row in the heightmap:
					pfHeightmap += (ulNextRowHeightmapDelta + (ulMaxExtent * (nHeightmapDelta-1)) ) ;
				}
			}
			else
				nX++ ;

			fX = (float)nX / (float)nPatchSQ ;
			fY = (float)nY / (float)nPatchSQ ;

			if (pRO->m_dwFVF == MYFVF_COLOREDVERTEX)
			{
				pRO->m_ntvRS[0].pLitVertices[nVert].x   = pvTL->x + fX * fWidth ;
				pRO->m_ntvRS[0].pLitVertices[nVert].y   = *pfHeightmap ;
				pRO->m_ntvRS[0].pLitVertices[nVert].z   = pvTL->z + fY * fDepth ;
				pRO->m_ntvRS[0].pLitVertices[nVert].tu1 = fX * 10 ;
				pRO->m_ntvRS[0].pLitVertices[nVert].tv1 = fY * 10 ;
				pRO->m_ntvRS[0].pLitVertices[nVert].color = D3DCOLOR_ARGB(0, (int)r, (int)g, (int)b) ;
				pRO->m_ntvRS[0].pLitVertices[nVert].specular = D3DCOLOR_ARGB(0, 0, 0, 0) ;
			}
			else
			{
				pRO->m_ntvRS[0].pUnlitVertices[nVert].x   = pvTL->x + fX * fWidth ;
				pRO->m_ntvRS[0].pUnlitVertices[nVert].y   = *pfHeightmap ;
				pRO->m_ntvRS[0].pUnlitVertices[nVert].z   = pvTL->z + fY * fDepth ;
				pRO->m_ntvRS[0].pUnlitVertices[nVert].tu1 = fX * 10 ;
				pRO->m_ntvRS[0].pUnlitVertices[nVert].tv1 = fY * 10 ;
			}

			if (nHeightmapDelta > 1)
			{
				// we need to be +*one* over the vertex in the code above, in order
				// to drop one full row correctly. this ensures that we are exactly
				// one over, when we're striding > 1:
				if ((nVert+1) % (nPatchSQ+1) == 0)
					pfHeightmap ++ ;
				else
					pfHeightmap += nHeightmapDelta ;
			}
			else
				pfHeightmap += nHeightmapDelta ;
		}

	//
	// Build list of indices:
	//
		DWORD nIndices = 0 ;
		for (int nRow = 0 ; nRow <= nPatchSQ ; nRow ++)
		{
			nVert = nRow * (nPatchSQ +1) ;

			for (int nCol = 0 ; nCol < nPatchSQ ; nCol ++)
			{
				WORD ndx1, ndx2, ndx3 ;
				
				if (nRow != nPatchSQ)
				{
					ndx1 = nVert ;
					ndx2 = nVert + 1 ;
					ndx3 = nVert + nPatchSQ + 1 ;
					pRO->m_ntvRS[0].pIndices[nIndices++] = ndx1 ;
					pRO->m_ntvRS[0].pIndices[nIndices++] = ndx2 ;
					pRO->m_ntvRS[0].pIndices[nIndices++] = ndx3 ;
				}
				if (nRow != 0)
				{
					ndx1 = nVert ;
					ndx2 = nVert + 1 ;
					ndx3 = nVert + 1 - nPatchSQ - 1 ;
					pRO->m_ntvRS[0].pIndices[nIndices++] = ndx3 ;
					pRO->m_ntvRS[0].pIndices[nIndices++] = ndx2 ;
					pRO->m_ntvRS[0].pIndices[nIndices++] = ndx1 ;
				}

				nVert++ ;
			}
		}

		return S_OK ;
	}

/*
 *
 * D3DFrame Event Hooks.
 *
 */
	HRESULT CGroundPatch::RestoreDeviceObjects(LPDIRECT3D8 pD3D, LPDIRECT3DDEVICE8 pDev)
	{
		for (int i = 0 ; i < PATCH_MAX_LOD_LEVELS ; i ++)
			if (m_pPatchLOD[i])
				if (FAILED(m_pPatchLOD[i]->RestoreDeviceObjects(pD3D, pDev)))
					return E_FAIL ;
		
		return S_OK ;
	}
	HRESULT	CGroundPatch::InvalidateDeviceObjects()
	{
		for (int i = 0 ; i < PATCH_MAX_LOD_LEVELS ; i ++)
			if (m_pPatchLOD[i])
				m_pPatchLOD[i]->InvalidateDeviceObjects() ;

		return S_OK ;
	}
	HRESULT CGroundPatch::Render(LPDIRECT3DDEVICE8 pDev, CTextures *pTex, unsigned long *pulPolyCount, int nLOD)	
	{
		if (m_pPatchLOD[nLOD])
			m_pPatchLOD[nLOD]->Render(pDev, pTex, pulPolyCount, TRUE) ;

		return S_OK ;
	}
	HRESULT CGroundPatch::FrameMove(LPDIRECT3DDEVICE8 pDev, CUserInput *pInput, float fFPS)
	{
		return S_OK ;
	}
