/*
 *
 * x6
 * CGround.cpp
 *
 * Handles the terrain.
 *
 */

#include ".\D3DFrame\D3DApp.h"
#include ".\D3DFrame\D3DUtil.h"
#include ".\D3DFrame\D3DMath.h"

#include "CGround.h"

/*
 *
 * Constructors/destructors.
 *
 */
	CGround::CGround()
	{
		m_dwFVF = D3DFVF_LVERTEX ;
		OneTimeInit() ;

		ZeroMemory(&m_mtrMain, sizeof(D3DMATERIAL7)) ;
	    float c = 0.75f ;
		D3DUtil_InitMaterial(m_mtrMain, c, c, c, c) ;
	}
	CGround::~CGround()
	{
		Release() ;
	}

/*
 *
 * Allows re-loading of the class with new data.
 *
 */
	CGround::ReleaseGround()
	{
		Release() ;
		OneTimeInit() ;
	}

/*
 *
 */
	CGround::VaryHeights()
	{
		/*D3DLVERTEX *vert ;
		for (int r = 0 ; r < m_nRenderStates ; r ++)
		{
			vert = m_ntvRS[r].pLitVertices ;
			for (int v = 0 ; v < m_ntvRS[r].dwNumVertices ; v ++)
			{
				vert->y += 50.0f * (v % 2) ;
				vert++;
			}
		}*/
	}

/*
 *
 * Creates a flat textured surface to represent the terrain.
 *
 */
	HRESULT CGround::Create(LPDIRECT3D7 pD3D)
	{
		int n = 4 ;
		//int x = 0, y = 0 ;
		for (int x = 0 ; x < n ; x++)
			for (int y = 0 ; y < n ; y++)
				if (!AddSingleRect (
							   D3DVECTOR((float)(y+0)/(float)n,0,(float)(x+1)/(float)n), 0, 2,
							   D3DVECTOR((float)(y+1)/(float)n,0,(float)(x+1)/(float)n), 2, 2,
							   D3DVECTOR((float)(y+0)/(float)n,0,(float)(x+0)/(float)n), 0, 0,
							   D3DVECTOR((float)(y+1)/(float)n,0,(float)(x+0)/(float)n), 2, 0,
							   GROUND_TEX_START + 1, D3DVECTOR(0,1,0)))
				   return E_FAIL ;
		GetBoundaries(FALSE) ;

				/*y = 1 ;
				AddSingleRect (D3DVECTOR((y+0)/0.2f,0,(x+1)/0.2f), 0, 1,
							   D3DVECTOR((y+1)/0.2f,0,(x+1)/0.2f), 1, 1,
							   D3DVECTOR((y+0)/0.2f,0,(x+0)/0.2f), 0, 0,
							   D3DVECTOR((y+1)/0.2f,0,(x+0)/0.2f), 1, 0, 4, D3DVECTOR(0,1,0)) ;*/
		
		//RotateX(vCenter, -90.0f) ;
		//Translate(5, 10, 10) ;
		return S_OK ;
	}

/*
 *
 * Adds a single quad triangle-pair.
 *
 */
	x4lt *CGround::AddSingleRect (D3DVECTOR top_left,     float tx_tl, float ty_tl,
	 							  D3DVECTOR top_right,	  float tx_tr, float ty_tr,
								  D3DVECTOR bottom_left,  float tx_bl, float ty_bl,
								  D3DVECTOR bottom_right, float tx_br, float ty_br,
								  unsigned ndxTex, D3DVECTOR n)
	{
		D3DVERTEX pVerts[3] ;
		D3DCOLOR  c[3], s[3] ;
		x4lt	 *p ;
		static float r = 0.6f ;
		static float g = 0.6f ;
		static float b = 0.6f ;

	//
	// Set color and specular:
	//
		s[0] = D3DRGB(0.0f,0.0f,0.0f) ;
		s[1] = D3DRGB(0.0f,0.0f,0.0f) ;
		s[2] = D3DRGB(0.0f,0.0f,0.0f) ;
		c[0] = D3DRGB(r,g,b) ;
		c[1] = D3DRGB(r,g,b) ;
		c[2] = D3DRGB(r,g,b) ;

		pVerts[0] = D3DVERTEX (top_left,	 n, tx_tl, ty_tl) ;
		pVerts[1] = D3DVERTEX (bottom_left,  n, tx_bl, ty_bl) ;
		pVerts[2] = D3DVERTEX (top_right,	 n, tx_tr, ty_tr) ;
		if ((p = AddTriangle (pVerts, &c[0], &s[0], ndxTex, TRUE)) == NULL)
		//if ((p = AddTriangle (pVerts, NULL, NULL, ndxTex)) == NULL)
			return NULL ;

		pVerts[0] = D3DVERTEX (top_right,	 n, tx_tr, ty_tr) ;
		pVerts[1] = D3DVERTEX (bottom_left,	 n, tx_bl, ty_bl) ;
		pVerts[2] = D3DVERTEX (bottom_right, n, tx_br, ty_br) ;
		if ((p = AddTriangle (pVerts, &c[0], &s[0], ndxTex, TRUE)) == NULL)
		//if ((p = AddTriangle (pVerts, NULL, NULL, ndxTex)) == NULL)
			return NULL ;

		return p ;
	}

