#ifndef __TEXTURES__
#define __TEXTURES__

#include <stdio.h>

#include ".\D3DFrame\D3DTextr.h"
#include ".\D3DFrame\D3DApp.h"
#include ".\D3DFrame\D3DUtil.h"
#include ".\D3DFrame\D3DMath.h"

#include "ddutil.h"
#include "d3dtypes.h"

#include "tex.h"
#include "x4_utils.h"

class CTextures
{
public:
	CTextures() ;
	~CTextures() ;
	ReleaseAllTex() ;

	//
	// Texture management:
	//
		#define MAX_TEX 1024

		LPDIRECTDRAW7 m_pDD ;
		D3DEnum_DeviceInfo*  m_pDeviceInfo;
		LPDIRECT3DDEVICE7    m_pd3dDevice;

		unsigned			 m_ndxCurTexLoad ;
		unsigned			 m_nTexLoaded ;
		LPDIRECTDRAWSURFACE7 m_pTex	[MAX_TEX] ;	// The compressed DDS textures

		BOOL				 m_bMipTex [MAX_TEX] ;
		CHAR				 m_strDiskPixelFormat[20] [MAX_TEX] ;
		CHAR				 m_strRendererPixelFormat[20] [MAX_TEX] ;

		static DDPIXELFORMAT m_PixelFormats[100];		// Stores pixel formats
		static DWORD         m_dwNumPixelFormats;

		HRESULT InitAllTex (BOOL bHWSupportsMipmaps) ;

		HRESULT LoadTexture( CHAR* strName, LPDIRECTDRAWSURFACE7* ppddsTexture, BOOL bHWSupportsMipmaps );

		HRESULT ReadDDSTexture( CHAR* strName, DDSURFACEDESC2* pddsdComp, 
								LPDIRECTDRAWSURFACE7* ppddsCompTop, BOOL bHWSupportsMipmaps );

		HRESULT BltToTextureSurface( DDSURFACEDESC2 ddsd, DDPIXELFORMAT ddpf, 
									 LPDIRECTDRAWSURFACE7 pddsDXT, 
									 LPDIRECTDRAWSURFACE7* ppddsNewSurface );

		HRESULT FindBestPixelFormatMatch( DDPIXELFORMAT ddsdDDSTexture, 
										  DDPIXELFORMAT* pddsdBestMatch );

		static HRESULT WINAPI EnumTextureFormats( DDPIXELFORMAT* pddpf, VOID* );

		WORD GetNumberOfBits( DWORD dwMask ) ;

		VOID PixelFormatToString( CHAR* strPixelFormat, DDPIXELFORMAT* pddpf );


		

} ;



#endif