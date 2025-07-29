# Microsoft Developer Studio Project File - Name="DevIOIELISAH" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Console Application" 0x0103

CFG=DevIOIELISAH - Win32 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "DevIOIELISAH.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "DevIOIELISAH.mak" CFG="DevIOIELISAH - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "DevIOIELISAH - Win32 Release" (based on "Win32 (x86) Console Application")
!MESSAGE "DevIOIELISAH - Win32 Debug" (based on "Win32 (x86) Console Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "DevIOIELISAH - Win32 Release"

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
# ADD CPP /nologo /MD /W3 /GX /O2 /I "..\..\..\include" /I "..\..\..\..\apiric\include" /I "..\..\..\..\vendors\libxml2-2.6.28.win32\include" /I "..\..\..\..\vendors\iconv-1.9.2.win32\include" /I "C:\Projet\Diren\plq200\DEV32B vc6\DLLGEN" /D "WIN32" /D "NDEBUG" /D "_CONSOLE" /D "_MBCS" /YX /FD /c
# ADD BASE RSC /l 0x40c /d "NDEBUG"
# ADD RSC /l 0x40c /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:console /machine:I386
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib servnt.lib devioapi.lib DevioKit.lib libxml2.lib dllgen.lib /nologo /subsystem:console /machine:I386 /out:"..\..\..\bin\Release/DevIOIELISAH.exe" /libpath:"..\..\..\..\apiric\lib\release" /libpath:"..\..\..\lib\release" /libpath:"..\..\..\..\vendors\libxml2-2.6.28.win32\lib" /libpath:"C:\Projet\Diren\plq200\DEV32B vc6\final"

!ELSEIF  "$(CFG)" == "DevIOIELISAH - Win32 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 2
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug"
# PROP Intermediate_Dir "Debug"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_CONSOLE" /D "_MBCS" /YX /FD /GZ /c
# ADD CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /I "..\..\..\include" /I "..\..\..\..\apiric\include" /I "..\..\..\..\vendors\libxml2-2.6.28.win32\include" /I "..\..\..\..\vendors\iconv-1.9.2.win32\include" /I "C:\Projet\Diren\plq200\DEV32B vc6\DLLGEN" /D "WIN32" /D "_DEBUG" /D "_CONSOLE" /D "_MBCS" /D "_AFXDLL" /FR /YX /FD /GZ /c
# ADD BASE RSC /l 0x40c /d "_DEBUG"
# ADD RSC /l 0x40c /d "_DEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:console /debug /machine:I386 /pdbtype:sept
# ADD LINK32 servnt.lib devioapi.lib DevioKit.lib dllgen.lib /nologo /subsystem:console /debug /machine:I386 /out:"..\..\..\bin\Debug/DevIOIELISAH.exe" /pdbtype:sept /libpath:"..\..\..\..\apiric\lib\debug" /libpath:"..\..\..\lib\debug" /libpath:"..\..\..\..\vendors\libxml2-2.6.28.win32\lib" /libpath:"C:\Projet\Diren\plq200\DEV32B vc6\dllgen" /libpath:""C:\Projet\Diren\plq200\DEV32B

!ENDIF 

# Begin Target

# Name "DevIOIELISAH - Win32 Release"
# Name "DevIOIELISAH - Win32 Debug"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=.\DevIOIELISAHAction.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIELISAHActionConnect.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIELISAHActionDisconnect.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIELISAHActionHistorical.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIELISAHActionQuit.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIELISAHEquipment.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIELISAHEquipments.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIELISAHEvents.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIELISAHInterface.cpp
# End Source File
# Begin Source File

SOURCE=.\DevIOIELISAHMain.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=.\DevIOIELISAH.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIELISAHAction.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIELISAHActionConnect.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIELISAHActionDisconnect.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIELISAHActionHistorical.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIELISAHActionQuit.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIELISAHEquipment.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIELISAHEquipments.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIELISAHEvents.h
# End Source File
# Begin Source File

SOURCE=.\DevIOIELISAHInterface.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe"
# End Group
# End Target
# End Project
