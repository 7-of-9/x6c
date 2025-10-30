/*
 *
 * x7
 * x7_utils.h
 *
 * Utility functions.
 *
 */

#ifdef UTILS
#else

#include <windows.h>
#include <D3DX8.h>
#include ".\D3DFrame\Include\D3DApp.h"
#include ".\D3DFrame\Include\D3DFont.h"
#include ".\D3DFrame\Include\D3DUtil.h"
#include ".\D3DFrame\Include\DXUtil.h"

#include "x7_primitives.h"

	extern BOOL g_bDebugMsgs ;
	void Msg(char *sz) ;
	
	/*void Render2DColQuad(LPDIRECT3DDEVICE8 pDev, float Left, float Top, float Width, float Height, float mag, float r, float g, float b, float a, float fRot) ;*/
	void Render2DTexQuad(LPDIRECT3DDEVICE8 pDev, LPDIRECT3DSURFACE8 *pTex, unsigned ndxTex, float Left, float Right, float Width, float Height, float mag, float r, float g, float b, float a, float m_fStencilFadeRotDegPerSec)	;
	/*void Render2DTexQuadLit(LPDIRECT3DDEVICE8 pDev, LPDIRECT3DSURFACE8 *pTex, unsigned ndxTex, float Left, float Top, float Width, float Height, float mag, float r, float g, float b, float a, float fRot) ;*/
	/*void Render3DBBTexQuad(LPDIRECT3DDEVICE8 pDev, LPDIRECT3DSURFACE8 *pTex, unsigned ndxTex, D3DVECTOR *TopLeft, D3DVECTOR *TopRight, D3DVECTOR *BotLeft, D3DVECTOR *BotRight, float r, float g, float b, float a, D3DMATRIX *pmView) ;*/

	float	rnd (void) ;

	/*void	VertexToA (LPUNLITVERTEX v, char *s) ;*/

	void  MultVectorArb   (LPD3DXVECTOR3 v, D3DMATRIX *m) ;
	void  RotateVectorX   (LPD3DXVECTOR3 v, float n, LPD3DXVECTOR3 o) ;
	void  RotateVectorY   (LPD3DXVECTOR3 v, float n, LPD3DXVECTOR3 o) ;
	void  RotateVectorZ   (LPD3DXVECTOR3 v, float n, LPD3DXVECTOR3 o) ;
	void  RotateVectorArb (LPD3DXVECTOR3 v, float n, LPD3DXVECTOR3 o, LPD3DXVECTOR3 plane) ;
	void  TranslateVector (LPD3DXVECTOR3 v, float x, float y, float z) ;

	/*void	GetXAndZComponentsFromYRotation (float cam_y_rot, float *XComponent, float *ZComponent) ;

	void	MGM_SetAlphaColor (LPDIRECT3DSURFACE8 TheSurface,BYTE bRed , BYTE bGreen, BYTE bBlue,BYTE bAlpha) ;

	DWORD	MGM_RGBConvert (BYTE red,BYTE green,BYTE blue, LPDIRECT3DSURFACE8 surface) ;*/
#endif