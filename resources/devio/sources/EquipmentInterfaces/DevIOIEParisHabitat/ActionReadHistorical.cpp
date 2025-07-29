//----------------------------------------------------------------------------|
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
//----------------------------------------------------------------------------|

#ifdef _MSC_VER
	#pragma warning( disable : 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "Equipment.h"
#include "ActionReadHistorical.h"
#include "Interface.h"
#include "Action.h"

namespace DevIO { namespace PhabitatIE {

ActionReadHistorical::ActionReadHistorical(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest)
	: Action( equipment )
	, m_historicalRequest( historicalRequest )
	, m_historicalHandle(0)
	, m_numberOfHistoricalRecord( 0 )
	, m_udcnxReadHisto(false)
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

ActionReadHistorical::~ActionReadHistorical()
{
	if ( m_historicalHandle )
	{
		DevIOStopHistoricalRecord( m_historicalHandle, m_historicalRequest->usState );
	}

	// Deconnexion de l'équipement
	if( m_udcnxReadHisto)
	{
		m_equipment.unsollicitedDisconnect();
	}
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

	USHORT usErreur = DevIOStartHistoricalRecord( m_historicalRequest.data(), &m_historicalHandle);
	if(usErreur != DEVIO_OK)
	{
		setState( usErreur);
		return Failed;
	}

	//L'adresse de l'équipement.
	std::string eqAddress = (PSZ)m_historicalRequest->aucEquipmentAddress;

	std::string s_startDate = startDate();
	std::string s_currentDate = currentDate();
	if(s_startDate == s_currentDate)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s) : Unable to read today's data(Start=%s)") % m_equipment.id %s_currentDate;
		setState(DEVIO_OK);
		m_udcnxReadHisto = true;
		return Completed;
	}

	json_spirit::mArray customerListArray;
	customerListArray.push_back(eqAddress);

	json_spirit::mObject customerList;
	customerList["customerList"] = customerListArray;
	customerList["start"] = s_startDate;
	customerList["end"] = s_currentDate;

	json_spirit::mObject meterIndexRequest;
	meterIndexRequest["meterIndexRequest"] = customerList;
	
	std::string s_meterIndexRequest = json_spirit::write_string( (const json_spirit::mValue &)meterIndexRequest);
	return startSubAction( new ActionHttpPost(m_equipment,Interface::global().indexUrl() + "Customer?action=dailyMeterIndex", s_meterIndexRequest, false, m_equipment.getC3auth(), m_equipment.useBearerToken()), this, &ActionReadHistorical::subActionHttpsPostCompleted);
}

Action::Result ActionReadHistorical::subActionHttpsPostCompleted(Result subActionResult, ActionHttp & subAction)
{
	if (subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : ActionReadHistorical::subActionHttpsPostCompleted HTTP Fail") % m_equipment.id;
		setState(DEVIO_NO_OK);
		m_udcnxReadHisto = true;
		return Failed;
	}

	if (subAction.httpStatus() != 200 )
	{
		setState(httpStatusToDevioStatus(subAction.httpStatus()));
		m_udcnxReadHisto = true;
		return Failed;
	}

	json_spirit::mValue m_responseValue;
	if(subAction.responseValue().length())
		json_spirit::read_string(subAction.responseValue(), m_responseValue);

	if(m_responseValue.type() != json_spirit::obj_type )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : ActionReadHistorical::subAction.responseValue() not a JSON") % m_equipment.id;
		setState(DEVIO_NO_OK);
		m_udcnxReadHisto = true;
		return Failed;
	}

	// Vérification de l'existence de l'objet « result ».
	json_spirit::mObject result = m_responseValue.get_obj();
	json_spirit::mObject::iterator iresult = result.find("result");
	if( iresult == result.end())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : ActionReadHistorical::subAction.responseValue() object result not found") % m_equipment.id;
		setState(DEVIO_NO_OK);
		m_udcnxReadHisto = true;
		return Failed;
	}

	Action::Result recordResult = recordMesures(iresult->second.get_obj());
	if(recordResult == Action::Failed)
		return recordResult;

	if(!Interface::global().unsollRead())
	{
		setState(DEVIO_OK);
		return Completed;
	}

	for(auto it = m_lastValues.begin(); it != m_lastValues.end(); ++it)
	{
		std::string blocAddress = it->first;
		if(blocAddress.empty())
			unsolicitedReadOneData(it->second);
		else
			unsolicitedReadData(blocAddress, it->second);
	}

	setState(DEVIO_OK);
	return Completed;
}

