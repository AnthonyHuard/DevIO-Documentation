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
#include "ActionReadTrend.h"
#include "ActionAuthentification.h"
#include "ActionHttp.h"
#include "Equipment.h"
#include "Interface.h"

namespace DevIO { namespace OZWx72IE {

ActionReadTrend::ActionReadTrend(Equipment & equipment,DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, int trendNr)
	: ActionReadHistorical(equipment, historicalRequest)
	, m_trendNr(trendNr)
	, m_numberOfHistoricalRecord(0)
{
}

std::string ActionReadTrend::traceName() const
{
	return "reading trend";
}

Action::Result ActionReadTrend::start()
{
	return subActionTrend();
}

Action::Result ActionReadTrend::subActionTrend()
{
	DevIOStartHistoricalRecord(m_historicalRequest.data(), &m_historicalHandle);

	//Request URI -> http://mydevice/api/trend/download.format
	std::stringstream s_requestURL;
	s_requestURL << (Interface::global().isHttp()? "http":"https") << "://" << m_equipment.getDeviceIP()  << "/api/trend/download.json";
	s_requestURL << "?SessionId=" << m_equipment.getSessionId();
	s_requestURL << "&TrendNr=" << m_trendNr;

	time_t ulTime = time(NULL);
	std::string timeStamp(m_historicalRequest->sHistorical.achIEContext); // date (TimeStamp) de l'échantillion le plus récent dans le context
	if( timeStamp.length())
	{
		ulTime = (time_t) strtol(timeStamp.c_str(),NULL,10);
		startTimeAndDate(s_requestURL ,ulTime);
	}
	else if(Interface::global().defaultMaxDay() != 0)
	{
		ulTime -= Interface::global().defaultMaxDay() * 24 * 3600;
		startTimeAndDate(s_requestURL ,ulTime);
	}
	else // curent date and time
		startTimeAndDate(s_requestURL ,ulTime);

	ulTime = time(NULL);
	endTimeAndDate(s_requestURL ,ulTime);
	
	std::string requestURL = s_requestURL.str();
	return startSubAction( new ActionHttpGet(m_equipment, requestURL), this, &ActionReadTrend::subActionHttpGetCompleted);
}

Action::Result ActionReadTrend::subActionHttpGetCompleted(Result subActionResult, ActionHttp & subAction)
{
	/*{
		"Download": {},
		"Result": ...
	}*/

	if (subActionResult == Failed || subAction.httpStatus() != 200 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadTrend::subActionHttpGetCompleted HTTP Fail") % m_equipment.id;
		setState(DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mValue download_obj;
	try 
	{
		json_spirit::read_string_or_throw(subAction.responseValue(), download_obj);	
	}
	catch (const json_spirit::Error_position e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadTrend::subActionHttpGetCompleted json format error line[%d] column[%d], reason[%s]")
			% m_equipment.id
			% e.line_
			% e.column_
			% e.reason_.c_str();
		setState(DEVIO_NO_OK);
		return Failed;
	}

	if(download_obj.type() != json_spirit::obj_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadTrend::subActionHttpGetCompleted subAction.responseValue() not a object type") % m_equipment.id;
		setState(DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject obj = download_obj.get_obj();
	if (obj.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadTrend::subActionHttpGetCompleted JSON Object null") % m_equipment.id;
		setState(DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject::const_iterator it = obj.find("Result");
	if (it == obj.end() || (it->second.type() != json_spirit::obj_type))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadTrend::subActionHttpGetCompleted Result not found or not a JSON OBJECT_TYPE") % m_equipment.id;
		setState(DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject result = it->second.get_obj();
	if (result.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadTrend::subActionHttpGetCompleted Result Object null") % m_equipment.id;
		setState(DEVIO_NO_OK);
		return Failed;
	}
	std::string success = "";
	json_spirit::mObject::const_iterator it_success = result.find("Success");
	if (it_success != result.end() && (it_success->second.type() == json_spirit::str_type))
		success = it_success->second.get_str();

	if(success == "false")
	{
		json_spirit::mObject err;
		it_success = result.find("Error");
		if (it_success != result.end() && (it_success->second.type() == json_spirit::obj_type))
			err = it_success->second.get_obj();

		std::string txt = "";
		std::string nr = "";
		if(err.size() != 0)
		{
			json_spirit::mObject::const_iterator it_txt = err.find("Txt");
			if (it_txt != err.end() && (it_txt->second.type() == json_spirit::str_type))
				txt = it_txt->second.get_str();

			it_txt = err.find("Nr");
			if (it_txt != err.end() && (it_txt->second.type() == json_spirit::str_type))
				nr = it_txt->second.get_str();

			// Session not valid, get new SessionId.
			if(nr == "2")	
				return startSubAction(new ActionAuthentification(m_equipment), this, &ActionReadTrend::subActionAuthentificationCompleted);
		}

		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadTrend::subActionHttpGetCompleted service error <%s><%s>") 
			% m_equipment.id 
			% txt
			% nr;
		setState(DEVIO_NO_OK);
		return Failed;
	}

	it = obj.find("Download");
	if (it == obj.end() || (it->second.type() != json_spirit::obj_type))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadTrend::subActionHttpGetCompleted Download not found or not a JSON OBJECT_TYPE") % m_equipment.id;
		setState(DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject download = it->second.get_obj();
	if (download.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadTrend::subActionHttpGetCompleted Download JSON Object null") % m_equipment.id;
		setState(DEVIO_NO_DATA);
		return Completed;
	}

	json_spirit::mObject::const_iterator it_data = download.find("Data");
	if (it_data == download.end() || (it_data->second.type() != json_spirit::str_type))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadTrend::subActionHttpGetCompleted Data not found or not a JSON OBJECT_TYPE") % m_equipment.id;
		setState(DEVIO_NO_OK);
		return Failed;
	}

	std::string data = it_data->second.get_str();
	if(data.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadTrend::subActionHttpGetCompleted no data found") % m_equipment.id;
		setState(DEVIO_NO_DATA);
		return Completed;
	}

	return subActionReadData(data);
}

Action::Result ActionReadTrend::subActionReadData(const std::string& data)
{
	/*
	Linge 1		Information installation;
	Linge 2		;
	Linge 3		Nom installation;Adresse appareil;Type d'appareil;Numéro de série;Adresse IP;Création fichier;;Version fichier; 
	Linge 4		OZW772.16;1.0.4;OZW772.16;00FD00FF67C9;172.24.76.132;15:43;04.06.20;1.00;
	Linge 5		;
	Linge 6		Tendance canal 1;analyse CTA admin;
	Linge 7		Intervalle;15m;
	Linge 8		Début;15:43:00;04.06.2020;
	Linge 9		Fin;15:43:00;04.06.2020;
	Linge 10	;
	Linge 11    Date;Heure du jour;Home \u003E 1.1.51 CTA02 - Admin \u003E Inputs: Temp Reprise;Home \u003E 1.1.51 CTA02 - Admin \u003E Inputs: Temp Soufflage;Home \u003E 1.1.51 CTA02 - Admin \u003E Inputs: Temp ambiante A3.6;Home \u003E 1.1.51 CTA02 - Admin \u003E Inputs: Actual value outside temp;*/

	size_t numLine = 0;
	std::istringstream trend_file(data);
	std::string line;
	while(std::getline(trend_file, line))
	{
		numLine += 1;
		if( numLine > 11 )
		{
			int index = 0;
			s_dataValue dataValue;
			while (line.size() != 0)
			{
				std::string string_value;
				csvLine(line, string_value);
				
				if(index == 0)
				{
					dataValue.date = string_value;
					index++;
					continue;
				}

				if(index == 1)
				{
					dataValue.heure = string_value;
					index++;
					continue;
				}

				itrendData it= m_trendData.find(index);
				if(it != m_trendData.end())
				{
					dataValue.value= string_value;
					it->second.push_back(dataValue);
					dataValue.value.clear();
				}
				else
				{
					dataValue.value= string_value;
					dataValues data_values;
					data_values.push_back(dataValue);
					m_trendData.insert(trendData_pair(index, data_values));
					dataValue.value.clear();
				}
				index++;
			}
		}
	}
	return readHistorical();
}

Action::Result ActionReadTrend::readHistorical()
{
	_DEVIO_HISTO_RECORD sRecord;
	memset(&sRecord, 0, sizeof(sRecord));
	sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;	

	// context (TimeStamp) de l'échantillion le plus récent dans le context
	std::string context(m_historicalRequest->sHistorical.achIEContext);
	unsigned long ultimestamp = 0;
	StringToValue<unsigned long>(context.c_str(), ultimestamp);
	DevIOTime currentTimestamp(ultimestamp);
	std::string lastTimestamp = "";

	for(USHORT usCmp = 0; usCmp < m_historicalRequest->usNumberOfData; usCmp++)
	{
		DEVIO_SRV_OBJECT &sObject = m_historicalRequest->sObject[usCmp];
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
		strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), dataAddress.c_str()); // data index
		sRecord.usObjectType = sObject.usType;
		sRecord.usState = DEVIO_OK;

		int index = 0;
		boost::regex numeric("[0-9]+");
		if( boost::regex_match(dataAddress, numeric))
			index = atoi(dataAddress.c_str());

		dataValues values;
		itrendData it= m_trendData.find(index);
		if(it != m_trendData.end())
			values = it->second;
		else
			continue;

		 for (dataValues::iterator it = values.begin() ; it != values.end(); ++it)
		 {
			ULONG ulTimeT = dateTimeToTime_t(it->date, it->heure);
			std::ostringstream oss;
			oss.imbue(std::locale::classic());
			oss << ulTimeT;
			sRecord.sTime.ulTimeT = ulTimeT;

			if (currentTimestamp.ulTimeT >= ulTimeT)
				continue;

			DevIO::kit::AutoValue devioValue(static_cast<e_DEVIO_Objects>(sObject.usType), sObject.sValue);
			sRecord.usState = devioValue << it->value;
			if (sRecord.usState != DEVIO_OK)
				continue;

			sRecord.sValue = devioValue.value();
			if(DevIOSetHistoricalRecord(m_historicalHandle, sRecord) == DEVIO_OK)
			{
				m_numberOfHistoricalRecord++;
				lastTimestamp = oss.str();
			}
		 }
	}

	if( m_numberOfHistoricalRecord )
	{
		// mise à jour de l'échantillion le plus récent dans le context
		strcpy(m_historicalRequest->sHistorical.achIEContext, lastTimestamp.c_str());
		setState( DEVIO_OK );
	}
	else
		setState( DEVIO_NO_DATA);

	return Completed;
}

Action::Result ActionReadTrend::subActionAuthentificationCompleted(Result subActionResult, ActionAuthentification & subAction)
{	
	if (subActionResult == Failed )
	{
		setState(DEVIO_NO_OK);
		return subActionResult;
	}

	return subActionTrend();
}

ULONG ActionReadTrend::dateTimeToTime_t(const std::string& date, const std::string& hour)
{
	struct tm s_tm = {0};
	ULONG ulTime = 0;

	if( date.substr( 2, 1 ) == "." && date.substr( 5, 1 ) == "." && date.length() == 10)
	{
		int d = atoi(date.substr(0,2).c_str());	s_tm.tm_mday = d;
		int m = atoi(date.substr(3,2).c_str());	s_tm.tm_mon = m-1;
		int y = atoi(date.substr(6,4).c_str());	s_tm.tm_year = y-1900;
	}

	if( hour.substr( 2, 1 ) == ":" && hour.substr( 5, 1 ) == ":" && hour.length() == 8)
	{
		int h = atoi(hour.substr(0,2).c_str());	s_tm.tm_hour = h-1;
		int m = atoi(hour.substr(3,2).c_str());	s_tm.tm_min = m;
		int s = atoi(hour.substr(6,2).c_str());	s_tm.tm_sec = s;
	}

	TIME_ZONE_INFORMATION timeZoneInfos;
	GetTimeZoneInformation(&timeZoneInfos);
	ulTime = (ULONG)mktime(&s_tm);

	return ulTime;
}
}}