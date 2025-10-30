#ifndef __X6__
#define __X6__

#define STRICT
#define D3D_OVERLOADS

#include <math.h>
#include <time.h>
#include <stdio.h>
#include <windows.h>
#include <mmsystem.h>
#include <vfw.h>

#include <dplobby.h>
#include <dplay.h>
#include <dsound.h>

#include ".\D3DFrame\D3DTextr.h"
#include ".\D3DFrame\D3DApp.h"
#include ".\D3DFrame\D3DUtil.h"
#include ".\D3DFrame\D3DMath.h"

#include "ddutil.h"
#include "d3dtypes.h"
#include "resource.h"

#include "CTrack.h"
#include "CFighter.h"
#include "CSkyDome.h"
#include "CGround.h"
#include "CThread.h"
#include "CGDIFonts.h"
#include "CRegistry.h"
#include "CTextures.h"

#include "wavread.h"
#include "playsound.h"

#include "CollisionDetectorA.h"

#include "x4_utils.h"


#define TARGET_FPS		60
#define MIN_FPS			1
#define MAX_FPS			1000

int		NO_LAPS		   = 999 ;

int     ONEP_GAME	   = 0 ;

#define N_MAX_USER_SHIPS 8
int		N_USER_SHIPS   = 1 ;

#define N_MAX_COMP_SHIPS 8
int		N_COMP_SHIPS   = 0 ;			// set from cmd line


GUID 	g_x6AppGUID = { 0xc6334fc0, 0x3b80, 0x4fed, { 0x89, 0xf1, 0xa4, 0xde, 0xfe, 0xb6, 0xdb, 0x20 } };


