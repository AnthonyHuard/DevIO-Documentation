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

namespace DevIO { namespace LoRaWANIE {

ActionReadHistorical::ActionReadHistorical(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest)
	: Action( equipment )
	, m_historicalRequest( historicalRequest )
	, m_deviceEui("")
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

	std::string blocAddress;
	std::string fullAddress;
	if(!tokenizeItemAddress((PSZ)m_historicalRequest->sObject[0].aucAddress, blocAddress, fullAddress) ) 
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad data address") % m_equipment.id;
		setState( DEVIO_BAD_PARAMETERS );
		return Failed;
	}

	if(!m_equipment.oneDevice())
	{
		// devEUI de l'adresse du bloc d'historique
		// Exemple : Address = devEUI_H ===> deviceEUI = devEUI
		std::string address((PSZ)m_historicalRequest->sHistorical.aucDirFileEquipment);
		size_t found = address.find(ADD_RESS_SEPARATOR);
		if(found == std::string::npos)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): DevEUI not found in history address") % m_equipment.id;
			setState( DEVIO_BAD_PARAMETERS );
			return Failed;
		}

		if(!boost::iequals(address.substr(found+1), ADD_HISTO))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad suffix in history address(%s)!! ") 
				% m_equipment.id
				% address;
			setState( DEVIO_BAD_PARAMETERS );
			return Failed;
		}
		m_deviceEui = address.substr(0,found);
	}
	else
	{
		// devEUI de l'adresse de l'equipement
		// Exemple : Address = devEUI
		m_deviceEui = (PSZ)m_historicalRequest->aucEquipmentAddress;
	}

	return readHistorical();
}
Action::Result ActionReadHistorical::readHistorical()
{
	// Sauvegarder les messages JSON
	saveAllData();

	if(m_jsonArray.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): No data to read") % m_equipment.id;
		setState( DEVIO_OK );
		return Completed;
	}

	if(!decodeData())
	{
		setState( DEVIO_NO_OK );
		return Failed;
	}
	if(!ackData())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): failed to send ack") % m_equipment.id;
		setState( DEVIO_NO_OK );
		return Failed;
	}

	setState( DEVIO_OK );
	return Completed;
}
bool ActionReadHistorical::ackData()
{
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
			return false;
	}

	return true;
}
bool ActionReadHistorical::saveAllData()
{
	std::vector<Equipment::s_msgInfo> msgs;
	m_equipment.getMsgInfo(m_deviceEui, msgs);

	do{
		std::vector<Equipment::s_msgInfo>::iterator rit = msgs.begin();
		for (; rit!= msgs.end(); ++rit)
		{
			m_jsonArray.push_back(rit->obj);
			m_msgsack.push_back(*rit);
			m_equipment.eraseMsgInfo(rit->obj);
		}

		msgs.clear();
		m_equipment.getMsgInfo(m_deviceEui, msgs);

	}while(!msgs.empty());

	return true;
}
bool ActionReadHistorical::decodeData()
{
	std::vector<std::string> vContextFied;
	time_t lastRecordTimeStamp = 0;
	DevIO::IoT::DecodeTools::getContextInfos(m_historicalRequest, vContextFied); // context sous forme : timestamp;INIT_FLAG;DATA_FLAG;EVENT_FLAG;CONFIG_FLAG

	if (vContextFied.size() == 0 && Interface::global().defaultMaxDay())
	{
		time_t now; time(&now);
		lastRecordTimeStamp = now - 3600 * 24 * Interface::global().defaultMaxDay();
	}

	std::string decoderType;
	std::string blocParameters= (PCSTR)m_historicalRequest->aucParameters;
	Interface::global().parameters[Interface::ParamIeEqType].in((PCSTR)blocParameters.c_str()).getValue(decoderType);
	if(decoderType.empty()) decoderType = m_equipment.getEquipmentType();

	// Récupérer les paramètres depuis la base de données SQLite
	std::string parameters = "";
	Interface::global().dataBase()->ExecuteQueryParameters(m_deviceEui, parameters);

	std::unique_ptr<DevIO::IoT::IDecoder> pDecoder( Interface::global().decoderFactory.createDecoder(&Interface::global(), decoderType, m_historicalRequest, Interface::global().serverName(),lastRecordTimeStamp, parameters) );
	if( pDecoder.get() == nullptr )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Decoder <%s> not found !!") % m_equipment.id % m_equipment.getEquipmentType();
		return false;
	}

	if( m_jsonArray.size() ) // Si il y a des histroriques à décoder et lire 
		pDecoder->DecodeMessage(m_jsonArray);

	return true;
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
