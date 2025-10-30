/*
 *
 * x6
 * x4_utils.cpp
 *
 * Utility functions.
 *
 */

#include ".\D3DFrame\D3DApp.h"
#include ".\D3DFrame\D3DUtil.h"
#include ".\D3DFrame\D3DMath.h"

#include "x4_primitives.h"
#include "x4_utils.h"

	BOOL g_bDebugMsgs ;

void Msg(char *sz)
{
	if (g_bDebugMsgs)
		MessageBox(NULL, sz, "XLR8A", MB_ICONINFORMATION | MB_OK) ;
}

void Render3DBBTexQuad(LPDIRECT3DDEVICE7 pDev, LPDIRECTDRAWSURFACE7 *pTex, unsigned ndxTex, D3DVECTOR *TopLeft, D3DVECTOR *TopRight, D3DVECTOR *BotLeft, D3DVECTOR *BotRight, float r, float g, float b, float a, D3DMATRIX *pmView)
{
	pDev->SetRenderState (D3DRENDERSTATE_CULLMODE, D3DCULL_NONE) ;
	pDev->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE) ;
	pDev->SetRenderState(D3DRENDERSTATE_LIGHTING, FALSE);
	pDev->SetTextureStageState(0, D3DTSS_ADDRESS, D3DTADDRESS_CLAMP ) ;
	pDev->SetTexture(0, pTex[ndxTex]) ;

	D3DCOLOR  c = D3DRGBA(r,g,b,a) ;
	D3DLVERTEX v[3] ;
	D3DVECTOR vect ;

	vect = D3DVECTOR(TopLeft->x, TopLeft->y, TopLeft->z) ;
	//RotateVectorZ(&vect, fRot, &(D3DVECTOR(midx, midy, 0))) ;
	v[0] = D3DLVERTEX(vect, c, c, 0.0f, 0.0f) ;

	vect = D3DVECTOR(TopRight->x, TopRight->y, TopLeft->z) ;
	//RotateVectorZ(&vect, fRot, &(D3DVECTOR(midx, midy, 0))) ;
	v[1] = D3DLVERTEX(vect, c, c, 1.0f, 0.0f) ;

	vect = D3DVECTOR(BotRight->x, BotRight->y, TopLeft->z) ;
	//RotateVectorZ(&vect, fRot, &(D3DVECTOR(midx, midy, 0))) ;
	v[2] = D3DLVERTEX(vect, c, c, 1.0f, 1.0f) ;

	pDev->DrawPrimitive (D3DPT_TRIANGLELIST, D3DFVF_LVERTEX, v, 3, 0) ;


	vect = D3DVECTOR(TopLeft->x, TopLeft->y, TopLeft->z) ;
	//RotateVectorZ(&vect, fRot, &(D3DVECTOR(midx, midy, 0))) ;
	v[0] = D3DLVERTEX(vect, c, c, 0.0f, 0.0f) ;

	vect = D3DVECTOR(BotLeft->x, BotLeft->y, TopLeft->z) ;
	//RotateVectorZ(&vect, fRot, &(D3DVECTOR(midx, midy, 0))) ;
	v[1] = D3DLVERTEX(vect, c, c, 0.0f, 1.0f) ;

	vect = D3DVECTOR(BotRight->x, BotRight->y, TopLeft->z) ;
	//RotateVectorZ(&vect, fRot, &(D3DVECTOR(midx, midy, 0))) ;
	v[2] = D3DLVERTEX(vect, c, c, 1.0f, 1.0f) ;

	pDev->DrawPrimitive (D3DPT_TRIANGLELIST, D3DFVF_LVERTEX, v, 3, 0) ;

	pDev->SetRenderState(D3DRENDERSTATE_LIGHTING, TRUE);
	pDev->SetTextureStageState(0, D3DTSS_ADDRESS, D3DTADDRESS_WRAP ) ;
	pDev->SetRenderState(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE) ;
}

