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

#include "BACnetIE/ActionReadFile.h"
#include "BACnetIE/Equipment.h"
#include "BACnetIE/Logger.h"

namespace DevIO { namespace BACnetIE {

ActionReadFile::ActionReadFile(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest)
	: ActionReadWriteFile( equipment, fileRequest )
{
}

std::string ActionReadFile::traceName() const
{
	return "reading file";
}

Action::Result ActionReadFile::start()
{
	if ( !checkEquipmentConnected() )
	{
		setState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if (m_fileRequest->usTypeIO != DEVIO_INPUT &&
		m_fileRequest->usTypeIO != DEVIO_INPUT_OUTPUT)
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Bad IO Type for input")
			% m_equipment.id
			% m_equipment.layerStack()->id;
		setState( DEVIO_ILLEGAL );
		return Failed;
	}

	if ( (PCSTR)m_fileRequest->aucFileAddress == std::string( "GET_TOPOLOGY" ) )
	{
		return startSubAction(
			new ActionGetTopology(m_equipment, (PCSTR) m_fileRequest->sFile.aucDirFileSource),
			this, &ActionReadFile::subActionGetTopologyCompleted
			);
	}
	else if ( (PCSTR)m_fileRequest->aucFileAddress == std::string( "PLANNING" ) )
	{
		return startSubAction(
			new ActionReadPlanning(m_equipment, (PCSTR) m_fileRequest->sFile.aucDirFileSource),
			this, &ActionReadFile::subActionReadPlanningCompleted
			);
	}

	LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Bad file address")
		% m_equipment.id
		% m_equipment.layerStack()->id;
	setState( DEVIO_BAD_CONFIG );
	return Failed;
}

Action::Result ActionReadFile::subActionGetTopologyCompleted(Result subActionResult, ActionGetTopology & subAction)
{
	setState( subAction.status() );
	return subActionResult;
}

Action::Result ActionReadFile::subActionReadPlanningCompleted(Result subActionResult, ActionReadPlanning & subAction)
{
	setState( subAction.status() );
	return subActionResult;
}

} }
