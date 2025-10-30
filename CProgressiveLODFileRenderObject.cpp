#include "CProgressiveLODFileRenderObject.h"

/*
 *
 * Construction / Destruction:
 *
 */
	CProgressiveLODFileRenderObject::CProgressiveLODFileRenderObject()
	{
		m_dwFVF = 0 ;
		m_pPMesh = NULL ;
		m_mtrlMeshMaterials = NULL ;
		m_dwNumMaterials = 0L ;
		m_pAdjacencyBuffer = NULL ;
		m_szFile[0] = '\x0' ;

		m_vBBoxMin = D3DXVECTOR3(0, 0, 0) ;
		m_vBBoxMax = D3DXVECTOR3(0, 0, 0) ;
		m_vCenter = D3DXVECTOR3(0, 0, 0) ;
		D3DXMatrixIdentity(&m_matWorld) ;	
	}
	CProgressiveLODFileRenderObject::~CProgressiveLODFileRenderObject()
	{
		InvalidateDeviceObjects() ;
	}

/*
 *
 * D3DX Mesh and PMesh Layer:
 *
 */
	HRESULT CProgressiveLODFileRenderObject::MakeMesh_PMesh(LPDIRECT3D8 pD3D, LPDIRECT3DDEVICE8 pDev)
	{
		LPDIRECT3DVERTEXBUFFER8 pVertexBuffer = NULL ;
		HRESULT	  	 hr ;
		LPD3DXMESH   pMesh ;
		LPD3DXMESH   pTempMesh ;
		LPD3DXBUFFER pD3DXMtrlBuffer ;

	//
	// Load the mesh from the specified file:
	//
		if (FAILED(hr = D3DXLoadMeshFromX(m_szFile,
										  D3DXMESH_MANAGED,
										  pDev,
										  &m_pAdjacencyBuffer,
										  &pD3DXMtrlBuffer,
										  &m_dwNumMaterials,
										  &pMesh)))
		{
			Msg("CProgressiveLODFileRenderObject::MakeMesh_PMesh: FAILED(D3DXLoadMeshFromX(...)) == TRUE") ;
			return hr ;
		}

		if (FAILED(hr = D3DXValidMesh(pMesh, (DWORD*)m_pAdjacencyBuffer->GetBufferPointer())))
		{
			Msg("CProgressiveLODFileRenderObject::MakeMesh_PMesh: FAILED(D3DXValidMesh(...)) == TRUE") ;

			SAFE_RELEASE(m_pAdjacencyBuffer) ;
			SAFE_RELEASE(pD3DXMtrlBuffer) ;
			SAFE_RELEASE(pMesh) ;
			m_dwNumMaterials = 0L ;
			return E_FAIL ;
		}

	//
	// Allocate a material array:
	//
		D3DXMATERIAL* d3dxMaterials = (D3DXMATERIAL*)pD3DXMtrlBuffer->GetBufferPointer() ;
		m_mtrlMeshMaterials = new D3DMATERIAL8[m_dwNumMaterials] ;

	//
	// Copy the materials:
	//
		for (DWORD i = 0 ; i < m_dwNumMaterials ; i++)
		{
			m_mtrlMeshMaterials[i] = d3dxMaterials[i].MatD3D ;
			m_mtrlMeshMaterials[i].Ambient = m_mtrlMeshMaterials[i].Diffuse ;
		}
		pD3DXMtrlBuffer->Release() ;

	//
	// Clone mesh to ensure correct FVF:
	//
		if (pMesh->GetFVF() != m_dwFVF)
		{
			if (FAILED(hr = pMesh->CloneMeshFVF(D3DXMESH_SYSTEMMEM,
												m_dwFVF, 
												pDev,
												&pTempMesh)))
			{
				Msg("CProgressiveLODFileRenderObject::MakeMesh_PMesh: FAILED(CloneMeshFVF(...)) == TRUE") ;
				return hr ;
			}

			if (!(pMesh->GetFVF() & D3DFVF_NORMAL))
			{
				D3DXComputeNormals(pTempMesh) ;
			}

			pMesh->Release() ;
			pMesh = pTempMesh ;
		}

	//
	// Make progressive mesh:
	//
		hr = D3DXGeneratePMesh(pMesh, (DWORD*)m_pAdjacencyBuffer->GetBufferPointer(),
							   NULL, NULL, 1, D3DXMESHSIMP_VERTEX, &m_pPMesh) ;
		pMesh->Release() ;
		if(FAILED(hr))
		{
			Msg("CProgressiveLODFileRenderObject::MakeMesh_PMesh: FAILED(D3DXGeneratePMesh(...)) == TRUE") ;
			return hr ;
		}

		m_pPMesh->SetNumVertices(0xffffffff) ;

	//
	// Get meta-data:
	//
		// TODO...

		return S_OK ;
	}

/*
 *
 * Meta data:
 *
 */
	CProgressiveLODFileRenderObject::ProjectBBox()
	{
		// TODO...
	}

/*
 *
 * D3DFrame Event Hooks. Maintain the device-dependent D3D VBs and IBs, and D3DX Mesh and PMesh Layers.
 *
 */
	HRESULT CProgressiveLODFileRenderObject::RestoreDeviceObjects(LPDIRECT3D8	pD3D, LPDIRECT3DDEVICE8 pDev)
	{
		HRESULT hr ;

		if ((hr = MakeMesh_PMesh(pD3D, pDev)) != S_OK)
			Msg("CProgressiveLODFileRenderObject::RestoreDeviceObjects: MakeMesh_PMesh(...) != S_OK") ;

		return hr ;
	}
	HRESULT	CProgressiveLODFileRenderObject::InvalidateDeviceObjects()
	{
		SAFE_RELEASE(m_pPMesh) ;
		SAFE_RELEASE(m_pAdjacencyBuffer) ;
		SAFE_DELETE_ARRAY(m_mtrlMeshMaterials) ;
		m_dwNumMaterials = 0L ;

		return S_OK ;
	}

/*
 *
 * Render Methods.
 *
 */
	HRESULT CProgressiveLODFileRenderObject::Render(LPDIRECT3DDEVICE8 pDev, CTextures *pTex, unsigned long *pulPolyCount)
	{
		pDev->SetTransform(D3DTS_WORLD, &m_matWorld) ;

        if (m_pPMesh)
        {
            for (DWORD i = 0 ; i < m_dwNumMaterials ; i++)
            {
                pDev->SetMaterial(&m_mtrlMeshMaterials[i]) ;
                pDev->SetTexture(0, pTex->m_pTex[TRACK_TEX_START + 0]) ;
                m_pPMesh->DrawSubset(i) ;
            }
        }

		return S_OK ;
	}