void Render2DTexQuad(LPDIRECT3DDEVICE7 pDev, LPDIRECTDRAWSURFACE7 *pTex, unsigned ndxTex, float Left, float Top, float Width, float Height, float mag, float r, float g, float b, float a, float fRot)
{
	D3DVIEWPORT7 d3dvpViewport ;
	pDev->GetViewport (&d3dvpViewport) ;

	pDev->SetRenderState(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE) ;
	pDev->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE); 
	pDev->SetRenderState(D3DRENDERSTATE_LIGHTING, FALSE) ;

	pDev->SetTexture(0, pTex[ndxTex]) ;

	D3DCOLOR c = D3DRGBA(r,g,b,a) ;
	D3DTLVERTEX v[3] ;
	float x1 = Left * d3dvpViewport.dwWidth ;
	float x2 = x1 + d3dvpViewport.dwWidth * Width ;
	float y1 = Top * d3dvpViewport.dwHeight ;
	float y2 = y1 + d3dvpViewport.dwHeight * Height ;
	float midx = (float)(d3dvpViewport.dwWidth / 2) ;
	float midy = (float)(d3dvpViewport.dwHeight / 2) ;

	pDev->SetTextureStageState(0, D3DTSS_ADDRESS, D3DTADDRESS_CLAMP ) ;

	D3DVECTOR vect ;

	vect = D3DVECTOR(x1, y1, 0) ;
	RotateVectorZ(&vect, fRot, &(D3DVECTOR(midx, midy, 0))) ;
	v[0] = D3DTLVERTEX(vect, 1, c, c, 0.0f + mag/2, 0.0f + mag/2) ;

	vect = D3DVECTOR(x2, y1, 0) ;
	RotateVectorZ(&vect, fRot, &(D3DVECTOR(midx, midy, 0))) ;
	v[1] = D3DTLVERTEX(vect, 1, c, c, 1.0f - mag/2, 0.0f + mag/2) ;

	vect = D3DVECTOR(x2, y2, 0) ;
	RotateVectorZ(&vect, fRot, &(D3DVECTOR(midx, midy, 0))) ;
	v[2] = D3DTLVERTEX(vect, 1, c, c, 1.0f - mag/2, 1.0f - mag/2) ;

	pDev->DrawPrimitive (D3DPT_TRIANGLELIST, D3DFVF_TLVERTEX, v, 3, 0) ;


	vect = D3DVECTOR(x1, y1, 0) ;
	RotateVectorZ(&vect, fRot, &(D3DVECTOR(midx, midy, 0))) ;
	v[0] = D3DTLVERTEX(vect, 1, c, c, 0.0f + mag/2, 0.0f + mag/2) ;

	vect = D3DVECTOR(x2, y2, 0) ;
	RotateVectorZ(&vect, fRot, &(D3DVECTOR(midx, midy, 0))) ;
	v[1] = D3DTLVERTEX(vect, 1, c, c, 1.0f - mag/2, 1.0f - mag/2) ;

	vect = D3DVECTOR(x1, y2, 0) ;
	RotateVectorZ(&vect, fRot, &(D3DVECTOR(midx, midy, 0))) ;
	v[2] = D3DTLVERTEX(vect, 1, c, c, 0.0f + mag/2, 1.0f - mag/2) ;

	pDev->DrawPrimitive (D3DPT_TRIANGLELIST, D3DFVF_TLVERTEX, v, 3, 0) ;

	pDev->SetTextureStageState(0, D3DTSS_ADDRESS, D3DTADDRESS_WRAP ) ;
	pDev->SetRenderState(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE) ;
	pDev->SetRenderState(D3DRENDERSTATE_LIGHTING, TRUE) ;
}

