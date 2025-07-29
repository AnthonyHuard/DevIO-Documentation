# Microsoft Developer Studio Project File - Name="DevIOIEVirtualTransmitter" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Console Application" 0x0103

CFG=DevIOIEVirtualTransmitter - Win32 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "DevIOIEVirtualTransmitter.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "DevIOIEVirtualTransmitter.mak" CFG="DevIOIEVirtualTransmitter - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "DevIOIEVirtualTransmitter - Win32 Release" (based on "Win32 (x86) Console Application")
!MESSAGE "DevIOIEVirtualTransmitter - Win32 Debug" (based on "Win32 (x86) Console Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "DevIOIEVirtualTransmitter - Win32 Release"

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
# ADD CPP /nologo /MD /W3 /GX /Zi /O2 /I "..\..\..\include" /I "..\..\..\..\apiric\include" /I "..\..\..\..\vendors\libxml2-2.7.8.win32\include" /I "..\..\..\..\vendors\iconv-1.9.2.win32\include" /I "..\..\..\..\vendors\boost" /I "..\..\..\..\vendors\dynazip\common" /D "WIN32" /D "NDEBUG" /D "_CONSOLE" /D "_MBCS" /FR /FD /c
# ADD BASE RSC /l 0x40c /d "NDEBUG"
# ADD RSC /l 0x40c /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:console /machine:I386
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib servnt.lib devioapi.lib DevioKit.lib libxml2.lib DZIP32.lib DUNZIP32.lib /nologo /subsystem:console /debug /machine:I386 /out:"..\..\..\bin\Release/DevIOIEVirtualTransmitter.exe" /libpath:"..\..\..\..\apiric\lib\release" /libpath:"..\..\..\lib\release" /libpath:"..\..\..\..\vendors\libxml2-2.7.8.win32\lib" /libpath:"..\..\..\..\vendors\dynazip\common" /libpath:"..\..\..\..\vendors\boost\lib"
# SUBTRACT LINK32 /pdb:none

!ELSEIF  "$(CFG)" == "DevIOIEVirtualTransmitter - Win32 Debug"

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
# ADD CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /I "..\..\..\include" /I "..\..\..\..\apiric\include" /I "..\..\..\..\vendors\boost" /I "..\..\..\..\vendors\libxml2-2.7.8.win32\include" /I "..\..\..\..\vendors\iconv-1.9.2.win32\include" /I "..\..\..\..\vendors\dynazip\common" /D "WIN32" /D "_DEBUG" /D "_CONSOLE" /D "_MBCS" /D "BOOST_REGEX_DYN_LINK" /FR /FD /GZ /c
# ADD BASE RSC /l 0x40c /d "_DEBUG"
# ADD RSC /l 0x40c /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:console /debug /machine:I386 /pdbtype:sept
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib servnt.lib devioapi.lib DevioKit.lib libxml2.lib DZIP32.lib DUNZIP32.lib /nologo /subsystem:console /debug /machine:I386 /out:"..\..\..\bin\Debug/DevIOIEVirtualTransmitter.exe" /pdbtype:sept /libpath:"..\..\..\..\apiric\lib\debug" /libpath:"..\..\..\lib\debug" /libpath:"..\..\..\..\vendors\libxml2-2.7.8.win32\lib" /libpath:"..\..\..\..\vendors\dynazip\common" /libpath:"..\..\..\..\vendors\boost\lib"
# SUBTRACT LINK32 /pdb:none

!ENDIF 

# Begin Target

# Name "DevIOIEVirtualTransmitter - Win32 Release"
# Name "DevIOIEVirtualTransmitter - Win32 Debug"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=.\ActionFileProtight.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTAction.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTActionConnect.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTActionDisconnect.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTActionDiscovery.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTActionFileIjinus.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTActionFileSchneider.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTActionFileXilog.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTActionHistorical.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTActionIncomingCall.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTActionQuit.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTActionReadData.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTActionWriteData.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTEquipmentId.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTEquipments.cpp
# End Source File
# Begin Source File

SOURCE=.\DevioIEVTError.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTEvents.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTFileDTU2.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTFileMang.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTFileTAIGA.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTInterface.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTMain.cpp
# End Source File
# Begin Source File

SOURCE=.\Pdu.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=.\ActionFileProtight.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVT.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTAction.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTActionConnect.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTActionDisconnect.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTActionDiscovery.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTActionFileIjinus.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTActionFileSchneider.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTActionFileXilog.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTActionHistorical.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTActionIncomingCall.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTActionQuit.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTActionReadData.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTActionWriteData.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTEquipmentId.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTEquipments.h
# End Source File
# Begin Source File

SOURCE=.\DevioIEVTError.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTEvents.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTFileDTU2.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTFileMang.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTFileTAIGA.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIEVTInterface.h
# End Source File
# Begin Source File

SOURCE=.\pdu.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe"
# End Group
# End Target
# End Project
