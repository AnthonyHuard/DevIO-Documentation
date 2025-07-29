//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2019					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251 4250 )
#endif

#include "stdafx.h"
#include "ActionDiscovery.h"
#include "Interface.h"
#include "Equipment.h"
#include "EventIncomingCall.h"
#include "ActionReadWriteData.h"

namespace DevIO { namespace JsonMQTTIE {

ActionDiscovery::ActionDiscovery(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest)
	: Action( equipment )
	, m_discoveryRequest( discoveryRequest )
{
}

void ActionDiscovery::clean()
{
	Action::clean();
	m_discoveredEquipment.setState( m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION );
	m_discoveryRequest.data()->sHeader.sStatus.usEquipment = m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION;
	m_discoveredEquipment.apply( m_discoveryRequest.data() );
}

std::string ActionDiscovery::traceName() const
{
	return "discovering equipment";
}

Action::Result ActionDiscovery::start()
{
	if ( !checkEquipmentConnected() )
	{
		m_discoveredEquipment.setState(DEVIO_EQUIPMENT_DISCONNECTION);
		return Failed;
	}

	json_spirit::mObject data;
	data["equipmentName"] =  m_equipment.id.equipmentAddress;	
	data["responseTopic"] = Interface::global().replyTopic();
	
	std::string dataToChannel;
	std::string topic = Interface::global().requestTopic();
	dataToChannel = std::string(topic.c_str(), topic.length() + 1);
	dataToChannel += std::string("Qos1", 5);
	dataToChannel += json_spirit::write_string<json_spirit::mValue>(data);
	USHORT ackResult = DevIOLnkSend( (PSZ) m_equipment.id.channelInterface.c_str(),
							(PSZ) m_equipment.id.channelAddress.c_str(),
							(PSZ) m_equipment.id.equipmentCallAddress.c_str(),
							DEVIO_RID_SEND_WITH_NO_ACK,
							static_cast<ULONG>( dataToChannel.size() ),
							(PBYTE) dataToChannel.data(),
							0 );
	if(ackResult != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): failed to send discovered request") % m_equipment.id;
		return Failed;
	}

	m_equipment.startTimer();
	return StillActive;
} 

Action::Result ActionDiscovery::processEvent(const EventIncomingCall & evnt)
{
	json_spirit::mValue jsonMessage;
	try {

		json_spirit::read_string_or_throw(evnt.m_msgInfo.frame, jsonMessage);
	}
	catch (const json_spirit::Error_position e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): json format error line[%d] column[%d], reason[%s]")
			% m_equipment.id
			% e.line_
			% e.column_
			% e.reason_.c_str();

		m_discoveredEquipment.setState(DEVIO_NO_OK);
		return sendACK(evnt.m_msgInfo.topicName, evnt.m_msgInfo.qos, evnt.m_msgInfo.msgid, Failed);
	}

