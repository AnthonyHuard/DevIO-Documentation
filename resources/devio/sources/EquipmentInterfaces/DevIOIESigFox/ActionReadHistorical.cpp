//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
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

namespace DevIO { namespace SigFoxIE {

ActionReadHistorical::ActionReadHistorical(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest)
	: Action( equipment )
	, m_historicalRequest( historicalRequest )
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

	std::string blocAddress;
	std::string fullAddress;

	if(!tokenizeItemAddress((PSZ)m_historicalRequest->sObject[0].aucAddress, blocAddress, fullAddress) ) 
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad Data Address") % m_equipment.id;
		setState( DEVIO_BAD_PARAMETERS );
		return Failed;
	}
	// Type de décodeur de l'adresse bloc de la donnée
	// Exemple : blocAddress = 1DB811_ACW-v2-DI2 ===> m_typeDecoder= ACW-v2-DI2
	size_t found = blocAddress.find(ADD_RESS_SEPARATOR);

	if( found == std::string::npos )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad Bloc Address") % m_equipment.id;
		setState( DEVIO_BAD_PARAMETERS );
		return Failed;
	}

	m_typeDecoder = blocAddress.substr(found+1);

	// DeviceId de l'adresse du bloc d'historique
	// Exemple : Address = 1DB811_H ===> deviceId = 1DB811
	std::string Address((PSZ)m_historicalRequest->sHistorical.aucDirFileEquipment);
	found = Address.find(ADD_RESS_SEPARATOR);

	if( found == std::string::npos )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): DeviceId not Found in History Address!! ") % m_equipment.id;
		setState( DEVIO_BAD_PARAMETERS );
		return Failed;
	}

	if(m_equipment.m_DownlinkToDo.size())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s): give priority to DOWNLINK Blocs") % m_equipment.id;
		setState( DEVIO_NO_BD_REFRESH );
	}

	if( boost::iequals(Address.substr(found+1), ADD_HISTO) )
	{
		m_deviceId = Address.substr(0,found);
		std::string date(m_historicalRequest->sHistorical.achIEContext); // date (TimeStamp) de l'échantillion le plus récent dans le context
		std::string::size_type pos;
		if ((pos = date.find(';')) != std::string::npos)
			date.erase(pos);

		if ( Interface::global().defaultMaxDay() != 0 )
		{
			if ( date.length() )
			{
				return startSubAction(new ActionHttpGet(m_equipment, "devices/" + m_deviceId + "/messages" + "?limit=100&since=" + date), this, &ActionReadHistorical::subActionHttpGetCompleted);
			}
			else
			{
				time_t ulTime = time(NULL);
				ulTime -= Interface::global().defaultMaxDay() * 24 * 3600;

				std::ostringstream ss;
				ss.imbue(std::locale::classic());
				ss << ulTime;

				return startSubAction(new ActionHttpGet(m_equipment, "devices/" + m_deviceId + "/messages" + "?limit=100&since=" + ss.str()), this, &ActionReadHistorical::subActionHttpGetCompleted);
			}
		}
		else
		{
			if ( date.length() )
			{
				return startSubAction(new ActionHttpGet(m_equipment, "devices/" + m_deviceId + "/messages" + "?limit=100&since=" + date), this, &ActionReadHistorical::subActionHttpGetCompleted);
			}
			else
			{
				return startSubAction(new ActionHttpGet(m_equipment, "devices/" + m_deviceId + "/messages"), this, &ActionReadHistorical::subActionHttpGetCompleted);
			}
		}
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad Suffix in History Address!! ") % m_equipment.id;
	setState( DEVIO_BAD_PARAMETERS );
	return Failed;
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
		setState( DEVIO_NO_OK );
		return Failed;
	}

	std::string nextPage = getNextPage(obj); //Lien historique suivant

	if( nextPage.length() ) // il y a encore des historiques à lire on relance l'action de lecture GET
	{
		return startSubAction( new ActionHttpGet(m_equipment, nextPage), this, &ActionReadHistorical::subActionHttpGetCompleted);
	}
	// Decoder les historiques et les envoyer
	if( decodeData() )
	{
		setState( DEVIO_OK );
		return Completed;
	}

	setState( DEVIO_NO_OK );
	return Failed;
}

// Sauvegarder le json récupéré
bool ActionReadHistorical::AddData(json_spirit::mObject& obj)
{
	json_spirit::mObject::iterator it = obj.find("data");

	if (it != obj.end())
	{
		if( it->second.type() != json_spirit::array_type )
			return false;

		m_dataArray.insert(m_dataArray.end(), it->second.get_array().begin(), it->second.get_array().end());
		return true;
	}

	return false;
}

// Charger le lien suivant
std::string ActionReadHistorical::getNextPage(const json_spirit::mObject& obj)
{
	json_spirit::mObject::const_iterator it = obj.find("paging");

	if( it != obj.end() )
	{
		if( it->second.type() != json_spirit::obj_type )
			return "";

		json_spirit::mObject::const_iterator it2 = it->second.get_obj().find("next");

		if( it2 != it->second.get_obj().end() )
		{
			if( it2->second.type() != json_spirit::str_type )
				return "";

			std::string url = it2->second.get_str();
			std::string baseUrl = Interface::global().baseUrl();
			size_t found = url.find(baseUrl);

			if( found == std::string::npos )
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Base Url dont Match") % m_equipment.id;
				return "";
			}
					
			return url.substr(found + baseUrl.length());
		}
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
	std::unique_ptr<DevIO::IoT::IDecoder> pDecoder( Interface::global().decoderFactory.createDecoder(&Interface::global(),m_typeDecoder, m_historicalRequest, Interface::global().serverName(), lastRecordTimeStamp, m_equipment.kamstrupKey()) );

	if( pDecoder.get() == nullptr )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Decoder Not Found !!") % m_equipment.id;
		return false;
	}

	if( m_dataArray.size() ) // Si il y a des histroriques à décoder et lire 
		pDecoder->DecodeMessage(m_dataArray);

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
	// Exemple: [1DB811_ACW-v2-DI2][1DB81_VALUE] ===>  blocAddress = 1DB811_ACW-v2-DI2; fullAddress = 1DB81_VALUE;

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
