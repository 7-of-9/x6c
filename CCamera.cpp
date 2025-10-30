#include "CCamera.h"

/*
 *
 * Construction / Destruction:
 *
 */
	CCamera::CCamera()
	{
		m_vEyePt = D3DXVECTOR3(0, 52, 0) ;
		m_vLookAtPt = D3DXVECTOR3(0, 52, 1) ;
		m_vUpVec = D3DXVECTOR3(0, 1, 0) ;

		m_vMouseRelativeXAxis = D3DXVECTOR3(1, 0, 0) ;
		m_fMouseLockCurRot = 0.0f ;
		
		m_vMouseRelativeYAxis = D3DXVECTOR3(0, 1, 0) ;
	}
	CCamera::~CCamera()
	{
	}

/*
 *
 * D3D View Matrix:
 *
 */
	CCamera::SetViewMatrix(LPDIRECT3DDEVICE8 pDev)
	{
		D3DXMatrixLookAtLH(&m_matView, &m_vEyePt, &m_vLookAtPt, &m_vUpVec) ;
		pDev->SetTransform(D3DTS_VIEW, &m_matView) ;
	}

/*
 *
 * Manual Camera Movement and Rotation:
 *
 */
	CCamera::SetManualFromInput(LPDIRECT3DDEVICE8 pDev, CUserInput *pInput, float fFPS)
	{
		D3DXMATRIX matRot, matTrans1, matTrans2, matRes ;
		D3DXVECTOR4 vRes ;
		BOOL bChanges = FALSE ;

		if (pInput->m_bMouseLB || pInput->m_fAccelerate > 0.0f)
		{
			D3DXVECTOR3 vDir ;

		//
		// Move towards the look at point:
		//
			D3DXVec3Normalize(&vDir, &(m_vLookAtPt - m_vEyePt)) ;
			vDir *= (60.0f / fFPS) ;
			D3DXMatrixTranslation(&matTrans1, vDir.x, vDir.y, vDir.z) ;

			D3DXVec3Transform(&vRes, &m_vLookAtPt, &matTrans1) ;
			m_vLookAtPt.x = vRes.x ;
			m_vLookAtPt.y = vRes.y ;
			m_vLookAtPt.z = vRes.z ;
			
			D3DXVec3Transform(&vRes, &m_vEyePt, &matTrans1) ;
			m_vEyePt.x = vRes.x ;
			m_vEyePt.y = vRes.y ;
			m_vEyePt.z = vRes.z ;

			bChanges = TRUE ;
		}
		
		if (pInput->m_fMouseX != 0)
		{
			float d = (pInput->m_fMouseX / 100.0f) * (60.0f / fFPS) ;

		//
		// Apply the rotation to the mouse's Y axis (spin left and right):
		//
			D3DXMatrixTranslation(&matTrans1, -m_vEyePt.x, -m_vEyePt.y, -m_vEyePt.z) ;
			D3DXMatrixRotationY(&matRot, d) ;
			D3DXMatrixTranslation(&matTrans2, +m_vEyePt.x, +m_vEyePt.y, +m_vEyePt.z) ;
			D3DXMatrixMultiply(&matRes, &matTrans1, &matRot) ;
			D3DXMatrixMultiply(&matRes, &matRes, &matTrans2) ;
			D3DXVec3Transform(&vRes, &m_vLookAtPt, &matRes) ;
			m_vLookAtPt.x = vRes.x ;
			m_vLookAtPt.z = vRes.z ;
			m_vLookAtPt.y = vRes.y ;
			
			bChanges = TRUE ;

		//
		// Update the camera's relative X axis:
		//
			D3DXMatrixRotationY(&matRot, d) ;
			D3DXVec3Transform(&vRes, &m_vMouseRelativeXAxis, &matRot) ;
			m_vMouseRelativeXAxis.x = vRes.x ;
			m_vMouseRelativeXAxis.z = vRes.z ;
			m_vMouseRelativeXAxis.y = vRes.y ;
		}
		
		if (pInput->m_fMouseY != 0)
		{
			float fMaxRot = g_PI * 0.4999f ;

			if (m_fMouseLockCurRot >= -fMaxRot && m_fMouseLockCurRot <= +fMaxRot)
			{
				float d = (pInput->m_fMouseY / 100.0f) * (60.0f / fFPS) ;
				
			//
			// Clamp the rotation:
			//
				if (m_fMouseLockCurRot + d > +fMaxRot)
					d = +fMaxRot - m_fMouseLockCurRot ;
				if (m_fMouseLockCurRot + d < -fMaxRot)
					d = -fMaxRot - m_fMouseLockCurRot ;
				
			//
			// Apply the rotation to the mouse's relative X axis:
			//
				m_fMouseLockCurRot += d ;

				D3DXMatrixTranslation(&matTrans1, -m_vEyePt.x, -m_vEyePt.y, -m_vEyePt.z) ;
				D3DXMatrixRotationAxis(&matRot, &m_vMouseRelativeXAxis, d) ;	
				D3DXMatrixTranslation(&matTrans2, +m_vEyePt.x, +m_vEyePt.y, +m_vEyePt.z) ;
				D3DXMatrixMultiply(&matRes, &matTrans1, &matRot) ;
				D3DXMatrixMultiply(&matRes, &matRes, &matTrans2) ;
				D3DXVec3Transform(&vRes, &m_vLookAtPt, &matRes) ;
				m_vLookAtPt.x = vRes.x ;
				m_vLookAtPt.z = vRes.z ;
				m_vLookAtPt.y = vRes.y ;

			//
			// Update the camera's relative Y axis:
			//
				D3DXMatrixRotationAxis(&matRot, &m_vMouseRelativeXAxis, d) ;
				D3DXVec3Transform(&vRes, &m_vMouseRelativeYAxis, &matRot) ;
				m_vMouseRelativeYAxis.x = vRes.x ;
				m_vMouseRelativeYAxis.z = vRes.z ;
				m_vMouseRelativeYAxis.y = vRes.y ;
				
				bChanges = TRUE ;
			}
		}
		
		if (bChanges)
			SetViewMatrix(pDev) ;
	}