void Render2DTexQuadLit(LPDIRECT3DDEVICE7 pDev, LPDIRECTDRAWSURFACE7 *pTex, unsigned ndxTex, float Left, float Top, float Width, float Height, float mag, float r, float g, float b, float a, float fRot)
{
	D3DVIEWPORT7 d3dvpViewport ;
	pDev->GetViewport (&d3dvpViewport) ;

	pDev->SetRenderState(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE) ;
	pDev->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE); 
	pDev->SetRenderState(D3DRENDERSTATE_LIGHTING, TRUE) ;

	pDev->SetTexture(0, pTex[ndxTex]) ;

	D3DCOLOR c = D3DRGBA(r,g,b,a) ;
	D3DTLVERTEX v[3] ;
	float x1 = Left * d3dvpViewport.dwWidth ;
	float x2 = x1 + d3dvpViewport.dwWidth * Width ;
	float y1 = Top * d3dvpViewport.dwHeight ;
	float y2 = y1 + d3dvpViewport.dwHeight * Height ;
	float midx = (float)(d3dvpViewport.dwWidth / 2) ;
	float midy = (float)(d3dvpViewport.dwHeight / 2) ;

	pDev->SetTextureStageState(0, D3DTSS_ADDRESS, D3DTADDRESS_CLAMP ) ;

	D3DVECTOR vect ;

	vect = D3DVECTOR(x1, y1, 0) ;
	RotateVectorZ(&vect, fRot, &(D3DVECTOR(midx, midy, 0))) ;
	v[0] = D3DTLVERTEX(vect, 1, c, c, 0.0f + mag/2, 0.0f + mag/2) ;

	vect = D3DVECTOR(x2, y1, 0) ;
	RotateVectorZ(&vect, fRot, &(D3DVECTOR(midx, midy, 0))) ;
	v[1] = D3DTLVERTEX(vect, 1, c, c, 1.0f - mag/2, 0.0f + mag/2) ;

	vect = D3DVECTOR(x2, y2, 0) ;
	RotateVectorZ(&vect, fRot, &(D3DVECTOR(midx, midy, 0))) ;
	v[2] = D3DTLVERTEX(vect, 1, c, c, 1.0f - mag/2, 1.0f - mag/2) ;

	pDev->DrawPrimitive (D3DPT_TRIANGLELIST, D3DFVF_TLVERTEX, v, 3, 0) ;


	vect = D3DVECTOR(x1, y1, 0) ;
	RotateVectorZ(&vect, fRot, &(D3DVECTOR(midx, midy, 0))) ;
	v[0] = D3DTLVERTEX(vect, 1, c, c, 0.0f + mag/2, 0.0f + mag/2) ;

	vect = D3DVECTOR(x2, y2, 0) ;
	RotateVectorZ(&vect, fRot, &(D3DVECTOR(midx, midy, 0))) ;
	v[1] = D3DTLVERTEX(vect, 1, c, c, 1.0f - mag/2, 1.0f - mag/2) ;

	vect = D3DVECTOR(x1, y2, 0) ;
	RotateVectorZ(&vect, fRot, &(D3DVECTOR(midx, midy, 0))) ;
	v[2] = D3DTLVERTEX(vect, 1, c, c, 0.0f + mag/2, 1.0f - mag/2) ;

	pDev->DrawPrimitive (D3DPT_TRIANGLELIST, D3DFVF_TLVERTEX, v, 3, 0) ;

	pDev->SetTextureStageState(0, D3DTSS_ADDRESS, D3DTADDRESS_WRAP ) ;
	pDev->SetRenderState(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE) ;
	pDev->SetRenderState(D3DRENDERSTATE_LIGHTING, FALSE) ;
}


