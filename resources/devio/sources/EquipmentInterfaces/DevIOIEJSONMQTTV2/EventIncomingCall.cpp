//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2020					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
	#pragma warning( disable : 4275 4786 4251 )
#endif

#include "stdafx.h"
#include "EventIncomingCall.h"
#include "Interface.h"
#include "Equipments.h"
#include "ActionUnsollData.h"
#include "ActionIncomingRemoteConnect.h"

namespace DevIO { namespace JsonMQTTIE {

/*
{
	"equipmentName":"equipment address", 
	"blocName":"bloc address",(optional)
	"bloc address/ free chain":  [
				{ "dataName":"data name", "dataValue":"data value","dataState":"data state(optional)","dataType":"data type(optional)", "histoValue":"isHistoValue"},  
				{ "dataName":"data name", "dataValue":"data value","dataState":"data state(optional)","dataType":"data type(optional)", "histoValue":"isHistoValue"}....]
}
*/

const std::map<USHORT, USHORT> devioTypes = {
	{ OPCDEVIO_DATA_BOOL,       DEVIO_DATA_BOOL },
	{ OPCDEVIO_DATA_BYTE,       DEVIO_DATA_BYTE },
	{ OPCDEVIO_DATA_CHAR,       DEVIO_DATA_CHAR },
	{ OPCDEVIO_DATA_USHORT,     DEVIO_DATA_USHORT },
	{ OPCDEVIO_DATA_SHORT,      DEVIO_DATA_SHORT },
	{ OPCDEVIO_DATA_INT,        DEVIO_DATA_INT },
	{ OPCDEVIO_DATA_UINT,       DEVIO_DATA_UINT },
	{ OPCDEVIO_DATA_ULONG,      DEVIO_DATA_ULONG },
	{ OPCDEVIO_DATA_LONG,       DEVIO_DATA_LONG },
	{ OPCDEVIO_DATA_FLOAT,      DEVIO_DATA_FLOAT },
	{ OPCDEVIO_DATA_DOUBLE,	    DEVIO_DATA_DOUBLE },
	{ OPCDEVIO_DATA_STRING,	    DEVIO_DATA_STRING },
	{ OPCDEVIO_DATA_ARRAY,      DEVIO_DATA_ARRAY },
	};

EventIncomingCall::EventIncomingCall(DevIOAutoRequest<DEVIO_SRV_SEND> channelData)
	: m_data( channelData )
	, m_equipmentAddress("")
	, m_incomingRemoteConnect(false)
	, m_incomingRemoteDisconnect(false)
	, m_discovering(false)
{
}

USHORT EventIncomingCall::incomingCallStatus() const
{
	if (!m_data.valid())
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Invalid data (EventIncomingCall)");
		return DEVIO_NO_OK;
	}

	return m_data->sStatus.usChannel;
}

void EventIncomingCall::process()
{
	if(!decodeChannelData())
		return;

	if(Interface::global().incomingRemoteCnx())
		getIncomingRemoteCnxArrayData();

	EquipmentId equipmentId(
	reinterpret_cast<const unsigned char *>(m_data.source()), 
	m_data->aucChannelAddress, 
		reinterpret_cast<const unsigned char *>(m_equipmentAddress.c_str()),
	m_data->aucEquipmentCallAddress );

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );

	// Send remote connect
	if(equipment
		&& equipment->startRemoteConnect())
	{
		equipment->setStartRemoteConnect(false);
		equipment->processEvent(*this);
		return;
	}
	// Incoming remote connect
	if(!equipment
		&& Interface::global().incomingRemoteCnx()
		&& m_incomingRemoteConnect)
	{
		equipment = Interface::global().equipments.findOrCreate( equipmentId );
		equipment->startAction( new ActionIncomingRemoteConnect(*equipment, true) );
		return;
	}
	// Send unsolicited data - equipment not connected
	if(!equipment
		&& !m_discovering
		&& Interface::global().unsollData())
	{
		sendUnsollData();
		return;
	}

