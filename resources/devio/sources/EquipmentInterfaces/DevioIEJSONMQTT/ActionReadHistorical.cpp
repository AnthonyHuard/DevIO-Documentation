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
#include "Equipment.h"
#include "ActionReadHistorical.h"
#include "Interface.h"

namespace DevIO { namespace JsonMQTTIE {

ActionReadHistorical::ActionReadHistorical(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest)
	: Action( equipment )
	, m_historicalRequest( historicalRequest )
	, m_historicalHandle(0)
	, m_numberOfHistoricalRecord( 0 )
	, m_timestamp("")
	, m_already(false)
{
	
}
std::string ActionReadHistorical::traceName() const
{
	return "reading historical";
}

void ActionReadHistorical::clean()
{
	Action::clean();
	setState( m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION );
}

Action::Result ActionReadHistorical::start()
{
	if ( !checkEquipmentConnected() )
	{
		setState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if ( m_historicalRequest->usNumberOfData == 0 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): No data") % m_equipment.id;
		setState( DEVIO_BAD_PARAMETERS );
		return Failed;
	}

	DevIOStartHistoricalRecord(m_historicalRequest.data(), &m_historicalHandle);

	// Récupérer les ARRAY !!.
	std::vector<Equipment::s_msgInfo> *msgs = m_equipment.getHistoricalMsgInfo();
	if(msgs->empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): no historical data to read") % m_equipment.id;
		setState( DEVIO_OK );
		return Completed;
	}

	auto it = msgs->begin();	
	while (it != msgs->end())
	{
		m_numberOfHistoricalRecord = 0;
		m_timestamp = "";
		m_already = false;
		std::string acknowledgeMsg = "";
		if(!readHistorical(it->dataArray, acknowledgeMsg))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): read historical data from message id %s failed") 
					% m_equipment.id
					% it->msgid;

			if(!sendACK(it->topicName, it->qos, it->msgid, acknowledgeMsg))
			{
				setState( DEVIO_NO_OK );
				return Failed;
			}

			it = msgs->erase(it);
			if(!msgs->empty())
				continue;
			else
			{
				setState( DEVIO_NO_OK);
				return Failed;
			}
		}	

		if( m_numberOfHistoricalRecord != 0   || m_already)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s): read historical data from message id %s completed") 
					% m_equipment.id
					% it->msgid;

			strcpy(m_historicalRequest->sHistorical.achIEContext, m_timestamp.c_str());
			acknowledgeMsg = "Acknowledge " + std::string((PSZ) m_historicalRequest->sHeader.sPassport.sId.aucName);
			if(!sendACK(it->topicName, it->qos, it->msgid, acknowledgeMsg))
			{
				setState( DEVIO_NO_OK );
				return Failed;
			}

			it = msgs->erase(it);
		}
		else
			++it;
	}

	m_equipment.restartInactivityTimer();
	setState( DEVIO_OK );
	return Completed;
}

bool ActionReadHistorical::readHistorical(json_spirit::mArray& dataArray, std::string& acknowledgeMsg)
{
	json_spirit::mArray::iterator it = dataArray.begin();
	for (; it!= dataArray.end(); ++it)
	{
		json_spirit::mObject obj = it->get_obj();

		// get data address
		std::string dataAddress = "";
		json_spirit::mObject::iterator itObj = obj.find("dataName");
		if (itObj  != obj.end())
			dataAddress = itObj->second.get_str();
		else
			continue;

		if(!setRecord(dataAddress, acknowledgeMsg, obj))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): setRecord failed") 
				% m_equipment.id;
			return false;
		}
	}

	return true;
}

bool ActionReadHistorical::setRecord(const std::string& dataAddress, std::string& acknowledgeMsg, json_spirit::mObject& dataObject)
{
	_DEVIO_HISTO_RECORD sRecord;
	memset(&sRecord,0,sizeof(sRecord));
	sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
	sRecord.usState = DEVIO_OK;	

	for(int i=0; i < m_historicalRequest->usNumberOfData; i++)
	{		
		DEVIO_SRV_OBJECT& object = m_historicalRequest->sObject[i];
		std::string blocAddress;
		std::string fullAddress;
		
		if(!tokenizeItemAddress((PSZ)object.aucAddress, blocAddress, fullAddress) )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): tokenizeItemAddress failed") 
					% m_equipment.id;
			return false;
		}

		if(fullAddress != dataAddress)
			continue;

		DevIO::kit::AutoValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
		strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), blocAddress.c_str());
		strcpy( reinterpret_cast<char*>(sRecord.aucDataAddress), fullAddress.c_str());
		sRecord.usObjectType = object.usType;

		json_spirit::mObject::iterator it = dataObject.find("timestamp");
		if (it  == dataObject.end())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): timestamp not found in json file") % m_equipment.id;
			acknowledgeMsg = "timestamp not found in json file";
			return false;
		}
	
		if (it->second.type() == json_spirit::str_type)
			m_timestamp = it->second.get_str();
		else if (it->second.type() == json_spirit::int_type)
		{
			std::ostringstream oss;
			unsigned __int64 ts = it->second.get_uint64();
			oss << ts;
			m_timestamp = oss.str();
		}
	
		std::string date(m_historicalRequest->sHistorical.achIEContext); // date (TimeStamp) de l'échantillion le plus récent dans le context
		if(m_timestamp == date)
		{
			m_already = true;
			continue;
		}

		if(!sRecordTime(m_timestamp, sRecord))
		{
			acknowledgeMsg = "timestamp error";
			return false;
		}
		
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
				sRecord.usState = devioValue << it->second.get_bool();
				break;
			case json_spirit::int_type:
				sRecord.usState = devioValue << it->second.get_int();
				break;
			case json_spirit::real_type:
				sRecord.usState = devioValue << it->second.get_real();
				break;
			case json_spirit::str_type:
				sRecord.usState = devioValue << it->second.get_str();
				break;
			default:
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): data type of %s not supported") 
						% m_equipment.id
						% dataAddress;
					return false;
				}
		}
		if (sRecord.usState == DEVIO_OK)
		{
			sRecord.sValue = devioValue.value();
			DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
			m_numberOfHistoricalRecord++;
			break;
		}
	}

	return true;
}

