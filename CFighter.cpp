/*
 *
 * x6
 * CFighter.cpp
 *
 * Manages the fighting crafts.
 *
 */



//
// TODO:
//
//			use bounding sphere radius to trivially reject & optimize CD.
//
//			currently, the fighter is rotated in its y plane, then rotated arb. to roll it,
//			then translated to move it. this could me accomplished with *ONE* matrix mult.
//			instead of *THREE*+ /vertex.
//
//			even better, might be to use D3D's World xfrm matrix to accomplish this.
//


#include <stdio.h>

#include ".\D3DFrame\D3DApp.h"
#include ".\D3DFrame\D3DUtil.h"
#include ".\D3DFrame\D3DMath.h"

#include "CFighter.h"

#include "CollisionDetectorA.h"
#include "x4_utils.h"

#define MACH1_MPH			  724

/*
 *
 * Constructor / Destructors.
 *
 */
	CFighter::CFighter()
	{
		m_dwFVF = D3DFVF_VERTEX ;
		OneTimeInit() ;
	}
	CFighter::~CFighter()
	{
		Release() ;
	}

/*
 *
 */
	void CFighter::InitMissiles()
	{
		m_vFireLeft = vCenter - D3DVECTOR(1, 0, 0) ;
		m_vFireRight= vCenter + D3DVECTOR(1, 0, 0) ;

		for (int i = 0 ; i < MAX_MISSILES ; i ++)
		{
			m_pmisMissiles[i] = NULL ;
			m_pmisMissiles[i] = new CMissile(&vCenter, &(D3DVECTOR(0,0,0)), 0, 1, 0, 0.9f) ;
			if (!m_pmisMissiles[i])
			{
				Msg("err: CFighter()::InitMissiles() (0)") ;
			}
			/*else
			{
				if (i == 0)
				{
					char sz[256] ;
					sprintf(sz, "%d: %x", i, m_pmisMissiles[i]) ;
					Msg(sz) ;
				}
			}*/
			m_nMissilesLoose = 0 ;
		}
	}

/*
 *
 */
	void CFighter::FireMissile()
	{
		int ndxNextFreeMisile = -1 ;

		m_nMissilesLoose = 0 ;
		for (int i = 0 ; i < MAX_MISSILES ; i ++)
		{
			if (/*!m_pmisMissiles[m_nMissilesLoose]->m_bDead && */
				 m_pmisMissiles[i]->m_bLoose)
				m_nMissilesLoose ++ ;
			else
				ndxNextFreeMisile = i ;
		}

		if (ndxNextFreeMisile != -1)
		{
			float vel = 1.10f ;
			D3DVECTOR vVel, vStartPos, o, vAABB[36] ;
			
			vVel = D3DVECTOR(0,0,fabs(m_fVelocityX) + fabs(m_fVelocityZ) + vel) ;
			o    = D3DVECTOR(0,0,0) ;
			RotateVectorY(&vVel, m_fOrientationY, &o) ;

			GetAABB(vAABB) ;
			if (m_bFireLeft)
				vStartPos = m_vFireLeft ;
			else
				vStartPos = m_vFireRight ;
			////vStartPos -= D3DVECTOR(0, m_fHeight / 2, 0) ;

			m_bFireLeft = !m_bFireLeft ;

			m_pmisMissiles[ndxNextFreeMisile]->MoveTo(&vStartPos) ;
			m_pmisMissiles[ndxNextFreeMisile]->m_bLoose = TRUE ;
			m_pmisMissiles[ndxNextFreeMisile]->m_vVelocity = vVel ;

			m_nMissilesLoose ++ ;
		}
	}

/*
 *
 * Allows re-loading of the class with new data.
 *
 */
	CFighter::ReleaseFighter()
	{
//MessageBox(NULL, "ReleaseFighter 1", "", MB_OK) ;

		Release() ;

//MessageBox(NULL, "ReleaseFighter 2", "", MB_OK) ;

		OneTimeInit() ;

//MessageBox(NULL, "ReleaseFighter 3", "", MB_OK) ;

		for (int i = 0 ; i < MAX_MISSILES ; i ++)
			if (m_pmisMissiles[i])
				delete m_pmisMissiles[i] ;
	}

/*
 *
 *
 *
 */
#define MIN(x,y) x < y ? x : y

	void CFighter::FrameMove(
								BOOL bSteerLeft,
								BOOL bSteerRight,
								BOOL bAccelerate,
								BOOL bBrake,
								BOOL bRoll,
								BOOL bAirBrake,
								BOOL bFire,
								D3DVECTOR *pvEyePt,
								D3DVECTOR *pvLookAtPt,
								D3DVECTOR *pvUp,
								float fps,
								CTrack *t,
								LPDIRECT3DDEVICE7 pDev,
								CFighter **pCD_ftrs,		// * to null-terminated list of *s to CFighters to do CD against.
								BOOL *pbCDftr,				// array, set when F-F collision occurs on another fighter.
								BOOL *pbMissileCDftr,		// array, set when M-F collision occurs on another fighter.
								BOOL bMaintainTimer,
								BOOL *bShowPainOverlay
							)
	{
		float ty ;
		int ndxFPPStart ;
		BOOL b1 ;

		//return ;

		m_bResetCamera = FALSE ;


		*bShowPainOverlay = FALSE ;

		ndxFPPStart = MIN(m_ndxFPP1, m_ndxFPP2) ;
		if (m_ndxFPP1 < m_ndxFPP2)
			b1 = TRUE ;
		else
			b1 = FALSE ;

	//
	// Maintain shield level from external weapon collisions.
	//
		if (m_bHitByExternalMissile)
		{
			*bShowPainOverlay = TRUE ;
			m_fShieldLevel -= 0.035f ;
		}

	//
	// Maintain weapons.
	//
		static float fSecsSinceLastMissileFire = 0.0f ;
		fSecsSinceLastMissileFire += 1.0f / fps ;

		if (bFire)
		{
			if (fSecsSinceLastMissileFire > 0.05f)
			{
				m_fCrosshairRotation += 9.0f ;
				FireMissile() ;
				fSecsSinceLastMissileFire = 0.0f ;
			}
		}

		for (int i = 0 ; i < MAX_MISSILES ; i ++)
			if (m_pmisMissiles[i]->m_bLoose)
			{
				m_pmisMissiles[i]->FrameMove(pDev, fps, t) ;
				
				CFighter **s = pCD_ftrs ;
				CFighter *f ;
				BOOL *pbMFCol = pbMissileCDftr ;
				if (pCD_ftrs)
				{
					f = *(s++) ;
					while (f)
					{
						if (DetectMissileFighterCollision(m_pmisMissiles[i], f, TRUE))
							*pbMFCol = TRUE ;
						f = *(s++) ;
						pbMFCol ++ ;
					}
				}
			}

	//
	// Time to die?
	//
		if (m_fShieldLevel <= 0.0f)
		{
			m_fVelocityX = m_fVelocityY = m_fVelocityZ = 0 ;
			m_bExploding = TRUE ;
		}

	//
	// Don't allow movement when burning.
	//
		if (m_bExploding)
		{
			if (m_nExplosionRep == 2)
			{
				m_bExploding = FALSE ;
				m_nExplosionRep = 0 ;
				
				m_fShieldLevel = 1.0f ;

				D3DVECTOR v ;
				v = t->vFlightPathPoints[m_ndxFPP1] + D3DVECTOR(0,1.5,2) ;
				MoveTo(pvEyePt, pvLookAtPt, &v) ;
				m_bResetCamera = TRUE ;
			}
			return ;
		}

	//
	// Fast turns.
	//
		if (bAirBrake)
		{
			m_fCurSteerSpeed = m_fMaxSteerSpeed ;
			m_fVelocityX *= 0.95f ;
			m_fVelocityZ *= 0.95f ;
			m_fSpeed = (float)fabs(m_fVelocityX) + (float)fabs(m_fVelocityZ) /*+ (float)fabs(m_fVelocityY)*/ ;
		}
		else
		{
			m_fCurSteerSpeed = m_fBaseSteerSpeed ;
		}

		m_fSpeed = (float)fabs(m_fVelocityX) + (float)fabs(m_fVelocityZ) /*+ (float)fabs(m_fVelocityY)*/ ;

	//
	// Guard speed:
	//
		while (m_fSpeed > m_fTurboMaxSpeedForwards * 1.25f )
		{
			m_fVelocityX *= 0.9f ;
			m_fVelocityZ *= 0.9f ;
			m_fSpeed = (float)fabs(m_fVelocityX) + (float)fabs(m_fVelocityZ) /*+ (float)fabs(m_fVelocityY)*/ ;
		}
		
	//
	// Rotate tail light around fighter:
	//
		RotateVectorY(&m_vTailLight, 1.1f * (60 / fps), &vCenter) ;
		RotateVectorX(&m_vTailLight, 1.2f * (60 / fps), &vCenter) ;
		RotateVectorZ(&m_vTailLight, 1.3f * (60 / fps), &vCenter) ;
		m_lytTailLight.dvPosition.x = m_vTailLight.x ;
		m_lytTailLight.dvPosition.y = m_vTailLight.y ;
		m_lytTailLight.dvPosition.z = m_vTailLight.z ;

	//
	// Handle turbo mode.
	//
		if (m_fCurMaxSpeedForwards == m_fTurboMaxSpeedForwards)
		{
			m_fSecsSinceTurboEngaged += (1.0f / fps) ;
			if (m_fSecsSinceTurboEngaged > 3.0f)
			{
				if (m_fSpeed > m_fBaseMaxSpeedForwards)
				{
					m_fVelocityX *= (1 - (0.01f * (60/fps))) ;
					m_fVelocityZ *= (1 - (0.01f * (60/fps))) ;
				}
				else
				{
					// reset turbo.
					m_fCurMaxSpeedForwards = m_fBaseMaxSpeedForwards ;
					m_fCurRollAngle = m_fBaseRollAngle ;
					m_fSecsSinceTurboEngaged = -1.0f ;
				}
			}
			else
				if (m_fSpeed < m_fTurboMaxSpeedForwards)
				{
					m_fVelocityX *= (1 + (0.01f * (60/fps))) ;
					m_fVelocityZ *= (1 + (0.01f * (60/fps))) ;
				}
		}

	//
	// External forces:
	//
		if (!bAccelerate)
			Friction(fps) ;
		Gravity(fps) ;

	//
	// Impose a penalty for flying too high.
	//
		if (m_ty != -1)
		{
			if (vCenter.y > m_ty)
			{
				float d = 1 - (0.01f * (60/fps) * ((vCenter.y - m_ty) / 100.0f)) ;
				m_fVelocityX *= d ;
				m_fVelocityY *= d ;
			}
		}
	
	//
	// Steer, brake, accel. & roll.
	//
		if (m_nCollisionHistory > (1))
		{
			if (bRoll && !m_bRolling)
				StartRoll() ;
	
			if (m_bRolling)
				Roll(+1, pvEyePt, pvLookAtPt, pvUp, fps, pDev) ;

			Steer(-1.0f, bSteerLeft , pvEyePt, pvLookAtPt, pvUp, fps, +1, pDev) ;
			Steer(+1.0f, bSteerRight, pvEyePt, pvLookAtPt, pvUp, fps, +1, pDev) ;

			if (bAccelerate)
				Accelerate(fps) ;
			else
				if (bBrake)
					Decelerate(fps) ;
		}
		
	//
	// Move.
	//
	// w/ sub-optimal(?) CD sub-division algorithm.
	//
	//	maximum acceptable increase which won't break simple CD is given by fighter's min. dimension.
	//	so, move min. amount n times. [TBI? the nth time we *should* move slightly *less* than the min. amount.]
	//
		D3DVECTOR	vStart, dv ;
		vStart = vCenter ;
		float		fTotalRequiredIncrease ;
		
		dv =  D3DVECTOR((m_fVelocityX),
					    (m_fVelocityY),
						(m_fVelocityZ)) ;

		fTotalRequiredIncrease = Magnitude(dv) ;

		if (fTotalRequiredIncrease > m_fSmallestDimension)
		{
			BOOL		bDoneKludging ;
			float		fCurIncrease ;
			D3DVECTOR	vCur ;
			D3DVECTOR	vRealVelocity ;
			int			nFullIncs ;
			float		fIncs ;
			BOOL		bCollision = FALSE ;

			fCurIncrease = 0.0f ;
			bDoneKludging = FALSE ;

			// magic no. time here.(3)
			// perhaps, try inc.ing smallest dimension, n times, until 
			// desired distance is reached or exceeded.
			fIncs = fTotalRequiredIncrease / m_fSmallestDimension ;
			fIncs *= 1.2f ;
			nFullIncs = (int)floor((double)fIncs) ;

			for (int j = 0 ; j < nFullIncs ; j ++)
			{
				// do a partial increase.
				float x, y, z ;
				x = (float)((double)dv.x / (double)fIncs) ;
				y = (float)((double)dv.y / (double)fIncs) ;
				z = (float)((double)dv.z / (double)fIncs) ;

				if (Magnitude(D3DVECTOR(x, y, z)) > m_fSmallestDimension)
				{
					char sz[200];
					sprintf (sz, "inc > smallest dim.\n\n\
									dv=%0.2f,%0.2f,%0.2f\n\
									m_=%0.2f,%0.2f,%0.2f\n\
									 x,y,z=%0.2f,%0.2f,%0.2f\n\
									vt=[%0.2f], %0.2f,%0.2f,%0.2f\n\
									TotalRequiredIncrease=%0.2f\n\
									m_fSmallestDimension=%0.2f\n\
									fIncs=%0.2f\n\
									nFullIncs=%d\n\
									vCenter=%0.2f,%0.2f,%0.2f\n\
									Mag1()=%0.2f\n\
									Mag2()=%0.2f\n",

									dv.x, dv.y, dv.z,
									m_fVelocityX, m_fVelocityY, m_fVelocityZ,
									x, y, z,
									fIncs, m_fVelocityX / fIncs, m_fVelocityY / fIncs, m_fVelocityZ / fIncs, 
									fTotalRequiredIncrease,
									m_fSmallestDimension,
									fIncs,
									nFullIncs,
									vCenter.x, vCenter.y, vCenter.z,
									Magnitude(vCenter -	D3DVECTOR(vCenter.x + x,
															      vCenter.y + y,
																  vCenter.z + z)),
									Magnitude(D3DVECTOR(x, y, z))
																  ) ;
					Msg(sz) ;
				}

				fCurIncrease += fTotalRequiredIncrease / fIncs ;
		
			//
			// TODO:
			//		 we only have to move the AABB, whilst we're still sub-dividing!
			//
			//		 but,
			//		 the speed gain this would give is far outweighed by DetectTrackCollision's loss.
			//
				ty = Move(x, y, z, pvEyePt, pvLookAtPt, fps, +1, t, TRUE, TRUE, TRUE, bMaintainTimer) ;
				
			//
			// TODO:
			//
			//		The costliest of the costly.
			//
				BOOL bTrackCollision = FALSE,
					 bFighterCollision = FALSE ;
				
				if (DetectTrackCollision(t, TRUE))
					bTrackCollision = TRUE ;
				
				CFighter **s = pCD_ftrs ;
				CFighter *f ;

				if (pCD_ftrs)
				{
					f = *(s++) ;
					while (f && !bFighterCollision)
					{
						if (DetectFighterCollision(f, TRUE))
						{
							bFighterCollision = TRUE ;
							*pbCDftr = TRUE ;
						}
						else
							f = *(s++) ;

						pbCDftr ++ ;
					}
				}

				if (bFighterCollision || bTrackCollision)
				{
					*bShowPainOverlay = TRUE ;

					Move(x, y, z, pvEyePt, pvLookAtPt, fps, -5, t, TRUE, TRUE, TRUE, bMaintainTimer) ;
					
					if (m_bRolling)
						Roll(-1, pvEyePt, pvLookAtPt, pvUp, fps, pDev) ;

	 				if (bTrackCollision)
						HandleTrackCollision() ;
					if (bFighterCollision)
						HandleFighterCollision(f) ;
						
					m_nConsecutiveCollisions ++ ;
					
					m_nCollisionHistory = 1 ;
					bCollision = TRUE ;
					break ;
				}
				else
				{
					m_nConsecutiveCollisions = 0 ;
					m_nCollisionHistory ++ ;
				}

				for (int i = 0 ; i < t->Segments[m_ndxCurSeg].nTOs ; i ++)
					if (t->Segments[m_ndxCurSeg].pto[i]->DetectCollision(this, TRUE))
						HandleTrackObjectCollision(t->Segments[m_ndxCurSeg].pto[i]) ;
			}
		}
		else
		{
			// standard.
			ty = Move(m_fVelocityX, m_fVelocityY, m_fVelocityZ, pvEyePt, pvLookAtPt, fps, +1, t, TRUE, TRUE, TRUE, bMaintainTimer) ;
			
			BOOL bTrackCollision = FALSE,
				 bFighterCollision = FALSE ;
			
			if (DetectTrackCollision(t, TRUE))
				bTrackCollision = TRUE ;
			
			CFighter *f ;
			if (pCD_ftrs)
			{
				f = *(pCD_ftrs ++) ;
				while (f && !bFighterCollision)
				{
					if (DetectFighterCollision(f, TRUE))
					{
						bFighterCollision = TRUE ;
						*pbCDftr = TRUE ;
					}
					else
						f = *(pCD_ftrs ++) ;

					pbCDftr ++ ;
				}
			}

			if (bFighterCollision || bTrackCollision)
			{
				*bShowPainOverlay = TRUE ;

				Move(m_fVelocityX, m_fVelocityY, m_fVelocityZ, pvEyePt, pvLookAtPt, fps, -5, t, TRUE, TRUE, TRUE, bMaintainTimer) ;

				if (m_bRolling)
					Roll(-1, pvEyePt, pvLookAtPt, pvUp, fps, pDev) ;

	 			if (bTrackCollision)
					HandleTrackCollision() ;
				if (bFighterCollision)
				{
					//MessageBox(NULL, "1", "", MB_OK) ;
					HandleFighterCollision(f) ;
				}
					
				m_nConsecutiveCollisions ++ ;
				m_nCollisionHistory = 1 ;
			}
			else
			{
				m_nConsecutiveCollisions = 0 ;
				m_nCollisionHistory ++ ;
			}
			
			for (int i = 0 ; i < t->Segments[m_ndxCurSeg].nTOs ; i ++)
				if (t->Segments[m_ndxCurSeg].pto[i]->DetectCollision(this, TRUE))
					HandleTrackObjectCollision(t->Segments[m_ndxCurSeg].pto[i]) ;
		}
	
	//
	// ty and m_ty are our kludgey target y points, interpolated above the track FPPs.
	//
		m_ty = ty ;
		if (!m_bFighterIsOnTrack && m_bActiveUserShip)
			m_ty = 0 ;

		m_fTargetHeightDelta = vCenter.y - ty ;
		
		// Collision detection kludge! STILL NEEDED :(
		if (m_nConsecutiveCollisions > 1)
		{
			m_nConsecutiveCollisions = 0 ;
			D3DVECTOR tt = t->vFlightPathPoints[m_ndxFPP1] + D3DVECTOR(0,1,0) ;
			D3DVECTOR v = tt - vCenter ;
			v /= 50 ;
			float dx = v.x, dy = 0.0f, dz = v.z ;
			Translate(dx, dy, dz, TRUE, TRUE, TRUE, TRUE) ;

			TranslateVector(pvEyePt,	dx, dy, dz) ;
			TranslateVector(pvLookAtPt, dx, dy, dz) ;
			TranslateVector(&m_vHeadLight, dx, dy, dz) ;
			m_lytHeadLight.dvPosition.x = m_vHeadLight.x ;
			m_lytHeadLight.dvPosition.y = m_vHeadLight.y ;
			m_lytHeadLight.dvPosition.z = m_vHeadLight.z ;
			TranslateVector(&m_vTailLight, dx, dy, dz) ;
			m_lytTailLight.dvPosition.x = m_vTailLight.x ;
			m_lytTailLight.dvPosition.y = m_vTailLight.y ;
			m_lytTailLight.dvPosition.z = m_vTailLight.z ;
		
			//ftrOne.m_fVelocityX = ftrOne.m_fVelocityY = ftrOne.m_fVelocityZ = 0 ;
		}

	//
	// Crash & burn.
	//
		if (vCenter.y < 40) // !m_bFighterIsOnTrack
		{
			m_fShieldLevel = 0.0f ;
			m_fVelocityX = m_fVelocityY = m_fVelocityZ = 0 ;
			m_bExploding = TRUE ;
			return ;
		}

	//
	// Trap crazy off-track antics.
	//
		if (!m_bFighterIsOnTrack)
			m_fSecsFighterOffTrack += 1.0f / fps ;
		else
			m_fSecsFighterOffTrack = 0 ;

		if (Magnitude(vCenter - t->vFlightPathPoints[m_ndxFPP1]) > 500.0f)
		{
			m_fVelocityX = m_fVelocityY = m_fVelocityZ = 0 ;
			m_bExploding = TRUE ;
			return ;
		}

		//if (!m_bFighterIsOnTrack && m_bActiveComputerShip)
		//	MessageBox(NULL, "comp ship left track", "", MB_OK) ;

		//AUTOPILOT_ForwardFPPIsOnLeft(t) ;

		int a = MIN(m_ndxFPP1, m_ndxFPP2) ;
		int b = ndxFPPStart ;
		if (a < b)
		{
			if (m_fFPPDirection > 0)
				m_fFPPDirection = 0 ;

			m_fFPPDirection -= 1.0f ;
		}
		if (a > b)
		{
			if (m_fFPPDirection < 0)
				m_fFPPDirection = 0 ;

			m_fFPPDirection += 1.0f ;
		}
	}

	 