	if(!equipment)
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Equipment(%s) not connected (EventIncomingCall)" ) % equipmentId;
		std::string acknowledgeMsg = "Acknowledge (equipment not connected)";
		sendACK(acknowledgeMsg);
		return;
	}
	// Incoming remote disconnect
	if(Interface::global().incomingRemoteCnx()
		&& m_incomingRemoteDisconnect)
	{
		equipment->startAction( new ActionIncomingRemoteConnect(*equipment, false) );
		return;
	}
	// Response of data discovery
	if(m_discovering)
	{
		equipment->processEvent(*this);
		return;
	}

	// Send unsolicited data - equipment connected
	if (!Interface::global().unsollData())
		equipment->startAction(new ActionUnsollData(*equipment, m_msgInfo));
	else
		sendUnsollData();
}

bool EventIncomingCall::decodeChannelData()
{
	if(!getMsgInfos())
		return false;
	
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Message received: [<%s><%s><msgId%s><%s>]")
		% m_msgInfo.topicName 
		% m_msgInfo.qos 
		% m_msgInfo.msgid
		% m_msgInfo.frame;

	json_spirit::mValue jsonData;
	if(!json_spirit::read_string(m_msgInfo.frame, jsonData))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n msgId(%s): Json data error")
			%m_msgInfo.msgid;
		std::string acknowledgeMsg = "Acknowledge (Json data error)";
		sendACK(acknowledgeMsg);
		return false;
	}

	if(jsonData.is_null())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n msgId(%s): Json data is_null !!")
			% m_msgInfo.msgid;
		std::string acknowledgeMsg = "Acknowledge (Json data is_null)";
		sendACK(acknowledgeMsg);
		return false;
	}

	json_spirit::mObject obj = jsonData.get_obj();
	//Get equipment name
	if (Interface::global().deviceIdTopic() != -1 && !getEquipmentAddress(m_msgInfo.topicName) && !getEquipmentAddress(obj))
		return false;
	else if (Interface::global().deviceIdTopic() == -1 && !getEquipmentAddress(obj))
		return false;

	//Get bloc name
	getBlocAddress(obj);

	if(m_msgInfo.topicName == Interface::global().replyTopic())
	{
		m_discovering = true;
		return true;
	}

	getArrayData(m_msgInfo.dataArrayList, obj);

	if(m_msgInfo.dataArrayList.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n msgId(%s): Json data error(data array not found)")
			% m_msgInfo.msgid;

		std::string acknowledgeMsg = "Acknowledge (data array not found)";
		sendACK(acknowledgeMsg);
		return false;
	}

	return true;
}

bool EventIncomingCall::getEquipmentAddress(std::string topic)
{
	short n = Interface::global().deviceIdTopic();

	while (topic.length() != 0 && n >= 0)
	{
		std::string token;
		size_t p = topic.find('/');
		if (p == std::string::npos)
		{
			token = topic;
			topic = "";
		}
		else
		{
			token = topic.substr(0, p);
			topic.erase(0, p+1);
		}

		if (n > 0)
			n -= 1;
		else
		{
			m_equipmentAddress = token;
			return true;
		}
	}

	return false;
}

bool EventIncomingCall::getEquipmentAddress(json_spirit::mObject& obj)
{
	json_spirit::mObject::iterator it = obj.find(Interface::global().deviceIdKey());
	if (it  == obj.end())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n msgId(%s): equipment address not found")
			% m_msgInfo.msgid;

		std::string acknowledgeMsg = "Acknowledge (equipment address not found)";
		sendACK(acknowledgeMsg);
		return false;
	}

	m_equipmentAddress = it->second.get_str();
	return true;
}

void EventIncomingCall::getBlocAddress(json_spirit::mObject& obj)
{
	json_spirit::mObject::iterator it = obj.find(Interface::global().blocIdKey());
	if (it != obj.end() && it->second.type() == json_spirit::str_type && !it->second.is_null())
	{
		m_msgInfo.blocAddress = it->second.get_str();
		m_msgInfo.isBlocAddress = true;
	}	
}

void EventIncomingCall::getArrayData(std::list<Equipment::s_dataArray>& a, json_spirit::mObject& obj)
{
	for (json_spirit::mObject::iterator it = obj.begin(); it != obj.end(); it++)
	{
		if (it->second.type() == json_spirit::obj_type)
		{
			json_spirit::mObject dataObj = it->second.get_obj();
			getArrayData(a, dataObj);
		}
		else if (it->second.type() == json_spirit::array_type)
		{
			// Si on n'a pas trouvé d'adresse bloc, utiliser le nom du tableau de data
			std::string blocAddress = (m_msgInfo.blocAddress.empty() && !m_msgInfo.isBlocAddress) ? it->first : m_msgInfo.blocAddress;

			json_spirit::mArray dataArray = it->second.get_array();
			if(dataArray.empty())
				continue;
			else
			{
				//Save array & break
				a.push_back(Equipment::s_dataArray(dataArray, blocAddress));
			}
		} // sinon str_type, bool_type, int_type, real_type --> continue
	}
}