//
// Direct3D Framework-based main application class.
//
	class CAwesomeApp : public CD3DApplication
	{

	//
	// Functions
	//

		//
		// TODO:
		// move these to CGame and CGameSelector classes
		//
HRESULT Game_DoRender(void) ;
HRESULT Game_DoFramemove(void) ;

HRESULT UI_DoRender(void) ;
HRESULT UI_DoFramemove(void) ;

	//
	// Application objects.
	//
		CRegistry *m_pRegistry ;
		CGDIFonts *m_pText ;
		CTextures *m_pTextures ;

	//
	// H/W caps.
	//
        BOOL m_bHWSupportsMipmaps ;


	//
	// Game objects:
	// 
		CSkyDome  m_SkyDome ;
		CTrack    m_Track ;
		//CFighter  m_Fighters[N_MAX_USER_SHIPS + N_MAX_COMP_SHIPS] ;

		
		CFighter *m_Fighters ;
		CGround	  m_Ground ;

		CFighter *pftrCameraOn ;		// * to the fighter the camera is tracking.

		DWORD m_dwAmbientLightLevel ;
		DWORD m_SB, m_DB ;

	//
	// AVI Textures:
	//
		LPDIRECTDRAWSURFACE7 m_pVidTex [16] ;	// AVI texture surface
		
	//
	// Cmd-line options:
	//
		BOOL	  m_bCLO_ShowFPS ;
		BOOL	  m_bCLO_TestTrack ;
		BOOL	  m_bCLO_Sound ;
		BOOL	  m_bCLO_FSAA ;
		BOOL	  m_bCLO_TrivTrackReject ;
		BOOL	  m_bCLO_RandomTrack ;
		BOOL	  m_bCLO_Debug ;

	//
	// Input:
	//
		BOOL      m_fLMouseCapture ;
		BOOL      m_fRMouseCapture ;

		BOOL	  m_fArrowDownCapture ;
		BOOL	  m_fArrowUpCapture ;
		BOOL	  m_fArrowLeftCapture ;
		BOOL	  m_fArrowRightCapture ;
		BOOL	  m_fCtrlCapture ;
		BOOL	  m_fShiftCapture ;
		BOOL	  m_fSpaceCapture ;
		BOOL	  m_fDelCapture ;
		BOOL	  m_fInsCapture ;
		BOOL	  m_fEnterCapture ;

		POINT     m_ptCursor1, m_ptCursor2 ;
		
	//
	// Output:
	//
		D3DDEVICEDESC7	m_ddDeviceDesc ;
		DDDEVICEIDENTIFIER2   deviceInfo ;

		D3DZBUFFERTYPE	m_dwDepthBufferType ;
		D3DVECTOR		m_vEyePt, m_vLookAtPt, m_vUpVec ;
		BOOL			m_bWire,
						m_bFly,
						m_bShowCDNet,
						m_bShowBoundingFPPs,
						m_bShowBSs,
						m_bShowAABBs,
						m_bTrackTrivialRejection,
						m_bTrackPlayer ;
		BOOL			m_bStatsModel,
						m_bStatsSkyDome,
						m_bStatsGround,
						m_bStatsTrack,
						m_bStatsDevice ;

		unsigned		m_nCurFlightPathPoint ;

		BOOL				  m_bFSAA ;
		BOOL				  m_bHasFocus ;
		HMENU				  m_hMenu ;

		float				  m_fMinimalFPS ;
		float				  m_fMaximalFPS ;


	//
	// Game initialisation route:
	//
		int					  nInitStage ;
		enum INITSTAGES
		{
			INITSTAGE_FIRST = 1,
			INITSTAGE_DO_LOADTRACK,
			INITSTAGE_DO_OBJS,
			INITSTAGE_LOADED
		} ;
		char				  m_szInit[256] ;
		BOOL				  m_bUI_InProgress ;
		BOOL				  m_bGameInProgress ;
		BOOL				  m_bCountownInProgress ;
		BOOL				  m_bReceived2PCountdownStart ;
		float				  m_fCountdownSecs ;
		float				  m_fSecsSinceAppStart ;
		BOOL				  m_bDone1, m_bDone2, m_bDone3, m_bDone4 ;
		float				  m_fTotalSecsPlayTime ;
		
	//
	// Full-screen stencils
	//
		float				  m_fStencilFadeMaxSecs ;
		float				  m_fStencilFadeCurSecs ;
		float				  m_fStencilFadeRotDegPerSec ;
		int					  m_ndxStencilFadeTex ;
		BOOL				  m_bStencilFadeExpand ;
		float				  m_fStencilFadeR ;
		float				  m_fStencilFadeG ;
		float				  m_fStencilFadeB ;
		float				  m_fStencilFadeA ;
		float				  m_fStencilFadeInitMag ;
		float				  m_fStencilFadeMaxMag ;
		float				  m_fSecsSinceLastGo ;
		float				  m_fSecsSinceLastDanger ;

		BOOL				  m_bDoneFirstRender ;
		BOOL				  m_bDeviceObjectsReady ;
		BOOL				  m_bDoneFinalCleanup ;
		

	protected:


		float				 fPeakFrameRate ;
		float				 fMinFrameRate ;
		unsigned long		 nPPF ;
		unsigned long		 nRenderedPolysTrack ;
		unsigned long		 nRenderedPolysModel ;
		unsigned long		 nRenderedPolysSkyDome ;
		unsigned long		 nRenderedPolysGround  ;
		unsigned long		 nRenderedTrackSegs ;
		unsigned long		 nRenderedPolysTrackObjects ;
		unsigned long		 nRenderedTrackObjects ;

		BOOL				 m_bCustomCameraPos ;
		unsigned long		 nCameraMode ;
		CAwesomeApp::SetCamera() ;

		HRESULT OneTimeSceneInit();
		HRESULT InitDeviceObjects();
		HRESULT DeleteDeviceObjects();
		HRESULT FinalCleanup();

		HRESULT				 FrameMove (FLOAT fTimeKey) ;
		HRESULT				 Render() ;
		void				 RenderStats() ;
		
		HRESULT				 InitGameObjects() ;
		
		void				 ComputeRelativePositions(void) ;

		void				 DoHelp(void) ;
	//
	// AVI tex support.
	//
		PAVISTREAM    m_paviStream;    // The AVI stream
		PGETFRAME     m_pgfFrame;      // Where in the stream to get the next frame
		AVISTREAMINFO m_psiStreamInfo; // Info about the AVI stream
		HRESULT				 AVI_OneTimeSceneInit() ;
		HRESULT				 AVI_FrameMove() ;
		HRESULT				 AVI_InitDeviceObjects() ;
		HRESULT				 AVI_DeleteDeviceObjects() ;
		HRESULT				 AVI_FinalCleanup() ;
		HRESULT				 AVI_UpdateTexture() ;

	public:
		CAwesomeApp();

		LRESULT MsgProc( HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam );

		
		
		typedef struct
		{
			int				nMsgType ;

			unsigned long	nMsgID ;
			BOOL			bExploding ;
			D3DVECTOR		vCenter ;
			float			fOrientationY ;
			float			fRollAngle ;
			int				ndxFPP2 ;
			int				nCurLap ;

			D3DVECTOR		vNewVelocity ;

		} GAMEPACK ;		
			
		#define APPUSERMSG_READYNOTIFY			 0
		#define APPUSERMSG_UPDATEPOS			 1
		#define APPUSERMSG_YOUAREHIT			 2
		#define APPUSERMSG_YOUMUSTSTARTCOUNTDOWN 3
		#define APPUSERMSG_YOUAREHITBYMISSILE	 4

		
		HRESULT				DPlayInit() ;
		HRESULT				DPlayJoin() ;
		HRESULT				AddUserShip(int ndx, int nStartPos) ;
		HRESULT				AddComputerShip(int ndx, int nStartPos) ;
		
		LPDIRECTPLAY4		m_pDP ;
		DPCAPS				m_DPCaps ;
		int					m_nDPCons ;
		char			    m_szDPCons[128][128] ;
		LPVOID				m_pDPCons[128] ;
		DPSESSIONDESC2		m_DPSD ;
		
		DPID				m_DPID ;						// local DPID
		DPID				m_DPIDs[N_MAX_USER_SHIPS] ;		// also at ndx 0 in here.

		HANDLE				m_hDPMsgEvent ;
		int					m_nDPSessions ;
		GUID				m_guidInstance ;
		int					m_nPlayersMsgs ;
		DPCAPS				m_DPPlayerCaps ;
		int					m_nRemoteShipEnumCounter ;
		int					m_nPlayersEnumd ;
		BOOL				m_bAllPlayersReady ;
		unsigned long		m_nMsgID ;
		unsigned long		m_nInMsgID ;



		float				m_fAllTimeLocalBestLapTimeS ;

};

BOOL FAR PASCAL EnumConnectionsCallback( LPCGUID   pguidSP, 
										 VOID*     pConnection, 
										 DWORD     dwConnectionSize, 
										 LPCDPNAME pName, 
										 DWORD     dwFlags, 
										 VOID*     pvContext ) ;

BOOL FAR PASCAL EnumSessionsCallback( LPCDPSESSIONDESC2, 
									  DWORD*,
									  DWORD,
									  VOID*
									);

BOOL FAR PASCAL EnumPlayersCallback (
									  DPID dpId,
									  DWORD dwPlayerType,
									  LPCDPNAME lpName,
									  DWORD dwFlags,
									  LPVOID lpContext
									);



#endif __X6__