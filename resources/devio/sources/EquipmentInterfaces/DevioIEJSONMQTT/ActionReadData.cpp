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
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "ActionReadData.h"
#include "Equipment.h"
#include "interface.h"

namespace DevIO { namespace JsonMQTTIE {

// class ActionReadData
ActionReadData::ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
	, m_readRealDataCompleted(false)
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

	setAllDataState( DEVIO_NO_BD_REFRESH);
	// Récupérer les ARRAY !!.
	std::vector<Equipment::s_msgInfo> *msgs = m_equipment.getMsgInfo();
	auto it = msgs->begin();	
	while (it != msgs->end())
	{
		std::string acknowledgeMsg = "";
		std::string blocAddress((PSZ)m_readWriteRequest->aucBlocAddress);
		if(!it->blocAddress.empty() && it->blocAddress != blocAddress)
		{
			++it;
			continue;
		}

		if(m_readRealDataCompleted)
		{
			if(!additionalMessage(it->dataArray, acknowledgeMsg)) // Lecture réussie, vérifications s'il n'y a pas un complément.
			{
				m_request = m_readWriteRequest.data();
				m_readWriteRequest = DevIOAutoRequest<DEVIO_SRV_READWRITE>();	
				m_equipment.startTimer(0);
				return StillActive;
			}

			m_readRealDataCompleted = false;
		}

		if(!readRealData(it->dataArray, acknowledgeMsg))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): read data from message id %s failed") 
					% m_equipment.id
					% it->msgid;
			
			if(!sendACK(it->topicName, it->qos, it->msgid, acknowledgeMsg))
			{
				setAllDataState( DEVIO_NO_OK);
				return Failed;
			}

			it = msgs->erase(it);
			if(!msgs->empty())
				continue;
			else
			{
				setAllDataState( DEVIO_NO_OK);
				return Failed;
			}
		}

		if(m_readRealDataCompleted)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s): read data from message id %s completed") 
					% m_equipment.id
					% it->msgid;

			acknowledgeMsg = "Acknowledge " + std::string((PSZ) m_readWriteRequest->sHeader.sPassport.sId.aucName);
			if(!sendACK(it->topicName, it->qos, it->msgid, acknowledgeMsg))
			{
				setAllDataState( DEVIO_NO_OK);
				return Failed;
			}

			it = msgs->erase(it);
			continue;
		}
		else
			++it;
	}

	m_equipment.restartInactivityTimer();
	return Completed;
}

Action::Result ActionReadData::processEvent(const EventTimerEquipment & event)
{
	m_equipment.unsolReadData(m_request);
	return Completed;
}

