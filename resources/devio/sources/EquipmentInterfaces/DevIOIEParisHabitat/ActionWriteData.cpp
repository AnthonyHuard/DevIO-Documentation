//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2018					  |
//                           All Rights Reserved                              |
//----------------------------------------------------------------------------|

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "Equipment.h"
#include "ActionWriteData.h"

namespace DevIO { namespace PhabitatIE
{
// class ActionWriteData
ActionWriteData::ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
{
}

std::string ActionWriteData::traceName() const
{
	return "writing data";
}

Action::Result ActionWriteData::start()
{
	if ( !checkEquipmentConnected() )
	{
		setAllDataState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if (m_readWriteRequest->sHeader.usAcces == DEVIO_PERIODIC &&
		m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT_OUTPUT)
	{
		// Un input/output périodique ne fait que du read
		setAllDataState( DEVIO_NO_BD_REFRESH );
		return Failed;
	}
	
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Cant Write Data in IE PARIS HABITAT") % m_equipment.id;
	setAllDataState( DEVIO_BAD_PARAMETERS );
	return Failed;
}

} }