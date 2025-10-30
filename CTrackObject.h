#include ".\D3DFrame\D3DFile.h"

#include "CRenderObject.h"
#include "CLCDDigits.h"
//#include "CFighter.h"

#ifndef __TrackObject__
#define __TrackObject__


class CTrackObject : public CRenderObject
{

protected:

public:

	CTrackObject(int type) ;
   ~CTrackObject() ;

	HRESULT		Init(D3DVECTOR *pvCenter) ;
    void		ReleaseTrackObject() ;
	void		MoveTo(D3DVECTOR *vNewCenter) ;

	void	    FrameMove(
							LPDIRECT3DDEVICE7 pDev,
							float fps
					 	 ) ;
	void		Render(
						LPDIRECT3DDEVICE7 pDev,
						LPDIRECTDRAWSURFACE7 *pTex,
						float fps,
						unsigned long *nRenderedPolys,
						BOOL bShowBSs,
						BOOL bShowAABBs,
						float fCurCamRollAngle,
						BOOL bMaintainInternalCamera
				 	  ) ;

	HRESULT		InitFromXFile(
					char *szFile,
					float r, float g, float b, float a
							 ) ;

	BOOL		 m_bActive ;
	float		 m_fCurRot ;
	int			 m_nType ;
	D3DLIGHT7	 m_lytMain ;
	D3DMATERIAL7 m_mtrObject ;

} ;

BOOL CTrackObject__MoveFileObjectDataCB( CD3DFileObject* pObject,
										 D3DMATRIX* pmat,
										 VOID* pContext ) ;

#endif // __TrackObject__ 

