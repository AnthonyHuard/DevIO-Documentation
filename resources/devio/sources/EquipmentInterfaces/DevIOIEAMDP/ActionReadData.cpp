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
   #pragma warning( disable : 4275 4786 4503 4251 )
#endif

#include "stdafx.h"
#include "Interface.h"
#include "ActionReadData.h"
#include "ActionReadOneBloc.h"
#include "ActionReadOneData.h"
#include "Equipment.h"
#include "EventChannel.h"

namespace DevIO { namespace AMDPIE {
// class ActionReadData
ActionReadData::ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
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

	if ( (m_readWriteRequest->aucBlocAddress[0] == '\0' && m_readWriteRequest->sObject[0].usTypeIO == DEVIO_OUTPUT) ||
		(m_readWriteRequest->aucBlocAddress[0] != '\0' && m_readWriteRequest->usBlocTypeIO == DEVIO_OUTPUT) )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : Bad IO Type for input")
			% m_equipment.id;
		setAllDataState( DEVIO_ILLEGAL );
		return Failed;
	}

	if (m_readWriteRequest->aucBlocAddress[0] == '#')
		return startSubAction( new ActionReadOneBloc(m_equipment, m_readWriteRequest), this, &ActionReadData::subActionReadOneBlocCompleted);

	return Completed;
}

Action::Result ActionReadData::subActionReadOneBlocCompleted(Result subActionResult, ActionReadOneBloc & subAction)
{
	if (subActionResult == Failed && m_nbRetry < m_equipment.getRetryMax())
	{
		m_nbRetry += 1;
		return startSubAction( new ActionReadOneBloc(m_equipment, m_readWriteRequest), this, &ActionReadData::subActionReadOneBlocCompleted);
	}

	if (subActionResult == Failed)
	{
		setAllDataState(subAction.failureReason());
		return Failed;
	}

	m_nbRetry = 0;
	return Completed;
}

Action::Result ActionReadData::subActionReadOneDataCompleted(Result subActionResult, ActionReadOneData & subAction)
{
	if (subActionResult == Failed && m_nbRetry < m_equipment.getRetryMax())
	{
		m_nbRetry += 1;
		return startSubAction( new ActionReadOneData(m_equipment, m_readWriteRequest->sObject[m_currentData]), this, &ActionReadData::subActionReadOneDataCompleted);
	}

	m_nbRetry = 0;
	m_readWriteRequest->sObject[m_currentData].usState = subAction.failureReason();
	m_currentData += 1;

	return startSubAction( new ActionReadOneData(m_equipment, m_readWriteRequest->sObject[m_currentData]), this, &ActionReadData::subActionReadOneDataCompleted);
}
ActionReadOneBloc::ActionReadOneBloc(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionData( equipment )
	, m_readWriteRequest(readWriteRequest)
{
}

std::string ActionReadOneBloc::traceName() const
{
	return "reading one bloc";
}

Action::Result ActionReadOneBloc::start()
{
	m_failureReason = DEVIO_BAD_CONFIG;
	std::string s_jsonrpc = "";
	size_t amdpNO;
	
	std::string blocAddress = std::string((PSZ)m_readWriteRequest->aucBlocAddress);
	boost::regex ra("#([0-9]+).*");
	boost::cmatch mr;
	if (boost::regex_match(blocAddress.c_str(), mr, ra ) )
		amdpNO =  atoi( mr.str(1).c_str());	

	if(amdpNO == 10  || amdpNO == 14)
	{
		boost::regex ra("#[0-9]+\\/([1-8])\\/?([0-9]+)?"); // Program number [1-8] & Step number 8 en dehors du step réservé au reverse.
		boost::cmatch mr;
		if (boost::regex_match( blocAddress.c_str(), mr, ra ) )
		{
			USHORT num =  0 , stepnum = 0;
			if(!mr.str(1).empty())
				num = atoi( mr.str(1).c_str() );
			if(!mr.str(2).empty())
				stepnum = atoi( mr.str(2).c_str() );

			m_failureReason = parseAddressOneBloc(s_jsonrpc, amdpNO, num, stepnum);
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : Bad bloc address -> %s ") % m_equipment.id % blocAddress;
			return Failed;
		}
	}
	else
		m_failureReason = parseAddressOneBloc(s_jsonrpc, amdpNO);

	if (m_failureReason != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : invalid address: %s") % m_equipment.id % (PSZ)m_readWriteRequest->aucBlocAddress;
		return Failed;
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s) : Message sent: %s ") % m_equipment.id % s_jsonrpc;
	//Topic : L'adresse de l'équipement/rpc. 
	std::string s_qos = (m_equipment.getQos().empty()? Interface::global().qos() : m_equipment.getQos());
	std::string topic = m_equipment.id.equipmentAddress + "/rpc";
		std::string command = std::string(topic.c_str(), topic.size() + 1) + std::string(s_qos.c_str(), s_qos.size() + 1)  
						+  std::string(s_jsonrpc.c_str(), s_jsonrpc.size() + 1);
	m_failureReason = DevIOLnkSend( (PSZ) m_equipment.id.channelInterface.c_str(),
										(PSZ) m_equipment.id.channelAddress.c_str(),
										(PSZ) m_equipment.id.equipmentCallAddress.c_str(),
										DEVIO_RID_SEND_WITH_NO_ACK,
										static_cast<ULONG>( command.size() ),
										(PBYTE) command.data(),
										0 );

	if(m_failureReason != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): ActionReadOneBloc(failed to send message)")
			% m_equipment.id;
		return Failed;
	}
			
	m_equipment.startTimer();
	return StillActive;
}

