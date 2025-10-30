 #define D3D_OVERLOADS

#include <d3d.h>
#include"Cbillboard.h"
#include <d3dtypes.h>
#include ".\D3DFrame\D3DUtil.h"
#include ".\D3DFrame\D3DMath.h"

MGM_Billboard::MGM_Billboard(float Width,float Height,D3DVECTOR pos)
{
AnimationSpeed=0.0;
NumberOfFrames=0;
CurrentFrame=0;
ZeroMemory(TextureX,sizeof(TextureX));
ZeroMemory(TextureY,sizeof(TextureY));
ZeroMemory(&Matrix,sizeof(D3DMATRIX));
Position=pos;

VertexList[0]=D3DLVERTEX(D3DVECTOR(Width,Height,0),RGB_MAKE(255,255,255),0,0.0f,0.0f);
VertexList[1]=D3DLVERTEX(D3DVECTOR(-Width,Height,0),RGB_MAKE(255,255,255),0,1.0f,0.0f);
VertexList[2]=D3DLVERTEX(D3DVECTOR(Width,-Height,0),RGB_MAKE(255,255,255),0,0.0f,1.0f);
VertexList[3]=D3DLVERTEX(D3DVECTOR(-Width,-Height,0),RGB_MAKE(255,255,255),0,1.0f,1.0f);

}







MGM_Billboard::MGM_Billboard(float Width,float Height,D3DVECTOR pos,WORD NumOfFrames,WORD TextureSizeX,WORD TextureSizeY,WORD cols,WORD rows,WORD animspeed)
{
WORD i,t;
ZeroMemory(TextureX,sizeof(TextureX));
ZeroMemory(TextureY,sizeof(TextureY));
ZeroMemory(&Matrix,sizeof(D3DMATRIX));
Position=pos;
CurrentFrame=0;
NumberOfFrames=NumOfFrames;
AnimationCounter=0;
AnimationSpeed=1.0f/(float)animspeed;
WORD counter=0;
 float TileSizeX=TextureSizeX/(float)cols;
 float TileSizeY=TextureSizeY/(float)rows ;
// loop through and calculate texture coordinates
for (i=0;i<rows;i++)
{
 for (t=0;t<cols;t++)
 {
  if (counter<NumberOfFrames)
  {
  	  TextureX[counter][0]=TextureX[counter][2]=(TileSizeX*(float)t)/(float)TextureSizeX;

	  TextureX[counter][1]=TextureX[counter][3]=((TileSizeX*(float)t)+TileSizeX)/(float)TextureSizeX;
  

  TextureY[counter][0]=TextureY[counter][1]=(TileSizeY*(float)i)/(float)TextureSizeY;
  TextureY[counter][2]=TextureY[counter][3]=((TileSizeY*(float)i)+TileSizeY)/(float)TextureSizeY;
  counter++;
  }

 }
}

VertexList[0]=D3DLVERTEX(D3DVECTOR(Width,Height,0),RGB_MAKE(255,255,255),0,TextureX[0][0],TextureY[0][0]);
VertexList[1]=D3DLVERTEX(D3DVECTOR(-Width,Height,0),RGB_MAKE(255,255,255),0,TextureX[0][1],TextureY[0][1]);
VertexList[2]=D3DLVERTEX(D3DVECTOR(Width,-Height,0),RGB_MAKE(255,255,255),0,TextureX[0][2],TextureY[0][2]);
VertexList[3]=D3DLVERTEX(D3DVECTOR(-Width,-Height,0),RGB_MAKE(255,255,255),0,TextureX[0][3],TextureY[0][3]);
}



void MGM_Billboard::RenderBillboardCheap(LPDIRECT3DDEVICE7 lpDevice,double TimeElapsed )
{
 AnimationCounter+=(float)TimeElapsed;

 if	(AnimationCounter>AnimationSpeed)
 {
 CurrentFrame++;
 AnimationCounter=0;
if (CurrentFrame==NumberOfFrames) CurrentFrame=0;

VertexList[0].tu=TextureX[CurrentFrame][0];
VertexList[1].tu=TextureX[CurrentFrame][1];
VertexList[2].tu=TextureX[CurrentFrame][2];
VertexList[3].tu=TextureX[CurrentFrame][3];

VertexList[0].tv=TextureY[CurrentFrame][0];
VertexList[1].tv=TextureY[CurrentFrame][1];
VertexList[2].tv=TextureY[CurrentFrame][2];
VertexList[3].tv=TextureY[CurrentFrame][3];
 }

RenderBillboardCheap(lpDevice);
}



