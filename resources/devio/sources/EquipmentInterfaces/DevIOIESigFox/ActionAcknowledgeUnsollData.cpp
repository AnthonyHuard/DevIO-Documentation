//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#include "stdafx.h"
#include "ActionAcknowledgeUnsollData.h"
#include "Equipment.h"
#include "Interface.h"
#include "ENLESS.h"

namespace DevIO { namespace SigFoxIE {


// class ActionConnect
ActionAcknowledgeUnsollData::ActionAcknowledgeUnsollData(Equipment & equipment, int receptionNumber,json_spirit::mValue data,bool Misc)
	: Action( equipment )
	, m_receptionNumber( receptionNumber )
	, m_data( data )
	, m_Misc(Misc)
{
}

std::string ActionAcknowledgeUnsollData::traceName() const
{
	if(m_Misc)
		return "replaying Acknowledge DownLink";
	return "receiving Acknowledge DownLink";
}

void ActionAcknowledgeUnsollData::clean()
{
	Action::clean();
}

void ActionAcknowledgeUnsollData::SendUnsollData()
{
	PDEVIO_SRV_READ pSrvRead;
	ULONG usLen = 0;

	usLen = sizeof(DEVIO_SRV_READ) + (3-1) * sizeof( DEVIO_SRV_OBJECT );

	pSrvRead = (PDEVIO_SRV_READ)DevIOMemAlloc(usLen);
	memset(pSrvRead,0,usLen);
			
	pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
	pSrvRead->hEquipmentHandle						= DEVIO_NO_HANDLE;
	pSrvRead->hBlocHandle							= DEVIO_NO_HANDLE;
	pSrvRead->sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
	pSrvRead->usBlocTypeIO							= DEVIO_INPUT_OUTPUT;
	pSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;
	pSrvRead->usNumberOfData = 3;
	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), deviceType.c_str());
	std::string blocAddress = device + ADD_RESS_SEPARATOR + ADD_DOWNLINK;
	strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), blocAddress.c_str());

	std::istringstream sst(time);
	unsigned long ultime;
	sst >> ultime;

	std::string aucAddress = device + ADD_RESS_SEPARATOR + ADD_DOWNLINK_ACK;
	strcpy(reinterpret_cast<char*>(pSrvRead->sObject[0].aucAddress), aucAddress.c_str());
	pSrvRead->sObject[0].usTypeIO = DEVIO_INPUT;
	pSrvRead->sObject[0].usState = DEVIO_OK;
	pSrvRead->sObject[0].usType = DEVIO_DATA_BOOL;
	if(downlinkAck == "true")
		pSrvRead->sObject[0].sValue.b = TRUE;
	else
		pSrvRead->sObject[0].sValue.b = FALSE;
	pSrvRead->sObject[0].sTime.ulTimeT = ultime;

	aucAddress = device + ADD_RESS_SEPARATOR + ADD_DOWNLINK_OVERUSAGE;
	strcpy(reinterpret_cast<char*>(pSrvRead->sObject[1].aucAddress), aucAddress.c_str());
	pSrvRead->sObject[1].usTypeIO = DEVIO_INPUT;
	pSrvRead->sObject[1].usState = DEVIO_OK;
	pSrvRead->sObject[1].usType = DEVIO_DATA_BOOL;
	if(downlinkOverusage == "true")
		pSrvRead->sObject[1].sValue.b = TRUE;
	else
		pSrvRead->sObject[1].sValue.b = FALSE;
	pSrvRead->sObject[1].sTime.ulTimeT = ultime;

	aucAddress = device + ADD_RESS_SEPARATOR + ADD_DOWNLINK_INFOCODE;
	strcpy(reinterpret_cast<char*>(pSrvRead->sObject[2].aucAddress), aucAddress.c_str());
	pSrvRead->sObject[2].usTypeIO = DEVIO_INPUT;
	pSrvRead->sObject[2].usState = DEVIO_OK;
	pSrvRead->sObject[2].usType = DEVIO_DATA_USHORT;
	std::istringstream ssInfoCode(infoCode);
	unsigned short usInfoCode;
	ssInfoCode >> usInfoCode;
	pSrvRead->sObject[2].sValue.us = usInfoCode;
	pSrvRead->sObject[2].sTime.ulTimeT = ultime;

	DevIOReqSendL( (PSZ) Interface::global().serverName().c_str(),
				DEVIO_RID_UNSOLLICITED_READ,
				pSrvRead,
				usLen,
				DEVIO_PRIORITY_MIDLE_HIGHT);

	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead);
	
}

Action::Result ActionAcknowledgeUnsollData::start()
{
	
	try{
		json_spirit::mObject response = m_data.get_obj();
		device = response["device"].get_str();
		deviceType = response["deviceType"].get_str();
		time = response["time"].get_str();
		downlinkAck = response["downlinkAck"].get_str();
		downlinkOverusage = response["downlinkOverusage"].get_str();
		infoCode = response["infoCode"].get_str();
		infoMessage = response["infoMessage"].get_str();
		snr = response["snr"].get_str();
		json_spirit::mObject::iterator it = response.find("rssi");
		if(it != response.end())
		{
			rssi = response["rssi"].get_str();
		}	
		if(m_Misc)
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\nActionAcknowledgeUnsollData Equipment(%s): MISC Acknowledge DownLink Message: device\"%s\" devicetype\"%s\" time\"%s\" downlinkAck\"%s\" downlinkOverusage\"%s\" infoCode\"%s\" infoMessage\"%s\"") % m_equipment.id % device % deviceType % time % downlinkAck % downlinkOverusage % infoCode % infoMessage;
		else
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\nActionAcknowledgeUnsollData Equipment(%s): Acknowledge DownLink Message(%d): device\"%s\" devicetype\"%s\" time\"%s\" downlinkAck\"%s\" downlinkOverusage\"%s\" infoCode\"%s\" infoMessage\"%s\"") % m_equipment.id % m_receptionNumber % device % deviceType % time % downlinkAck % downlinkOverusage % infoCode % infoMessage;

		SendUnsollData();
	}
	catch(const std::exception&)
	{
		if(m_Misc)
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nActionAcknowledgeUnsollData Equipment(%s): Cant Read Misc Acknowledge DownLink") % m_equipment.id;
		else
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nActionAcknowledgeUnsollData Equipment(%s): Cant Read Acknowledge DownLink number(%d)") % m_equipment.id % m_receptionNumber;
		return Failed;
	}
	return Completed;
}

}}