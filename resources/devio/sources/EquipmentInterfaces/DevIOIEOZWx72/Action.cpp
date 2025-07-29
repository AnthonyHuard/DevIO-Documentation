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
   #pragma warning( disable : 4275 4786 4503 4251)
#endif

#include "stdafx.h"
#include "Action.h"
#include "Equipment.h"

namespace DevIO { namespace OZWx72IE {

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

void Action::startTimeAndDate(std::stringstream& start,time_t ulTime)
{
	struct tm *timeinfo = localtime(&ulTime);
	char start_date[100];
	strftime(start_date, sizeof(start_date), "&Start_Value_DD=%d&Start_Value_MM=%m&Start_Value_YY=%y&Start_Value_hh=%H", timeinfo);
	start << start_date;
}

void Action::endTimeAndDate(std::stringstream& end,time_t ulTime)
{
	struct tm *timeinfo = localtime(&ulTime);
	char end_date[100];
	strftime(end_date, sizeof(end_date), "&End_Value_DD=%d&End_Value_MM=%m&End_Value_YY=%y&End_Value_hh=%H", timeinfo);
	end << end_date;
}
void Action::csvLine(std::string& line, std::string& param)
{
	size_t pos = line.find(";");
	param = line.substr(0,pos);
	if(pos != std::string::npos)
		line.erase(0,pos+1);
	else
		line.erase(0,pos);
}
}}