void ActionReadHistorical::setState(USHORT usState)
{
	m_historicalRequest->usState = usState;
	m_historicalRequest->sTime = DevIOTime::now();

	if (m_historicalHandle)
	{
		DevIOStopHistoricalRecord(m_historicalHandle, usState);
	}
}

bool ActionReadHistorical::tokenizeItemAddress(const std::string & address, std::string & blocAddress, std::string & fullAddress)
{
	// address contient [<adresse du bloc>][<adresse de l'item>]
	// Exemple: [][] ===>  blocAddress = ; itemAddress = ;

	size_t blocAddressBegin = address.find('[');
	if ( blocAddressBegin == std::string::npos ) return false;

	size_t blocAddressEnd = address.find(']', blocAddressBegin);
	if ( blocAddressEnd == std::string::npos ) return false;

	blocAddressBegin++;
	blocAddress = address.substr(blocAddressBegin, blocAddressEnd - blocAddressBegin);

	size_t itemAddressBegin = address.find('[', blocAddressEnd);
	if ( itemAddressBegin == std::string::npos ) return false;

	size_t itemAddressEnd = address.find(']', itemAddressBegin);
	if ( itemAddressEnd == std::string::npos ) return false;

	itemAddressBegin++;
	fullAddress = address.substr(itemAddressBegin, itemAddressEnd - itemAddressBegin);

	return true;
}

bool ActionReadHistorical::sRecordTime(std::string& timestamp, _DEVIO_HISTO_RECORD& sRecord)
{
	const boost::regex itemISO("([0-9]{4})-([0-9]{2})-([0-9]{2})T([0-9]{2}):([0-9]{2}):([0-9]{2}).([0-9]{3})Z");
	boost::smatch what;
	if(timestamp.size() == 10) // UNIX timestamp.
	{
		unsigned long ultimestamp;
		if( !StringToValue<unsigned long>(timestamp.c_str(), ultimestamp))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad time, format(UNIX timestamp)") % m_equipment.id;
			return false;
		}
			
		sRecord.sTime.ulTimeT = ultimestamp;
		sRecord.sTime.usMs = 0; // 0 milliseconde
	}
	else if(timestamp.size() == 13)// Timestamp in milliseconds
	{
		unsigned long long ultimestamp;
		if( !StringToValue<unsigned long long>(timestamp.c_str(), ultimestamp))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad time, format(Timestamp in milliseconds)") % m_equipment.id;
			return false;
		}

		//1000 milliseconds in a second
		sRecord.sTime.ulTimeT = ULONG(ultimestamp / 1000);
		sRecord.sTime.usMs = USHORT(ultimestamp - 1000 * sRecord.sTime.ulTimeT);
	}	
	else if(boost::regex_search(timestamp, what, itemISO)) // ISO : AAAA-mm-qqThh:mi:ss.msZ 
	{
		struct tm Tm;
		Tm.tm_year	= atoi(what[1].str().c_str()) - 1900;
		Tm.tm_mon	= atoi(what[2].str().c_str()) - 1;
		Tm.tm_mday	= atoi(what[3].str().c_str());
		Tm.tm_hour	= atoi(what[4].str().c_str());
		Tm.tm_min	= atoi(what[5].str().c_str());
		Tm.tm_sec	= atoi(what[6].str().c_str());
		Tm.tm_isdst = -1;
		sRecord.sTime.ulTimeT = (ULONG)mktime(&Tm);
		sRecord.sTime.usMs = (USHORT) atoi(what[7].str().c_str());
	} 
	else
		return false;

	return true;
}

bool ActionReadHistorical::sendACK(const std::string& topicName, const std::string& qos, const std::string& msgid, const std::string& acknowledgeMsg)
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
} }
