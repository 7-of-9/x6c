/*
 *
 * x6
 * CTrack.cpp
 *
 * Generates a curved racing track.
 *
 */

	//
	// TODO: 
	//
	//		***
	//		0. enable width variations: track not looping properly.
	//
	//		1. branching track :-/
	//
	//		1. [texturing not tiling accross segment bounderies.]
	//		2. true perpendicular angle on banks. (defect is only visible on large sine dips).
	//
	//	  [ x. move **AddStraight** functionality into AddBend. ]
	//	  [ x. translucent water in the sin wave dips?! ]
	//


#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include ".\D3DFrame\D3DApp.h"
#include ".\D3DFrame\D3DUtil.h"
#include ".\D3DFrame\D3DMath.h"

#include "CTrack.h"

#define TEX_TO_ABS			2.0f

#define TILE_WIDTH			4					// multiples of two only, please!

#define BANK_GRADUATIONS	5
#define BANK_WIDTH			50.0f

#define BANK_MAX_MAG		+120.0f
#define BANK_MIN_HEIGHT		 -60.0f

#define KMS_2_ABS			100

/*	
	typedef struct
	{
		int		nSegs ;
		int		nSide[MAX_SEGS] ;
		int		nSteps[MAX_SEGS] ;
		float	fA[MAX_SEGS] ;
		float	fB[MAX_SEGS] ;
		float	fSineStart[MAX_SEGS] ;
		float	fSinePerc[MAX_SEGS] ;
		float	fSineMag[MAX_SEGS] ;
		float	fLBHeightDelta[MAX_SEGS] ;
		float	fRBHeightDelta[MAX_SEGS] ;
		float	fStart[MAX_SEGS] ;
		float	fStartOrientation[MAX_SEGS] ;
		float	fLBStartHeight[MAX_SEGS] ;
		float	fRBStartHeight[MAX_SEGS] ;
	} _TRACK ;
*/

/*
 *
 * Creates the track definitions.
 *
 */
	void CTrack::InitializeTracks(BOOL bTestTrack, BOOL bRandomTrack)
	{
#ifdef DEBUG_SMALLTRACKSEGS
		int		  nStepsPerSeg = 12 ;
#else
		int		  nStepsPerSeg = 32 ;
#endif

		int		  nFirstQEndSeg ;
		D3DVECTOR vStart = D3DVECTOR(0, 100, 0) ;
		int		  nSegs = 0 ;

		int		  nSegsPerQuarter = 3 ;		// odd no.s only!

		if (bTestTrack)
			nSegsPerQuarter = 1 ;

		tdefTest.vStart = vStart ;
		tdefTest.nSegs = 0 ;
		tdefTest.nTotalFPPs = 0 ;

	// makes one quarter circle:
		float fFirstQWidthDelta = 0.0f ;
		for (int nSeg = 0 ; nSeg < nSegsPerQuarter ; nSeg ++)
		{
			tdefTest.fWidthDelta[nSegs] = 0 ;

			if (nSeg == 0)
			{
				tdefTest.fA[nSegs] = /*rnd() */ 0.5f + 0.5f + (bRandomTrack ? rnd() * 5.0f : 0) ;
				tdefTest.fB[nSegs] = /*rnd() */ 2.5f + 0.5f + (bRandomTrack ? rnd() * 5.0f : 0) ;

				tdefTest.fStartWidth[nSegs] = 25.0f ;
				tdefTest.fWidthDelta[nSegs] = (bRandomTrack ? rnd() * 2.0f : 0) ;

				tdefTest.fSineStart[nSegs] = 0.0f ;
				tdefTest.fSinePerc[nSegs] = 1.0f ;
				tdefTest.fSineMag[nSegs] = /*rnd() */ +5.0f - (bRandomTrack ? rnd() * 4.0f : 0) ;
			}
			else if (nSeg == 1)
			{
				tdefTest.fA[nSegs] = /*rnd() */ 2.5f + 0.5f + (bRandomTrack ? rnd() * 5.0f : 0) ;
				tdefTest.fB[nSegs] = /*rnd() */ 7.5f + 0.5f + (bRandomTrack ? rnd() * 5.0f : 0) ;

				tdefTest.fWidthDelta[nSegs] = (bRandomTrack ? rnd() * 5.0f : 1) ;
				
				tdefTest.fSineStart[nSegs] = 0.0f ;
				tdefTest.fSinePerc[nSegs] = 1.0f ;
				tdefTest.fSineMag[nSegs] = /*rnd() */ +30.0f - (bRandomTrack ? rnd() * 25.0f : 0) ;
			}
			else
			{
				tdefTest.fA[nSegs] = /*rnd() */ 0.5f + 0.5f + (bRandomTrack ? rnd() * 5.0f : 0) ;
				tdefTest.fB[nSegs] = /*rnd() */ 4.0f + 0.5f + (bRandomTrack ? rnd() * 5.0f : 0) ;
				
				tdefTest.fWidthDelta[nSegs] = -0.5 ;

				tdefTest.fSineStart[nSegs] = 1.0f ;
				tdefTest.fSinePerc[nSegs] = 1.0f ;
				tdefTest.fSineMag[nSegs] = /*rnd() */ 10.0f - (bRandomTrack ? rnd() * 8.0f : 0) ;
			}
			
			fFirstQWidthDelta += tdefTest.fWidthDelta[nSegs] ;

			tdefTest.nSide[nSegs] = nSeg % 2 == 0 ? +1 : -1 ;

			tdefTest.nSteps[nSegs] = nStepsPerSeg ;
			tdefTest.fStartOrientation[nSegs] = 0.0f ;

			if (nSegs == 0)
			{
				tdefTest.fLBHeightDelta[nSegs] = 0 ;
				tdefTest.fRBHeightDelta[nSegs] = 0 ;
				tdefTest.fLBStartHeight[nSegs] = BANK_MAX_MAG / 2 ;
				tdefTest.fRBStartHeight[nSegs] = BANK_MAX_MAG / 2 ;
			}
			else
			{
				tdefTest.fLBHeightDelta[nSegs] = rnd() * BANK_MAX_MAG / 2 * (rnd() > 0.5f ? +1 : -1) ;
				tdefTest.fRBHeightDelta[nSegs] = rnd() * BANK_MAX_MAG / 2 * (rnd() > 0.5f ? +1 : -1) ;
				tdefTest.fRBStartHeight[nSegs] = tdefTest.fLBStartHeight[nSegs-1] + tdefTest.fLBHeightDelta[nSegs-1] ;
				tdefTest.fLBStartHeight[nSegs] = tdefTest.fRBStartHeight[nSegs-1] + tdefTest.fRBHeightDelta[nSegs-1] ;
				
				if ((tdefTest.fLBStartHeight[nSegs] + tdefTest.fLBHeightDelta[nSegs]) > BANK_MAX_MAG ||
					(tdefTest.fLBStartHeight[nSegs] + tdefTest.fLBHeightDelta[nSegs]) < BANK_MIN_HEIGHT)
					tdefTest.fLBHeightDelta[nSegs] /*= 0 ; //*/ *= -1 ;

				if ((tdefTest.fRBStartHeight[nSegs] + tdefTest.fRBHeightDelta[nSegs]) > BANK_MAX_MAG ||
					(tdefTest.fRBStartHeight[nSegs] + tdefTest.fRBHeightDelta[nSegs]) < BANK_MIN_HEIGHT)
					tdefTest.fRBHeightDelta[nSegs] /*= 0 ; //*/ *= -1 ;
			}
			
			nSegs ++ ;
			tdefTest.nSegs ++ ;
		}
		nFirstQEndSeg = nSegs - 1 ;

	// make second, third and fourth quarters the same!
		//if (!bTestTrack)
			for (int i = 0 ; i < 3 ; i ++)
				for (nSeg = 0 ; nSeg < nSegsPerQuarter ; nSeg ++)
				{
					if (i % 2 == 0)
						tdefTest.fWidthDelta[nSegs] = tdefTest.fWidthDelta[nSegsPerQuarter - 1 - nSeg] * -1.0f ;
					else
						tdefTest.fWidthDelta[nSegs] = tdefTest.fWidthDelta[nSeg] * +1.0f ;

					if (i % 2 == 0)
					{
						tdefTest.fA[nSegs] = tdefTest.fB[nFirstQEndSeg - nSeg] ;
						tdefTest.fB[nSegs] = tdefTest.fA[nFirstQEndSeg - nSeg] ;
					}
					else
					{
						tdefTest.fA[nSegs] = tdefTest.fA[nFirstQEndSeg - nSeg] ;
						tdefTest.fB[nSegs] = tdefTest.fB[nFirstQEndSeg - nSeg] ;
					}
					
					
					
					if (nSeg == nSegsPerQuarter - 1 && i == 2)
					{
						tdefTest.fRBStartHeight[nSegs] = tdefTest.fLBStartHeight[nSegs - 1] + tdefTest.fLBHeightDelta[nSegs - 1] ;
						tdefTest.fLBStartHeight[nSegs] = tdefTest.fRBStartHeight[nSegs - 1] + tdefTest.fRBHeightDelta[nSegs - 1] ;

						tdefTest.fLBHeightDelta[nSegs] = -(tdefTest.fLBStartHeight[nSegs] - tdefTest.fLBStartHeight[0]) ;
						tdefTest.fRBHeightDelta[nSegs] = -(tdefTest.fRBStartHeight[nSegs] - tdefTest.fRBStartHeight[0]) ;
					}
					else if (nSeg == 0)
					{
						tdefTest.fLBHeightDelta[nSegs] = tdefTest.fLBHeightDelta[nFirstQEndSeg - nSeg] ;
						tdefTest.fRBHeightDelta[nSegs] = tdefTest.fRBHeightDelta[nFirstQEndSeg - nSeg] ;
						tdefTest.fLBStartHeight[nSegs] = tdefTest.fLBStartHeight[nSegs - 1] + tdefTest.fLBHeightDelta[nSegs - 1] ;
						tdefTest.fRBStartHeight[nSegs] = tdefTest.fRBStartHeight[nSegs - 1] + tdefTest.fRBHeightDelta[nSegs - 1] ;
					}
					else
					{
						/*tdefTest.fLBHeightDelta[nSegs] = (bRandomTrack ? tdefTest.fLBHeightDelta[nFirstQEndSeg - nSeg] : -2) ;
						tdefTest.fRBHeightDelta[nSegs] = (bRandomTrack ? tdefTest.fRBHeightDelta[nFirstQEndSeg - nSeg] : -2) ;
						tdefTest.fRBStartHeight[nSegs] = tdefTest.fLBStartHeight[nSegs - 1] + tdefTest.fLBHeightDelta[nSegs - 1] ;
						tdefTest.fLBStartHeight[nSegs] = tdefTest.fRBStartHeight[nSegs - 1] + tdefTest.fRBHeightDelta[nSegs - 1] ;*/

				tdefTest.fLBHeightDelta[nSegs] = rnd() * BANK_MAX_MAG / 2 * (rnd() > 0.5f ? +1 : -1) ;
				tdefTest.fRBHeightDelta[nSegs] = rnd() * BANK_MAX_MAG / 2 * (rnd() > 0.5f ? +1 : -1) ;
				tdefTest.fRBStartHeight[nSegs] = tdefTest.fLBStartHeight[nSegs-1] + tdefTest.fLBHeightDelta[nSegs-1] ;
				tdefTest.fLBStartHeight[nSegs] = tdefTest.fRBStartHeight[nSegs-1] + tdefTest.fRBHeightDelta[nSegs-1] ;

						if ((tdefTest.fLBStartHeight[nSegs] + tdefTest.fLBHeightDelta[nSegs]) > BANK_MAX_MAG ||
							(tdefTest.fLBStartHeight[nSegs] + tdefTest.fLBHeightDelta[nSegs]) < BANK_MIN_HEIGHT)
							tdefTest.fLBHeightDelta[nSegs] /*= 0 ; //*/ *= -1 ;

						if ((tdefTest.fRBStartHeight[nSegs] + tdefTest.fRBHeightDelta[nSegs]) > BANK_MAX_MAG ||
							(tdefTest.fRBStartHeight[nSegs] + tdefTest.fRBHeightDelta[nSegs]) < BANK_MIN_HEIGHT)
							tdefTest.fRBHeightDelta[nSegs] /*= 0 ; //*/ *= -1 ;
					}

					
					
					tdefTest.nSide[nSegs] = tdefTest.nSide[nFirstQEndSeg - nSeg] ;

					tdefTest.fStartOrientation[nSegs] = 0.0f ;
					tdefTest.nSteps[nSegs] = nStepsPerSeg ;
					tdefTest.fSineStart[nSegs] = 1.0f ;
					tdefTest.fSinePerc[nSegs] = 1.0f ;
					tdefTest.fSineMag[nSegs] = tdefTest.fSineMag[nFirstQEndSeg - nSeg] ;

					nSegs ++ ;
					tdefTest.nSegs ++ ;
				}
	}

	CTrack::CTrack()
	{
		nSegments = 0 ;
		nFlightPathPoints = 0 ;
		D3DUtil_InitMaterial(mtrTrack, 1.0f, 1.0f, 1.0f, 1.0f) ;
	}
 