void EventIncomingCall::getIncomingRemoteCnxArrayData()
{
	json_spirit::mValue jsonMessage;
	try 
	{
		json_spirit::read_string_or_throw(m_msgInfo.frame, jsonMessage);
	}
	catch (const json_spirit::Error_position e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n msgId(%s) :: json format error line[%d] column[%d], reason[%s]")
			% m_msgInfo.msgid
			% e.line_
			% e.column_
			% e.reason_.c_str();
	}

	if (jsonMessage.type() != json_spirit::obj_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n msgId(%s) :: not a JSON object")% m_msgInfo.msgid;	
	}

	std::list<Equipment::s_dataArray> dataArrayList = m_msgInfo.dataArrayList;
	for (auto i = dataArrayList.begin(); i != dataArrayList.end(); i++)
	{
		if (!i->blocAddress.empty())
			continue;

		json_spirit::mArray dataArray = i->dataArray;
		json_spirit::mArray::iterator it = dataArray.begin();
		for (; it != dataArray.end(); ++it)
		{
			json_spirit::mObject obj = it->get_obj();
			if (obj.empty())
				return;

			std::string dataAddress = "";
			json_spirit::mObject::iterator it = obj.find(Interface::global().sensorIdKey());
			if (it != obj.end()  && it->second.type() == json_spirit::str_type && !it->second.is_null())
				dataAddress = it->second.get_str();

			if (dataAddress != "_CNX")
				continue;

			int dataValue = 0;
			it = obj.find(Interface::global().valueKey());
			if (it != obj.end() && it->second.type() == json_spirit::int_type && !it->second.is_null())
				dataValue = it->second.get_int();

			if (dataValue != 0)
				m_incomingRemoteConnect = true;
			else
				m_incomingRemoteDisconnect = true;
		}
	}
}

bool EventIncomingCall::getMsgInfos()
{
	m_msgInfo.frame = std::string((PSZ)m_data->abyFrame, m_data->ulNumberOfByte);
	if (m_msgInfo.frame.empty())
		return false;

	std::size_t found = m_msgInfo.frame.find('\0');
	if (found != std::string::npos)
	{
		if (found > 0 && (found + 1 < m_msgInfo.frame.length()))
		{
			m_msgInfo.topicName = m_msgInfo.frame.substr(0, found );
			m_msgInfo.frame.erase(0, found + 1);
			std::size_t foundQos = m_msgInfo.frame.find('\0');
			if ((foundQos != std::string::npos) && (foundQos > 0) && (foundQos + 1 < m_msgInfo.frame.length()))
			{
				m_msgInfo.qos = m_msgInfo.frame.substr(0, foundQos);
				m_msgInfo.frame.erase(0, foundQos + 1);

				std::size_t foundmsgid = m_msgInfo.frame.find('\0');
				if ((foundmsgid != std::string::npos) && (foundmsgid > 0) && (foundmsgid + 1 < m_msgInfo.frame.length()))
				{
					m_msgInfo.msgid= m_msgInfo.frame.substr(0, foundmsgid);
					m_msgInfo.frame.erase(0, foundmsgid + 1);
				}
				else
					return false;
			}
			else
				return false;
		}
		else
		{	
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n msgId(%s): topic or qos not found")
				% m_msgInfo.msgid;
			return false;
		}
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n msgId(%s):  error")
			%m_msgInfo.msgid;
		return false;
	}

	return true;
}

void EventIncomingCall::sendUnsollData()
{
	std::list<Equipment::s_dataArray> dataArrayList = m_msgInfo.dataArrayList;
	for (auto i = dataArrayList.begin(); i != dataArrayList.end(); i++)
	{
		json_spirit::mArray dataArray = i->dataArray;
		bool readHisto = false;
		// Read real-time data
		i->blocAddress.empty() ? unsollicitedReadOneData(dataArray, readHisto) : unsollicitedRead(i->blocAddress, dataArray, readHisto);

		// Read history
		if (readHisto)
			unsollicitedHisto(i->blocAddress, dataArray);	
	}

	sendACK("Acknowledge (Read data completed)");
}

