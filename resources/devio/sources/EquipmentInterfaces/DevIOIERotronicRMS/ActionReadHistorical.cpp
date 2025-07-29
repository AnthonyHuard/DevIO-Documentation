//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2021					  |
//                           All Rights Reserved                              |
//                                                                            |
//----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251)
#endif

#include "stdafx.h"
#include "Equipment.h"
#include "Action.h"
#include "ActionReadHistorical.h"

namespace DevIO { namespace rotronicRMSIE {

ActionReadHistorical::ActionReadHistorical(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest)
	: Action( equipment )
	, m_historicalRequest( historicalRequest )
	, m_historicalHandle(0)
	, m_currentData(0)
{
}
ActionReadHistorical::~ActionReadHistorical()
{
}
void ActionReadHistorical::clean()
{
	Action::clean();
	setState( m_equipment.connected() ? DEVIO_NO_OK : DEVIO_NO_BD_REFRESH );
}
std::string ActionReadHistorical::traceName() const
{
	return "reading historical";
}
bool tokenizeItemAddress(const std::string & address, std::string & blocAddress, std::string & fullAddress)
{
	// address contient [<adresse du bloc>][<adresse de l'item>]
	// Exemple: [BlocSensorOne][DataAdress] ===>  blocAddress = BlocSensorOne; fullAddress = DataAdress;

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
Action::Result ActionReadHistorical::start()
{
	if ( !checkEquipmentConnected() )
	{
		setState( DEVIO_NO_BD_REFRESH );
		return Failed;
	}

	if ( m_historicalRequest->usNumberOfData == 0 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : No Data Historical request") % m_equipment.id;
		setState( DEVIO_BAD_PARAMETERS );
		return Failed;
	}
	
	DevIOStartHistoricalRecord(m_historicalRequest.data(), &m_historicalHandle);
	std::string from, to;
	rmsStartHistoricalDate(from, to);
	return readHistoricalOneData(from, to);
}

Action::Result ActionReadHistorical::readHistoricalOneData(const std::string&from, const std::string& to)
{
	DEVIO_SRV_OBJECT &sObject = m_historicalRequest->sObject[m_currentData];
	std::string blocAddress = "", dataAddress = "";
	if (!tokenizeItemAddress((PSZ)sObject.aucAddress, blocAddress, dataAddress))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : Bad data address %s")
			% m_equipment.id
			% (PSZ)sObject.aucAddress;
		setState(DEVIO_BAD_PARAMETERS);
		return Failed;
	}

	// Data Request :
	// Parameter:
	// {ID: 1234, From: "2018-02-25T09:01:30+01:00", To : "2018-02-26T09:01:30+01:00", Count : 500, Order : "Asc", Token : "xxxxxxxxxxxxxxxxxx.xxxxxxxxxxxxxxxxx.xxxxxxxxxxxxxxxxxx"}
	std::stringstream ss;
	ss << Interface::global().historicalCount();

	m_failedHistoricalContext = from;
	json_spirit::mObject request_data;
	request_data["ID"] = dataAddress;
	request_data["From"] = from;
	request_data["To"] = to;
	request_data["Count"] = ss.str();
	request_data["Order"] = "Asc";
	request_data["Token"] = m_equipment.getToken();

	return startSubAction(new ActionHttpPost(m_equipment, Interface::global().baseUrl() + "API/DataHistory.ashx", request_data, "application/json"), this, &ActionReadHistorical::subActionHttpPostCompleted);
}

Action::Result ActionReadHistorical::subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction)
{
	// Example:
	/* 
	{Status: OK
	ID : 1234,
	Name : Measurepoint - Name,
	Parameter : Temperature,
	Unit : °C,
	Data :
	[{Time: 2018 - 02 - 25T09 : 01 : 30 + 01 : 00, Value : 23.12},{Time: 2018 - 02 - 25T09 : 02 : 30 + 01 : 00, Value : 23.14}]}*/
	if (subActionResult == Failed)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : ActionReadHistorical::subActionHttpPostCompleted HTTP Fail") % m_equipment.id;
		setState(DEVIO_NO_OK);
		return Failed;
	}