/*							
 *
 * Entry point for animating the track.
 *
 */
	void CTrack::FrameMove(
							LPDIRECT3DDEVICE7 pDev,
							float fps
				   		  )
	{
		for (int i = 0 ; i < nSegments ; i ++)
			if (Segments[i].ro.m_bVisible)
				for (int j = 0 ; j < Segments[i].nTOs ; j ++)
				{
					Segments[i].pto[j]->GetBSVisibility(pDev) ;
					if (Segments[i].pto[j]->m_bVisible)
						Segments[i].pto[j]->FrameMove(pDev, fps) ;
				}
	}

/*							
 *
 * Render a single track segment.
 *
 */
	void CTrack::RenderSeg(
								LPDIRECT3DDEVICE7 pDev,
								LPDIRECTDRAWSURFACE7 *pTex,
								LPDIRECTDRAWSURFACE7 *pVidTex,
								unsigned long *pnRenderedPolysTrack,
								int ndxSeg
					      )
	{
		CRenderObject *ro = &Segments[ndxSeg].ro ;

		pDev->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE) ;
		pDev->SetRenderState (D3DRENDERSTATE_CULLMODE, D3DCULL_NONE) ;
		pDev->SetMaterial(&mtrTrack) ;
		ro->RenderOptimal(pDev, pTex) ;
		pDev->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE) ;

		*pnRenderedPolysTrack += ro->GetTriangleCount() ;
	}

/*
 *
 * Renders visible segments of the track.
 *
 */
#define SIMULTANEOUS_LIGHTS 8
	void CTrack::Render(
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
							BOOL bTrackTrivialRejection,
							BOOL bShowCDNet,
							BOOL bShowBSs,
							float fCurCamRollAngle,
							BOOL bMaintainInternalCamera
					   ) 
	{
		int i ;
		int ndxSeg[SIMULTANEOUS_LIGHTS] ;
		int ndxLight[SIMULTANEOUS_LIGHTS] ;

		if (!bShowCDNet && !bShowBSs)
		{
		//
		// Turn on the closest x # of lights:
		//
			ComputeClosestLights(pvEyePt, SIMULTANEOUS_LIGHTS, ndxSeg, ndxLight) ;
			for (i = 0 ; i < SIMULTANEOUS_LIGHTS ; i ++)
			{
				pDev->SetLight(i, &Segments[ndxSeg[i]].lytLights[ndxLight[i]]) ;
				pDev->LightEnable(i, TRUE) ;
			}
		
		//
		// Render segments and track objects
		//
			for (i = 0 ; i < nSegments ; i ++)
			{
				if (!bTrackTrivialRejection)
				{
					if (Segments[i].ro.m_bVisible)
					{
						// Segment
						RenderSeg(pDev, pTex, pVidTex, pnRenderedPolysTrack, i) ;
						(*pnRenderedSegs) += 1 ;

						// Track Objects
						for (int j = 0 ; j < Segments[i].nTOs ; j ++)
						{
							if (Segments[i].pto[j]->m_bVisible)
							{
								Segments[i].pto[j]->Render(pDev, pTex, fps, pnRenderedPolysTrackObjects, TRUE, TRUE, fCurCamRollAngle, bMaintainInternalCamera) ;
								(*pnRenderedTrackObjects) += 1 ;
							}
						}
					}
				}
				else
				{
					BOOL bDraw = FALSE ;
					if (ndxCurSeg == 0)
					{
						if (i == 0 || i == nSegments-1 || i == 1)
							bDraw = TRUE ;
					}
					else
						if (ndxCurSeg == nSegments-1)
						{
							if (i == 0 || i == nSegments-2 || i == nSegments-1)
								bDraw = TRUE ;
						}
						else
							if (i == ndxCurSeg-1 || i == ndxCurSeg+1 || i == ndxCurSeg)
								bDraw = TRUE ;

					if (Segments[i].ro.m_bVisible && bDraw)
					{
						// Segment
						RenderSeg(pDev, pTex, pVidTex, pnRenderedPolysTrack, i) ;
						(*pnRenderedSegs) += 1 ;

						// Track objects
						for (int j = 0 ; j < Segments[i].nTOs ; j ++)
						{
							if (Segments[i].pto[j]->m_bVisible)
							{
								Segments[i].pto[j]->Render(pDev, pTex, fps, pnRenderedPolysTrackObjects, TRUE, TRUE, fCurCamRollAngle, bMaintainInternalCamera) ;
								(*pnRenderedTrackObjects) += 1 ;
							}
						}
					}
				}
			}
						
		//
		// Render decals & AVIs.
		//
			for (i = 0 ; i < nSegments ; i ++)
			{
				if (!bTrackTrivialRejection)
				{
					if (Segments[i].ro.m_bVisible)
					{
						// Decals & AVIs
						pDev->SetRenderState(D3DRENDERSTATE_CULLMODE, D3DCULL_CW) ;
						pDev->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE) ;

						for (int j = 0 ; j < Segments[i].nDecals ; j ++)
							Segments[i].proDecals[j]->RenderOptimal(pDev, pTex) ;
						
						for (j = 0 ; j < Segments[i].nAVIs ; j ++)
							Segments[i].proAVIs[j]->RenderOptimalAVI(pDev, pTex, pVidTex) ;

						pDev->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE) ;
						pDev->SetRenderState(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE) ;
					}
				}
				else
				{
					BOOL bDraw = FALSE ;
					if (ndxCurSeg == 0)
					{
						if (i == 0 || i == nSegments-1 || i == 1)
							bDraw = TRUE ;
					}
					else
						if (ndxCurSeg == nSegments-1)
						{
							if (i == 0 || i == nSegments-2 || i == nSegments-1)
								bDraw = TRUE ;
						}
						else
							if (i == ndxCurSeg-1 || i == ndxCurSeg+1 || i == ndxCurSeg)
								bDraw = TRUE ;

					if (Segments[i].ro.m_bVisible && bDraw)
					{
						// Decals & AVIs
						pDev->SetRenderState(D3DRENDERSTATE_CULLMODE, D3DCULL_CW) ;
						pDev->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE) ;

						for (int j = 0 ; j < Segments[i].nDecals ; j ++)
							Segments[i].proDecals[j]->RenderOptimal(pDev, pTex) ;

						for (j = 0 ; j < Segments[i].nAVIs ; j ++)
							Segments[i].proAVIs[j]->RenderOptimalAVI(pDev, pTex, pVidTex) ;

						pDev->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE) ;
						pDev->SetRenderState(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE) ;
					}
				}
			}

		//
		// Turn off lights:
		//
			for (i = 0 ; i < SIMULTANEOUS_LIGHTS ; i ++)
			{
				pDev->SetLight(i, &Segments[ndxSeg[i]].lytLights[ndxLight[i]]) ;
				pDev->LightEnable(i, FALSE) ;
			}
		}



		else
		{
			int ndxTrivRejectSeg = 0 ;

			for (i = 0 ; i < nSegments ; i ++)
			{
				int nActiveTrackLights = 0 ;
				int ndxLight ;

			//
			// Trivially reject most segments:
			//
				if (bTrackTrivialRejection)
				{
					if (ndxTrivRejectSeg == 0)
					{
						if (i != 0 &&
							i != 1 &&
							i != nSegments - 1)
							continue ;
					}
					else if (ndxTrivRejectSeg == nSegments - 1)
					{
						if (i != 0 &&
							i != nSegments - 1
							&& i != nSegments - 2)
							continue ;
					}
					else
					{
						if (i != ndxTrivRejectSeg + 1 &&
							i != ndxTrivRejectSeg &&
							i != ndxTrivRejectSeg -1)
							continue ;
					}
				}
			
				// enable lights on current segment.
				for (ndxLight = 0 ; ndxLight < Segments[i].nLights ; ndxLight ++)
				{
					pDev->SetLight(nActiveTrackLights, &Segments[i].lytLights[ndxLight]) ;
					pDev->LightEnable(nActiveTrackLights, TRUE) ;
					nActiveTrackLights ++ ;
				}

				// enable lights on prev. and next segments.
				BOOL bDoNextSeg = TRUE, bDoPrevSeg = TRUE ;
				if (i == 0)
				{
					for (ndxLight = 0 ; ndxLight < Segments[nSegments - 1].nLights ; ndxLight ++)
					{
						pDev->SetLight(nActiveTrackLights, &Segments[nSegments - 1].lytLights[ndxLight]) ;
						pDev->LightEnable(nActiveTrackLights, TRUE) ;
						nActiveTrackLights ++ ;
					}
					bDoNextSeg = TRUE ;
					bDoPrevSeg = FALSE ;
				}
				if (i == nSegments - 1)
				{
					for (ndxLight = 0 ; ndxLight < Segments[0].nLights ; ndxLight ++)
					{
						pDev->SetLight(nActiveTrackLights, &Segments[0].lytLights[ndxLight]) ;
						pDev->LightEnable(nActiveTrackLights, TRUE) ;
						nActiveTrackLights ++ ;
					}
					bDoNextSeg = FALSE ;
					bDoPrevSeg = TRUE ;
				}

				if (bDoNextSeg)
					for (int ndxLight = 0 ; ndxLight < Segments[i+1].nLights ; ndxLight ++)
					{
						pDev->SetLight(nActiveTrackLights, &Segments[i+1].lytLights[ndxLight]) ;
						pDev->LightEnable(nActiveTrackLights, TRUE) ;
						nActiveTrackLights ++ ;
					}
				if (bDoPrevSeg)
					for (int ndxLight = 0 ; ndxLight < Segments[i-1].nLights ; ndxLight ++)
					{
						pDev->SetLight(nActiveTrackLights, &Segments[i-1].lytLights[ndxLight]) ;
						pDev->LightEnable(nActiveTrackLights, TRUE) ;
						nActiveTrackLights ++ ;
					}

				// now, render.			
				CRenderObject *ro = &Segments[i].ro ;
				if (!bShowCDNet)
				{
					//m_pd3dDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE) ;
					//m_pd3dDevice->SetRenderState(D3DRENDERSTATE_SRCBLEND, m_SB) ;
					//m_pd3dDevice->SetRenderState(D3DRENDERSTATE_DESTBLEND, m_DB) ;

					pDev->SetRenderState(D3DRENDERSTATE_COLORKEYENABLE, TRUE);
					ro->RenderOptimal(pDev, pTex) ;
					pDev->SetRenderState(D3DRENDERSTATE_COLORKEYENABLE, FALSE);
					
					//m_pd3dDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE) ;
				}
				else
				{
					x4lt *p ;
					p = (x4lt*)ro->GetFirstTriangle() ;
					while (p)
					{
						if (p->flag == 2) // CD Net
						{
							pDev->SetRenderState(D3DRENDERSTATE_FILLMODE, D3DFILL_WIREFRAME) ;
							p->flag = 0 ;
						}
						else
							pDev->SetRenderState(D3DRENDERSTATE_FILLMODE, D3DFILL_SOLID) ;


						pDev->SetTexture(0, pTex[p->ndxTex]) ;
						pDev->DrawPrimitive
									(D3DPT_TRIANGLELIST,
									 D3DFVF_VERTEX,
									 p->Points,
									 3,
									 0) ;
 
						p = (x4lt*)p->pNext ;
					}
				}
				*pnRenderedPolysTrack += ro->GetTriangleCount() ;

				// turn off lights.
				for (ndxLight = 0 ; ndxLight < nActiveTrackLights ; ndxLight ++)
				{
					pDev->LightEnable(ndxLight, FALSE) ;
				}

				// render bounding volumes.
				/*if (bShowBSs)
				{
					pDev->SetTexture (0, NULL) ;
					pDev->DrawIndexedPrimitive
										(D3DPT_TRIANGLELIST,
										 D3DFVF_LVERTEX,
										 ro->m_pVerticesBS,
										 ro->m_dwNumVerticesBS,
										 ro->m_pIndicesBS,
										 ro->m_dwNumIndicesBS,
										 0) ;

					pDev->SetRenderState(D3DRENDERSTATE_LIGHTING, FALSE) ;
					pDev->SetMaterial(&mtrTrack) ;
					D3DVECTOR v[36];
					ro->GetAABB (&v[0]) ;
					for (int k = 0 ; k < 36 ; k += 3)
					{
						D3DLVERTEX vs [3] ;

						vs[0] = D3DLVERTEX(v[k],   D3DRGBA (1.0f - 1,
														1,
														0, 0.2), D3DRGB(0,0,0), 0, 0);
						vs[1] = D3DLVERTEX(v[k+1], D3DRGBA (1.0f - 1,
														1,
														0, 0.2), D3DRGB(0,0,0), 0, 0) ;
						vs[2] = D3DLVERTEX(v[k+2], D3DRGBA (1.0f - 1,
														1,
														0, 0.2), D3DRGB(0,0,0), 0, 0) ;

						pDev->DrawPrimitive (D3DPT_TRIANGLELIST, D3DFVF_LVERTEX, vs, 3, 0) ;
					}
				}*/
			}
		}
	}

