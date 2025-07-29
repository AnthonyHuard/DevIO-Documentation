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
#include "ActionMiscApi.h"
#include "Interface.h"
#include "DefineSigfoxV2.h"
#include "EventCallBack.h"

namespace DevIO { namespace SigFoxIE {

ActionMiscApi::ActionMiscApi(Equipment & equipment)
	: Action( equipment )
	, m_lastReceived(0)
{
}

std::string ActionMiscApi::traceName() const
{
	return "reading Messages not sent this month (callbacks failed)";
}

void ActionMiscApi::clean()
{
	Action::clean();
}

Action::Result ActionMiscApi::start()
{
	
	m_equipment.setConnected(true);
	if(Interface::global().getMiscApisCtx() != "")
	{
		std::stringstream ss;
		ss << Interface::global().getMiscApisCtx();
		ss >> m_lastReceived;
		return startSubAction(new ActionHttpGet(m_equipment, "groups/"+ Interface::global().group() + "/callbacks-not-delivered?limit=50&since=" + Interface::global().getMiscApisCtx() ) , this, &ActionMiscApi::subActionHttpGetCompleted);
	}
	else if(Interface::global().defaultMaxDay() != 0)
	{
		time_t ulTime = time(NULL);
		ulTime -= Interface::global().defaultMaxDay() * 24 * 3600;

		std::ostringstream ss;
		ss.imbue(std::locale::classic());
		ss << ulTime;
		return startSubAction(new ActionHttpGet(m_equipment, "groups/"+ Interface::global().group() +"/callbacks-not-delivered?limit=50&since=" + ss.str() + "000" ) , this, &ActionMiscApi::subActionHttpGetCompleted);
	}
	else
		return startSubAction(new ActionHttpGet(m_equipment, "groups/" + Interface::global().group() +"/callbacks-not-delivered?limit=50"), this, &ActionMiscApi::subActionHttpGetCompleted);
			
}

Action::Result ActionMiscApi::subActionHttpGetCompleted(Result subActionResult, ActionHttp & subAction)
{
	if (subActionResult == Failed || httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK || subAction.responseValue().type() != json_spirit::obj_type)
	{
		return Failed;
	}

	json_spirit::mObject obj = subAction.responseValue().get_obj();


	if( !AddData(obj) ) // Si on trouve pas le champs "Data" dans le JSON on sort !!
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Cant Read Misc Callbacks") % m_equipment.id;
		return Failed;
	}

	std::string nextPage = getNextPage(obj); //Lien  suivant

	if( nextPage.length() ) // il y a encore des historiques à lire on relance l'action de lecture GET
	{
		return startSubAction( new ActionHttpGet(m_equipment, nextPage), this, &ActionMiscApi::subActionHttpGetCompleted);
	}
	// Decoder les Misc Callbacks
	if( decodeData() )
	{
		m_equipment.setConnected(false);		
		return Completed;
	}
	m_equipment.setConnected(false);
	return Failed;
}

// Sauvegarder le json récupéré
bool ActionMiscApi::AddData(const json_spirit::mObject& obj)
{
	json_spirit::mObject::const_iterator it = obj.find("data");

	if (it != obj.end())
	{
		if( it->second.type() != json_spirit::array_type )
			return false;

		m_dataArray.insert(m_dataArray.end(), it->second.get_array().begin(), it->second.get_array().end());
		return true;
	}

	return false;
}

bool ActionMiscApi::decodeData()
{
	if( m_dataArray.size())
	{
		if( m_dataArray[0].type() != json_spirit::obj_type )
			return false;

		json_spirit::mObject obj = m_dataArray[0].get_obj();
		json_spirit::mObject::iterator it = obj.find("time");
		if (it != obj.end())
		{
			unsigned long long Timestamp = static_cast<unsigned long long>(it->second.get_int64());
			std::ostringstream ss;
			ss << Timestamp;
			Interface::global().setMiscApisCtx(ss.str());
		}
		for( unsigned short i = m_dataArray.size(); i-- > 0; )
		{
			json_spirit::mObject obj = m_dataArray[i].get_obj();
			json_spirit::mObject::iterator itTime = obj.find("time");
			if (itTime != obj.end())
			{
				unsigned long long Timestamp = static_cast<unsigned long long>(itTime->second.get_int64());
				if(Timestamp > m_lastReceived)
				{
					try
					{
						json_spirit::mObject callback = obj["callback"].get_obj();
						if((callback["contentType"].get_str() == "application/json")&&
						   (callback["method"].get_str() == "POST")	)
						{
							bool bfind= false;
							boost::smatch result;
							if(boost::regex_match(callback["url"].get_str(), result, boost::regex(".+\\/BIDIR") ))
								bfind = true;
							if(boost::regex_match(callback["url"].get_str(), result, boost::regex(".+\\/UPLINK") ))
								bfind = true;
							if(boost::regex_match(callback["url"].get_str(), result, boost::regex(".+\\/ACKNOWLEDGE") ))
								bfind = true;
							std::string Model="";
							try{
								Model = callback["headers"].get_obj()["Model"].get_str();
							}
							catch(const std::exception&)
							{

							}

							if(bfind)
							{
								std::string body = json_spirit::write_string( (const json_spirit::mValue &) callback["body"].get_obj() );//, json_spirit::pretty_print );
								Interface::global().eventManager.pushEvent( new EventCallBack(0, body, Model, true ) );
							}
						}

					}
					catch(const std::exception&)
					{
						DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error ActionMiscApi::decodeData number:%d" )% i ;
					}
				}
			}
		}
	}

	return true;
}


} }