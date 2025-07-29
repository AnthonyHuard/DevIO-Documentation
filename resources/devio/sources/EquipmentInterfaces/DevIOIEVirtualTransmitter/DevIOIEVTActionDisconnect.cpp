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
#include "DevIOIEVTActionDisconnect.h"
#include "DevIOIEVTEquipments.h"

#include "DevIOIEVT.h"

namespace DevIO { namespace IEVT {
//-----------------------------------------------------------------------------
// DevIOIEVTActionDisconnect class
//-----------------------------------------------------------------------------
DevIOIEVTActionDisconnect::DevIOIEVTActionDisconnect(
	DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest,
	USHORT usEquipmentIndex
	)
	: m_connectRequest( connectRequest )
	, m_usEquipmentIndex( usEquipmentIndex )
	, m_active( FALSE )
{
}

DevIOIEVTActionDisconnect::~DevIOIEVTActionDisconnect()
{
}

BOOL DevIOIEVTActionDisconnect::active()
{
	return m_active;
}

VOID DevIOIEVTActionDisconnect::start( DevIOIEVTEquipment & equipment )
{
	// Verify that disconnect conditions are fullfilled
	if( !equipment.connected() )
	{
		DevIOScreenMsg( DEVIO_SCR_RED, "\n Equipment already disconnected" );
		if( m_connectRequest.valid() )
			m_connectRequest->sEquipment[m_usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		m_active = FALSE;
		return;
	}

	//@@@@@@@@@@@@@@@@@@@@@@@@
	if( m_connectRequest.valid() && m_connectRequest->sIoCtrl.usFunction == DEVIO_DCNX_UNSOLLICITED )
	{
		equipment.connected( FALSE );
		m_active = FALSE;
//		return;
	}
	//@@@@@@@@@@@@@@@@@@@@@@@@

	// Tell the equipment is disconnected
	if( m_connectRequest.valid() )	
		m_connectRequest->sEquipment[m_usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;

	// si fichier busy

	if( DevIOIEVTInterface::global().vtType() == VTTYPE_TAIGA
		|| DevIOIEVTInterface::global().vtType() == VTTYPE_VTXML
		|| DevIOIEVTInterface::global().vtType() == VTTYPE_EWON
		|| DevIOIEVTInterface::global().vtType() == VTTYPE_LERNE  )
	{
		if( !equipment.fileName().empty() )
		{
			std::string renameFile;

			switch( DevIOIEVTInterface::global().vtType() )
			{
			case VTTYPE_EWON:
				{
					if( DeleteFile( equipment.fileName().c_str()))
						DevIOScreenMsg( DEVIO_SCR_BLACK, "\nDelete file : %s", equipment.fileName().c_str() );
					else
					{
						DWORD dwError = GetLastError();
						DevIOScreenMsg( DEVIO_SCR_RED, "\nError delete file %lu: %s", dwError, equipment.fileName().c_str() );
					}
				}
				break;
			case VTTYPE_TAIGA:
				break;

			default:
				renameFile = equipment.fileName();
				renameFile.erase( renameFile.length() - strlen( EXT_BUSY ));
				renameFile += EXT_END;

				if( rename( equipment.fileName().c_str(), renameFile.c_str() ))
					DevIOScreenMsg( DEVIO_SCR_RED, "\nError rename file 7: %s -> %s", equipment.fileName().c_str(), renameFile.c_str() );
				else
					DevIOScreenMsg( DEVIO_SCR_BLACK, "\nRename file 7: %s -> %s", equipment.fileName().c_str(), renameFile.c_str() );

				break;
			}
		}
	}

	if( equipment.timerIncomingCallAlloc() )
	{
		USHORT usErr = DevIOTimerDesalloc( equipment.timerIncomingCallHandle() );
		DevIOScreenMsg( DEVIO_SCR_BLACK, "\nUnAlloc timer %u for file: %s", usErr, equipment.fileName().c_str() );
	}

	equipment.connected( FALSE );
	m_active = FALSE;
}

VOID DevIOIEVTActionDisconnect::processEvent( DevIOIEVTEquipment & equipment )
{   
	// Rien, pas d'action vers l'équipement
}
}}