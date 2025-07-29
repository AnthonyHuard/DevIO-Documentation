# Microsoft Developer Studio Project File - Name="DevIOIESincom" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Dynamic-Link Library" 0x0102

CFG=DevIOIESincom - Win32 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "DevIOIESincom.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "DevIOIESincom.mak" CFG="DevIOIESincom - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "DevIOIESincom - Win32 Debug" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "DevIOIESincom - Win32 Release" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "DevIOIESincom - Win32 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "../../../lib/winnt-msvc60"
# PROP Intermediate_Dir "Debug"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MTd /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "SINCOMIMPL_EXPORTS" /YX /FD /GZ /c
# ADD CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /I "..\..\..\..\apiric\include" /I "..\..\..\..\vendors\boost" /I "..\..\..\include" /I "..\..\..\..\vendors\curl-7.45.0-win32\include" /D "WIN32" /D "_DEBUG" /D "_CONSOLE" /D "_MBCS" /D "BOOST_REGEX_DYN_LINK" /FR /FD /GZ /c
# SUBTRACT CPP /YX
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x40c /d "_DEBUG"
# ADD RSC /l 0x40c /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo /o"Debug/DevIOIESincom.bsc"
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /debug /machine:I386 /pdbtype:sept
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib Ws2_32.lib Rpcrt4.lib servnt.lib Devioapi.lib DevioKit.lib libcurl.lib /nologo /subsystem:console /pdb:"Debug/DevIOIESincom.pdb" /debug /machine:I386 /out:"..\..\..\bin\debug\DevIOIESincom.exe" /pdbtype:sept /libpath:"..\..\..\..\apiric\lib\debug" /libpath:"..\..\..\lib\debug" /libpath:"..\..\..\..\vendors\boost\lib" /libpath:"..\..\..\..\vendors\curl-7.45.0-win32\lib"
# SUBTRACT LINK32 /pdb:none

!ELSEIF  "$(CFG)" == "DevIOIESincom - Win32 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "../../../lib/winnt-msvc60"
# PROP Intermediate_Dir "Release"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MT /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "SINCOMIMPL_EXPORTS" /YX /FD /c
# ADD CPP /nologo /MD /W3 /GX /Zi /O2 /I "..\..\..\..\apiric\include" /I "..\..\..\..\vendors\boost" /I "..\..\..\..\vendors\curl-7.45.0-win32\include" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "RW_NO_STL" /D "RW_COMPILE_INSTANTIATE" /D "_RWTOOLSDLL" /D "NOMINMAX" /D "TECH_TRACE_ACTIVE" /D "TECH_TRACE_DYNAMIQUE" /D "__WIN32__" /D "__x86__" /D __OSVERSION__=4 /D "TECH_BUILD_SINCOMIMPL" /D "OMNIORB2" /D "NO_ALLOCBUF_BUG" /FR /YX /FD /I "..\..\..\include" /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x40c /d "NDEBUG"
# ADD RSC /l 0x40c /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo /o"Release/DevIOIESincom.bsc"
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /machine:I386
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib Ws2_32.lib Rpcrt4.lib servnt.lib Devioapi.lib DevioKit.lib libcurl.lib /nologo /subsystem:console /pdb:"Release/DevIOIESincom.pdb" /debug /machine:I386 /out:"..\..\..\bin\Release\DevIOIESincom.exe" /libpath:"..\..\..\..\apiric\lib\release" /libpath:"..\..\..\lib\release" /libpath:"..\..\..\..\vendors\boost\lib" /libpath:"..\..\..\..\vendors\curl-7.45.0-win32\lib" /IGNORE:4089
# SUBTRACT LINK32 /pdb:none

!ENDIF 

# Begin Target

# Name "DevIOIESincom - Win32 Debug"
# Name "DevIOIESincom - Win32 Release"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c"
# Begin Source File

SOURCE=.\Action.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionConnect.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionDeleteFile.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionDisconnect.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionFtpProcess.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionReadData.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionReadFile.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionReadWriteData.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionReadWriteFile.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionRpc.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionWriteData.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionWriteFile.cpp
# End Source File
# Begin Source File

SOURCE=.\Equipment.cpp
# End Source File
# Begin Source File

SOURCE=.\EquipmentId.cpp
# End Source File
# Begin Source File

SOURCE=.\Equipments.cpp
# End Source File
# Begin Source File

SOURCE=.\Event.cpp
# End Source File
# Begin Source File

SOURCE=.\EventConnect.cpp
# End Source File
# Begin Source File

SOURCE=.\EventManager.cpp
# End Source File
# Begin Source File

SOURCE=.\EventReadWriteData.cpp
# End Source File
# Begin Source File

SOURCE=.\EventReadWriteFile.cpp
# End Source File
# Begin Source File