void Render2DColQuad(LPDIRECT3DDEVICE7 pDev, float Left, float Top, float Width, float Height, float mag, float r, float g, float b, float a, float fRot)
{
	D3DVIEWPORT7 d3dvpViewport ;
	pDev->GetViewport (&d3dvpViewport) ;

	pDev->SetRenderState(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE) ;
	pDev->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE); 
	pDev->SetRenderState(D3DRENDERSTATE_LIGHTING, FALSE) ;

	pDev->SetTexture(0, NULL) ;

	D3DCOLOR c = D3DRGBA(r,g,b,a) ;
	D3DTLVERTEX v[3] ;
	float x1 = Left * d3dvpViewport.dwWidth ;
	float x2 = x1 + d3dvpViewport.dwWidth * Width ;
	float y1 = Top * d3dvpViewport.dwHeight ;
	float y2 = y1 + d3dvpViewport.dwHeight * Height ;
	float midx = (float)(d3dvpViewport.dwWidth / 2) ;
	float midy = (float)(d3dvpViewport.dwHeight / 2) ;

	pDev->SetTextureStageState(0, D3DTSS_ADDRESS, D3DTADDRESS_CLAMP ) ;

	D3DVECTOR vect ;

	vect = D3DVECTOR(x1, y1, 0) ;
	RotateVectorZ(&vect, fRot, &(D3DVECTOR(midx, midy, 0))) ;
	v[0] = D3DTLVERTEX(vect, 1, c, c, 0.0f + mag/2, 0.0f + mag/2) ;

	vect = D3DVECTOR(x2, y1, 0) ;
	RotateVectorZ(&vect, fRot, &(D3DVECTOR(midx, midy, 0))) ;
	v[1] = D3DTLVERTEX(vect, 1, c, c, 1.0f - mag/2, 0.0f + mag/2) ;

	vect = D3DVECTOR(x2, y2, 0) ;
	RotateVectorZ(&vect, fRot, &(D3DVECTOR(midx, midy, 0))) ;
	v[2] = D3DTLVERTEX(vect, 1, c, c, 1.0f - mag/2, 1.0f - mag/2) ;

	pDev->DrawPrimitive (D3DPT_TRIANGLELIST, D3DFVF_TLVERTEX, v, 3, 0) ;


	vect = D3DVECTOR(x1, y1, 0) ;
	RotateVectorZ(&vect, fRot, &(D3DVECTOR(midx, midy, 0))) ;
	v[0] = D3DTLVERTEX(vect, 1, c, c, 0.0f + mag/2, 0.0f + mag/2) ;

	vect = D3DVECTOR(x2, y2, 0) ;
	RotateVectorZ(&vect, fRot, &(D3DVECTOR(midx, midy, 0))) ;
	v[1] = D3DTLVERTEX(vect, 1, c, c, 1.0f - mag/2, 1.0f - mag/2) ;

	vect = D3DVECTOR(x1, y2, 0) ;
	RotateVectorZ(&vect, fRot, &(D3DVECTOR(midx, midy, 0))) ;
	v[2] = D3DTLVERTEX(vect, 1, c, c, 0.0f + mag/2, 1.0f - mag/2) ;

	pDev->DrawPrimitive (D3DPT_TRIANGLELIST, D3DFVF_TLVERTEX, v, 3, 0) ;

	pDev->SetTextureStageState(0, D3DTSS_ADDRESS, D3DTADDRESS_WRAP ) ;
	pDev->SetRenderState(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE) ;
	pDev->SetRenderState(D3DRENDERSTATE_LIGHTING, TRUE) ;
}


 
/*
 *
 * Returns a random float 0 to 1.
 *
 */
	float rnd(void)
	{
		return (float)rand() / (float)RAND_MAX ;
	}

/*
 *
 * Sets up a single-line ASCII representation of a D3DVERTEX.
 *
 */
	void VertexToA(D3DVERTEX *v, char *s)
	{
		memcpy (s, v, sizeof(D3DVERTEX));
		for (int i=0;i<sizeof(D3DVERTEX)-1;i++)
			if(!s[i]) s[i]='x'; else if(s[i]=='\n')s[i]='n';
		s[sizeof(D3DVERTEX)] = '\x0';
	}

/*
 *
 * Multiplies the given vector by the given arbitrary matrix.
 *
 */
	void MultVectorArb(D3DVECTOR *v, D3DMATRIX *m)
	{
		D3DMath_VectorMatrixMultiply (*v, *v, *m) ;
	}
	