/*
 *
 * Sorts all the track lights and writes into pndxSeg and pdxLight
 * the segment ndxs and light ndxs closest to the supplied point.
 *
 * Maybe could be optimized.
 *
 */
	void CTrack::ComputeClosestLights(
										D3DVECTOR *pvEyePt,
										int nLights,
										int *pndxSeg,
										int *pndxLight
									  )
	{
		typedef struct
		{
			int ndxSeg, ndxLight ;
			float d ;
		} _TRACKLIGHTINFO ;
		_TRACKLIGHTINFO li[1024] ;
		int nTrackLights = 0 ;
		int ndxSortedLights = 0 ;

		// get distances.
		for (int ndxSeg = 0 ; ndxSeg < nSegments ; ndxSeg ++)
			for (int ndxLight = 0 ; ndxLight < Segments[ndxSeg].nLights ; ndxLight ++)
			{
				li[nTrackLights].ndxSeg = ndxSeg ;
				li[nTrackLights].ndxLight = ndxLight ;
				li[nTrackLights].d = Magnitude(*pvEyePt - Segments[ndxSeg].lytLights[ndxLight].dvPosition) ;
				nTrackLights ++ ;
			}
		
		// sort.
		for (int i = 0 ; i < nLights ; i ++)
		{
			float fBestD = 100000.0f ;
			int ndxBest ;
			for (int ndxLight = 0 ; ndxLight < nTrackLights ; ndxLight ++)
				if (li[ndxLight].d < fBestD && li[ndxLight].d > -1)
				{
					fBestD = li[ndxLight].d ;
					ndxBest = ndxLight ;
				}

			pndxSeg[ndxSortedLights] = li[ndxBest].ndxSeg ;
			pndxLight[ndxSortedLights] = li[ndxBest].ndxLight ;
			ndxSortedLights ++ ;
			li[ndxBest].d = -1 ;
		}
	}
	
/*
 *
 * Creates the track, seg. by seg.
 *
 */
	HRESULT CTrack::CreateTrack(LPDIRECT3D7 pD3D)
	{
		int j = nSegments ;
		
		{
			if (nSegments == MAX_SEGS)
				Msg("err: CTrack::CreateTrack() nSegments > MAX_SEGS") ;

			Segments[nSegments].ro.m_dwFVF = D3DFVF_VERTEX ;
			//Segments[nSegments].ro.m_dwFVF = MYFVF_HWVERTEX ;
			Segments[nSegments].ro.OneTimeInit() ;

			if (j == 0)
			{
				Segments[nSegments].vStart = tdefTest.vStart ;
				Segments[nSegments].fStartOrientation = 0.0f ;
				Segments[nSegments].fLBStartHeight = tdefTest.fLBStartHeight[0] ;
				Segments[nSegments].fRBStartHeight = tdefTest.fRBStartHeight[0] ;
				Segments[nSegments].fStartWidth = tdefTest.fStartWidth[0] ;
			}
			else
			{
				Segments[nSegments].fStartWidth = Segments[nSegments-1].fEndWidth ;
				Segments[nSegments].vStart = Segments[nSegments-1].vEnd ;
				Segments[nSegments].fStartOrientation = Segments[nSegments-1].fEndOrientation ;
				Segments[nSegments].fLBStartHeight = tdefTest.fLBStartHeight[nSegments];//Segments[nSegments-1].fLBEndHeight ;
				Segments[nSegments].fRBStartHeight = tdefTest.fRBStartHeight[nSegments];//Segments[nSegments-1].fRBEndHeight ;
			}
			
			Segments[nSegments].nDecals = 0 ;
			Segments[nSegments].nAVIs = 0 ;

			Segments[nSegments].ndxStartFPP = nFlightPathPoints ;
			if (AddBend2 ((float)tdefTest.nSide[j],
						  tdefTest.nSteps[j],
						  tdefTest.fA[j],
						  tdefTest.fB[j],
						  tdefTest.fSineStart[j],
						  tdefTest.fSinePerc[j],
						  tdefTest.fSineMag[j],
						  tdefTest.fLBHeightDelta[j],
						  tdefTest.fRBHeightDelta[j],
						  tdefTest.fWidthDelta[j],
						  FALSE, /*j == 4,*/
						  32,
						  5) == S_FALSE)
			{
				Msg("FAIL: AddBend2") ;
				return S_FALSE ;
			}
			Segments[nSegments].ndxEndFPP = nFlightPathPoints - 1 ;
			
			tdefTest.nTotalFPPs += tdefTest.nSteps[j] ;
			
		//
		// Add lights @ regular intervals.
		//
			Segments[nSegments].nLights = 0 ;
			float fDistanceToLastLight = 0.0f ;
			float fMaxDistanceBetweenLights = 150.0f ;
			for (unsigned int ndxStepFPP = Segments[nSegments].ndxStartFPP ;
				     ndxStepFPP < Segments[nSegments].ndxEndFPP ; ndxStepFPP ++)

			{
				if (fDistanceToLastLight > fMaxDistanceBetweenLights)
				{
					if (Segments[nSegments].nLights == MAX_LIGHTS_PER_SEG)
						Msg("err: CTrack::CreateTrack() nLights > MAX_LIGHTS_PER_SEG") ;

					AddLight(vFlightPathPoints[ndxStepFPP] + D3DVECTOR(0,10,0), 0.1f, 0.1f, 0.9f) ;
					fDistanceToLastLight = 0.0f ;
				}
				else
				{
					if (ndxStepFPP > 0)
					{
						D3DVECTOR d = vFlightPathPoints[ndxStepFPP] - vFlightPathPoints[ndxStepFPP-1] ;
						fDistanceToLastLight += Magnitude(d) ;
					}
				}
			}

		//
		// Add track objects with associated light.
		//
			Segments[nSegments].nTOs = 0 ;

			if (nSegments == 0)
			{
				D3DVECTOR v = vFlightPathPoints[Segments[nSegments].ndxStartFPP] ;
				AddLight(v + D3DVECTOR(0,40,0), 1.0f, 1.0f, 1.0f) ;
			}
			else
			{
				if (nSegments != tdefTest.nSegs - 1) // we love cherries...
				{
					D3DVECTOR v = vFlightPathPoints[Segments[nSegments].ndxStartFPP] ;
					Segments[nSegments].pto[0] = new CTrackObject(0) ;
					Segments[nSegments].pto[0]->Init(&(v + D3DVECTOR(0, 5, 0))) ;
					if (FAILED(Segments[nSegments].pto[0]->MakeVB(pD3D, pd3dDevice)))
						return S_FALSE ;

					AddLight(v + D3DVECTOR(0,10,0), 1.0f, 0.0f, 0.0f) ;
					Segments[nSegments].nTOs ++ ;
				}
				if (nSegments % 2 == 0) // and dolphins are good too.
				{
					D3DVECTOR v = vFlightPathPoints[Segments[nSegments].ndxStartFPP + ((Segments[nSegments].ndxEndFPP - Segments[nSegments].ndxStartFPP) / 2)] ;
					Segments[nSegments].pto[1] = new CTrackObject(2) ;
					Segments[nSegments].pto[1]->Init(&(v + D3DVECTOR(0, 7, 0))) ;
					if (FAILED(Segments[nSegments].pto[1]->MakeVB(pD3D, pd3dDevice)))
						return S_FALSE ;

					AddLight(v + D3DVECTOR(0,10,0), 0.0f, 1.0f, 0.0f) ;
					Segments[nSegments].nTOs ++ ;
				}
			}

		//
		// Commit & optimize.
		//
			for (int i = 0 ; i < Segments[nSegments].nDecals ; i ++)
				if (FAILED(Segments[nSegments].proDecals[i]->IndexToList()))
					return S_FALSE ;

			for (i = 0 ; i < Segments[nSegments].nAVIs ; i ++)
				if (FAILED(Segments[nSegments].proAVIs[i]->IndexToList()))
					return S_FALSE ;

			if (FAILED(Segments[nSegments].ro.IndexToList()))
				return S_FALSE ;

			if (FAILED(Segments[nSegments].ro.MakeVB(pD3D, pd3dDevice)))
				return S_FALSE ;

			Segments[nSegments].ro.m_bApplyD3DLightingEngine = TRUE ;

			nSegments ++ ;
		}

		return S_OK ;
	}
		
/*
 *
 * Releases the track.
 *
 */
	void CTrack::ReleaseTrack (void)
	{
		for (int i = 0 ; i < nSegments ; i ++)
		{
			Segments[i].ro.Release() ;

			for (int j = 0 ; j < Segments[i].nTOs ; j ++)
				if (Segments[i].pto[j])
					delete Segments[i].pto[j] ;

			for (j = 0 ; j < Segments[i].nDecals ; j ++)
				if (Segments[i].proDecals[j])
				{
					Segments[i].proDecals[j]->Release() ;
					delete Segments[i].proDecals[j] ;
				}

			for (j = 0 ; j < Segments[i].nAVIs ; j ++)
				if (Segments[i].proAVIs[j])
				{
					Segments[i].proAVIs[j]->Release() ;
					delete Segments[i].proAVIs[j] ;
				}
		}
		
		nSegments = 0 ;
	}
	
/*
 *
 * Returns the number of base polygons used in the whole track.
 *
 */
	unsigned CTrack::GetTriangleCount (void)
	{
		unsigned n = 0 ;
		
		for (int i = 0 ; i < nSegments ; i ++)
			n += Segments[i].ro.GetTriangleCount() ;
		
		return n ;
	}

/*
 *
 * Determines how far across (0 -> 1) a given point is, between two flight-path points.
 *
 */
	float CTrack::GetIntervalFPPs(unsigned ndxFPP1, unsigned ndxFPP2, D3DVECTOR *v)
	{
		D3DVECTOR v1, v2, d, t, i ;
		v1 = vFlightPathPoints[ndxFPP1] ;
		v2 = vFlightPathPoints[ndxFPP2] ;

		d.x = v->x - v1.x ;
		d.z = v->z - v1.z ;
		float b = (float)sqrt(d.x * d.x + d.z * d.z) ;

		d.x = v2.x - v->x ;
		d.z = v2.z - v->z ;
		float c = (float)sqrt(d.x * d.x + d.z * d.z) ;

		t.x = v2.x - v1.x ;
		t.z = v2.z - v1.z ;
		float a = (float)sqrt(t.x * t.x + t.z * t.z) ;

		float X = ((a*a + b*b - c*c) / (2*a*b))*b ;

	
		return X / a ;
	}

/*
 *
 *
 *
 */
	int CTrack::GetSegmentNoFromFPP(unsigned ndxFPP)
	{
		for (int i = 0 ; i < nSegments ; i ++)
			if (ndxFPP >= Segments[i].ndxStartFPP && ndxFPP <= Segments[i].ndxEndFPP)
				return i ;
		return -1 ;
	}

/*
 * 
 * Determines absolute distance from given point to specified flight-path point.
 *
 */
	float CTrack::GetDistanceToFPP(unsigned ndxFPP, D3DVECTOR *v)
	{
		D3DVECTOR v1, d ;
		v1 = vFlightPathPoints[ndxFPP] ;

		d.x = (float)fabs(v1.x - v->x) ;
		d.y = (float)fabs(v1.y - v->y) ;
		d.z = (float)fabs(v1.z - v->z) ;
		return (float)(sqrt(d.x * d.x + d.z * d.z + d.y * d.y)) ;
	}

/*
 *
 * Determines the horizontal plane (x and z) distance from given point to specified flight-path point.
 *
 */
	float CTrack::GetHorizDistanceToFPP(unsigned ndxFPP, D3DVECTOR *v)
	{
		D3DVECTOR v1, d ;
		v1 = vFlightPathPoints[ndxFPP] ;

		d.x = (float)fabs(v1.x - v->x) ;
		d.z = (float)fabs(v1.z - v->z) ;
		return (float)(sqrt(d.x * d.x + d.z * d.z)) ;
	}
