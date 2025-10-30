/*
 *
 * x6
 * CTrackObject.cpp
 *
 * Maintains track-based 3d objects.
 *
 */

#include <stdio.h>

#include ".\D3DFrame\D3DApp.h"
#include ".\D3DFrame\D3DUtil.h"
#include ".\D3DFrame\D3DMath.h"

#include "CTrackObject.h"

/*
 *
 * Constructor / Destructors.
 *
 */
	CTrackObject::CTrackObject(int type)
	{
		m_dwFVF = MYFVF_HWVERTEX ;
		OneTimeInit() ;
		m_nType = type ;		
		m_bActive = TRUE ;
	}
	CTrackObject::~CTrackObject()
	{
		Release() ;
	}
/*
 *
 * Allows re-loading of the class with new data.
 *
 */
	void CTrackObject::ReleaseTrackObject()
	{
		Release() ;
		OneTimeInit() ;
	}

/*
 *
 */
	HRESULT CTrackObject::Init(D3DVECTOR *pvCenter)
	{
		char szFile[256] ;
		float s, r, g, b ;

		if (m_nType == 2)
		{
			strcpy(szFile, "..\\mod1\\dolphin.x") ;
			s = 0.01f ;

			r = 0.0f ;
			g = 1.0f ;
			b = 0.0f ;
		}
		if (m_nType == 1)
		{
			strcpy(szFile, "..\\mod1\\teapot.x") ;
			s = 3.0f ;

			r = 1.00f ;
			g = 0.00f ;
			b = 0.00f ;
		}
		if (m_nType == 0)
		{
			strcpy(szFile, "..\\mod1\\cherry.x") ;
			s = 0.19f ;

			r = 1.0f ;
			g = 0.5f ;
			b = 0.9f ;
		}

		if (InitFromXFile(szFile, r, g, b, 1.00f) != S_OK)
		{
			Msg("err: CTrackObject::Init() (0)") ;
			return S_FALSE ;
		}
		Scale(s, FALSE) ;
		if (IndexToList() != S_OK)
		{
			Msg("err: CTrackObject::Init() (1)") ;
			return S_FALSE ;
		}		
		if (MakeBoundingSphere() != S_OK)
		{
			Msg("err: CTrackObject::Init() (2)") ;
			return S_FALSE ;
		}
		MoveTo(pvCenter) ;
		m_fCurRot = 0.0f ;

		return S_OK ;
	}
	
/*
 */
	void CTrackObject::FrameMove(
									LPDIRECT3DDEVICE7 pDev,
									float fps
					 		    )
	{
		//RotateX(vCenter, 5.0f * (60.0f / fps), TRUE) ;
		//RotateY(vCenter, 3.0f * (60.0f / fps), TRUE) ;
		//RotateZ(vCenter, 1.0f * (60.0f / fps), TRUE) ;
	}

/*
 *
 * Render the track object.
 *
 */
	void CTrackObject::Render(
								LPDIRECT3DDEVICE7 pDev,
								LPDIRECTDRAWSURFACE7 *pTex,
								float fps,
								unsigned long *pnRenderedPolys,
								BOOL bShowBSs,
								BOOL bShowAABBs,
								float fCurCamRollAngle,
								BOOL bMaintainInternalCamera
				 			 )
	{
		if (!m_bActive)
			return ;

		D3DMATRIX m, m0, m1, m2, matOldWorld ;
		
		// save old w. mat.
		pDev->GetTransform(D3DTRANSFORMSTATE_WORLD, &matOldWorld) ;

		m_fCurRot += (4.0f * (60 / fps)) ;
		if (m_fCurRot >= 360.0f)
			m_fCurRot = 0.0f ;

		// if no larger rot. is happening, then this is ok.
		if (!bMaintainInternalCamera)
		{
			m = matOldWorld ;
			D3DUtil_SetTranslateMatrix (m0, -vCenter.x, -vCenter.y, -vCenter.z) ;
			D3DUtil_SetRotateYMatrix(m1, m_fCurRot * g_DEGTORAD) ;
			D3DUtil_SetTranslateMatrix (m2, +vCenter.x, +vCenter.y, +vCenter.z) ;
			D3DMath_MatrixMultiply(m, m, m0) ;
			D3DMath_MatrixMultiply(m, m, m1) ;
			D3DMath_MatrixMultiply(m, m, m2) ;
		}
		// if not, then we must apply the smaller rot. first.
		else
		{
			D3DUtil_SetIdentityMatrix(m) ;
			//small rot first...
			D3DUtil_SetTranslateMatrix(m0, -vCenter.x, -vCenter.y, -vCenter.z) ;
			D3DUtil_SetRotateYMatrix(m1, m_fCurRot * g_DEGTORAD) ;
			D3DUtil_SetTranslateMatrix(m2, +vCenter.x, +vCenter.y, +vCenter.z) ;
			D3DMath_MatrixMultiply(m, m, m0) ;
			D3DMath_MatrixMultiply(m, m, m1) ;
			D3DMath_MatrixMultiply(m, m, m2) ;
			//then bigger one.
			D3DMath_MatrixMultiply(m, m, matOldWorld) ;
		}

		// do our w. mat. rot'd drawing.
		pDev->SetTransform(D3DTRANSFORMSTATE_WORLD, &m) ;
		pDev->SetMaterial(&m_mtrObject) ;
		pDev->SetRenderState(D3DRENDERSTATE_CULLMODE, D3DCULL_CCW) ;
		pDev->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE) ;
		RenderOptimal(pDev, pTex) ;
		pDev->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE) ;
		(*pnRenderedPolys) += GetTriangleCount() ;

	    // restore old w. mat.
		pDev->SetTransform(D3DTRANSFORMSTATE_WORLD, &matOldWorld) ;

				
		
			//pDev->SetRenderState(D3DRENDERSTATE_AMBIENT, 0xffffffff) ;
				/*pDev->SetRenderState(D3DRENDERSTATE_LIGHTING, FALSE) ;
				D3DVECTOR v[36];
				GetAABB (&v[0]) ;
				float m_fShieldLevel = 1.0f ;
				for (int k = 0 ; k < 36 ; k += 3)
				{
					D3DLVERTEX vs [3] ;

					vs[0] = D3DLVERTEX(v[k],   D3DRGBA (1.0f - m_fShieldLevel,
													m_fShieldLevel,
													0, 0.2), D3DRGB(0,0,0), 0, 0);
					vs[1] = D3DLVERTEX(v[k+1], D3DRGBA (1.0f - m_fShieldLevel,
													m_fShieldLevel,
													0, 0.2), D3DRGB(0,0,0), 0, 0) ;
					vs[2] = D3DLVERTEX(v[k+2], D3DRGBA (1.0f - m_fShieldLevel,
													m_fShieldLevel,
													0, 0.2), D3DRGB(0,0,0), 0, 0) ;

					pDev->DrawPrimitive (D3DPT_TRIANGLELIST, D3DFVF_LVERTEX, vs, 3, 0) ;
				}
				pDev->SetRenderState (D3DRENDERSTATE_CULLMODE, D3DCULL_NONE) ;
				pDev->SetRenderState(D3DRENDERSTATE_LIGHTING, TRUE) ;*/
	}

