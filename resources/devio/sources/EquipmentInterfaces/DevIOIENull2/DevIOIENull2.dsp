# Microsoft Developer Studio Project File - Name="DevIOIENull2" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=DevIOIENull2 - Win32 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "DevIOIENull2.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "DevIOIENull2.mak" CFG="DevIOIENull2 - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "DevIOIENull2 - Win32 Release" (based on "Win32 (x86) Application")
!MESSAGE "DevIOIENull2 - Win32 Debug" (based on "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "DevIOIENull2 - Win32 Release"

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
# ADD CPP /nologo /MD /W3 /GX /Zi /O2 /I "..\..\..\include" /I "..\..\..\..\apiric\include" /I "..\..\..\..\vendors\boost" /I "..\..\..\..\secure_nt\include" /D "WIN32" /D "NDEBUG" /D "_CONSOLE" /D "_MBCS" /D "APIRIC" /FR /YX /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x40c /d "NDEBUG"
# ADD RSC /l 0x40c /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /machine:I386
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib servnt.lib devioapi.lib DevioKit.lib /nologo /subsystem:console /debug /machine:I386 /out:"..\..\..\bin\release/DevIOIENull2.exe" /libpath:"..\..\..\..\apiric\lib\release" /libpath:"..\..\..\lib\release"
# SUBTRACT LINK32 /pdb:none

!ELSEIF  "$(CFG)" == "DevIOIENull2 - Win32 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug"
# PROP Intermediate_Dir "Debug"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /YX /FD /GZ /c
# ADD CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /I "..\..\..\..\apiric\include" /I "..\..\..\..\vendors\boost" /I "..\..\..\include" /D "WIN32" /D "_DEBUG" /D "_CONSOLE" /D "_MBCS" /FR /FD /GZ /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x40c /d "_DEBUG"
# ADD RSC /l 0x40c /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /debug /machine:I386 /pdbtype:sept
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib servnt.lib Devioapi.lib DevioKit.lib /nologo /subsystem:console /debug /machine:I386 /out:"..\..\..\bin\debug\DevIOIENull2.exe" /pdbtype:sept /libpath:"..\..\..\..\apiric\lib\debug" /libpath:"..\..\..\lib\debug" /libpath:"..\..\..\..\vendors\boost\lib"
# SUBTRACT LINK32 /pdb:none

!ENDIF 

# Begin Target

# Name "DevIOIENull2 - Win32 Release"
# Name "DevIOIENull2 - Win32 Debug"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=.\Action.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionConnect.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionDisconnect.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionIncomingCall.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionReadData.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionReadHistorical.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionReadWriteData.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionWriteData.cpp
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

SOURCE=.\Error.cpp
# End Source File
# Begin Source File

SOURCE=.\Event.cpp
# End Source File
# Begin Source File

SOURCE=.\EventChannel.cpp
# End Source File
# Begin Source File

SOURCE=.\EventConnect.cpp
# End Source File
# Begin Source File

SOURCE=.\EventManager.cpp
# End Source File
# Begin Source File

SOURCE=.\EventReadHistorical.cpp
# End Source File
# Begin Source File

SOURCE=.\EventReadWriteData.cpp
# End Source File
# Begin Source File

SOURCE=.\EventTimerEquipment.cpp
# End Source File
# Begin Source File

SOURCE=.\EventTimerInterface.cpp
# End Source File
# Begin Source File

SOURCE=.\EventTimerSimulation.cpp
# End Source File
# Begin Source File

SOURCE=.\Interface.cpp
# End Source File
# Begin Source File

SOURCE=.\Main.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=.\Action.h
# End Source File
# Begin Source File

SOURCE=.\ActionConnect.h
# End Source File
# Begin Source File

SOURCE=.\ActionDisconnect.h
# End Source File
# Begin Source File

SOURCE=.\ActionIncomingCall.h
# End Source File
# Begin Source File

SOURCE=.\ActionReadData.h
# End Source File
# Begin Source File

SOURCE=.\ActionReadHistorical.h
# End Source File
# Begin Source File

SOURCE=.\ActionReadWriteData.h
# End Source File
# Begin Source File

SOURCE=.\ActionWriteData.h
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

SOURCE=.\Error.h
# End Source File
# Begin Source File

SOURCE=.\Event.h
# End Source File
# Begin Source File

SOURCE=.\EventChannel.h
# End Source File
# Begin Source File

SOURCE=.\EventConnect.h
# End Source File
# Begin Source File

SOURCE=.\EventManager.h
# End Source File
# Begin Source File

SOURCE=.\EventReadHistorical.h
# End Source File
# Begin Source File

SOURCE=.\EventReadWriteData.h
# End Source File
# Begin Source File

SOURCE=.\EventTimerEquipment.h
# End Source File
# Begin Source File

SOURCE=.\EventTimerInterface.h
# End Source File
# Begin Source File

SOURCE=.\EventTimerSimulation.h
# End Source File
# Begin Source File

SOURCE=.\Interface.h
# End Source File
# End Group
# End Target
# End Project