/*
 *
 * Translates the given point, by the given amount, in the x, y and z-planes.
 *
 */
	void TranslateVector (D3DVECTOR *v, float x, float y, float z)
	{
		D3DVECTOR		 v0 ;
		D3DMATRIX m0 ;

		//if (px != x || py != y || pz != z)
		{
			D3DUtil_SetTranslateMatrix (m0, x, y, z) ;
		}

		D3DMath_VectorMatrixMultiply (v0, *v, m0) ;
		v->x = v0.x ;
		v->y = v0.y ;
		v->z = v0.z ;
	}

/* 
 *
 * Rotates the given point through n degrees, on the x-plane, about point o.
 *
 */
	void RotateVectorX (D3DVECTOR *v, float n, D3DVECTOR *o)
	{
		D3DVECTOR v0 ;
		D3DMATRIX m, m0, m1, m2 ;

		//if (n != pn || po.x != o->x || po.y != o->y || po.z != o->z)
		{
			D3DUtil_SetTranslateMatrix  (m0, -o->x, -o->y, -o->z) ;
			D3DUtil_SetRotateXMatrix (m1, n * g_DEGTORAD) ;
			D3DUtil_SetTranslateMatrix  (m2, +o->x, +o->y, +o->z) ;
			D3DUtil_SetIdentityMatrix (m) ;
			D3DMath_MatrixMultiply (m, m, m0) ;
			D3DMath_MatrixMultiply (m, m, m1) ;
			D3DMath_MatrixMultiply (m, m, m2) ;
		}

		D3DMath_VectorMatrixMultiply (v0, *v, m) ;
		v->x = v0.x ;
		v->y = v0.y ;
		v->z = v0.z ;
	}

/*
 *
 * Rotates the given point through n degrees, on the y-plane, about point o.
 *
 */
	void RotateVectorY (D3DVECTOR *v, float n, D3DVECTOR *o)
	{
		D3DVECTOR v0 ;
		D3DMATRIX m, m0, m1, m2 ;

		//if (n != pn || po.x != o->x || po.y != o->y || po.z != o->z)
		{
			D3DUtil_SetTranslateMatrix  (m0, -o->x, -o->y, -o->z) ;
			D3DUtil_SetRotateYMatrix (m1, n * g_DEGTORAD) ;
			D3DUtil_SetTranslateMatrix  (m2, +o->x, +o->y, +o->z) ;
			D3DUtil_SetIdentityMatrix (m) ;
			D3DMath_MatrixMultiply (m, m, m0) ;
			D3DMath_MatrixMultiply (m, m, m1) ;
			D3DMath_MatrixMultiply (m, m, m2) ;
		}

		D3DMath_VectorMatrixMultiply (v0, *v, m) ;
		v->x = v0.x ;
		v->y = v0.y ;
		v->z = v0.z ;
	}
	
/*
 *
 * Rotates the given point through n degrees, on the z-plane, about point o.
 *
 */
	void RotateVectorZ (D3DVECTOR *v, float n, D3DVECTOR *o)
	{
		D3DVECTOR v0 ;
		D3DMATRIX m, m0, m1, m2 ;

		//if (n != pn || po.x != o->x || po.y != o->y || po.z != o->z)
		{
			D3DUtil_SetTranslateMatrix  (m0, -o->x, -o->y, -o->z) ;
			D3DUtil_SetRotateZMatrix (m1, n * g_DEGTORAD) ;
			D3DUtil_SetTranslateMatrix  (m2, +o->x, +o->y, +o->z) ;
			D3DUtil_SetIdentityMatrix (m) ;
			D3DMath_MatrixMultiply (m, m, m0) ;
			D3DMath_MatrixMultiply (m, m, m1) ;
			D3DMath_MatrixMultiply (m, m, m2) ;
		}

		D3DMath_VectorMatrixMultiply (v0, *v, m) ;
		v->x = v0.x ;
		v->y = v0.y ;
		v->z = v0.z ;
	}