void EventIncomingCall::unsollicitedReadOneData(json_spirit::mArray& dataArray, bool& readHisto)
{
	int objectNumber = 0;
	json_spirit::mArray::iterator i = dataArray.begin();
	for ( ; i!= dataArray.end(); ++i)
	{
		if(i->type() != json_spirit::obj_type)
			continue;

		json_spirit::mObject obj = i->get_obj();
		json_spirit::mObject::iterator it = obj.find(Interface::global().histoValue());
		bool histoValue = (it != obj.end() && it->second.type() == json_spirit::bool_type && !it->second.is_null()) ? it->second.get_bool() : false;
		if(histoValue)
		{
			if(!readHisto) readHisto = true;
			continue;
		}

		it = obj.find(Interface::global().valueKey());
		if(it == obj.end())
			continue;

		ULONG ulStrLen = 0;
		if(it->second.type() == json_spirit::str_type)
			ulStrLen += it->second.get_str().size() * sizeof(USHORT);

		ULONG usLen = sizeof(DEVIO_SRV_READ) + ulStrLen;
		DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead( (PDEVIO_SRV_READ)DevIOMemAlloc(usLen));
		memset(pSrvRead.get(), 0, usLen);
		PCHAR pvData = (PCHAR)pSrvRead.get() + sizeof(DEVIO_SRV_READ);

		pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
		pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
		pSrvRead->hEquipmentHandle						= DEVIO_NO_HANDLE;
		pSrvRead->hBlocHandle							= DEVIO_NO_HANDLE;
		pSrvRead->sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
		pSrvRead->usBlocTypeIO							= DEVIO_INPUT_OUTPUT;
		pSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;
		pSrvRead->usNumberOfData = 1;
		strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), m_equipmentAddress.c_str());
		strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), "");

		DEVIO_SRV_OBJECT& object = pSrvRead->sObject[0];
		if(it->second.type() == json_spirit::str_type)
		{
			object.sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
			object.sValue.sBuffer.usLength = 0;
			object.sValue.sBuffer.usLengthMax = (USHORT)it->second.get_str().size() * sizeof(USHORT);
			object.sValue.sBuffer.pvData = pvData;
			pvData += object.sValue.sBuffer.usLengthMax;
		}

		if(!unsollicitedData(i->get_obj(), object)) continue;
		objectNumber++;

		DevIOReqSendL( (PSZ) Interface::global().serverName().c_str(),
			DEVIO_RID_UNSOLLICITED_READ,
			pSrvRead.get(),
			usLen,
			DEVIO_PRIORITY_MIDLE_HIGHT);

		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());
	}

	if (objectNumber == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n No real-time data is found in the message id %s for Equipment (%s)")
			% m_msgInfo.msgid
			% m_equipmentAddress;
		return;
	}
}