/*
 *
 *
 *
 */
	void CFighter::Render(
							LPDIRECT3DDEVICE7 pDev,
							CTrack *t,
							LPDIRECTDRAWSURFACE7 *pTex,
							unsigned long *nRenderedPolysModel,
							BOOL bShowBoundingFPPs,
							BOOL bShowBSs,
							BOOL bShowAABBs,
							BOOL bShowCrosshair,
							int  nMaxLaps,
							int  nMaxPos,
							D3DVECTOR *pvEyePt,
							float fps,
							float m_fAllTimeLocalBestLapTimeS
						 )
	{
			unsigned long p ;	
			/*for (int i = 0 ; i < MAX_MISSILES ; i ++)
			{
				if (m_pmisMissiles[i]->m_bLoose)
				{
					m_pmisMissiles[i]->Render(pDev, pTex, &p, FALSE, FALSE) ;
				}
			}*/

			D3DMATRIX matOldWorld ;
			if (m_bRolling && !m_bMaintainInternalCamera && m_bMaintainCamera)
			{
				// save old w. mat.
				pDev->GetTransform(D3DTRANSFORMSTATE_WORLD, &matOldWorld) ;
				pDev->SetTransform(D3DTRANSFORMSTATE_WORLD, &m_mat360RollMatrix) ;
			}

		// draw ship:
			if (!m_bExploding)
			{
				DWORD oldAmbient ;
				pDev->GetRenderState(D3DRENDERSTATE_AMBIENT, &oldAmbient) ;
				pDev->SetRenderState(D3DRENDERSTATE_AMBIENT, 0x00) ;
				pDev->SetLight(6, &m_lytTailLight) ;
				pDev->SetMaterial(&mtrFighter) ;
				pDev->LightEnable(6, TRUE) ;
				RenderOptimal(pDev, pTex) ;
				*nRenderedPolysModel = GetTriangleCount() ;
				pDev->LightEnable(6, FALSE) ;
				pDev->SetRenderState(D3DRENDERSTATE_AMBIENT, oldAmbient) ;
			}

			if (m_bRolling && !m_bMaintainInternalCamera && m_bMaintainCamera)
			{
				// restore old w. mat.
				pDev->SetTransform(D3DTRANSFORMSTATE_WORLD, &matOldWorld) ;
			}
		
		// draw AABB as shield indicator:	
			/*if (bShowAABBs)
			{
				//pDev->SetRenderState(D3DRENDERSTATE_AMBIENT, 0xffffffff) ;
				pDev->SetRenderState(D3DRENDERSTATE_LIGHTING, FALSE) ;
				pDev->SetMaterial(&t->mtrTrack) ;
				D3DVECTOR v[36];
				GetAABB (&v[0]) ;
				for (int k = 0 ; k < 3 ; k += 3)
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
			}*/

		// Billboard explosion:
			if (m_bExploding)
			{
				m_fExplosionSecsSpentOnCurrentFrame += 1.0f / fps ;
				if (m_fExplosionSecsSpentOnCurrentFrame > m_fExplosionRepsPerSec / 16.0f)
				{
					m_ndxExplosionTex ++ ;
					m_fExplosionSecsSpentOnCurrentFrame = 0.0f ;
				}
				
				if (m_ndxExplosionTex == 16)
				{
					m_fExplosionSecsSpentOnCurrentFrame = 0.0f ;
					m_ndxExplosionTex = 0 ;
					m_nExplosionRep ++ ;
				}

				pDev->SetTexture(0, pTex[EXP_TEX_START + m_ndxExplosionTex]) ;
				m_pbbExplosion = new MGM_Billboard(m_nExplosionRep*2 + 8, m_nExplosionRep*2 + 8, vCenter) ;

				pDev->SetRenderState(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE) ;
				pDev->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE) ;
				pDev->SetRenderState(D3DRENDERSTATE_LIGHTING, FALSE);
				pDev->SetTextureStageState(0, D3DTSS_ADDRESS, D3DTADDRESS_CLAMP ) ;

				m_pbbExplosion->RenderBillboard(pDev, *pvEyePt) ;

				pDev->SetRenderState(D3DRENDERSTATE_LIGHTING, TRUE);
				pDev->SetTextureStageState(0, D3DTSS_ADDRESS, D3DTADDRESS_WRAP ) ;

				delete m_pbbExplosion ;
			}

		// draw HUD:
			if (0)//m_bMaintainHUD)
			{
				pDev->SetTexture(0, NULL) ;

				HUD_DrawShieldGraph(pDev) ;
				HUD_DrawWeaponsGraph(pDev) ;
				HUD_DrawLCDSpeed(pDev, pTex) ;
				HUD_DrawLCDLapTime(pDev, pTex, nMaxLaps, m_fAllTimeLocalBestLapTimeS) ;
				HUD_DrawLCDPos(pDev, pTex, nMaxPos) ;
				if (bShowCrosshair)
					HUD_DrawCrosshair(pDev, pTex) ;
			}

		// draw bounding sphere:
			if (bShowBSs || m_bHitByExternalMissile)
			{
				pDev->SetRenderState (D3DRENDERSTATE_CULLMODE, D3DCULL_NONE) ;
				pDev->SetRenderState (D3DRENDERSTATE_LIGHTING, FALSE) ;
				
				D3DLVERTEX *v = m_pVerticesBS ;
				D3DCOLOR c = D3DRGBA (1.0f - m_fShieldLevel, m_fShieldLevel, 0, 0.25f) ;
				for (unsigned i = 0 ; i < m_dwNumVerticesBS ; i ++)
				{
					v->color = c ;
					v ++ ;
				}

				pDev->DrawIndexedPrimitive
									(D3DPT_TRIANGLELIST,
									 D3DFVF_LVERTEX,
									 m_pVerticesBS,
									 m_dwNumVerticesBS,
									 m_pIndicesBS,
									 m_dwNumIndicesBS,
									 0) ;
				pDev->SetRenderState (D3DRENDERSTATE_LIGHTING, TRUE) ;
			}
			m_bHitByExternalMissile = FALSE ;

		D3DLVERTEX v[4] ;
		
	//
	// Render fighter's headlight:
	//
	
	/*	v[0] = D3DLVERTEX(m_vHeadLight,
						  D3DRGB(1,0,0), D3DRGB(0,0,0), 0, 0) ;
		v[1] = D3DLVERTEX(vBoundaryBoxBR,
						  D3DRGB(1,0,0), D3DRGB(0,0,0), 0, 1) ;
		v[2] = D3DLVERTEX(m_vHeadLight + m_lytHeadLight.dvDirection,
						  D3DRGB(0,0,1), D3DRGB(0,0,0), 1, 1) ;
		pDev->SetRenderState (D3DRENDERSTATE_CULLMODE, D3DCULL_NONE) ;
		pDev->SetRenderState (D3DRENDERSTATE_LIGHTING, FALSE) ;
		pDev->SetTexture(0, NULL) ;
		pDev->DrawPrimitive (D3DPT_TRIANGLELIST, D3DFVF_LVERTEX, v, 3, 0) ;
		pDev->SetRenderState (D3DRENDERSTATE_LIGHTING, TRUE) ;
	*/

	//
	// Render some face normals:
	//
		/*
		for (int seg = 0 ; seg < trkMain.nSegments ; seg ++)
		{
			x4lt *p = (x4lt*)trkMain.Segments[seg].ro.GetFirstTriangle() ;
			while (p)
			{
				float nx, ny, nz ;
				nx = p->Points[0].nx  ;
				ny = p->Points[0].ny  ;
				nz = p->Points[0].nz  ;

				v[0] = D3DLVERTEX(D3DVECTOR(p->Points[0].x,
											p->Points[0].y,
											p->Points[0].z),
								  D3DRGBA(1,0,0,0.7), D3DRGB(0,0,0), 0, 0) ;

				v[1] = D3DLVERTEX(D3DVECTOR(p->Points[1].x,
											p->Points[1].y,
											p->Points[1].z),
								  D3DRGBA(0,1,0,0.7), D3DRGB(0,0,0), 0, 0) ;
				
				v[2] = D3DLVERTEX(D3DVECTOR(p->Points[0].x + nx/3 ,
											p->Points[0].y + ny/3 ,
											p->Points[0].z + nz/3 ),
								  D3DRGBA(0,0,0,0.7), D3DRGB(0,0,0), 0, 0) ;

				pDev->SetRenderState (D3DRENDERSTATE_CULLMODE, D3DCULL_NONE) ;
				pDev->SetRenderState (D3DRENDERSTATE_LIGHTING, FALSE) ;
				pDev->SetTexture(0, NULL) ;
				pDev->DrawPrimitive (D3DPT_TRIANGLELIST, D3DFVF_LVERTEX, v, 3, 0) ;
				pDev->SetRenderState (D3DRENDERSTATE_LIGHTING, TRUE) ;
				pDev->SetRenderState (D3DRENDERSTATE_CULLMODE, D3DCULL_CCW) ;

				p = (x4lt*)p->pNext ;
			}
		}
		*/
	//
	// Render fighter's planes.
	//
		/*v[0] = D3DLVERTEX(vCenter + vZAxis,
						  D3DRGB(1,0,0), D3DRGB(0,0,0), 0, 0) ;
		v[1] = D3DLVERTEX(vCenter,
						  D3DRGB(0,1,0), D3DRGB(0,0,0), 0, 1) ;
		v[2] = D3DLVERTEX(vCenter + vZAxis + D3DVECTOR(0,0,1),
						  D3DRGB(0,0,1), D3DRGB(0,0,0), 1, 1) ;
		pDev->SetRenderState (D3DRENDERSTATE_CULLMODE, D3DCULL_NONE) ;
		pDev->SetRenderState (D3DRENDERSTATE_LIGHTING, FALSE) ;
		pDev->SetTexture(0, NULL) ;
		pDev->DrawPrimitive (D3DPT_TRIANGLELIST, D3DFVF_LVERTEX, v, 3, 0) ;
		pDev->SetRenderState (D3DRENDERSTATE_LIGHTING, TRUE) ;
		pDev->SetRenderState (D3DRENDERSTATE_CULLMODE, D3DCULL_CCW) ;*/
		
	//
	// Render all flight-path points:
	//