void MGM_Billboard::RenderBillboardCheap(LPDIRECT3DDEVICE7 lpDevice)
{
D3DMATRIX view;
lpDevice->GetTransform(D3DTRANSFORMSTATE_VIEW,&view);

Matrix._11 = -view._11; Matrix._21 = view._12; Matrix._31 = -view._13;
Matrix._12 = -view._21; Matrix._22 = view._22; Matrix._32 = -view._23;
Matrix._13 = -view._31; Matrix._23 = view._32; Matrix._33 = -view._33;

Matrix._41=Position.x;
Matrix._42=Position.y;
Matrix._43=Position.z;

Matrix._14=0.0f;
Matrix._24=0.0f;
Matrix._34=0.0f;
Matrix._44=1.0f;
	
	
lpDevice->SetTransform(D3DTRANSFORMSTATE_WORLD,&Matrix);
lpDevice->DrawPrimitive(D3DPT_TRIANGLESTRIP,D3DFVF_LVERTEX,VertexList,4,NULL); 
}




















void MGM_Billboard::RenderBillboard(LPDIRECT3DDEVICE7 lpDevice,D3DVECTOR  ViewPosition)
{

D3DMATRIX matOldWorld ;

		// save old w. mat.
		lpDevice->GetTransform(D3DTRANSFORMSTATE_WORLD, &matOldWorld) ;

	
D3DVECTOR View = ViewPosition-Position;
View=Normalize(View);
  
D3DVECTOR WorldUp=D3DVECTOR(0.0,1.0,0.0);

float angle=DotProduct(WorldUp,View);
D3DVECTOR Up=WorldUp-angle*View;
Up=Normalize(Up);

D3DVECTOR Right=CrossProduct(Up,View);
  
Matrix._11 = Right.x; Matrix._21 = Up.x; Matrix._31 = View.x;
Matrix._12 = Right.y; Matrix._22 = Up.y; Matrix._32 = View.y;
Matrix._13 = Right.z; Matrix._23 = Up.z; Matrix._33 = View.z;

Matrix._41=Position.x;
Matrix._42=Position.y;
Matrix._43=Position.z;

Matrix._14=0.0f;
Matrix._24=0.0f;
Matrix._34=0.0f;
Matrix._44=1.0f;
  



lpDevice->SetTransform(D3DTRANSFORMSTATE_WORLD,&Matrix);
lpDevice->SetRenderState (D3DRENDERSTATE_ZFUNC,D3DCMP_ALWAYS) ;
lpDevice->DrawPrimitive(D3DPT_TRIANGLESTRIP,D3DFVF_LVERTEX,VertexList,4,NULL); 
lpDevice->SetRenderState (D3DRENDERSTATE_ZFUNC,D3DCMP_LESSEQUAL) ;

	    // restore old w. mat.
		lpDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &matOldWorld) ;

}



void MGM_Billboard::RenderBillboard(LPDIRECT3DDEVICE7 lpDevice,D3DVECTOR ViewPosition,double TimeElapsed)
{


D3DVECTOR WorldUp=D3DVECTOR(0.0,1.0,0.0);
D3DVECTOR View=ViewPosition-Position;
View=Normalize(View) ;

float angle=DotProduct(WorldUp,View);
D3DVECTOR Up=WorldUp-angle*View;
Up=Normalize(Up);

D3DVECTOR Right=CrossProduct(Up,View);

Matrix._11 = Right.x; Matrix._21 = Up.x; Matrix._31 = View.x;
Matrix._12 = Right.y; Matrix._22 = Up.y; Matrix._32 = View.y;
Matrix._13 = Right.z; Matrix._23 = Up.z; Matrix._33 = View.z;

Matrix._41=Position.x;
Matrix._42=Position.y;
Matrix._43=Position.z;

Matrix._14=0.0f;
Matrix._24=0.0f;
Matrix._34=0.0f;
Matrix._44=1.0f;

AnimationCounter+=(float)TimeElapsed;

 if	(AnimationCounter>AnimationSpeed)
 {
 CurrentFrame++;
 AnimationCounter=0;
if (CurrentFrame==NumberOfFrames) CurrentFrame=0;

VertexList[0].tu=TextureX[CurrentFrame][0];
VertexList[1].tu=TextureX[CurrentFrame][1];
VertexList[2].tu=TextureX[CurrentFrame][2];
VertexList[3].tu=TextureX[CurrentFrame][3];

VertexList[0].tv=TextureY[CurrentFrame][0];
VertexList[1].tv=TextureY[CurrentFrame][1];
VertexList[2].tv=TextureY[CurrentFrame][2];
VertexList[3].tv=TextureY[CurrentFrame][3];
 }

lpDevice->SetTransform(D3DTRANSFORMSTATE_WORLD,&Matrix);
lpDevice->DrawPrimitive(D3DPT_TRIANGLESTRIP,D3DFVF_LVERTEX,VertexList,4,NULL); 
}




