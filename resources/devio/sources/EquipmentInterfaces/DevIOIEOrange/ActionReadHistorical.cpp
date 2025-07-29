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
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "Equipment.h"
#include "ActionReadHistorical.h"
#include "Interface.h"
#include "ATIM.h"

namespace DevIO { namespace OrangeIE {

ActionReadHistorical::ActionReadHistorical(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest)
	: Action( equipment )
	, m_historicalRequest( historicalRequest )
	, m_devEUI("")
	, m_streamId("")
	, m_updateStreamId(false)
{
	m_ssMaxD.clear();
	m_timeRange.clear();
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

	std::string blocAddress;
	std::string fullAddress;
	if(!tokenizeItemAddress((PSZ)m_historicalRequest->sObject[0].aucAddress, blocAddress, fullAddress) ) 
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad data address") % m_equipment.id;
		setState( DEVIO_BAD_PARAMETERS );
		return Failed;
	}

	if(!Interface::global().oneDevice())
	{
		// devEUI de l'adresse du bloc d'historique
		// Exemple : Address = devEUI_H ===> deviceEUI = devEUI
		std::string address((PSZ)m_historicalRequest->sHistorical.aucDirFileEquipment);
		size_t found = address.find(ADD_RESS_SEPARATOR);
		if( found == std::string::npos )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): DevEUI not found in history address") % m_equipment.id;
			setState( DEVIO_BAD_PARAMETERS );
			return Failed;
		}

		if( !boost::iequals(address.substr(found+1), ADD_HISTO) )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad suffix in history address!! ") % m_equipment.id;
			setState( DEVIO_BAD_PARAMETERS );
			return Failed;
		}

		 m_devEUI = address.substr(0,found);
	}
	else
	{
		// devEUI de l'adresse de l'equipement
		// Exemple : Address = devEUI
		m_devEUI = (PSZ)m_historicalRequest->aucEquipmentAddress;
	}
	m_equipment.setdevEui(m_devEUI);
	
	if(m_equipment.unsollicitedCnx())
		return readHistoricalUnsolicitedCnx(); // Lecture d'historique suite à une connexion non sollicitée.
	else
		return readHistoricalSolicitedCnx(); // Lecture d'historique suite à une connexion sollicitée

	setState( DEVIO_NO_OK );
	return Failed;
}

Action::Result ActionReadHistorical::resquestData()
{
	if ( Interface::global().defaultMaxDay() != 0 )
	{
		if ( m_timeRange.str().length() )
			return startSubAction(new ActionHttpGet(m_equipment, "v0/data/streams/"+ m_streamId + "?limit=100&timeRange=" + m_timeRange.str()), this, &ActionReadHistorical::subActionHttpGetCompleted);
		else
		{
			time_t ulTime = time(NULL);
			ulTime -= Interface::global().defaultMaxDay() * 24 * 3600;
			getTimeRange(m_ssMaxD, ulTime);
			return startSubAction(new ActionHttpGet(m_equipment, "v0/data/streams/"+ m_streamId + "?limit=100&timeRange=" + m_ssMaxD.str()), this, &ActionReadHistorical::subActionHttpGetCompleted);
		}
	}
	else
	{
		if ( m_timeRange.str().length() )
			return startSubAction(new ActionHttpGet(m_equipment, "v0/data/streams/"+ m_streamId + "?limit=100&timeRange=" + m_timeRange.str()), this, &ActionReadHistorical::subActionHttpGetCompleted);
		else
			return startSubAction(new ActionHttpGet(m_equipment, "v0/data/streams/"+ m_streamId), this, &ActionReadHistorical::subActionHttpGetCompleted);
	}

	setState( DEVIO_NO_OK );
	return Failed;
}

