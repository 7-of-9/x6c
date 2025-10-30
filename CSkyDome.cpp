/*
 *
 * x6
 * CSkyDome.cpp
 *
 * Handles the sky dome.
 *
 */

#include ".\D3DFrame\D3DApp.h"
#include ".\D3DFrame\D3DUtil.h"
#include ".\D3DFrame\D3DMath.h"

#include "CSkyDome.h"

/*
 *
 * Constructor / Destructors.
 *
 */
	CSkyDome::CSkyDome()
	{
		m_dwFVF = D3DFVF_LVERTEX ;
		OneTimeInit() ;
	}
	CSkyDome::~CSkyDome()
	{
		Release() ;
	}
	CSkyDome::ReleaseSkyDome()
	{
		Release() ;
		OneTimeInit() ;
	}

/*
 *
 * Increases the vertices' texture addresses.
 *
 */
	void CSkyDome::MoveClouds(float fps)
	{
		for (unsigned j = 0 ; j < m_nRenderStates ; j ++)
		{
			if (m_ntvRS[j].ndxTex != -1)
			{
				for (unsigned long v = 0 ; v < m_ntvRS[j].dwNumVertices ; v ++)
				{
					if (m_dwFVF == D3DFVF_LVERTEX)
					{
						m_ntvRS[j].pLitVertices[v].tu += 0.0005f * (60 / fps) ;
					}
					if (m_dwFVF == D3DFVF_VERTEX)
					{
						m_ntvRS[j].pVertices[v].tu += 0.0005f * (60 / fps) ;
					}
				}
			}
		}
	}

/*
 *
 * Creates a skydome with unit radius.
 *
 */
#define SD_MAX_VS 2048

	HRESULT CSkyDome::Create(LPDIRECT3D7 pD3D)
	{
	//
	// Allocate mem.:
	// FIXME: excessive allocation.
	//
		m_pVertices = (D3DVERTEX*)malloc(sizeof(D3DVERTEX) * SD_MAX_VS) ;
		if (!m_pVertices)
			return S_FALSE ;
		
		m_pIndices  = (WORD*)malloc(sizeof(WORD) * SD_MAX_VS * 3) ;
		if (!m_pIndices)
			return S_FALSE ;
		
	//
	// Make local indexed sphere:
	//
		if (CreateHalfSphere ( m_pVertices,
							  &m_dwNumVertices,
							   m_pIndices,
 							  &m_dwNumIndices,
							  1,
							  10) != S_OK)
		  return S_FALSE ; 
	//
	// xfer vertex data to underlying RenderObject:
	//
		r1 = 0.9f ; //rnd() ;
		r2 = 0.5f ; //rnd() ;
		for (unsigned i = 0 ; i < m_dwNumIndices ; i += 3)
		{
			D3DVERTEX v[3] ;
			v[0] = m_pVertices[m_pIndices[i]] ;
			v[1] = m_pVertices[m_pIndices[i+1]] ;
			v[2] = m_pVertices[m_pIndices[i+2]] ;
			
			D3DCOLOR c[3];
			float y ;
			y = (v[0].y / 1.0f) ;
			
			/*c[0] = D3DRGB((1-y) * r1, (1-y)/r1 * r2, y/r2) ;
			y = (v[1].y / 1.0f) ;
			c[1] = D3DRGB((1-y) * r1, (1-y)/r1 * r2, y/r2) ;
			y = (v[2].y / 1.0f) ;
			c[2] = D3DRGB((1-y) * r1, (1-y)/r1 * r2, y/r2) ;*/

			c[0] = D3DRGB(1-y, 1-y, 1) ;
			y = (v[1].y / 1.0f) ;
			c[1] = D3DRGB(1-y, 1-y, 1) ;
			y = (v[2].y / 1.0f) ;
			c[2] = D3DRGB(1-y, 1-y, 1) ;

			D3DCOLOR s[3] ;
			s[0] = D3DRGB(0.0f,0.0f,0.0f) ;
			s[1] = D3DRGB(0.0f,0.0f,0.0f) ;
			s[2] = D3DRGB(0.0f,0.0f,0.0f) ;
			if (AddTriangle(v, &c[0], &s[0], SKY_TEX_START + 0, FALSE) == NULL)
				return S_FALSE ;
		}

	//
	// Release mem.:
	//
		free(m_pVertices) ;
		free(m_pIndices) ;

		GetBoundaries(FALSE) ;
		return S_OK ;
	}