/*
 *
 * Rotates the given point through n degrees, on the given plane, about point o.
 *
 */
	void RotateVectorArb (D3DVECTOR *v, float n, D3DVECTOR *o, D3DVECTOR *plane)
	{
		D3DVECTOR v0 ;
		D3DMATRIX m, m0, m1, m2 ;

		//if (n != pn || po.x != o->x || po.y != o->y || po.z != o->z)
		{
			D3DUtil_SetTranslateMatrix  (m0, -o->x, -o->y, -o->z) ;
			D3DUtil_SetRotationMatrix (m1, *plane, n * g_DEGTORAD) ;
			D3DUtil_SetTranslateMatrix  (m2, +o->x, +o->y, +o->z) ;
			D3DUtil_SetIdentityMatrix (m) ;
			D3DMath_MatrixMultiply (m, m, m0) ;
			D3DMath_MatrixMultiply (m, m, m1) ;
			D3DMath_MatrixMultiply (m, m, m2) ;
		}

		D3DMath_VectorMatrixMultiply (v0, *v, m) ;
		v->x = v0.x ;
		v->y = v0.y ;
		v->z = v0.z ;
	}

/*
 *
 * Computes the X and Z aspects (-1 to 1) of a Y angle (degrees).
 *
 */
	void GetXAndZComponentsFromYRotation (float cam_y_rot, float *XComponent, float *ZComponent)
	{
		static float p_cam_y_rot ;
		static float p_XComponent, p_ZComponent ;

		/*if (p_cam_y_rot == cam_y_rot)
		{
			*XComponent = p_XComponent ;
			*ZComponent = p_ZComponent ;
			return ;
		}*/

		p_cam_y_rot = cam_y_rot ;
		if (fabs(cam_y_rot) <= 90.0f)
		{
			if (cam_y_rot > 0.0f)
			{
				*XComponent = +((float)fabs(cam_y_rot) / 90.0f) ;
				*ZComponent = +(1.0f - ((float)fabs(cam_y_rot) / 90.0f)) ;
			}
			else
			{
				*XComponent = -((float)fabs(cam_y_rot) / 90.0f) ;
				*ZComponent = +(1.0f - ((float)fabs(cam_y_rot) / 90.0f)) ;
			}
		}
		if ((float)fabs(cam_y_rot) > 90.0f && (float)fabs(cam_y_rot) <= 180.0f)
		{
			if (cam_y_rot > 0.0f)
			{
				*XComponent = +(1.0f - (((float)fabs(cam_y_rot) - 90) / 90.0f)) ;
				*ZComponent = -(1.0f * (((float)fabs(cam_y_rot) - 90) / 90.0f)) ;
			}
			else
			{
				*XComponent = -(1.0f - (((float)fabs(cam_y_rot) - 90) / 90.0f)) ;
				*ZComponent = -(1.0f * (((float)fabs(cam_y_rot) - 90) / 90.0f)) ;
			}
		}
		p_XComponent = *XComponent ;
		p_ZComponent = *ZComponent ;
	}