/*
 *
 * Determines if a given point is between two flight-path points, or not.
 *
 */
	BOOL CTrack::GetBetweenFPPs(unsigned ndxFPP1, unsigned ndxFPP2, D3DVECTOR *v)
	{
		D3DVECTOR v1, v2, d, t, i ;
		v1 = vFlightPathPoints[ndxFPP1] ;
		v2 = vFlightPathPoints[ndxFPP2] ;
		
		d.x = v->x - v1.x ;
		d.z = v->z - v1.z ;

		t.x = v2.x - v1.x ;
		t.z = v2.z - v1.z ;

		if (t.z > t.x)
		{
			if (t.z > 0) return (d.z > 0) ;
			if (t.z <= 0) return (d.z <= 0) ;
		}
		if (t.x > t.z)
		{
			if (t.x > 0) return (d.x > 0) ;
			if (t.x <= 0) return (d.x <= 0) ;
		}
		return TRUE ;
	}

/*
 *
 * Determines the index of the pre-computed flight-path point closest to the supplied vector, v.
 *
 * TODO: When called iteratively from CFighter::Move(), this really hurts FPS.
 *
 */
	unsigned CTrack::GetNearestFPPndx(D3DVECTOR *v)
	{
		float bd = 1000.0f ;
		unsigned bi ;

		for (unsigned i = 0 ; i < nFlightPathPoints ; i ++)
		{
			float d ;
			d = (float)fabs(Magnitude(*v - vFlightPathPoints[i])) ;
			if (d < bd)
			{
				bd = d ;
				bi = i ;
			}
		}
		return bi ;
	}

/*
 *
 * Determines the index of the pre-computed flight-path point *2nd* closest to the
 * supplied vector, v.
 *
 */
	unsigned CTrack::GetSecondNearestFPPndx(D3DVECTOR *v)
	{
		float bd = 1000.0f,		// best distance, second best distance.
			  sbd = 1000.0f ; 

		unsigned bi,			// best index, second best index.
				 sbi ;		

	// get closest:
		for (unsigned i = 0 ; i < nFlightPathPoints ; i ++)
		{
			float dx, dy, dz, d ;
			dx = (float)fabs(v->x - vFlightPathPoints[i].x) ;
			dy = (float)fabs(v->y - vFlightPathPoints[i].y) ;
			dz = (float)fabs(v->z - vFlightPathPoints[i].z) ;
			d = dx + dy + dz ;
			if (d < bd)
			{
				bd = d ;
				bi = i ;
			}
		}
	
	// now get second closest:
		for (i = 0 ; i < nFlightPathPoints ; i ++)
		{
			float dx, dy, dz, d ;
			dx = (float)fabs(v->x - vFlightPathPoints[i].x) ;
			dy = (float)fabs(v->y - vFlightPathPoints[i].y) ;
			dz = (float)fabs(v->z - vFlightPathPoints[i].z) ;
			d = dx + dy + dz ;
			if (d < sbd && bi != i)
			{
				sbd = d ;
				sbi = i ;
			}
		}
		return sbi ;
	}

/*
 *
 * Returns the index of the FPP the specified number of steps before or after
 * the supplied index.
 *
 */
	unsigned CTrack::GetFPPndx(unsigned ndxFPP, int nStep)
	{
		unsigned ndx = ndxFPP ;

		for (int i = 0 ; i < abs(nStep) ; i ++)
		{
			if (nStep > 0)
			{
				if (/*ndxFPP*/ndx < nFlightPathPoints - 1)
					ndx ++ ;
				else
					ndx = 0 ;
			}
			else
			{
				if (/*ndxFPP*/ndx > 0)
					ndx -- ;
				else
					ndx = nFlightPathPoints - 1 ;
			}
		}
		
		return ndx ;
	}