void EventIncomingCall::unsollicitedRead(const std::string& blocAddress, json_spirit::mArray& dataArray, bool& readHisto)
{
	ULONG ulStrLen0 = 0, ulStrLen = 0;
	json_spirit::mArray::iterator i = dataArray.begin();
	for ( ; i!= dataArray.end(); ++i)
	{
		if(i->type() != json_spirit::obj_type)
			continue;

		json_spirit::mObject obj = i->get_obj();
		json_spirit::mObject::iterator it = obj.find(Interface::global().histoValue());
		bool histoValue = (it != obj.end() && it->second.type() == json_spirit::bool_type && !it->second.is_null()) ? it->second.get_bool() : false;
		if(histoValue)
			continue;
	
		it = obj.find(Interface::global().valueKey());
		if(it == obj.end())
			continue;

		if(it->second.type() == json_spirit::str_type)
			ulStrLen0 += it->second.get_str().size() * sizeof(USHORT);
	}

	ULONG usLen = sizeof(DEVIO_SRV_READ) + (dataArray.size() -1) * sizeof( DEVIO_SRV_OBJECT ) + ulStrLen0;
	DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead( (PDEVIO_SRV_READ)DevIOMemAlloc(usLen));
	memset(pSrvRead.get(), 0, usLen);

	PCHAR pvData = (PCHAR)pSrvRead.get() + sizeof(DEVIO_SRV_READ) + (dataArray.size()-1) * sizeof(DEVIO_SRV_OBJECT);
	PCHAR pvData0 = pvData;

	pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
	pSrvRead->hEquipmentHandle						= DEVIO_NO_HANDLE;
	pSrvRead->hBlocHandle							= DEVIO_NO_HANDLE;
	pSrvRead->sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
	pSrvRead->usBlocTypeIO							= DEVIO_INPUT_OUTPUT;
	pSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;
	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), m_equipmentAddress.c_str());
	strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), blocAddress.c_str());

	int objectNumber = 0;
	i = dataArray.begin();
	for ( ; i!= dataArray.end(); ++i)
	{	
		if(i->type() != json_spirit::obj_type)
			continue;

		json_spirit::mObject obj = i->get_obj();
		json_spirit::mObject::iterator it = obj.find(Interface::global().histoValue());
		bool histoValue = (it != obj.end() && it->second.type() == json_spirit::bool_type && !it->second.is_null()) ? it->second.get_bool() : false;
		if(histoValue)
		{
			if(!readHisto) readHisto = true;
			continue;
		}
		
		it = obj.find(Interface::global().valueKey());
		if(it == obj.end())
			continue;

		DEVIO_SRV_OBJECT& object = pSrvRead->sObject[objectNumber];
		if(it->second.type() == json_spirit::str_type)
		{
			object.sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
			object.sValue.sBuffer.usLength = 0;
			object.sValue.sBuffer.usLengthMax = (USHORT)it->second.get_str().size() * sizeof(USHORT);
			object.sValue.sBuffer.pvData = pvData;
			pvData += object.sValue.sBuffer.usLengthMax;
			ulStrLen += object.sValue.sBuffer.usLengthMax;
		}

		if(!unsollicitedData(i->get_obj(), object)) continue;
		objectNumber++;
	}

	if (objectNumber == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n No real-time data is found in the message id %s for Equipment (%s)")
			% m_msgInfo.msgid
			% m_equipmentAddress;
		return;
	}

	pSrvRead->usNumberOfData = objectNumber;
	if (ulStrLen != 0 && objectNumber != dataArray.size())
	{
		pvData = (PCHAR)pSrvRead.get() + sizeof(DEVIO_SRV_READ) + (objectNumber - 1) * sizeof(DEVIO_SRV_OBJECT);
		memmove(pvData, pvData0, ulStrLen);
	}

	DevIOReqSendL( (PSZ) Interface::global().serverName().c_str(),
				DEVIO_RID_UNSOLLICITED_READ,
				pSrvRead.get(),
				sizeof(DEVIO_SRV_READ) + (objectNumber - 1)* sizeof( DEVIO_SRV_OBJECT ) + ulStrLen,
				DEVIO_PRIORITY_MIDLE_HIGHT);

	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());
}

