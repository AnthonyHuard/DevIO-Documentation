//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 )
#endif

#include "BACnetIE/Action.h"
#include "BACnetIE/Equipment.h"
#include "BACnetIE/EventConfServConfirm.h"
#include "BACnetIE/Logger.h"

namespace DevIO { namespace BACnetIE {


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

	LoggerDevIO(DEVIO_SCR_YELLOW, "\n Equipment(%s) on %s: Canceling %s")
		% m_equipment.id
		% m_equipment.layerStack()->id
		% traceName();
}

void Action::traceStart() const
{
	LoggerDevIO(DEVIO_SCR_YELLOW, "\n Equipment(%s) on %s: Beginning %s")
		% m_equipment.id
		% m_equipment.layerStack()->id
		% traceName();
}

void Action::traceEnd(Result result) const
{
	if ( result == Completed )
	{
		LoggerDevIO(DEVIO_SCR_YELLOW, "\n Equipment(%s) on %s: Ending %s with success")
			% m_equipment.id
			% m_equipment.layerStack()->id
			% traceName();
	}
	else // result == Failed
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Ending %s with error")
			% m_equipment.id
			% m_equipment.layerStack()->id
			% traceName();
	}
}

Action::Result Action::processEvent(const EventConfServConfirmNegativeError & event)
{
	return processEvent( static_cast<const EventConfServConfirmNegative &>(event) );
}

Action::Result Action::processEvent(const EventConfServConfirmNegativeStatus & event)
{
	return processEvent( static_cast<const EventConfServConfirmNegative &>(event) );
}

Action::Result Action::processEvent(const EventRejectIndication & event)
{
	return processEvent( static_cast<const EventConfServConfirmNegative &>(event) );
}

Action::Result Action::processEvent(const EventAbortIndication & event)
{
	return processEvent( static_cast<const EventConfServConfirmNegative &>(event) );
}

bool Action::checkEquipmentConnected()
{
	if ( m_equipment.connected() ) return true;

	LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) disconnected from %s")
		% m_equipment.id
		% m_equipment.layerStack()->id;
	return false;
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


} }
