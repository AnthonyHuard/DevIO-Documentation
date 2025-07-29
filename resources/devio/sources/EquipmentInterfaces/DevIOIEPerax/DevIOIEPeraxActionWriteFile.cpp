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

#include "DevIOIEPeraxInterface.h"
#include "DevIOIEPeraxActionWriteFile.h"
#include <sstream>

//-----------------------------------------------------------------------------
// class DevIOIEPeraxActionWriteFile
//-----------------------------------------------------------------------------
DevIOIEPeraxActionWriteFile::DevIOIEPeraxActionWriteFile(
	DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest
	)
	: DevIOIEPeraxActionReadWriteFile(fileRequest)
{
}

VOID DevIOIEPeraxActionWriteFile::start(DevIOIEPeraxEquipment & equipment)
{
	// Verifier que les conditions d'écriture sont remplies
	if ( !equipment.connected() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment not connected");
		setState( DEVIO_EQUIPMENT_DISCONNECTION );
		return;
	}

	if (m_fileRequest->usTypeIO != DEVIO_OUTPUT &&
		m_fileRequest->usTypeIO != DEVIO_INPUT_OUTPUT)
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad IO Type for output");
		setState( DEVIO_ILLEGAL );
		return;
	}

	if ( (PCSTR) m_fileRequest->aucFileAddress == std::string("PLANNING") )
	{
		//TODO: readPlanningFile(equipment);
	}
	else
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad file address");
		setState( DEVIO_BAD_CONFIG );
	}
}

VOID DevIOIEPeraxActionWriteFile::processEvent(DevIOIEPeraxEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent)
{
	// Indiquer que l'action est terminée
	m_active = FALSE;

	// Erreur dans la couche basse modbus (déja tracée)
	if ( pModbusEvent->sStatus.usEquipment != DEVIO_OK )
	{
		setState( pModbusEvent->sStatus.usEquipment );
		return;
	}

	// Erreur dans l'équipement distant
	if ( pModbusEvent->byModbusFunction & MODBUS_ERROR_ON_FCT )
	{
		traceModbusError(pModbusEvent);
		setState( DEVIO_NO_OK );
		return;
	}
}
