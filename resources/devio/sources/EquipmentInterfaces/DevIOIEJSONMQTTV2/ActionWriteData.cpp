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
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "Equipment.h"
#include "ActionWriteData.h"
#include "Interface.h"

namespace DevIO { namespace JsonMQTTIE {
/*
{ 
	"equipmentName":"equipment address", 
	"blocName": "bloc address", 
	"data":  [
				{ "dataName":"data name", "dataValue":"data value" }, 
				{ "dataName":"data name", "dataValue":"data value" }....],
	"write":  "false/true" 
}
*/
ActionWriteData::ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
{
}

ActionWriteData::~ActionWriteData()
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

	if (!m_readWriteRequest->usNumberOfData)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): No Data") % m_equipment.id;
		setAllDataState(DEVIO_ILLEGAL);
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
		
	json_spirit::mObject data;
	std::string equipmentAddress = m_equipment.id.equipmentAddress;
	data[Interface::global().deviceIdKey()] = equipmentAddress;

	std::string blocAddress((PSZ)m_readWriteRequest->aucBlocAddress);
	data[Interface::global().blocIdKey()] = blocAddress;

	bool stateWrite = false;
	if (!strstr(reinterpret_cast<char*>(m_readWriteRequest->aucBlocParameters), "-SINGLEWRITE"))
		stateWrite = true;
	
	data["write"] = stateWrite;
	
	json_spirit::mArray dataArray;
	for (int i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
	{
		json_spirit::mObject dataObject;
		std::string dataAddress((PSZ)m_readWriteRequest->sObject[i].aucAddress);
		//Ignorer l'écriture des REMOTE_State (écriture d'un bloc de données).
		if((dataAddress == (blocAddress + ":" /* "REMOTE" */ "_State")) && stateWrite)
			continue;

		if (dataAddress.find("REMOTE") == 0 && ActionReadWriteData::systemNames.count(dataAddress.substr(6)) != 0)
			dataAddress.erase(0, 6);

		dataObject[Interface::global().sensorIdKey()] = dataAddress;
		dataObject[Interface::global().valueKey()] = value(m_readWriteRequest->sObject[i]); // Valeur 
		dataArray.push_back(dataObject);
	}

	data["data"] = dataArray;
	// trace format json
	std::string dataToSend = json_spirit::write_string( (const json_spirit::mValue &) data );
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s): send %s")
			% m_equipment.id
			% dataToSend;

	std::string dataToChannel;
	std::string topic = Interface::global().writeTopic();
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

	if(Interface::global().noRefresh())
		setAllDataState(DEVIO_NO_BD_REFRESH);
	else
		setAllDataState(ackResult);

	if(ackResult != DEVIO_OK )
		return Failed;

	m_equipment.restartInactivityTimer();
	return Completed;
}

json_spirit::mValue ActionWriteData::value(DEVIO_SRV_OBJECT& sObject)
{
	switch(sObject.usType)
	{
		case DEVIO_DATA_BOOL:
			return sObject.sValue.b ? true:false;
		case DEVIO_DATA_BYTE:
		case DEVIO_DATA_UCHAR:
		case DEVIO_DATA_CHAR:
			return (int)sObject.sValue.by;
		case DEVIO_DATA_USHORT:
		case DEVIO_DATA_SHORT: 
			return (int)sObject.sValue.s;
		case DEVIO_DATA_UINT:
		case DEVIO_DATA_INT:
		case DEVIO_DATA_ULONG:
		case DEVIO_DATA_LONG:	
			return sObject.sValue.l;
		case DEVIO_DATA_DOUBLE:	
			return sObject.sValue.d;
		case DEVIO_DATA_FLOAT:
			return (double)sObject.sValue.f;
		case DEVIO_DATA_STRING: // String
			{
				std::string value;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(DEVIO_DATA_STRING), sObject.sValue);
				devioValue >> value;
				return value;
			}
		case DEVIO_DATA_ARRAY: //Array
			break;
		default:
			break;
	}

	return nullptr;
}
}}