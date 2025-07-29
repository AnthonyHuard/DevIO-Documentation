//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2020					  |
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

void ActionDiscovery::ackRequestWithError(USHORT usError)
{
	m_discoveredEquipment.setState( usError );
	m_discoveryRequest.data()->sHeader.sStatus.usEquipment = usError;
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
		ackRequestWithError(DEVIO_EQUIPMENT_DISCONNECTION);
		return Failed;
	}

	json_spirit::mObject data;
	data[Interface::global().deviceIdKey()] =  m_equipment.id.equipmentAddress;	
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
		ackRequestWithError(DEVIO_NO_OK);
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

		ackRequestWithError(DEVIO_NO_OK);
		sendACK(evnt.m_msgInfo.topicName, evnt.m_msgInfo.qos, evnt.m_msgInfo.msgid);
		return Failed;
	}

	if (jsonMessage.type() != json_spirit::obj_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): not a JSON object")% m_equipment.id;
		ackRequestWithError(DEVIO_NO_OK);
		sendACK(evnt.m_msgInfo.topicName, evnt.m_msgInfo.qos, evnt.m_msgInfo.msgid);
		return Failed;
	}

	json_spirit::mObject discoveredObj = jsonMessage.get_obj();
	json_spirit::mObject::const_iterator it = discoveredObj.find("data");
	if (it == discoveredObj.end())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): data not found") % m_equipment.id;
		ackRequestWithError(DEVIO_NO_OK);
		sendACK(evnt.m_msgInfo.topicName, evnt.m_msgInfo.qos, evnt.m_msgInfo.msgid);
		return Failed;
	}

	if (it->second.type() != json_spirit::obj_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) data not a JSON OBJ_TYPE") % m_equipment.id;
		ackRequestWithError(DEVIO_NO_OK);
		sendACK(evnt.m_msgInfo.topicName, evnt.m_msgInfo.qos, evnt.m_msgInfo.msgid);
		return Failed;
	}

	json_spirit::mObject data = it->second.get_obj();
	if(Interface::global().discoverParam())
	{
		it = discoveredObj.find("equipmentParameters");
		if (it == discoveredObj.end())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): equipmentParameters not found") % m_equipment.id;
			ackRequestWithError(DEVIO_NO_OK);
			sendACK(evnt.m_msgInfo.topicName, evnt.m_msgInfo.qos, evnt.m_msgInfo.msgid);
			return Failed;
		}

		if (it->second.type() != json_spirit::str_type)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) equipmentParameters not a STR_TYPE") % m_equipment.id;
			ackRequestWithError(DEVIO_NO_OK);
			sendACK(evnt.m_msgInfo.topicName, evnt.m_msgInfo.qos, evnt.m_msgInfo.msgid);
			return Failed;
		}

		std::string equipmentParameters = it->second.get_str();
		strncpy((PSZ)m_discoveredEquipment.aucParameters, equipmentParameters.c_str(), sizeof m_discoveredEquipment.aucParameters - 1);
	}
	
	std::map<std::string, std::string> blocParameters;
	// process empty bloc first
	bool first = true;
	it = data.find("");
	if (it == data.end())
	{
		first = false;
		it = data.begin();
	}
	for (; it!= data.end(); it++)
	{
		std::string blocName = it->first; // bloc name
		if (blocName.empty() && !first)
			continue;

		bool noBloc = false;
		if (blocName.empty()) noBloc = true;
		json_spirit::mArray discoveredArray = it->second.get_array();
		for (size_t i = 0; i < discoveredArray.size(); i++)
		{
			DevIO::kit::DiscoveredHistoricalLink hlink; 
			DevIO::kit::DiscoveredData data;
			json_spirit::mObject dataObj = discoveredArray[i].get_obj();
			// histo
			auto io = dataObj.find("histo");
			bool bhisto = (io != dataObj.end() && io->second.type() == json_spirit::int_type && !io->second.is_null()) ? io->second.get_int() : 0;
			// data name
			io = dataObj.find(Interface::global().sensorIdKey());
			if(io == dataObj.end() || io->second.type() != json_spirit::str_type || io->second.is_null())
			{
				ackRequestWithError(DEVIO_NO_OK);
				sendACK(evnt.m_msgInfo.topicName, evnt.m_msgInfo.qos, evnt.m_msgInfo.msgid);
				return Failed;
			}

			std::string name = io->second.get_str();
			if (ActionReadWriteData::systemNames.count(name) != 0)
				name = "REMOTE" + name;

			data.setAddress(name);	

			boost::regex re("Blocks\\:(.*)\\:\\_State");
			boost::cmatch m;
			if (blocName.empty() && boost::regex_match(name.c_str(), m, re))
			{
				// bloc name
				blocName = m.str(1);
				// data name
				std::string prefix = statePrefix(blocName);
				name = prefix + "_REMOTE_State";

				auto ip = dataObj.end();
				if ((ip = dataObj.find("parameters")) != dataObj.end() && ip->second.type() == json_spirit::str_type)
					blocParameters[blocName] = ip->second.get_str();
			}
			// descr
			io = dataObj.find(Interface::global().descrKey());
			if (io != dataObj.end() && io->second.type() == json_spirit::str_type && !io->second.is_null())
			{
				std::string descr = io->second.get_str();
				data[DEVIO_ID_PARAMETER_DESCRIPTION] = descr;
			}
			else
				data[DEVIO_ID_PARAMETER_DESCRIPTION] = name;
	
			// format
			io = dataObj.find("format");
			if(io == dataObj.end() || io->second.type() != json_spirit::int_type || io->second.is_null())
			{
				ackRequestWithError(DEVIO_NO_OK);
				sendACK(evnt.m_msgInfo.topicName, evnt.m_msgInfo.qos, evnt.m_msgInfo.msgid);
				return Failed;
			}

			USHORT format = io->second.get_int();
			data.setType(e_DEVIO_Objects(format));
			// type
			io = dataObj.find("type");
			if(io == dataObj.end() || io->second.type() != json_spirit::int_type || io->second.is_null())
			{
				ackRequestWithError(DEVIO_NO_OK);
				sendACK(evnt.m_msgInfo.topicName, evnt.m_msgInfo.qos, evnt.m_msgInfo.msgid);
				return Failed;
			}

			USHORT type = io->second.get_int();
			data.sHeaderIO.usIOType = type;
			if(Interface::global().discoverParam())
			{
				// parameters
				io = dataObj.find("parameters");
				if (io != dataObj.end() && io->second.type() == json_spirit::str_type && !io->second.is_null())
				{
					std::string parameters = io->second.get_str();
					strncpy((PSZ)data.sHeaderIO.aucParameters, parameters.c_str(), sizeof data.sHeaderIO.aucParameters - 1);
				}
			}
			// family
			io = dataObj.find("family");
			if(io != dataObj.end() && io->second.type() == json_spirit::int_type && !io->second.is_null())
			{
				USHORT family = io->second.get_int();
				data.sHeader.usEvenFamilly = family;
			}

			bool archive = false;
			io = dataObj.find("archive");
			if (io != dataObj.end() && io->second.type() == json_spirit::bool_type && !io->second.is_null())
			{
				archive = io->second.get_bool();
				if (archive) data.sHeader.ulClients |= DEVIO_EXCEL;		
			}

			bool lastValue = false;
			io = dataObj.find("lastValue");
			if (io != dataObj.end() && io->second.type() == json_spirit::bool_type && !io->second.is_null())
			{
				lastValue = io->second.get_bool();
				if (lastValue) data.sHeader.ulClients |= DEVIO_ARCHIVES_REALTIME;
			}

			if((format == DEVIO_DATA_STRING) || (format == DEVIO_DATA_ARRAY))
			{
				io = dataObj.find("size");
				if(io == dataObj.end() || io->second.type() != json_spirit::int_type || io->second.is_null())
				{
					ackRequestWithError(DEVIO_NO_OK);
					sendACK(evnt.m_msgInfo.topicName, evnt.m_msgInfo.qos, evnt.m_msgInfo.msgid);
					return Failed;
				}

				USHORT size = io->second.get_int();
				data.sElectricalValue.sBuffer.usLengthMax = size;
				
				io = dataObj.find("element");
				if(io == dataObj.end() || io->second.type() != json_spirit::int_type || io->second.is_null())
				{
					ackRequestWithError(DEVIO_NO_OK);
					sendACK(evnt.m_msgInfo.topicName, evnt.m_msgInfo.qos, evnt.m_msgInfo.msgid);
					return Failed;
				}

				USHORT element = io->second.get_int();
				data.sElectricalValue.sBuffer.usObjectType = element;
			}

			if (!blocName.empty())
			{
				DiscoveredBlocMap::iterator db = m_discoveredBloc.find(blocName);
				if (db == m_discoveredBloc.end())
				{
					DevIO::kit::DiscoveredBloc bloc;
					if (lastValue && !(bloc.sHeader.ulClients & DEVIO_ARCHIVES_REALTIME))
						bloc.sHeader.ulClients |= DEVIO_ARCHIVES_REALTIME;

					if (archive && !(bloc.sHeader.ulClients & DEVIO_EXCEL))
						bloc.sHeader.ulClients |= DEVIO_EXCEL;

					auto parameters = blocParameters[blocName];
					const std::string singlewrite = "-SINGLEWRITE";
					size_t p = parameters.find(singlewrite);
					if (p != std::string::npos
						&& (p == 0 || parameters[p - 1] == ' ')
						&& (p == parameters.length() - singlewrite.length() || parameters[p + singlewrite.length()] == ' '))
					{
						bloc.setParameters(singlewrite);
					}

					bloc.setAddress(blocName);
					bloc.sHeaderIO.ulPeriodicity = 1000;
					bloc.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
					bloc.add(data);
					m_discoveredBloc.insert(std::pair<std::string, DevIO::kit::DiscoveredBloc>(blocName, bloc));
				}
				else
					db->second.add(data);
			}
			else
			{
				data.sHeaderIO.ulPeriodicity = 1000;
				m_discoveredEquipment.add(data);
			}
				
			if(bhisto)
			{
				hlink.setBlocAddress(blocName);
				hlink.setDataLinkAddress(name);
				hlink.setDataAddress(name);
				hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = data[ DEVIO_ID_PARAMETER_DESCRIPTION ];
				hlink.setInfoFlags(DEVIO_NO_FLAG);

				std::string histoAddress = blocName.empty() ? "histo" : (blocName + "_H");
				DiscoveredHistoricalMap::iterator dh = m_discoveredHistorical.find(histoAddress);
				if (dh == m_discoveredHistorical.end())
				{
					DevIO::kit::DiscoveredHistorical histo;
					histo.setAddress(histoAddress);
					histo.setName(histoAddress);
					histo.add(hlink);
					m_discoveredHistorical.insert(std::pair<std::string, DevIO::kit::DiscoveredHistorical>(histoAddress, histo));
				}
				else
					dh->second.add(hlink);
			}
			if (noBloc) blocName.clear();
		}
		if (first)
		{
			first = false;
			it = data.begin();
		}
	}

	for (DiscoveredBlocMap::iterator it = m_discoveredBloc.begin(); it != m_discoveredBloc.end(); ++it)
	{
		if (it->second.empty())
			continue;
		m_discoveredEquipment.add(it->second);
	}

	for (DiscoveredHistoricalMap::iterator it = m_discoveredHistorical.begin(); it != m_discoveredHistorical.end(); ++it)
	{
		if (it->second.empty())
			continue;
		m_discoveredEquipment.add(it->second);
	}

	m_discoveredEquipment[DEVIO_ID_PARAMETER_DESCRIPTION] = (PCHAR)m_discoveryRequest->aucEquipmentDescription;
	ackRequestWithError(DEVIO_OK);
	sendACK(evnt.m_msgInfo.topicName, evnt.m_msgInfo.qos, evnt.m_msgInfo.msgid);
	return Completed;
}

std::string ActionDiscovery::statePrefix(const std::string& blocName)
{
	std::string prefix = blocName;
	size_t pos = prefix.find('_'); // obtenir la première occurrence de '_'
	if (pos != std::string::npos)
		prefix.erase(pos);

	return prefix;
}

void ActionDiscovery::sendACK(const std::string& topicName, const std::string& qos, const std::string& msgid)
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
	}
	m_equipment.stopTimer();
}

Action::Result ActionDiscovery::processEvent(const EventTimerEquipment& event)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n equipment(%s): action time out (ActionDiscovery) ")
		% m_equipment.id.equipmentAddress;

	m_equipment.stopTimer();
	ackRequestWithError(DEVIO_NOT_FOUND);
	return Failed;
}
}}