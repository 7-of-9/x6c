# Microsoft Developer Studio Project File - Name="x5" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=x5 - Win32 Release
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "x6.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "x6.mak" CFG="x5 - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "x5 - Win32 Release" (based on "Win32 (x86) Application")
!MESSAGE "x5 - Win32 Debug" (based on "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "x5 - Win32 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /YX /FD /c
# ADD CPP /nologo /MD /W3 /O2 /Op /Ob2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /FR /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x809 /d "NDEBUG"
# ADD RSC /l 0x809 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /machine:I386
# ADD LINK32 dsound.lib vfw32.lib dxguid.lib ddraw.lib winmm.lib d3dim.lib d3dxof.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /profile /map /debug /debugtype:both /machine:I386 /libpath:"f:\mssdk\lib" /libpath:"d:\x5\dxf_lib"

!ELSEIF  "$(CFG)" == "x5 - Win32 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "x5___Win32_Debug"
# PROP BASE Intermediate_Dir "x5___Win32_Debug"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "x5___Win32_Debug"
# PROP Intermediate_Dir "x5___Win32_Debug"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /GR /GX /Ox /Ot /Oa /Ow /Og /Oi /Op /Ob2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /FR /FD /c
# ADD CPP /nologo /W3 /GR /GX /ZI /Od /Ob0 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /FR /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x809 /d "NDEBUG"
# ADD RSC /l 0x809 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 dsound.lib vfw32.lib advapi32.lib dxguid.lib ddraw.lib kernel32.lib user32.lib gdi32.lib winmm.lib advapi32.lib dxguid.lib ddraw.lib kernel32.lib user32.lib gdi32.lib winmm.lib advapi32.lib dxguid.lib ddraw.lib kernel32.lib user32.lib gdi32.lib winmm.lib dxguid.lib winmm.lib ddraw.lib d3dim.lib d3dxof.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib /nologo /subsystem:windows /profile /map /debug /debugtype:both /machine:I386 /libpath:"f:\mssdk\lib" /libpath:"d:\x5\dxf_lib"
# ADD LINK32 dsound.lib vfw32.lib advapi32.lib dxguid.lib ddraw.lib kernel32.lib user32.lib gdi32.lib winmm.lib advapi32.lib dxguid.lib ddraw.lib kernel32.lib user32.lib gdi32.lib winmm.lib advapi32.lib dxguid.lib ddraw.lib kernel32.lib user32.lib gdi32.lib winmm.lib dxguid.lib winmm.lib ddraw.lib d3dim.lib d3dxof.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib /nologo /subsystem:windows /profile /map /debug /debugtype:both /machine:I386 /libpath:"f:\mssdk\lib" /libpath:"d:\x5\dxf_lib"

!ENDIF 

# Begin Target

# Name "x5 - Win32 Release"
# Name "x5 - Win32 Debug"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=.\CBillBoard.cpp
# End Source File
# Begin Source File

SOURCE=.\CFighter.cpp
# End Source File
# Begin Source File

SOURCE=.\CGDIFonts.cpp
# End Source File
# Begin Source File

SOURCE=.\CGround.cpp
# End Source File
# Begin Source File

SOURCE=.\CLCDDigits.cpp
# End Source File
# Begin Source File

SOURCE=.\CMissile.cpp
# End Source File
# Begin Source File

SOURCE=.\CollisionDetectorA.cpp
# End Source File
# Begin Source File

SOURCE=.\CRegistry.cpp
# End Source File
# Begin Source File

SOURCE=.\CRenderObject.cpp
# End Source File
# Begin Source File

SOURCE=.\CSkyDome.cpp
# End Source File
# Begin Source File

SOURCE=.\CTextures.cpp
# End Source File
# Begin Source File

SOURCE=.\CThread.cpp
# End Source File
# Begin Source File

SOURCE=.\CTrack.cpp
# End Source File
# Begin Source File

SOURCE=.\CTrackObject.cpp
# End Source File
# Begin Source File

SOURCE=.\ddutil.cpp
# End Source File
# Begin Source File

SOURCE=.\FastMath.cpp
# End Source File
# Begin Source File

SOURCE=.\playsound.cpp
# End Source File
# Begin Source File

SOURCE=.\wavread.cpp
# End Source File
# Begin Source File

SOURCE=.\winmain.rc
# End Source File
# Begin Source File

SOURCE=.\x4_utils.cpp
# End Source File
# Begin Source File

SOURCE=.\x6.cpp

!IF  "$(CFG)" == "x5 - Win32 Release"

# ADD CPP /ZI /Od /Ob0

!ELSEIF  "$(CFG)" == "x5 - Win32 Debug"

!ENDIF 

# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=.\CBillBoard.h
# End Source File
# Begin Source File

SOURCE=.\CFighter.h
# End Source File
# Begin Source File

SOURCE=.\CGDIFonts.h
# End Source File
# Begin Source File

SOURCE=.\CGround.h
# End Source File
# Begin Source File

SOURCE=.\CLCDDigits.h
# End Source File
# Begin Source File

SOURCE=.\CMissile.h
# End Source File
# Begin Source File

SOURCE=.\CollisionDetectorA.h
# End Source File
# Begin Source File

SOURCE=.\CRegistry.h
# End Source File
# Begin Source File

SOURCE=.\CRenderObject.h
# End Source File
# Begin Source File

SOURCE=.\CSkyDome.h
# End Source File
# Begin Source File

SOURCE=.\CTextures.h
# End Source File
# Begin Source File

SOURCE=.\CThread.h
# End Source File
# Begin Source File

SOURCE=.\CTrack.h
# End Source File
# Begin Source File

SOURCE=.\CTrackObject.h
# End Source File
# Begin Source File

SOURCE=.\ddutil.h
# End Source File
# Begin Source File

SOURCE=.\playsound.h
# End Source File
# Begin Source File

SOURCE=.\resource.h
# End Source File
# Begin Source File

SOURCE=.\tex.h
# End Source File
# Begin Source File

SOURCE=.\wavread.h
# End Source File
# Begin Source File

SOURCE=.\x4_primitives.h
# End Source File
# Begin Source File

SOURCE=.\x4_utils.h
# End Source File
# Begin Source File

SOURCE=.\x6.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe"
# Begin Source File

SOURCE=.\bitmap1.bmp
# End Source File
# Begin Source File

SOURCE=.\directx.ico
# End Source File
# End Group
# Begin Group "D3DFramework"

# PROP Default_Filter ""
# Begin Group "Source"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\D3DFrame\d3dapp.cpp
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\d3denum.cpp
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\d3dfile.cpp
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\d3dframe.cpp
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\d3dmath.cpp
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\d3dtextr.cpp
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\d3dutil.cpp
# End Source File
# End Group
# Begin Group "Headers"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\D3DFrame\d3d.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\d3dapp.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\d3dcaps.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\d3denum.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\d3dfile.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\d3dframe.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\d3dmath.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\d3dres.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\d3drm.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\d3drmdef.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\d3drmobj.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\d3drmwin.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\d3dtextr.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\d3dtypes.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\d3dutil.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\d3dx.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\d3dxcore.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\d3dxerr.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\d3dxmath.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\d3dxsprite.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\ddraw.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\dinput.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\dinputd.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\dls1.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\dls2.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\dmdls.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\dmerror.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\dmksctrl.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\dmusbuff.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\dmusicc.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\dmusicf.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\dmusici.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\dplay.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\dplobby.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\dsetup.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\dsound.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\dvp.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\dxfile.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\MATH.H
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\multimon.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\rmxfguid.h
# End Source File
# Begin Source File

SOURCE=.\D3DFrame\rmxftmpl.h
# End Source File
# End Group
# End Group
# End Target
# End Project
