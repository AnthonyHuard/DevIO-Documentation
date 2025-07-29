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
   #pragma warning( disable : 4786 4275 4503 4251 )
#endif

#include "stdafx.h"
#include "Equipment.h"
#include "Interface.h"
#include "EventTimerEquipment.h"
#include "EventChannel.h"
#include "ActionData.h"

namespace DevIO { namespace AMDPIE {

	const Equipment::errStatus Equipment::m_errorStatus = boost::assign::map_list_of<std::string, ERROR_STATUS>("BATTERY", BATTERY)
		("INVALID_HALL_STATE", INVALID_HALL_STATE)
		("I2T", I2T)
		("OVER_CURRENT", OVER_CURRENT)
		("OVER_TEMPERATURE", OVER_TEMPERATURE)
		("CURRENT_OFFSET", CURRENT_OFFSET)
		("SHUNT_CALIBRATION", SHUNT_CALIBRATION)
		("TORQUE_OFFSET", TORQUE_OFFSET)
		("TRANSDUCER", TRANSDUCER)
		("STEP_TIMEOUT", STEP_TIMEOUT)
		("CONFIG_TIMEOUT", CONFIG_TIMEOUT)
		("OVER_TORQUE", OVER_TORQUE)
		("OVER_ANGLE", OVER_ANGLE)
		("UNDER_TORQUE", UNDER_TORQUE)
		("UNDER_ANGLE", UNDER_ANGLE)
		("EARLY_TRIGGER_RELEASE", EARLY_TRIGGER_RELEASE)
		("WATCH_DOG", WATCH_DOG)
		("STEPS_INCOMPLETE", STEPS_INCOMPLETE);

	const Equipment::stepType Equipment::m_stepType = boost::assign::map_list_of<std::string, STEP_TYPE>("TORQUE", TORQUE)
		("ANGLE", ANGLE);

	const Equipment::torqueUnit Equipment::m_torqueUnit = boost::assign::map_list_of<std::string, TORQUE_UNIT>("NM", NM)
		("DNM", DNM)
		("IN_LBS", IN_LBS)
		("FT_LBS", FT_LBS);

	const Equipment::joinType Equipment::m_joinType = boost::assign::map_list_of<std::string, JOIN_TYPE>("HARD", HARD)
		("SOFT", SOFT);

	const Equipment::direction Equipment::m_direction = boost::assign::map_list_of<std::string, DIRECTION>("CW", CW)
		("CCW", CCW);

