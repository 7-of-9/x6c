/* 
 *
 * x6
 * CLCDDigits.cpp
 *
 * Manages a string of LCD style digits.
 *
 */

#include <stdio.h>

#include ".\D3DFrame\D3DApp.h"
#include ".\D3DFrame\D3DUtil.h"
#include ".\D3DFrame\D3DMath.h"

#include "x4_utils.h"
#include "CLCDDigits.h"

/*
 *
 * Constructor / Destructors.
 *
 */
#define LED1 0.25f
	CLCDDigits::CLCDDigits()
	{
		D3DCOLOR c = D3DRGBA(0.0f, 1.0f, 0.0f, 0.5f) ;

	//
	// Prepare horizontal LCD segment:
	//
		tlvMainH[0] = D3DTLVERTEX(D3DVECTOR(LED1/2,  LED1/2,  0.00f), 0, c, c, 0.0f, 5.5f) ;
		tlvMainH[1] = D3DTLVERTEX(D3DVECTOR(LED1,   0.00f,  0.00f), 0, c, c, 2.2f, 0.0f) ;
		tlvMainH[2] = D3DTLVERTEX(D3DVECTOR(LED1,   LED1,   0.00f), 0, c, c, 2.2f, 10.0f) ;
		tlvMainH[3] = D3DTLVERTEX(D3DVECTOR(1-LED1, 0.00f,  0.00f), 0, c, c, 8.8f, 0.0f) ;
		tlvMainH[4] = D3DTLVERTEX(D3DVECTOR(1-LED1, LED1,   0.00f), 0, c, c, 8.8f, 10.0f) ;
		tlvMainH[5] = D3DTLVERTEX(D3DVECTOR(1-LED1/2,  LED1/2,  0.00f), 0, c, c, 10.0f, 5.5f) ;
	//
	// Prepare vetical LCD segment:
	//
		tlvMainV[0] = D3DTLVERTEX(D3DVECTOR(LED1/2,  LED1/2,  0.00f), 0, c, c, 0.0f, 1.0f) ;
		tlvMainV[1] = D3DTLVERTEX(D3DVECTOR(0.0f,    LED1,  0.00f), 0, c, c, 0.0f, 1.0f) ;
		tlvMainV[2] = D3DTLVERTEX(D3DVECTOR(LED1,    LED1,   0.00f), 0, c, c, 0.0f, 1.0f) ;
		tlvMainV[3] = D3DTLVERTEX(D3DVECTOR(0.0f,    1-LED1,  0.00f), 0, c, c, 0.0f, 1.0f) ;
		tlvMainV[4] = D3DTLVERTEX(D3DVECTOR(LED1, 1-LED1,   0.00f), 0, c, c, 0.0f, 1.0f) ;
		tlvMainV[5] = D3DTLVERTEX(D3DVECTOR(LED1/2,  1-LED1/2,  0.00f), 0, c, c, 0.0f, 1.0f) ;
	//
	// Prepare decimal separator LCD segment:
	//
		tlvMainDot[0] = D3DTLVERTEX(D3DVECTOR(0.2f,   0.0f,   0.00f), 0, c, c, 0.0f, 1.0f) ;
		tlvMainDot[1] = D3DTLVERTEX(D3DVECTOR(0,	 0.2f,   0.00f), 0, c, c, 0.0f, 1.0f) ;
		tlvMainDot[2] = D3DTLVERTEX(D3DVECTOR(0.4f,  0.2f, 0.00f), 0, c, c, 0.0f, 1.0f) ;
		tlvMainDot[3] = D3DTLVERTEX(D3DVECTOR(0.2f, 0.4f, 0.00f), 0, c, c, 0.0f, 1.0f) ;
	}
	CLCDDigits::~CLCDDigits()
	{
	}

/*
 *
 *
 *
 */
	void CLCDDigits::SetSize(int nPixels)
	{
		m_nPixels = nPixels ;
	}

