#ifndef __Ground__
#define __Ground__

#include "tex.h"
#include "CRenderObject.h"

class CGround : public CRenderObject
{
public:

			 CGround::CGround() ;
 			 CGround::~CGround() ;
			 CGround::ReleaseGround() ;
			 CGround::VaryHeights() ;

	HRESULT  CGround::Create(LPDIRECT3D7 pD3D) ;

	x4lt	*CGround::AddSingleRect (D3DVECTOR top_left,     float tx_tl, float ty_tl,
		 						     D3DVECTOR top_right,	 float tx_tr, float ty_tr,
									 D3DVECTOR bottom_left,  float tx_bl, float ty_bl,
									 D3DVECTOR bottom_right, float tx_br, float ty_br,
									 unsigned ndxTex, D3DVECTOR n) ;
	
	D3DMATERIAL7 m_mtrMain ;

	D3DVERTEX	*m_pVertices ;
	DWORD		 m_dwNumVertices ;
	WORD		*m_pIndices ;
	DWORD		 m_dwNumIndices ;
};

#endif // __Ground__