/*		for (int j = 0 ; j < trkMain.nFlightPathPoints - 1 ; j ++)
		{
			v[0] = D3DLVERTEX(trkMain.vFlightPathPoints[j],
							  D3DRGB(1,0,0), D3DRGB(0,0,0), 0, 0) ;
			v[1] = D3DLVERTEX(trkMain.vFlightPathPoints[j+1] + D3DVECTOR(0, 1.0f, 0),
							  D3DRGB(1,0,0), D3DRGB(0,0,0), 0, 1) ;
			v[2] = D3DLVERTEX(trkMain.vFlightPathPoints[j+1],
							  D3DRGB(1,0,0), D3DRGB(0,0,0), 1, 1) ;
			pDev->SetRenderState (D3DRENDERSTATE_CULLMODE, D3DCULL_NONE) ;
			pDev->SetRenderState (D3DRENDERSTATE_LIGHTING, FALSE) ;
			pDev->SetTexture(0, NULL) ;
			pDev->DrawPrimitive (D3DPT_TRIANGLELIST, D3DFVF_LVERTEX, v, 3, 0) ;
			pDev->SetRenderState (D3DRENDERSTATE_LIGHTING, TRUE) ;
			pDev->SetRenderState (D3DRENDERSTATE_CULLMODE, D3DCULL_CCW) ;
		}*/
		
	//
	// Render fighter's bounding FPPs:
	//
		/*if (bShowBoundingFPPs)
		{
			pDev->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
		
			v[0] = D3DLVERTEX(t->vFlightPathPoints[m_ndxFPP1],
							  D3DRGBA(1,0,0,.5), D3DRGB(0,0,0), 0, 1) ;
			v[1] = D3DLVERTEX(t->vFlightPathPoints[m_ndxFPP2],
							  D3DRGBA(0,1,0,.5), D3DRGB(0,0,0), 1, 1) ;
			v[2] = D3DLVERTEX(t->vFlightPathPoints[m_ndxFPP2] + D3DVECTOR(0, 3.0f, 0),
							  D3DRGBA(0,1,0,.5), D3DRGB(0,0,0), 1, 0) ;
			pDev->SetRenderState (D3DRENDERSTATE_CULLMODE, D3DCULL_NONE) ;
			pDev->SetRenderState (D3DRENDERSTATE_LIGHTING, FALSE) ;
			pDev->SetTexture(0, pTex[MISC_TEX_START + 0]) ;
			pDev->DrawPrimitive (D3DPT_TRIANGLELIST, D3DFVF_LVERTEX, v, 3, 0) ;

			v[0] = D3DLVERTEX(t->vFlightPathPoints[m_ndxFPP1],
							  D3DRGBA(1,0,0,.5), D3DRGB(0,0,0), 0, 1) ;
			v[1] = D3DLVERTEX(t->vFlightPathPoints[m_ndxFPP2] + D3DVECTOR(0, 3.0f, 0),
							  D3DRGBA(0,1,0,.5), D3DRGB(0,0,0), 1, 0) ;
			v[2] = D3DLVERTEX(t->vFlightPathPoints[m_ndxFPP1] + D3DVECTOR(0, 3.0f, 0),
							  D3DRGBA(1,0,0,.5), D3DRGB(0,0,0), 0, 0) ;
			pDev->DrawPrimitive (D3DPT_TRIANGLELIST, D3DFVF_LVERTEX, v, 3, 0) ;
			pDev->SetRenderState (D3DRENDERSTATE_LIGHTING, TRUE) ;
			pDev->SetRenderState (D3DRENDERSTATE_CULLMODE, D3DCULL_CCW) ;

			pDev->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
		}*/
		
		/*pDev->SetRenderState (D3DRENDERSTATE_CULLMODE, D3DCULL_NONE) ;
		pDev->SetRenderState (D3DRENDERSTATE_LIGHTING, FALSE) ;
		pDev->SetTexture(0, NULL) ;
		v[0] = D3DLVERTEX(vCenter,
						  D3DRGBA(1,1,1,1), D3DRGB(0,0,0), 0, 1) ;
		v[1] = D3DLVERTEX(vCenter + D3DVECTOR(0,1,0),
						  D3DRGBA(1,1,1,1), D3DRGB(0,0,0), 1, 0) ;
		v[2] = D3DLVERTEX(m_vCD2[0],
						  D3DRGBA(1,0,0,1), D3DRGB(0,0,0), 0, 0) ;
		pDev->DrawPrimitive (D3DPT_TRIANGLELIST, D3DFVF_LVERTEX, v, 3, 0) ;
		pDev->SetRenderState (D3DRENDERSTATE_CULLMODE, D3DCULL_CCW) ;*/
	}

/*
 *
 * Scales the fighter, and its lights.
 *
 */
	void CFighter::ScaleFighter(float s)
	{
		m_lytHeadLight.dvPosition *= s ;
		m_vHeadLight *= s ;
		m_lytTailLight.dvPosition *= s ;
		m_vTailLight *= s ;
		Scale(s, TRUE) ;
	}

/*
 *
 * Renders HUD speed bar-graph.
 *
 */
#define	NO_BARS 50
	void CFighter::HUD_DrawSpeedGraph(LPDIRECT3DDEVICE7 pDev)
	{
		D3DTLVERTEX vs [3] ;
		float		w, h, x1, y1, a ;
		float		speed = (float)fabs(m_fVelocityX) + (float)fabs(m_fVelocityZ) ;

		D3DVIEWPORT7 d3dvpViewport ;
		pDev->GetViewport (&d3dvpViewport) ;
		w = d3dvpViewport.dwWidth / 10.0f ;
		h = d3dvpViewport.dwHeight / (float)NO_BARS * 0.8f ;
		y1 = d3dvpViewport.dwHeight * 0.1f ;
		x1 = d3dvpViewport.dwWidth * 0.1f ;
		a = 0.5f ;

		for (int j = 0 ; j < NO_BARS ; j ++)
		{
			D3DCOLOR c ;
			
			int i = j ;

			c = D3DRGBA (0.5f, 0.5f, 0.5f, a) ;

			vs[0] = D3DTLVERTEX (D3DVECTOR (x1, h * i + y1, 0.1f),
								 0, c, c, 0, 1) ;
			vs[1] = D3DTLVERTEX (D3DVECTOR (x1, h * (i + 1) + y1, 0.1f),
								 0, c, c, 0, 1) ;
			vs[2] = D3DTLVERTEX (D3DVECTOR (x1 + (w * (1.0f - ((float)i / (float)(NO_BARS - 1)))), h * (i + 1) + y1, 0.1f),
								 0, c, c, 0, 1) ;
			pDev->DrawPrimitive (D3DPT_TRIANGLELIST, D3DFVF_TLVERTEX, vs, 3, 0) ;

			vs[0] = D3DTLVERTEX (D3DVECTOR (x1, h * i + y1, 0.1f),
								 0, c, c, 0, 1) ;
			vs[1] = D3DTLVERTEX (D3DVECTOR (x1 + (w * (1.0f - ((float)i / (float)(NO_BARS - 1)))), h * (i + 0) + y1, 0.1f),
								 0, c, c, 0, 1) ;
			vs[2] = D3DTLVERTEX (D3DVECTOR (x1 + (w * (1.0f - ((float)i / (float)(NO_BARS - 1)))), h * (i + 1) + y1, 0.1f),
								 0, c, c, 0, 1) ;

			pDev->DrawPrimitive (D3DPT_TRIANGLELIST, D3DFVF_TLVERTEX, vs, 3, 0) ;
		}
		for (j = (int)((float)NO_BARS * (speed / m_fCurMaxSpeedForwards)) ; j > 0 ; j --)
		{
			D3DCOLOR c ;
			
			int i = NO_BARS - j ;

			c = D3DRGBA (1.0f * (1.0f - ((float)i / (float)(NO_BARS - 1))),
						 1.0f * (0.0f + ((float)i / (float)(NO_BARS - 1))),
						 0.0f, a) ;

			vs[0] = D3DTLVERTEX (D3DVECTOR (x1, h * i + y1, 0.1f),
								 0, c, c, 0, 1) ;
			vs[1] = D3DTLVERTEX (D3DVECTOR (x1, h * (i + 1) + y1, 0.1f),
								 0, c, c, 0, 1) ;
			vs[2] = D3DTLVERTEX (D3DVECTOR (x1 + (w * (1.0f - ((float)i / (float)(NO_BARS - 1)))), h * (i + 1) + y1, 0.1f),
								 0, c, c, 0, 1) ;
			pDev->DrawPrimitive (D3DPT_TRIANGLELIST, D3DFVF_TLVERTEX, vs, 3, 0) ;

			vs[0] = D3DTLVERTEX (D3DVECTOR (x1, h * i + y1, 0.1f),
								 0, c, c, 0, 1) ;
			vs[1] = D3DTLVERTEX (D3DVECTOR (x1 + (w * (1.0f - ((float)i / (float)(NO_BARS - 1)))), h * (i + 0) + y1, 0.1f),
								 0, c, c, 0, 1) ;
			vs[2] = D3DTLVERTEX (D3DVECTOR (x1 + (w * (1.0f - ((float)i / (float)(NO_BARS - 1)))), h * (i + 1) + y1, 0.1f),
								 0, c, c, 0, 1) ;

			pDev->DrawPrimitive (D3DPT_TRIANGLELIST, D3DFVF_TLVERTEX, vs, 3, 0) ;
		}
	}

/*
 *
 * Renders HUD shield level bar-graph.
 *
 */
	void CFighter::HUD_DrawShieldGraph(LPDIRECT3DDEVICE7 pDev)
	{
		D3DTLVERTEX vs [3] ;
		float		w, h, x1, y1, a ;

		D3DVIEWPORT7 d3dvpViewport ;
		pDev->GetViewport (&d3dvpViewport) ;
		w = d3dvpViewport.dwWidth / 15.0f ;
		h = d3dvpViewport.dwHeight / (float)NO_BARS * 0.8f ;
		y1 = d3dvpViewport.dwHeight * 0.1f ;
		x1 = d3dvpViewport.dwWidth * 0.95f ;
		a = 0.5f ;

		for (int j = 0 ; j < NO_BARS ; j ++)
		{
			D3DCOLOR c ;
			
			int i = j ;

			c = D3DRGBA (0.5f, 0.5f, 0.5f, a) ;

			vs[0] = D3DTLVERTEX (D3DVECTOR (x1, h * i + y1, 0.1f),
								 0, c, c, 0, 1) ;
			vs[1] = D3DTLVERTEX (D3DVECTOR (x1, h * (i + 1) + y1, 0.1f),
								 0, c, c, 0, 1) ;
			vs[2] = D3DTLVERTEX (D3DVECTOR (x1 - (w * (1.0f - ((float)i / (float)(NO_BARS - 1)))), h * (i + 1) + y1, 0.1f),
								 0, c, c, 0, 1) ;
			pDev->DrawPrimitive (D3DPT_TRIANGLELIST, D3DFVF_TLVERTEX, vs, 3, 0) ;

			vs[0] = D3DTLVERTEX (D3DVECTOR (x1, h * i + y1, 0.1f),
								 0, c, c, 0, 1) ;
			vs[1] = D3DTLVERTEX (D3DVECTOR (x1 - (w * (1.0f - ((float)i / (float)(NO_BARS - 1)))), h * (i + 0) + y1, 0.1f),
								 0, c, c, 0, 1) ;
			vs[2] = D3DTLVERTEX (D3DVECTOR (x1 - (w * (1.0f - ((float)i / (float)(NO_BARS - 1)))), h * (i + 1) + y1, 0.1f),
								 0, c, c, 0, 1) ;

			pDev->DrawPrimitive (D3DPT_TRIANGLELIST, D3DFVF_TLVERTEX, vs, 3, 0) ;
		}
		for (j = (int)((float)NO_BARS * (m_fShieldLevel / 1.0f)) ; j > 0 ; j --)
		{
			D3DCOLOR c ;
			
			int i = NO_BARS - j ;

			c = D3DRGBA (1.0f * (0.0f + ((float)i / (float)(NO_BARS - 1))),
						 1.0f * (1.0f - ((float)i / (float)(NO_BARS - 1))),
						 0.0f, a) ;

			vs[0] = D3DTLVERTEX (D3DVECTOR (x1, h * i + y1, 0.1f),
								 0, c, c, 0, 1) ;
			vs[1] = D3DTLVERTEX (D3DVECTOR (x1, h * (i + 1) + y1, 0.1f),
								 0, c, c, 0, 1) ;
			vs[2] = D3DTLVERTEX (D3DVECTOR (x1 - (w * (1.0f - ((float)i / (float)(NO_BARS - 1)))), h * (i + 1) + y1, 0.1f),
								 0, c, c, 0, 1) ;
			pDev->DrawPrimitive (D3DPT_TRIANGLELIST, D3DFVF_TLVERTEX, vs, 3, 0) ;

			vs[0] = D3DTLVERTEX (D3DVECTOR (x1, h * i + y1, 0.1f),
								 0, c, c, 0, 1) ;
			vs[1] = D3DTLVERTEX (D3DVECTOR (x1 - (w * (1.0f - ((float)i / (float)(NO_BARS - 1)))), h * (i + 0) + y1, 0.1f),
								 0, c, c, 0, 1) ;
			vs[2] = D3DTLVERTEX (D3DVECTOR (x1 - (w * (1.0f - ((float)i / (float)(NO_BARS - 1)))), h * (i + 1) + y1, 0.1f),
								 0, c, c, 0, 1) ;

			pDev->DrawPrimitive (D3DPT_TRIANGLELIST, D3DFVF_TLVERTEX, vs, 3, 0) ;
		}
	}