	if (jsonMessage.type() != json_spirit::obj_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): not a JSON object")% m_equipment.id;
		m_discoveredEquipment.setState(DEVIO_NO_OK);
		return sendACK(evnt.m_msgInfo.topicName, evnt.m_msgInfo.qos, evnt.m_msgInfo.msgid, Failed);
	}

	json_spirit::mObject allData;
	json_spirit::mObject discoveredObj = jsonMessage.get_obj();
	json_spirit::mObject::const_iterator it = discoveredObj.find("data");
	if (it != discoveredObj.end())
	{
		if(it->second.type() != json_spirit::obj_type)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) data not a JSON OBJ_TYPE") % m_equipment.id;
			m_discoveredEquipment.setState(DEVIO_NO_OK);
			return sendACK(evnt.m_msgInfo.topicName, evnt.m_msgInfo.qos, evnt.m_msgInfo.msgid, Failed);
		}

		allData = it->second.get_obj();
	}

	std::string equipmentParameters = "";
	it = discoveredObj.find("equipmentParameters");
	if (it != discoveredObj.end())
	{
		if(it->second.type() != json_spirit::str_type)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) equipmentParameters not a STR_TYPE") % m_equipment.id;
			m_discoveredEquipment.setState(DEVIO_NO_OK);
			return sendACK(evnt.m_msgInfo.topicName, evnt.m_msgInfo.qos, evnt.m_msgInfo.msgid, Failed);
		}

		equipmentParameters = it->second.get_str();
	}

	for (it = allData.begin(); it!= allData.end(); it++)
	{
		DevIO::kit::DiscoveredHistorical histo;
		DevIO::kit::DiscoveredBloc bloc;
		std::string blocName = it->first; // bloc Name
		if(!blocName.empty()) 
		{
			bloc.setAddress(blocName); 
			bloc.sHeaderIO.ulPeriodicity = 1000;
			bloc.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
		}

		json_spirit::mArray discoveredArray = it->second.get_array();
		for (size_t i = 0; i < discoveredArray.size(); i++)
		{
			DevIO::kit::DiscoveredHistoricalLink hlink; 
			DevIO::kit::DiscoveredData data;

			json_spirit::mObject dataObj = discoveredArray[i].get_obj();
			bool bhisto = dataObj["histo"].get_int();
			if(bhisto)
			{ 
				std::string histoAddress = blocName.empty()? "histo":(blocName +"_H");
				histo.setAddress(histoAddress);
				histo.setName(histoAddress);
			}
			
			std::string name = dataObj["dataName"].get_str();
			if (ActionReadWriteData::systemNames.count(name) != 0)
				name = "REMOTE" + name;

			data.setAddress(name);
			data[DEVIO_ID_PARAMETER_DESCRIPTION] = name;

			USHORT format = dataObj["format"].get_int();
			data.setType(e_DEVIO_Objects(format));

			USHORT type = dataObj["type"].get_int();
			data.sHeaderIO.usIOType = type;

			if((format == DEVIO_DATA_STRING) || (format == DEVIO_DATA_ARRAY))
			{
				USHORT size = dataObj["size"].get_int();
				data.sElectricalValue.sBuffer.usLengthMax = size;


				USHORT element = dataObj["element"].get_int();
				data.sElectricalValue.sBuffer.usObjectType = element;
			}

			if(!blocName.empty())
				bloc.add(data);
			else
				m_discoveredEquipment.add(data);	

			if(bhisto)
			{
				hlink.setBlocAddress(blocName);
				hlink.setDataLinkAddress(name);
				hlink.setDataAddress(name);
				hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = data[ DEVIO_ID_PARAMETER_DESCRIPTION ];
				hlink.setInfoFlags(DEVIO_NO_FLAG);
				histo.add(hlink);
			}
		}

		if(!histo.empty())
			m_discoveredEquipment.add(histo);

		if(!bloc.empty())
			m_discoveredEquipment.add( bloc );	

		if(!equipmentParameters.empty())
			sprintf((PSZ) m_discoveredEquipment.aucParameters ,"%s",equipmentParameters.c_str());

		m_discoveredEquipment[DEVIO_ID_PARAMETER_DESCRIPTION] = (PCHAR)m_discoveryRequest->aucEquipmentDescription;
	}

	m_discoveredEquipment.setState(DEVIO_OK);
	m_discoveredEquipment.apply(m_discoveryRequest.data());
	return sendACK(evnt.m_msgInfo.topicName, evnt.m_msgInfo.qos, evnt.m_msgInfo.msgid, Completed);
}

Action::Result ActionDiscovery::sendACK(const std::string& topicName, const std::string& qos, const std::string& msgid, Action::Result res)
{
	// Envoyer l'acquittement.
	std::string AcknowledgeMsg = "Acknowledge received discovered data for equipment name: " + std::string((PSZ) m_discoveryRequest->sHeader.sPassport.sId.aucName);
	std::string ack = std::string(topicName.c_str(), topicName.size() + 1) + std::string(qos.c_str(), qos.size() + 1)  
							+ "ack" + std::string(AcknowledgeMsg.c_str(), AcknowledgeMsg.size() + 1) + msgid;

	USHORT ackResult = DevIOLnkSend( (PSZ) m_equipment.id.channelInterface.c_str(),
							(PSZ) m_equipment.id.channelAddress.c_str(),
							(PSZ) m_equipment.id.equipmentCallAddress.c_str(),
							DEVIO_RID_SEND_WITH_NO_ACK,
							static_cast<ULONG>( ack.size() ),
							(PBYTE) ack.data(),
							0 );
	if(ackResult != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): failed to send ack(msgId %s)") 
				% m_equipment.id
				% msgid;
		m_equipment.stopTimer();
		return Failed;
	}

	m_equipment.stopTimer();
	return res;
}

}}