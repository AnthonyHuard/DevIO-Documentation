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
   #pragma warning( disable : 4251 4275 4786 4503 )
#endif

#include "ActionDisconnect.h"
#include "Interface.h"
#include "EventIncomingCall.h"
#include "ActionCommutTrsII.h"
#include "DevIOKitTrace.h"
#include "DevIoKitTime.h"
#include "AdressTrsii.h"
#include "ActionConnect.h"

namespace DevIO { namespace TrsIIIE {


EventIncomingCall::EventIncomingCall(DevIOAutoRequest<DEVIO_SRV_SEND> channelData)
	: data( channelData )
{
}

void EventIncomingCall::process()
{
	std::ostringstream oss;
	oss << EQU_ADR_INCOMING_CALL << "_" << data->ulControlFlag;

	EquipmentId equipmentId((PSZ) data->aucChannelAddress, (PSZ)data.source(), oss.str());

	EquipmentAutoErasePtr equipment = Interface::global().equipments.findOrCreate(equipmentId);
	
	if ( !equipment )
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n IncomingCall not possible" );
		clean();
		return;
	}
	
	switch ( data->sStatus.usChannel )
	{

	case DEVIO_INCOMING_CALL:
		equipment->setEquipmentControlFlag(data->ulControlFlag);
		equipment->setEquipmentCallAddress( (PUCHAR)data->aucEquipmentCallAddress );
		equipment->setEquipmentRetryMaxAndTimeout( Interface::global().defaultMaxRetry(), Interface::global().defaultTimeout() );	
		equipment->startAction( new ActionConnect(*equipment) );
		break;

	default:
		break;
	}

}

} }
