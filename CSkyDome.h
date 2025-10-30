#ifndef __SkyDome__
#define __SkyDome__

#include "tex.h"
#include "CRenderObject.h"

class CSkyDome : public CRenderObject
{
public:

	HRESULT CSkyDome::Create(LPDIRECT3D7 pD3D) ; 
	void CSkyDome::MoveClouds(float fps) ;

	CSkyDome::CSkyDome() ;
	CSkyDome::~CSkyDome() ;
	CSkyDome::ReleaseSkyDome() ;

protected:

	HRESULT CSkyDome::CreateHalfSphere (D3DVERTEX* pVertices,
									    DWORD*	   pdwNumVertices,
										WORD*	   pIndices,
										DWORD*	   pdwNumIndices,
										FLOAT	   fRadius,
										DWORD	   dwNumRings) ;
	
public:
	D3DVERTEX *m_pVertices ;
	DWORD	   m_dwNumVertices ;
	WORD	  *m_pIndices ;
	DWORD	   m_dwNumIndices ;
	
	float	   r1, r2 ;
};

#endif // __SkyDome__
