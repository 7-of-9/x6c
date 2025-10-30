#include "CGDIFonts.h"

/*
 * Constructor / Destructor.
 */
	CGDIFonts::CGDIFonts()
	{
		m_hfBigRomanItalic = NULL ;
		m_hfSmallModernFixedWidth = NULL ;
	}
	CGDIFonts::~CGDIFonts()
	{
		if (m_hfBigRomanItalic)
			DeleteObject(m_hfBigRomanItalic) ;
	}

/*
 * Creates constantly-propotioned fonts.
 */
	void CGDIFonts::Init(HWND hWnd)
	{
	//
	// Get render window's client rectangle & dimensions.
	//
		RECT rt ;
		GetClientRect(hWnd, &rt) ;
		int iWidth = rt.right - rt.left ;
		int iHeight = rt.bottom - rt.top ;

	//
	// Make large title font: roman
	//
		if (m_hfBigRomanItalic)
			DeleteObject(m_hfBigRomanItalic) ;
		m_hfBigRomanItalic = CreateFont(
						 (int)( 30.0f / (300.0f / (float)iHeight) ),// height
						 (int)( 13.0f / (400.0f / (float)iWidth) ),	// width
								0,									// escapement
								0,									// orientation
								FW_BOLD,							// bold
								FALSE,								// italic
								FALSE,								// underline
								FALSE,								// strikeout
								ANSI_CHARSET,
								OUT_DEFAULT_PRECIS,
								CLIP_DEFAULT_PRECIS,
								PROOF_QUALITY,
								DEFAULT_PITCH | FF_ROMAN,			// pitch & family!
								NULL								// any font name
							 ) ;
		if (!m_hfBigRomanItalic)
			MessageBox(NULL, "err: CGDIFonts::CGDIFonts() 1", "", MB_OK) ;
		
	//
	// Make small font: modern, fixed-width
	//
		if (m_hfSmallModernFixedWidth)
			DeleteObject(m_hfSmallModernFixedWidth) ;
		m_hfSmallModernFixedWidth = CreateFont(
						 (int)( 15.0f / (300.0f / (float)iHeight) ),
						 (int)(  6.0f / (400.0f / (float)iWidth) ),
								0,
								0,
								FW_BOLD,
								FALSE,
								FALSE,
								FALSE,
								ANSI_CHARSET,
								OUT_DEFAULT_PRECIS,
								CLIP_DEFAULT_PRECIS,
								PROOF_QUALITY,
								FIXED_PITCH | FF_MODERN,
								NULL
							 ) ;
		if (!m_hfSmallModernFixedWidth)
			MessageBox(NULL, "err: CGDIFonts::CGDIFonts() 2", "", MB_OK) ;
	}

/*
 * Text drawing functions.
 */
	void CGDIFonts::TxtOutCen(HFONT hf, HWND hWnd, HDC hDC, COLORREF cr, char *szTxt, float y)
	{
		RECT rt ;
		GetClientRect(hWnd, &rt) ;
		rt.top = (int)(rt.top + y * (float)(rt.bottom - rt.top)) ;

		SetBkMode(hDC, TRANSPARENT) ;
		SetTextColor(hDC, cr) ;
		SelectObject(hDC, hf) ;
		DrawText(hDC, szTxt, strlen(szTxt), &rt, DT_CENTER) ;
	}

	void CGDIFonts::TxtOut(HFONT hf, HWND hWnd, HDC hDC, COLORREF cr, char *szTxt, float x, float y)
	{
		RECT rt ;
		GetClientRect(hWnd, &rt) ;

		SetBkMode(hDC, TRANSPARENT) ;
		SetTextColor(hDC, cr) ;
		SelectObject(hDC, hf) ;
		TextOut(hDC, (int)(x * (float)(rt.right - rt.left)),
					 (int)(y * (float)(rt.bottom -rt.top)), szTxt, strlen(szTxt)) ;
	}