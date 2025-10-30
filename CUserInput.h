#ifndef __CUserInput__
#define __CUserInput__

#include <dinput.h>

	#include "x7_primitives.h"
	#include "x7_utils.h"
	#include "tex.h"
	
class CUserInput
{
//
// DirectInput:
//
	LPDIRECTINPUT8       m_pDI ;
	LPDIRECTINPUTDEVICE8 m_pKeyboard ;
    BYTE				 m_bKB[256] ;
	LPDIRECTINPUTDEVICE8 m_pMouse ;
	DIMOUSESTATE		 m_msMouse ;

public:

//
// Construction / Destruction:
//
	CUserInput(HWND hWnd) ;
	~CUserInput() ;

//
// Status Polling:
//
	HRESULT PollKeyboard() ;
	HRESULT PollMouse() ;

//
// Mapped, Public-Access Flags:
//
	float m_fAccelerate, m_fBreak, m_fSteerLeft, m_fSteerRight ;
	BOOL  m_bF1, m_bF2, m_bF3, m_bF4, m_bF5, m_bF6, m_bF7, m_bF8, m_bF9, m_bF10, m_bF11, m_bF12 ;
	
	float m_fMouseX, m_fMouseY, m_fMouseZ ;
	BOOL  m_bMouseLB, m_bMouseCB, m_bMouseRB ;
} ;

#endif