/*
 *
 * Builds a graduated banking of quads for the sides of the track, based on
 * the supplied reference points.
 *
 */
	HRESULT CTrack::AddBank2 (D3DVECTOR *vRef1,
							  D3DVECTOR *vRef2,
							  int nSteps,
							  float fHeightStart,
							  float fHeightEnd,
							  float fSide,
							  float fBankSide,
							  int ndxTex,
							  float fTVStart,
							  float fTVEnd,
							  float fTUStart,
							  float fTUEnd,

							  BOOL bStartBuildLeftAVI,
							  BOOL bStartBuildRightAVI,

							  BOOL bStartBuildLeftDecal,
							  int  nSpecifiedLeftDecalLen,
							  int  nSpecifiedLeftDecalHeight,
							  int  nSpecifiedLeftDecalStart,
							  int  ndxLeftDecalTex,

							  BOOL bStartBuildRightDecal,
							  int  nSpecifiedRightDecalLen,
							  int  nSpecifiedRightDecalHeight,
							  int  nSpecifiedRightDecalStart,
							  int  ndxRightDecalTex
							 )
	{
		D3DVECTOR vTR, vTL, vBR, vBL ;
		float fStepHeightsStart[16], fStepHeightsEnd[16], fStepCs[16] ;
		float fStepHeight = 0.1f ;
		float fAngleOfIncline [16] ;
		float fTotalBankLength = 0.0f ;
		float fBankLength [16] ;
		static i = 0 ;
		int ndxTexRumble = TRACK_TEX_START + 3 ;

		static int nLeftAVILen = 4 ;
		static BOOL bBuildingLeftAVI = FALSE ;
		static int nLeftAVIStep = 0 ;
		static D3DVECTOR vLeftAVI_TR, vLeftAVI_TL, vLeftAVI_BR, vLeftAVI_BL ;
		static int nRightAVILen = 4 ;
		static BOOL bBuildingRightAVI = FALSE ;
		static int nRightAVIStep = 0 ;
		static D3DVECTOR vRightAVI_TR, vRightAVI_TL, vRightAVI_BR, vRightAVI_BL ;

		static int nLeftDecalLen, nLeftDecalHeight, nLeftDecalStart ;
		static BOOL bBuildingLeftDecal = FALSE ;
		static int nLeftDecalStep = 0 ;
		static D3DVECTOR vLeftDecal_TR, vLeftDecal_TL, vLeftDecal_BR, vLeftDecal_BL ;
		
		static int nRightDecalLen, nRightDecalHeight, nRightDecalStart ;
		static BOOL bBuildingRightDecal = FALSE ;
		static int nRightDecalStep = 0 ;
		static D3DVECTOR vRightDecal_TR, vRightDecal_TL, vRightDecal_BR, vRightDecal_BL ;

		if (bStartBuildRightDecal)
		{
			nRightDecalLen = nSpecifiedRightDecalLen ;
			nRightDecalStart = nSpecifiedRightDecalStart ;
			nRightDecalHeight = nSpecifiedRightDecalHeight ;
			bBuildingRightDecal = TRUE ;
		}
		if (bStartBuildLeftDecal)
		{
			nLeftDecalLen = nSpecifiedLeftDecalLen ;
			nLeftDecalStart = nSpecifiedLeftDecalStart ;
			nLeftDecalHeight = nSpecifiedLeftDecalHeight ;
			bBuildingLeftDecal = TRUE ;
		}
		
		if (bStartBuildLeftAVI)
			bBuildingLeftAVI = TRUE ;
		if (bStartBuildRightAVI)
			bBuildingRightAVI = TRUE ;


	//
	// Sample y = x * (x / 50) for the curve of the bank:
	//
		fStepHeightsStart[0] = 0.0f ;
		fStepHeightsEnd[0] = 0.0f ;
		for (int nStep = 1 ; nStep <= nSteps ; nStep ++)
		{
			float mx2 = ((nSteps) * ((nSteps) / 500.0f)) ;
			float cx2 = ((nStep * (nStep / 500.0f))) ;
			float c, p ;
			int ndx = nStep ;

			c = cx2 / mx2 ;
			p = c * fHeightStart ;

			fStepCs[ndx] = c ;
			fStepHeightsStart[ndx] = c * fHeightStart ; 
			fStepHeightsEnd[ndx]   = c * fHeightEnd ;   
	
			float o = fStepHeightsEnd[nStep] - fStepHeightsEnd[nStep-1] ;
			float a = (BANK_WIDTH / (float)BANK_GRADUATIONS) ;
			float h = (float)sqrt(o*o + a*a) ;

			fTotalBankLength += h ;
			fBankLength [ndx] = h ;

			float oa = o / a ;
			if (oa > 1.0f)
				oa = 1.0f ;
			if (oa < -1.0f)
				oa = -1.0f ;
			fAngleOfIncline [ndx] = (float)acos (oa) * g_RADTODEG ;
		}

	//
	// Build quads on sampled points:
	//
		float tx1, tx2, txmax, tx1e, tx2e ;
		txmax = fTUStart + fTotalBankLength / TEX_TO_ABS ;

		if (fBankSide == +1)
		{
			if (bBuildingLeftAVI)
				nLeftAVIStep ++ ;
			
			if (bBuildingLeftDecal)
				nLeftDecalStep ++ ;

			for (int x = 0 ; x < nSteps ; x ++)
			{
				D3DVECTOR vTiles_BL, vTiles_BR, vTiles_TL, vTiles_TR ;
				
				if (x == 0)
				{
					tx1  = fTUStart ;
					tx1e = fTUEnd ;
				}
				else
				{
					tx1  = tx2 ;
					tx1e = tx2e ;
				}
				
				tx2  = tx1  + (fBankLength[x+1] / TEX_TO_ABS) ;
				tx2e = tx1e + (fBankLength[x+1] / TEX_TO_ABS) ;
				
				vTiles_BL = D3DVECTOR (vRef1[x].x,	 vRef1[x].y,   vRef1[x].z) ;
				vTiles_BR = D3DVECTOR (vRef1[x+1].x, vRef1[x+1].y, vRef1[x+1].z) ;
				vTiles_TL = D3DVECTOR (vRef2[x].x,   vRef2[x].y,   vRef2[x].z) ;
				vTiles_TR = D3DVECTOR (vRef2[x+1].x, vRef2[x+1].y, vRef2[x+1].z) ;

				vTiles_BL.y += fStepHeightsStart [x] ;
				vTiles_TL.y += fStepHeightsEnd [x] ;
				vTiles_BR.y += fStepHeightsStart [x+1] ;
				vTiles_TR.y += fStepHeightsEnd [x+1] ;
 
				if (fSide == +1)
				{
					if (AddSingleRect (
									   vTiles_TR, tx2e, fTVEnd,
									   vTiles_TL, tx1e, fTVEnd,
									   vTiles_BR, tx2, fTVStart,
									   vTiles_BL, tx1, fTVStart,
									   ndxTex, D3DVECTOR(0,1,0), TRUE) == NULL)
						return S_FALSE ;

					// AVIs
					if (bBuildingLeftAVI && (x == 3 || x == 2))
					{
						if (nLeftAVIStep == 1)//left
						{
							if (x == 3)//top
								vLeftAVI_TL = vTiles_BR ;
							if (x == 2)//bot
								vLeftAVI_BL = vTiles_BL ;
						}
						if (nLeftAVIStep == nLeftAVILen)//right
						{
							if (x == 3)//top
								vLeftAVI_TR = vTiles_TR ;
							if (x == 2)//bot
								vLeftAVI_BR = vTiles_TL ;
						}
					}
					// Decals
 					if (bBuildingLeftDecal && (x == nSpecifiedLeftDecalStart+nSpecifiedLeftDecalHeight || x == nSpecifiedLeftDecalStart))
					{
						if (nLeftDecalStep == 1)//left
						{
							if (x == nSpecifiedLeftDecalStart+nSpecifiedLeftDecalHeight)//top
								vLeftDecal_TL = vTiles_BR ;
							if (x == nSpecifiedLeftDecalStart)//bot
								vLeftDecal_BL = vTiles_BL ;
						}
						if (nLeftDecalStep == nLeftDecalLen)//right
						{
							if (x == nSpecifiedLeftDecalStart+nSpecifiedLeftDecalHeight)//top
								vLeftDecal_TR = vTiles_TR ;
							if (x == nSpecifiedLeftDecalStart)//bot
								vLeftDecal_BR = vTiles_TL ;
						}
					}
					// rumble strip
					if (x == 0 || x == 2)
						if (AddSingleRect (
										   vTiles_TR, tx2e/2, fTVEnd/2,
										   vTiles_TL, tx1e/2, fTVEnd/2,
										   vTiles_BR, tx2/2, fTVStart/2,
										   vTiles_BL, tx1/2, fTVStart/2,
										   ndxTexRumble, D3DVECTOR(0,1,0), FALSE) == NULL)
							return S_FALSE ;
				}
				else
				{
					if (AddSingleRect (
									   vTiles_TL, tx1e, fTVEnd,
									   vTiles_TR, tx2e, fTVEnd,
									   vTiles_BL, tx1, fTVStart,
									   vTiles_BR, tx2, fTVStart,
									   ndxTex, D3DVECTOR(0,1,0), TRUE) == NULL)
						return S_FALSE ;
					
					// rumble strip
					if (x == 0 || x == 2)
						if (AddSingleRect (
										   vTiles_TL, tx1e/2, fTVEnd/2,
										   vTiles_TR, tx2e/2, fTVEnd/2,
										   vTiles_BL, tx1/2, fTVStart/2,
										   vTiles_BR, tx2/2, fTVStart/2,
										   ndxTexRumble, D3DVECTOR(0,1,0), FALSE) == NULL)
							return S_FALSE ;
				}
			}
		}
		else
		{
			if (bBuildingRightAVI)
				nRightAVIStep ++ ;
			
			if (bBuildingRightDecal)
				nRightDecalStep ++ ;

			for (int x = nSteps - 1 ; x >= 0 ; x --)
			{
				D3DVECTOR vTiles_BL, vTiles_BR, vTiles_TL, vTiles_TR ;
				
				// DODGY .05!
				if (x == nSteps - 1)
					tx1 = fTUStart ;//.05
				else
					tx1 = tx2 ;
				tx2 = tx1 + (fBankLength[nSteps-x] / TEX_TO_ABS) ;

				vTiles_BL = D3DVECTOR (vRef1[x].x,	 vRef1[x].y,   vRef1[x].z) ;
				vTiles_BR = D3DVECTOR (vRef1[x+1].x, vRef1[x+1].y, vRef1[x+1].z) ;
				vTiles_TL = D3DVECTOR (vRef2[x].x,   vRef2[x].y,   vRef2[x].z) ;
				vTiles_TR = D3DVECTOR (vRef2[x+1].x, vRef2[x+1].y, vRef2[x+1].z) ;

				vTiles_BL.y += fStepHeightsStart [nSteps-x] ;
				vTiles_TL.y += fStepHeightsEnd [nSteps-x] ;
				vTiles_BR.y += fStepHeightsStart [nSteps-x-1] ;
				vTiles_TR.y += fStepHeightsEnd [nSteps-x-1] ;
 
				if (fSide == +1)
				{
					if (AddSingleRect (
									   vTiles_TR, tx1, fTVEnd,
									   vTiles_TL, tx2, fTVEnd,
									   vTiles_BR, tx1, fTVStart,
									   vTiles_BL, tx2, fTVStart,
 									   ndxTex, D3DVECTOR(0,1,0), TRUE) == NULL)
						return S_FALSE ;

					// AVIs
					if (bBuildingRightAVI && (x == nSteps-4 || x == nSteps-3))
					{
						if (nRightAVIStep == 1)//Right
						{
							if (x == nSteps-3)//top
								vRightAVI_TL = vTiles_BR ;
							if (x == nSteps-4)//bot
								vRightAVI_BL = vTiles_BL ;
						}
						if (nRightAVIStep == nRightAVILen)//right
						{
							if (x == nSteps-3)//top
								vRightAVI_TR = vTiles_TR ;
							if (x == nSteps-4 )//bot
								vRightAVI_BR = vTiles_TL ;
						}
					}
					// Decals
 					if (bBuildingRightDecal && (x == nSteps-1-nSpecifiedLeftDecalStart ||
												x == nSteps-1-nSpecifiedLeftDecalStart-nSpecifiedLeftDecalHeight))
					{
						if (nRightDecalStep == 1)//Right
						{
							if (x == nSteps-1-nSpecifiedLeftDecalStart)//top
								vRightDecal_TL = vTiles_BR ;
							if (x == nSteps-1-nSpecifiedLeftDecalStart-nSpecifiedLeftDecalHeight)//bot
								vRightDecal_BL = vTiles_BL ;
						}
						if (nRightDecalStep == nRightDecalLen)//right
						{
							if (x == nSteps-1-nSpecifiedLeftDecalStart)//top
								vRightDecal_TR = vTiles_TR ;
							if (x == nSteps-1-nSpecifiedLeftDecalStart-nSpecifiedLeftDecalHeight)//bot
								vRightDecal_BR = vTiles_TL ;
						}
					}

					// rumble strip
					if (x == nSteps - 1 || x == 2)
						if (AddSingleRect (
										   /*vTiles_TR, 1, 0,
										   vTiles_TL, 0, 0,
										   vTiles_BR, 0, 1,
										   vTiles_BL, 1, 1,*/

										   vTiles_TR, tx1/2, fTVEnd/2,
										   vTiles_TL, tx2/2, fTVEnd/2,
										   vTiles_BR, tx1/2, fTVStart/2,
										   vTiles_BL, tx2/2, fTVStart/2,

										   ndxTexRumble, D3DVECTOR(0,1,0), TRUE) == NULL)
							return S_FALSE ;
				}
				else
				{
					if (AddSingleRect (
									   vTiles_TL, tx2, fTVEnd,
									   vTiles_TR, tx1, fTVEnd,
									   vTiles_BL, tx2, fTVStart,
									   vTiles_BR, tx1, fTVStart,
									   ndxTex, D3DVECTOR(0,1,0), TRUE) == NULL)
						return S_FALSE ;
					
					// rumble strip
					if (x == nSteps - 1 || x == 2)
						if (AddSingleRect (
										   vTiles_TL, tx2/2, fTVEnd/2,
										   vTiles_TR, tx1/2, fTVEnd/2,
										   vTiles_BL, tx2/2, fTVStart/2,
										   vTiles_BR, tx1/2, fTVStart/2,
										   ndxTexRumble, D3DVECTOR(0,1,0), TRUE) == NULL)
							return S_FALSE ;
				}
			}
		}
				
		//if (fSide == +1)
		{
			// Build AVIs
			if (nLeftAVIStep == nLeftAVILen)
			{
				bBuildingLeftAVI = FALSE ;
				nLeftAVIStep = 0 ;

				CRenderObject *paro ;
				paro = new CRenderObject() ;
				paro->OneTimeInit() ;
				paro->m_dwFVF = D3DFVF_LVERTEX ;
				Segments[nSegments].proAVIs[Segments[nSegments].nAVIs++] = paro ;

				if (AddSingleRectAVI (paro,
								   vLeftAVI_TR, 1, 1,
								   vLeftAVI_TL, 0, 1,
								   vLeftAVI_BR, 1, 0,
								   vLeftAVI_BL, 0, 0,
								   VID_TEX_START + 0, D3DVECTOR(0,1,0), FALSE) == NULL)
					return S_FALSE ;
			}
			if (nRightAVIStep == nRightAVILen)
			{
				bBuildingRightAVI = FALSE ;
				nRightAVIStep = 0 ;

				CRenderObject *paro ;
				paro = new CRenderObject() ;
				paro->OneTimeInit() ;
				paro->m_dwFVF = D3DFVF_LVERTEX ;
				Segments[nSegments].proAVIs[Segments[nSegments].nAVIs++] = paro ;

				if (AddSingleRectAVI (paro,
								   vRightAVI_TR, 1, 1,
								   vRightAVI_TL, 0, 1,
								   vRightAVI_BR, 1, 0,
								   vRightAVI_BL, 0, 0,
								   VID_TEX_START + 0, D3DVECTOR(0,1,0), FALSE) == NULL)
					return S_FALSE ;
			}

			// Build Decals
			if (bBuildingLeftDecal && nLeftDecalStep == nLeftDecalLen)
			{
				bBuildingLeftDecal = FALSE ;
				nLeftDecalStep = 0 ;
				
				CRenderObject *pdro ;
				pdro = new CRenderObject() ;
				pdro->OneTimeInit() ;
				pdro->m_dwFVF = D3DFVF_LVERTEX ;
				Segments[nSegments].proDecals[Segments[nSegments].nDecals++] = pdro ;

				if (AddSingleRectDecal (pdro,
								   vLeftDecal_TR, 1, 0,
								   vLeftDecal_TL, 0, 0,
								   vLeftDecal_BR, 1, 1,
								   vLeftDecal_BL, 0, 1,
								   ndxLeftDecalTex, D3DVECTOR(0,1,0), FALSE) == NULL)
					return S_FALSE ;
			}
			if (bBuildingRightDecal && nRightDecalStep == nRightDecalLen)
			{
				bBuildingRightDecal = FALSE ;
				nRightDecalStep = 0 ;
				
				CRenderObject *pdro ;
				pdro = new CRenderObject() ;
				pdro->OneTimeInit() ;
				pdro->m_dwFVF = D3DFVF_LVERTEX ;
				Segments[nSegments].proDecals[Segments[nSegments].nDecals++] = pdro ;

				if (AddSingleRectDecal (pdro,
								   vRightDecal_TR, 0, 1,
								   vRightDecal_TL, 1, 1,
								   vRightDecal_BR, 0, 0,
								   vRightDecal_BL, 1, 0,
								   ndxRightDecalTex, D3DVECTOR(0,1,0), FALSE) == NULL)
					return S_FALSE ;
			}
		}

		return S_OK ;
	}


/*
 *
 * Generates a bend consisting of base asymetric quads, based upon:
 *	
 *	y = sqrt (a*a * (1 - (x*x / b*b))) -- ellipse
 *
 * NOTE: this function does NOT produce hi-definition results as x approaches b, when 
 * sampled lineary. This leads to extreme curvature towards the end of the curve, and
 * shit graphics. So we sample *more* times, towards the end of the equation. This I call non-linear,
 * iterative sampling.
 *
 *		fSide				-1 = left, +1 = right, [+2 = straight.]
 *		nSteps				no. of iterations in the bend.
 *		aKMs				a in the ellipse equation.
 *		bKMs				b in the ellipse equation.
 *		ndxArrowTexStart	texture index to use for the banks on the bend's start and end domains.
 *		fSineStart			sin offset for height modulation.
 *		fSinePerc			amount of sin to sample for height modulation.
 *		fSineMag			sin multiplier for height modulation.
 *
 */
#ifdef DEBUG_SMALLTRACKSEGS
	#define MAX_STEPS 16
#else
	#define MAX_STEPS 256
