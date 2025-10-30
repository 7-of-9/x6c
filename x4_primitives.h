#ifdef PRIMITIVES
#else

#define PRIMITIVES

//#include "d3dtypes.h"

typedef struct	// base linked-list polygon; 1 triangle.
{

	D3DVERTEX	 Points [3] ;
	BOOL		 bColors ;
	D3DCOLOR	 Colors [3] ;
	BOOL		 bSpecularColors ;
	D3DCOLOR	 SpecularColors [3] ;
	
	void	*pNext ;
	void	*pPrevious ;
	
	unsigned ndxTex ;
	
	int		 flag ;
	
	BOOL	 bIncludeInCDNet ;

} x4lt ;

// heavyweight vertex format for unlit, colored content
#define MYFVF_HWVERTEX ( D3DFVF_XYZ | D3DFVF_NORMAL | D3DFVF_DIFFUSE | D3DFVF_TEX1 )
typedef struct _MYHWVERTEX {
    D3DVALUE     x;             
    D3DVALUE     y;
    D3DVALUE     z;
    D3DVALUE     nx;            
    D3DVALUE     ny;
    D3DVALUE     nz;
    D3DCOLOR     color;         
    D3DVALUE     tu;            
    D3DVALUE     tv;
    _MYHWVERTEX() { }
    _MYHWVERTEX(const D3DVECTOR& v, const D3DVECTOR& n, float _tu, float _tv, D3DCOLOR _color)
    {
		x = v.x; y = v.y; z = v.z;
	    nx = n.x; ny = n.y; nz = n.z;
        tu = _tu; tv = _tv;
        color = _color;
	}
} MYHWVERTEX, *LPMYHWVERTEX;





#endif