Action::Result ActionReadHistorical::resquestData(const std::string& timeRange)
{
	if ( Interface::global().defaultMaxDay() != 0 )
	{
		if ( m_timeRange.str().length() )
			return startSubAction(new ActionHttpGet(m_equipment, "v0/data/streams/"+ m_streamId + "?limit=100&timeRange=" + m_timeRange.str() + timeRange), this, &ActionReadHistorical::subActionHttpGetCompleted);
		else
			return startSubAction(new ActionHttpGet(m_equipment, "v0/data/streams/"+ m_streamId + "?limit=100&timeRange=" + m_ssMaxD.str() + timeRange), this, &ActionReadHistorical::subActionHttpGetCompleted);
	}
	else
	{
		if ( m_timeRange.str().length() )
			return startSubAction(new ActionHttpGet(m_equipment, "v0/data/streams/"+ m_streamId + "?limit=100&timeRange=" + m_timeRange.str() + timeRange), this, &ActionReadHistorical::subActionHttpGetCompleted);
		else
			return startSubAction(new ActionHttpGet(m_equipment, "v0/data/streams/"+ m_streamId + "?limit=100&timeRange=," + timeRange), this, &ActionReadHistorical::subActionHttpGetCompleted);
	}

	setState( DEVIO_NO_OK );
	return Failed;
}

Action::Result ActionReadHistorical::updateIdentifierFormat()
{
	m_streamId = "urn:lo:nsid:lora:" + m_devEUI;
	m_updateStreamId = true;

	//body : { "defaultDataStreamId" : "urn:lo:nsid:lora:{devEui}"}
	json_spirit::mObject body;
	body["defaultDataStreamId"] = m_streamId;
	return startSubAction(new ActionHttpPatch(m_equipment, "v1/deviceMgt/devices/"+ m_streamId, body), this, &ActionReadHistorical::subActionHttpPatchCompleted);
}

Action::Result ActionReadHistorical::readHistoricalSolicitedCnx()
{
	std::string context(m_historicalRequest->sHistorical.achIEContext);
	if(context.length() == 0)
	{
		// récupération du defaultDataStreamId du device en utilisation l’API /api/v1/deviceMgt/devices/urn:lo:nsid:lora:{devEui} 
		return startSubAction(new ActionHttpGet(m_equipment, "v1/deviceMgt/devices/urn:lo:nsid:lora:" + m_devEUI), this, &ActionReadHistorical::subActionHttpGetDefaultDataStreamIdCompleted);
	}

	size_t found = context.find(";");
	if(found == std::string::npos)
	{
		// date (TimeStamp) de l'échantillion le plus récent dans le context
		time_t ulTime = (time_t) strtol(context.c_str(), NULL, 10);
		getTimeRange(m_timeRange, ulTime);
		// récupération du defaultDataStreamId du device en utilisation l’API /api/v1/deviceMgt/devices/urn:lo:nsid:lora:{devEui} 
		return startSubAction(new ActionHttpGet(m_equipment, "v1/deviceMgt/devices/urn:lo:nsid:lora:" + m_devEUI), this, &ActionReadHistorical::subActionHttpGetDefaultDataStreamIdCompleted);
	}
	else
	{
		// date (TimeStamp) de l'échantillion le plus récent dans le context
		std::string date = context.substr(0, found);
		time_t ulTime = (time_t) strtol(date.c_str(), NULL, 10);
		getTimeRange(m_timeRange, ulTime);

		// flag nouveau stream
		std::string streamFlag = context.substr(found +1);
		if(streamFlag.length() != 0 && _stricmp(streamFlag.c_str(), STREAM_FLAG) == 0)
		{
			m_updateStreamId = true;
			m_streamId = "urn:lo:nsid:lora:" + m_devEUI;
		}
		else
			// récupération du defaultDataStreamId du device en utilisation l’API /api/v1/deviceMgt/devices/urn:lo:nsid:lora:{devEui} 
			return startSubAction(new ActionHttpGet(m_equipment, "v1/deviceMgt/devices/urn:lo:nsid:lora:" + m_devEUI), this, &ActionReadHistorical::subActionHttpGetDefaultDataStreamIdCompleted);
	}

	return resquestData();
}