#endif

	HRESULT CTrack::AddBend2(float  fSide,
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
							 int	nHeHeLen)
	{
	//
	// The static dimensions below are !!!DODGY!!! (they cause 'unknown exceptions')
	//
		float	  fHeights [MAX_STEPS] ;
		D3DVECTOR vRef [MAX_STEPS] [TILE_WIDTH + 1] ;
		D3DVECTOR vRefBankLeft [MAX_STEPS] [10 + 1] ;
		D3DVECTOR vRefBankRight [MAX_STEPS] [10 + 1] ;

		float SINGLE_TILE_WIDTH = Segments[nSegments].fStartWidth / (float)TILE_WIDTH ;

		float fWidth = SINGLE_TILE_WIDTH ;
		float fBL_x = Segments[nSegments].vStart.x,
			  fBL_y = Segments[nSegments].vStart.y,
			  fBL_z = Segments[nSegments].vStart.z ;
		int   nQuads = 0, ndxEndQuadA, ndxEndQuadB, ndxStartQuadA, ndxStartQuadB ;
		int	  nSteps2Use, ndxFirstFlightPathPoint = nFlightPathPoints ;

		D3DVECTOR vTiles_BL[MAX_STEPS*(TILE_WIDTH+1)],
				  vTiles_TL[MAX_STEPS*(TILE_WIDTH+1)],
				  vTiles_BR[MAX_STEPS*(TILE_WIDTH+1)],
				  vTiles_TR[MAX_STEPS*(TILE_WIDTH+1)] ;

		float	  fTUs_BL[MAX_STEPS] [TILE_WIDTH + 1],
				  fTUs_TL[MAX_STEPS] [TILE_WIDTH + 1],
				  fTUs_BR[MAX_STEPS] [TILE_WIDTH + 1],
				  fTUs_TR[MAX_STEPS] [TILE_WIDTH + 1] ;
		float	  fTVs_BL[MAX_STEPS] [TILE_WIDTH + 1],
				  fTVs_TL[MAX_STEPS] [TILE_WIDTH + 1],
				  fTVs_BR[MAX_STEPS] [TILE_WIDTH + 1],
				  fTVs_TR[MAX_STEPS] [TILE_WIDTH + 1] ;

		float	  fLBCurHeight, fRBCurHeight, fLBHeightDeltaI, fRBHeightDeltaI ;

		nSteps2Use = (int)(nSteps * 1.0) ;
	
		if (nSteps > MAX_STEPS)
			Msg("CTrack::AddBend2() - nSteps Warning") ;
		
		Segments[nSegments].fLBEndHeight = Segments[nSegments].fLBStartHeight + fLBHeightDelta ;
		Segments[nSegments].fRBEndHeight = Segments[nSegments].fRBStartHeight + fRBHeightDelta ;
		fLBCurHeight = Segments[nSegments].fLBStartHeight ;
		fRBCurHeight = Segments[nSegments].fRBStartHeight ;
		fLBHeightDeltaI = fLBHeightDelta / (float)nSteps ;
		fRBHeightDeltaI = fRBHeightDelta / (float)nSteps ;

	//
	// Sample sin(x) to produce height reference points:
	//
		for (int i = 0 ; i <= nSteps2Use ; i ++)
			fHeights [i] = fBL_y - (float)( sin((((float)i / (float)nSteps2Use) + fSineStart) * g_2_PI / fSinePerc) * fSineMag) ;

	//
	// Sample equation to produce the CURVE REFERENCE POINTS:
	//
		for (int x = 0 ; x <= TILE_WIDTH ; x ++)
			for (int i = 0 ; i <= nSteps2Use ; i ++)
			{
				float _a, _b, z ;
				float __b = bKMs + (((float)x / 8.0f) * fWidthDelta) ;

				if (i == nSteps2Use)
					Segments[nSegments].fEndBKMs = __b ;

				_a = aKMs * KMS_2_ABS + (SINGLE_TILE_WIDTH * x) ;
				_b = __b * KMS_2_ABS + (SINGLE_TILE_WIDTH * x) ;
				
				//linear sample: z = _b * ((float)i / (float)nSteps) ;
				//non-linear sample: z = _b * (1.0f - ((float)pow((double)i, 1.2f) / (float)pow((double)nSteps, 1.2f))) ;
				
				//non-linear, iterative sampling: 0.x is a a bit a magic no. here...
				float t = (float)(
					pow(i,			1.0f - ((float)(pow(i,0.6))/(float)(pow(nSteps2Use,0.6))))
						/ 
					pow(nSteps2Use,	1.0f - ((float)(pow(i,0.6))/(float)(pow(nSteps2Use,0.6))))) ;
				z = _b * (t) ;
				//now, the bunching of the z-values is proportional to x ^ 0.x,
				//giving us many *more* samples as x approaches b.

				float x2b2 = (z * z) / (_b * _b) ;

				vRef [i][x].x = fBL_x + ((float)sqrt(_a * _a * (1.0f - (x2b2))) - aKMs * KMS_2_ABS) ;
				vRef [i][x].y = fHeights [i] ;
				vRef [i][x].z = fBL_z + z ;

			//
			// Computer flight-path points:
			//
				if (x == TILE_WIDTH / 2 && i < nSteps2Use)
				{
					BOOL bAdd ;
					if (!bHeHe)
						bAdd = TRUE ;
					else
						bAdd = i < nHeHeStart || i > nHeHeStart + nHeHeLen ;

					if (bAdd)
					{
						ndxFlightPathPointSegment [nFlightPathPoints] = nSegments ;
						vFlightPathPoints [nFlightPathPoints ++] = vRef [i][x] ;
						if (nFlightPathPoints == MAX_FPPs)
							Msg("CTrack::AddBend2() - FPP Warning.") ;
					}
				}
			}
	//
	// Compute texture addresses:
	//
		for (x = 0 ; x < TILE_WIDTH ; x ++)
			for (int i = 0 ; i < nSteps2Use ; i ++)
			{
			//
			// Figure out how DEEP the quad is so we can texture it uniformly:
			//
				if (i == 0)
				{
					//if (nSegments == 0)
					{
						fTVs_BL[i][x] = 0.00f ;
						fTVs_BR[i][x] = 0.00f ;
					}
					/*else
					{
						fTVs_BL[i][x] = Segments[nSegments - 1].fTVs_TL_End[x] ;
						fTVs_BR[i][x] = Segments[nSegments - 1].fTVs_TR_End[x] ;
					}*/
				}
				else
				{
					// TL <--> BL thing.
					fTVs_BL[i][x] = fTVs_TL[i - 1][x] ;
					fTVs_BR[i][x] = fTVs_TR[i - 1][x] ;
				}
				float dx, dz, Z ;

				// left points.
				dx = (float)fabs(vRef[i][x].x - vRef[i + 1][x].x) ;
				dz = (float)fabs(vRef[i][x].z - vRef[i + 1][x].z) ;
				Z = (float)sqrt(dx*dx + dz*dz) ;
				fTVs_TL[i][x] = fTVs_BL[i][x] + 1.00f * (Z / TEX_TO_ABS) ;

				// right points.
				dx = (float)fabs(vRef[i][x+1].x - vRef[i+1][x+1].x) ;
				dz = (float)fabs(vRef[i][x+1].z - vRef[i+1][x+1].z) ;
				Z = (float)sqrt(dx*dx + dz*dz) ;
				fTVs_TR[i][x] = fTVs_BR[i][x] + 1.00f * (Z / TEX_TO_ABS) ;

			//
			// Find out how WIDE the quad is so we can texture it uniformly:
			//
				/*if (i == 0)
					if (nSegments == 0)
					{
						fTUs_BL[i][x] = 0.00f ;
						fTUs_TL[i][x] = 0.00f ;
					}
					else
					{
						fTUs_BL[i][x] = Segments[nSegments - 1].fTUs_TL_End[x] ;
						fTUs_TL[i][x] = Segments[nSegments - 1].fTUs_TL_End[x] ;
					}
				else*/
					if (x == 0)
					{
						fTUs_BL[i][x] = 0.00f ;
						fTUs_TL[i][x] = 0.00f ;
					}
					else
					{
						fTUs_BL[i][x] = fTUs_BR[i][x - 1] ;
						fTUs_TL[i][x] = fTUs_TR[i][x - 1] ;
					}

				float X ;

				dx = (float)fabs(vRef[i][x + 1].x - vRef[i][x].x) ;
				dz = (float)fabs(vRef[i][x + 1].z - vRef[i][x].z) ;
				X = (float)sqrt(dx*dx + dz*dz) ;
				fTUs_BR[i][x] = fTUs_BL[i][x] + 1.00f * (X / TEX_TO_ABS) ;

				dx = (float)fabs(vRef[i + 1][x + 1].x - vRef[i + 1][x].x) ;
				dz = (float)fabs(vRef[i + 1][x + 1].z - vRef[i + 1][x].z) ;
				X = (float)sqrt(dx*dx + dz*dz) ;
				fTUs_TR[i][x] = fTUs_TL[i][x] + 1.00f * (X / TEX_TO_ABS) ;

			//
			// Save end step tex. addresses for next seg.
			//
				if (i == nSteps2Use - 1)
				{
					Segments[nSegments].fTVs_TL_End[x] = fTVs_TL[i][x] ;
					Segments[nSegments].fTVs_TR_End[x] = fTVs_TR[i][x] ;
					Segments[nSegments].fTUs_TL_End[x] = fTUs_TL[i][x] ;
					Segments[nSegments].fTUs_TR_End[x] = fTUs_TR[i][x] ;
				}
			}
			
	//
	// Sample equation to produce the bank reference points:
	//
		int nBankTileWidth = BANK_GRADUATIONS ;
		float fBankWidth = BANK_WIDTH ;
		float fBankSingleTileWidth = fBankWidth / (float)nBankTileWidth ;

		for (x = 0 ; x <= nBankTileWidth ; x ++)
			for (int i = 0 ; i <= nSteps2Use ; i ++)
			{
				float _a, _b, z, __b ;

			// left bank:
				__b = bKMs ;
				_a = aKMs * KMS_2_ABS - fBankWidth + (fBankSingleTileWidth * x) ;
				_b = __b * KMS_2_ABS - fBankWidth + (fBankSingleTileWidth * x) ;
				//non-linear, iterative sampling: 0.x is a a bit a magic no. here...
				float t = (float)(
					pow(i,			1.0f - ((float)(pow(i,0.6))/(float)(pow(nSteps2Use,0.6))))
						/ 
					pow(nSteps2Use,	1.0f - ((float)(pow(i,0.6))/(float)(pow(nSteps2Use,0.6))))) ;
				z = _b * (t) ;
				float x2b2 = (z * z) / (_b * _b) ;
				vRefBankLeft [i][x].x = fBL_x + ((float)sqrt(_a * _a * (1.0f - (x2b2))) - aKMs * KMS_2_ABS) ;
				vRefBankLeft [i][x].y = fHeights [i] ;
				vRefBankLeft [i][x].z = fBL_z + z ;

			// right-bank:				
				__b = bKMs + (((float)TILE_WIDTH / 8.0f) * fWidthDelta) ;
				_a = aKMs * KMS_2_ABS + (SINGLE_TILE_WIDTH * TILE_WIDTH) + (fBankSingleTileWidth * x) ;
				_b = __b * KMS_2_ABS + (SINGLE_TILE_WIDTH * TILE_WIDTH) + (fBankSingleTileWidth * x) ;

				//non-linear, iterative sampling: 0.x is a a bit a magic no. here...
				t = (float)(
					pow(i,			1.0f - ((float)(pow(i,0.6))/(float)(pow(nSteps2Use,0.6))))
						/ 
					pow(nSteps2Use,	1.0f - ((float)(pow(i,0.6))/(float)(pow(nSteps2Use,0.6))))) ;
				z = _b * (t) ;
				x2b2 = (z * z) / (_b * _b) ;
				vRefBankRight [i][x].x = fBL_x + ((float)sqrt(_a * _a * (1.0f - (x2b2))) - aKMs * KMS_2_ABS) ;
				vRefBankRight [i][x].y = fHeights [i] ;//fBL_y ;fBL_y ;
				vRefBankRight [i][x].z = fBL_z + z ;
			}

	//
	// Rotate all reference points as required by the left- or right- handedness of the bend:
	//
		D3DVECTOR vSpinAround = vRef [0][TILE_WIDTH / 2] ;
		if (fSide == +1)
		{
			for (int x = 0 ; x <= TILE_WIDTH ; x ++)
				for (int i = 0 ; i <= nSteps2Use ; i ++)
				{
					RotateVectorZ(&vRef[i][x], 180, &vSpinAround) ;
					
					if (i < nSteps2Use)
						RotateVectorZ(&vFlightPathPoints[i+ndxFirstFlightPathPoint], 180, &vSpinAround) ;
				}

			for (x = 0 ; x <= nBankTileWidth ; x ++)
				for (int i = 0 ; i <= nSteps2Use ; i ++)
				{
					RotateVectorZ(&vRefBankLeft[i][x],  180, &vSpinAround) ;
					RotateVectorZ(&vRefBankRight[i][x], 180, &vSpinAround) ;
				}
		}

	//*************************************************************
	// Build track's flat asymetric quads, on the reference points:
	//
		for (i = 0 ; i < nSteps2Use ; i ++)
		{
			for (int x = 0 ; x < TILE_WIDTH ; x ++)
			{
				vTiles_BL [nQuads] = D3DVECTOR (vRef[i][x].x,	  vRef[i][x].y,		vRef[i][x].z) ;
				vTiles_BR [nQuads] = D3DVECTOR (vRef[i][x+1].x,	  vRef[i][x+1].y,	vRef[i][x+1].z) ;
				vTiles_TL [nQuads] = D3DVECTOR (vRef[i+1][x].x,	  vRef[i+1][x].y,   vRef[i+1][x].z) ;
				vTiles_TR [nQuads] = D3DVECTOR (vRef[i+1][x+1].x, vRef[i+1][x+1].y, vRef[i+1][x+1].z) ;
			
			//
			// Store segment's outmost quads, to calculate the orientation:
			//
				if (i == nSteps2Use - 1)
					if (x == 0)
						ndxEndQuadA = nQuads ;
					else
						if (x == TILE_WIDTH - 1)
							ndxEndQuadB = nQuads ;
				if (i == 0)
					if (x == 0)
						ndxStartQuadA = nQuads ;
					else
						if (x == TILE_WIDTH - 1)
							ndxStartQuadB = nQuads ;

			//
			// Compute start of segment summary data:
			//
				if (i == 0 && x == TILE_WIDTH - 1)
				{
					// hypotenuse is the track's width
					D3DVECTOR d ;
					float h, o, a ;
					d = vTiles_TR [ndxStartQuadB] - vTiles_TL [ndxStartQuadA] ;
					o = d.z ;
					a = d.x ;
					h = (float)sqrt(a * a + o * o) ;
					Segments[nSegments].fStartWidth = h ;
				}
				
				unsigned tex ;

			//
			// Add the quad:
			//
				tex = TRACK_TEX_START + 0 ;
				//tex = TRACK_TEX_START + 9 ;
				
				if (nSegments == 0 && i < 2) // start/finish grid tex.
				{
					fTUs_TR[i][x] /= 8 ;
					fTUs_TL[i][x] /= 8 ;
					fTUs_BR[i][x] /= 8 ;
					fTUs_BL[i][x] /= 8 ;

					fTVs_TR[i][x] /= 8 ;
					fTVs_TL[i][x] /= 8 ;
					fTVs_BR[i][x] /= 8 ;
					fTVs_BL[i][x] /= 8 ;

					tex = TRACK_TEX_START + 10 ;
				}

				BOOL bAdd ;
				if (!bHeHe)
					bAdd = TRUE ;
				else
					bAdd = i < nHeHeStart || i > nHeHeStart + nHeHeLen ;

				x4lt *p ;
				if (fSide == +1)
				{
					if (bAdd)
						if ((p = AddSingleRect (vTiles_TR[nQuads], fTUs_TR[i][x], fTVs_TR[i][x],
												vTiles_TL[nQuads], fTUs_TL[i][x], fTVs_TL[i][x],
												vTiles_BR[nQuads], fTUs_BR[i][x], fTVs_BR[i][x],
												vTiles_BL[nQuads], fTUs_BL[i][x], fTVs_BL[i][x],
												tex , D3DVECTOR(0,1,0), TRUE)) == NULL)
							return S_FALSE ;
				}
				else
				{
					if (bAdd)
						if ((p = AddSingleRect (vTiles_TL[nQuads], fTUs_TL[i][x], fTVs_TL[i][x],
												vTiles_TR[nQuads], fTUs_TR[i][x], fTVs_TR[i][x],
												vTiles_BL[nQuads], fTUs_BL[i][x], fTVs_BL[i][x],
												vTiles_BR[nQuads], fTUs_BR[i][x], fTVs_BR[i][x],
												tex , D3DVECTOR(0,1,0), TRUE)) == NULL)
							return S_FALSE ;
				}

				if (nSegments == 0 && i < 2) // undo start/finish grid tex b4 doing banks
				{
					fTUs_TR[i][x] *= 8 ;
					fTUs_TL[i][x] *= 8 ;
					fTUs_BR[i][x] *= 8 ;
					fTUs_BL[i][x] *= 8 ;

					fTVs_TR[i][x] *= 8 ;
					fTVs_TL[i][x] *= 8 ;
					fTVs_BR[i][x] *= 8 ;
					fTVs_BL[i][x] *= 8 ;

					tex = TRACK_TEX_START + 0 ;
					//tex = TRACK_TEX_START + 9 ;
				}

			//
			// Get flight-path points & tile pointers: OBSOLETE?
 			//
				if (x == TILE_WIDTH / 2)
					px4ltFlightPathPoints[i + ndxFirstFlightPathPoint] = p ;

			//
			// Build the curved sides of the track:
			//
				static int DT = 1 ; // decal type
				static int bBuildingLeftDecal = FALSE, bBuildingRightDecal = FALSE ;
				static int nDecalBuildSteps = 0 ;

				if (i == (int)((float)nSteps2Use * 0.50f) && !bBuildingLeftDecal && !bBuildingRightDecal)
				{
					/*char sz[256] ;
					sprintf(sz, "building decal on seg. %d, @ i == %d", nSegments, i) ;
					MessageBox(NULL, sz, "",  MB_OK) ;*/

					DT = rnd() < 0.5f ? 1 : 2 ;
					bBuildingLeftDecal = TRUE ;
					bBuildingRightDecal = TRUE ;
					nDecalBuildSteps = 0 ;
				}

				if (bBuildingLeftDecal || bBuildingRightDecal)
					nDecalBuildSteps ++ ;

				if (x == TILE_WIDTH - 1)
				{
					if (bAdd)
						if (AddBank2 (

									  &vRefBankRight[i][0], &vRefBankRight[i+1][0],
									  nBankTileWidth,
									  fRBCurHeight, fRBCurHeight + fRBHeightDeltaI,
									  fSide, +1.0f,
									  tex ,
									  fTVs_BR[i][x],
									  fTVs_TR[i][x],
									  fTUs_BR[i][x],
									  fTUs_TR[i][x],

									  fSide == + 1 && i == 0 && rnd() < 0.2f && nSegments > 0,
									  0,

									  fSide == + 1 && i == (int)((float)nSteps2Use * 0.50f),
									  DT == 1 ? 16 : 4,
									  DT == 1 ? 4  : 1,
									  DT == 1 ? 0  : 2,
									  DT == 1 ? TRACK_TEX_START + 8 : TRACK_TEX_START + 9,

									  fSide == + 1 && i == (int)((float)nSteps2Use * 0.50f),
									  DT == 1 ? 16 : 4,
									  DT == 1 ? 4  : 1,
									  DT == 1 ? 0  : 2,
									  DT == 1 ? TRACK_TEX_START + 8 : TRACK_TEX_START + 9

									 ) == S_FALSE)

								return S_FALSE ;
				}
 
				if (x == 0)
				{
					if (bAdd)
						if (AddBank2(

									 &vRefBankLeft[i][0], &vRefBankLeft[i+1][0],
									  nBankTileWidth,
									  fLBCurHeight, fLBCurHeight + fLBHeightDeltaI,
									  fSide, -1.0f,
									  tex ,
									  fTVs_BL[i][x],
									  fTVs_TL[i][x],
									  fTUs_BL[i][x],
									  fTUs_TL[i][x],
									  
									  fSide == + 1 && i == 0 && rnd() < 0.2f && nSegments > 0,
									  0,

									  fSide == + 1 && i == (int)((float)nSteps2Use * 0.50f),
									  DT == 1 ? 16 : 4,
									  DT == 1 ? 4  : 1,
									  DT == 1 ? 0 :  2,
									  DT == 1 ? TRACK_TEX_START + 11 : TRACK_TEX_START + 9,

									  fSide == + 1 && i == (int)((float)nSteps2Use * 0.50f),
									  DT == 1 ? 16 : 4,
									  DT == 1 ? 4  : 1,
									  DT == 1 ? 0  : 2,
									  DT == 1 ? TRACK_TEX_START + 11 : TRACK_TEX_START + 9
									 
									 ) == S_FALSE)

							return S_FALSE ;
				}

				if (nDecalBuildSteps == 4)
				{
					bBuildingLeftDecal = FALSE ;
					bBuildingRightDecal = FALSE ;
				}

				nQuads ++ ;
			}

			fLBCurHeight += fLBHeightDeltaI ;
			fRBCurHeight += fRBHeightDeltaI ;
		}

		Segments[nSegments].ro.GetBoundaries(FALSE) ;
		Segments[nSegments].ro.MakeBoundingSphere() ;

	//
	// Compute end of segment summary data:
	//
		if (fSide == +1)
			Segments[nSegments].vEnd = vTiles_TR [ndxEndQuadB] ;
		else
			Segments[nSegments].vEnd = vTiles_TL [ndxEndQuadA] ;

		D3DVECTOR d ;
		float h, o, a, t ;
		
		// hypotenuse is the track's width
		d = vTiles_TR [ndxEndQuadB] - vTiles_TL [ndxEndQuadA] ;
		o = d.z ;
		a = d.x ;
		h = (float)sqrt (a * a + o * o) ;	
		Segments[nSegments].fEndWidth = h ;

		// sin t = o/h
		t = (float)asin (o / h) * g_RADTODEG ;
		Segments[nSegments].fEndOrientation = -t ;

		if (fSide == +1)
			Segments[nSegments].fEndOrientation = +t ;

	//
	// Rotate segment according to its initially specified orientation:
	//
		Segments[nSegments].ro.RotateY (Segments[nSegments].vStart,
										Segments[nSegments].fStartOrientation, FALSE) ;

		for (int j = 0 ; j < Segments[nSegments].nAVIs ; j ++)
		{
			Segments[nSegments].proAVIs[j]->RotateY (Segments[nSegments].vStart,
													   Segments[nSegments].fStartOrientation, FALSE) ;
		}		
		for (j = 0 ; j < Segments[nSegments].nDecals ; j ++)
		{
			Segments[nSegments].proDecals[j]->RotateY (Segments[nSegments].vStart,
													   Segments[nSegments].fStartOrientation, FALSE) ;
		}		

		Segments[nSegments].fEndOrientation += Segments[nSegments].fStartOrientation ;
		
		RotateVectorY (&Segments[nSegments].vEnd,
					   Segments[nSegments].fStartOrientation,
					   &Segments[nSegments].vStart) ;

		for (i = ndxFirstFlightPathPoint ; i < (signed)nFlightPathPoints ; i ++)
			RotateVectorY (&vFlightPathPoints [i],
						   Segments[nSegments].fStartOrientation,
						   &Segments[nSegments].vStart) ;
	
		/*char sz[512];
		sprintf(sz, "sw= %0.2f\new= %0.2f\n", Segments[nSegments].fStartWidth, Segments[nSegments].fEndWidth) ; 
		MessageBox(NULL, sz, "", MB_OK) ;*/

		return S_OK ;
	}

