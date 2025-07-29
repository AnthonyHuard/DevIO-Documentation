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
#include "EventChannel.h"
#include "Equipment.h"
#include "ActionWriteData.h"
#include "ActionWriteOneData.h"

namespace DevIO { namespace AMDPIE {

// class ActionWriteData

ActionWriteData::ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
	, m_isOk(false)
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
	
	if ( (m_readWriteRequest->aucBlocAddress[0] == '\0' && m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT) ||
		(m_readWriteRequest->aucBlocAddress[0] != '\0' && m_readWriteRequest->usBlocTypeIO == DEVIO_INPUT) )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad IO Type for output")
			% m_equipment.id;
		setAllDataState( DEVIO_ILLEGAL );
		return Failed;
	}
	
	if (!m_readWriteRequest->usNumberOfData)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): No Data") % m_equipment.id;
		setAllDataState(DEVIO_ILLEGAL);
		return Failed;
	}

	m_currentData = 0;
	return startSubAction( new ActionWriteOneData(m_equipment,(PSZ)m_readWriteRequest->aucBlocAddress, m_readWriteRequest->sObject[m_currentData]), this, &ActionWriteData::subActionWriteOneDataCompleted);
	
	return Completed;
}
Action::Result ActionWriteData::subActionWriteOneDataCompleted(Result subActionResult, ActionWriteOneData & subAction)
{
	m_readWriteRequest->sObject[m_currentData].usState = subAction.failureReason();
	m_currentData += 1;

	if (m_currentData >= m_readWriteRequest->usNumberOfData)
	{
		if (strstr((PSZ)m_readWriteRequest->aucBlocAddress,"#") && !m_isOk) // Fin d'écriture, envoyer les données!!
		{
			m_isOk = true;
			return startSubAction( new ActionWriteOneData(m_equipment, (PSZ)m_readWriteRequest->aucBlocAddress, m_readWriteRequest->sObject[m_currentData], m_isOk), this, &ActionWriteData::subActionWriteOneDataCompleted);
		}

		return Completed;
	}

	return startSubAction( new ActionWriteOneData(m_equipment, (PSZ)m_readWriteRequest->aucBlocAddress, m_readWriteRequest->sObject[m_currentData]), this, &ActionWriteData::subActionWriteOneDataCompleted);
}

ActionWriteOneData::ActionWriteOneData(Equipment & equipment, const std::string& blocAddress, DEVIO_SRV_OBJECT & sObject, bool isOk)
	: ActionData( equipment )
	, m_blocAddress(blocAddress)
	, m_object(sObject)
	, m_isOk(isOk)
{
}

std::string ActionWriteOneData::traceName() const
{
	return "writing one data";
}

Action::Result ActionWriteOneData::start()
{
	boost::regex ra("#([0-9]+)(\\/.*)?");
	boost::cmatch mr;
	if(m_isOk)
	{
		if (boost::regex_match( m_blocAddress.c_str(), mr, ra ) )
		{
			size_t amdpNO =  atoi( mr.str(1).c_str() );
			return sendMessage(amdpNO);
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad data address") % m_equipment.id;
			setDataState(DEVIO_BAD_CONFIG);
			return Failed;
		}
	}
	else
	{   
		if (boost::regex_match( (PSZ)m_object.aucAddress, mr, ra ) )
		{
			size_t amdpNO =  atoi( mr.str(1).c_str() );
			return sendMessage(amdpNO);
		}
		else if(boost::regex_match( m_blocAddress.c_str(), mr, ra ))
		{
			size_t amdpNO =  atoi( mr.str(1).c_str() );
			std::string dataAddress = std::string(reinterpret_cast<const char*>(m_object.aucAddress));
			if(amdpNO == 10 && (dataAddress == "num" ||
				dataAddress == "gang_count" ||dataAddress == "torque_unit"))
			{
				return Completed;

			}
			m_failureReason = setRPCArgs(m_object, amdpNO); // Enregistré les données pour les envoyées ensemble à la fin.
			if (m_failureReason != DEVIO_OK)
			{
				setDataState(m_failureReason);
				return Failed;
			}
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad data address") % m_equipment.id;
			setDataState(DEVIO_BAD_CONFIG);
			return Failed;
		}
	}
		
	return Completed;
}
Action::Result ActionWriteOneData::sendMessage(size_t amdpNO)
{
	std::string s_jsonrpc;
	if(amdpNO == 10 || amdpNO == 14)
	{
		boost::regex ra("#[0-9]+\\/([1-8])\\/?([0-9]+)?"); // Program number [1-8] & Step number 8 en dehors du step réservé au reverse.
		boost::cmatch mr;
		if (boost::regex_match( m_blocAddress.c_str(), mr, ra ) )
		{
			USHORT num =  0 , stepnum = 0;
			if(!mr.str(1).empty())
				num = atoi( mr.str(1).c_str() );
			if(!mr.str(2).empty())
				stepnum = atoi( mr.str(2).c_str() );

			m_failureReason = parseAddressOneData(m_object, s_jsonrpc, amdpNO, num, stepnum);
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : Bad bloc  address -> %s ") % m_equipment.id % m_blocAddress;
			setDataState(DEVIO_BAD_CONFIG);
			return Failed;
		}
	}
	else
		m_failureReason = parseAddressOneData(m_object, s_jsonrpc, amdpNO);
	
	if (m_failureReason != DEVIO_OK)
	{
		setDataState(m_failureReason);
		return Failed;
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s) : Message sent: %s ") % m_equipment.id % s_jsonrpc;

	std::string s_qos = (m_equipment.getQos().empty()? Interface::global().qos() : m_equipment.getQos());
	//Topic : L'adresse de l'équipement/rpc. 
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
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ");
		return Failed;
	}
	
	if(amdpNO == 9) // lecture des résultats
		return Completed;

	m_equipment.startTimer();
	return StillActive;
}
Action::Result ActionWriteOneData::processEvent(const EventChannel & evt)
{
	std::string frame = evt.m_msgInfo.frame;
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s) : ActionWriteOneData Message received: %s") % m_equipment.id % frame;

	json_spirit::mValue jsonData;
	if(!json_spirit::read_string(frame, jsonData))
		return sendACK(evt.m_msgInfo.topicName, evt.m_msgInfo.qos, evt.m_msgInfo.msgid, evt.m_msgInfo.reqid, Failed);

	json_spirit::mObject result;
	bool isError = false;
	json_spirit::mObject obj = jsonData.get_obj();
	if(decodeRpcJSON(obj,result,isError) != DEVIO_OK && isError)
	{
		getError(obj);
		return sendACK(evt.m_msgInfo.topicName, evt.m_msgInfo.qos, evt.m_msgInfo.msgid, evt.m_msgInfo.reqid, Failed);
	}

	return sendACK(evt.m_msgInfo.topicName, evt.m_msgInfo.qos, evt.m_msgInfo.msgid, evt.m_msgInfo.reqid, Completed);
}

Action::Result ActionWriteOneData::sendACK(const std::string& topicName, const std::string& qos, const std::string& msgid, const std::string& reqid, Action::Result res)
{
	// supprimer l'ID de la demande
	m_equipment.removeRequestID(reqid);

	// Envoyer l'acquittement.
	std::string AcknowledgeMsg = "Acknowledge "+ std::string((PSZ) m_object.aucAddress);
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

void ActionWriteOneData::setDataState(USHORT usState)
{
	DevIOTime now = DevIOTime::now();
	if(m_object.usState != DEVIO_TEMPORIZE)
	{
		m_object.usState = usState;
		m_object.sTime = now;
	}
}
} }
