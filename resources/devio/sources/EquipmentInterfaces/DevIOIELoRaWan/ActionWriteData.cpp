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
#include "Equipment.h"
#include "ActionWriteData.h"
#include "Interface.h"
#include "ActionHttp.h"
#include "Connit.h"
#include "STREGA.h"
#include "NKE.h"
#include "ENLESS.h"

namespace DevIO { namespace LoRaWANIE {


// class ActionWriteData

ActionWriteData::ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
{
}

std::string ActionWriteData::traceName() const
{
	return "writing data";
}

Action::Result ActionWriteData::start()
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
		if(found == std::string::npos)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad Bloc Address") % m_equipment.id;
			setAllDataState( DEVIO_BAD_PARAMETERS );
			return Failed;
		}

		if(!boost::iequals(blocAdr.substr(found+1), ADD_DOWNLINK))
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

	for (USHORT usCmp = 0; usCmp < m_readWriteRequest->usNumberOfData; ++usCmp)
	{
		m_readWriteRequest->sObject[usCmp].usState = DEVIO_TEMPORIZE;
	}

	std::string model;
	Interface::global().parameters[Interface::ParamBlocModel].in((PSZ)m_readWriteRequest->aucBlocParameters).getValue(model);
	if(model.empty()) model = m_equipment.getEquipmentType();