/*
 *
 * Renders HUD weapons level bar-graph.
 *
 */
	void CFighter::HUD_DrawWeaponsGraph(LPDIRECT3DDEVICE7 pDev)
	{
		D3DTLVERTEX vs [3] ;
		float		w, h, x1, y1, a ;

		D3DVIEWPORT7 d3dvpViewport ;
		pDev->GetViewport (&d3dvpViewport) ;
		w = d3dvpViewport.dwWidth / 15.0f ;
		h = d3dvpViewport.dwHeight / (float)NO_BARS * 0.8f ;
		y1 = d3dvpViewport.dwHeight * 0.1f ;
		x1 = d3dvpViewport.dwWidth * 0.05f ;
		a = 0.5f ;

		for (int j = 0 ; j < NO_BARS ; j ++)
		{
			D3DCOLOR c ;
			
			int i = j ;

			c = D3DRGBA (0.5f, 0.5f, 0.5f, a) ;

			vs[0] = D3DTLVERTEX (D3DVECTOR (x1, h * i + y1, 0.1f),
								 0, c, c, 0, 1) ;
			vs[1] = D3DTLVERTEX (D3DVECTOR (x1, h * (i + 1) + y1, 0.1f),
								 0, c, c, 0, 1) ;
			vs[2] = D3DTLVERTEX (D3DVECTOR (x1 + (w * (1.0f - ((float)i / (float)(NO_BARS - 1)))), h * (i + 1) + y1, 0.1f),
								 0, c, c, 0, 1) ;
			pDev->DrawPrimitive (D3DPT_TRIANGLELIST, D3DFVF_TLVERTEX, vs, 3, 0) ;

			vs[0] = D3DTLVERTEX (D3DVECTOR (x1, h * i + y1, 0.1f),
								 0, c, c, 0, 1) ;
			vs[1] = D3DTLVERTEX (D3DVECTOR (x1 + (w * (1.0f - ((float)i / (float)(NO_BARS - 1)))), h * (i + 0) + y1, 0.1f),
								 0, c, c, 0, 1) ;
			vs[2] = D3DTLVERTEX (D3DVECTOR (x1 + (w * (1.0f - ((float)i / (float)(NO_BARS - 1)))), h * (i + 1) + y1, 0.1f),
								 0, c, c, 0, 1) ;

			pDev->DrawPrimitive (D3DPT_TRIANGLELIST, D3DFVF_TLVERTEX, vs, 3, 0) ;
		}
		
		m_nMissilesLoose = 0 ;
		for (int i = 0 ; i < MAX_MISSILES ; i ++)
		{
			if (m_pmisMissiles[i]->m_bLoose)
				m_nMissilesLoose ++ ;
		}

		int nMissilesRemaining = MAX_MISSILES - m_nMissilesLoose ;
		for (j = (int)((float)NO_BARS * ((float)nMissilesRemaining / (float)MAX_MISSILES)) ; j > 0 ; j --)
		{
			D3DCOLOR c ;
			
			int i = NO_BARS - j ;

			c = D3DRGBA (1.0f * (0.0f + ((float)i / (float)(NO_BARS - 1))),
						 1.0f * (1.0f - ((float)i / (float)(NO_BARS - 1))),
						 0.0f, a) ;

			vs[0] = D3DTLVERTEX (D3DVECTOR (x1, h * i + y1, 0.1f),
								 0, c, c, 0, 1) ;
			vs[1] = D3DTLVERTEX (D3DVECTOR (x1, h * (i + 1) + y1, 0.1f),
								 0, c, c, 0, 1) ;
			vs[2] = D3DTLVERTEX (D3DVECTOR (x1 + (w * (1.0f - ((float)i / (float)(NO_BARS - 1)))), h * (i + 1) + y1, 0.1f),
								 0, c, c, 0, 1) ;
			pDev->DrawPrimitive (D3DPT_TRIANGLELIST, D3DFVF_TLVERTEX, vs, 3, 0) ;

			vs[0] = D3DTLVERTEX (D3DVECTOR (x1, h * i + y1, 0.1f),
								 0, c, c, 0, 1) ;
			vs[1] = D3DTLVERTEX (D3DVECTOR (x1 + (w * (1.0f - ((float)i / (float)(NO_BARS - 1)))), h * (i + 0) + y1, 0.1f),
								 0, c, c, 0, 1) ;
			vs[2] = D3DTLVERTEX (D3DVECTOR (x1 + (w * (1.0f - ((float)i / (float)(NO_BARS - 1)))), h * (i + 1) + y1, 0.1f),
								 0, c, c, 0, 1) ;

			pDev->DrawPrimitive (D3DPT_TRIANGLELIST, D3DFVF_TLVERTEX, vs, 3, 0) ;
		}
	}


/*
 *
 * Renders speed in HUD LCD-type digits.
 *
 */
	void CFighter::HUD_DrawLCDSpeed(LPDIRECT3DDEVICE7 pDev, LPDIRECTDRAWSURFACE7 *pTex)
	{
		char sz[20] ;

		sprintf (sz, "%d", (int)(m_fSpeed * MACH1_MPH)) ;

		float i = m_fSpeed / (m_fTurboMaxSpeedForwards * 1.25f) ;
		D3DVIEWPORT7 d3dvpViewport ;
		pDev->GetViewport (&d3dvpViewport) ;
		m_lcdHUD.SetSize((int)(d3dvpViewport.dwHeight * (0.1f + (m_fSpeed > m_fBaseMaxSpeedForwards ? (i * 0.05f) : 0)))) ;
		m_lcdHUD.SetColor(i, (1 - i), 0) ;

		m_lcdHUD.RenderDigits(pDev, sz,
					(int)(d3dvpViewport.dwWidth * 0.05f),
					(int)(d3dvpViewport.dwHeight * 0.15f)) ;

//Render2DTexQuad(pDev, pTex, HUD_TEX_START + 1, 0, 0, 0.25f, 0.25f, 0) ;

		pDev->SetRenderState (D3DRENDERSTATE_CULLMODE, D3DCULL_NONE) ;

		//pDev->SetRenderState(D3DRENDERSTATE_COLORKEYENABLE, TRUE);
		pDev->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
		
		pDev->SetTexture(0, pTex[HUD_TEX_START + 1]) ;
		D3DCOLOR c = D3DRGBA(1,1,1,1) ;

		D3DTLVERTEX v[3] ;
		v[0] = D3DTLVERTEX(D3DVECTOR(0, 0, 0), 1, c, c, 0.0f, 0.0f) ;
		v[1] = D3DTLVERTEX(D3DVECTOR(d3dvpViewport.dwWidth/4.0f, 0, 0), 1, c, c, 1.0f, 0.0f) ;
		v[2] = D3DTLVERTEX(D3DVECTOR(d3dvpViewport.dwWidth/4.0f, d3dvpViewport.dwHeight/4.0f ,0), 1, c, c, 1.0f, 1.0f) ;
		pDev->DrawPrimitive (D3DPT_TRIANGLELIST, D3DFVF_TLVERTEX, v, 3, 0) ;

		v[0] = D3DTLVERTEX(D3DVECTOR(0, 0, 0), 1, c, c, 0.0f, 0.0f) ;
		v[1] = D3DTLVERTEX(D3DVECTOR(0, d3dvpViewport.dwHeight/4.0f, 0), 1, c, c, 0.0f, 1.0f) ;
		v[2] = D3DTLVERTEX(D3DVECTOR(d3dvpViewport.dwWidth/4.0f, d3dvpViewport.dwHeight/4.0f ,0), 1, c, c, 1.0f, 1.0f) ;
		pDev->DrawPrimitive (D3DPT_TRIANGLELIST, D3DFVF_TLVERTEX, v, 3, 0) ;

		pDev->SetTexture(0, NULL) ;
		pDev->SetRenderState(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE) ;
		pDev->SetRenderState(D3DRENDERSTATE_COLORKEYENABLE, FALSE) ;

		/*//restore RS.
		pDev->SetTextureStageState(0,D3DTSS_ADDRESS,D3DTADDRESS_WRAP) ;
		pDev->SetRenderState(D3DRENDERSTATE_TEXTUREPERSPECTIVE,1);*/
	}

/*
 *
 * Renders position in HUD LCD-type digits.
 *
 */
	void CFighter::HUD_DrawLCDPos(LPDIRECT3DDEVICE7 pDev, LPDIRECTDRAWSURFACE7 *pTex, int nMaxPos)
	{
		char sz[200] ;

		D3DVIEWPORT7 d3dvpViewport ;
		pDev->GetViewport (&d3dvpViewport) ;

		float x = d3dvpViewport.dwWidth * 0.1f ;
		float y = d3dvpViewport.dwHeight * 0.7f ;
		float w = d3dvpViewport.dwWidth * 0.2f ;
		float h = d3dvpViewport.dwHeight * 0.2f ;

	//
	// Position:
	//
		sprintf (sz, "%d/%d", m_nPos, nMaxPos) ;
		m_lcdHUD.SetSize ((int)(d3dvpViewport.dwHeight * 0.05f)) ;
		m_lcdHUD.SetColor (233.0f / 256.0f, 190.0f / 256.0f, 36.0f / 256.0f) ;
		m_lcdHUD.RenderDigits(pDev, sz, (int)(x + w * 0.25), (int)(y + h*0.75)) ;

		pDev->SetRenderState(D3DRENDERSTATE_COLORKEYENABLE, TRUE);
		pDev->SetRenderState (D3DRENDERSTATE_CULLMODE, D3DCULL_NONE) ;
		pDev->SetTexture(0, pTex[HUD_TEX_START + 2]) ;

		D3DCOLOR c = D3DRGBA(1,1,1,1) ;
		D3DTLVERTEX v[3] ;
		v[0] = D3DTLVERTEX(D3DVECTOR(x, y, 0), 1, c, c, 0.0f, 0.0f) ;
		v[1] = D3DTLVERTEX(D3DVECTOR(x+w, y, 0), 1, c, c, 1.0f, 0.0f) ;
		v[2] = D3DTLVERTEX(D3DVECTOR(x+w, y+h, 0), 1, c, c, 1.0f, 1.0f) ;
		pDev->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_TLVERTEX, v, 3, 0) ;

		v[0] = D3DTLVERTEX(D3DVECTOR(x, y, 0), 1, c, c, 0.0f, 0.0f) ;
		v[1] = D3DTLVERTEX(D3DVECTOR(x, y+h, 0), 1, c, c, 0.0f, 1.0f) ;
		v[2] = D3DTLVERTEX(D3DVECTOR(x+w, y+h,0), 1, c, c, 1.0f, 1.0f) ;
		pDev->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_TLVERTEX, v, 3, 0) ;

		pDev->SetTexture(0, NULL) ;
		pDev->SetRenderState(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE) ;
		pDev->SetRenderState(D3DRENDERSTATE_COLORKEYENABLE, FALSE) ;
	}

/*
 *
 * Renders rotating crosshair.
 *
 */
	void CFighter::HUD_DrawCrosshair(LPDIRECT3DDEVICE7 pDev, LPDIRECTDRAWSURFACE7 *pTex)
	{
		D3DVIEWPORT7 d3dvpViewport ;
		pDev->GetViewport (&d3dvpViewport) ;

		// maintain exact square on target area.
		float wp = 0.75f * d3dvpViewport.dwWidth ;	// width in pixels.
		float hp = wp ;								// make height same as width.
		float  w = 0.75f ;
		float  h = hp / d3dvpViewport.dwHeight ;
		
		// ATI: DXT3
		// 3DFX: DXT5
		// NVIDIA: ?

pDev->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA) ;
pDev->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA) ;
pDev->SetTextureStageState(0,D3DTSS_ALPHAOP, D3DTOP_MODULATE) ;
		
Render2DTexQuad(pDev, pTex, HUD_TEX_START + 5, 0.5f-w/2, 0.5f-h/2, w, h, 0, 0, 1, 0, 0.25, m_fCrosshairRotation) ;

pDev->SetTextureStageState(0,D3DTSS_ALPHAOP, D3DTOP_SELECTARG1) ;
	}

	