void MGM_Billboard::RenderBillboardRestrictAxis(LPDIRECT3DDEVICE7 lpDevice,D3DVECTOR ViewPosition,D3DVECTOR Axis,BYTE WhichVector,double TimeElapsed)
{
AnimationCounter+=(float)TimeElapsed;

 if	(AnimationCounter>AnimationSpeed)
 {
 CurrentFrame++;
 AnimationCounter=0;
if (CurrentFrame==NumberOfFrames) CurrentFrame=0;

VertexList[0].tu=TextureX[CurrentFrame][0];
VertexList[1].tu=TextureX[CurrentFrame][1];
VertexList[2].tu=TextureX[CurrentFrame][2];
VertexList[3].tu=TextureX[CurrentFrame][3];

VertexList[0].tv=TextureY[CurrentFrame][0];
VertexList[1].tv=TextureY[CurrentFrame][1];
VertexList[2].tv=TextureY[CurrentFrame][2];
VertexList[3].tv=TextureY[CurrentFrame][3];
 }


RenderBillboardRestrictAxis(lpDevice,ViewPosition,Axis,WhichVector);


}





void MGM_Billboard::RenderBillboardRestrictAxis(LPDIRECT3DDEVICE7 lpDevice,D3DVECTOR ViewPosition,D3DVECTOR Axis,BYTE WhichVector)
{
D3DVECTOR Up,View,Right;
D3DVECTOR TempLookVector=ViewPosition-Position;

if (WhichVector!=BBUpVector && WhichVector!=BBRightVector) return;

if (WhichVector==BBUpVector)
{
Up=Axis;
Right=CrossProduct(Up,TempLookVector);
Right=Normalize (Right)	;
}
else
{
Right=Axis;
Up=CrossProduct(TempLookVector,Right);
Up=Normalize(Up);
}

View=CrossProduct(Up,Right);
View=Normalize(View);


Matrix._11 = Right.x; Matrix._21 = Up.x; Matrix._31 = View.x;
Matrix._12 = Right.y; Matrix._22 = Up.y; Matrix._32 = View.y;
Matrix._13 = Right.z; Matrix._23 = Up.z; Matrix._33 = View.z;

Matrix._41=Position.x;
Matrix._42=Position.y;
Matrix._43=Position.z;

Matrix._14=0.0f;
Matrix._24=0.0f;
Matrix._34=0.0f;
Matrix._44=1.0f;
  



lpDevice->SetTransform(D3DTRANSFORMSTATE_WORLD,&Matrix);
lpDevice->DrawPrimitive(D3DPT_TRIANGLESTRIP,D3DFVF_LVERTEX,VertexList,4,NULL); 



}



















void MGM_Billboard::SetTextureCoords(WORD vertex,float x,float y)
{
if (vertex>3) return; // bogus index!! must between 0-3

VertexList[vertex].tu=x;
VertexList[vertex].tv=y;

TextureX[0][vertex]=x;
TextureY[0][vertex]=y;
}


 void MGM_Billboard::SetTextureCoords(WORD vertex,WORD x,WORD y,WORD TexWidth,WORD TexHeight)
{
if (vertex>3) return; // bogus index!! must between 0-3

TextureX[0][vertex]=VertexList[vertex].tu=((float)x/(float)TexWidth);
TextureY[0][vertex]=VertexList[vertex].tv=((float)y/(float)TexHeight);
}


 void MGM_Billboard::SetTextureCoords(WORD frame,WORD vertex,float x,float y)
{
if (vertex>3) return;  // bogis value
TextureX[frame][vertex]=x;
TextureY[frame][vertex]=y;
}


  void MGM_Billboard::SetTextureCoords(WORD frame,WORD vertex,WORD x,WORD y,WORD TexWidth,WORD TexHeight)
{
if (vertex>3) return; // bogus index!! must between 0-3

TextureX[frame][vertex]=((float) x/(float)TexWidth);
TextureY[frame][vertex]=((float) y/(float)TexHeight);
}
