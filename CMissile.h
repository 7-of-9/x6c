/*
heavy wizardry     n.
  Code or designs that trade on a particularly intimate knowledge or
  experience of a particular operating system or language or complex
  application interface. Distinguished from deep magic, which trades
  more on arcane theoretical knowledge. 
*/

#include ".\D3DFrame\D3DFile.h"

#ifndef __Missile__
#define __Missile__
#include "CRenderObject.h"
#include "CLCDDigits.h"
#include "CTrack.h"

class CMissile : public CRenderObject
{

protected:

public:

	CMissile(D3DVECTOR *pvCenter, D3DVECTOR *pvVelocity, float r, float g, float b, float a) ;
   ~CMissile() ;

	void CMissile::ReleaseMissile() ;

	void MoveTo(D3DVECTOR *vNewCenter) ;

	void Render(
					LPDIRECT3DDEVICE7 pDev,
					LPDIRECTDRAWSURFACE7 *pTex,
					unsigned long *pnRenderedPolys,
					BOOL bShowBSs,
					BOOL bShowAABBs
		 	   ) ;
	
	void FrameMove(
					LPDIRECT3DDEVICE7 pDev,
					float fps,
					CTrack *t
	 		      ) ;

	HRESULT CMissile::InitFromXFile(char *szFile, float r, float g, float b, float a) ;
    
	D3DVECTOR	 m_vVelocity ;

	D3DLIGHT7	 m_lytMain ;
	D3DMATERIAL7 m_mtrMissile ;
	
	BOOL		 m_bLoose ;
} ;

BOOL CMissile__MoveFileObjectDataCB( CD3DFileObject* pObject,
										 D3DMATRIX* pmat,
										 VOID* pContext) ;



#endif // __Missile__ 

