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
   #pragma warning( disable : 4786 4275 4503 )
#endif

#include "stdafx.h"
#include "Action.h"
#include "Equipment.h"
#include "Interface.h"


namespace DevIO { namespace SigFoxIE {


// class Action

Action::Action(Equipment & equipment)
	: m_equipment( equipment )
{
}

Action::~Action()
{
}

Action::Result Action::doStart()
{
	traceStart();
	return start();
}

void Action::cleanRecursively()
{
	if ( m_pendingSubAction.get() )
	{
		m_pendingSubAction->subAction().cleanRecursively();
		m_pendingSubAction.reset();
	}

	clean();

	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s) : Canceling %s")
		% m_equipment.id
		% traceName();
}

void Action::traceStart() const
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s) : Beginning %s")
		% m_equipment.id
		% traceName();
}

void Action::traceEnd(Result result) const
{
	if ( result == Completed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s) : Ending %s with success")
			% m_equipment.id
			% traceName();
	}
	else // result == Failed
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : Ending %s with error")
			% m_equipment.id
			% traceName();
	}
}

Action::Result Action::startSubActionImpl(PendingSubActionBase * pendingSubAction)
{
	PendingSubActionBase::Ptr newSubAction( pendingSubAction );

	if ( m_pendingSubAction.get() )
	{
		// La sous-action ne s'est pas terminée. On la nettoie avant de la remplacer.
		m_pendingSubAction->subAction().cleanRecursively();
	}

	m_pendingSubAction = newSubAction;
	newSubAction.reset();

	// Démarrer la sous-action
	Result result = m_pendingSubAction->subAction().doStart();
	if ( result == StillActive )
	{
		// La sous-action se poursuivra à la réception du prochain évenement
		return StillActive;
	}

	// La sous-action est terminée.
	PendingSubActionBase::Ptr completedSubAction = m_pendingSubAction;
	m_pendingSubAction.reset();
	completedSubAction->subAction().traceEnd( result );
	return completedSubAction->notifyCompletion( result );
}

bool Action::checkEquipmentConnected()
{
	if ( m_equipment.connected() ) return true;

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) disconnected")
		% m_equipment.id;
	return false;
}

USHORT Action::httpStatusToDevioStatus(long httpStatus)
{
	USHORT usError=DEVIO_MAX_ECHANGES;

	if(httpStatus == 200)
		usError=DEVIO_OK;
	else if(httpStatus == 201)
		usError=DEVIO_OK;
	else if(httpStatus == 204)
		usError=DEVIO_OK;
	else if(httpStatus == 400)
		usError=DEVIO_BAD_PARAMETERS;
	else if(httpStatus == 401)
		usError=DEVIO_AUTHENTICATION_FAILURE;
	else if(httpStatus == 403)
		usError=DEVIO_ACCES_DENIED;
	else if(httpStatus >= 300 && httpStatus <= 310) //redirection erreur pour SIGFOX
		usError=DEVIO_NOT_FOUND;
	else if(httpStatus == 404)
		usError=DEVIO_NOT_FOUND;
	else if(httpStatus == 500)
		usError=DEVIO_ILLEGAL;

	return usError;
}

// Charger le lien suivant
std::string Action::getNextPage(const json_spirit::mObject& obj)
{
	json_spirit::mObject::const_iterator it = obj.find("paging");

	if (it != obj.end())
	{
		if (it->second.type() != json_spirit::obj_type)
			return "";

		json_spirit::mObject::const_iterator it2 = it->second.get_obj().find("next");

		if (it2 != it->second.get_obj().end())
		{
			if (it2->second.type() != json_spirit::str_type)
				return "";

			std::string url = it2->second.get_str();
			std::string baseUrl = Interface::global().baseUrl();
			size_t found = url.find(baseUrl);

			if (found == std::string::npos)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): Base Url dont Match") % m_equipment.id;
				found = url.find("/v2/");
				if (found != std::string::npos)
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s): but find /v2/") % m_equipment.id;
					return url.substr(found + 4);
				}
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Not the same Base Url") % m_equipment.id;
				return "";
			}

			return url.substr(found + baseUrl.length());
		}
	}
	return "";
}

} }