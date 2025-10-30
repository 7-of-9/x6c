#include "tex.h"
#include "CRenderObject.h"
#include "CTrackObject.h"

#ifndef __Track__
#define __Track__


class CTrack
{
#define MAX_FPPs 2048

	HRESULT AddBank2		
							(D3DVECTOR *vRef1,
							 D3DVECTOR *vRef2,
							 int		nSteps,
							 float		fHeightStart,
							 float		fHeightEnd,
							 float fSide,
							 float		fBankSide,
							 int		ndxTex,
							 float		fTVStart,
							 float		fTVEnd,
							 float		fTUStart,
							 float		fTUEnd,
							 BOOL bStartBuildLeftAVI,
							 BOOL bStartBuildRightAVI,

							 BOOL bStartBuildLeftDecal,
							 int  nLeftDecalLen,
						     int  nSpecifiedLeftDecalHeight,
						     int  nSpecifiedLeftDecalStart,
							 int  ndxLeftDecalTex,

							 BOOL bStartBuildRightDecal,
							 int  nRightDecalLen,
						     int  nSpecifiedRightDecalHeight,
						     int  nSpecifiedRightDecalStart,
							 int  ndxRightDecalTex
							 ) ;

	HRESULT AddBend2		(float	fSide,
							 int	nSteps,
							 float	aKMs,
							 float	bKMs,
							 float	fSineStart,
							 float	fSinePerc,
							 float	fSineMag,
							 float	fLBHeightDelta,
							 float	fRBHeightDelta,
							 float	fWidthDelta,
							 BOOL	bHeHe,
							 int	nHeHeStart,
							 int	nHeHeLen) ;

	x4lt	*AddSingleRect	(D3DVECTOR top_left,     float tx_tl, float ty_tl,
							 D3DVECTOR top_right,	 float tx_tr, float ty_tr,
							 D3DVECTOR bottom_left,  float tx_bl, float ty_bl,
							 D3DVECTOR bottom_right, float tx_br, float ty_br,
							 unsigned ndxTex,
							 D3DVECTOR n,
							 BOOL bIncludeInCDNet) ;

	x4lt *CTrack::AddSingleRectAVI (CRenderObject *ro,
									D3DVECTOR top_left,     float tx_tl, float ty_tl,
	 						        D3DVECTOR top_right,	 float tx_tr, float ty_tr,
								    D3DVECTOR bottom_left,  float tx_bl, float ty_bl,
								    D3DVECTOR bottom_right, float tx_br, float ty_br,
									unsigned ndxTex,
									D3DVECTOR n,
									BOOL bIncludeInCDNet
								   ) ;
	
	x4lt *CTrack::AddSingleRectDecal
								(	CRenderObject *ro,
									D3DVECTOR top_left,     float tx_tl, float ty_tl,
	 						        D3DVECTOR top_right,	 float tx_tr, float ty_tr,
								    D3DVECTOR bottom_left,  float tx_bl, float ty_bl,
								    D3DVECTOR bottom_right, float tx_br, float ty_br,
									unsigned ndxTex,
									D3DVECTOR n,
									BOOL bIncludeInCDNet
								   ) ;

	HRESULT AddLight		(D3DVECTOR v, float r, float g, float b) ;

	
	void			  ComputeClosestLights(
											D3DVECTOR *pvEyePt,
											int nLights,
											int *pndxSeg,
											int *pndxLight
										  ) ;
	
protected:

