# Microsoft Developer Studio Project File - Name="DevIOIENapbus" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Console Application" 0x0103

CFG=DevIOIENapbus - Win32 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "DevIOIENapbus.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "DevIOIENapbus.mak" CFG="DevIOIENapbus - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "DevIOIENapbus - Win32 Release" (based on "Win32 (x86) Console Application")
!MESSAGE "DevIOIENapbus - Win32 Debug" (based on "Win32 (x86) Console Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "DevIOIENapbus - Win32 Release"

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
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib servnt.lib Devioapi.lib DevioKit.lib /nologo /subsystem:console /debug /machine:I386 /out:"..\..\..\bin\release\DevIOIENapbus.exe" /libpath:"..\..\..\..\apiric\lib\release" /libpath:"..\..\..\lib\release"

!ELSEIF  "$(CFG)" == "DevIOIENapbus - Win32 Debug"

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
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib servnt.lib Devioapi.lib DevioKit.lib /nologo /subsystem:console /debug /machine:I386 /out:"..\..\..\bin\debug\DevIOIENapbus.exe" /pdbtype:sept /libpath:"..\..\..\..\apiric\lib\debug" /libpath:"..\..\..\lib\debug"
# SUBTRACT LINK32 /incremental:no

!ENDIF 

# Begin Target

# Name "DevIOIENapbus - Win32 Release"
# Name "DevIOIENapbus - Win32 Debug"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=.\DevIOIENapbusAction.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusActionConnect.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusActionDisconnect.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusActionDiscovery.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusActionGetData.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusActionGetPutData.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusActionGetTableData.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusActionHistorical.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusActionIncomingCall.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusActionPutData.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusActionPutTableData.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusActionQuit.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusActionReadData.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusActionReadFile.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusActionReadTime.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusActionReadWriteData.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusActionReadWriteFile.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusActionWriteData.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusActionWriteFile.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusActionWriteTime.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusChannel.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusChannelId.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusChannels.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusDevioValue.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusEquipmentId.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusEquipments.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusEvents.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusHistoricalItem.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusHorodate.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusInterface.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusMain.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusPduValue.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusRecordStruct.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=.\DevIOIENapbusAction.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusActionConnect.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusActionDisconnect.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusActionDiscovery.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusActionGetData.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusActionGetPutData.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusActionGetTableData.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusActionHistorical.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusActionIncomingCall.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusActionPutData.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusActionPutTableData.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusActionQuit.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusActionReadData.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusActionReadFile.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusActionReadTime.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusActionReadWriteData.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusActionReadWriteFile.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusActionWriteData.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusActionWriteFile.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusActionWriteTime.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusChannel.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusChannelId.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusChannels.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusDevioValue.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusEquipmentId.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusEquipments.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusEvents.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusHistoricalItem.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusHorodate.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusInterface.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusPduValue.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusRecordStruct.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIENapbusSendReceive.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe"
# End Group
# End Target
# End Project
