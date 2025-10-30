#include "CUserInput.h"

/*
 *
 * Construction / Destruction:
 *
 */
	CUserInput::CUserInput(HWND hWnd)
	{
		HRESULT hr ;

		m_pDI = NULL ;
		m_pKeyboard = NULL ;
		m_pMouse = NULL ;

		if (FAILED(hr = DirectInput8Create(GetModuleHandle(NULL), DIRECTINPUT_VERSION, IID_IDirectInput8, (VOID**)&m_pDI, NULL)))
			Msg("CUserInput::CUserInput(): FAILED(DirectInput8Create(...)) == TRUE") ;
    
	//
	// Keyboard:
	//
		if (FAILED(hr = m_pDI->CreateDevice(GUID_SysKeyboard, &m_pKeyboard, NULL)))
			Msg("CUserInput::CUserInput(): FAILED(CreateDevice(GUID_SysKeyboard...)) == TRUE") ;

		if (FAILED(hr = m_pKeyboard->SetDataFormat(&c_dfDIKeyboard)))
			Msg("CUserInput::CUserInput(): FAILED(m_pKeyboard->SetDataFormat(&c_dfDIKeyboard)) == TRUE") ;
    
		if (FAILED(hr = m_pKeyboard->SetCooperativeLevel(hWnd, DISCL_FOREGROUND | DISCL_NONEXCLUSIVE)))
			Msg("CUserInput::CUserInput(): FAILED(m_pKeyboard->SetCooperativeLevel(...)) == TRUE") ;

		m_pKeyboard->Acquire() ;

	//
	// Mouse:
	//
		if (FAILED(hr = m_pDI->CreateDevice(GUID_SysMouse, &m_pMouse, NULL)))
			Msg("CUserInput::CUserInput(): FAILED(CreateDevice(GUID_SysMouse...)) == TRUE") ;

		if (FAILED(hr = m_pMouse->SetDataFormat(&c_dfDIMouse)))
			Msg("CUserInput::CUserInput(): FAILED(m_pMouse->SetDataFormat(&c_dfDIMouse)) == TRUE") ;

		if (FAILED(hr = m_pMouse->SetCooperativeLevel(hWnd, DISCL_FOREGROUND | DISCL_NONEXCLUSIVE)))
			Msg("CUserInput::CUserInput(): FAILED(m_pMouse->SetCooperativeLevel(...)) == TRUE") ;
		
		m_pMouse->Acquire() ;
	}
	CUserInput::~CUserInput()
	{
		if (m_pKeyboard) 
		{
			m_pKeyboard->Unacquire() ;
			m_pKeyboard->Release() ;
			m_pKeyboard = NULL ;
		}

		if (m_pMouse) 
		{
			m_pMouse->Unacquire() ;
			m_pMouse->Release() ;
			m_pMouse = NULL ;
		}
    
		if (m_pDI)
		{
			m_pDI->Release() ;
			m_pDI = NULL ;
		}
	}

/*
 *
 * Keyboard Status Polling:
 *
 */
	HRESULT CUserInput::PollKeyboard()
	{
		HRESULT hr ;

	//
	// Set default mapped values:
	//
		m_fSteerLeft = 0.0f ;
		m_fSteerRight = 0.0f ;
		m_fAccelerate = 0.0f ;
		m_fBreak = 0.0f ;
	    m_bF1 = m_bF2 = m_bF3 = m_bF4 = m_bF5 = m_bF6 = m_bF7 = m_bF8 = m_bF9 = m_bF10 = m_bF11 = m_bF12 = FALSE ;

	//
	// Get raw data:
	// 
		if (!m_pKeyboard) 
			return E_FAIL ;

		ZeroMemory(&m_bKB, sizeof(m_bKB)) ;
		hr = m_pKeyboard->GetDeviceState(sizeof(m_bKB), &m_bKB) ;
		if (FAILED(hr)) 
		{
			hr = m_pKeyboard->Acquire();
			while (hr == DIERR_INPUTLOST) 
				hr = m_pKeyboard->Acquire() ;

			return E_FAIL ;
		}

	//
	// Map Flight Controls:
	//
		if (m_bKB[DIK_LEFT] & 0x80 || m_bKB[DIK_NUMPAD4] & 0x80)
			m_fSteerLeft = 1.0f ;
		if (m_bKB[DIK_RIGHT] & 0x80 || m_bKB[DIK_NUMPAD6] & 0x80)
			m_fSteerRight = 1.0f ;
		if (m_bKB[DIK_UP] & 0x80 || m_bKB[DIK_NUMPAD8] & 0x80)
			m_fAccelerate = 1.0f ;
		if (m_bKB[DIK_DOWN] & 0x80 || m_bKB[DIK_NUMPAD2] & 0x80)
			m_fBreak = 1.0f ;

	//
	// Map Debug Controls (Function Keys):
	//
		if (m_bKB[DIK_F1] & 0x80)
			m_bF1 = TRUE ;
		if (m_bKB[DIK_F2] & 0x80)
			m_bF2 = TRUE ;
		if (m_bKB[DIK_F3] & 0x80)
			m_bF3 = TRUE ;
		if (m_bKB[DIK_F4] & 0x80)
			m_bF4 = TRUE ;
		if (m_bKB[DIK_F5] & 0x80)
			m_bF5 = TRUE ;
		if (m_bKB[DIK_F6] & 0x80)
			m_bF6 = TRUE ;
		if (m_bKB[DIK_F7] & 0x80)
			m_bF7 = TRUE ;
		if (m_bKB[DIK_F8] & 0x80)
			m_bF8 = TRUE ;
		if (m_bKB[DIK_F9] & 0x80)
			m_bF9 = TRUE ;
		if (m_bKB[DIK_F10] & 0x80)
			m_bF10 = TRUE ;
		if (m_bKB[DIK_F11] & 0x80)
			m_bF11 = TRUE ;
		if (m_bKB[DIK_F12] & 0x80)
			m_bF12 = TRUE ;

		return S_OK ;
	}

/*
 *
 * Mouse Status Polling:
 *
 */
	HRESULT CUserInput::PollMouse()
	{
		HRESULT hr ;

	//
	// Set default mapped values:
	//
		m_fMouseX = 0.0f ;
		m_fMouseY = 0.0f ;
		m_fMouseZ = 0.0f ;
		m_bMouseLB = FALSE ;
		m_bMouseCB = FALSE ;
		m_bMouseRB = FALSE ;

	//
	// Get raw data:
	// 
		if (!m_pMouse) 
			return E_FAIL ;

		ZeroMemory(&m_msMouse, sizeof(m_msMouse)) ;
		hr = m_pMouse->GetDeviceState(sizeof(m_msMouse), &m_msMouse) ;
		if (FAILED(hr)) 
		{
			hr = m_pMouse->Acquire();
			while (hr == DIERR_INPUTLOST) 
				hr = m_pMouse->Acquire() ;

			return E_FAIL ;
		}

	//
	// Map Movement:
	//
		m_fMouseX = (float)m_msMouse.lX ;
		m_fMouseY = -(float)m_msMouse.lY ;
		m_fMouseZ = (float)m_msMouse.lZ ;

	//
	// Map Buttons:
	//
		m_bMouseLB = m_msMouse.rgbButtons[0] & 0x80 ;
		m_bMouseRB = m_msMouse.rgbButtons[1] & 0x80 ;
		m_bMouseCB = m_msMouse.rgbButtons[2] & 0x80 ;

		return S_OK ;
	}