/*
 *
 * Renders lap time in HUD LCD-type digits.
 *
 */
	void CFighter::HUD_DrawLCDLapTime(LPDIRECT3DDEVICE7 pDev, LPDIRECTDRAWSURFACE7 *pTex, int nMaxLaps, float best)
	{
		char sz[20] ;

		D3DVIEWPORT7 d3dvpViewport ;
		pDev->GetViewport (&d3dvpViewport) ;

	//
	// Current lap:
	//
		sprintf (sz, "%d/%d", m_nCurLap, nMaxLaps) ;
		float x = d3dvpViewport.dwWidth * 0.7f ;
		float y = d3dvpViewport.dwHeight * 0.7f ;
		float w = d3dvpViewport.dwWidth * 0.2f ;
		float h = d3dvpViewport.dwHeight * 0.2f ;
		m_lcdHUD.SetSize ((int)(h / 4)) ;
		m_lcdHUD.SetColor (245.0f / 256.0f, 65.0f / 256.0f, 10.0f / 256.0f) ;
		m_lcdHUD.RenderDigits(pDev, sz, (int)(x + w*0.25), (int)(y + h*0.75)) ;

		pDev->SetRenderState(D3DRENDERSTATE_COLORKEYENABLE, TRUE);
		pDev->SetRenderState(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE) ;
		pDev->SetTexture(0, pTex[HUD_TEX_START + 3]) ;

		D3DCOLOR c = D3DRGBA(1,1,1,1) ;
		D3DTLVERTEX v[3] ;
		v[0] = D3DTLVERTEX(D3DVECTOR(x, y, 0), 1, c, c, 0.0f, 0.0f) ;
		v[1] = D3DTLVERTEX(D3DVECTOR(x+w, y, 0), 1, c, c, 1.0f, 0.0f) ;
		v[2] = D3DTLVERTEX(D3DVECTOR(x+w, y+h, 0), 1, c, c, 1.0f, 1.0f) ;
		pDev->DrawPrimitive (D3DPT_TRIANGLELIST, D3DFVF_TLVERTEX, v, 3, 0) ;

		v[0] = D3DTLVERTEX(D3DVECTOR(x, y, 0), 1, c, c, 0.0f, 0.0f) ;
		v[1] = D3DTLVERTEX(D3DVECTOR(x, y+h, 0), 1, c, c, 0.0f, 1.0f) ;
		v[2] = D3DTLVERTEX(D3DVECTOR(x+w, y+h,0), 1, c, c, 1.0f, 1.0f) ;
		pDev->DrawPrimitive (D3DPT_TRIANGLELIST, D3DFVF_TLVERTEX, v, 3, 0) ;

		pDev->SetTexture(0, NULL) ;
		pDev->SetRenderState(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE) ;
		pDev->SetRenderState(D3DRENDERSTATE_COLORKEYENABLE, FALSE) ;

	//
	// Current lap time, and best lap time:
	//
		x = d3dvpViewport.dwWidth * 0.4f ;
		y = d3dvpViewport.dwHeight * 0.7f ;
		w = d3dvpViewport.dwWidth * 0.2f ;
		h = d3dvpViewport.dwHeight * 0.2f ;
		sprintf (sz, "%0.1f", m_fLapTimeS) ;
		m_lcdHUD.SetSize ((int)(h / 4)) ;
		m_lcdHUD.SetColor (195.0f / 256.0f, 203.0f / 256.0f, 237.0f / 256.0f) ;
		m_lcdHUD.RenderDigits(pDev, sz, (int)(x + w * 0.25), (int)(y + h * 0.75)) ;
		
		if (m_fBestLapTimeS != -1.0f)
		{
			sprintf (sz, "%0.1f", m_fBestLapTimeS) ;
			m_lcdHUD.SetSize ((int)(h / 6)) ;
			m_lcdHUD.SetColor (0.9f, 0.9f, 0.1f) ;
			m_lcdHUD.RenderDigits(pDev, sz, (int)(x + (w)), (int)(y + h * 1.1f)) ;
		}
		if (best != 10000)
		{
			sprintf (sz, "%0.1f", best) ;
			m_lcdHUD.SetSize ((int)(h / 6)) ;
			m_lcdHUD.SetColor (0.1f, 0.9f, 0.1f) ;
			m_lcdHUD.RenderDigits(pDev, sz, (int)(x - (w / 4)), (int)(y + h * 1.1f)) ;
		}

		pDev->SetRenderState(D3DRENDERSTATE_COLORKEYENABLE, TRUE);
		pDev->SetRenderState (D3DRENDERSTATE_CULLMODE, D3DCULL_NONE) ;
		pDev->SetTexture(0, pTex[HUD_TEX_START + 4]) ;

		v[0] = D3DTLVERTEX(D3DVECTOR(x, y, 0), 1, c, c, 0.0f, 0.0f) ;
		v[1] = D3DTLVERTEX(D3DVECTOR(x+w, y, 0), 1, c, c, 1.0f, 0.0f) ;
		v[2] = D3DTLVERTEX(D3DVECTOR(x+w, y+h, 0), 1, c, c, 1.0f, 1.0f) ;
		pDev->DrawPrimitive (D3DPT_TRIANGLELIST, D3DFVF_TLVERTEX, v, 3, 0) ;

		v[0] = D3DTLVERTEX(D3DVECTOR(x, y, 0), 1, c, c, 0.0f, 0.0f) ;
		v[1] = D3DTLVERTEX(D3DVECTOR(x, y+h, 0), 1, c, c, 0.0f, 1.0f) ;
		v[2] = D3DTLVERTEX(D3DVECTOR(x+w, y+h,0), 1, c, c, 1.0f, 1.0f) ;
		pDev->DrawPrimitive (D3DPT_TRIANGLELIST, D3DFVF_TLVERTEX, v, 3, 0) ;

		pDev->SetTexture(0, NULL) ;
		pDev->SetRenderState(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE) ;
		pDev->SetRenderState(D3DRENDERSTATE_COLORKEYENABLE, FALSE) ;

	//
	// Previous lap times:
	//
		/*for (int i = 1 ; i < m_nCurLap ; i ++)
		{
			sprintf (sz, "%0.2f", m_fPrevLapTimesS[i - 1]) ;
			m_lcdHUD.SetSize ((int)(d3dvpViewport.dwHeight * 0.03f)) ;
			m_lcdHUD.SetColor (0.9f, 0.9f, 0.9f) ;
			m_lcdHUD.RenderDigits(pDev, sz,
						(int)(d3dvpViewport.dwWidth * 0.85f),
						(int)(d3dvpViewport.dwHeight * (0.85f - (i * 0.1f)))) ;
		}*/
	}

/*
 *
 */
	void CFighter::SetOrientationY(D3DVECTOR *vEyePt, D3DVECTOR *vLookAtPt, float fNewOrientationY)
	{
		float d = fNewOrientationY - m_fOrientationY;

		m_fOrientationY = fNewOrientationY ;

		RotateY(vCenter, d, TRUE) ;

		RotateVectorY(&m_vHeadLight, d, &vCenter) ;
		m_lytHeadLight.dvPosition.x = m_vHeadLight.x ;
		m_lytHeadLight.dvPosition.y = m_vHeadLight.y ;
		m_lytHeadLight.dvPosition.z = m_vHeadLight.z ;
		RotateVectorY(&m_lytHeadLight.dvDirection, d, &D3DVECTOR(0,0,0)) ;

		RotateVectorY(&m_vTailLight, d, &vCenter) ;
		m_lytTailLight.dvPosition.x = m_vTailLight.x ;
		m_lytTailLight.dvPosition.y = m_vTailLight.y ;
		m_lytTailLight.dvPosition.z = m_vTailLight.z ;
	}
	
/*
 *
 */
	void CFighter::SetRollAngle(D3DVECTOR *vEyePt, D3DVECTOR *vLookAtPt, float fNewRollAngle)
	{
		D3DVECTOR plane = vZAxis ;
		float da = m_fRollAngle - fNewRollAngle ;

		m_fRollAngle = fNewRollAngle ;

		RotateArb(vCenter, da, plane, TRUE) ;
	}
	
/*
 *
 * Moves the fighter and its lights to the specfied center point.
 *
 */
	void CFighter::MoveTo(D3DVECTOR *pvEyePt, D3DVECTOR *pvLookAtPt, D3DVECTOR *vNewCenter)
	{
		float dx = vCenter.x - vNewCenter->x ;
		float dy = vCenter.y - vNewCenter->y ;
		float dz = vCenter.z - vNewCenter->z ;
		
		Translate(-dx, -dy, -dz, FALSE, TRUE, TRUE, TRUE) ;

		TranslateVector(&m_vFireLeft,  -dx, -dy, -dz) ;
		TranslateVector(&m_vFireRight, -dx, -dy, -dz) ;
		
		/*char sz[256] ;
		sprintf(sz, "moved vFireLeft to %0.2f,%0.2f,%0.2f", m_vFireLeft.x, m_vFireLeft.y, m_vFireLeft.z) ;
		MessageBox(NULL, sz, "", MB_OK) ;*/

		/*TranslateVector(&m_vBB_TL, -dx, -dy, -dz) ;
		TranslateVector(&m_vBB_TR, -dx, -dy, -dz) ;
		TranslateVector(&m_vBB_BL, -dx, -dy, -dz) ;
		TranslateVector(&m_vBB_BR, -dx, -dy, -dz) ;
		TranslateVector(&m_vBB_Center, -dx, -dy, -dz) ;*/

		TranslateVector(pvEyePt,    -dx, -dy, -dz) ;
		TranslateVector(pvLookAtPt, -dx, -dy, -dz) ;

		TranslateVector(&m_vHeadLight, -dx, -dy, -dz) ;
		m_lytHeadLight.dvPosition.x = m_vHeadLight.x ;
		m_lytHeadLight.dvPosition.y = m_vHeadLight.y ;
		m_lytHeadLight.dvPosition.z = m_vHeadLight.z ;

		TranslateVector(&m_vTailLight, -dx, -dy, -dz) ;
		m_lytTailLight.dvPosition.x = m_vTailLight.x ;
		m_lytTailLight.dvPosition.y = m_vTailLight.y ;
		m_lytTailLight.dvPosition.z = m_vTailLight.z ;
	}

/*
 *
 * Positions the camera to be directly inside the fighter, looking out.
 *
 */
	void CFighter::SetCameraInternal(CTrack *t, D3DVECTOR *pvEyePt, D3DVECTOR *pvLookAtPt, LPDIRECT3DDEVICE7 pDev)
	{
		//*pvEyePt    = vCenter ;
		//*pvLookAtPt = vCenter + D3DVECTOR(1.0f * m_fXCompNeg, 0, 1.0f * m_fZCompNeg) ;
		
		D3DVECTOR vEye, vLookAt, o ;
		o		= D3DVECTOR(0, 0, 0) ;
		vEye    = D3DVECTOR(0, 0, 0) ;
		vLookAt = D3DVECTOR(0, 0, 1) ;
		RotateVectorY(&vEye,    m_fOrientationY, &o) ;
		RotateVectorY(&vLookAt, m_fOrientationY, &o) ;
		*pvEyePt    = vCenter + vEye ;
		*pvLookAtPt = vCenter + vLookAt ;

		m_bMaintainInternalCamera = TRUE ;
	}

/*
 *
 * Positions the camera to be directly above the fighter, looking straight down.
 *
 */
	void CFighter::SetCameraBirdsEye(CTrack *t, D3DVECTOR *pvEyePt, D3DVECTOR *pvLookAtPt, float h, LPDIRECT3DDEVICE7 pDev)
	{
		*pvEyePt    = vCenter + D3DVECTOR(0, h, 0) ;
		*pvLookAtPt = vCenter ;

		m_bMaintainInternalCamera = FALSE ;
		
		/*D3DMATRIX matWorld ;
		D3DUtil_SetIdentityMatrix (matWorld) ;
		pDev->SetTransform(D3DTRANSFORMSTATE_WORLD, &matWorld) ;*/
	}

/*
 *
 * Positions the camera to be above and behind the fighter, looking ahead and down.
 *
 */
	void CFighter::SetCameraAbove(CTrack *t, D3DVECTOR *pvEyePt, D3DVECTOR *pvLookAtPt, float h, LPDIRECT3DDEVICE7 pDev)
	{
		//*pvEyePt    = vCenter + D3DVECTOR(-h * 2.0f * m_fXCompNeg, h, -h * 2.0f * m_fZCompNeg) ;
		//*pvLookAtPt = vCenter + D3DVECTOR (h * 1.5f * m_fXCompNeg, 0,  h * 1.5f * m_fZCompNeg) ;

		D3DVECTOR vEye, vLookAt, o ;
		o		= D3DVECTOR(0, 0, 0) ;
		vEye    = D3DVECTOR(0, h, -h * 2.0f) ;
		vLookAt = D3DVECTOR(0, 0,  h * 1.5f) ;
		RotateVectorY(&vEye,    m_fOrientationY, &o) ;
		RotateVectorY(&vLookAt, m_fOrientationY, &o) ;
		*pvEyePt    = vCenter + vEye ;
		*pvLookAtPt = vCenter + vLookAt ;
		m_bMaintainInternalCamera = FALSE ;
	}

/*
 *
 * Positions the camera to be behind the fighter, looking ahead.
 *
 */
	void CFighter::SetCameraBehind(CTrack *t, D3DVECTOR *pvEyePt, D3DVECTOR *pvLookAtPt, float h, LPDIRECT3DDEVICE7 pDev)
	{
		//*pvEyePt    = vCenter + D3DVECTOR(  -h * m_fXCompNeg, 0,   -h * m_fZCompNeg) ;
		//*pvLookAtPt = vCenter + D3DVECTOR(1.0f * m_fXCompNeg, 0, 1.0f * m_fZCompNeg) ;

		D3DVECTOR vEye, vLookAt, o ;
		o		= D3DVECTOR(0, 0,  0) ;
		vEye    = D3DVECTOR(0, 0, -h) ;
		vLookAt = D3DVECTOR(0, 0,  1) ;
		RotateVectorY(&vEye,    m_fOrientationY, &o) ;
		RotateVectorY(&vLookAt, m_fOrientationY, &o) ;
		*pvEyePt    = vCenter + vEye ;
		*pvLookAtPt = vCenter + vLookAt ;
		
		m_bMaintainInternalCamera = FALSE ;
		D3DMATRIX matWorld ;
		D3DUtil_SetIdentityMatrix (matWorld) ;
		pDev->SetTransform(D3DTRANSFORMSTATE_WORLD, &matWorld) ;
	}


/*
 *
 * Performs collision modeling.
 *
 */
	void CFighter::HandleFighterCollision(CFighter *f)
	{
		float e ;
		float fInitialSpeed ;
		
		fInitialSpeed = (float)fabs(m_fVelocityX) + (float)fabs(m_fVelocityZ) + (float)fabs(m_fVelocityY) ;

		f->m_fVelocityX += m_fVelocityX / 2 ;
		f->m_fVelocityY += m_fVelocityY / 2 ;
		f->m_fVelocityZ += m_fVelocityZ / 2 ;

		// this models a bounce:
		e = 0.05f ;
		D3DVECTOR vel = D3DVECTOR(m_fVelocityX, m_fVelocityY, m_fVelocityZ) ;
		vel = vel - ((DotProduct(vel, m_vNormalCD2)) * (1.0f+e) * m_vNormalCD2) ;
		m_fVelocityX = vel.x ;
		m_fVelocityY = vel.y ;
		m_fVelocityZ = vel.z ;

		// punish the player for hitting the fighter!!!
		m_fVelocityX *= 0.5f ;
		m_fVelocityY *= 0.5f ;
		m_fVelocityZ *= 0.5f ;
		float damage ;
		damage = (1.0f - m_fShieldStrength) * ((float)fabs(m_fVelocityX) + (float)fabs(m_fVelocityY) + (float)fabs(m_fVelocityZ)) ;
		//damage *= 0.03f ;

		if (m_bActiveUserShip)
			m_fShieldLevel -= damage ;
	}

/*
 */
	void CFighter::HandleTrackObjectCollision(CTrackObject *to)
	{
		//to->m_bActive = FALSE ;
		
		if (!m_bActiveUserShip)
			return ;

		// speed... UP
		if (to->m_nType == 0)
		{
			m_fCurMaxSpeedForwards = m_fTurboMaxSpeedForwards ;
			m_fCurRollAngle = m_fTurboRollAngle ;

			m_fSecsSinceTurboEngaged = 0.0f ;
			while (m_fSpeed < m_fBaseMaxSpeedForwards)
			{
				m_fVelocityX *= 1.1f ;
				m_fVelocityZ *= 1.1f ;
				m_fSpeed = (float)fabs(m_fVelocityX) + (float)fabs(m_fVelocityZ) /*+ (float)fabs(m_fVelocityY)*/ ;
			}
		}

		// craziness... UP
		if (to->m_nType == 2)
		{
			if (!m_bRolling)
				StartRoll() ;

			m_fVelocityY = 2.0f ;
			if (m_fShieldLevel < 1.0f)
			{
				m_fShieldLevel += 0.05f ;
				if (m_fShieldLevel > 1.0f)
					m_fShieldLevel = 1.0f ;
			}
			/*if (rnd() < 0.2f)
				if (!m_bRolling)
					StartRoll() ;*/
		}
	}
	
