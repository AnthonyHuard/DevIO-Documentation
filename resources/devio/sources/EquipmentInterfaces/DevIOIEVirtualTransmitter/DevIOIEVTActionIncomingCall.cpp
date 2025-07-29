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
   #pragma warning( disable : 4786 4275 4251)
#endif

#include "DevIOIEVTInterface.h"
#include "DevIOIEVTActionIncomingCall.h"
#include "DevIOIEVTEquipments.h"
#include "DevIOIEVTEvents.h"

namespace DevIO { namespace IEVT {
//-----------------------------------------------------------------------------
// class DevIOIEVTActionIncomingCall
//-----------------------------------------------------------------------------
DevIOIEVTActionIncomingCall::DevIOIEVTActionIncomingCall()
	: m_active(TRUE)
	, m_tickCount(0)
{
}

BOOL DevIOIEVTActionIncomingCall::active()
{
	return m_active;
}

VOID DevIOIEVTActionIncomingCall::start( DevIOIEVTEquipment & equipment )
{
	// envoie d'une demande de connexion non sollicitee (champ EquipmentAddress seul rempli !! )
	USHORT usErreur = DevIOReqUnsollicitedCall( (PSZ) DevIOIEVTInterface::global().serverName().c_str(),
												DEVIO_RID_UNSOLLICITED_CONNECTION, 
												(PSZ) equipment.channelInterface().c_str(),
												(PSZ) equipment.channelAddress().c_str(),
												(PSZ) equipment.equipmentAddress().c_str(),
												"" );

	equipment.timerIncomingCall();

	m_active = FALSE;

}

VOID DevIOIEVTActionIncomingCall::processEvent( DevIOIEVTEquipment & equipment )
{	
	// Rien, pas d'action vers l'équipement
}
}}