	const Equipment::configMode Equipment::m_configMode = boost::assign::map_list_of<std::string, CONFIG_MODE>("INTERNAL", INTERNAL)
		("EXTERNAL", EXTERNAL)
		("ANY", ANY);


typedef void (Equipment::*StartNextAction)();

template<class Event>
void processEventForEquipment(const Event & evnt, Equipment & equipment, Equipment::ActionQueue & m_actions, StartNextAction startNextAction)
{
	// Remarque: m_actions et startNextAction sont transmis en arguments pour passer outre leur déclaration private dans Equipment.

	if ( m_actions.empty() )
	{
		// Reception d'un évenement inattendu
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Unexpected event for Equipment(%s)") % equipment.id;
		return;
	}

	try
	{
		// Poursuivre la 1ere action de la file
		Action::Result result = m_actions.front()->processEventBySubAction( evnt );
		if ( result == Action::StillActive )
		{
			// L'action se poursuivra à la réception du prochain évenement
			return;
		}

		m_actions.front()->traceEnd( result );
	}
	catch (const ServNT::Error &e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
			% equipment.id
			% e;

		// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
		m_actions.front()->cleanRecursively();
	}
	catch (const std::exception &e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
			% equipment.id
			% e.what();

		// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
		m_actions.front()->cleanRecursively();
	}


	// L'action est terminée. Dépiler l'action.
	m_actions.pop();

	// Commencer l'action suivante
	(equipment.*startNextAction)();
}

Equipment::Equipment(const EquipmentId & aId)
	: id( aId )
	, m_connected( false )
	, m_renamed( false )
	, m_unsollicitedCnx(false)
	, m_timer( 0 )
	, m_inactivityTimer( 0 )
	, m_inactivityTimeout( Interface::global().inactivityTimeout() )
	, m_retryMax(Interface::global().defaultMaxRetry())
	, m_timeOut(Interface::global().defaultTimeout())
{
}

Equipment::~Equipment()
{
	if ( m_timer )
		delete m_timer;

	if ( m_inactivityTimer )
		delete m_inactivityTimer;

	while ( !m_actions.empty() )
	{
		m_actions.front()->cleanRecursively();
		m_actions.pop();
	}
}

bool Equipment::connected() const
{
	return m_connected;
}

void Equipment::setConnected(bool connected)
{
	m_connected = connected;

	if ( m_connected )
		startInactivityTimer();
	else
		stopInactivityTimer();
}
bool Equipment::unsollicitedCnx() const
{
	return m_unsollicitedCnx;
}
void Equipment::setUnsollicitedCnx(bool unsollicitedCnx)
{
	m_unsollicitedCnx = unsollicitedCnx;
}
void Equipment::setInactivityTimeout(unsigned long timeout)
{
	m_inactivityTimeout = timeout;
}

void Equipment::startTimer(unsigned long delay)
{
	if (delay == 0)
		delay = m_timeOut;

	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nEquipment(%s): Waiting %d ms")
		% id
		% delay;

	if ( !m_timer )
		m_timer = new DevIOTimer(this, &Equipment::timerTimeout);

	m_timer->start(delay);
}

void Equipment::stopTimer()
{
	if ( m_timer )
	{
		delete m_timer;
		m_timer = 0;
	}
	startInactivityTimer();
}

void Equipment::timerTimeout(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent( new EventTimerEquipment(id, event ) );
}

bool Equipment::isUnneeded() const
{
	return !m_connected && m_actions.empty();
}

void Equipment::startAction(Action * pAction)
{
	Action::Ptr action(pAction);

	// Empiler l'action
	m_actions.push( action );

	if ( m_actions.size() == 1 )
	{
		// S'il n'y avait pas d'action en cours,
		// commencer l'action que l'on vient d'ajouter
		startNextAction();
	}
}

void Equipment::startNextAction()
{
	while ( !m_actions.empty() )
	{
		try
		{
			// Démarrer la 1ere action de la file
			Action::Result result = m_actions.front()->doStart();
			if ( result == Action::StillActive )
			{
				// L'action se poursuivra à la réception du prochain évenement
				return;
			}

			m_actions.front()->traceEnd( result );
		}
		catch (const ServNT::Error &e)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
				% id
				% e;

			// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
			m_actions.front()->cleanRecursively();
		}
		catch (const std::exception &e)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
				% id
				% e.what();

			// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
			m_actions.front()->cleanRecursively();
		}

		// L'action est terminée. Dépiler l'action, avant de commencer l'action suivante.
		m_actions.pop();
	}
}
void Equipment::inactivityTimerTimeout(const DevIOTimerEvent & evnt)
{
	Interface::global().eventManager.pushEvent(
		new EventTimerEquipmentInactivity( id, evnt )
		);
}

void Equipment::startInactivityTimer()
{
	if ( m_inactivityTimeout != 0 )
	{
		if ( !m_inactivityTimer )
			m_inactivityTimer = new DevIOTimer(this, &Equipment::inactivityTimerTimeout);

		m_inactivityTimer->start(m_inactivityTimeout * 1000UL);
	}
}

void Equipment::stopInactivityTimer()
{
	if ( m_inactivityTimer )
	{
		delete m_inactivityTimer;
		m_inactivityTimer = 0;
	}
}
void Equipment::renameTo( const EquipmentId& id )
{
	newId = id;
	m_renamed = true;
}

