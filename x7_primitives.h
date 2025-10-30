#ifndef __Primitives__
#define __Primitives__

#include <stdio.h>
#include <windows.h>
#include <D3DX8.h>

#include ".\D3DFrame\Include\D3DApp.h"
#include ".\D3DFrame\Include\D3DFont.h"
#include ".\D3DFrame\Include\D3DUtil.h"
#include ".\D3DFrame\Include\DXUtil.h"

//-----------------------------------------------------------------------------
// Useful Math constants
//-----------------------------------------------------------------------------
const FLOAT g_PI       =  3.14159265358979323846f; // Pi
const FLOAT g_2_PI     =  6.28318530717958623200f; // 2 * Pi
const FLOAT g_PI_DIV_2 =  1.57079632679489655800f; // Pi / 2
const FLOAT g_PI_DIV_4 =  0.78539816339744827900f; // Pi / 4
const FLOAT g_INV_PI   =  0.31830988618379069122f; // 1 / Pi
const FLOAT g_DEGTORAD =  0.01745329251994329547f; // Degrees to Radians
const FLOAT g_RADTODEG = 57.29577951308232286465f; // Radians to Degrees
const FLOAT g_HUGE     =  1.0e+38f;                // Huge number for FLOAT
const FLOAT g_EPSILON  =  1.0e-5f;                 // Tolerance for FLOATs



//
// COLOREDVERTEXWITHNORMAL
//
//		Used when we will supply color data, and D3D will apply lighting.
//
#define MYFVF_COLOREDVERTEXWITHNORMAL (D3DFVF_XYZ | D3DFVF_NORMAL | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX1)

typedef struct COLOREDVERTEXWITHNORMAL
{
public:
	float x, y, z ;
    float nx, ny, nz;
	DWORD color, specular ;
	float tu1, tv1 ;

    COLOREDVERTEXWITHNORMAL() {} ;
    COLOREDVERTEXWITHNORMAL(FLOAT __x, FLOAT __y, FLOAT __z, FLOAT __tu1, FLOAT __tv1)
	{
		x = __x; y = __y; z = __z;
		tu1 = __tu1 ; tv1 = __tv1 ;
	}

} COLOREDVERTEXWITHNORMAL, *LPCOLOREDVERTEXWITHNORMAL ;



//
// UNCOLOREDVERTEX
//
//		Used when we've got no color data, and D3D will light the vertices.
//
#define MYFVF_UNCOLOREDVERTEX (D3DFVF_XYZ | D3DFVF_NORMAL | D3DFVF_TEX1)

typedef struct UNCOLOREDVERTEX
{
public:
	float x, y, z ;
    float nx, ny, nz;
    float tu1, tv1;

    UNCOLOREDVERTEX() {} ;
    UNCOLOREDVERTEX(FLOAT __x, FLOAT __y, FLOAT __z,
				FLOAT _nx, FLOAT _ny, FLOAT _nz,
				FLOAT __tu1, FLOAT __tv1)
	{
		x = __x; y = __y; z = __z;
		nx = _nx; ny = _ny; nz = _nz;
		tu1 = __tu1 ; tv1 = __tv1 ;
	}
    UNCOLOREDVERTEX(FLOAT __x, FLOAT __y, FLOAT __z,
				FLOAT __tu1, FLOAT __tv1)
	{
		x = __x; y = __y; z = __z;
		tu1 = __tu1 ; tv1 = __tv1 ;
	}

} UNCOLOREDVERTEX, *LPUNCOLOREDVERTEX ;



//
// COLOREDVERTEX
//
//		Used when we will supply all color data, and D3D will apply no lighting.
//
#define MYFVF_COLOREDVERTEX (D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX1)

typedef struct COLOREDVERTEX
{
public:
	float x, y, z ;
	DWORD color, specular ;
	float tu1, tv1 ;

    COLOREDVERTEX() {} ;
    COLOREDVERTEX(FLOAT __x, FLOAT __y, FLOAT __z, FLOAT __tu1, FLOAT __tv1)
	{
		x = __x; y = __y; z = __z;
		tu1 = __tu1 ; tv1 = __tv1 ;
	}

} COLOREDVERTEX, *LPCOLOREDVERTEX ;



//
// Base render class data: double linked triangle.
//
typedef struct	
{

	UNCOLOREDVERTEX	 Points [3] ;
	BOOL			 bColors ;
	D3DCOLOR		 Colors [3] ;
	BOOL			 bSpecularColors ;
	D3DCOLOR		 SpecularColors [3] ;
	
	void			*pNext ;
	void			*pPrevious ;
	
	unsigned		 ndxTex ;

} X7LT ;

#endif