bool EventIncomingCall::unsollicitedData(json_spirit::mObject& obj, DEVIO_SRV_OBJECT& object)
{
	if(obj.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n unsollicitedRead for equipment(%s): object data empty")
			% m_equipmentAddress;
		return false;
	}

	// Get data address
	json_spirit::mObject::iterator it = obj.find(Interface::global().sensorIdKey());
	if (it == obj.end() && it->second.type() == json_spirit::str_type && !it->second.is_null())
		return false;

	std::string dataAddress = it->second.get_str();
	bool remote = ActionUnsollData::systemNames.find(dataAddress) != ActionUnsollData::systemNames.end();
	if (remote) dataAddress = "REMOTE" + dataAddress;

	strcpy(reinterpret_cast<char*>(object.aucAddress), dataAddress.c_str());
	object.hHandle = DEVIO_NO_HANDLE;
	object.usState = DEVIO_OK;
	object.usTypeIO = DEVIO_INPUT;

	// Data type
	bool dataType = false;
	it = obj.find(Interface::global().typeKey());
	if (it != obj.end() && it->second.type() == json_spirit::int_type && !it->second.is_null())
	{
		USHORT opcDevioType = USHORT(it->second.get_int());
		auto ti = devioTypes.find(opcDevioType);
		if (ti != devioTypes.end())
		{
			dataType = true;
			object.usType = ti->second;
		}
	}
		
	// Get data Value and Type
	it = obj.find(Interface::global().valueKey());
	if (it == obj.end())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n unsollicitedRead for equipment(%s): value key not found in json file")
			% m_equipmentAddress;
		return false;
	}

	// Data value& type
	if (dataType)
	{
		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
		switch (it->second.type())
		{
		case json_spirit::bool_type:
			object.usState = devioValue << it->second.get_bool();
			break;
		case json_spirit::int_type:
			{
				int64_t v = it->second.get_int64();
				if (((uint64_t)v >> 32) != 0)
					object.usState = devioValue << (double)v;
				else
					object.usState = devioValue << (long)v;
			}
			break;
		case json_spirit::real_type:
			object.usState = devioValue << it->second.get_real();
			break;
		case json_spirit::str_type:
			object.usState = devioValue << it->second.get_str();
		break;
		default:
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n unsollicitedRead for equipment(%s): data type of %s not supported")
					% m_equipmentAddress
					% dataAddress;
				return false;
			}
		}
	}
	else
	{
		switch (it->second.type())
		{
		case json_spirit::bool_type:
			{
				object.usType = DEVIO_OBJECTS_LOGICAL;
				object.sValue.b = it->second.get_bool();
			}
			break;
		case json_spirit::int_type:
			{
				int64_t v = it->second.get_int64();
				if (((uint64_t)v >> 32) != 0)
				{
					object.usType = DEVIO_OBJECTS_REAL;
					object.sValue.d = (double)v;
				}
				else
				{
					object.usType = DEVIO_OBJECTS_INTEGER;
					object.sValue.l = (long)v;
				}
			}
			break;
		case json_spirit::real_type:
			{
				object.usType = DEVIO_OBJECTS_REAL;
				object.sValue.d = it->second.get_real();
			}
			break;
		case json_spirit::str_type:
			{
				object.usType = DEVIO_DATA_STRING;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << it->second.get_str().c_str();
			}
			break;
		default:
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n unsollicitedRead for equipment(%s): data type of %s not supported")
					% m_equipmentAddress
					% dataAddress;
				return false;
			}
		}
	}

	// Data state
	it = obj.find(Interface::global().stateKey());
	if (it != obj.end() && it->second.type() == json_spirit::int_type && !it->second.is_null())
	{
		USHORT opcState = USHORT(it->second.get_int());
		e_DEVIO_Status devioState;
		Interface::global().opcState2DevioState(devioState, opcState);
		object.usState = devioState;
	}
	// Data timestamp
	it = obj.find(Interface::global().timestampKey());
	if (it != obj.end() && it->second.type() == json_spirit::int_type && !it->second.is_null())
	{
		ULONG64 ts = ULONG64(it->second.get_uint64());
		object.sTime.ulTimeT = ULONG(ts / 1000);
		object.sTime.usMs = ts % 1000;
	}
	else if (it != obj.end() && it->second.type() == json_spirit::str_type && !it->second.is_null())
		Interface::global().getTime(it->second.get_str(), object.sTime);
	else
		object.sTime = DevIOTime::now();

	return true;
}