Action::Result ActionReadHistorical::subActionHttpGetDefaultDataStreamIdCompleted(Result subActionResult, ActionHttp & subAction)
{
	if (subActionResult == Failed || subAction.httpStatus() != 200 || subAction.responseValue().type() != json_spirit::obj_type)
	{
		setState(httpStatusToDevioStatus(subAction.httpStatus()));
		return Failed;
	}

	json_spirit::mObject response = subAction.responseValue().get_obj();
	if(response.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s): Device information not found") % m_equipment.id;
		setState( DEVIO_OK );
		m_equipment.restartInactivityTimer();
		return Completed;
	}

	json_spirit::mObject::const_iterator it = response.find("defaultDataStreamId");
	if(it == response.end())
	{
		setState( DEVIO_NO_OK );
		return Failed;
	}

	std::string defaultDataStreamId = it->second.get_str();
	// find préfixe «urn:lo:nsid »
	if(defaultDataStreamId.find("urn:lo:nsid") == std::string::npos)
	{
		m_updateStreamId = false;
		m_streamId = "urn:lora:" + m_devEUI + "!uplink";
	}
	else
	{
		m_updateStreamId = true;
		m_streamId = "urn:lo:nsid:lora:" + m_devEUI;
	}

	return resquestData();
}

Action::Result ActionReadHistorical::subActionHttpGetCompleted(Result subActionResult, ActionHttp & subAction)
{
	if (subActionResult == Failed || subAction.httpStatus() != 200 || subAction.responseValue().type() != json_spirit::array_type)
	{
		setState(httpStatusToDevioStatus(subAction.httpStatus()));
		return Failed;
	}

	json_spirit::mArray arrayResponse = subAction.responseValue().get_array();
	if(arrayResponse.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s): No more data to read") % m_equipment.id;
		// mise à jour du defaultDataStreamId au nouveau format
		if(!m_updateStreamId) return updateIdentifierFormat();

		setState( DEVIO_OK );
		m_equipment.restartInactivityTimer();
		return Completed;
	}

	std::string timeRange;
	for(unsigned int i=0; i< arrayResponse.size(); i++)
	{
		json_spirit::mObject Obj = arrayResponse[i].get_obj();

		// Sauvegarder les json
		m_solicitedJsonArray.push_back(Obj);
		
		json_spirit::mObject::const_iterator it = Obj.find("timestamp");
		if(it != Obj.end())
		{
			//Sauvegarder le timestamp
			timeRange = it->second.get_str();
		}
	}

	// relancer l'action de lecture GET
	if(arrayResponse.size() == 100) return resquestData(timeRange);	

	if(!decodeData(m_solicitedJsonArray))
	{
		setState( DEVIO_NO_OK );
		return Failed;
	}

	if(m_updateStreamId)
	{
		updateContextHistory(std::string((PSZ) m_historicalRequest->sHistorical.achIEContext));
		setState( DEVIO_OK );
		m_equipment.restartInactivityTimer();
		return Completed;
	}

	// mise à jour du defaultDataStreamId au nouveau format
	return updateIdentifierFormat();
}

Action::Result ActionReadHistorical::subActionHttpPatchCompleted(Result subActionResult, ActionHttp & subAction)
{
	if (subActionResult == Failed || subAction.httpStatus() != 200)
	{
		setState(httpStatusToDevioStatus(subAction.httpStatus()));
		return Failed;
	}

	updateContextHistory(std::string((PSZ) m_historicalRequest->sHistorical.achIEContext));
	setState( DEVIO_OK );
	m_equipment.restartInactivityTimer();
	return Completed;
}

void ActionReadHistorical::getTimeRange(std::ostringstream& timeRange, time_t& ulTime)
{
	struct tm *timeinfo = gmtime(&ulTime);
	timeRange << std::setw(4) << std::setfill( '0' ) << (timeinfo->tm_year+1900) << "-"
			  << std::setw(2) << std::setfill( '0' ) << (timeinfo->tm_mon+1)	 << "-"
			  << std::setw(2) << std::setfill( '0' ) << timeinfo->tm_mday		 << "T"
			  << std::setw(2) << std::setfill( '0' ) << timeinfo->tm_hour		 << ":" 
			  << std::setw(2) << std::setfill( '0' ) << timeinfo->tm_min		 << ":"
			  << std::setw(2) << std::setfill( '0' ) << (timeinfo->tm_sec+1)	 << ".000Z,";
}

