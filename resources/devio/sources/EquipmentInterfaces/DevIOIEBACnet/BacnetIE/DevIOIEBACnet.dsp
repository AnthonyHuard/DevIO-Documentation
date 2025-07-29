# Microsoft Developer Studio Project File - Name="DevIOIEBACnet" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Console Application" 0x0103

CFG=DevIOIEBACnet - Win32 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "devioiebacnet.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "devioiebacnet.mak" CFG="DevIOIEBACnet - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "DevIOIEBACnet - Win32 Release" (based on "Win32 (x86) Console Application")
!MESSAGE "DevIOIEBACnet - Win32 Debug" (based on "Win32 (x86) Console Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "DevIOIEBACnet - Win32 Release"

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
# ADD CPP /nologo /MD /W3 /GX /Zi /O2 /I "..\..\..\..\..\apiric\include" /I "..\..\..\..\..\vendors\boost" /I "..\..\..\..\include" /I ".." /D "WIN32" /D "NDEBUG" /D "_CONSOLE" /D "_MBCS" /D "BOOST_REGEX_DYN_LINK" /YX /FD /c
# ADD BASE RSC /l 0x40c /d "NDEBUG"
# ADD RSC /l 0x40c /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:console /machine:I386
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib ws2_32.lib servnt.lib Devioapi.lib DevioKit.lib /nologo /subsystem:console /debug /machine:I386 /out:"..\..\..\..\bin\release\DevIOIEBACnet.exe" /libpath:"..\..\..\..\..\apiric\lib\release" /libpath:"..\..\..\..\lib\release" /libpath:"..\..\..\..\..\vendors\boost\lib"
# SUBTRACT LINK32 /pdb:none

!ELSEIF  "$(CFG)" == "DevIOIEBACnet - Win32 Debug"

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
# ADD CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /I "..\..\..\..\..\apiric\include" /I "..\..\..\..\..\vendors\boost" /I "..\..\..\..\include" /I ".." /D "WIN32" /D "_DEBUG" /D "_CONSOLE" /D "_MBCS" /D "BOOST_REGEX_DYN_LINK" /FR /FD /GZ /c
# ADD BASE RSC /l 0x40c /d "_DEBUG"
# ADD RSC /l 0x40c /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:console /debug /machine:I386 /pdbtype:sept
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib ws2_32.lib servnt.lib Devioapi.lib DevioKit.lib /nologo /subsystem:console /debug /machine:I386 /out:"..\..\..\..\bin\debug\DevIOIEBACnet.exe" /pdbtype:sept /libpath:"..\..\..\..\..\apiric\lib\debug" /libpath:"..\..\..\..\lib\debug" /libpath:"..\..\..\..\..\vendors\boost\lib"
# SUBTRACT LINK32 /pdb:none

!ENDIF 

# Begin Target

# Name "DevIOIEBACnet - Win32 Release"
# Name "DevIOIEBACnet - Win32 Debug"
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

SOURCE=.\ActionDiscovery.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionGetTopology.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionReadArrayProperty.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionReadData.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionReadDataProperty.cpp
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

SOURCE=.\ActionReadProperty.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionReadPropertyMultiple.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionReadRange.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionReadWriteData.cpp
# End Source File
# Begin Source File

SOURCE=.\ActionReadWriteFile.cpp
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

SOURCE=.\ActionWriteProperty.cpp
# End Source File
# Begin Source File

SOURCE=.\Address.cpp
# End Source File
# Begin Source File

SOURCE=.\ApplicationLayer.cpp
# End Source File
# Begin Source File

SOURCE=.\ApplicationLayerTsm.cpp
# End Source File
# Begin Source File

SOURCE=.\Bbmd.cpp
# End Source File
# Begin Source File

SOURCE=.\ChannelIP.cpp
# End Source File
# Begin Source File

SOURCE=.\DataDevIO.cpp
# End Source File
# Begin Source File

SOURCE=.\DataLinkLayer.cpp
# End Source File
# Begin Source File

SOURCE=.\DataLinkLayerIP.cpp
# End Source File
# Begin Source File

SOURCE=.\DataTag.cpp
# End Source File
# Begin Source File

SOURCE=.\DataTypes.cpp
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

SOURCE=.\EventChannelIP.cpp
# End Source File
# Begin Source File

SOURCE=.\EventConfServConfirm.cpp
# End Source File
# Begin Source File

SOURCE=.\EventConfServIndication.cpp
# End Source File
# Begin Source File

SOURCE=.\EventConnect.cpp
# End Source File
# Begin Source File

SOURCE=.\EventDataLinkIndication.cpp
# End Source File
# Begin Source File

SOURCE=.\EventDiscovery.cpp
# End Source File
# Begin Source File

SOURCE=.\EventManager.cpp
# End Source File
# Begin Source File

SOURCE=.\EventNetworkIndication.cpp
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

SOURCE=.\EventRequestRemoteNetwork.cpp
# End Source File
# Begin Source File

SOURCE=.\EventTimerApplicationLayer.cpp
# End Source File
# Begin Source File

SOURCE=.\EventTimerChannelIP.cpp
# End Source File
# Begin Source File

SOURCE=.\EventTimerEquipment.cpp
# End Source File
# Begin Source File

SOURCE=.\EventTimerRemoteNetwork.cpp
# End Source File
# Begin Source File

SOURCE=.\EventUnconfServIndication.cpp
# End Source File
# Begin Source File

SOURCE=.\FixedPartApdu.cpp
# End Source File
# Begin Source File

SOURCE=.\interface.cpp
# End Source File
# Begin Source File

SOURCE=.\IpLpdu.cpp
# End Source File
# Begin Source File

SOURCE=.\LayerStack.cpp
# End Source File
# Begin Source File

SOURCE=.\LayerStackId.cpp
# End Source File
# Begin Source File

SOURCE=.\LayerStacks.cpp
# End Source File
# Begin Source File

SOURCE=.\Logger.cpp
# End Source File
# Begin Source File

SOURCE=.\main.cpp
# End Source File
# Begin Source File

SOURCE=.\NatMap.cpp
# End Source File
# Begin Source File

SOURCE=.\NetworkLayer.cpp
# End Source File
# Begin Source File

SOURCE=.\Npdu.cpp
# End Source File
# Begin Source File

SOURCE=.\PduIterator.cpp
# End Source File
# Begin Source File

SOURCE=.\PfwPdu.cpp
# End Source File
# Begin Source File

SOURCE=.\ServerDeviceObject.cpp
# End Source File
# Begin Source File

SOURCE=.\ServerProperty.cpp
# End Source File
# Begin Source File

SOURCE=.\Socket.cpp
# End Source File
# Begin Source File

SOURCE=.\Version.cpp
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

SOURCE=.\ActionDiscovery.h
# End Source File
# Begin Source File

SOURCE=.\ActionGetTopology.h
# End Source File
# Begin Source File

SOURCE=.\ActionReadArrayProperty.h
# End Source File
# Begin Source File

SOURCE=.\ActionReadData.h
# End Source File
# Begin Source File

SOURCE=.\ActionReadDataProperty.h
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

SOURCE=.\ActionReadProperty.h
# End Source File
# Begin Source File

SOURCE=.\ActionReadPropertyMultiple.h
# End Source File
# Begin Source File

SOURCE=.\ActionReadRange.h
# End Source File
# Begin Source File

SOURCE=.\ActionReadWriteData.h
# End Source File
# Begin Source File

SOURCE=.\ActionReadWriteFile.h
# End Source File
# Begin Source File

SOURCE=.\ActionWriteData.h
# End Source File
# Begin Source File

SOURCE=.\ActionWriteDataProperty.h
# End Source File
# Begin Source File

SOURCE=.\ActionWriteFile.h
# End Source File
# Begin Source File

SOURCE=.\ActionWritePlanning.h
# End Source File
# Begin Source File

SOURCE=.\ActionWriteProperty.h
# End Source File
# Begin Source File

SOURCE=.\Address.h
# End Source File
# Begin Source File

SOURCE=.\ApplicationLayer.h
# End Source File
# Begin Source File

SOURCE=.\ApplicationLayerTsm.h
# End Source File
# Begin Source File

SOURCE=.\Bbmd.h
# End Source File
# Begin Source File

SOURCE=.\ChannelIP.h
# End Source File
# Begin Source File

SOURCE=.\DataDevIO.h
# End Source File
# Begin Source File

SOURCE=.\DataLinkLayer.h
# End Source File
# Begin Source File

SOURCE=.\DataLinkLayerIP.h
# End Source File
# Begin Source File

SOURCE=.\DataTag.h
# End Source File
# Begin Source File

SOURCE=.\DataTypes.h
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

SOURCE=.\EventChannelIP.h
# End Source File
# Begin Source File

SOURCE=.\EventConfServConfirm.h
# End Source File
# Begin Source File

SOURCE=.\EventConfServIndication.h
# End Source File
# Begin Source File

SOURCE=.\EventConnect.h
# End Source File
# Begin Source File

SOURCE=.\EventDataLinkIndication.h
# End Source File
# Begin Source File

SOURCE=.\EventDiscovery.h
# End Source File
# Begin Source File

SOURCE=.\EventManager.h
# End Source File
# Begin Source File

SOURCE=.\EventNetworkIndication.h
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

SOURCE=.\EventRequestRemoteNetwork.h
# End Source File
# Begin Source File

SOURCE=.\EventTimerApplicationLayer.h
# End Source File
# Begin Source File

SOURCE=.\EventTimerChannelIP.h
# End Source File
# Begin Source File

SOURCE=.\EventTimerEquipment.h
# End Source File
# Begin Source File

SOURCE=.\EventTimerRemoteNetwork.h
# End Source File
# Begin Source File

SOURCE=.\EventUnconfServIndication.h
# End Source File
# Begin Source File

SOURCE=.\FixedPartApdu.h
# End Source File
# Begin Source File

SOURCE=.\interface.h
# End Source File
# Begin Source File

SOURCE=.\IpLpdu.h
# End Source File
# Begin Source File

SOURCE=.\LayerStack.h
# End Source File
# Begin Source File

SOURCE=.\LayerStackId.h
# End Source File
# Begin Source File

SOURCE=.\LayerStacks.h
# End Source File
# Begin Source File

SOURCE=.\Logger.h
# End Source File
# Begin Source File

SOURCE=.\NatMap.h
# End Source File
# Begin Source File

SOURCE=.\NetworkLayer.h
# End Source File
# Begin Source File

SOURCE=.\Npdu.h
# End Source File
# Begin Source File

SOURCE=.\PduIterator.h
# End Source File
# Begin Source File

SOURCE=.\PendingConfirmedRequests.h
# End Source File
# Begin Source File

SOURCE=.\PfwPdu.h
# End Source File
# Begin Source File

SOURCE=.\ServerDeviceObject.h
# End Source File
# Begin Source File

SOURCE=.\ServerProperty.h
# End Source File
# Begin Source File

SOURCE=.\Socket.h
# End Source File
# Begin Source File

SOURCE=.\TsmMap.h
# End Source File
# Begin Source File

SOURCE=.\Version.h
# End Source File
# End Group
# End Target
# End Project