void Equipment::renameOk()
{
	m_renamed = false;
	const_cast<EquipmentId&>(id) = newId;
	newId = EquipmentId();
}
void Equipment::pushBackMsgInfo(s_msgInfo& msgInfo)
{
	m_mesg.push_back(msgInfo);
}
void Equipment::getMsgInfo(std::vector<s_msgInfo> &msgInfo)
{
	std::vector<Equipment::s_msgInfo>::reverse_iterator rit = m_mesg.rbegin();
	for (; rit!= m_mesg.rend(); ++rit)
	{
		msgInfo.push_back(*rit);
	}
}
void Equipment::eraseMsgInfo(const std::string& frame)
{
	 m_mesg.erase(
        std::remove_if(m_mesg.begin(), m_mesg.end(), [&](s_msgInfo& msgInfo) {
            return msgInfo.frame == frame;
        }),
        m_mesg.end());
}
bool Equipment::data()
{
	if(m_mesg.size())
		return true;

	return false;
}

void Equipment::unsollicitedDisconnect()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): unsollicited disconnection") % id;

	USHORT unsollicitedCallResult = DevIOReqUnsollicitedCall2(
		(PSZ)Interface::global().serverName().c_str(),
		DEVIO_RID_UNSOLLICITED_DISCONNECTION,
		(PSZ)id.channelInterface.c_str(),
		(PSZ)id.channelAddress.c_str(),
		(PSZ)id.equipmentAddress.c_str(),
		"",
		(PSZ)Interface::global().internalName().c_str());

	if (unsollicitedCallResult != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Error %s in DevIOReqUnsollicitedCall(UNSOLLICITED_DISCONNECTION)")
			% id
			% DevIOStatus2Text((e_DEVIO_Status)unsollicitedCallResult);
	}

	if(m_mesg.size() && !getKnownByDevio())
		mqttAck("DEVIO unknown Equipment");
	
	setConnected(false);
}

void Equipment::mqttAck(const std::string& msgAck)
{
	std::vector<Equipment::s_msgInfo> msgs = m_mesg;
	std::vector<Equipment::s_msgInfo>::iterator mit = msgs.begin();
	for (; mit!= msgs.end(); ++mit)
	{
		std::string AcknowledgeMsg =" Acknowledge (" + msgAck + ")";
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n msgId(%s) : %s")
			% mit->msgid
			% msgAck;

		std::string ack = std::string(mit->topicName.c_str(), mit->topicName.size() + 1) + std::string(mit->qos.c_str(), mit->qos.size() + 1)  
							+ "ack" + std::string(AcknowledgeMsg.c_str(), AcknowledgeMsg.size() + 1) + mit->msgid;
		// Envoyer des acquittements.
		USHORT ackResult = DevIOLnkSend( (PSZ) id.channelInterface.c_str(),
								(PSZ) id.channelAddress.c_str(),
								(PSZ) id.equipmentCallAddress.c_str(),
								DEVIO_RID_SEND_WITH_NO_ACK,
								static_cast<ULONG>( ack.size() ),
								(PBYTE) ack.data(),
								0 );
		if(ackResult != DEVIO_OK)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): failed to send ack(msgId %s)") 
				% id
				% mit->msgid;
		}

		eraseMsgInfo(mit->frame);
	}
}
void Equipment::processEvent(const EventTimerEquipmentInactivity & event)
{
	unsollicitedDisconnect();

	while ( !m_actions.empty() )
	{
		m_actions.front()->cleanRecursively();
		m_actions.pop();
	}
}
void Equipment::processEvent(const EventTimerEquipment & evnt)
{
	if ( !m_timer || !evnt.isGeneratedBy( *m_timer ) ) return;

	processEventForEquipment( evnt, *this, m_actions, &Equipment::startNextAction );
}

void Equipment::processEvent(const EventChannel & evnt)
{
	if (evnt.channelStatus() == DEVIO_DISCONNECTION)
	{
		unsollicitedDisconnect();
		return;
	}

	if ( m_actions.empty())
	{
		processUnsollicitedEvent(evnt.m_msgInfo.topicName, evnt.m_msgInfo.qos, evnt.m_msgInfo.msgid, evnt.m_msgInfo.reqid, evnt.m_msgInfo.frame);
		return;
	}

	processEventForEquipment( evnt, *this, m_actions, &Equipment::startNextAction );
}

