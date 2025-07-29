//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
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
#include "CONNIT.h"

namespace DevIO { namespace ObjeniousIE {

ActionReadHistorical::ActionReadHistorical(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest)
	: Action( equipment )
	, m_historicalRequest( historicalRequest )
	, m_startDate("")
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
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): No Data") % m_equipment.id;
		setState( DEVIO_BAD_PARAMETERS );
		return Failed;
	}

	time_t ulTime ;
	std::string date(m_historicalRequest->sHistorical.achIEContext); // date (TimeStamp) de l'échantillion le plus récent dans le context
	std::string::size_type pos;
	if ((pos = date.find(';')) != std::string::npos)
		date.erase(pos);

	if(date.length())
	{
		ulTime = (time_t) strtol(date.c_str(),NULL,10);
		m_startDate = getUTC(ulTime);
	}
	else if( Interface::global().defaultMaxDay() != 0)
	{
		ulTime = time(NULL);
		ulTime -= Interface::global().defaultMaxDay() * 24 * 3600;
		m_startDate = getUTC(ulTime);
	}

	return startSubAction(new ActionHttpGet(m_equipment, getUrl()), this, &ActionReadHistorical::subActionHttpGetCompleted);	
}

Action::Result ActionReadHistorical::subActionHttpGetCompleted(Result subActionResult, ActionHttp & subAction)
{
	if (subActionResult == Failed || subAction.httpStatus() != 200 || subAction.responseValue().type() != json_spirit::obj_type)
	{
		setState(httpStatusToDevioStatus(subAction.httpStatus()));
		return Failed;
	}

	json_spirit::mObject obj = subAction.responseValue().get_obj();


	if( !AddData(obj) ) // Si on trouve pas le champs "Data" dans le JSON on sort !!
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Cant Add Sample !!") % m_equipment.id;
		setState(DEVIO_BAD_PARAMETERS);
		return Failed;
	}

	std::string start_exclusive = getStartExclusive(obj); //Lien historique suivant
	if (start_exclusive.length()) // il y a encore des historiques à lire on relance l'action de lecture GET
	{
		return startSubAction(new ActionHttpGet(m_equipment, getUrl()+"&start_exclusive=" + start_exclusive), this, &ActionReadHistorical::subActionHttpGetCompleted);	
	}
	
	if (!m_dataArray.size()) // Si il y a des histroriques à décoder et lire 
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) decodeData: No Data To Record") % m_equipment.id;
		setState(DEVIO_NO_DATA);
		return Completed;
	}

	// Decoder les historiques et les envoyer
	if (decodeData())
	{
		setState(DEVIO_OK);
		return Completed;
	}
	
	setState( DEVIO_NO_OK );
	return Failed;
}

// Sauvegarder le json récupéré
bool ActionReadHistorical::AddData(const json_spirit::mObject& obj)
{
	json_spirit::mObject::const_iterator it = obj.find("messages");

	if (it != obj.end())
	{
		if (it->second.type() != json_spirit::array_type)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) AddData: Array Type Dont Found") % m_equipment.id;
			return false;
		}

		json_spirit::mArray dataArray = it->second.get_array();

		for (size_t i = 0; i < dataArray.size(); ++i)
		{
			if (dataArray[i].type() != json_spirit::obj_type)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) AddData: Object in Array Dont Found") % m_equipment.id;
				return false;
			}
				
			json_spirit::mObject obj = dataArray[i].get_obj();
			json_spirit::mObject::iterator it2 = obj.find("timestamp");

			if (it2 == obj.end())
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) AddData: TimeStamp in Object Dont Found") % m_equipment.id;
				return false;
			}

			m_dataArray.push_back(dataArray[i]);
		}
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) AddData: Messages in Array Dont Found") % m_equipment.id;
		return false;
	}

	return true;
}

// Charger le lien suivant
std::string ActionReadHistorical::getStartExclusive(const json_spirit::mObject& obj)
{
	json_spirit::mObject::const_iterator it = obj.find("start_exclusive");

	if( it != obj.end() )
	{
		if( it->second.type() != json_spirit::str_type )
			return "";

		return it->second.get_str();
	}

	return "";
}

bool ActionReadHistorical::decodeData()
{
	std::vector<std::string> vContextFied;
	time_t lastRecordTimeStamp = 0;
	DevIO::IoT::DecodeTools::getContextInfos(m_historicalRequest, vContextFied); // context sous forme : timestamp;INIT_FLAG;DATA_FLAG;EVENT_FLAG;CONFIG_FLAG

	if (vContextFied.size() == 0 && Interface::global().defaultMaxRecordDay())
	{
		time_t now; time(&now);
		lastRecordTimeStamp = now - 3600 * 24 * Interface::global().defaultMaxRecordDay();
	}
	std::unique_ptr<DevIO::IoT::IDecoder> pDecoder( Interface::global().decoderFactory.createDecoder(&Interface::global(),m_equipment.getEquipmentType(), m_historicalRequest, Interface::global().serverName(),lastRecordTimeStamp) );

	if( pDecoder.get() == nullptr )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Decoder Not Found !!") % m_equipment.id;
		return false;
	}

	return pDecoder->DecodeMessage(m_dataArray);
}

void ActionReadHistorical::setState(USHORT usState)
{
	m_historicalRequest->usState = usState;
	m_historicalRequest->sTime = DevIOTime::now();
}
std::string ActionReadHistorical::getUrl()
{
	std::string url;
	if ( m_startDate.length() )
	{
		url = "devices/" + m_equipment.getDeviceId() + "/messages?limit=" + m_equipment.getLimit()+"&since=" + m_startDate;
	}
	else
	{
		url = "devices/" + m_equipment.getDeviceId() + "/messages?limit=" + m_equipment.getLimit();
	}

	return url;
}
std::string ActionReadHistorical::getUTC(time_t ulTime)
{
	struct tm *timeinfo = gmtime(&ulTime);
	std::ostringstream ss;
	ss << std::setw(4) << std::setfill( '0' ) << (timeinfo->tm_year+1900) << "-"
	   << std::setw(2) << std::setfill( '0' ) << (timeinfo->tm_mon+1)	  << "-"
	   << std::setw(2) << std::setfill( '0' ) << timeinfo->tm_mday		  << "T"
	   << std::setw(2) << std::setfill( '0' ) << timeinfo->tm_hour		  << ":" 
	   << std::setw(2) << std::setfill( '0' ) << timeinfo->tm_min		  << ":"
	   << std::setw(2) << std::setfill( '0' ) << timeinfo->tm_sec		  << "Z";

	return ss.str();
}
} }
