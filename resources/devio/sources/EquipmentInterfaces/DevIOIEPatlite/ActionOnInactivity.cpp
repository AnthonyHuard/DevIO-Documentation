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
#include "Equipment.h"
#include "EventChannel.h"

#include <DevIOKit.h>
#include <DevIOKitTrace.h>
#include <DevIOKitValue.h>

#include <boost/regex.hpp>

namespace DevIO { namespace PatliteIE {


// class ActionOnInactivity

ActionOnInactivity::ActionOnInactivity(Equipment & equipment)
	: Action( equipment )
	, m_retryCount(0)
{
}

std::string ActionOnInactivity::traceName() const
{
	return "on inactivity";
}

Action::Result ActionOnInactivity::start()
{
	return Completed;
}

Action::Result ActionOnInactivity::subActionReadStatusCompleted(Result subActionResult, ActionReadStatus & subAction)
{
	return subActionResult;
}

} }
