#include "dplay.h"
#include ".\D3DFrame\D3DFile.h"

#include "CTrack.h"
#include "CRenderObject.h"
#include "CMissile.h"
#include "CLCDDigits.h"
#include "CBillBoard.h"

#include "x4_utils.h"

#ifndef __Fighter__
#define __Fighter__

class CFighter : public CRenderObject
{

protected:

public:
#define MAX_MISSILES 64
	
	BOOL			m_bHitByExternalMissile ;

	BOOL			m_bResetCamera ;
	BOOL			m_bRaceOver ;				// 1 when alloted laps are completed
	
	BOOL			m_bUserControl ;			// comp. controlled ship?
	DPID			m_DPID ;					// who flys the ship?
	BOOL			m_bActiveUserShip ;			// set to 0 when players leave
	BOOL			m_bActiveComputerShip ;		// set to 1 when the computer initializes the class
	BOOL			m_bReadyToPlay ;			// set to 1 when remote players broadcast APPUSERMSG_READYNOTIFY

	MGM_Billboard  *m_pbbExplosion ;

	BOOL			m_bExploding ;
	int				m_nExplosionRep ;
	int				m_ndxExplosionTex ;
	float			m_fExplosionRepsPerSec ;
	float			m_fExplosionSecsSpentOnCurrentFrame ;

	CMissile	   *m_pmisMissiles[MAX_MISSILES] ;
	int				m_nMissilesLoose ;
	BOOL			m_bFireLeft ;
	D3DVECTOR		m_vFireLeft,
					m_vFireRight ;
	float			m_fCrosshairRotation ;

	float			m_fFPPDirection ;			// are we going the right way?!
	int				m_nPos ;
	float			m_fPosMetric ;

	D3DVECTOR		m_vCD1[3], m_vCD2[3] ;		// colliding triangles
	D3DVECTOR		m_vNormalCD2 ;				// normal of the triangle we've collided with
	unsigned		m_nConsecutiveCollisions ;  // no. of consecutive time steps with a collision
	int				m_nCollisionHistory ;		// collision occured n frames ago.

	CLCDDigits		m_lcdHUD ;

	float			m_fSpeed ;
	
	float			m_fEnginePower ;			// 0-1.
	float			m_fBrakePower ;				// 0-1.

	float			m_fTurboMaxSpeedForwards ;	// 0-10+ (Mach) used when rolling
	float			m_fCurMaxSpeedForwards ;	// 0-10+ (Mach)
	float			m_fSecsSinceTurboEngaged ;	// seconds since turbo kicked in
	float			m_fBaseMaxSpeedForwards ;	// 0-10+ (Mach)
	float			m_fMaxSpeedBackwards ;		// 0-10+
	float			m_fRollSpeed ;				// 0-1.

	float			m_fBaseSteerSpeed ;			// 0-1.
	float			m_fCurSteerSpeed ;			// 0-1.
	float			m_fMaxSteerSpeed ;			// 0-1.

	float			m_fShieldLevel ;			// 0-1.
	float			m_fShieldStrength ;			// 0-1.

	int				m_ndxFPP1, m_ndxFPP2 ;		// bounding FPPs
	float			m_fBoundingFPPsI ;			// how far(0-1) between bounding FPPs
	float			m_fAbsDistanceToFPP ;		// how far(absolute) to nearest FPP
	float			m_fHorizDistanceToFPP ;		// how far(horizontal plane only) to nearest FPP
	BOOL			m_bFighterIsOnTrack ;
	float			m_fSecsFighterOffTrack ;

	float			m_fOrientationX, m_fOrientationY ;
	float			m_fXComp, m_fZComp ;
	float			m_fXCompNeg, m_fZCompNeg ;
	float			m_fVelocityX, m_fVelocityY, m_fVelocityZ, m_fDirection ;

	float			m_fRollAngle ;
	float			m_fRollDirection ;
	float			m_fCurRollAngle ;
	float			m_fBaseRollAngle ;
	float			m_fTurboRollAngle ;
	BOOL			m_bRolling ;
	float			m_fRollingAngle ;
	float			m_f360RollSpeed ;
	D3DMATRIX		m_mat360RollMatrix ;


    D3DLIGHT7		m_lytHeadLight ;
	D3DVECTOR		m_vHeadLight ;
    D3DLIGHT7		m_lytTailLight ;
	D3DVECTOR		m_vTailLight ;

	BOOL			m_bMaintainInternalCamera ;
	BOOL			m_bMaintainCamera ;
	BOOL			m_bMaintainHUD ;

	float			m_fPitchAngle ;
	float			m_fRequiredPitchAngle ;
	float			m_d, m_h ;

	unsigned long	m_ulLapStartTimeMS ;
	float			m_fLapTimeS ;
	float			m_fPrevLapTimesS[1024] ;
	float			m_fBestLapTimeS ;
	int				m_nCurLap ;
	BOOL			m_bPassedCheckpoint ;
	int				m_ndxCurSeg ;

	float			m_ty ;
	float			m_fTargetHeightDelta ;