Action::Result ActionReadHistorical::recordMesures(json_spirit::mObject& counter)
{
	_DEVIO_HISTO_RECORD sRecord;
	memset(&sRecord, 0, sizeof(sRecord));
	sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;

	USHORT usCurrentData = 0;
	for(usCurrentData = 0; usCurrentData < m_historicalRequest->usNumberOfData; usCurrentData++)
	{
		DEVIO_SRV_OBJECT &sObject = m_historicalRequest->sObject[usCurrentData];
		std::string blocAddress = "", dataAddress = "";
		if(!tokenizeItemAddress((PSZ)sObject.aucAddress, blocAddress, dataAddress) )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : Bad data address %s")
				% m_equipment.id
				% (PSZ)sObject.aucAddress;
			setState( DEVIO_BAD_PARAMETERS );
			return Failed;
		}

		strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), blocAddress.c_str());
		strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), dataAddress.c_str());
		sRecord.usObjectType = sObject.usType;

		std::string dataType = "";
		std::string missing = "_MISSING";
		// Search _MISSING
		std::string counterNumber = dataAddress;
		size_t pos = counterNumber.find(missing);
		if (pos != std::string::npos)
		{
			counterNumber.erase(pos, missing.length());
			dataType = "m_missing";
		}
		else
			dataType = "m_data";

		// Vérification de l'existence du numéro de compteur dans la première sous-structure des résultats récupérés.
		// Sinon, passage au numéro de compteur suivant.
		// numéro de compteur == adresse du donnée
		json_spirit::mObject::iterator iCmpNumber = counter.find(counterNumber);
		if( iCmpNumber == counter.end())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s) : counter number %s not found in result")
				% m_equipment.id
				% counterNumber;
			continue;
		}

		// Vérification de l'existence du type d'index dans la deuxiéme sous-structure des résultats récupérés.
		// Le type d'index ==  « lastEnergyIndex »  ou « lastVolumeIndex » en fonction de chaque compteur. 
		json_spirit::mObject::iterator iIndexType = iCmpNumber->second.get_obj().find("lastEnergyIndex");
		if( iIndexType == iCmpNumber->second.get_obj().end())
		{
			iIndexType = iCmpNumber->second.get_obj().find("lastVolumeIndex");
			if( iIndexType == iCmpNumber->second.get_obj().end())
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s) : counter number %s(the type of index not found) ")
					% m_equipment.id
					% counterNumber;
				continue;
			}
		}

		std::string startDate;
		json_spirit::mObject::iterator iStart = iIndexType->second.get_obj().find("m_start");
		if( iStart != iIndexType->second.get_obj().end())
			startDate = iStart->second.get_str();

		json_spirit::mObject::iterator iData= iIndexType->second.get_obj().find(dataType);
		if( iData != iIndexType->second.get_obj().end())
		{
			json_spirit::mArray dataArray = iData->second.get_array();
			for( USHORT us = 0; us< dataArray.size(); us++)
			{
				if( !recordTime(startDate , sRecord.sTime, us))
					continue;

				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(sRecord.usObjectType), sRecord.sValue);
				if(dataArray[us].type() == json_spirit::int_type)
				{
					int value = dataArray[us].get_int();
					if(!Interface::global().acceptUnavailableData() && _stricmp(dataType.c_str(),"m_data") == 0 && value == 0 ) continue;
					sRecord.usState = devioValue << value;
				}
				else if(dataArray[us].type() == json_spirit::real_type)
				{
					double value = dataArray[us].get_real();
					if(!Interface::global().acceptUnavailableData() && _stricmp(dataType.c_str(),"m_data") == 0 && value == 0.0 ) continue;
					sRecord.usState = devioValue << value;
				}

				if( DevIOSetHistoricalRecord( m_historicalHandle, sRecord ) != DEVIO_OK )
				{
					setState( DEVIO_NO_OK);
					return Failed;
				}

				setLastValue(blocAddress, dataAddress, sRecord);
				m_numberOfHistoricalRecord++;
			}
		}

		auto irm = m_lastValues.find(blocAddress);
		if(irm == m_lastValues.end())
			continue;

		recordMap records = irm->second;
		auto ir = records.find(dataAddress);
		if(ir == records.end())
			continue;

		m_historicalRequest->sObject[usCurrentData].sValue = ir->second.sValue;
		m_historicalRequest->sObject[usCurrentData].sTime = ir->second.sTime;
		m_historicalRequest->sObject[usCurrentData].usState = ir->second.usState;

		//le contexte d'historique contient la date du jour dernière lecture de données.
		ULONG endDate = m_historicalRequest->sObject[usCurrentData].sTime.ulTimeT + (24*3600);
		strcpy(m_historicalRequest->sHistorical.achIEContext, ValueToString<unsigned long>(endDate).c_str());
	}

	// termine: positionnement statut sur le nb d' enregistrements envoyes
	if( m_numberOfHistoricalRecord )
		setState( DEVIO_OK );
	else
		setState( DEVIO_NO_DATA);

	return Completed;
}

