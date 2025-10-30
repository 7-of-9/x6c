#include <windows.h>

#ifndef __GDIFONTS__
#define __GDIFONTS__

class CGDIFonts
{
public:
	 CGDIFonts() ;
	~CGDIFonts() ;

	void Init(HWND hWnd) ;
	void TxtOutCen(HFONT hf, HWND hWnd, HDC hDC, COLORREF cr, char *szTxt, float y) ;
	void TxtOut(HFONT hf, HWND hWnd, HDC hDC, COLORREF cr, char *szTxt, float x, float y) ;

	HFONT m_hfBigRomanItalic ;
	HFONT m_hfSmallModernFixedWidth ;

private:
} ;

#endif