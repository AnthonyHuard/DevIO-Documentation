//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2018					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "ActionReadData.h"
#include "Equipment.h"
#include "interface.h"
#include "ENLESS.h"

namespace DevIO { namespace LoRaWANIE {

// class ActionReadData
ActionReadData::ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
	, m_readWriteRequest(readWriteRequest)
{
}

std::string ActionReadData::traceName() const
{
	return "reading data";
}

Action::Result ActionReadData::start()
{
	if ( !checkEquipmentConnected() )
	{
		setAllDataState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if (m_readWriteRequest->sObject[0].usTypeIO != DEVIO_INPUT &&
		m_readWriteRequest->sObject[0].usTypeIO != DEVIO_INPUT_OUTPUT)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad IO Type for input") % m_equipment.id;
		setAllDataState( DEVIO_ILLEGAL );
		return Failed;
	}

	std::string blocAdr((PSZ)m_readWriteRequest->aucBlocAddress);
	std::string deveui;
	if(!m_equipment.oneDevice())
	{
		size_t found = blocAdr.find(ADD_RESS_SEPARATOR);
		if(found == std::string::npos )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad Bloc Address") % m_equipment.id;
			setAllDataState( DEVIO_BAD_PARAMETERS );
			return Failed;
		}

		if(!boost::iequals(blocAdr.substr(found+1), ADD_DOWNLINK) )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad suffix in bloc address(%s)!! ") 
				% m_equipment.id
				% blocAdr;
			setAllDataState( DEVIO_BAD_PARAMETERS );
			return Failed;
		}
		deveui = blocAdr.substr(0,found);
	}
	else
	{
		// devEUI de l'adresse de l'equipement
		// Exemple : Address = devEUI
		deveui = (PSZ)m_readWriteRequest->aucEquipmentAddress;
	}

	std::string model;
	Interface::global().parameters[Interface::ParamBlocModel].in((PSZ)m_readWriteRequest->aucBlocParameters).getValue(model);
	if(model.empty()) model = m_equipment.getEquipmentType();
	int port = -1;
	std::string downlinkDataToSend = Interface::global().encoderFactory.DownlinkEncoder("", m_readWriteRequest.data(), model, port);
	if (downlinkDataToSend == "")
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s): no DOWNLINK to do") % m_equipment.id;
		return Completed;
	}
	else
	{
		/*
		json_spirit::mObject downlinkData;
		downlinkData["data"]	  = DownlinkDataToSend;
		downlinkData["confirmed"] = true;
		downlinkData["port"]	  = m_equipment.getPort();

		return startSubAction( new ActionHttpPost(m_equipment, "v1/deviceMgt/connectors/lora/nodes/"+ deveui +"/downlinks", downlinkData), this, &ActionReadData::subActionHttpPostCompleted);
		*/

		if (Interface::global().type() == "WMC")
		{
			json_spirit::mObject dataDownBody;
			json_spirit::mObject endDevice;
			endDevice["devEui"] = deveui;
			dataDownBody["endDevice"] = endDevice;
			dataDownBody["fPort"] = (port >= 0)? port:m_equipment.getPort();
			dataDownBody["payload"] = downlinkDataToSend;
			dataDownBody["confirmed"] = m_equipment.getAck();
			dataDownBody["contentType"] = "HEXA";
			dataDownBody["maxAttempts"] = 2;
			dataDownBody["ttl"] = 3600;
			return startSubAction( new ActionHttpPost(m_equipment, "/gms/application/dataDown", dataDownBody), this, &ActionReadData::subActionCreateDataDownCompleted);	
		}

		json_spirit::mObject downlinkData;
		std::string topic;
		if (Interface::global().type() == "MTECH")
		{
			std::string vByte;
			for (unsigned short i = 1; i < downlinkDataToSend.length(); i += 2)
				vByte.push_back(static_cast<byte>((stoi(downlinkDataToSend.substr(i-1, 2), nullptr, 16))));
			downlinkDataToSend = "";
			DevIO::kit::Base64Mime::encode(vByte.begin(), vByte.end(), std::inserter( downlinkDataToSend, downlinkDataToSend.end() ), DevIO::kit::Base64Mime::InfiniteLineSize, "");

			topic = "lora/" + deveui + "/down";
			downlinkData["port"] = (port >= 0)? port:m_equipment.getPort();
			downlinkData["data"] = downlinkDataToSend;
			downlinkData["ack"] = m_equipment.getAck();
			downlinkData["rx_wnd"] = m_equipment.getRwWindows();
			downlinkData["ack_retries"] = m_equipment.getAckRetries();
		}
		else
		{
			topic = "in/" + deveui;
			downlinkData["data"] = downlinkDataToSend;
		}

		std::string dataToChannel;
		dataToChannel = std::string(topic.c_str(), topic.length() + 1);
		std::ostringstream oss;
		oss << "Qos" << m_equipment.writeQos() << std::ends;
		dataToChannel += std::string(oss.str().c_str(), 5);
		dataToChannel += json_spirit::write_string<json_spirit::mValue>(downlinkData);
		USHORT ackResult = DevIOLnkSend( (PSZ) m_equipment.id.channelInterface.c_str(),
								(PSZ) m_equipment.id.channelAddress.c_str(),
								(PSZ) m_equipment.id.equipmentCallAddress.c_str(),
								DEVIO_RID_SEND_WITH_NO_ACK,
								static_cast<ULONG>( dataToChannel.size() ),
								(PBYTE) dataToChannel.data(),
								0 );

		return ackResult == DEVIO_OK ? Completed : Failed;

	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad Suffix Bloc Address") % m_equipment.id;
	setAllDataState( DEVIO_BAD_PARAMETERS );
	return Failed;
}

Action::Result ActionReadData::subActionCreateDataDownCompleted(Result subActionResult, ActionHttp & subAction)
{
	return Completed;
}

} }