void ActionReadHistorical::setLastValue(const std::string& blocAddress, const std::string& dataAddress, _DEVIO_HISTO_RECORD& sRecord)
{
	auto it = m_lastValues.find(blocAddress);
	if(it == m_lastValues.end())
	{
		recordMap rm;
		rm.insert(std::make_pair(dataAddress, LastValues(sRecord.usState, sRecord.usObjectType, sRecord.sValue, sRecord.sTime)));
		m_lastValues.insert(std::make_pair(blocAddress, rm));
		return;
	}

	it->second[dataAddress].usState = sRecord.usState;
	it->second[dataAddress].usType = sRecord.usObjectType;
	it->second[dataAddress].sValue = sRecord.sValue;
	it->second[dataAddress].sTime = sRecord.sTime;
}

void ActionReadHistorical::unsolicitedReadOneData(recordMap& values)
{
	for(auto it = values.begin(); it != values.end(); ++it)
	{
		ULONG usLen = sizeof( DEVIO_SRV_OBJECT );
		DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead( (PDEVIO_SRV_READ)DevIOMemAlloc(usLen) );
		memset(pSrvRead.get(), 0, usLen);

		pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
		pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
		pSrvRead->hEquipmentHandle						= DEVIO_NO_HANDLE;
		pSrvRead->hBlocHandle							= DEVIO_NO_HANDLE;
		pSrvRead->sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
		pSrvRead->usBlocTypeIO							= DEVIO_INPUT_OUTPUT;
		pSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;
		pSrvRead->usNumberOfData = 1;
		strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), reinterpret_cast<char*>(m_historicalRequest->aucEquipmentAddress));
		strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), "");

		DEVIO_SRV_OBJECT& object = pSrvRead->sObject[0];
		strcpy(reinterpret_cast<char*>(object.aucAddress), it->first.c_str());
		object.usTypeIO = DEVIO_INPUT;
		object.usState = DEVIO_OK;
		object.hHandle = DEVIO_NO_HANDLE;

		object.usType = it->second.usType;
		object.sValue = it->second.sValue;
		object.sTime = it->second.sTime;
		
		DevIOReqSendL( (char*)Interface::global().serverName().c_str(),
						DEVIO_RID_UNSOLLICITED_READ,
						pSrvRead.get(),
						usLen,
						DEVIO_PRIORITY_MIDLE_HIGHT);

		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());
	}
}