/*
 *
 * Generates a straight section consisting of base asymetric quads. 
 *
 * DEPRECATED; pending AddBend2 additions.
 *
 */
/*	HRESULT CTrack::AddStraight2 (float fLengthKMs, int nSteps, float fSineStart, float fSinePerc, float fSineMag)
	{
		float fHeights [1024] ;
		D3DVECTOR vRefBankLeft  [1024] [10] ;
		D3DVECTOR vRefBankRight [1024] [10] ;
		float fStraightLine_x, fStraightLine_y, fStraightLine_z ;
		float fWidth = SINGLE_TILE_WIDTH ;
		float fBL_x = Segments[nSegments].vStart.x,
			  fBL_y = Segments[nSegments].vStart.y,
			  fBL_z = Segments[nSegments].vStart.z ;
		int   nQuads = 0, ndxStartQuadA, ndxStartQuadB, ndxEndQuadA, ndxEndQuadB ;
		unsigned ndxFirstFlightPathPoint ;

		D3DVECTOR vTiles_BL [1024*10], vTiles_TL [1024*10], vTiles_BR [1024*10], vTiles_TR [1024*10] ;

		ndxFirstFlightPathPoint = nFlightPathPoints ;

	//
	// Sample sin(x) to produce height reference points:
	//
		for (int i = 0 ; i <= nSteps ; i ++)
			fHeights [i] = fBL_y + (float)( sin((((float)i / (float)(nSteps-1)) + fSineStart) * g_2_PI / fSinePerc) * fSineMag ) ;

	//
	// AddBank2() requries vector reference points for its operation:
	//
		int nBankTileWidth = BANK_GRADUATIONS ;
		float fBankWidth = BANK_WIDTH ;
		float fBankSingleTileWidth = fBankWidth / (float)nBankTileWidth ;

		for (int x = 0 ; x <= nBankTileWidth ; x ++)
			for (int i = 0 ; i <= nSteps ; i ++)
			{
				float z = (float)i / (float)nSteps * fLengthKMs * KMS_2_ABS ;

				vRefBankLeft[i][x]  = D3DVECTOR (fBL_x - fBankWidth + (fBankSingleTileWidth * x),
												 fHeights [i],
												 fBL_z + z) ;
				
				vRefBankRight[i][x] = D3DVECTOR (fBL_x + (SINGLE_TILE_WIDTH * TILE_WIDTH) + (fBankSingleTileWidth * x),
												 fHeights [i],
												 fBL_z + z) ;
			}
		
	//
	// Build asymetric quads on linearly calculated points:
	// SWAP ORDER of x and i:
		for (x = 0 ; x < TILE_WIDTH ; x ++)
			for (int i = 0 ; i < nSteps ; i ++)
			{
				float z = ((float)i) / (float)nSteps * fLengthKMs * KMS_2_ABS ;
				float dz = (fLengthKMs * KMS_2_ABS) / (float)nSteps ;

				fStraightLine_z = fBL_z + z ;
				fStraightLine_y = fHeights [i] ;
				fStraightLine_x = fBL_x ;

				//if (i == 0)
				{
					vTiles_BL [nQuads] = D3DVECTOR (fBL_x + fWidth * x,		  fBL_y, fBL_z) ; 
					vTiles_BR [nQuads] = D3DVECTOR (fBL_x + fWidth * (x + 1), fBL_y, fBL_z) ;
				}
				//else
				//{
				//	vTiles_BL [nQuads] = vTiles_TL [nQuads - 1] ;
				//	vTiles_BR [nQuads] = vTiles_TR [nQuads - 1] ;
				//}
				vTiles_TL [nQuads] = D3DVECTOR (fStraightLine_x + fWidth * x,	    fStraightLine_y, fStraightLine_z + dz) ;
				vTiles_TR [nQuads] = D3DVECTOR (fStraightLine_x + fWidth * (x + 1), fStraightLine_y, fStraightLine_z + dz) ;

				x4lt *p ;
				if ((p = AddSingleRect (vTiles_TL [nQuads], 0.01f, 0.01f,
									    vTiles_TR [nQuads], 0.99f, 0.01f,
										vTiles_BL [nQuads], 0.01f, 0.99f,
										vTiles_BR [nQuads], 0.99f, 0.99f, TEX_TRACK_1, D3DVECTOR(0,1,0))) == NULL)
					return S_FALSE ;

			//
			// Get flight-path points:
			//
				if (x == TILE_WIDTH / 2)
				{
					px4ltFlightPathPoints[i + ndxFirstFlightPathPoint] = p ;
					vFlightPathPoints [i + ndxFirstFlightPathPoint] = vTiles_BL [nQuads] ; 
					nFlightPathPoints ++ ;
				}

			//
			// Store segment's outmost quads, to calculate the orientation:
			//
				if (i == nSteps-1)
					if (x == 0)
						ndxEndQuadA = nQuads ;
					else
						if (x == TILE_WIDTH - 1)
							ndxEndQuadB = nQuads ;
				if (i == 0)
					if (x == 0)
						ndxStartQuadA = nQuads ;
					else
						if (x == TILE_WIDTH - 1)
							ndxStartQuadB = nQuads ;

			//
			// Build the curved sides of the track:
			//
				if (i < nSteps)
				{
					if (x == TILE_WIDTH - 1)
						if (AddBank2 (&vRefBankRight[i][0], &vRefBankRight[i+1][0],
									  nBankTileWidth, BANK_HEIGHT, -1.0f, +1.0f, TEX_TRACK_1) == S_FALSE)
							return S_FALSE ;
					if (x == 0)
						if (AddBank2 (&vRefBankLeft[i][0], &vRefBankLeft[i+1][0],
									  nBankTileWidth, BANK_HEIGHT, -1.0f, -1.0f, TEX_TRACK_1) == S_FALSE)
							return S_FALSE ;
				}

				nQuads ++ ;
			}

	//
	// Calculate end data for this segment:
	//
		Segments[nSegments].vEnd = vTiles_TL [ndxEndQuadA] ;

		D3DVECTOR d ;
		float h, o, a, t ;
		
		// hypotenuse is the track's width
		d = vTiles_TR [ndxEndQuadB] - vTiles_TL [ndxEndQuadA] ;
		o = d.z ;
		a = d.x ;
		h = (float)sqrt (a * a + o * o) ;	
		Segments[nSegments].fEndWidth = h ;

		// sin t = o/h
		t = (float)asin (o / h) * g_RADTODEG ;
		Segments[nSegments].fEndOrientation = -t ;

	//
	// Rotate segment according to its initially specified orientation:
	//
		Segments[nSegments].ro.RotateY (Segments[nSegments].vStart,
										Segments[nSegments].fStartOrientation) ;
		
		Segments[nSegments].fEndOrientation += Segments[nSegments].fStartOrientation ;
		
		RotateVectorY (&Segments[nSegments].vEnd,
					   Segments[nSegments].fStartOrientation,
					   &Segments[nSegments].vStart) ;

		for (i = ndxFirstFlightPathPoint ; i < (signed)nFlightPathPoints ; i ++)
			RotateVectorY (&vFlightPathPoints [i],
						   Segments[nSegments].fStartOrientation,
						   &Segments[nSegments].vStart) ;

		return S_OK ;
	}*/