/*
 */
	void CTrackObject::MoveTo(D3DVECTOR *vNewCenter)
	{
		float dx = vCenter.x - vNewCenter->x ;
		float dy = vCenter.y - vNewCenter->y ;
		float dz = vCenter.z - vNewCenter->z ;
		
		Translate(-dx, -dy, -dz, FALSE, TRUE, TRUE, TRUE) ;
	}

/*
 *
 */
/*	BOOL CTrackObject::DetectFighterCollision(
												CFighter *f,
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
		f->GetAABB(vAABB2) ;
		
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
					m_vCD1[0].x = v0[0] ; m_vCD1[0].y = v0[1] ; m_vCD1[0].z = v0[2] ;
					m_vCD1[1].x = v1[0] ; m_vCD1[1].y = v1[1] ; m_vCD1[1].z = v1[2] ;
					m_vCD1[2].x = v2[0] ; m_vCD1[2].y = v2[1] ; m_vCD1[2].z = v2[2] ;
					
					m_vCD2[0].x = u0[0] ; m_vCD2[0].y = u0[1] ; m_vCD2[0].z = u0[2] ;
					m_vCD2[1].x = u1[0] ; m_vCD2[1].y = u1[1] ; m_vCD2[1].z = u1[2] ;
					m_vCD2[2].x = u2[0] ; m_vCD2[2].y = u2[1] ; m_vCD2[2].z = u2[2] ;

					D3DVECTOR v1, v2 ;
					v1 = m_vCD2[2] - m_vCD2[1] ;
					v2 = m_vCD2[2] - m_vCD2[0] ;
					m_vNormalCD2 = Normalize(CrossProduct(v1, v2)) ;
					
					collision = 1 ;
					break ;
				}
			}
		}
		
		return collision ;
	}*/

/*
 *
 * Loads vertex data from the specified .X file, and moves the data into
 * CRenderObject's members.
 *
 */
	HRESULT CTrackObject::InitFromXFile(char *szFile, float r, float g, float b, float a)
	{
	//
	// Create a suitable material for the object:
	//
		ZeroMemory(&m_mtrObject, sizeof(D3DMATERIAL7)) ;
	    D3DUtil_InitMaterial(m_mtrObject, r, g, b, a) ;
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
		pXFile->EnumObjects(CTrackObject__MoveFileObjectDataCB, NULL, (VOID*)this) ;
		SAFE_DELETE (pXFile) ;
		GetBoundaries(FALSE) ;

		return S_OK ;
	}

BOOL CTrackObject__MoveFileObjectDataCB( CD3DFileObject* pObject,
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
			D3DRGBA(((CTrackObject*)pContext)->m_mtrObject.dcvDiffuse.r,
				    ((CTrackObject*)pContext)->m_mtrObject.dcvDiffuse.g,
				    ((CTrackObject*)pContext)->m_mtrObject.dcvDiffuse.b,
				    ((CTrackObject*)pContext)->m_mtrObject.dcvDiffuse.a) ;

			((CTrackObject*)pContext)->AddTriangle(v, c, s, -1, TRUE) ;
		}
    }
    // Keep enumerating file objects
    return FALSE;
}