	if (subAction.httpStatus() != 200)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : ActionReadHistorical::subActionHttpPostCompleted HTTP Fail") % m_equipment.id;
		setState(httpStatusToDevioStatus(subAction.httpStatus()));
		return Failed;
	}

	json_spirit::mValue historicalData;
	try
	{
		json_spirit::read_string_or_throw(subAction.responseValue(), historicalData);
	}
	catch (const json_spirit::Error_position e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : ActionReadHistorical::subActionHttpPostCompleted json format error line[%d] column[%d], reason[%s]")
			% m_equipment.id
			% e.line_
			% e.column_
			% e.reason_.c_str();
		setState(DEVIO_NO_OK);
		return Failed;
	}

	if (historicalData.type() != json_spirit::obj_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : ActionReadHistorical::subActionHttpPostCompleted subAction.responseValue() not a JSON") % m_equipment.id;
		setState(DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject obj = historicalData.get_obj();
	if (obj.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : ActionReadHistorical::subActionHttpPostCompleted JSON Object null") % m_equipment.id;
		setState(DEVIO_NO_OK);
		return Failed;
	}

	// Status
	std::string status = "";
	json_spirit::mObject::const_iterator it = obj.find("Status");
	if (it == obj.end())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : ActionReadHistorical::subActionHttpPostCompleted status error not found") % m_equipment.id;
		setState(DEVIO_NO_OK);
		return Failed;
	}
	
	status = it->second.get_str();
	//"Token invalid"-> get a new token.
	if (!_stricmp(status.c_str(), "Token invalid"))
		return subActionAuthentification();
	
	if (_stricmp(status.c_str(), "OK") != 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : ActionReadHistorical::subActionHttpPostCompleted status error %s") % m_equipment.id %  status;
		setState(DEVIO_NO_OK);
		return Failed;
	}

	// Data -> Measure value (will be saved in float format).
	json_spirit::mArray dataArray;
	it = obj.find("Data");
	if (it != obj.end())
		dataArray = it->second.get_array();

	if (dataArray.size() > 0)
	{
		return readRecords(dataArray);
	}
		
	// Parameter -> Measure point Type : 0 = unknown / analog input, 1 = Humidity, 2 = Temperature, 32 = CO2, 48 = Pressure, 49 = Differential pressure, 62 = Logic input(0 / 1),
	//63 = Logic output(0 / 1)

	if (m_currentData < m_historicalRequest->usNumberOfData - 1)
	{
		m_currentData++;
		std::string from, to;
		rmsStartHistoricalDate(from, to);
		return readHistoricalOneData(from, to);
	}
	
	setState(DEVIO_OK);
	return Completed;
}

Action::Result ActionReadHistorical::subActionAuthentification()
{
	// Token Request : 
	// Parameter:
	// {UserId: 1234, Username : "Meier", Password : 12$456, RequestType : "DataHistory", ExpirationDays : 30}
	json_spirit::mObject request_data;
	request_data["UserId"] = m_equipment.id.equipmentAddress;
	request_data["Username"] = m_equipment.getUser();
	request_data["Password"] = m_equipment.getPwd();
	request_data["RequestType"] = m_equipment.getRequestType();
	request_data["ExpirationDays"] = Interface::global().expirationDays();
	return startSubAction(new ActionHttpPost(m_equipment, Interface::global().baseUrl() + "API/RequestToken.ashx", request_data, "application/json", true), this, &ActionReadHistorical::subActionHttpPostTokenCompleted);
}