/*
 *
 * Preset Positions and Rotations:
 *
 */
	CCamera::SetPresetFromInput(LPDIRECT3DDEVICE8 pDev, CUserInput *pInput)
	{
		if (pInput->m_bF5)
		{
			m_vEyePt = D3DXVECTOR3(0, 200, 0) ;
			m_vLookAtPt = D3DXVECTOR3(0, 200, 1) ;
			m_vUpVec = D3DXVECTOR3(0, 1, 0) ;
			m_vMouseRelativeXAxis = D3DXVECTOR3(1, 0, 0) ;
			m_fMouseLockCurRot = 0.0f ;
			m_vMouseRelativeYAxis = D3DXVECTOR3(0, 1, 0) ;
			SetViewMatrix(pDev) ;
		}
		if (pInput->m_bF6)
		{
			m_vEyePt = D3DXVECTOR3(0, 9000, 0) ;
			m_vLookAtPt = D3DXVECTOR3(0, 9000, 1) ;
			m_vUpVec = D3DXVECTOR3(0, 1, 0) ;
			m_vMouseRelativeXAxis = D3DXVECTOR3(1, 0, 0) ;
			m_fMouseLockCurRot = 0.0f ;
			m_vMouseRelativeYAxis = D3DXVECTOR3(0, 1, 0) ;
			SetViewMatrix(pDev) ;
		}
		if (pInput->m_bF7)
		{
			m_vEyePt = D3DXVECTOR3(0, 100000, -100500) ;
			m_vLookAtPt = D3DXVECTOR3(0, 100000, 1) ;
			m_vUpVec = D3DXVECTOR3(0, 1, 0) ;
			m_vMouseRelativeXAxis = D3DXVECTOR3(1, 0, 0) ;
			m_fMouseLockCurRot = 0.0f ;
			m_vMouseRelativeYAxis = D3DXVECTOR3(0, 1, 0) ;
			SetViewMatrix(pDev) ;
		}
		if (pInput->m_bF8)
		{
			m_vEyePt = D3DXVECTOR3(0, 200000, -200500) ;
			m_vLookAtPt = D3DXVECTOR3(0, 200000, 1) ;
			m_vUpVec = D3DXVECTOR3(0, 1, 0) ;
			m_vMouseRelativeXAxis = D3DXVECTOR3(1, 0, 0) ;
			m_fMouseLockCurRot = 0.0f ;
			m_vMouseRelativeYAxis = D3DXVECTOR3(0, 1, 0) ;
			SetViewMatrix(pDev) ;
		}
	}

