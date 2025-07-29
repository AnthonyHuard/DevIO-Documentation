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
   #pragma warning( disable : 4786 4275 4251 )
#endif

#include "DevIOIEModbusActionUnsolicitedDisconnect.h"
#include "DevIOIEModbusEquipments.h"
#include "DevIOIEModbusInterface.h"

//-----------------------------------------------------------------------------
// class DevIOIEModbusActionUnsolicitedDisconnect
//-----------------------------------------------------------------------------
DevIOIEModbusActionUnsolicitedDisconnect::DevIOIEModbusActionUnsolicitedDisconnect()
{
}

BOOL DevIOIEModbusActionUnsolicitedDisconnect::active()
{
	return false;
}

VOID DevIOIEModbusActionUnsolicitedDisconnect::start(DevIOIEModbusEquipment & equipment)
{
	// Verifier que les conditions de déconnexion sont remplies
	if ( !equipment.connected() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment not connected");
		return;
	}

	equipment.wantToDisconnect(TRUE);

	DevIOReqUnsollicitedCall(	(PSZ)DevIOIEModbusInterface::global().serverName().c_str(),
								DEVIO_RID_REQUEST_DISCONNECTION, 
								(PSZ)equipment.channelInterface().c_str(),
								(PSZ)equipment.channelAddress().c_str(),
								(PSZ)equipment.equipmentAddress().c_str(),
								/*(PSZ)equipment.equipmentCallAddress().c_str()*/ "");
}

VOID DevIOIEModbusActionUnsolicitedDisconnect::processEvent(DevIOIEModbusEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent)
{
	// Rien, pas d'action vers l'équipement
}