Action::Result ActionReadHistorical::subActionHttpPostTokenCompleted(Result subActionResult, ActionHttp & subAction)
{
	// Example:
	/*{UserId: 1234, RequestType: DataHistory, Token: xxxxxxxxxxxxxxxxxxx.xxxxxxxxxxxxxxxxxxx.xxxxxxxxxxxxxxxxxxxxxxxxx, Status: OK} */
	if (subActionResult == Failed)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : ActionReadHistorical::subActionHttpPostTokenCompleted HTTP Fail") % m_equipment.id;
		setState(DEVIO_NO_OK);
		return Failed;
	}

	if (subAction.httpStatus() != 200)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : ActionReadHistorical::subActionHttpPostTokenCompleted HTTP Fail") % m_equipment.id;
		setState(httpStatusToDevioStatus(subAction.httpStatus()));
		return Failed;
	}

	json_spirit::mValue jsonAccessToken;
	try
	{
		json_spirit::read_string_or_throw(subAction.responseValue(), jsonAccessToken);
	}
	catch (const json_spirit::Error_position e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : ActionReadHistorical::subActionHttpPostTokenCompleted json format error line[%d] column[%d], reason[%s]")
			% m_equipment.id
			% e.line_
			% e.column_
			% e.reason_.c_str();
		setState(DEVIO_NO_OK);
		return Failed;
	}

	if (jsonAccessToken.type() != json_spirit::obj_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : ActionReadHistorical::subActionHttpPostTokenCompleted subAction.responseValue() not a JSON") % m_equipment.id;
		setState(DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject obj = jsonAccessToken.get_obj();
	if (obj.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : ActionReadHistorical::subActionHttpPostTokenCompleted JSON Object null") % m_equipment.id;
		setState(DEVIO_NO_OK);
		return Failed;
	}

	std::string token = "";
	json_spirit::mObject::const_iterator it = obj.find("Token");
	if (it != obj.end())
		token = it->second.get_str();

	if (token.length())
	{
		m_equipment.setToken(token);

		std::string to;
		time_t ulTime = time(NULL);
		// the end date should be different from the start date.
		rmsRequestDate(to, ulTime);
		return readHistoricalOneData(m_failedHistoricalContext, to);
	}

	setState(DEVIO_NO_OK);
	return Failed;
}

Action::Result ActionReadHistorical::readRecords(json_spirit::mArray dataArray)
{
	_DEVIO_HISTO_RECORD sRecord;
	memset(&sRecord, 0, sizeof(sRecord));
	sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;

	// context (TimeStamp) de l'échantillion le plus récent dans le context
	std::string historicalContext(m_historicalRequest->sHistorical.achIEContext);
	std::string lastRmsDate = "";

	DEVIO_SRV_OBJECT &sObject = m_historicalRequest->sObject[m_currentData];
	std::string blocAddress = "", dataAddress = "";
	if (!tokenizeItemAddress((PSZ)sObject.aucAddress, blocAddress, dataAddress))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : Bad data address %s")
			% m_equipment.id
			% (PSZ)sObject.aucAddress;
		setState(DEVIO_BAD_PARAMETERS);
		return Failed;
	}

	strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), blocAddress.c_str());
	strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), dataAddress.c_str()); // data index
	sRecord.usObjectType = sObject.usType;
	sRecord.usState = DEVIO_OK;

	for (json_spirit::mArray::iterator it = dataArray.begin(); it != dataArray.end(); ++it)
	{
		if (it->type() != json_spirit::obj_type)
			continue;

		json_spirit::mObject hObject = it->get_obj();
		json_spirit::mObject::const_iterator i = hObject.find("Time");
		if (i == hObject.end())
			continue;

		if (i->second.type() != json_spirit::str_type)
			continue;

		std::string time = i->second.get_str();
		rmstoDevioDate(time, &sRecord.sTime);
		std::ostringstream oss;
		oss.imbue(std::locale::classic());
		oss << sRecord.sTime.ulTimeT;

		i = hObject.find("Value");
		if (i == hObject.end())
			continue;

		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(sRecord.usObjectType), sRecord.sValue);
		sRecord.usState = devioValue << i->second.get_str();
		if (sRecord.usState == DEVIO_OK)
		{
			DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
			lastRmsDate = time;
			historicalContext = oss.str();
			m_historicalRequest->sObject[m_currentData].sValue = sRecord.sValue;
			m_historicalRequest->sObject[m_currentData].sTime = sRecord.sTime;
			m_historicalRequest->sObject[m_currentData].usState = sRecord.usState;
			m_realTimeData.insert(m_currentData);
		}
	}

	// mise à jour de l'échantillion le plus récent dans le context
	if(!historicalContext.empty())
		m_historicalContext = historicalContext;

	if (dataArray.size() == Interface::global().historicalCount() && !lastRmsDate.empty())
	{
		std::string to;
		time_t ulTime = time(NULL);
		// the end date should be different from the start date.
		rmsRequestDate(to, ulTime);
		return readHistoricalOneData(lastRmsDate, to);
	}

	if (m_currentData < m_historicalRequest->usNumberOfData - 1)
	{
		m_currentData++;

		std::string from, to;
		rmsStartHistoricalDate(from, to);
		return readHistoricalOneData(from, to);
	}

	setState(DEVIO_OK);	
	return Completed;
}