void EventIncomingCall::unsollicitedHisto(const std::string& blocAddress, json_spirit::mArray& dataArray)
{
	std::unique_ptr<DEVIO_SRV_HISTORICAL> pHistoReq((PDEVIO_SRV_HISTORICAL)new char[sizeof(DEVIO_SRV_HISTORICAL) + sizeof(DEVIO_SRV_OBJECT)]);
	DEVIO_SRV_HISTORICAL& historicalRequest = *pHistoReq;
	memset(&historicalRequest, 0, sizeof(historicalRequest));
	historicalRequest.hEquipmentHandle = DEVIO_NO_HANDLE;
	historicalRequest.hHandle = DEVIO_NO_HANDLE;

	std::string histoAddress = blocAddress.empty()? "histo":(blocAddress +"_H");
	m_equipmentAddress.copy((PSZ)historicalRequest.aucEquipmentAddress, min(m_equipmentAddress.length(), DEVIO_LEN_ADDRESS_EQUIPMENT));
	strcpy((PSZ)historicalRequest.sHistorical.aucDirFileEquipment, histoAddress.c_str());
	strcpy((PSZ)historicalRequest.aucBlocAddress, blocAddress.c_str());

	int objectNumber = 0;
	std::list<json_spirit::mObject> historicalData;
	for (auto i = dataArray.begin(); i!= dataArray.end(); ++i)
	{	
		if(i->type() != json_spirit::obj_type)
			continue;

		json_spirit::mObject obj = i->get_obj();
		if(obj.empty())
			continue;

		// Get histo value
		json_spirit::mObject::iterator it = obj.find(Interface::global().histoValue());
		bool histoValue = (it != obj.end() && it->second.type() == json_spirit::bool_type && !it->second.is_null()) ? it->second.get_bool() : false;
		if(!histoValue)
			continue;

		historicalData.push_back(obj);
		it = obj.find(Interface::global().valueKey());
		if (it == obj.end() || it->second.type() != json_spirit::str_type || it->second.is_null())
			continue;

		DEVIO_SRV_OBJECT& object = historicalRequest.sObject[objectNumber];
		object.hHandle = DEVIO_NO_HANDLE;
		object.usType = DEVIO_DATA_STRING;
		object.sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
		object.sValue.sBuffer.usLength = 0;
		object.sValue.sBuffer.usLengthMax = (USHORT)it->second.get_str().size() * sizeof(USHORT);

		// Get data address
		it = obj.find(Interface::global().sensorIdKey());
		if (it == obj.end() || it->second.type() != json_spirit::str_type || it->second.is_null())
			continue;

		std::string dataAddress = it->second.get_str();
		strcpy((PSZ)object.aucAddress, dataAddress.c_str());		
		objectNumber++;
	}

	HANDLE historicalHandle;
	historicalRequest.usNumberOfData = objectNumber;
	DevIOStartHistoricalRecord(&historicalRequest, &historicalHandle);

	_DEVIO_HISTO_RECORD devioHistoRecord;
	memset(&devioHistoRecord, 0, sizeof(devioHistoRecord));
	devioHistoRecord.usState = DEVIO_OK;
	strcpy((PSZ)devioHistoRecord.aucBlocAddress, blocAddress.c_str());

	for (auto i = historicalData.begin(); i != historicalData.end(); ++i)
	{
		json_spirit::mObject obj = *i;
		if (!unsollicitedRecord(obj, devioHistoRecord))
			continue;

		DevIOSetHistoricalRecord(historicalHandle, devioHistoRecord);
	}
	DevIOStopHistoricalRecord(historicalHandle, DEVIO_OK);
}