void Equipment::processUnsollicitedEvent(const std::string& topicName, const std::string& qos, const std::string& msgid, const std::string& reqid, const std::string &response)
{
	startInactivityTimer();
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s) : processUnsollicitedEvent(%s)") %id %response;

	json_spirit::mValue jsonData;
	if(!json_spirit::read_string(response, jsonData))
	{
		sendACK(topicName, qos, msgid, reqid, "processUnsollicitedEvent : receiving unsollicited data");
		return;
	}

	json_spirit::mObject result;
	bool isError = false;

	json_spirit::mObject obj = jsonData.get_obj();
	USHORT failureReason = ActionData::decodeRpcJSON(obj,result,isError);
	if(failureReason != DEVIO_OK)
	{
		sendACK(topicName, qos, msgid, reqid, "processUnsollicitedEvent : receiving unsollicited data");
		return;
	}

	if(isError)
	{
		ActionData::getError(obj);
		sendACK(topicName, qos, msgid, reqid, "processUnsollicitedEvent : receiving unsollicited data with error");
		return;
	}

	if(result.empty()) // "result":null -> si le cas aussi d'une repense de commande de type SET,
	{
		sendACK(topicName, qos, msgid, reqid, "processUnsollicitedEvent : receiving unsollicited data (result:null)");
		return;
	}

	sendUnsollicitedData(result, reqid);
	sendACK(topicName, qos, msgid, reqid, "processUnsollicitedEvent : sendUnsollicitedData");
}