Action::Result ActionReadHistorical::readHistoricalUnsolicitedCnx()
{
	saveAllData(); // Sauvegarder les json
	
	if(m_unsolicitedJsonArray.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s): No data to read") % m_equipment.id;
		setState( DEVIO_OK );
		m_equipment.restartInactivityTimer();
		return Completed;
	}

	if(!decodeData(m_unsolicitedJsonArray))
	{
		setState( DEVIO_NO_OK );
		return Failed;
	}

	std::vector<Equipment::s_msgInfo>::reverse_iterator rit = m_msgsack.rbegin();
	for (; rit!= m_msgsack.rend(); ++rit)
	{

		std::string AcknowledgeMsg = "Acknowledge " + std::string((PSZ) m_historicalRequest->sHeader.sPassport.sId.aucName);
		std::string ack = std::string(rit->topicName.c_str(), rit->topicName.size() + 1) + std::string(rit->qos.c_str(), rit->qos.size() + 1)  
							+ "ack" + std::string(AcknowledgeMsg.c_str(), AcknowledgeMsg.size() + 1) + rit->msgid;
		// Envoyer des acquittements.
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
					% rit->msgid;
			setState( DEVIO_NO_OK );
			return Failed;
		}
	}

	setState( DEVIO_OK );
	m_equipment.restartInactivityTimer();
	return Completed;
}
bool ActionReadHistorical::saveAllData()
{
	std::vector<Equipment::s_msgInfo> msgs;
	m_equipment.getMsgInfo(m_devEUI,msgs);
	
	do{
		std::vector<Equipment::s_msgInfo>::iterator rit = msgs.begin();
		for (; rit!= msgs.end(); ++rit)
		{
			m_unsolicitedJsonArray.push_back(rit->obj);
			m_msgsack.push_back(*rit);
			m_equipment.eraseMsgInfo(rit->obj);
		}

		msgs.clear();
		m_equipment.getMsgInfo(m_devEUI,msgs);

	}while(!msgs.empty());

	return true;
}
bool ActionReadHistorical::decodeData(json_spirit::mArray jsonArray)
{
	std::string old = std::string((PSZ) m_historicalRequest->sHistorical.achIEContext);
	size_t found = old.find(";");
	if( found != std::string::npos )
	{
		std::string date = old.substr(0, found);
		strcpy(m_historicalRequest->sHistorical.achIEContext, date.c_str());
	}

	std::vector<std::string> vContextFied;
	time_t lastRecordTimeStamp = 0;
	DevIO::IoT::DecodeTools::getContextInfos(m_historicalRequest, vContextFied); // context sous forme : timestamp;STREAM_FLAG
	if (vContextFied.size() == 0 && Interface::global().defaultMaxDay())
	{
		time_t now; time(&now);
		lastRecordTimeStamp = now - 3600 * 24 * Interface::global().defaultMaxDay();
	}

	std::string decoderType;
	std::string blocParameters= (PCSTR)m_historicalRequest->aucParameters;
	Interface::global().parameters[Interface::ParamEqType].in((PCSTR)blocParameters.c_str()).getValue(decoderType);

	// Récupérer les paramètres depuis la base de données SQLite
	std::string parameters = "";
	std::string deviceId = "urn:lo:nsid:lora:" + m_devEUI;
	Interface::global().dataBase()->ExecuteQueryParameters(deviceId, parameters);

	std::unique_ptr<DevIO::IoT::IDecoder> pDecoder( Interface::global().decoderFactory.createDecoder(&Interface::global(), decoderType, m_historicalRequest, Interface::global().serverName(), lastRecordTimeStamp, parameters));
	if( pDecoder.get() == nullptr )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Decoder not found !!") % m_equipment.id;
		return false;
	}

	// Si il y a des histroriques à décoder et lire 
	if( jsonArray.size()) pDecoder->DecodeMessage(jsonArray);
	return true;
}

void ActionReadHistorical::updateContextHistory(const std::string& date)
{
	if(date.length() == 0 || (date.find(";") != std::string::npos)) return;

	std::string contextHistory = date; // date derniere trame
	if(m_updateStreamId)
	{
		contextHistory += ";";
		contextHistory += STREAM_FLAG;
	}
	strcpy(m_historicalRequest->sHistorical.achIEContext, contextHistory.c_str());
}

void ActionReadHistorical::setState(USHORT usState)
{
	m_historicalRequest->usState = usState;
	m_historicalRequest->sTime = DevIOTime::now();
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