bool ActionReadData::additionalMessage(json_spirit::mArray& dataArray, std::string& acknowledgeMsg)
{
	json_spirit::mArray::iterator it = dataArray.begin();
	for (; it!= dataArray.end(); ++it)
	{
		json_spirit::mObject obj = it->get_obj();
		if(obj.empty())
		{
			acknowledgeMsg = "object data empty";
			return false;
		}

		// get data address
		std::string dataAddress = "";
		json_spirit::mObject::iterator it = obj.find("dataName");
		if (it  != obj.end() && (it->second.type() == json_spirit::str_type) )
			dataAddress = it->second.get_str();
		else
			continue;

		if(dataAddress.empty())
			continue;

		bool remote = systemNames.find(dataAddress) != systemNames.end();
		for (USHORT i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
		{
			DEVIO_SRV_OBJECT& object = m_readWriteRequest->sObject[i];
			std::string address = std::string((PSZ)object.aucAddress);
			if (remote && (("REMOTE" + dataAddress) != address))
				continue;
			if (!remote && (dataAddress != address))
				continue;

			if (object.usState != DEVIO_NO_BD_REFRESH) // La donnée est déjà traitée dans le premier message reçu.
				return false;
		}
	}

	return true;

}

bool ActionReadData::readRealData(json_spirit::mArray& dataArray, std::string& acknowledgeMsg)
{
	json_spirit::mArray::iterator it = dataArray.begin();
	for (; it!= dataArray.end(); ++it)
	{
		json_spirit::mObject obj = it->get_obj();
		if(obj.empty())
		{
			acknowledgeMsg = "object data empty";
			return false;
		}

		// get data address
		std::string dataAddress = "";
		json_spirit::mObject::iterator it = obj.find("dataName");
		if (it  != obj.end() && (it->second.type() == json_spirit::str_type) )
			dataAddress = it->second.get_str();
		else
			continue;

		if(dataAddress.empty())
			continue;

		if(!setData(dataAddress, acknowledgeMsg, obj))
			return false;
	}

	return true;
}

bool ActionReadData::setData(const std::string& dataAddress, std::string& acknowledgeMsg, json_spirit::mObject& dataObject)
{
	bool remote = systemNames.find(dataAddress) != systemNames.end();

	DevIOTime now = DevIOTime::now();
	for (USHORT i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
	{
		DEVIO_SRV_OBJECT& object = m_readWriteRequest->sObject[i];
		DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
		std::string address = std::string((PSZ)object.aucAddress);
		
		if (remote && (("REMOTE" + dataAddress) != address))
			continue;
		if (!remote && (dataAddress != address))
			continue;

		json_spirit::mObject::iterator it = dataObject.find("timestamp");
		if (it != dataObject.end())
		{
			if (it->second.type() == json_spirit::str_type)
			{
				std::string timestamp = it->second.get_str();
				if(!objectsTime(timestamp, object))
				{
					acknowledgeMsg = "timestamp error";
					return false;
				}
			}
			else if (it->second.type() == json_spirit::int_type)
			{
				unsigned __int64 ts = it->second.get_uint64();
				object.sTime.ulTimeT = ULONG(ts / 1000UL);
				object.sTime.usMs = USHORT(ts % 1000UL);
			}
		}
		else
			object.sTime = now;


		it = dataObject.find("dataValue");
		if (it  == dataObject.end())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): value not found in json file") % m_equipment.id;
			acknowledgeMsg = "value not found in json file";
			return false;
		}

		switch (it->second.type())
		{
		case json_spirit::bool_type:
			object.usState = devioValue << it->second.get_bool();
			break;
		case json_spirit::int_type:
			object.usState = devioValue << it->second.get_int();
			break;
		case json_spirit::real_type:
			object.usState = devioValue << it->second.get_real();
			break;
		case json_spirit::str_type:
			object.usState = devioValue << it->second.get_str();
			break;
		default:
			return false;
		}

		it = dataObject.find("dataState");
		if (it != dataObject.end() && it->second.type() == json_spirit::int_type)
		{
			USHORT opcState = USHORT(it->second.get_int());
			e_DEVIO_Status devioState;
			
			opcState2DevioState(devioState, opcState);
			setDataState(devioState, i);
		}

		m_readRealDataCompleted = true;
		break;
	}

	return true;
}
void ActionReadData::opcState2DevioState(enum e_DEVIO_Status & usDevioStatus, USHORT usOPCState)
{
	switch(usOPCState)
	{
		case OPCDEVIO_QUALITY_BAD:
			usDevioStatus = DEVIO_NO_OK;  
			break;
		case OPCDEVIO_QUALITY_UNCERTAIN:
			usDevioStatus = DEVIO_ILLEGAL;  
			break;
		case OPCDEVIO_QUALITY_GOOD:
			usDevioStatus = DEVIO_OK;      
			break;
		case OPCDEVIO_QUALITY_CONFIG_ERROR:
			usDevioStatus = DEVIO_BAD_CONFIG;
			break;
		case OPCDEVIO_QUALITY_NOT_CONNECTED:
			usDevioStatus = DEVIO_DISCONNECTION;
			break;
		case OPCDEVIO_QUALITY_OUT_OF_SERVICE:
			usDevioStatus = DEVIO_BAD_OBJECT;  
			break;
		case OPCDEVIO_QUALITY_LAST_USABLE:
			usDevioStatus = DEVIO_TEMPORIZE;  
			break;
		default: 
			 usDevioStatus = DEVIO_NO_OK; 
			break;
	}
}

bool ActionReadData::sendACK(const std::string& topicName, const std::string& qos, const std::string& msgid, const std::string& acknowledgeMsg)
{
	// Envoyer l'acquittement.
	std::string ack = std::string(topicName.c_str(), topicName.size() + 1) + std::string(qos.c_str(), qos.size() + 1)  
							+ "ack" + std::string(acknowledgeMsg.c_str(), acknowledgeMsg.size() + 1) + msgid;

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
		return false;
	}

	return true;
}
}}