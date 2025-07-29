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
   #pragma warning( disable : 4275 4786 4503 4251)
#endif

#include "stdafx.h"
#include "ActionNackFile.h"
#include "Equipment.h"
#include "Interface.h"

namespace DevIO { namespace GeneriqueIE {
// class ActionUnsollDownlink
ActionNackFile::ActionNackFile(Equipment & equipment)
	: Action( equipment )
{
}
std::string ActionNackFile::traceName() const
{
	return "Nack  File ";
}
void ActionNackFile::clean()
{
	Action::clean();
}

Action::Result ActionNackFile::start()
{
	Interface::ideviceService it = Interface::global().m_deviceServiceMap.find( m_equipment.id.equipmentAddress);
	if(it != Interface::global().m_deviceServiceMap.end())
	{
		std::string url = it->second.url;
		std::string httpMethod = it->second.httpMethod;
		std::string contentType = it->second.contentType;
		std::string bodytemplate = it->second.bodytemplate;
	
		if(httpMethod =="POST")
		{
			replace(bodytemplate, "{sensor}", "101");
			replace(bodytemplate, "{value}", "2");
			return startSubAction( new ActionHttpPost(m_equipment,url,bodytemplate,contentType), this, &ActionNackFile::subActionHttpGetPostCompleted);
		}
		else if(httpMethod =="GET")
		{
			replace(url, "{sensor}", "101");
			replace(url, "{value}", "2");
			return startSubAction(new ActionHttpGet(m_equipment, url,contentType), this, &ActionNackFile::subActionHttpGetPostCompleted);
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nActionNackFile Equipment(%s)/Ctx[%d]: Bad httpMethod %s") % m_equipment.id %httpMethod;
		}
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nActionNackFile Equipment(%s): callback not found ") % m_equipment.id ;
	}
	m_equipment.unsollicitedDisconnect();

	return Completed;
}

Action::Result ActionNackFile::subActionHttpGetPostCompleted(Result subActionResult, ActionHttp & subAction)
{
	m_equipment.unsollicitedDisconnect();

	return Completed;
}
void ActionNackFile::replace(std::string& str, const std::string& from, const std::string& to) 
{
	if(from.empty())
		return;
	size_t pos = 0;
	if((pos = str.find(from, pos)) != std::string::npos) 
		str.replace(pos, from.length(), to);
} 
} }