void ActionReadHistorical::unsolicitedReadData(const std::string& blocAddress, recordMap& values)
{
	ULONG usLen = sizeof(DEVIO_SRV_READ) + (values.size() - 1) * sizeof( DEVIO_SRV_OBJECT );
	DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead( (PDEVIO_SRV_READ)DevIOMemAlloc(usLen) );
	memset(pSrvRead.get(), 0, usLen);
			
	pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
	pSrvRead->hEquipmentHandle						= DEVIO_NO_HANDLE;
	pSrvRead->hBlocHandle							= DEVIO_NO_HANDLE;
	pSrvRead->sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
	pSrvRead->usBlocTypeIO							= DEVIO_INPUT_OUTPUT;
	pSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;
	pSrvRead->usNumberOfData = values.size();
	
	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), reinterpret_cast<char*>(m_historicalRequest->aucEquipmentAddress));
	strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), blocAddress.c_str());
	int i = 0;
	for(auto it = values.begin(); it != values.end(); ++it, ++i)
	{
		DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
		strcpy(reinterpret_cast<char*>(pSrvRead->sObject[i].aucAddress), it->first.c_str());
		object.usTypeIO = DEVIO_INPUT;
		object.usState = DEVIO_OK;
		object.hHandle = DEVIO_NO_HANDLE;

		object.usType = it->second.usType;
		object.sValue = it->second.sValue;
		object.sTime = it->second.sTime;
	}

	if(pSrvRead->usNumberOfData)
	{
		DevIOReqSendL( (char*)Interface::global().serverName().c_str(),
					DEVIO_RID_UNSOLLICITED_READ,
					pSrvRead.get(),
					usLen,
					DEVIO_PRIORITY_MIDLE_HIGHT);
	
		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());
	}
}
// Get start date, format is aaaa-mm-qq
const std::string ActionReadHistorical::startDate()
{
	std::string sCntx; // date (TimeStamp) de l'échantillion le plus récent dans le context
	if (strlen(m_historicalRequest->sHistorical.achIEContext))
		sCntx = m_historicalRequest->sHistorical.achIEContext;

	bool all = false;
	time_t startData;
	if ( Interface::global().defaultMaxDay() != 0 )
	{
		if ( sCntx.length() )
			startData = (time_t) strtol(sCntx.c_str(),NULL,10);
		else
		{
			time_t curr_time = time(NULL); 
			curr_time -= Interface::global().defaultMaxDay() * 24 * 3600;
			startData = curr_time;
		}
	}
	else
	{
		if ( sCntx.length() )
			startData = (time_t) strtol(sCntx.c_str(),NULL,10);
		else
			all = true;
	}

	// start ne doit pas être antérieure à 2018-10-01
	std::string start = "";
	if(all)
		start = "2018-10-01";
	else
		start = dateToString(startData);

	return start;
}

const std::string ActionReadHistorical::dateToString(time_t ulTime)
{
	std::ostringstream date;
	struct tm *tm_local = localtime(&ulTime);
	date  << std::setw(4) << std::setfill( '0' ) << (tm_local->tm_year+1900) << "-"
		  << std::setw(2) << std::setfill( '0' ) << (tm_local->tm_mon+1)	 << "-"
		  << std::setw(2) << std::setfill( '0' ) << tm_local->tm_mday		 << "";
	return date.str();
}
// Get current date, format is aaaa-mm-qq
const std::string ActionReadHistorical::currentDate()
{
	std::ostringstream currentDate;
	time_t curr_time = time(NULL);
	struct tm *tm_local = localtime(&curr_time);
	currentDate << std::setw(4) << std::setfill( '0' ) << (tm_local->tm_year+1900) << "-"
				<< std::setw(2) << std::setfill( '0' ) << (tm_local->tm_mon+1)	 << "-"
				<< std::setw(2) << std::setfill( '0' ) << tm_local->tm_mday		 << "";
	return currentDate.str();
}

bool ActionReadHistorical::recordTime( const std::string& date, _DEVIO_TIME& rt, USHORT us)
{
	boost::regex re("([0-9]{4})-((?:0[1-9])|(?:1[0-2]))-((?:0[1-9])|(?:[12][0-9])|(?:3[01]))T((?:[01][0-9])|(?:2[0-3])):([0-5][0-9]):([0-5][0-9])\\.?([0-9]{3})?");
	boost::smatch what;
	if (!boost::regex_match(date, what, re))
		return false;

	struct tm sTime;
	memset( &sTime, 0, sizeof( sTime ));
	sTime.tm_mday = atoi(what.str(3).c_str()) + us;
	sTime.tm_mon  = atoi(what.str(2).c_str()) - 1;
	sTime.tm_year = atoi(what.str(1).c_str()) - 1900;
	sTime.tm_hour = atoi(what.str(4).c_str());
	sTime.tm_min  = atoi(what.str(5).c_str());
	sTime.tm_sec  = atoi(what.str(6).c_str());
	sTime.tm_isdst = -1;
	rt.ulTimeT = (ULONG)mktime(&sTime);

	std::string ms = what[7].str();
	rt.usMs = ms.empty()? 0: (USHORT)atoi(ms.c_str());
	return true;
}

bool ActionReadHistorical::tokenizeItemAddress(const std::string & address, std::string & blocAddress, std::string & fullAddress)
{
	// address contient [<adresse du bloc>][<adresse de l'item>]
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

void ActionReadHistorical::setState(USHORT usState)
{
	m_historicalRequest->usState = usState;
	m_historicalRequest->sTime = DevIOTime::now();
}
}}