/*
 *
 * Sets all pixels in the given surface with the specified RGB values to the specified Alpha value.
 *
 * NOTE: requires full alpha (ARGB?) format?
 *
 */
	void MGM_SetAlphaColor(LPDIRECTDRAWSURFACE7 TheSurface,BYTE bRed , BYTE bGreen, BYTE bBlue,BYTE bAlpha)
	{
		DDSURFACEDESC2 Desc;
		ZeroMemory( &Desc, sizeof( Desc ));
		Desc.dwSize = sizeof( Desc ); 
		TheSurface->Lock( NULL, &Desc, DDLOCK_WAIT, NULL );

		DWORD AlphaMask = ( DWORD )Desc.ddpfPixelFormat.dwRGBAlphaBitMask; 
		DWORD RGBMask = ( DWORD )( Desc.ddpfPixelFormat.dwRBitMask | Desc.ddpfPixelFormat.dwGBitMask | Desc.ddpfPixelFormat.dwBBitMask );

		DWORD* SurfPtr;
		WORD* Sixteenbit_SurfPtr;

		float red=bRed / 255.0f;
		float green=bGreen / 255.0f;
		float blue=bBlue / 255.0f;
		float alpha=bAlpha / 255.0f; 

		DWORD mode=Desc.ddpfPixelFormat.dwRGBBitCount;

		DWORD color =( ((DWORD)(Desc.ddpfPixelFormat.dwRBitMask*red)) & Desc.ddpfPixelFormat.dwRBitMask) + ( ((DWORD)(Desc.ddpfPixelFormat.dwGBitMask*green)) & Desc.ddpfPixelFormat.dwGBitMask) + ( ((DWORD)(Desc.ddpfPixelFormat.dwBBitMask*blue)) & Desc.ddpfPixelFormat.dwBBitMask); 

		DWORD totalcolor=(((DWORD)(AlphaMask*alpha)) & AlphaMask)+ ( ((DWORD)(Desc.ddpfPixelFormat.dwRBitMask*red)) & Desc.ddpfPixelFormat.dwRBitMask) + ( ((DWORD)(Desc.ddpfPixelFormat.dwGBitMask*green)) & Desc.ddpfPixelFormat.dwGBitMask) + ( ((DWORD)(Desc.ddpfPixelFormat.dwBBitMask*blue)) & Desc.ddpfPixelFormat.dwBBitMask); 

		if (mode==32)
		{
		for( DWORD y = 0; y != Desc.dwHeight; y++ )
		{ 
		SurfPtr = ( DWORD* )(( BYTE* )Desc.lpSurface + y * Desc.lPitch );
		for( DWORD x = 0; x != Desc.dwWidth; x++ ) 
		{ 
		if(( *SurfPtr & RGBMask ) == color )
		*SurfPtr=totalcolor; 
		SurfPtr++; 
		} 
		} 
		}

		else

		if (mode==16)
		{

		for( DWORD y = 0; y != Desc.dwHeight; y++ )
		{ 
		Sixteenbit_SurfPtr = ( WORD* )(( BYTE* )Desc.lpSurface + y * Desc.lPitch );
		for( DWORD x = 0; x != Desc.dwWidth; x++ ) 
		{ 
		if(( *Sixteenbit_SurfPtr & RGBMask ) == color )
		*Sixteenbit_SurfPtr=(unsigned short)totalcolor; 
		Sixteenbit_SurfPtr++; 
		} 
		} 
		}

		TheSurface->Unlock( NULL ); 
	}

/*
 *
 * Returns the DDCOLORKEY value corresponding to the given RGB values for the 
 * given surface.
 *
 */
	DWORD MGM_RGBConvert (BYTE red,BYTE green,BYTE blue,LPDIRECTDRAWSURFACE7 surface)
	{
		float FractionRed=red/255.0f;
		float FractionGreen=green/255.0f;
		float FractionBlue=blue/255.0f;
		float FractionAlpha=1.0f;

		DDPIXELFORMAT ddpf;
		ddpf.dwSize=sizeof(ddpf); 
		surface->GetPixelFormat(&ddpf);

		DWORD color =( ((DWORD) (ddpf.dwRGBAlphaBitMask*FractionAlpha)) & ddpf.dwRGBAlphaBitMask) +
		( ((DWORD) (ddpf.dwRBitMask*FractionRed)) & ddpf.dwRBitMask) +
		( ((DWORD) (ddpf.dwGBitMask*FractionGreen)) & ddpf.dwGBitMask) +
		( ((DWORD) (ddpf.dwBBitMask*FractionBlue)) & ddpf.dwBBitMask);

		return color;
	}

