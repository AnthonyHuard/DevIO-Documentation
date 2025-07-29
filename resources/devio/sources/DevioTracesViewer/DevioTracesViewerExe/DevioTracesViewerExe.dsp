# Microsoft Developer Studio Project File - Name="DevioTracesViewerExe" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Generic Project" 0x010a

CFG=DevioTracesViewerExe - Win32 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "DevioTracesViewerExe.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "DevioTracesViewerExe.mak" CFG="DevioTracesViewerExe - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "DevioTracesViewerExe - Win32 Release" (based on "Win32 (x86) Generic Project")
!MESSAGE "DevioTracesViewerExe - Win32 Debug" (based on "Win32 (x86) Generic Project")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
MTL=midl.exe

!IF  "$(CFG)" == "DevioTracesViewerExe - Win32 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Target_Dir ""

!ELSEIF  "$(CFG)" == "DevioTracesViewerExe - Win32 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug"
# PROP Intermediate_Dir "Debug"
# PROP Target_Dir ""

!ENDIF 

# Begin Target

# Name "DevioTracesViewerExe - Win32 Release"
# Name "DevioTracesViewerExe - Win32 Debug"
# Begin Source File

SOURCE=.\DevioTracesViewerExe.mak

!IF  "$(CFG)" == "DevioTracesViewerExe - Win32 Release"

# Begin Custom Build - -
InputPath=.\DevioTracesViewerExe.mak

"dummy.out" : $(SOURCE) "$(INTDIR)" "$(OUTDIR)"
	nmake /nologo /f "DevioTracesViewerExe.mak" /e all_release

# End Custom Build

!ELSEIF  "$(CFG)" == "DevioTracesViewerExe - Win32 Debug"

# Begin Custom Build - -
InputPath=.\DevioTracesViewerExe.mak

"dummy.out" : $(SOURCE) "$(INTDIR)" "$(OUTDIR)"
	nmake /nologo /f "DevioTracesViewerExe.mak" /e all_debug

# End Custom Build

!ENDIF 

# End Source File
# End Target
# End Project
