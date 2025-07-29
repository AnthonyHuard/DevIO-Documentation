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
#include "ActionReadOneData.h"
#include "ActionReadOneBloc.h"
#include "Equipment.h"
#include "EventChannel.h"

#include <DevIOKit.h>
#include <DevIOKitTrace.h>
#include <DevIOKitValue.h>

#include <boost/regex.hpp>

namespace DevIO { namespace DynaSAMIE {


// class ActionOnInactivity

ActionOnInactivity::ActionOnInactivity(Equipment & equipment)
	: ActionData( equipment )
{
	memset(&m_taskFlagsObject, 0, sizeof m_taskFlagsObject);
	m_taskFlagsObject.usType = DEVIO_DATA_USHORT;
	strcpy((PSZ) m_taskFlagsObject.aucAddress, "#35");
}

std::string ActionOnInactivity::traceName() const
{
	return "on inactivity";
}

Action::Result ActionOnInactivity::start()
{
	return startSubAction( new ActionReadOneData(m_equipment, m_taskFlagsObject, true), this, &ActionOnInactivity::subActionReadOneDataCompleted);
}

Action::Result ActionOnInactivity::subActionReadOneDataCompleted(Result subActionResult, ActionReadOneData & subAction)
{
	if (subActionResult == Completed)
		m_equipment.needZero((m_taskFlagsObject.sValue.us & 1) == 1);

	m_equipment.sendUnsollicitedData((PSZ) m_taskFlagsObject.aucAddress, m_taskFlagsObject.usType, m_taskFlagsObject.sValue);

	return subActionResult;
}

} }