//
// Drops in a point light source:
//
	HRESULT CTrack::AddLight(D3DVECTOR v, float r, float g, float b)
	{
		D3DUtil_InitLight( Segments[nSegments].lytLights[Segments[nSegments].nLights],
						   D3DLIGHT_POINT, v.x, v.y, v.z) ;
		Segments[nSegments].lytLights[Segments[nSegments].nLights].dvAttenuation0 = 0.1f ;  //.1
		Segments[nSegments].lytLights[Segments[nSegments].nLights].dvAttenuation1 = 0.03f ; //.02

		Segments[nSegments].lytLights[Segments[nSegments].nLights].dcvAmbient.r = 0 ;
		Segments[nSegments].lytLights[Segments[nSegments].nLights].dcvAmbient.g = 0 ;
		Segments[nSegments].lytLights[Segments[nSegments].nLights].dcvAmbient.b = 0 ;

		Segments[nSegments].lytLights[Segments[nSegments].nLights].dcvDiffuse.r = r ;
		Segments[nSegments].lytLights[Segments[nSegments].nLights].dcvDiffuse.g = g ; 
		Segments[nSegments].lytLights[Segments[nSegments].nLights].dcvDiffuse.b = b ;

		Segments[nSegments].lytLights[Segments[nSegments].nLights].dcvSpecular.r = 1.0f ;
		Segments[nSegments].lytLights[Segments[nSegments].nLights].dcvSpecular.g = 1.0f ;
		Segments[nSegments].lytLights[Segments[nSegments].nLights].dcvSpecular.b = 1.0f ;

		Segments[nSegments].nLights ++ ;
		return S_OK ;
	}

//
// Adds a single triangle-pair to form the base quad track structure.
//
	x4lt *CTrack::AddSingleRect (D3DVECTOR top_left,     float tx_tl, float ty_tl,
	 						     D3DVECTOR top_right,	 float tx_tr, float ty_tr,
								 D3DVECTOR bottom_left,  float tx_bl, float ty_bl,
								 D3DVECTOR bottom_right, float tx_br, float ty_br,
								 unsigned ndxTex,
								 D3DVECTOR n,
								 BOOL bIncludeInCDNet
								 )
	{
		D3DVERTEX pVerts [3] ;
		D3DCOLOR c[3] ;
		D3DCOLOR s[3] ;
		x4lt *p ;

		s[0] = D3DRGB(0,0,0) ;
		s[1] = D3DRGB(0,0,0) ;
		s[2] = D3DRGB(0,0,0) ;

		D3DVECTOR v1, v2, vn ;

		v1 = top_right - bottom_right ;
		v2 = top_right - bottom_left ;
		vn = Normalize(CrossProduct( v1, v2 ));
		c[0] = D3DRGBA(1,1,1,0.5f) ;
		c[1] = D3DRGBA(1,1,1,0.5f) ;
		c[2] = D3DRGBA(1,1,1,0.5f) ;
		pVerts[0] = D3DVERTEX(top_right,	vn, tx_tr, ty_tr) ;
		pVerts[1] = D3DVERTEX(bottom_right, vn, tx_br, ty_br) ;
		pVerts[2] = D3DVERTEX(bottom_left,	vn, tx_bl, ty_bl) ;
		if ((p = Segments[nSegments].ro.AddTriangle (pVerts, c, s, ndxTex, bIncludeInCDNet)) == NULL)
			return NULL ;

		v1 = top_left - top_right ;
		v2 = top_left - bottom_left ;
		vn = Normalize(CrossProduct( v1, v2 )) ;
		pVerts[0] = D3DVERTEX(top_left,		vn, tx_tl, ty_tl) ;
		pVerts[1] = D3DVERTEX(top_right,	vn, tx_tr, ty_tr) ;
		pVerts[2] = D3DVERTEX(bottom_left,  vn, tx_bl, ty_bl) ;
		if ((p = Segments[nSegments].ro.AddTriangle (pVerts, c, s, ndxTex, bIncludeInCDNet)) == NULL)
			return NULL ;

		return p ;
	}

//
// Adds a single triangle-pair to form the base quad track structure. AVIs.
//
	x4lt *CTrack::AddSingleRectAVI (CRenderObject *ro,
									D3DVECTOR top_left,     float tx_tl, float ty_tl,
	 						        D3DVECTOR top_right,	float tx_tr, float ty_tr,
								    D3DVECTOR bottom_left,  float tx_bl, float ty_bl,
								    D3DVECTOR bottom_right, float tx_br, float ty_br,
									unsigned ndxTex,
									D3DVECTOR n,
									BOOL bIncludeInCDNet
								   )
	{
		D3DVERTEX pVerts [3] ;
		D3DCOLOR c[3] ;
		D3DCOLOR s[3] ;
		x4lt *p ;

		s[0] = D3DRGB(0,0,0) ;
		s[1] = D3DRGB(0,0,0) ;
		s[2] = D3DRGB(0,0,0) ;

		D3DVECTOR v1, v2, vn ;

		v1 = top_right - bottom_right ;
		v2 = top_right - bottom_left ;
		vn = Normalize(CrossProduct( v1, v2 ));
		c[0] = D3DRGBA(1,1,1,1) ;
		c[1] = D3DRGBA(1,1,1,1) ;
		c[2] = D3DRGBA(1,1,1,1) ;
		pVerts[0] = D3DVERTEX(top_right,	 vn, tx_tr, ty_tr) ;
		pVerts[1] = D3DVERTEX(bottom_right, vn, tx_br, ty_br) ;
		pVerts[2] = D3DVERTEX(bottom_left,	 vn, tx_bl, ty_bl) ;
		if ((p = ro->AddTriangle(pVerts, c, s, ndxTex, bIncludeInCDNet)) == NULL)
			return NULL ;

		v1 = top_left - top_right ;
		v2 = top_left - bottom_left ;
		vn = Normalize(CrossProduct( v1, v2 )) ;
		pVerts[0] = D3DVERTEX(top_left,	 vn, tx_tl, ty_tl) ;
		pVerts[1] = D3DVERTEX(top_right,	 vn, tx_tr, ty_tr) ;
		pVerts[2] = D3DVERTEX(bottom_left,  vn, tx_bl, ty_bl) ;
		if ((p = ro->AddTriangle(pVerts, c, s, ndxTex, bIncludeInCDNet)) == NULL)
			return NULL ;

		return p ;
	}

//
// Adds a single triangle-pair to form the base quad track structure. Decals.
//
	x4lt *CTrack::AddSingleRectDecal
								(	CRenderObject *ro,
									D3DVECTOR top_left,     float tx_tl, float ty_tl,
	 						        D3DVECTOR top_right,	 float tx_tr, float ty_tr,
								    D3DVECTOR bottom_left,  float tx_bl, float ty_bl,
								    D3DVECTOR bottom_right, float tx_br, float ty_br,
									unsigned ndxTex,
									D3DVECTOR n,
									BOOL bIncludeInCDNet
								   )
	{
		D3DVERTEX pVerts [3] ;
		D3DCOLOR c[3] ;
		D3DCOLOR s[3] ;
		x4lt *p ;

		s[0] = D3DRGB(0,0,0) ;
		s[1] = D3DRGB(0,0,0) ;
		s[2] = D3DRGB(0,0,0) ;

		D3DVECTOR v1, v2, vn ;

		v1 = top_right - bottom_right ;
		v2 = top_right - bottom_left ;
		vn = Normalize(CrossProduct( v1, v2 ));
		c[0] = D3DRGBA(1,1,1,1) ;
		c[1] = D3DRGBA(1,1,1,1) ;
		c[2] = D3DRGBA(1,1,1,1) ;
		pVerts[0] = D3DVERTEX(top_right,	 vn, tx_tr, ty_tr) ;
		pVerts[1] = D3DVERTEX(bottom_right, vn, tx_br, ty_br) ;
		pVerts[2] = D3DVERTEX(bottom_left,	 vn, tx_bl, ty_bl) ;
		if ((p = ro->AddTriangle (pVerts, c, s, ndxTex, bIncludeInCDNet)) == NULL)
			return NULL ;

		v1 = top_left - top_right ;
		v2 = top_left - bottom_left ;
		vn = Normalize(CrossProduct( v1, v2 )) ;
		pVerts[0] = D3DVERTEX(top_left,	 vn, tx_tl, ty_tl) ;
		pVerts[1] = D3DVERTEX(top_right,	 vn, tx_tr, ty_tr) ;
		pVerts[2] = D3DVERTEX(bottom_left,  vn, tx_bl, ty_bl) ;
		if ((p = ro->AddTriangle (pVerts, c, s, ndxTex, bIncludeInCDNet)) == NULL)
			return NULL ;

		return p ;
	}