	int m_nCurSegment ;
	
#define MAX_LIGHTS_PER_SEG 16
	typedef struct
	{
		CTrackObject *pto[32] ;
		int			  nTOs ;

		CRenderObject ro ;

		CRenderObject *proAVIs[64] ;
		int			  nAVIs ;

		CRenderObject *proDecals[64] ;
		int			  nDecals ;


		D3DVECTOR	  vEnd ;
		D3DVECTOR	  vStart ;
		D3DVECTOR	  vEndMiddle ;

		float		  fStartWidth ;
		float		  fEndWidth ;
		float		  fEndBKMs ;
		
		float		  fEndOrientation ;
		float		  fStartOrientation ;
		
		float		  fLBStartHeight ;
		float		  fLBEndHeight ;
		float		  fRBStartHeight ;
		float		  fRBEndHeight ;
		
		int			  nLights ;
		D3DLIGHT7	  lytLights[MAX_LIGHTS_PER_SEG] ;
		
		unsigned	  ndxStartFPP ;
		unsigned	  ndxEndFPP ;

		float		  fTVs_TL_End[4],		// large static dims here cause GPFs!
					  fTVs_TR_End[4],
					  fTUs_TL_End[4],
					  fTUs_TR_End[4] ;

	} _SEGMENT ;

#define MAX_SEGS 128
	typedef struct
	{
		D3DVECTOR	vStart ;
		int			nSegs ;
		int			nSide[MAX_SEGS] ;
		int			nSteps[MAX_SEGS] ;
		float		fA[MAX_SEGS] ;
		float		fB[MAX_SEGS] ;
		float		fSineStart[MAX_SEGS] ;
		float		fSinePerc[MAX_SEGS] ;
		float		fSineMag[MAX_SEGS] ;
		float		fLBHeightDelta[MAX_SEGS] ;
		float		fRBHeightDelta[MAX_SEGS] ;
		float		fStartOrientation[MAX_SEGS] ;
		float		fLBStartHeight[MAX_SEGS] ;
		float		fRBStartHeight[MAX_SEGS] ;
		float		fStartWidth[MAX_SEGS] ;		// only given for seg.0.
		float		fWidthDelta[MAX_SEGS] ;		// 1.0f = ~+50
		int			nTotalFPPs ;
	} _TRACKDEF ;

public:
	_TRACKDEF		  tdefTest ;	  

	CTrack::CTrack() ;

	LPDIRECT3DDEVICE7 pd3dDevice ;
	D3DMATERIAL7	  mtrTrack ;
	
	void			  InitializeTracks(BOOL bTestTrack, BOOL bRandomTrack) ;
	HRESULT			  CreateTrack(LPDIRECT3D7 pD3D) ;
	unsigned		  GetTriangleCount(void) ;
	unsigned		  GetDistinctVertexCount(void) ;
	void			  ReleaseTrack(void) ;

	_SEGMENT		  Segments [MAX_SEGS] ;
	int				  nSegments ;

	unsigned		  nFlightPathPoints ;
	D3DVECTOR		  vFlightPathPoints [MAX_FPPs] ;
	x4lt			 *px4ltFlightPathPoints [MAX_FPPs] ;
	int				  ndxFlightPathPointSegment [MAX_FPPs] ;
	unsigned		  GetNearestFPPndx(D3DVECTOR *v) ;
	unsigned		  GetSecondNearestFPPndx(D3DVECTOR *v) ;
	unsigned		  GetFPPndx(unsigned ndxFPP, int nStep) ;
	
	float			  GetIntervalFPPs(unsigned ndxFPP1, unsigned ndxFPP2, D3DVECTOR *v) ;
	BOOL			  GetBetweenFPPs(unsigned ndxFPP1, unsigned ndxFPP2, D3DVECTOR *v) ;
	float			  GetDistanceToFPP(unsigned ndxFPP, D3DVECTOR *v) ;
	float			  GetHorizDistanceToFPP(unsigned ndxFPP, D3DVECTOR *v) ;

	int				  GetSegmentNoFromFPP(unsigned ndxFPP) ;

	void			  Render(
								int ndxCurSeg, 
								LPDIRECT3DDEVICE7 pDev,
								LPDIRECTDRAWSURFACE7 *pTex,
								LPDIRECTDRAWSURFACE7 *pVidTex,
								float fps,
								D3DVECTOR *pvEyePt,
								unsigned long *pnRenderedPolysTrack,
								unsigned long *pnRenderedSegs,
								unsigned long *pnRenderedPolysTrackObjects,
								unsigned long *pnRenderedTrackObjects,
								BOOL m_bTrackTrivialRejection,
								BOOL m_bShowCDNet,
								BOOL bShowBSs,
								float fCurCamRollAngle,
								BOOL bMaintainInternalCamera
							)  ;

	void			  RenderSeg(
									LPDIRECT3DDEVICE7 pDev,
									LPDIRECTDRAWSURFACE7 *pTex,
									LPDIRECTDRAWSURFACE7 *pVidTex,
									unsigned long *pnRenderedPolysTrack,
									int ndxSeg
							   ) ;

	void			   FrameMove(
								LPDIRECT3DDEVICE7 pDev,
								float fps
								) ;


} ;

#endif // __Track__