/*
 */
	void CFighter::HandleTrackCollision()
	{
		float e ;
		float fInitialSpeed ;
		int sx, sz ;

		if (m_fVelocityX > 0.0f) sx = +1 ; else sx = -1 ;
		if (m_fVelocityZ > 0.0f) sz = +1 ; else sz = -1 ;
		
		fInitialSpeed = (float)fabs(m_fVelocityX) + (float)fabs(m_fVelocityZ) + (float)fabs(m_fVelocityY) ;

		// this models a bounce:
		e = 3.5f ;
		D3DVECTOR vel = D3DVECTOR(m_fVelocityX, m_fVelocityY, m_fVelocityZ) ;
		vel = vel - ((DotProduct(vel, m_vNormalCD2 /* m_fDirection*/)) * (1.0f+e) * m_vNormalCD2) ;
		m_fVelocityX = vel.x ;
		m_fVelocityY = vel.y ;
		m_fVelocityZ = vel.z ;

		// punish the player for hitting the track!!!
		m_fVelocityX *= 0.9f ;
		m_fVelocityY *= 0.9f ;
		m_fVelocityZ *= 0.9f ;

		//kludge.
		m_fSpeed = (float)fabs(m_fVelocityX) + (float)fabs(m_fVelocityZ) + (float)fabs(m_fVelocityY) ;
		int i = 0 ;
		while ((m_fSpeed > m_fCurMaxSpeedForwards / 2 || m_fSpeed >= fInitialSpeed) && i < 10)
		{
			i ++ ;
			m_fVelocityX *= 0.9f ;
			m_fVelocityY *= 0.9f ;
			m_fVelocityZ *= 0.9f ;
			m_fSpeed = (float)fabs(m_fVelocityX) + (float)fabs(m_fVelocityZ) + (float)fabs(m_fVelocityY) ;
		}

		float damage ;
		damage = (1.0f - m_fShieldStrength) * ((float)fabs(m_fVelocityX) + (float)fabs(m_fVelocityY) + (float)fabs(m_fVelocityZ)) ;
		//damage *= 0.03f ;

		if (m_bActiveUserShip)
			m_fShieldLevel -= damage ;

		BOOL bXChangedSign = FALSE ;
		BOOL bZChangedSign = FALSE ;
		if ((m_fVelocityX > 0.0f && sx == -1) || (m_fVelocityX < 0.0f && sx == +1))
			bXChangedSign = TRUE ;
		if ((m_fVelocityZ > 0.0f && sz == -1) || (m_fVelocityZ < 0.0f && sz == +1))
			bZChangedSign = TRUE ;
		
		if (bXChangedSign && bZChangedSign)
			m_fDirection *= -1.0f ;
	}
	
/*
 *
 * Performs fighter-track collision detection.
 *
 * TODO: optimize - extensively! kills fps. 
 * 
 * Maybe just include verts. with normal.y != 1 (i.e. NOT the flat track quads)?
 *
 */
