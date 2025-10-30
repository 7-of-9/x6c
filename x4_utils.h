/*
 *
 * x5
 * x4_utils.h
 *
 * Utility functions.
 *
 */

#define DEBUG_OUTPUT

//#define DEBUG_SMALLTRACKSEGS
//#define DEBUG_EXCLUDE_VBS

//#define DEBUG_EXCLUDE_X6_FRAMEMOVE							
//#define DEBUG_EXCLUDE_FIGHTER_FRAMEMOVE						

//#define DEBUG_EXCLUDE_FIGHTER_FRAMEMOVE_PREPARE2MOVE			
//#define DEBUG_EXCLUDE_FIGHTER_FRAMEMOVE_MOVE1					
//#define DEBUG_EXCLUDE_FIGHTER_FRAMEMOVE_MOVE_TRANSLATIONS1		
//#define DEBUG_EXCLUDE_FIGHTER_FRAMEMOVE_MOVE_TRANSLATIONS2		
//#define DEBUG_EXCLUDE_FIGHTER_FRAMEMOVE_AFTERMOVE				


	extern BOOL g_bDebugMsgs ;
	void Msg(char *sz) ;
	
	void Render2DColQuad(LPDIRECT3DDEVICE7 pDev, float Left, float Top, float Width, float Height, float mag, float r, float g, float b, float a, float fRot) ;
	void Render2DTexQuad(LPDIRECT3DDEVICE7 pDev, LPDIRECTDRAWSURFACE7 *pTex, unsigned ndxTex, float Left, float Right, float Width, float Height, float mag, float r, float g, float b, float a, float m_fStencilFadeRotDegPerSec)	;
	void Render2DTexQuadLit(LPDIRECT3DDEVICE7 pDev, LPDIRECTDRAWSURFACE7 *pTex, unsigned ndxTex, float Left, float Top, float Width, float Height, float mag, float r, float g, float b, float a, float fRot) ;

	void Render3DBBTexQuad(LPDIRECT3DDEVICE7 pDev, LPDIRECTDRAWSURFACE7 *pTex, unsigned ndxTex, D3DVECTOR *TopLeft, D3DVECTOR *TopRight, D3DVECTOR *BotLeft, D3DVECTOR *BotRight, float r, float g, float b, float a, D3DMATRIX *pmView) ;

	float	rnd (void) ;

	void	VertexToA (D3DVERTEX *v, char *s) ;

	void  MultVectorArb   (D3DVECTOR *v, D3DMATRIX *m) ;
	void  RotateVectorX   (D3DVECTOR *v, float n, D3DVECTOR *o) ;
	void  RotateVectorY   (D3DVECTOR *v, float n, D3DVECTOR *o) ;
	void  RotateVectorZ   (D3DVECTOR *v, float n, D3DVECTOR *o) ;
	void  RotateVectorArb (D3DVECTOR *v, float n, D3DVECTOR *o, D3DVECTOR *plane) ;
	void  TranslateVector (D3DVECTOR *v, float x, float y, float z) ;

	void	GetXAndZComponentsFromYRotation (float cam_y_rot, float *XComponent, float *ZComponent) ;

	void	MGM_SetAlphaColor (LPDIRECTDRAWSURFACE7 TheSurface,BYTE bRed , BYTE bGreen, BYTE bBlue,BYTE bAlpha) ;

	DWORD	MGM_RGBConvert (BYTE red,BYTE green,BYTE blue,LPDIRECTDRAWSURFACE7 surface) ;
