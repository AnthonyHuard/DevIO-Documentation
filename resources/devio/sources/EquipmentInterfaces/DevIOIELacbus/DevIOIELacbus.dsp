# Microsoft Developer Studio Project File - Name="DevIOIELacbus" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Console Application" 0x0103

CFG=DevIOIELacbus - Win32 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "DevIOIELacbus.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "DevIOIELacbus.mak" CFG="DevIOIELacbus - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "DevIOIELacbus - Win32 Release" (based on "Win32 (x86) Console Application")
!MESSAGE "DevIOIELacbus - Win32 Debug" (based on "Win32 (x86) Console Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "DevIOIELacbus - Win32 Release"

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
# ADD BASE CPP /nologo /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_CONSOLE" /D "_MBCS" /YX /FD /c
# ADD CPP /nologo /MD /W3 /GX /Zi /O2 /I "..\..\..\..\apiric\include" /I "..\..\..\..\vendors\libxml2-2.7.8.win32\include" /I "..\..\..\..\vendors\iconv-1.9.2.win32\include" /I "..\..\..\..\vendors\boost" /I "..\..\..\include" /I ".." /I "..\DevIOIEDLLModbus\include_commun" /D "WIN32" /D "NDEBUG" /D "_CONSOLE" /D "_MBCS" /D "BOOST_REGEX_DYN_LINK" /FD /c
# SUBTRACT CPP /YX
# ADD BASE RSC /l 0x40c /d "NDEBUG"
# ADD RSC /l 0x40c /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:console /machine:I386
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib ws2_32.lib servnt.lib Devioapi.lib DevioKit.lib /nologo /subsystem:console /debug /machine:I386 /out:"..\..\..\bin\release\DevIOIELacbus.exe" /libpath:"..\..\..\..\apiric\lib\release" /libpath:"..\..\..\lib\release" /libpath:"..\..\..\..\vendors\boost\lib"
# SUBTRACT LINK32 /pdb:none

!ELSEIF  "$(CFG)" == "DevIOIELacbus - Win32 Debug"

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
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_CONSOLE" /D "_MBCS" /YX /FD /GZ /c
# ADD CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /I "..\..\..\..\apiric\include" /I "..\..\..\..\vendors\libxml2-2.7.8.win32\include" /I "..\..\..\..\vendors\iconv-1.9.2.win32\include" /I "..\..\..\..\vendors\boost" /I "..\..\..\include" /I ".." /I "..\DevIOIEDLLModbus\include_commun" /D "WIN32" /D "_DEBUG" /D "_CONSOLE" /D "_MBCS" /D "BOOST_REGEX_DYN_LINK" /FR /FD /GZ /Zm1000 /c
# ADD BASE RSC /l 0x40c /d "_DEBUG"
# ADD RSC /l 0x40c /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:console /debug /machine:I386 /pdbtype:sept
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib ws2_32.lib servnt.lib Devioapi.lib DevioKit.lib /nologo /subsystem:console /debug /machine:I386 /out:"..\..\..\bin\debug\DevIOIELacbus.exe" /pdbtype:sept /libpath:"..\..\..\..\apiric\lib\debug" /libpath:"..\..\..\lib\debug" /libpath:"..\..\..\..\vendors\boost\lib"
# SUBTRACT LINK32 /pdb:none /incremental:no

!ENDIF 

# Begin Target

# Name "DevIOIELacbus - Win32 Release"
# Name "DevIOIELacbus - Win32 Debug"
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

SOURCE=.\ActionDiscoveryLacbus.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionDiscoverySofbus.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionGetControlTable.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionIncomingAlarm.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionIncomingCallLacbus.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionIncomingCallSofbus.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionReadBadges.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionReadData.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionReadExploitParam.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionReadFile.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionReadHistorical.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionReadModbus.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionReadPlanning.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionReadUI.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionReadWriteData.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionReadWriteFile.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionSendUI.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionSendUI_F.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionWriteBadges.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionWriteData.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionWriteFile.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionWritePlanning.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionWriteUI_C_blockA.cpp
# End Source File
# Begin Source File

SOURCE=.\ControlTable.cpp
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

SOURCE=.\EventDiscovery.cpp
# End Source File
# Begin Source File

SOURCE=.\EventManager.cpp
# End Source File
# Begin Source File

SOURCE=.\EventModbus.cpp
# End Source File
# Begin Source File

SOURCE=.\EventReadHistorical.cpp
# End Source File
# Begin Source File

SOURCE=.\EventReadWriteData.cpp
# End Source File
# Begin Source File

SOURCE=.\EventReadWriteFile.cpp
# End Source File
# Begin Source File

SOURCE=.\EventTimerEquipment.cpp
# End Source File
# Begin Source File

SOURCE=.\Interface.cpp
# End Source File
# Begin Source File

SOURCE=.\Main.cpp
# End Source File
# Begin Source File

SOURCE=.\ModbusSender.cpp
# End Source File
# Begin Source File

SOURCE=.\PlanningDataV2.cpp
# End Source File
# Begin Source File

SOURCE=.\UIParser.cpp
# End Source File
# Begin Source File

SOURCE=.\UISerializer.cpp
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

SOURCE=.\ActionDiscoveryLacbus.h
# End Source File
# Begin Source File

SOURCE=.\ActionDiscoverySofbus.h
# End Source File
# Begin Source File

SOURCE=.\ActionGetControlTable.h
# End Source File
# Begin Source File

SOURCE=.\ActionIncomingAlarm.h
# End Source File
# Begin Source File

SOURCE=.\ActionIncomingCallLacbus.h
# End Source File
# Begin Source File

SOURCE=.\ActionIncomingCallSofbus.h
# End Source File
# Begin Source File

SOURCE=.\ActionReadBadges.h
# End Source File
# Begin Source File

SOURCE=.\ActionReadData.h
# End Source File
# Begin Source File

SOURCE=.\ActionReadExploitParam.h
# End Source File
# Begin Source File

SOURCE=.\ActionReadFile.h
# End Source File
# Begin Source File

SOURCE=.\ActionReadHistorical.h
# End Source File
# Begin Source File

SOURCE=.\ActionReadModbus.h
# End Source File
# Begin Source File

SOURCE=.\ActionReadPlanning.h
# End Source File
# Begin Source File

SOURCE=.\ActionReadUI.h
# End Source File
# Begin Source File

SOURCE=.\ActionReadUI_P.h
# End Source File
# Begin Source File

SOURCE=.\ActionReadUI_PL.h
# End Source File
# Begin Source File

SOURCE=.\ActionReadWriteData.h
# End Source File
# Begin Source File

SOURCE=.\ActionReadWriteFile.h
# End Source File
# Begin Source File

SOURCE=.\ActionSendUI.h
# End Source File
# Begin Source File

SOURCE=.\ActionSendUI_F.h
# End Source File
# Begin Source File

SOURCE=.\ActionWriteBadges.h
# End Source File
# Begin Source File

SOURCE=.\ActionWriteData.h
# End Source File
# Begin Source File

SOURCE=.\ActionWriteFile.h
# End Source File
# Begin Source File

SOURCE=.\ActionWritePlanning.h
# End Source File
# Begin Source File

SOURCE=.\ActionWriteUI_C_blockA.h
# End Source File
# Begin Source File

SOURCE=.\ControlTable.h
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

SOURCE=.\EventConnect.h
# End Source File
# Begin Source File

SOURCE=.\EventDiscovery.h
# End Source File
# Begin Source File

SOURCE=.\EventManager.h
# End Source File
# Begin Source File

SOURCE=.\EventModbus.h
# End Source File
# Begin Source File

SOURCE=.\EventReadHistorical.h
# End Source File
# Begin Source File

SOURCE=.\EventReadWriteData.h
# End Source File
# Begin Source File

SOURCE=.\EventReadWriteFile.h
# End Source File
# Begin Source File

SOURCE=.\EventTimerEquipment.h
# End Source File
# Begin Source File

SOURCE=.\Interface.h
# End Source File
# Begin Source File

SOURCE=.\ModbusSender.h
# End Source File
# Begin Source File

SOURCE=.\PlanningData.h
# End Source File
# Begin Source File

SOURCE=.\PlanningDataV2.h
# End Source File
# Begin Source File

SOURCE=.\UIParser.h
# End Source File
# Begin Source File

SOURCE=.\UISerializer.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe"
# End Group
# Begin Source File

SOURCE="..\..\..\..\vendors\libxml2-2.7.8.win32\lib\libxml2.lib"
# End Source File
# End Target
# End Project
