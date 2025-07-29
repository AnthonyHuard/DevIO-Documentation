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
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "BACnetIE/interface.h"
#include "BACnetIE/EventReadWriteFile.h"
#include "BACnetIE/ActionReadFile.h"
#include "BACnetIE/ActionWriteFile.h"
#include "BACnetIE/Logger.h"
#include "DevIoKitTime.h"

namespace DevIO { namespace BACnetIE {


EventReadWriteFile::EventReadWriteFile(DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest)
	: m_fileRequest( fileRequest )
{
}

void EventReadWriteFile::clean()
{
	setState( DEVIO_EQUIPMENT_DISCONNECTION );
}

void EventReadWriteFile::process()
{
	EquipmentId equipmentId(m_fileRequest->aucEquipmentAddress);

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );
	if ( !equipment )
	{
		LoggerDevIO( DEVIO_SCR_RED, "\n Equipment(%s) not connected" ) % equipmentId;
		clean();
		return;
	}

	switch ( m_fileRequest->sFile.usIoCtrl )
	{
		case DEVIO_UNLOAD:
			equipment->startAction( new ActionReadFile(*equipment, m_fileRequest) );
			break;

		case DEVIO_LOAD:
			equipment->startAction( new ActionWriteFile(*equipment, m_fileRequest) );
			break;

		default:
			LoggerDevIO( DEVIO_SCR_RED, "\n Unsupported request for equipment %s" ) % equipmentId;
			setState( DEVIO_NOT_SUPPORTED );
	}
}

void EventReadWriteFile::setState(USHORT usState)
{
	m_fileRequest->usState = usState;
	m_fileRequest->sTime = DevIOTime::now();
}


} }
