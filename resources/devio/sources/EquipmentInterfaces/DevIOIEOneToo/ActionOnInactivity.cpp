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
   #pragma warning( disable : 4275 4786 4503 4251 )
#endif

#include "ActionOnInactivity.h"
#include "ActionReadStatus.h"
#include "ActionReadWrenchInfo.h"
#include "Equipment.h"
#include "EventChannel.h"

#include <DevIOKit.h>
#include <DevIOKitTrace.h>
#include <DevIOKitValue.h>

#include <boost/regex.hpp>

namespace DevIO { namespace OneTooIE {


// class ActionOnInactivity

ActionOnInactivity::ActionOnInactivity(Equipment & equipment)
	: ActionData( equipment )
	, m_retryCount(0)
{
}

std::string ActionOnInactivity::traceName() const
{
	return "on inactivity";
}

Action::Result ActionOnInactivity::start()
{
	if (ActionData::fieldList.find(m_equipment.version()) == fieldList.end())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): unknown protocol version (%s)") % m_equipment.id.equipmentAddress % m_equipment.version();
		return Failed;
	}

	if (m_equipment.version() >= 2)
		return startSubAction( new ActionReadWrenchInfo(m_equipment, wiNumeroDeSerie), this, &ActionOnInactivity::subActionDataCompleted);
	else
		return startSubAction( new ActionReadStatus(m_equipment), this, &ActionOnInactivity::subActionDataCompleted);
}

Action::Result ActionOnInactivity::subActionDataCompleted(Result subActionResult, ActionData & subAction)
{
	if (subActionResult == Failed && m_retryCount++ < m_equipment.getRetryMax())
		return m_equipment.version() >= 2 ?
			startSubAction( new ActionReadWrenchInfo(m_equipment, wiNumeroDeSerie), this, &ActionOnInactivity::subActionDataCompleted) :
			startSubAction( new ActionReadStatus(m_equipment), this, &ActionOnInactivity::subActionDataCompleted);

	if (subActionResult != Completed)
		m_equipment.unsollicitedDisconnect();

	addDuration(subAction.getDuration());
	m_equipment.setDuration(m_occurences == 0 ? DevIODuration() : m_duration / m_occurences);
	return subActionResult;
}

} }