	CFighter () ;
	~CFighter () ;

	CFighter::ReleaseFighter () ;
	
	HRESULT	CFighter::InitFromASEFile (char *szFile) ;
	HRESULT	CFighter::InitFromXFile	(char *szFile, float r, float g, float b, float a) ;
	void CFighter::InitMissiles() ;
	void CFighter::FireMissile() ;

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
								CFighter **pCD_ftrs,
								BOOL *pbCDftr,
								BOOL *pbMissileCDftr,
								BOOL bMaintainTimer,
								BOOL *bShowPainOverlay
							) ;
	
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
						 ) ;

	void CFighter::StartRoll(void) ;
	void CFighter::Roll(float fDirectionInTime, D3DVECTOR *pvEyePt, D3DVECTOR *pvLookAtPt, D3DVECTOR *pvUp, float fps, LPDIRECT3DDEVICE7 pDev) ;
	void CFighter::Friction(float fps) ;
	void CFighter::Gravity(float fps) ;
	void CFighter::ScaleFighter(float s) ;
	void CFighter::Accelerate(float fps) ;
	void CFighter::Decelerate(float fps) ;
	float CFighter::Move(float x, float y, float z, D3DVECTOR *pvEyePt, D3DVECTOR *pvLookAtPt, float fps, float fDirectionInTime, CTrack *t, BOOL bMoveShipVerts, BOOL bMoveAABB, BOOL bMoveCamera, BOOL bMaintainTimer) ;
	void CFighter::Steer(float fSide, BOOL bSteer, D3DVECTOR *pvEyePt, D3DVECTOR *pvLookAtPt, D3DVECTOR *pvUp, float fps, float fDirectionInTime, LPDIRECT3DDEVICE7 pDev) ;

	void CFighter::MoveTo(D3DVECTOR *vEyePt, D3DVECTOR *vLookAtPt, D3DVECTOR *vNewCenter) ;
	void CFighter::SetOrientationY(D3DVECTOR *vEyePt, D3DVECTOR *vLookAtPt, float fNewOrientationY) ;
	void CFighter::SetRollAngle(D3DVECTOR *vEyePt, D3DVECTOR *vLookAtPt, float fNewRollAngle) ;

	void CFighter::SetCameraAbove(CTrack *t, D3DVECTOR *vEyePt, D3DVECTOR *vLookAtPt, float h, LPDIRECT3DDEVICE7 pDev) ;
	void CFighter::SetCameraBehind(CTrack *t, D3DVECTOR *pvEyePt, D3DVECTOR *pvLookAtPt, float h, LPDIRECT3DDEVICE7 pDev) ;
	void CFighter::SetCameraInternal(CTrack *t, D3DVECTOR *pvEyePt, D3DVECTOR *pvLookAtPt, LPDIRECT3DDEVICE7 pDev) ;
	void CFighter::SetCameraBirdsEye(CTrack *t, D3DVECTOR *pvEyePt, D3DVECTOR *pvLookAtPt, float h, LPDIRECT3DDEVICE7 pDev) ;
	
	BOOL CFighter::DetectTrackCollision(CTrack *t, BOOL bTestAABB) ;
	BOOL CFighter::DetectFighterCollision(CFighter *f, BOOL bTestAABB) ;
	BOOL CFighter::DetectMissileFighterCollision(CMissile *m, CFighter *f, BOOL bTestAABB) ;
	void CFighter::HandleTrackCollision(void) ;
	void CFighter::HandleFighterCollision(CFighter *f) ;
	void CFighter::HandleTrackObjectCollision(CTrackObject *to) ;

	void CFighter::HUD_DrawSpeedGraph(LPDIRECT3DDEVICE7 pDev) ;
	void CFighter::HUD_DrawShieldGraph(LPDIRECT3DDEVICE7 pDev) ;
	void CFighter::HUD_DrawWeaponsGraph(LPDIRECT3DDEVICE7 pDev) ;
	void CFighter::HUD_DrawLCDSpeed(LPDIRECT3DDEVICE7 pDev, LPDIRECTDRAWSURFACE7 *pTex) ;
	void CFighter::HUD_DrawLCDLapTime(LPDIRECT3DDEVICE7 pDev, LPDIRECTDRAWSURFACE7 *pTex, int nMaxLaps, float best) ;
	void CFighter::HUD_DrawLCDPos(LPDIRECT3DDEVICE7 pDev, LPDIRECTDRAWSURFACE7 *pTex, int nMaxPos) ;
	void CFighter::HUD_DrawCrosshair(LPDIRECT3DDEVICE7 pDev, LPDIRECTDRAWSURFACE7 *pTex) ;


	float CFighter::AUTOPILOT_ForwardFPPIsOnLeftOrRight(CTrack *t) ;
	void CFighter::Explode() ;



	D3DMATERIAL7	mtrFighter ;
} ;

BOOL MoveFileObjectDataCB( CD3DFileObject* pObject,
						   D3DMATRIX* pmat,
						   VOID* pContext ) ;

#endif // __Fighter__ 