bool EventIncomingCall::unsollicitedRecord(json_spirit::mObject& obj, _DEVIO_HISTO_RECORD& devioHistoRecord)
{
	// Get record type
	json_spirit::mObject::iterator	it = obj.find(Interface::global().recordType());
	devioHistoRecord.usRecordType = (it != obj.end() && it->second.type() == json_spirit::int_type && !it->second.is_null()) ? it->second.get_int() : HISTO_RECORD_TYPE_MEASURE_STATE;

	// Get data address	 
	it = obj.find(Interface::global().sensorIdKey());
	if (it == obj.end() || it->second.type() != json_spirit::str_type || it->second.is_null())
		return false;

	std::string dataAddress = it->second.get_str();
	strcpy(reinterpret_cast<char*>(devioHistoRecord.aucDataAddress), dataAddress.c_str());

	// Data type
	bool dataType = false;
	it = obj.find(Interface::global().typeKey());
	if (it != obj.end() && it->second.type() == json_spirit::int_type && !it->second.is_null())
	{
		USHORT opcDevioType = USHORT(it->second.get_int());
		auto ti = devioTypes.find(opcDevioType);
		if (ti != devioTypes.end())
		{
			dataType = true;
			devioHistoRecord.usObjectType = ti->second;
		}
	}

	// Data value
	it = obj.find(Interface::global().valueKey());
	if (it == obj.end())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n unsollicitedRecord for equipment(%s): value key not found in json file")
			% m_equipmentAddress;
		return false;
	}

	// Data value& type
	if (dataType)
	{
		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(devioHistoRecord.usObjectType), devioHistoRecord.sValue);
		switch (it->second.type())
		{
		case json_spirit::bool_type:
			devioHistoRecord.usState = devioValue << it->second.get_bool();
			break;
		case json_spirit::int_type:
			{
				int64_t v = it->second.get_int64();
				if (((uint64_t)v >> 32) != 0)
					devioHistoRecord.usState = devioValue << (double)v;
				else
					devioHistoRecord.usState = devioValue << (long)v;
			}
			break;
		case json_spirit::real_type:
			devioHistoRecord.usState = devioValue << it->second.get_real();
			break;
		case json_spirit::str_type:
			{
				devioHistoRecord.sValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
				devioHistoRecord.sValue.sBuffer.usLengthMax = (USHORT)it->second.get_str().size() * sizeof(USHORT);
				devioHistoRecord.sValue.sBuffer.usLength = (USHORT)it->second.get_str().size();
				devioHistoRecord.sValue.sBuffer.pvData = const_cast<char *>(it->second.get_str().c_str());
				devioHistoRecord.usState = DEVIO_OK;
			}
			break;
		default:
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n unsollicitedRcord for equipment(%s): data type of %s not supported")
					% m_equipmentAddress
					% dataAddress;
				return false;
			}
		}
	}
	else
	{
		switch (it->second.type())
		{
		case json_spirit::bool_type:
			{
				devioHistoRecord.usObjectType = DEVIO_OBJECTS_LOGICAL;
				devioHistoRecord.sValue.b = it->second.get_bool();
			}
			break;
		case json_spirit::int_type:
			{
				int64_t v = it->second.get_int64();
				if (((uint64_t)v >> 32) != 0)
				{
					devioHistoRecord.usObjectType = DEVIO_OBJECTS_REAL;
					devioHistoRecord.sValue.d = (double)v;
				}
				else
				{
					devioHistoRecord.usObjectType = DEVIO_OBJECTS_INTEGER;
					devioHistoRecord.sValue.l = (long)v;
				}
			}
		break;
		case json_spirit::real_type:
			{
				devioHistoRecord.usObjectType = DEVIO_OBJECTS_REAL;
				devioHistoRecord.sValue.d = it->second.get_real();
			}
			break;
		case json_spirit::str_type:
			{
				devioHistoRecord.usObjectType = DEVIO_DATA_STRING;
				devioHistoRecord.sValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
				devioHistoRecord.sValue.sBuffer.usLengthMax = (USHORT)it->second.get_str().size() * sizeof(USHORT);
				devioHistoRecord.sValue.sBuffer.usLength = (USHORT)it->second.get_str().size();
				devioHistoRecord.sValue.sBuffer.pvData = const_cast<char *>(it->second.get_str().c_str());
				devioHistoRecord.usState = DEVIO_OK;
			}
			break;
		default:
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n unsollicitedRecord for equipment(%s): data type of %s not supported")
					% m_equipmentAddress
					% dataAddress;
				return false;
			}
		}
	}

	// Data state
	it = obj.find(Interface::global().stateKey());
	if (it != obj.end() && it->second.type() == json_spirit::int_type && !it->second.is_null())
	{
		USHORT opcState = USHORT(it->second.get_int());
		e_DEVIO_Status devioState;
		Interface::global().opcState2DevioState(devioState, opcState);
		devioHistoRecord.usState = devioState;
	}
	// Data timestamp
	it = obj.find(Interface::global().timestampKey());
	if (it != obj.end() && it->second.type() == json_spirit::int_type && !it->second.is_null())
	{
		ULONG64 ts = ULONG64(it->second.get_uint64());
		devioHistoRecord.sTime.ulTimeT = ULONG(ts / 1000);
		devioHistoRecord.sTime.usMs = ts % 1000;
	}
	else if (it != obj.end() && it->second.type() == json_spirit::str_type && !it->second.is_null())
		Interface::global().getTime(it->second.get_str(), devioHistoRecord.sTime);
	else
		devioHistoRecord.sTime = DevIOTime::now();

	return true;
}

void EventIncomingCall::sendACK(const std::string& acknowledgeMsg)
{
	// Envoyer l'acquittement.
	std::string ack = std::string(m_msgInfo.topicName.c_str(), m_msgInfo.topicName.size() + 1) + std::string(m_msgInfo.qos.c_str(), m_msgInfo.qos.size() + 1)  
						+ "ack" + std::string(acknowledgeMsg.c_str(), acknowledgeMsg.size() + 1) + m_msgInfo.msgid;
	// Envoyer des acquittements.
	USHORT ackResult = DevIOLnkSend( (PSZ) m_data.source(),
							(PSZ) m_data->aucChannelAddress,
							(PSZ) m_data->aucEquipmentCallAddress,
							DEVIO_RID_SEND_WITH_NO_ACK,
							static_cast<ULONG>( ack.size() ),
							(PBYTE) ack.data(),
							0 );
	if(ackResult != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n msgId(%s):failed to send ack(unknown equipment)")
				% m_msgInfo.msgid;
	}
}
}}