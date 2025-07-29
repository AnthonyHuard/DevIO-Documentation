# Microsoft Developer Studio Project File - Name="DevIOIEModbus" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Console Application" 0x0103

CFG=DevIOIEModbus - Win32 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "DevIOIEModbus.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "DevIOIEModbus.mak" CFG="DevIOIEModbus - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "DevIOIEModbus - Win32 Release" (based on "Win32 (x86) Console Application")
!MESSAGE "DevIOIEModbus - Win32 Debug" (based on "Win32 (x86) Console Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "DevIOIEModbus - Win32 Release"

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
# ADD CPP /nologo /MD /W3 /GX /Zi /O2 /I "..\..\..\..\apiric\include" /I "..\..\..\include" /I "..\DevIOIEDLLModbus\include_commun" /I "..\..\..\..\vendors\boost" /I "..\..\..\..\vendors\curl\include" /D "WIN32" /D "NDEBUG" /D "_CONSOLE" /D "_MBCS" /FD /c
# SUBTRACT CPP /YX
# ADD BASE RSC /l 0x40c /d "NDEBUG"
# ADD RSC /l 0x40c /i "..\..\api" /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:console /machine:I386
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib ws2_32.lib servnt.lib Devioapi.lib DevioKit.lib /nologo /subsystem:console /debug /machine:I386 /out:"..\..\..\bin\release\DevIOIEModbus.exe" /libpath:"..\..\..\..\apiric\lib\release" /libpath:"..\..\..\lib\release"

!ELSEIF  "$(CFG)" == "DevIOIEModbus - Win32 Debug"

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
# ADD CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /I "..\..\..\..\apiric\include" /I "..\..\..\include" /I "..\DevIOIEDLLModbus\include_commun" /I "..\..\..\..\vendors\boost" /I "..\..\..\..\vendors\curl\include" /D "WIN32" /D "_DEBUG" /D "_CONSOLE" /D "_MBCS" /FR /FD /GZ /c
# SUBTRACT CPP /YX
# ADD BASE RSC /l 0x40c /d "_DEBUG"
# ADD RSC /l 0x40c /i "..\..\api" /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:console /debug /machine:I386 /pdbtype:sept
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib ws2_32.lib servnt.lib Devioapi.lib DevioKit.lib curllib.lib /nologo /subsystem:console /debug /machine:I386 /out:"..\..\..\bin\debug\DevIOIEModbus.exe" /pdbtype:sept /libpath:"..\..\..\..\apiric\lib\debug" /libpath:"..\..\..\lib\debug"

!ENDIF 

# Begin Target

# Name "DevIOIEModbus - Win32 Release"
# Name "DevIOIEModbus - Win32 Debug"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=.\DevIOIEModbus.rc
# End Source File
# Begin Source File

SOURCE=.\DevIOIEModbusAction.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIEModbusActionConnect.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIEModbusActionDisconnect.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIEModbusActionHistorical.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIEModbusActionIncomingCall.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIEModbusActionQuit.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIEModbusActionReadData.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIEModbusActionReadWriteData.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIEModbusActionUnsolicitedDisconnect.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIEModbusActionWriteData.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIEModbusEquipments.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIEModbusEvents.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIEModbusInterface.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIEModbusMain.cpp
# End Source File
# Begin Source File

SOURCE=..\DevIOIENapbus\DevIOIENapbusEquipmentId.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=.\DevIOIEModbusAction.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIEModbusActionConnect.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIEModbusActionDisconnect.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIEModbusActionHistorical.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIEModbusActionIncomingCall.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIEModbusActionQuit.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIEModbusActionReadData.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIEModbusActionReadWriteData.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIEModbusActionUnsolicitedDisconnect.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIEModbusActionWriteData.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIEModbusEquipments.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIEModbusEvents.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIEModbusInterface.h
# End Source File
# Begin Source File

SOURCE=..\DevIOIENapbus\DevIOIENapbusEquipmentId.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe"
# End Group
# End Target
# End Project
