# Microsoft Developer Studio Project File - Name="DEVIOIETRSII" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Console Application" 0x0103

CFG=DEVIOIETRSII - Win32 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "DEVIOIETRSII.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "DEVIOIETRSII.mak" CFG="DEVIOIETRSII - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "DEVIOIETRSII - Win32 Release" (based on "Win32 (x86) Console Application")
!MESSAGE "DEVIOIETRSII - Win32 Debug" (based on "Win32 (x86) Console Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "DEVIOIETRSII - Win32 Release"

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
# ADD CPP /nologo /MD /W3 /GX /Zi /O2 /I "..\..\..\..\apiric\include" /I "..\..\..\..\vendors\boost" /I "..\..\..\include" /D "WIN32" /D "NDEBUG" /D "_CONSOLE" /D "_MBCS" /FR /FD /c
# SUBTRACT CPP /YX
# ADD BASE RSC /l 0x40c /d "NDEBUG"
# ADD RSC /l 0x40c /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:console /machine:I386
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib servnt.lib Devioapi.lib DevioKit.lib /nologo /subsystem:console /debug /machine:I386 /out:"..\..\..\bin\Release\DEVIOIETRSII.exe" /libpath:"..\..\..\..\apiric\lib\release" /libpath:"..\..\..\lib\release" /libpath:"..\..\..\..\vendors\boost\lib"

!ELSEIF  "$(CFG)" == "DEVIOIETRSII - Win32 Debug"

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
# ADD CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /I "..\..\..\..\apiric\include" /I "..\..\..\..\vendors\boost" /I "..\..\..\include" /D "WIN32" /D "_DEBUG" /D "_CONSOLE" /D "_MBCS" /FR /FD /GZ /c
# SUBTRACT CPP /YX
# ADD BASE RSC /l 0x40c /d "_DEBUG"
# ADD RSC /l 0x40c /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:console /debug /machine:I386 /pdbtype:sept
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib servnt.lib Devioapi.lib DevioKit.lib /nologo /subsystem:console /debug /machine:I386 /out:"..\..\..\bin\debug\DEVIOIETRSII.exe" /pdbtype:sept /libpath:"..\..\..\..\apiric\lib\debug" /libpath:"..\..\..\lib\debug" /libpath:"..\..\..\..\vendors\boost\lib"

!ENDIF 

# Begin Target

# Name "DEVIOIETRSII - Win32 Release"
# Name "DEVIOIETRSII - Win32 Debug"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=.\Action.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionAcces.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionAcquis.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionCommutTrsII.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionConnect.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionDate.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionDisconnect.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionDiscovery.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionERess.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionEtat.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionEven.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionIdent.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionJ.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionPB.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionPE.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionReadData.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionReadDataWit.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionReadDayTime.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionReadFile.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionReadHistorical.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionReadPlanning.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionReadWriteData.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionReadWriteFile.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionRef.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionRess.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionRessL.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionT.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionTime.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionTP.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionTrace.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionTRSII.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionWriteData.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionWriteDayTime.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionWriteFile.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionWritePlanning.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionWritePlanningClip.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionWritePlanningEasy.cpp
# End Source File
# Begin Source File

SOURCE=.\CreateTrame.cpp
# End Source File
# Begin Source File

SOURCE=.\Data.cpp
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

SOURCE=.\EventDiscovery.cpp
# End Source File
# Begin Source File

SOURCE=.\EventIncomingCall.cpp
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

SOURCE=.\EventReadWriteDayTime.cpp
# End Source File
# Begin Source File

SOURCE=.\EventReadWriteFile.cpp
# End Source File
# Begin Source File

SOURCE=.\EventRetry.cpp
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

SOURCE=.\Send.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=.\Action.h
# End Source File
# Begin Source File

SOURCE=.\ActionAcces.h
# End Source File
# Begin Source File

SOURCE=.\ActionAcquis.h
# End Source File
# Begin Source File

SOURCE=.\ActionCommutTrsII.h
# End Source File
# Begin Source File

SOURCE=.\ActionConnect.h
# End Source File
# Begin Source File

SOURCE=.\ActionDate.h
# End Source File
# Begin Source File

SOURCE=.\ActionDisconnect.h
# End Source File
# Begin Source File

SOURCE=.\ActionDiscovery.h
# End Source File
# Begin Source File

SOURCE=.\ActionEress.h
# End Source File
# Begin Source File

SOURCE=.\ActionEtat.h
# End Source File
# Begin Source File

SOURCE=.\ActionEven.h
# End Source File
# Begin Source File

SOURCE=.\ActionIdent.h
# End Source File
# Begin Source File

SOURCE=.\ActionJ.h
# End Source File
# Begin Source File

SOURCE=.\ActionPB.h
# End Source File
# Begin Source File

SOURCE=.\ActionPE.h
# End Source File
# Begin Source File

SOURCE=.\ActionReadData.h
# End Source File
# Begin Source File

SOURCE=.\ActionReadDataWit.h
# End Source File
# Begin Source File

SOURCE=.\ActionReadDayTime.h
# End Source File
# Begin Source File

SOURCE=.\ActionReadFile.h
# End Source File
# Begin Source File

SOURCE=.\ActionReadHistorical.h
# End Source File
# Begin Source File

SOURCE=.\ActionReadPlanning.h
# End Source File
# Begin Source File

SOURCE=.\ActionReadWriteData.h
# End Source File
# Begin Source File

SOURCE=.\ActionReadWriteFile.h
# End Source File
# Begin Source File

SOURCE=.\ActionRef.h
# End Source File
# Begin Source File

SOURCE=.\ActionRess.h
# End Source File
# Begin Source File

SOURCE=.\ActionRessL.h
# End Source File
# Begin Source File

SOURCE=.\ActionT.h
# End Source File
# Begin Source File

SOURCE=.\ActionTime.h
# End Source File
# Begin Source File

SOURCE=.\ActionTP.h
# End Source File
# Begin Source File

SOURCE=.\ActionTrace.h
# End Source File
# Begin Source File

SOURCE=.\ActionTRSII.h
# End Source File
# Begin Source File

SOURCE=.\ActionWriteData.h
# End Source File
# Begin Source File

SOURCE=.\ActionWriteDayTime.h
# End Source File
# Begin Source File

SOURCE=.\ActionWriteFile.h
# End Source File
# Begin Source File

SOURCE=.\ActionWritePlanning.h
# End Source File
# Begin Source File

SOURCE=.\ActionWritePlanningClip.h
# End Source File
# Begin Source File

SOURCE=.\ActionWritePlanningEasy.h
# End Source File
# Begin Source File

SOURCE=.\AdressTrsii.h
# End Source File
# Begin Source File

SOURCE=.\CreateTrame.h
# End Source File
# Begin Source File

SOURCE=.\Data.h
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

SOURCE=.\error.h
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

SOURCE=.\EventDiscovery.h
# End Source File
# Begin Source File

SOURCE=.\EventIncomingCall.h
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

SOURCE=.\EventReadWriteDayTime.h
# End Source File
# Begin Source File

SOURCE=.\EventReadWriteFile.h
# End Source File
# Begin Source File

SOURCE=.\EventRetry.h
# End Source File
# Begin Source File

SOURCE=.\EventTimerEquipment.h
# End Source File
# Begin Source File

SOURCE=.\interface.h
# End Source File
# Begin Source File

SOURCE=.\PlanningData.h
# End Source File
# Begin Source File

SOURCE=.\Send.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe"
# End Group
# End Target
# End Project
