

#include <ddraw.h>					
#include <d3d.h>
#include <d3dtypes.h>



#define BBUpVector 0
#define BBRightVector 1



class MGM_Billboard
{

public:
	D3DLVERTEX VertexList[4];
	D3DMATRIX Matrix;
	D3DVECTOR Position;
	float TextureX[50][4];
	float TextureY[50][4];

	
	WORD NumberOfFrames;
	WORD CurrentFrame;
	float AnimationCounter;
	float AnimationSpeed;



	MGM_Billboard(float Width,float Height,D3DVECTOR pos);
	MGM_Billboard(float Width,float Height,D3DVECTOR pos,WORD NumOfFrames,WORD TextureSizeX,WORD TextureSizeY,WORD cols,WORD rows,WORD animspeed);


// 3 Different types of rendering functions each generating the Billboard Matrix Differently	

   void RenderBillboard(LPDIRECT3DDEVICE7 lpDevice,D3DVECTOR  ViewPosition);
   void RenderBillboard(LPDIRECT3DDEVICE7 lpDevice,D3DVECTOR  ViewPosition,double TimeElapsed);
   
   void RenderBillboardCheap(LPDIRECT3DDEVICE7 lpDevice) ;
   void RenderBillboardCheap(LPDIRECT3DDEVICE7 lpDevice,double TimeElapsed);
   
   void RenderBillboardRestrictAxis(LPDIRECT3DDEVICE7 lpDevice,D3DVECTOR ViewPosition,D3DVECTOR Axis,BYTE WhichVector) ;
   void RenderBillboardRestrictAxis(LPDIRECT3DDEVICE7 lpDevice,D3DVECTOR ViewPosition,D3DVECTOR Axis,BYTE WhichVector,double TimeElapsed)  ;

   
	   
	   
	   
	   void SetTextureCoords(WORD vertex,float x,float y);
   void SetTextureCoords(WORD vertex,WORD x,WORD y,WORD TexWidth,WORD TexHeight);
   void SetTextureCoords(WORD frame,WORD vertex,WORD x,WORD y,WORD TexWidth,WORD TexHeight);
   void SetTextureCoords(WORD frame,WORD vertex,float x,float y);





};




