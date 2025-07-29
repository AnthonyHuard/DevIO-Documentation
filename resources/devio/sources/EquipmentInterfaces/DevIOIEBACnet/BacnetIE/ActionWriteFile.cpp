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

#include "BACnetIE/ActionWriteFile.h"
#include "BACnetIE/Equipment.h"
#include "BACnetIE/Logger.h"

namespace DevIO { namespace BACnetIE {

ActionWriteFile::ActionWriteFile(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest)
	: ActionReadWriteFile( equipment, fileRequest )
{
}

std::string ActionWriteFile::traceName() const
{
	return "writing file";
}

Action::Result ActionWriteFile::start()
{
	if ( !checkEquipmentConnected() )
	{
		setState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if (m_fileRequest->usTypeIO != DEVIO_OUTPUT &&
		m_fileRequest->usTypeIO != DEVIO_INPUT_OUTPUT)
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Bad IO Type for output")
			% m_equipment.id
			% m_equipment.layerStack()->id;
		setState( DEVIO_ILLEGAL );
		return Failed;
	}

	if ( (PCSTR)m_fileRequest->aucFileAddress == std::string( "PLANNING" ) )
	{
		return startSubAction(
			new ActionWritePlanning(m_equipment, (PCSTR) m_fileRequest->sFile.aucDirFileSource),
			this, &ActionWriteFile::subActionWritePlanningCompleted
			);
	}

	LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Bad file address")
		% m_equipment.id
		% m_equipment.layerStack()->id;
	setState( DEVIO_BAD_CONFIG );
	return Failed;
}

Action::Result ActionWriteFile::subActionWritePlanningCompleted(Result subActionResult, ActionWritePlanning & subAction)
{
	setState( subAction.status() );
	return subActionResult;
}

} }