	std::string downlinkDataToSend = Interface::global().encoderFactory.DownlinkEncoder("", m_readWriteRequest.data(), model);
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
			dataDownBody["fPort"] = m_equipment.getPort();
			dataDownBody["payload"] = downlinkDataToSend;
			dataDownBody["confirmed"] = m_equipment.getAck();
			dataDownBody["contentType"] = "HEXA";
			dataDownBody["maxAttempts"] = 2;
			dataDownBody["ttl"] = 3600;
			return startSubAction( new ActionHttpPost(m_equipment, "/gms/application/dataDown", dataDownBody), this, &ActionWriteData::subActionCreateDataDownCompleted);	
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
			downlinkData["port"] = m_equipment.getPort();
			downlinkData["data"] = downlinkDataToSend;
			downlinkData["ack"] = m_equipment.getAck();
			downlinkData["rx_wnd"] = m_equipment.getRwWindows();
			downlinkData["ack_retries"] = m_equipment.getAckRetries();
		}
		else
		{
			topic = Interface::global().expandTopic(m_equipment, deveui);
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


#if 0


	if ( !checkEquipmentConnected() )
	{
		setAllDataState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if (m_readWriteRequest->sHeader.usAcces == DEVIO_PERIODIC &&
		m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT_OUTPUT)
	{
		// Un input/output périodique ne fait que du read
		setAllDataState( DEVIO_NO_BD_REFRESH );
		return Completed;
	}

	if (m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad IO Type for output")
			% m_equipment.id;
		setAllDataState( DEVIO_ILLEGAL );
		return Failed;
	}

	std::string blocAddress((PSZ)m_readWriteRequest->aucBlocAddress);
	std::stringstream ssDownlink;

	if (m_readWriteRequest->usNumberOfData == 1)
	{
		std::string dataAddr = std::string((PSZ) m_readWriteRequest->sObject[0].aucAddress);
		boost::regex reRelayxCMD(ADD_RELAYx_CMD_RE); boost::smatch mr;
		boost::regex reRealyxToggle(ADD_RELAYx_TOGGLE_RE);
		
		if(strstr(dataAddr.c_str(),ADD_PAY_LOAD_W))
			ssDownlink << std::string((char*) m_readWriteRequest->sObject[0].sValue.sBuffer.pvData, (size_t)  m_readWriteRequest->sObject[0].sValue.sBuffer.usLength );
		else if(strstr(dataAddr.c_str(),ADD_VALVE_CMD))
			ssDownlink << std::string(m_readWriteRequest->sObject[0].sValue.b ? "01":"00");
		else if(strstr(dataAddr.c_str(),ADD_MODE_CMD))
		{	
			byte mode =  m_readWriteRequest->sObject[0].sValue.by;
			if(mode > 5)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): ModeCMD greater than 5") % m_equipment.id;
				return Failed;
			}

			ssDownlink << "11050013005520";
			ssDownlink << std::hex << std::setfill('0') 
					   << std::setw(2) << (USHORT)mode;
		}
		else if(boost::regex_match(dataAddr, mr, reRelayxCMD))
		{
			bool relayCmd = m_readWriteRequest->sObject[0].sValue.b;
			int index = atoi(mr.str(1).c_str());
			ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (((index - 1) & 0x07 )<< 5) + 0x11;
			ssDownlink << "500006" << std::string(relayCmd ? "01":"00");
		}
		else if(boost::regex_match(dataAddr, mr, reRealyxToggle))
		{
			bool relayToggle = m_readWriteRequest->sObject[0].sValue.b;
			int index = atoi(mr.str(1).c_str());
			if(relayToggle)
			{
				ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (((index - 1) & 0x07) << 5) + 0x11;
				ssDownlink << "50000602";
			}
			else
				ssDownlink << "";
		}
		else
		{
			setAllDataState( DEVIO_NOT_SUPPORTED );
			return Completed;
		}
	}
	else if((m_readWriteRequest->usNumberOfData == 2) && (blocAddress.find("_PULSE") != std::string::npos))
	{
		boost::regex reRelayxPulse(ADD_RELAYx_PULSE_RE); boost::smatch mr;
		for(USHORT usCmp = 0 ; usCmp < m_readWriteRequest->usNumberOfData ; usCmp++)
		{
			std::string dataAddr = std::string((PSZ) m_readWriteRequest->sObject[usCmp].aucAddress);
			if(boost::regex_match(dataAddr, mr, reRelayxPulse))
			{
				bool relayPulse = m_readWriteRequest->sObject[usCmp].sValue.b;
				int index = atoi(mr.str(1).c_str());
				USHORT usIndexRelayPulseTime;
				if(relayPulse && findAddress(m_readWriteRequest.data(), (boost::format(ADD_RELAYx_PULSETIME) % index).str(), &usIndexRelayPulseTime))
				{
					ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (((index - 1) & 0x07) << 5) + 0x11;
					ssDownlink << "500006F0";
					ssDownlink << std::hex << std::setfill('0') 
							   << std::setw(2) << (USHORT)m_readWriteRequest->sObject[usIndexRelayPulseTime].sValue.by;
				}
			}
		}
	}
	else
	{
		setAllDataState( DEVIO_NOT_SUPPORTED );
		return Completed;
	}

	std::string downlinkDataToSend = ssDownlink.str();
	if (downlinkDataToSend == "")
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s): no DOWNLINK to do") % m_equipment.id;
		setAllDataState( DEVIO_NO_BD_REFRESH );
		return Completed;
	}
	else
	{
		json_spirit::mObject downlinkData;
		std::string vByte;
		for (unsigned short i = 1; i < downlinkDataToSend.length(); i += 2)
			vByte.push_back(static_cast<byte>((stoi(downlinkDataToSend.substr(i-1, 2), nullptr, 16))));
		downlinkDataToSend = "";
		DevIO::kit::Base64Mime::encode(vByte.begin(), vByte.end(), std::inserter( downlinkDataToSend, downlinkDataToSend.end() ), DevIO::kit::Base64Mime::InfiniteLineSize, "");

		downlinkData["port"] = m_equipment.getPort();
		downlinkData["data"] = downlinkDataToSend;
		downlinkData["ack"] = m_equipment.getAck();
		downlinkData["rx_wnd"] = m_equipment.getRwWindows();
		downlinkData["ack_retries"] = m_equipment.getAckRetries();

		std::string dataToChannel;
		std::string topic = "lora/" + m_equipment.id.equipmentAddress + "/down";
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

		setAllDataState(ackResult);
		return ackResult == DEVIO_OK ? Completed : Failed;
	}
	
	setAllDataState( DEVIO_NOT_SUPPORTED );
	return Completed;

#endif
}

Action::Result ActionWriteData::subActionCreateDataDownCompleted(Result subActionResult, ActionHttp & subAction)
{
	return Completed;
}



bool ActionWriteData::findAddress(PDEVIO_SRV_READWRITE pRequest, std::string address, PUSHORT pusIndexfound)
{
	for (*pusIndexfound = 0; *pusIndexfound < pRequest->usNumberOfData; (*pusIndexfound)++ )
	{
		DEVIO_SRV_OBJECT& object = pRequest->sObject[*pusIndexfound];
		std::string dataAdr((PSZ)object.aucAddress);
		if (dataAdr == address)
			return true;
		else
		{
			size_t found = dataAdr.find(ADD_RESS_SEPARATOR);
			if (found != std::string::npos)
			{
				std::string key = dataAdr.substr(found+1);
				if (key == address)
					return true;
			}
		}
	}
	return false;
}
}}