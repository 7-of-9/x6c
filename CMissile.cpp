/*
 *
 * x6
 * CMissile.cpp
 *
 * Manages the fighters' projectile weapons.
 *
 */

#include <stdio.h>

#include ".\D3DFrame\D3DApp.h"
#include ".\D3DFrame\D3DUtil.h"
#include ".\D3DFrame\D3DMath.h"

#include "CMissile.h"

#include "CollisionDetectorA.h"

/*
 *
 * Constructor / Destructors.
 *
 */
	CMissile::CMissile(D3DVECTOR *pvCenter, D3DVECTOR *pvVelocity, float r, float g, float b, float a)
	{
		m_bLoose = FALSE ;

		m_dwFVF = D3DFVF_LVERTEX ;
		OneTimeInit() ;
		
	//
	// Create a suitable material for the object:
	//
		ZeroMemory(&m_mtrMissile, sizeof(D3DMATERIAL7)) ;
	    D3DUtil_InitMaterial(m_mtrMissile, r, g, b, a) ;
		
	//
	// make geom.
	//
		char szFile[256] ;
		float s ;
		strcpy(szFile, "..\\mod1\\sphere0.x") ;
		s = 0.1f ;
		if (InitFromXFile(szFile, r, g, b, a) != S_OK)
		{
			Msg("err: CMissile::CMissile() (0)") ;
			//return S_FALSE ;
		}
		Scale(s, FALSE) ;

		if (IndexToList() != S_OK)
			Msg("err: CMissile() 1") ;
		if (MakeBoundingSphere() != S_OK)
			Msg("err: CMissile() 2") ;
		MoveTo(pvCenter) ;
		m_vVelocity = *pvVelocity ;
	}

	CMissile::~CMissile()
	{
		Release() ;
	}
/*
 *
 */
	void CMissile::ReleaseMissile()
	{
		Release() ;
		OneTimeInit() ;
	}
/*
 */
	void CMissile::MoveTo(D3DVECTOR *vNewCenter)
	{
		float dx = vCenter.x - vNewCenter->x ;
		float dy = vCenter.y - vNewCenter->y ;
		float dz = vCenter.z - vNewCenter->z ;
		
		Translate(-dx, -dy, -dz, FALSE, TRUE, TRUE, TRUE) ;
	}
/*
 *
 * Move the bomb.
 *
 */
	void CMissile::FrameMove(
								LPDIRECT3DDEVICE7 pDev,
								float fps,
								CTrack *t
				 		    )
	{
		Translate(m_vVelocity.x * (60 / fps),
				  m_vVelocity.y * (60 / fps),
				  m_vVelocity.z * (60 / fps),
				  FALSE, TRUE, TRUE, TRUE) ;
		
		D3DVECTOR v = t->vFlightPathPoints[t->GetNearestFPPndx(&vCenter)] ;
		if ((float)fabs(Magnitude(v - vCenter)) > 40.0f)
			m_bLoose = FALSE ;
	}

/*
 *
 */
	void CMissile::Render(
							LPDIRECT3DDEVICE7 pDev,
							LPDIRECTDRAWSURFACE7 *pTex,
							unsigned long *pnRenderedPolys,
							BOOL bShowBSs,
							BOOL bShowAABBs
				 		 )
	{
		pDev->SetMaterial(&m_mtrMissile) ;
		pDev->SetRenderState(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE) ;
		pDev->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE) ;
		RenderOptimal(pDev, pTex) ;
		*pnRenderedPolys += GetTriangleCount() ;
	}

/*
 *
 * Loads vertex data from the specified .X file, and moves the data into
 * CRenderObject's members.
 *
 */
	HRESULT CMissile::InitFromXFile(char *szFile, float r, float g, float b, float a)
	{

	//
	// Load X file using D3D framework:
	//
		CD3DFile* pXFile = new CD3DFile() ;
		if (FAILED(pXFile->Load(szFile)))
		{
			Msg("Error loading specified X file") ;
			return E_FAIL ;
		}
	//
	// Move data from CD3DFile to CRenderObject's X4LTs.
	//
		pXFile->EnumObjects(CMissile__MoveFileObjectDataCB, NULL, (VOID*)this) ;
		SAFE_DELETE (pXFile) ;
		GetBoundaries(FALSE) ;

		return S_OK ;
	}

BOOL CMissile__MoveFileObjectDataCB( CD3DFileObject* pObject,
										 D3DMATRIX* pmat,
										 VOID* pContext)
{
    D3DVERTEX* pVertices;
    DWORD      dwNumVertices;
	DWORD  	   dwNumIndices = 0 ;
	WORD	 * pIndices = NULL ;

    if( SUCCEEDED( pObject->GetMeshGeometry( &pVertices, &dwNumVertices, 
                                             &pIndices, &dwNumIndices) ) )
    {
		//char sz[256] ;
		//sprintf (sz, "enum\nv:%lu (%x)\ni: %lu (%x)", (unsigned long)dwNumVertices, pVertices, (unsigned long)dwNumIndices, pIndices) ;
		//MessageBox(NULL, sz, "", MB_OK) ;
		for (unsigned i = 0 ; i < dwNumIndices ; i += 3)
		{
			D3DVERTEX v[3] ;
			ZeroMemory (&v[0], sizeof(D3DVERTEX) * 3) ;
			for (int j = 0 ; j < 3 ; j ++)
			{
				memcpy ((D3DVERTEX*)&(v[j]),
						(D3DVERTEX*)(pVertices + pIndices[i+j]),
						 sizeof(D3DVERTEX)) ;
			}
			D3DCOLOR c[3], s[3] ;
			c[0] = c[1] = c[2] =
			s[0] = s[1] = s[2] =
			D3DRGBA(((CMissile*)pContext)->m_mtrMissile.dcvDiffuse.r,
				    ((CMissile*)pContext)->m_mtrMissile.dcvDiffuse.g,
				    ((CMissile*)pContext)->m_mtrMissile.dcvDiffuse.b,
				    ((CMissile*)pContext)->m_mtrMissile.dcvDiffuse.a) ;

			((CMissile*)pContext)->AddTriangle(v, c, s, -1, TRUE) ;
		}
    }
    // Keep enumerating file objects
    return FALSE;
}