void ActionReadHistorical::realTimeData()
{
	if (!m_realTimeData.size())
		return;
	
	ULONG usLen = sizeof(DEVIO_SRV_READ) + (m_realTimeData.size() - 1) * sizeof( DEVIO_SRV_OBJECT );
	PDEVIO_SRV_READ pSrvRead = (PDEVIO_SRV_READ)DevIOMemAlloc(usLen);
	memset(pSrvRead,0,sizeof(usLen));
			
	pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
	pSrvRead->hEquipmentHandle						= DEVIO_UNSIGNIFIANT;
	pSrvRead->hBlocHandle							= DEVIO_UNSIGNIFIANT;
	pSrvRead->sHeader.sPassport.usNumBloc			= DEVIO_UNSIGNIFIANT;
	pSrvRead->usBlocTypeIO							= DEVIO_INPUT_OUTPUT;
	pSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;
	pSrvRead->usNumberOfData						= m_realTimeData.size();
	
	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), reinterpret_cast<char*>(m_historicalRequest->aucEquipmentAddress));
	int io=0;
	for (auto it = m_realTimeData.begin(); it != m_realTimeData.end(); ++it)
	{
		std::string blocAddress,dataAddress;	
		tokenizeItemAddress(std::string((char*)m_historicalRequest->sObject[*it].aucAddress), blocAddress, dataAddress);
		if(strlen((PSZ)pSrvRead->aucBlocAddress)==0)
			strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), blocAddress.c_str());
		strcpy(reinterpret_cast<char*>(pSrvRead->sObject[io].aucAddress), dataAddress.c_str());
		pSrvRead->sObject[io].usTypeIO = m_historicalRequest->sObject[*it].usTypeIO;
		pSrvRead->sObject[io].usState = DEVIO_OK;
		pSrvRead->sObject[io].usType = m_historicalRequest->sObject[*it].usType;
		pSrvRead->sObject[io].sValue = m_historicalRequest->sObject[*it].sValue;
		pSrvRead->sObject[io].sTime = m_historicalRequest->sObject[*it].sTime;
		io++;
	}
	DevIOReqSendL( (char*)Interface::global().serverName().c_str(),
			DEVIO_RID_UNSOLLICITED_READ,
			pSrvRead,
			usLen,
			DEVIO_PRIORITY_MIDLE_HIGHT);

	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead);
	DevIOMemFree( (PCHAR)pSrvRead );
}

void ActionReadHistorical::setState(USHORT usState)
{
	if (m_historicalHandle) 
		DevIOStopHistoricalRecord( m_historicalHandle, usState );

	// mise à jour de l'échantillion le plus récent dans le context
	if(!m_historicalContext.empty())
		strcpy(m_historicalRequest->sHistorical.achIEContext, m_historicalContext.c_str());

	m_historicalRequest->usState = usState;
	m_historicalRequest->sTime = DevIOTime::now();
	realTimeData();
}

bool ActionReadHistorical::rmstoDevioDate(const std::string& date, _DEVIO_TIME *pTime)
{
	// ISO 8601 Date format:
	// Local and Timezone: 2018-02-25T09:01:30+01:00
	// UTC : 2018-02-25T09:01:30Z
	const boost::regex UTC("([0-9]{4})-([0-9]{2})-([0-9]{2})T([0-9]{2}):([0-9]{2}):([0-9]{2}).*");
	boost::smatch what;
	if (boost::regex_search(date, what, UTC))
	{
		struct tm Tm;
		Tm.tm_year = atoi(what[1].str().c_str()) - 1900;
		Tm.tm_mon = atoi(what[2].str().c_str()) - 1;
		Tm.tm_mday = atoi(what[3].str().c_str());
		Tm.tm_hour = atoi(what[4].str().c_str());
		Tm.tm_min = atoi(what[5].str().c_str());
		Tm.tm_sec = atoi(what[6].str().c_str());
		Tm.tm_isdst = -1;
		pTime->ulTimeT = (ULONG)mktime(&Tm);
		pTime->usMs = 0;
		return true;
	}
	return false;
}

void ActionReadHistorical::rmsRequestDate(std::string& date, time_t ulTime)
{
	// ISO 8601 Date format:
	// Local and Timezone: 2018-02-25T09:01:30+01:00
	// UTC : 2018-02-25T09:01:30Z
	struct tm *timeinfo = localtime(&ulTime);
	char utc_date[100];
	strftime(utc_date, sizeof(utc_date), "%Y-%m-%dT%H:%M:%SZ", timeinfo);

	std::stringstream ss;
	ss << utc_date;
	date = ss.str();
}

void ActionReadHistorical::rmsStartHistoricalDate(std::string&from, std::string& to)
{
	time_t ulTime = time(NULL);
	std::string timeStamp(m_historicalRequest->sHistorical.achIEContext); // date (TimeStamp) de l'échantillion le plus récent dans le context
	if (timeStamp.length())
	{
		ulTime = (time_t)strtol(timeStamp.c_str(), NULL, 10);
		rmsRequestDate(from, ulTime);
	}
	else if (Interface::global().defaultMaxDay() != 0)
	{
		ulTime -= Interface::global().defaultMaxDay() * 24 * 3600;
		rmsRequestDate(from, ulTime);
	}
	else // curent date and time.
		rmsRequestDate(from, ulTime);

	ulTime = time(NULL);
	// the end date should be different from the start date.
	rmsRequestDate(to, ulTime); 
}
} }