/*
 *
 *
 *
 */
	void CLCDDigits::SetColor(float R, float G, float B)
	{
		m_fR = R ;
		m_fG = G ;
		m_fB = B ;
	}


/*
 *
 *
 *
 */
	void CLCDDigits::RenderDigits(LPDIRECT3DDEVICE7 pDev, char *szDigits, int x, int y)
	{
		pDev->SetRenderState (D3DRENDERSTATE_CULLMODE, D3DCULL_NONE) ;
		int xpos = x ;
		for (unsigned j = 0 ; j < strlen(szDigits) ; j ++)
		{
			RenderUnilluminated(pDev, xpos, y, szDigits[j]) ;
			if (szDigits[j] != '.')
				xpos += m_nPixels + (int)(LED1 * m_nPixels) ;
			else
				xpos += m_nPixels / 2 ;
		}
		pDev->SetRenderState (D3DRENDERSTATE_CULLMODE, D3DCULL_CCW) ;
	}

/*
 *
 *
 *
 */
#define SPACING 1
	void CLCDDigits::RenderUnilluminated(LPDIRECT3DDEVICE7 pDev, int topx, int topy, char digit)
	{
		int i ;
		D3DTLVERTEX seg[6] ;
		D3DCOLOR c = D3DRGBA(0.1f, 0.1f, 0.1f, 0.25f) ;
		D3DCOLOR c2 = D3DRGBA(m_fR, m_fG, m_fB, 0.5f) ;


		if (digit == '.' || digit == '/')
		{
			for (i = 0 ; i < 4 ; i ++)
			{
				seg[i] = tlvMainDot[i] ;
				seg[i].color = c2 ;
				seg[i].sy += 0.7f ;
				seg[i].sx -= 0.1f ;
				seg[i].sx *= m_nPixels ;
				seg[i].sy *= m_nPixels ;
				seg[i].sz *= m_nPixels ;
				seg[i].sx += topx ;
				seg[i].sy += topy ;
				seg[i].sy -= SPACING * 2 ;
			}
			pDev->DrawPrimitive (D3DPT_TRIANGLESTRIP, D3DFVF_TLVERTEX, seg, 4, 0) ;
			return ;
		}
		
		// H1
		for (i = 0 ; i < 6 ; i ++)
		{
			seg[i] = tlvMainH[i] ;
			if (digit == '3' || digit == '5' || digit == '6' || digit == '2' || digit == '7' || digit == '8' || digit == '9' || digit == '0')
				seg[i].color = c2 ;
			else
				seg[i].color = c ;
			seg[i].sx *= m_nPixels ;
			seg[i].sy *= m_nPixels ;
			seg[i].sz *= m_nPixels ;
			seg[i].sx += topx ;
			seg[i].sy += topy ;
			seg[i].sy -= SPACING * 2 ;
		}
		pDev->DrawPrimitive (D3DPT_TRIANGLESTRIP, D3DFVF_TLVERTEX, seg, 6, 0) ;

		// V1
		for (i = 0 ; i < 6 ; i ++)
		{
			seg[i] = tlvMainV[i] ;
			if (digit == '4' || digit == '5' || digit == '6' || digit == '8' || digit == '9' || digit == '0')
				seg[i].color = c2 ;
			else
				seg[i].color = c ;
			seg[i].sx *= m_nPixels ;
			seg[i].sy *= m_nPixels ;
			seg[i].sz *= m_nPixels ;
			seg[i].sx += topx ;
			seg[i].sy += topy ;
			seg[i].sx -= SPACING ;
			seg[i].sy -= SPACING ;
		}
		pDev->DrawPrimitive (D3DPT_TRIANGLESTRIP, D3DFVF_TLVERTEX, seg, 6, 0) ;

		// V2
		for (i = 0 ; i < 6 ; i ++)
		{
			seg[i] = tlvMainV[i] ;
			if (digit == '1' || digit == '2' || digit == '3' || digit == '4' || digit == '7' || digit == '8' || digit == '9' || digit == '0')
				seg[i].color = c2 ;
			else
				seg[i].color = c ;
			seg[i].sx += 1 - LED1 ;
			seg[i].sx *= m_nPixels ;
			seg[i].sy *= m_nPixels ;
			seg[i].sz *= m_nPixels ;
			seg[i].sx += topx ;
			seg[i].sy += topy ;
			seg[i].sx += SPACING ;
			seg[i].sy -= SPACING ;
		}
		pDev->DrawPrimitive (D3DPT_TRIANGLESTRIP, D3DFVF_TLVERTEX, seg, 6, 0) ;

		// H2
		for (i = 0 ; i < 6 ; i ++)
		{
			seg[i] = tlvMainH[i] ;
			if (digit == '2' || digit == '3' || digit == '4' || digit == '5' || digit == '6' || digit == '8' || digit == '9')
				seg[i].color = c2 ;
			else
				seg[i].color = c ;
			seg[i].sy += 1 - LED1 ;
			seg[i].sx *= m_nPixels ;
			seg[i].sy *= m_nPixels ;
			seg[i].sz *= m_nPixels ;
			seg[i].sx += topx ;
			seg[i].sy += topy ;
		}
		pDev->DrawPrimitive (D3DPT_TRIANGLESTRIP, D3DFVF_TLVERTEX, seg, 6, 0) ;

		// V3
		for (i = 0 ; i < 6 ; i ++)
		{
			seg[i] = tlvMainV[i] ;
			if (digit == '2' || digit == '6' || digit == '8' || digit == '6' || digit == '0')
				seg[i].color = c2 ;
			else
				seg[i].color = c ;
			seg[i].sy += 1 - LED1 ;
			seg[i].sx *= m_nPixels ;
			seg[i].sy *= m_nPixels ;
			seg[i].sz *= m_nPixels ;
			seg[i].sx += topx ;
			seg[i].sy += topy ;
			seg[i].sx -= SPACING ;
			seg[i].sy += SPACING ;
		}
		pDev->DrawPrimitive (D3DPT_TRIANGLESTRIP, D3DFVF_TLVERTEX, seg, 6, 0) ;
		
		// V4
		for (i = 0 ; i < 6 ; i ++)
		{
			seg[i] = tlvMainV[i] ;
			if (digit == '1' || digit == '3' || digit == '4' || digit == '5' || digit == '6' || digit == '7' || digit == '8' || digit == '9' || digit == '0')
				seg[i].color = c2 ;
			else
				seg[i].color = c ;
			seg[i].sy += 1 - LED1 ;
			seg[i].sx += 1 - LED1 ;
			seg[i].sx *= m_nPixels ;
			seg[i].sy *= m_nPixels ;
			seg[i].sz *= m_nPixels ;
			seg[i].sx += topx ;
			seg[i].sy += topy ;
			seg[i].sx += SPACING ;
			seg[i].sy += SPACING ;
		}
		pDev->DrawPrimitive (D3DPT_TRIANGLESTRIP, D3DFVF_TLVERTEX, seg, 6, 0) ;

		// H3
		for (i = 0 ; i < 6 ; i ++)
		{
			seg[i] = tlvMainH[i] ;
			if (digit == '2' || digit == '3' || digit == '5' || digit == '6' || digit == '8' || digit == '0' || digit == '9')
				seg[i].color = c2 ;
			else
				seg[i].color = c ;
			seg[i].sy += 1 - LED1 ;
			seg[i].sy += 1 - LED1 ;
			seg[i].sx *= m_nPixels ;
			seg[i].sy *= m_nPixels ;
			seg[i].sz *= m_nPixels ;
			seg[i].sx += topx ;
			seg[i].sy += topy ;
			seg[i].sy += SPACING * 2 ;
		}
		pDev->DrawPrimitive (D3DPT_TRIANGLESTRIP, D3DFVF_TLVERTEX, seg, 6, 0) ;
	}