void Equipment::sendUnsollicitedData(json_spirit::mObject& result, const std::string& reqid)
{
	size_t amdpNo = 0;
	std::string other = "";
	boost::regex ra("([0-9]+)_(.*)");
	boost::cmatch mr;
	if (boost::regex_match( reqid.c_str(), mr, ra ) ) //reqid : amdpNO_N[num]_S[stepnum]_count
	{
		amdpNo = atoi( mr.str(1).c_str());	
		other = mr.str(2);
	}
	else
		return;

	if(ActionData::methodList[amdpNo].amdpRecord == 0)
		return;

	ULONG ulStrLen0 = 0, ulStrLen = 0;
	for (ActionData::RecordList::const_iterator il = ActionData::methodList[amdpNo].amdpRecord->begin(); il != ActionData::methodList[amdpNo].amdpRecord->end(); ++il)
	{
		if (il->type == DEVIO_DATA_ARRAY)
		{
			json_spirit::mObject::iterator it = result.find(il->address);
			if (it != result.end())
				ulStrLen0 += it->second.get_array().size();
		}
		else if (il->type == DEVIO_DATA_STRING)
		{
			json_spirit::mObject::iterator it = result.find(il->address);
			if (it != result.end())
				ulStrLen0 += it->second.get_str().size() * sizeof(USHORT);
		}
	}

	ULONG usLen = sizeof(DEVIO_SRV_READ) + (ActionData::methodList[amdpNo].amdpRecord->size() - 1)* sizeof( DEVIO_SRV_OBJECT ) + ulStrLen0;
	DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead( (PDEVIO_SRV_READ)DevIOMemAlloc(usLen) );
	memset(pSrvRead.get(), 0, usLen);

	PCHAR pvData = (PCHAR)pSrvRead.get() + sizeof(DEVIO_SRV_READ) + (ActionData::methodList[amdpNo].amdpRecord->size()-1) * sizeof(DEVIO_SRV_OBJECT);
	PCHAR pvData0 = pvData;

	pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
	pSrvRead->hEquipmentHandle						= DEVIO_NO_HANDLE;
	pSrvRead->hBlocHandle							= DEVIO_NO_HANDLE;
	pSrvRead->sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
	pSrvRead->usBlocTypeIO							= DEVIO_INPUT_OUTPUT;
	pSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;
	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), id.equipmentAddress.c_str());

	std::ostringstream oss;
	oss << "#" << std::dec << amdpNo;
	if (ActionData::methodList[amdpNo].hasParameter)
	{
		boost::regex ra("(N[0-9]+_)?(S[0-9]+_)?[0-9]+");
		boost::cmatch mr;
		if (boost::regex_match( other.c_str(), mr, ra ) ) //reqid : amdpNO_N[num]_S[stepnum]_count
		{
			if(!mr.str(1).empty())
			{
				std::string num = mr.str(1);
				num.erase(num.begin()); //erase N
				num.erase(num.end() - 1); //erase _
				oss << "/" << num;
			}

			if(!mr.str(2).empty())
			{
				std::string stepnum = mr.str(2);
				stepnum.erase(stepnum.begin()); //erase S
				stepnum.erase(stepnum.end() - 1); //erase _
				oss << "/" << stepnum;
			}
		}	
	}

	if(!oss.str().empty())
		strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), oss.str().c_str());

	DevIOTime now = DevIOTime::now();
	int curObject = 0;
	for (ActionData::RecordList::const_iterator i = ActionData::methodList[amdpNo].amdpRecord->begin(); i != ActionData::methodList[amdpNo].amdpRecord->end(); ++i)
	{
		std::string search_address = i->address;
		std::string address = i->address;
		if(strstr(i->address.c_str(),"ST_"))
		{
			address = address.erase(0,strlen("ST_"));
			search_address = "steps";
		}
		else if(strstr(i->address.c_str(),"RS_"))
		{
			address = address.erase(0,strlen("RS_"));
			search_address = "reverse_step";
		}

		json_spirit::mObject::iterator it = result.find(search_address);
		if (it != result.end())
		{
			DEVIO_SRV_OBJECT& object = pSrvRead->sObject[curObject];

			strcpy((PSZ)object.aucAddress, address.c_str());
			object.sTime = now;
			object.hHandle = DEVIO_NO_HANDLE;
			object.usTypeIO = DEVIO_INPUT;
			object.usType = i->type;

			if (object.usType == DEVIO_DATA_ARRAY)
			{
				object.sValue.sBuffer.usObjectType = DEVIO_DATA_BYTE;
				object.sValue.sBuffer.usLength = 0;
				object.sValue.sBuffer.usLengthMax = it->second.get_array().size();
				object.sValue.sBuffer.pvData = pvData;
				pvData += object.sValue.sBuffer.usLengthMax;
				ulStrLen += object.sValue.sBuffer.usLengthMax;
			}
			else if ((object.usType == DEVIO_DATA_STRING))
			{
				object.sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
				object.sValue.sBuffer.usLength = 0;
				object.sValue.sBuffer.usLengthMax = it->second.get_str().size() * sizeof(USHORT);
				object.sValue.sBuffer.pvData = pvData;
				pvData += object.sValue.sBuffer.usLengthMax;
				ulStrLen += object.sValue.sBuffer.usLengthMax;
			}

			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
			switch(it->second.type()) 
			{
				case json_spirit::obj_type:
					{
						json_spirit::mObject js_obj = it->second.get_obj();
						decodeAMDPObj(js_obj, object, devioValue, address);
					}
					break;
				case json_spirit::array_type:
					{
						json_spirit::mArray js_array = it->second.get_array();
						decodeAMDPArray(js_array, object, devioValue, address);
					}
					break;
				case json_spirit::str_type:	
						amdpStringtoByte(object, devioValue, address, it->second.get_str());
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

			curObject++;
		}
	}

	pSrvRead->usNumberOfData = curObject;
	if (ulStrLen != 0 && curObject != ActionData::methodList[amdpNo].amdpRecord->size())
	{
		pvData = (PCHAR)pSrvRead.get() + sizeof(DEVIO_SRV_READ) + (curObject - 1) * sizeof(DEVIO_SRV_OBJECT);
		memmove(pvData, pvData0, ulStrLen);
	}

	DevIOReqSendL( (PSZ) Interface::global().serverName().c_str(),
				DEVIO_RID_UNSOLLICITED_READ,
				pSrvRead.get(),
				sizeof(DEVIO_SRV_READ) + (curObject - 1) * sizeof(DEVIO_SRV_OBJECT) + ulStrLen,
				DEVIO_PRIORITY_MIDLE_HIGHT);

	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());
}
void Equipment::decodeAMDPObj(json_spirit::mObject& js_obj, DEVIO_SRV_OBJECT& object, DevIO::kit::RefValue& devioValue, const std::string& address)
{
	json_spirit::mObject::iterator it = js_obj.find(address);
	if (it != js_obj.end())
	{
		switch(it->second.type()) 
		{
			case json_spirit::str_type:
				amdpStringtoByte(object, devioValue, address, it->second.get_str());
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
void Equipment::decodeAMDPArray(json_spirit::mArray& js_array, DEVIO_SRV_OBJECT& object, DevIO::kit::RefValue& devioValue, const std::string& address)
{
	std::vector<byte> s_array;
	// Récupération du type de tableau ?!!
	for(unsigned int i=0; i<js_array.size(); i++)
	{
		switch(js_array[i].type()) 
		{
			case json_spirit::obj_type:
				{
					json_spirit::mObject js_obj = js_array[i].get_obj();
					decodeAMDPObj(js_obj, object, devioValue, address);
				}
				break;
			case json_spirit::str_type:
				if(address == "error_status") //error_status
					s_array.push_back(getErrStatus(js_array[i].get_str()));
				break;
			 default:	
				break;
		}
	}

	if(address == "error_status")
		object.usState = devioValue << s_array;
}
void Equipment::amdpStringtoByte(DEVIO_SRV_OBJECT& object, DevIO::kit::RefValue& devioValue, const std::string& address, const std::string& str)
{
	if((address == "type") || (address =="step_type")) //STEP_TYPE
		object.usState = devioValue << findByKey(m_stepType, str);
	else if(address == "torque_unit") //TORQUE_UNIT
		object.usState = devioValue << findByKey(m_torqueUnit, str);
	else if(address == "join_type") //JOIN_TYPE
		object.usState = devioValue << findByKey(m_joinType, str);
	else if(address == "direction") //DIRECTION
		object.usState = devioValue << findByKey(m_direction, str);
	else if(address == "config_mode") //CONFIG_MODE
		object.usState = devioValue << findByKey(m_configMode, str);
	else
		object.usState = devioValue << str;
}

void Equipment::amdpBytetoString(json_spirit::mObject& jsonParamName, const std::string& address, byte& by)
{
	if(address == "type") //STEP_TYPE
		jsonParamName[address] = findByValue(m_stepType, by);
	else if(address == "torque_unit") //TORQUE_UNIT
		jsonParamName[address] = findByValue(m_torqueUnit, by);
	else if(address == "join_type") //JOIN_TYPE
		jsonParamName[address] = findByValue(m_joinType, by);
	else if(address == "direction") //DIRECTION
		jsonParamName[address] = findByValue(m_direction, by);
	else if(address == "config_mode") //CONFIG_MODE 
		jsonParamName[address] = findByValue(m_configMode, by);
	else
		jsonParamName[address] = by;
}
void Equipment::sendACK(const std::string& topicName, const std::string& qos, const std::string& msgid, const std::string& reqid, const std::string& msg)
{
	// supprimer l'ID de la demande if isIDUsed
	if(isIDUsed(reqid))
		removeRequestID(reqid);

	// Envoyer l'acquittement.
	std::string AcknowledgeMsg = "Acknowledge" + msg;
	std::string ack = std::string(topicName.c_str(), topicName.size() + 1) + std::string(qos.c_str(), qos.size() + 1)  
							+ "ack" + std::string(AcknowledgeMsg.c_str(), AcknowledgeMsg.size() + 1) + msgid;

	USHORT ackResult = DevIOLnkSend( (PSZ) id.channelInterface.c_str(),
							(PSZ) id.channelAddress.c_str(),
							(PSZ) id.equipmentCallAddress.c_str(),
							DEVIO_RID_SEND_WITH_NO_ACK,
							static_cast<ULONG>( ack.size() ),
							(PBYTE) ack.data(),
							0 );
	if(ackResult != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): failed to send ack(msgId %s)") 
				% id
				% msgid;
	}
}
void Equipment::getRpcJsonMap(rpcJsonMap& rpcJson) 
{
	rpcJson = m_rpcJsonMap;
	m_rpcJsonMap.clear();
}
} }