#define FORWARD_NET_SIZE 150	// too much....
#define BACK_NET_SIZE 150
	BOOL CFighter::DetectTrackCollision(CTrack *t, BOOL bTestAABB)
	{
		unsigned	ndxFPP, ndxFPPCur ;
		x4lt		*pCDNet [FORWARD_NET_SIZE + BACK_NET_SIZE], *pCDNetCur ;
		int			ndxSeg ;
		D3DVECTOR	vAABB[36] ;
		
	//
	// Determine which track poly to start testing at:
	//
		ndxFPP = t->GetNearestFPPndx(&vCenter) ;
		ndxFPPCur = ndxFPP ;
		ndxSeg = t->ndxFlightPathPointSegment[ndxFPP] ;

		pCDNetCur = t->px4ltFlightPathPoints[ndxFPP] ;
		int j ;
		for (int i = j = 0 ; i < BACK_NET_SIZE ; i ++)
		{
			if (pCDNetCur->bIncludeInCDNet)
			{
				pCDNetCur->flag = 2 ;
				pCDNet[j++] = pCDNetCur ;
			}

			if (pCDNetCur->pPrevious)
				pCDNetCur = (x4lt*)pCDNetCur->pPrevious ;
			else
				if (ndxSeg == 0)
					pCDNetCur = t->Segments[t->nSegments - 1].ro.pFastLastTriangle ;
				else
					pCDNetCur = t->Segments[ndxSeg - 1].ro.pFastLastTriangle ;
			
			/*SHOULD WORK? pCDNetCur = t->px4ltFlightPathPoints[t->GetFPPndx(ndxFPP, -i)] ;*/
		}

		/*NOT NEEDED?*/ pCDNetCur = t->px4ltFlightPathPoints[ndxFPP] ;

		for (i = BACK_NET_SIZE ; i < FORWARD_NET_SIZE + BACK_NET_SIZE ; i ++)
		{
			if (pCDNetCur->bIncludeInCDNet)
			{
				pCDNetCur->flag = 2 ;
				pCDNet[j++] = pCDNetCur ;
			}

			if (pCDNetCur->pNext)
				pCDNetCur = (x4lt*)pCDNetCur->pNext ;
			else
				if (ndxSeg == t->nSegments - 1)
					pCDNetCur = t->Segments[0].ro.GetFirstTriangle() ;
				else
					pCDNetCur = t->Segments[ndxSeg + 1].ro.GetFirstTriangle() ;

			/*SHOULD WORK? pCDNetCur = t->px4ltFlightPathPoints[t->GetFPPndx(ndxFPP, +i - BACK_NET_SIZE)] ;*/
		}
		int nCDNetSize = j ;

	//
	// Get the fighter's AABB:
	//
		if (bTestAABB)
			GetAABB(&vAABB[0]) ;
		
	//
	// Test each AABB/indexed poly for interesection with each track poly:
	//
		int collision = 0 ;
		x4lt *p ;
		for (i = 0 ; i < nCDNetSize ; i ++)
		{
			p = pCDNet[i] ;
			if (!p)
				break ;

			float u0[3] = { p->Points[0].x,   p->Points[0].y,   p->Points[0].z } ;
			float u1[3] = { p->Points[1].x,   p->Points[1].y,   p->Points[1].z } ;
			float u2[3] = { p->Points[2].x,   p->Points[2].y,   p->Points[2].z } ;
			
			if (bTestAABB)
				for (int j = 0 ; j < 36 ; j += 3)
				{
					float v0[3] = { vAABB[j+0].x, vAABB[j+0].y, vAABB[j+0].z } ;
					float v1[3] = { vAABB[j+1].x, vAABB[j+1].y, vAABB[j+1].z } ;
					float v2[3] = { vAABB[j+2].x, vAABB[j+2].y, vAABB[j+2].z } ;
					if (NoDivTriTriISect(v0, v1, v2, u0, u1, u2))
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

			else	// tests INDEXED verts.
			{
				for (unsigned i = 0 ; i < m_nRenderStates && !collision ; i ++)
					for (unsigned v = 0 ; v < m_ntvRS[i].dwNumIndices - 3 ; v += 3)
					{
						float v0[3], v1[3], v2[3] ;
						if (m_dwFVF == D3DFVF_VERTEX)
						{
							unsigned ndx = m_ntvRS[i].pIndices[v] ;
							v0[0] = m_ntvRS[i].pVertices[ndx].x ;
							v0[1] = m_ntvRS[i].pVertices[ndx].y ;
							v0[2] = m_ntvRS[i].pVertices[ndx].z ;
							v1[0] = m_ntvRS[i].pVertices[ndx+1].x ;
							v1[1] = m_ntvRS[i].pVertices[ndx+1].y ;
							v1[2] = m_ntvRS[i].pVertices[ndx+1].z ;
							v2[0] = m_ntvRS[i].pVertices[ndx+2].x ;
							v2[1] = m_ntvRS[i].pVertices[ndx+2].y ;
							v2[2] = m_ntvRS[i].pVertices[ndx+2].z ;
						}
						if (m_dwFVF == D3DFVF_LVERTEX)
						{
							unsigned ndx = m_ntvRS[i].pIndices[v] ;
							v0[0] = m_ntvRS[i].pLitVertices[ndx].x ;
							v0[1] = m_ntvRS[i].pLitVertices[ndx].y ;
							v0[2] = m_ntvRS[i].pLitVertices[ndx].z ;
							v1[0] = m_ntvRS[i].pLitVertices[ndx+1].x ;
							v1[1] = m_ntvRS[i].pLitVertices[ndx+1].y ;
							v1[2] = m_ntvRS[i].pLitVertices[ndx+1].z ;
							v2[0] = m_ntvRS[i].pLitVertices[ndx+2].x ;
							v2[1] = m_ntvRS[i].pLitVertices[ndx+2].y ;
							v2[2] = m_ntvRS[i].pLitVertices[ndx+2].z ;
						}

						if (NoDivTriTriISect(v0, v1, v2, u0, u1, u2))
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

			if (collision)
				break ;
		}

		return collision ;

		//return 0 ;
	}

/*
 *
 * Performs missile-fighter collision detection.
 * Sphere-Sphere intersection test.
 *
 */
	BOOL CFighter::DetectMissileFighterCollision(CMissile *m, CFighter *f, BOOL bTestAABB)
	{
		int collision ;
		collision = FALSE ;

		if (fabs(Magnitude(m->vCenter - f->vCenter)) < f->m_fRadiusBS * 2.0f + m->m_fRadiusBS)
			collision = TRUE ;

/*
		D3DVECTOR vAABB1[36] ;
		D3DVECTOR vAABB2[36] ;

	//
	// Get both AABBs:
	//
		   GetAABB(vAABB1) ;
		f->GetAABB(vAABB2) ;
		
	//
	// Perform test:
	//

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
		}*/
		//if (collision)
		//	MessageBox(NULL, "mf col", "", MB_OK) ;

		return collision ;
	}

/*
 *
 * Performs fighter-fighter collision detection.
 *
 */
	BOOL CFighter::DetectFighterCollision(CFighter *f, BOOL bTestAABB)
	{
		int collision ;
		D3DVECTOR vAABB1[36] ;
		D3DVECTOR vAABB2[36] ;

		//if (Magnitude(vCenter - f->vCenter) > m_fRadiusBS)
//			return FALSE ;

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
	}

/*
 *
 *
 *
 */
	void CFighter::Accelerate (float fps)
	{
		float x, z, dx, dz ;

		int sx, sz ;

		if (m_fDirection == 0.0f)
			m_fDirection = +1.0f ;
		else
		{
			if (m_fVelocityX > 0.0f) sx = +1 ; else sx = -1 ;
			if (m_fVelocityZ > 0.0f) sz = +1 ; else sz = -1 ;
		}

		GetXAndZComponentsFromYRotation (m_fOrientationY, &x, &z) ;
		dx = 0.2f * m_fEnginePower * (60.0f / fps) * x * (1.0f - (m_fSpeed / m_fCurMaxSpeedForwards)) ;
		dz = 0.2f * m_fEnginePower * (60.0f / fps) * z * (1.0f - (m_fSpeed / m_fCurMaxSpeedForwards)) ;
		
		//char s[200];
		//sprintf(s, "dx=%0.2f  x=%0.2f\ndz=%0.2f  z=%0.2f", dx, x, dz, z) ;
		//MessageBox(NULL,s,"",MB_OK);

		if (fabs(m_fVelocityX) + fabs(dx) + fabs(m_fVelocityZ) + fabs(dz) < m_fBaseMaxSpeedForwards || m_fDirection == -1.0f)
		{
			m_fVelocityX += dx ;
			m_fVelocityZ += dz ;
		}

		BOOL bXChangedSign = FALSE ;
		BOOL bZChangedSign = FALSE ;
		if ((m_fVelocityX > 0.0f && sx == -1) || (m_fVelocityX < 0.0f && sx == +1))
			bXChangedSign = TRUE ;
		if ((m_fVelocityZ > 0.0f && sz == -1) || (m_fVelocityZ < 0.0f && sz == +1))
			bZChangedSign = TRUE ;
		
		if (bXChangedSign && bZChangedSign)
			m_fDirection *= -1.0f ;
	}

/*
 *
 * Brakes the fighter.
 *
 */
	void CFighter::Decelerate (float fps)
	{
		float x, z, dx, dz; 

		int sx, sz ;
		if (m_fDirection == 0.0f)
			m_fDirection = -1.0f ;
		else
		{
			if (m_fVelocityX > 0.0f) sx = +1 ; else sx = -1 ;
			if (m_fVelocityZ > 0.0f) sz = +1 ; else sz = -1 ;
		}

		GetXAndZComponentsFromYRotation (m_fOrientationY, &x, &z) ;
		dx = 0.2f * (m_fDirection == -1 ? m_fEnginePower : m_fBrakePower) * (60.0f / fps) * x ;//* (1.0f - (m_fSpeed / m_fCurMaxSpeedForwards)) ;
		dz = 0.2f * (m_fDirection == -1 ? m_fEnginePower : m_fBrakePower) * (60.0f / fps) * z ;//* (1.0f - (m_fSpeed / m_fCurMaxSpeedForwards)) ;
		
		if (fabs(m_fVelocityX) + fabs(dx) + fabs(m_fVelocityZ) + fabs(dz) < m_fMaxSpeedBackwards || m_fDirection == +1.0f)
		{
			m_fVelocityX -= dx ;
			m_fVelocityZ -= dz ;
		}

		BOOL bXChangedSign = FALSE ;
		BOOL bZChangedSign = FALSE ;
		if ((m_fVelocityX > 0.0f && sx == -1) || (m_fVelocityX < 0.0f && sx == +1))
			bXChangedSign = TRUE ;
		if ((m_fVelocityZ > 0.0f && sz == -1) || (m_fVelocityZ < 0.0f && sz == +1))
			bZChangedSign = TRUE ;
		
		if (bXChangedSign && bZChangedSign)
			m_fDirection *= -1.0f ;
	}

/*
 *
 * Steers the fighter.
 *
 */
	void CFighter::Steer (float fSide, BOOL bSteer, D3DVECTOR *pvEyePt, D3DVECTOR *pvLookAtPt, D3DVECTOR *pvUp, float fps, float fDirectionInTime, LPDIRECT3DDEVICE7 pDev)
	{
		float x, z ;
		static int nRollStep = 0 ;
		D3DVECTOR o = D3DVECTOR(0,0,0) ;
	
		D3DMATRIX m0, m1, m2, matWorld ;

		if (!bSteer)
		{
		//
		// Un-roll:
		//
			float  da = m_fRollSpeed * 10.0f * fDirectionInTime * (60.0f / fps) ;// * (m_fSpeed / m_fCurMaxSpeedForwards) ;
			D3DVECTOR plane = vZAxis ;
			if (fSide == -1.0f && m_fRollAngle > 0.0f)
			{
				if (m_fRollAngle - da < 0.0f)
					da = m_fRollAngle ;

				RotateArb(vCenter, +da, plane, TRUE) ;
				m_fRollAngle -= da ;
			}
			if (fSide == +1.0f && m_fRollAngle < 0.0f)
			{
				if (m_fRollAngle + da > 0.0f)
					da = -m_fRollAngle ;

				RotateArb(vCenter, -da, plane, TRUE) ;
				m_fRollAngle += da ;
			}
		}

		if (bSteer)
		{
		//
		// Steer.
		//
			float d = m_fCurSteerSpeed * 5.0f * fSide * (60.0f / fps) * fDirectionInTime  ;
			
			m_fOrientationY += d ;
			if (m_fOrientationY < -180.0f)
				m_fOrientationY = +180.0f ;
			if (m_fOrientationY > +180.0f)
				m_fOrientationY = -180.0f ;

			GetXAndZComponentsFromYRotation (m_fOrientationY, &x, &z) ;
			m_fXComp = (float)fabs(x) ;
			m_fZComp = (float)fabs(z) ;
			m_fXCompNeg = x ;
			m_fZCompNeg = z ;

		//
		// Modulate velocities according to direction:
		//
			float speed = (float)fabs(m_fVelocityZ) + (float)fabs(m_fVelocityX) ;
			m_fVelocityX = x * speed * m_fDirection ;
			m_fVelocityZ = z * speed * m_fDirection ;

		//
		// Roll:
		//
			if (!m_bRolling)
			{
				float da = m_fRollSpeed * 10.0f * fDirectionInTime * (60.0f / fps) ;// * (m_fSpeed / m_fCurMaxSpeedForwards) ;
				
				D3DVECTOR plane = vZAxis ;
				if (fSide == -1.0f && m_fRollAngle < +m_fCurRollAngle)
				{
					RotateArb(vCenter, -da, plane, TRUE) ;
					m_fRollAngle += da ;
				}
				if (fSide == +1.0f && m_fRollAngle > -m_fCurRollAngle)
				{
					RotateArb(vCenter, +da, plane, TRUE) ;
					m_fRollAngle -= da ;
				}
			}
			
		//
		// Rotate (steer) left and right:
		//
			RotateY(vCenter, d, TRUE) ;

			RotateVectorY(&m_vFireLeft,  d, &vCenter) ;
			RotateVectorY(&m_vFireRight, d, &vCenter) ;

			/*RotateVectorY(&m_vBB_TL, d, &m_vBB_Center) ;
			RotateVectorY(&m_vBB_TR, d, &m_vBB_Center) ;
			RotateVectorY(&m_vBB_BL, d, &m_vBB_Center) ;
			RotateVectorY(&m_vBB_BR, d, &m_vBB_Center) ;*/

			/*RotateVectorY(&m_vBB_TL, d, &vCenter) ;
			RotateVectorY(&m_vBB_TR, d, &vCenter) ;
			RotateVectorY(&m_vBB_BL, d, &vCenter) ;
			RotateVectorY(&m_vBB_BR, d, &vCenter) ;
*/
			if (m_bMaintainCamera)
			{
				RotateVectorY(pvEyePt,	  d, &vCenter) ;
				RotateVectorY(pvLookAtPt, d, &vCenter) ;
			}

			RotateVectorY(&m_vHeadLight, d, &vCenter) ;
			m_lytHeadLight.dvPosition.x = m_vHeadLight.x ;
			m_lytHeadLight.dvPosition.y = m_vHeadLight.y ;
			m_lytHeadLight.dvPosition.z = m_vHeadLight.z ;
			RotateVectorY(&m_lytHeadLight.dvDirection, d, &D3DVECTOR(0,0,0)) ;

			RotateVectorY(&m_vTailLight, d, &vCenter) ;
			m_lytTailLight.dvPosition.x = m_vTailLight.x ;
			m_lytTailLight.dvPosition.y = m_vTailLight.y ;
			m_lytTailLight.dvPosition.z = m_vTailLight.z ;
		}

	//
	// Use the world matrix to roll the camera with the ship:
	//
		if (m_bMaintainInternalCamera && m_bMaintainCamera && !m_bRolling)
		{		
			D3DUtil_SetTranslateMatrix(m0, -pvEyePt->x, -pvEyePt->y, -pvEyePt->z) ;
			D3DUtil_SetRotationMatrix (m1, vZAxis, +m_fRollAngle * g_DEGTORAD) ;
			D3DUtil_SetTranslateMatrix(m2, +pvEyePt->x, +pvEyePt->y, +pvEyePt->z) ;
			D3DUtil_SetIdentityMatrix(matWorld) ;
			D3DMath_MatrixMultiply(matWorld, matWorld, m0) ;
			D3DMath_MatrixMultiply(matWorld, matWorld, m1) ;
			D3DMath_MatrixMultiply(matWorld, matWorld, m2) ;
			pDev->SetTransform(D3DTRANSFORMSTATE_WORLD, &matWorld) ;
		}
	}
	
/*
 * wxwindows.org
 *
 * joanna stewart - 0207 608 8308 - Front Office role.
 * gerard - 0207 432 2700
 * ben catapul - 0207 655 8651
 * justin - ref 4421 2223 - 0207 422 9156
 * scott - 0208 461 66 70
 * jony nash - 0207 309 3599
 * robert - 01371 87 99 67
 *
 */
	void CFighter::Roll(float fDirectionInTime, D3DVECTOR *pvEyePt, D3DVECTOR *pvLookAtPt, D3DVECTOR *pvUp, float fps, LPDIRECT3DDEVICE7 pDev)
	{
		static i = 0 ;
		int nRolls = 2 ; 
		int nSteps = (int)(46.0f / (60.0f / fps)) ;
		float d = 360.0f / (float)nSteps ;
		
		if (i < nSteps * 1)
		{
			i ++ ;

			m_fRollingAngle += (d * fDirectionInTime) * m_fRollDirection ;
			
			if (m_bMaintainInternalCamera && m_bMaintainCamera)
			{	
				// internal camera, easy.

				D3DMATRIX m0, m1, m2, matWorld ;

				D3DUtil_SetTranslateMatrix(m0, -pvEyePt->x, -pvEyePt->y, -pvEyePt->z) ;
				D3DUtil_SetRotationMatrix (m1, vZAxis, +m_fRollingAngle * g_DEGTORAD) ;
				D3DUtil_SetTranslateMatrix(m2, +pvEyePt->x, +pvEyePt->y, +pvEyePt->z) ;
				D3DUtil_SetIdentityMatrix(matWorld) ;
				D3DMath_MatrixMultiply(matWorld, matWorld, m0) ;
				D3DMath_MatrixMultiply(matWorld, matWorld, m1) ;
				D3DMath_MatrixMultiply(matWorld, matWorld, m2) ;

				pDev->SetTransform(D3DTRANSFORMSTATE_WORLD, &matWorld) ;
			}
			if (!m_bMaintainInternalCamera && m_bMaintainCamera)
			{
				// external camera, harder: prepares mat. for render code 2 use

				D3DMATRIX m0, m1, m2, matWorld ;

				D3DUtil_SetTranslateMatrix(m0, -vCenter.x, -vCenter.y, -vCenter.z) ;
				D3DUtil_SetRotationMatrix (m1, vZAxis, +m_fRollingAngle * g_DEGTORAD) ;
				D3DUtil_SetTranslateMatrix(m2, +vCenter.x, +vCenter.y, +vCenter.z) ;
				D3DUtil_SetIdentityMatrix(matWorld) ;
				D3DMath_MatrixMultiply(matWorld, matWorld, m0) ;
				D3DMath_MatrixMultiply(matWorld, matWorld, m1) ;
				D3DMath_MatrixMultiply(matWorld, matWorld, m2) ;

				m_mat360RollMatrix = matWorld ;
			}
		}
		else
		{
			i = 0 ;
			m_fRollingAngle = 0.0f ;
			m_bRolling = FALSE ;
		}
	}

/*
 *
 */
	void CFighter::StartRoll(void)
	{
		m_bRolling = TRUE ;
		m_fRollingAngle = 0.0f ;
		
		if (rnd() < 0.5f)
			m_fRollDirection = +1.0f ;
		else
			m_fRollDirection = -1.0f ;
	}

/*
 *
 */
	void CFighter::Friction(float fps)
	{
		m_fVelocityX *= (1 - (0.005f * (60/fps))) ;
		m_fVelocityZ *= (1 - (0.005f * (60/fps))) ;
		m_fVelocityY *= (1 - (0.005f * (60/fps))) ;
	}

/*
 *
 */
	void CFighter::Gravity(float fps)
	{
		if (m_ty != -1 /*&& vCenter.y > m_ty*/)
		{
			float d = vCenter.y - m_ty ;
			
			float g = 0.03f ;
			// vary g with distance, to avoid large displacements
			// at low altitudes.
			//float g = 0.001f * d ;
			// limit g.
			//if (g > 0.5f)
			//	g = 0.5f ;
			// framerate modifier.
			g *= (60.0f / fps) ;

			// and only update velocity after testing for min. height.
			float newv = m_fVelocityY - g ;
			if (vCenter.y + newv > m_ty)
				m_fVelocityY -= g ;
		}
	}
		
/*
 *
 * Moves the fighter according to its current velocity.
 *
 */
	float CFighter::Move(float x, float y, float z, D3DVECTOR *pvEyePt, D3DVECTOR *pvLookAtPt, float fps, float fDirectionInTime, CTrack *t, BOOL bMoveShipVerts, BOOL bMoveAABB, BOOL bMoveCamera, BOOL bMaintainTimer)
	{
		float dx, dy, dz ;
		float ty ;
		float fFPPThreshold = 4.0f ;
		BOOL  b ;
		
		if (bMaintainTimer)
		{
			static int bFirstMove = TRUE ;

			if (bFirstMove)
			{
				bFirstMove = FALSE ;
				m_ulLapStartTimeMS = timeGetTime() ;
			}

			/*char sz[256];
			sprintf(sz, "%0.2f", m_ulLapStartTimeMS) ;
			MessageBox(NULL, sz, "", MB_OK) ;*/

			m_fLapTimeS = ((float)timeGetTime() - m_ulLapStartTimeMS) / 1000.0f ;
		}

	//
	// Maintain bounding flight-points and measures.
	//
		// TODO: GetNearestFPPndx is OVERTLY COSTLY. It is as costly as xfrming the AABB.
		unsigned newFPP1 = t->GetNearestFPPndx(bMoveShipVerts ? &vCenter : &vAABBCenter) ;
		
		m_ndxFPP1 = newFPP1 ;
		m_fAbsDistanceToFPP = t->GetDistanceToFPP(m_ndxFPP1, bMoveShipVerts ? &vCenter : &vAABBCenter) ;
		m_fHorizDistanceToFPP = t->GetHorizDistanceToFPP(m_ndxFPP1, bMoveShipVerts ? &vCenter : &vAABBCenter) ;
		b = t->GetBetweenFPPs(m_ndxFPP1, t->GetFPPndx(m_ndxFPP1, +1), bMoveShipVerts ? &vCenter : &vAABBCenter) ;
		if (!b)
		{
			m_ndxFPP2 = m_ndxFPP1 ;
			m_ndxFPP1 = t->GetFPPndx(m_ndxFPP2, -1) ;
			m_fBoundingFPPsI = t->GetIntervalFPPs(m_ndxFPP1, m_ndxFPP2, bMoveShipVerts ? &vCenter : &vAABBCenter) ;
		}
		else
		{
			m_ndxFPP2 = t->GetFPPndx(m_ndxFPP1, +1) ;
			m_fBoundingFPPsI = t->GetIntervalFPPs(m_ndxFPP1, m_ndxFPP2, bMoveShipVerts ? &vCenter : &vAABBCenter) ;
		}
		if (m_fBoundingFPPsI > 1.0f)
		{
			m_ndxFPP1 = m_ndxFPP2 ;
			m_ndxFPP2 = t->GetFPPndx(m_ndxFPP1, +1) ;
			m_fBoundingFPPsI = t->GetIntervalFPPs(m_ndxFPP1, m_ndxFPP2, bMoveShipVerts ? &vCenter : &vAABBCenter) ;
		}
		if (m_fBoundingFPPsI < 0.0f)
		{
			m_ndxFPP2 = m_ndxFPP1 ;
			m_ndxFPP1 = t->GetFPPndx(m_ndxFPP2, -1) ;
			m_fBoundingFPPsI = t->GetIntervalFPPs(m_ndxFPP1, m_ndxFPP2,bMoveShipVerts ? &vCenter : &vAABBCenter) ;
		}

	//
	// Keep fighter's height from the track constant; interpolate between FPPs:
	//
		float d = (float)fabs(t->vFlightPathPoints[m_ndxFPP1].y - t->vFlightPathPoints[m_ndxFPP2].y) ;
		
		if (t->vFlightPathPoints[m_ndxFPP1].y > t->vFlightPathPoints[m_ndxFPP2].y)
			ty = t->vFlightPathPoints[m_ndxFPP1].y - (d * m_fBoundingFPPsI) ;
		else
			ty = t->vFlightPathPoints[m_ndxFPP1].y + (d * m_fBoundingFPPsI) ;

		ty += 7.0f ;
		
	//
	// determine if the fighter is still on the track.
	//
		BOOL bFighterWasOnTrack = m_bFighterIsOnTrack ;
		m_bFighterIsOnTrack = m_fHorizDistanceToFPP < 40.0f ;
		
		//if (!m_bFighterIsOnTrack && bFighterWasOnTrack)
		//	m_fVelocityX = m_fVelocityY = m_fVelocityZ = 0.0f ;

	//
	// when ship is still on the track, 
	// ensure fighter doesn't go below minimum height,
	// otherwise, let it crash & burn
	//
	// the commented && clause allows sufficiently high-velocity craft to bounce
	// when they come back down to earth!!! he, he!
	//
		dx = dy = dz = 0.0f ;
		if (m_bFighterIsOnTrack && vCenter.y < ty /*&& fabs(m_fVelocityY) < 1.0f*/)
		{
			dx = 0.0f ;
			dy = +(ty - vCenter.y) ;
			dz = 0.0f ;

			Translate(dx, dy, dz, TRUE, TRUE, TRUE, TRUE) ;

			TranslateVector(&m_vFireLeft,  dx, dy, dz) ;
			TranslateVector(&m_vFireRight, dx, dy, dz) ;

			if (m_bMaintainCamera && bMoveCamera)
			{
				TranslateVector(pvEyePt,	dx, dy, dz) ;
				TranslateVector(pvLookAtPt, dx, dy, dz) ;
			}

			TranslateVector(&m_vHeadLight, dx, dy, dz) ;
			m_lytHeadLight.dvPosition.x = m_vHeadLight.x ;
			m_lytHeadLight.dvPosition.y = m_vHeadLight.y ;
			m_lytHeadLight.dvPosition.z = m_vHeadLight.z ;
			TranslateVector(&m_vTailLight, dx, dy, dz) ;
			m_lytTailLight.dvPosition.x = m_vTailLight.x ;
			m_lytTailLight.dvPosition.y = m_vTailLight.y ;
			m_lytTailLight.dvPosition.z = m_vTailLight.z ;
			
			m_fVelocityY = 0 ;
		}
		
	//
	// Angle fighter (& camera) up or down according to the incline between the FPPs:
	//
		/*D3DVECTOR vOrigin = D3DVECTOR(0,0,0) ;
		D3DVECTOR plane = vXAxis ;
		D3DVECTOR delta = t->vFlightPathPoints[m_ndxFPP1] - t->vFlightPathPoints[m_ndxFPP2] ;

		float h = (float)sqrt((delta.x * delta.x + delta.z * delta.z) + d * d) ;
		float fPitchDelta ;
		float fRequiredPitchAngle ;
		
		fPitchDelta = 0.0f ;
		
		fRequiredPitchAngle = (float)asin(d / h) * g_RADTODEG ;
		m_fRequiredPitchAngle = fRequiredPitchAngle  ;
		m_d = d ;
		m_h = h ;

		//if (delta.y < 0.0f)
		//	fRequiredPitchAngle *= -1.0f ;

		fPitchDelta = fRequiredPitchAngle - m_fPitchAngle ;
		//fPitchDelta /= 120 ;
		m_fPitchAngle += fPitchDelta ;

		//RotateVectorArb(pvLookAtPt, -fPitchDelta , pvEyePt, &plane) ;
		if (delta.y < 0.0f)
		{
			//RotateVectorArb(pvEyePt,	-fPitchDelta , &vCenter, &plane) ;
			//RotateVectorArb(pvLookAtPt, +fPitchDelta , &vCenter, &plane) ;
		}
		else
		{
			//RotateVectorArb(pvEyePt, +fPitchDelta , &vCenter, &plane) ;
			//RotateVectorArb(pvLookAtPt, +fPitchDelta, &vCenter, &plane) ;
		}

		RotateArb(vCenter, fPitchDelta, plane, TRUE) ;
		
		//RotateVectorArb(&m_lytHeadLight.dvPosition, fPitchDelta, &vCenter, &plane) ;
		//RotateVectorArb(&m_vHeadLight, fPitchDelta, &vCenter, &plane) ;
		//RotateVectorArb(&m_lytHeadLight.dvDirection, fPitchDelta, &vOrigin, &plane) ;
		//m_lytHeadLight.dvPosition.x = m_vHeadLight.x ;
		//m_lytHeadLight.dvPosition.y = m_vHeadLight.y ;
		//m_lytHeadLight.dvPosition.z = m_vHeadLight.z ;*/

	//
	// Translate fighter and its associated lights:
	//
		dx = x * (60.0f / fps) * fDirectionInTime ;
		dy = y * (60.0f / fps) * fDirectionInTime ;
		dz = z * (60.0f / fps) * fDirectionInTime ;
		
		Translate(dx, dy, dz, FALSE, bMoveShipVerts, bMoveAABB, bMoveAABB) ;

		TranslateVector(&m_vFireLeft,  dx, dy, dz) ;
		TranslateVector(&m_vFireRight, dx, dy, dz) ;

		if (m_bMaintainCamera && bMoveCamera)
		{
			TranslateVector(pvEyePt,	dx, dy, dz) ;
			TranslateVector(pvLookAtPt, dx, dy, dz) ;
		}

		if (bMoveShipVerts)
		{
			TranslateVector(&m_vHeadLight, dx, dy, dz) ;
			m_lytHeadLight.dvPosition.x = m_vHeadLight.x ;
			m_lytHeadLight.dvPosition.y = m_vHeadLight.y ;
			m_lytHeadLight.dvPosition.z = m_vHeadLight.z ;

			TranslateVector(&m_vTailLight, dx, dy, dz) ;
			m_lytTailLight.dvPosition.x = m_vTailLight.x ;
			m_lytTailLight.dvPosition.y = m_vTailLight.y ;
			m_lytTailLight.dvPosition.z = m_vTailLight.z ;
		}

	//
	// Maintain lap timings:
	//
		if (m_ndxFPP1 >= (signed)t->nFlightPathPoints / 2 && m_ndxFPP1 <= (signed)t->nFlightPathPoints / 2 + 5)
			m_bPassedCheckpoint = TRUE ;

		if (m_ndxFPP1 >= 0 && m_ndxFPP1 <= 20 && bMaintainTimer)
		{
			if (m_bPassedCheckpoint)
			{
				if (m_nCurLap == 1)
					m_fBestLapTimeS = m_fLapTimeS ;
				else
					if (m_fLapTimeS < m_fBestLapTimeS)
						m_fBestLapTimeS = m_fLapTimeS ;

				m_fPrevLapTimesS[m_nCurLap-1] = m_fLapTimeS ;
				m_nCurLap ++ ;
				m_bPassedCheckpoint = FALSE ;
				m_ulLapStartTimeMS = timeGetTime() ;
				m_fLapTimeS = 0.0f ;
			}
		}

	//
	// Maintain current track segment:
	//
		m_ndxCurSeg = t->GetSegmentNoFromFPP(m_ndxFPP1) ;

		return ty ;
	}

/*
 *
 * Loads vertex data from the specified .X file, and moves the data into
 * CRenderObject's members.
 *
 */
	HRESULT CFighter::InitFromXFile(char *szFile, float r, float g, float b, float a)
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
		pXFile->EnumObjects(MoveFileObjectDataCB, NULL, (VOID*)this) ;
		SAFE_DELETE (pXFile) ;
		GetBoundaries(FALSE) ;
		
	//
	// Create a suitable material for the fighter:
	//
		ZeroMemory(&mtrFighter, sizeof(D3DMATERIAL7)) ;
	    D3DUtil_InitMaterial(mtrFighter, r, g, b, a) ;

		/*D3DVECTOR vTL, vBR ;
		vTL = vBoundaryBoxTL ;
		vBR = vBoundaryBoxBR ;
		sprintf(sz,"nVerts: %d\n nIndices: %d\n pVerts: 0x%x\n pIndices: 0x%x\nTL: %0.2f,%0.2f,%0.2f\nBR: %0.2f,%0.2f,%0.2f\n", (int)nXFileVerts, (int)nXFileIndices, pXFileVerts, pXFileIndices, vTL.x, vTL.y, vTL.z, vBR.x, vBR.y, vBR.z) ;
		MessageBox (NULL, sz, "x4 - CFighter::InitFromXFile()", MB_OK) ;*/
		
	//
	// Create a spotlight on the nose of the fighter's for its head-light:
	//
		float fDepth = (vBoundaryBoxTL.z - vBoundaryBoxBR.z) ;
		float fHeight = (vBoundaryBoxTL.y - vBoundaryBoxBR.y) ;
		m_vHeadLight = D3DVECTOR (vCenter.x, vCenter.y + fHeight * 0, vBoundaryBoxTL.z - fDepth * 0) ;
		ZeroMemory(&m_lytHeadLight, sizeof(D3DLIGHT7));
 		m_lytHeadLight.dltType		= D3DLIGHT_SPOT ;
 		m_lytHeadLight.dvPosition	= m_vHeadLight ;
		m_lytHeadLight.dvDirection	= D3DVECTOR(0,0,1) ;
		m_lytHeadLight.dvRange		= D3DLIGHT_RANGE_MAX ;
		m_lytHeadLight.dvFalloff	= 1.0f ;
		m_lytHeadLight.dvTheta		= g_PI * 0.1f ;
		m_lytHeadLight.dvPhi		= g_PI * 1.0f ;
		m_lytHeadLight.dcvDiffuse.r = 1.0f;
		m_lytHeadLight.dcvDiffuse.g = 1.0f;
		m_lytHeadLight.dcvDiffuse.b = 1.0f;
		m_lytHeadLight.dcvDiffuse.a = 0.0f;
		m_lytHeadLight.dcvAmbient.r = 0.0f;
		m_lytHeadLight.dcvAmbient.g = 0.0f;
		m_lytHeadLight.dcvAmbient.b = 0.0f;
		m_lytHeadLight.dcvAmbient.a = 0.0f;
		m_lytHeadLight.dcvSpecular.r = 0.0f;
		m_lytHeadLight.dcvSpecular.g = 0.0f;
		m_lytHeadLight.dcvSpecular.b = 0.0f;
		m_lytHeadLight.dcvSpecular.a = 0.0f;
		m_lytHeadLight.dvAttenuation0 = 1.0f;
	
	//
	// Create a light to illuminate the fighter.
	//
		m_vTailLight = D3DVECTOR (vCenter.x, vCenter.y * fHeight * 1, vCenter.z - fDepth * 1) ;
		ZeroMemory(&m_lytTailLight, sizeof(D3DLIGHT7)) ;
 		m_lytTailLight.dltType		= D3DLIGHT_POINT ;
 		m_lytTailLight.dvPosition	= m_vTailLight ;
		m_lytTailLight.dvRange		= D3DLIGHT_RANGE_MAX ;
		m_lytTailLight.dvFalloff	= 1.0f ;
		m_lytTailLight.dcvDiffuse.r = 1.0f;
		m_lytTailLight.dcvDiffuse.g = 1.0f;
		m_lytTailLight.dcvDiffuse.b = 1.0f;
		m_lytTailLight.dcvAmbient.r = 1.0f;
		m_lytTailLight.dcvAmbient.g = 1.0f;
		m_lytTailLight.dcvAmbient.b = 1.0f;
		m_lytTailLight.dcvSpecular.r = 1.0f;
		m_lytTailLight.dcvSpecular.g = 1.0f;
		m_lytTailLight.dcvSpecular.b = 1.0f; 
		m_lytTailLight.dvAttenuation0 = 1.0f;
		m_lytTailLight.dvAttenuation1 = 0.2f;

	//
	// Initialise class members:
	//
		m_ndxFPP1 = m_ndxFPP2 = -1 ;

		m_fVelocityX = 0.0f ;
		m_fVelocityY = 0.0f ;
		m_fVelocityZ = 0.0f ;
		m_fOrientationY = 0.0f ;
		m_fRollAngle = 0.0f ;
		m_fPitchAngle = 0.0f ;
		m_fDirection = 0.0f ;
		m_nConsecutiveCollisions = 0 ;

		m_fShieldLevel = 1.00f ;
		m_fShieldStrength = 0.96f ;
		
		m_fEnginePower = 0.1f ;
		m_fBrakePower = 0.9f ;

		m_fBaseSteerSpeed = 0.2f ;
		m_fMaxSteerSpeed = 0.3f ;
		m_fCurSteerSpeed = m_fBaseSteerSpeed ;

		m_fSecsSinceTurboEngaged = -1.0f ;		// -1 indicates not turboing.
		m_fBaseMaxSpeedForwards = 3.777f ;
		m_fTurboMaxSpeedForwards = m_fBaseMaxSpeedForwards * 2.0f ;
		m_fCurMaxSpeedForwards = m_fBaseMaxSpeedForwards ;
		m_fMaxSpeedBackwards = 0.5f ;

		m_fRollDirection = +1.0f ;
		m_fRollSpeed = 0.05f ;
		m_fBaseRollAngle = 90.0f ;
		m_fCurRollAngle = m_fBaseRollAngle ;
		m_fTurboRollAngle = m_fBaseRollAngle * 2.0f ;

		m_fLapTimeS = 0.0f ;
		m_ulLapStartTimeMS = timeGetTime() ;
		m_fBestLapTimeS = -1.0f ;
		m_nCurLap = 1 ;
		m_bPassedCheckpoint = FALSE ;

		m_fXComp = m_fXCompNeg = 0.0f ;
		m_fZComp = m_fZCompNeg = 1.0f ;

		m_fFPPDirection = 0.0f ;
		m_ty = -1.0f ;		// set by Move(...). -1 indicates not set.
		m_fTargetHeightDelta = 0.0f ;

		m_nExplosionRep = 0 ;
		m_fExplosionRepsPerSec = 1.0f ;
		m_fExplosionSecsSpentOnCurrentFrame = 0.0f ;

		m_bExploding = FALSE ;
		m_bRaceOver = FALSE ;

		m_bFireLeft = TRUE ;
		
		m_bFighterIsOnTrack = TRUE ;
		
		m_fCrosshairRotation = 0.0f ;

		m_bHitByExternalMissile = FALSE ;

		return S_OK ;
	}

BOOL MoveFileObjectDataCB( CD3DFileObject* pObject,
						   D3DMATRIX* pmat,
						   VOID* pContext )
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
			c[0] = c[1] = c[2] = D3DRGB(1,1,1) ;
			s[0] = s[1] = s[2] = D3DRGB(1,1,1) ;
			((CFighter*)pContext)->AddTriangle(v, c, s, -1, TRUE) ;
		}
    }

    // Keep enumerating file objects
    return FALSE;
}

