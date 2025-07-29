# Microsoft Developer Studio Project File - Name="DevIOProtoTlb" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Generic Project" 0x010a

CFG=DevIOProtoTlb - Win32 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "devioprototlb.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "devioprototlb.mak" CFG="DevIOProtoTlb - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "DevIOProtoTlb - Win32 Release" (based on "Win32 (x86) Generic Project")
!MESSAGE "DevIOProtoTlb - Win32 Debug" (based on "Win32 (x86) Generic Project")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
MTL=midl.exe

!IF  "$(CFG)" == "DevIOProtoTlb - Win32 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "DevIOProtoTlb___Win32_Release"
# PROP BASE Intermediate_Dir "DevIOProtoTlb___Win32_Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Target_Dir ""
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Cmds=regtlib Release\DevioProto.tlb
# End Special Build Tool

!ELSEIF  "$(CFG)" == "DevIOProtoTlb - Win32 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "DevIOProtoTlb___Win32_Debug"
# PROP BASE Intermediate_Dir "DevIOProtoTlb___Win32_Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Target_Dir ""
# ADD MTL /D "NDEBUG" /mktyplib203 /win32
# SUBTRACT MTL /nologo
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Cmds=regtlib Release\DevioProto.tlb
# End Special Build Tool

!ENDIF 

# Begin Target

# Name "DevIOProtoTlb - Win32 Release"
# Name "DevIOProtoTlb - Win32 Debug"
# Begin Source File

SOURCE=.\DevioProto.odl
# End Source File
# End Target
# End Project
