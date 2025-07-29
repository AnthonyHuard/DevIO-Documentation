//----------------------------------------------------------------------------|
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
//----------------------------------------------------------------------------
|
#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "ActionReadData.h"
#include "Equipment.h"

namespace DevIO { namespace PhabitatIE 
{
// class ActionReadData
ActionReadData::ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
{
}

std::string ActionReadData::traceName() const
{
	return "reading data";
}
Action::Result ActionReadData::start()
{
	if ( !checkEquipmentConnected() )
	{
		setAllDataState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if (m_readWriteRequest->sObject[0].usTypeIO != DEVIO_INPUT &&
		m_readWriteRequest->sObject[0].usTypeIO != DEVIO_INPUT_OUTPUT)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad IO Type for input") % m_equipment.id;
		setAllDataState( DEVIO_ILLEGAL );
		return Failed;
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Cant Read Data in IE PARIS HABITAT") % m_equipment.id;
	setAllDataState( DEVIO_BAD_PARAMETERS );
	return Failed;
}
}}