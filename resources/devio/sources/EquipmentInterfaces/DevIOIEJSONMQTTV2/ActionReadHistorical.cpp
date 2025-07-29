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
#include "ActionReadHistorical.h"
#include "Interface.h"

namespace DevIO { namespace JsonMQTTIE {

ActionReadHistorical::ActionReadHistorical(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest)
	: Action( equipment )
	, m_historicalRequest( historicalRequest )
	, m_historicalHandle(0)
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
	std::vector<Equipment::s_msgInfo> *msgs = m_equipment.getMsgInfo();
	if(msgs->empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): no historical data to read") % m_equipment.id;
		setState( DEVIO_OK );
		return Completed;
	}

	std::string address((PSZ)m_historicalRequest->sHistorical.aucDirFileEquipment);
	auto it = msgs->begin();
	while (it != msgs->end())
	{
		bool readHistorical = false;
		for (auto i = it->dataArrayList.begin(); i != it->dataArrayList.end(); i++)
		{
			std::string histoAddress = i->blocAddress.empty()? "histo":(i->blocAddress +"_H");
			if (strcmp(address.c_str(), histoAddress.c_str()) != 0)
				continue;

			readHistorical = true;
			for (auto ia = i->dataArray.begin(); ia != i->dataArray.end(); ++ia)
			{
				json_spirit::mObject obj = ia->get_obj();
				json_spirit::mObject::iterator io = obj.find(Interface::global().histoValue());
				bool histoValue = (io != obj.end() && io->second.type() == json_spirit::bool_type && !io->second.is_null()) ? io->second.get_bool() : false;
				if(!histoValue)
					continue;

				// Get data address
				io = obj.find(Interface::global().sensorIdKey());
				if (io == obj.end() || io->second.type() != json_spirit::str_type || io->second.is_null())
					continue;

				std::string dataAddress = io->second.get_str();
				setRecord(dataAddress, obj);
			}
		}

		if(readHistorical)
		{
			it = msgs->erase(it);
			continue;
		}

		++it;
	}
	
	m_equipment.restartInactivityTimer();
	setState( DEVIO_OK );
	return Completed;
}

void ActionReadHistorical::setRecord(const std::string& dataAddress, json_spirit::mObject& dataObject)
{
	_DEVIO_HISTO_RECORD sRecord;
	memset(&sRecord,0,sizeof(sRecord));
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
			return;
		}

		if(fullAddress != dataAddress)
			continue;

		DevIO::kit::AutoValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
		strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), blocAddress.c_str());
		strcpy( reinterpret_cast<char*>(sRecord.aucDataAddress), fullAddress.c_str());
		sRecord.usObjectType = object.usType;

		// Get record type
		json_spirit::mObject::iterator	it = dataObject.find(Interface::global().recordType());
		sRecord.usRecordType = (it != dataObject.end() && it->second.type() == json_spirit::int_type && !it->second.is_null()) ? it->second.get_int() : HISTO_RECORD_TYPE_MEASURE_STATE;

		it = dataObject.find(Interface::global().timestampKey());
		if (it  == dataObject.end())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): timestamp not found in json file") % m_equipment.id;
			return;
		}

		std::string timestamp;
		if (it->second.type() == json_spirit::str_type)
			timestamp = it->second.get_str();
		else if (it->second.type() == json_spirit::int_type)
		{
			std::ostringstream oss;
			unsigned __int64 ts = it->second.get_uint64();
			oss << ts;
			timestamp = oss.str();
		}

		if(!Interface::global().getTime(timestamp, sRecord.sTime))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): timestamp error") 
				% m_equipment.id;
			return;
		}

		std::string context(m_historicalRequest->sHistorical.achIEContext); // date (TimeStamp) de l'échantillion le plus récent dans le context
		unsigned long ultimestamp = 0;
		StringToValue<unsigned long>(context.c_str(), ultimestamp);
		DevIOTime currentContext(ultimestamp);

		if (sRecord.sTime.ulTimeT <= currentContext.ulTimeT)
			return;

		it = dataObject.find(Interface::global().valueKey());
		if (it  == dataObject.end())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): value not found in json file") 
				% m_equipment.id;
			return;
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
					return;
				}
		}

		if (sRecord.usState == DEVIO_OK)
		{
			sRecord.sValue = devioValue.value();
			DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
			setHistoricalContext(sRecord.sTime.ulTimeT);
			break;
		}
	}
}

void ActionReadHistorical::setHistoricalContext(ULONG ulTimeT)
{
	std::ostringstream historicalContext;
	historicalContext << ulTimeT;

	if (!historicalContext.str().empty())
		strcpy(m_historicalRequest->sHistorical.achIEContext, historicalContext.str().c_str());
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

} }