/*
 *
 * Returns whether the forward FPPs are on the left or the right of the fighter.
 *
 * >0, right
 * <0, left
 * =-, dead ahead!
 *
 */
	float CFighter::AUTOPILOT_ForwardFPPIsOnLeftOrRight(CTrack *t)
	{
		if (m_ndxFPP2 == -1)
			return 0.0f ;

		// thanx 2 Klaus Hartmann 4 this!

		// note, we 'look ahead' n_la no. of FPPs here.
		int n_la = 2 + (int)((m_fSpeed / m_fCurMaxSpeedForwards) * 2.0f) ;
		D3DVECTOR point ;
		D3DVECTOR planeNormal = vXAxis ;
		float dFromFPPToCenterPlane = 0 ;
		float planeD = -DotProduct(planeNormal, vCenter) ;

		// get the metric
		for (int la = 0 ; la < n_la ; la ++)
		{
			point = t->vFlightPathPoints[t->GetFPPndx(m_ndxFPP2, la)] ;

			// kludge.
			point = D3DVECTOR(point.x, vCenter.y, point.z) ;

			float abs_d = DotProduct(planeNormal, point) + planeD ;
			
			// inverse weighting for look aheads
			// abs_d *= (1.0f - (float)la / (float)n_la) ;

			dFromFPPToCenterPlane += abs_d ;
		}
		
		// avg. the metric
		dFromFPPToCenterPlane /= (float)n_la ;
		return dFromFPPToCenterPlane ;
	}

/*
 *
 */
	void CFighter::Explode()
	{
		D3DVECTOR vPos = vCenter ;

		//Translate(-vPos.x, -vPos.y, -vPos.z, FALSE, TRUE, TRUE, TRUE) ;
		for (int i = 0 ; i < m_nRenderStates ; i ++)
		{
			for (int ndx = 0 ; ndx < m_ntvRS[i].dwNumIndices ; ndx ++)
			{
				m_ntvRS[i].pVertices[ndx].x *= 1.01f ;
				m_ntvRS[i].pVertices[ndx].y *= 1.01f ;
				m_ntvRS[i].pVertices[ndx].z *= 1.01f ;
			}
		}
		//Translate(+vPos.x, +vPos.y, +vPos.z, FALSE, TRUE, TRUE, TRUE) ;
	}