SOURCE=.\EventRpc.cpp
# End Source File
# Begin Source File

SOURCE=.\EventRpcComplete.cpp
# End Source File
# Begin Source File

SOURCE=.\EventTimerEquipment.cpp
# End Source File
# Begin Source File

SOURCE=.\Interface.cpp
# End Source File
# Begin Source File

SOURCE=.\Login.cpp
# End Source File
# Begin Source File

SOURCE=.\Main.cpp
# End Source File
# Begin Source File

SOURCE=.\Rpc.cpp
# End Source File
# Begin Source File

SOURCE=.\RpcHost.cpp
# End Source File
# Begin Source File

SOURCE=.\RpcMachine.cpp
# End Source File
# Begin Source File

SOURCE=schost_s.c
# End Source File
# Begin Source File

SOURCE=.\SoftwareVersion.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "hpp;h"
# Begin Source File

SOURCE=.\Action.h
# End Source File
# Begin Source File

SOURCE=.\ActionConnect.h
# End Source File
# Begin Source File

SOURCE=.\ActionDeleteFile.h
# End Source File
# Begin Source File

SOURCE=.\ActionDisconnect.h
# End Source File
# Begin Source File

SOURCE=.\ActionFtpProcess.h
# End Source File
# Begin Source File

SOURCE=.\ActionReadData.h
# End Source File
# Begin Source File

SOURCE=.\ActionReadFile.h
# End Source File
# Begin Source File

SOURCE=.\ActionReadWriteData.h
# End Source File
# Begin Source File

SOURCE=.\ActionReadWriteFile.h
# End Source File
# Begin Source File

SOURCE=.\ActionRpc.h
# End Source File
# Begin Source File

SOURCE=.\ActionWriteData.h
# End Source File
# Begin Source File

SOURCE=.\ActionWriteFile.h
# End Source File
# Begin Source File

SOURCE=.\Equipment.h
# End Source File
# Begin Source File

SOURCE=.\EquipmentId.h
# End Source File
# Begin Source File

SOURCE=.\Equipments.h
# End Source File
# Begin Source File

SOURCE=.\Event.h
# End Source File
# Begin Source File

SOURCE=.\EventConnect.h
# End Source File
# Begin Source File

SOURCE=.\EventFtpReadWrite.h
# End Source File
# Begin Source File

SOURCE=.\EventManager.h
# End Source File
# Begin Source File

SOURCE=.\EventReadWriteData.h
# End Source File
# Begin Source File

SOURCE=.\EventReadWriteFile.h
# End Source File
# Begin Source File

SOURCE=.\EventRpc.h
# End Source File
# Begin Source File

SOURCE=.\EventRpcComplete.h
# End Source File
# Begin Source File

SOURCE=.\EventTimerEquipment.h
# End Source File
# Begin Source File

SOURCE=.\Interface.h
# End Source File
# Begin Source File

SOURCE=.\Login.h
# End Source File
# Begin Source File

SOURCE=.\RpcHost.h
# End Source File
# Begin Source File

SOURCE=.\RpcMachine.h
# End Source File
# Begin Source File

SOURCE=.\RpcResult.h
# End Source File
# Begin Source File

SOURCE=.\SoftwareVersion.h
# End Source File
# End Group
# Begin Group "Interface Files"

# PROP Default_Filter "*.idl;*.acf"
# Begin Source File

SOURCE=schost.acf
# End Source File
# Begin Source File

SOURCE=schost.idl

!IF  "$(CFG)" == "DevIOIESincom - Win32 Debug"

# PROP Ignore_Default_Tool 1
# Begin Custom Build - MIDL
InputPath=schost.idl
InputName=schost

BuildCmds= \
	midl /nologo /osf /Os /out . /client none /acf $(InputName).acf $(InputName).idl

"$(InputName).h" : $(SOURCE) "$(INTDIR)" "$(OUTDIR)"
   $(BuildCmds)

"$(InputName)_s.c" : $(SOURCE) "$(INTDIR)" "$(OUTDIR)"
   $(BuildCmds)
# End Custom Build

!ELSEIF  "$(CFG)" == "DevIOIESincom - Win32 Release"

# PROP Ignore_Default_Tool 1
# Begin Custom Build - MIDL
InputPath=schost.idl
InputName=schost

BuildCmds= \
	midl /nologo /osf /Os /out . /client none /acf $(InputName).acf $(InputName).idl

"$(InputName).h" : $(SOURCE) "$(INTDIR)" "$(OUTDIR)"
   $(BuildCmds)

"$(InputName)_s.c" : $(SOURCE) "$(INTDIR)" "$(OUTDIR)"
   $(BuildCmds)
# End Custom Build

!ENDIF 

# End Source File
# End Group
# End Target
# End Project