/*
 *
 * Adapted from Boids.cpp
 *
 * FIXME: texturing of top vertices.
 *
 */
	HRESULT CSkyDome::CreateHalfSphere (D3DVERTEX*	pVertices,
										DWORD*		pdwNumVertices,
										WORD*		pIndices,
										DWORD*		pdwNumIndices,
										FLOAT		fRadius,
										DWORD		dwNumRings)
	{
		// Allocate memory for the vertices and indices
		DWORD      dwNumVertices = (dwNumRings*(2*dwNumRings+1)+2);
		DWORD      dwNumIndices  = 6*(dwNumRings*2)*((dwNumRings-1)+1);

		//D3DVERTEX* pVertices     = new D3DVERTEX[dwNumVertices];
		//WORD*      pIndices      = new WORD[dwNumIndices];

		if (dwNumVertices > SD_MAX_VS)
			Msg("CSkyDome::CreateHalfSphere() -- dwNumVertices exceeds SD_MAX_VS") ;
		if (dwNumIndices > SD_MAX_VS * 3)
			Msg("CSkyDome::CreateHalfSphere() -- dwNumIndices exceeds SD_MAX_VS*3") ;

		//(*ppVertices) = pVertices;
		//(*ppIndices)  = pIndices;
    
		// Counters
		WORD x, y, vtx = 0, index = 0;

		// Angle deltas for constructing the sphere's vertices
		FLOAT fDAng   = g_PI / dwNumRings ;
		FLOAT fDAngY0 = fDAng;

		float t = 6 ;

		// Make top
		D3DVECTOR vy( 0.0f, 2.0f, 0.0f );
		WORD wNorthVtx = vtx;
		*pVertices++ = D3DVERTEX( fRadius*vy/2, vy, t, 0.0f );
		vtx++;

		for( x=0; x<(dwNumRings*2)+1; x++ )
		{
			WORD p1 = wNorthVtx;
			WORD p2 = (WORD)( (0)*(dwNumRings*2+1) + (x+1) );
			WORD p3 = (WORD)( (0)*(dwNumRings*2+1) + (x+0) );

			*pIndices++ = p1;
			*pIndices++ = p3;
			*pIndices++ = p2;
			index += 3;
		}

		// Make the middle of the sphere
		for( y=0; y<dwNumRings/2; y++)
		{
			FLOAT y0 = (FLOAT)cos(fDAngY0);
			FLOAT r0 = (FLOAT)sin(fDAngY0);
			FLOAT tv = (1.0f - y0)/2;

			for( x=0; x<(dwNumRings*2)+1; x++ )
			{
				FLOAT fDAngX0 = x*fDAng;
        
				D3DVECTOR v( r0*(FLOAT)sin(fDAngX0), y0, r0*(FLOAT)cos(fDAngX0) );
				FLOAT tu = 1.0f - x/(dwNumRings*2.0f);

				*pVertices++ = D3DVERTEX( fRadius*v, v, tu*t, tv*t );
				vtx ++;
			}
			fDAngY0 += fDAng;
		}

		for( y=0; y<dwNumRings/2-1; y++ )
		{
			for( x=0; x<(dwNumRings*2); x++ )
			{
				*pIndices++ = (WORD)( (y+0)*(dwNumRings*2+1) + (x+0) +1);
				*pIndices++ = (WORD)( (y+1)*(dwNumRings*2+1) + (x+0) +1);
				*pIndices++ = (WORD)( (y+0)*(dwNumRings*2+1) + (x+1) +1);
				*pIndices++ = (WORD)( (y+0)*(dwNumRings*2+1) + (x+1) +1);
				*pIndices++ = (WORD)( (y+1)*(dwNumRings*2+1) + (x+0) +1); 
				*pIndices++ = (WORD)( (y+1)*(dwNumRings*2+1) + (x+1) +1);
				index += 6;
			}
		}

		*pdwNumVertices = vtx;
		*pdwNumIndices  = index;

		//delete [] pVertices ;
		//delete [] pIndices ;

		return S_OK ;
	}