Action::Result ActionReadOneBloc::processEvent(const EventChannel & evt)
{
	std::string frame = evt.m_msgInfo.frame;
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s) : Message received: %s") % m_equipment.id % frame;

	DevIOTime now = DevIOTime::now();
	json_spirit::mObject result;
	bool isError = false;

	json_spirit::mValue jsonData;
	if(!json_spirit::read_string(frame, jsonData))
		return sendACK(evt.m_msgInfo.topicName, evt.m_msgInfo.qos, evt.m_msgInfo.msgid, evt.m_msgInfo.reqid, Failed);

	json_spirit::mObject obj = jsonData.get_obj();
	m_failureReason = decodeRpcJSON(obj,result,isError);

	if(isError)
	{
		getError(obj);
		return sendACK(evt.m_msgInfo.topicName, evt.m_msgInfo.qos, evt.m_msgInfo.msgid, evt.m_msgInfo.reqid, Failed);
	}

	if(m_failureReason != DEVIO_OK)
		return sendACK(evt.m_msgInfo.topicName, evt.m_msgInfo.qos, evt.m_msgInfo.msgid, evt.m_msgInfo.reqid, Failed);

	for (USHORT i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
	{
		DEVIO_SRV_OBJECT& object = m_readWriteRequest->sObject[i];
		object.sTime = now;
		std::string address = std::string((PSZ)object.aucAddress);
		std::string search_address = "";

		if(strstr((PSZ)object.aucAddress,"ST_"))
		{
			address = address.erase(0,strlen("ST_"));
			search_address = "steps";
		}
		else if(strstr((PSZ)object.aucAddress,"RS_"))
		{
			address = address.erase(0,strlen("RS_"));
			search_address = "reverse_step";
		}
		else
			search_address = address;

		json_spirit::mObject::iterator it = result.find(search_address);
		if (it != result.end())
		{
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
			switch(it->second.type()) 
			{
				case json_spirit::obj_type:
					{
						json_spirit::mObject js_obj = it->second.get_obj();
						m_equipment.decodeAMDPObj(js_obj, object, devioValue, address);
					}
					break;
				case json_spirit::array_type:
					{
						json_spirit::mArray js_array = it->second.get_array();
						m_equipment.decodeAMDPArray(js_array, object, devioValue, address);
					}
					break;
				case json_spirit::str_type:
					m_equipment.amdpStringtoByte(object, devioValue, address, it->second.get_str());
					break;
				case json_spirit::bool_type: 
					object.usState = devioValue << it->second.get_bool();
					break;
				case json_spirit::int_type:
					object.usState = devioValue << it->second.get_int();
					break;
				case json_spirit::real_type: 
					object.usState = devioValue << it->second.get_real();
					break;
				default:
					break;
			}
		}
	}
	
	return sendACK(evt.m_msgInfo.topicName, evt.m_msgInfo.qos, evt.m_msgInfo.msgid, evt.m_msgInfo.reqid, Completed);
}
Action::Result ActionReadOneBloc::sendACK(const std::string& topicName, const std::string& qos, const std::string& msgid, const std::string& reqid, Action::Result res)
{
	// supprimer l'ID de la demande
	m_equipment.removeRequestID(reqid);

	// Envoyer l'acquittement.
	std::string AcknowledgeMsg = "Acknowledge " + std::string((PSZ) m_readWriteRequest->sHeader.sPassport.sId.aucName);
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

ActionReadOneData::ActionReadOneData(Equipment & equipment, DEVIO_SRV_OBJECT & sObject)
	: ActionData( equipment )
	, m_object(sObject)
{
}

std::string ActionReadOneData::traceName() const
{
	return "reading one data";
}

Action::Result ActionReadOneData::start()
{
	return Failed;
}

Action::Result ActionReadOneData::processEvent(const EventChannel & evt)
{
	return Failed;
}
} }