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
   #pragma warning( disable : 4275 4251 4786 4503 )
#endif

#include "Interface.h"
#include "DevIOKitTrace.h"
#include "Equipment.h"
#include "ActionWriteData.h"


namespace DevIO { namespace IENull {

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

	if ( m_readWriteRequest->usBlocTypeIO == DEVIO_INPUT ||
		m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad IO Type for output")
			% m_equipment.id;
		setAllDataState( DEVIO_ILLEGAL );
		return Failed;
	}

	if ( !setup() )
	{
		setAllDataState(DEVIO_BAD_CONFIG);
		return Failed;
	}

	if ( m_readWriteRequest->sHeader.usAcces == DEVIO_PERIODIC &&
		m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT_OUTPUT )
	{
		// Un input/output périodique ne fait que du read
		setAllDataState( DEVIO_NO_BD_REFRESH );
		return Completed;
	}

	if ( m_readWriteRequest->usNumberOfData == 0 )
	{
		setAllDataState(DEVIO_BAD_CONFIG);
		return Failed;
	}
	
	setAllDataState(DEVIO_OK);

	if (Interface::global().getSpeedFactor2() != 0)
	{
		m_equipment.startTimer(100 + (m_readWriteRequest->usNumberOfData)*(Interface::global().getSpeedFactor1() / Interface::global().getSpeedFactor2()));
	}
	else
		m_equipment.startTimer(0);    // par défaut si SF2 = 0

	return StillActive;
}

Action::Result ActionWriteData::processEvent(const EventTimerEquipment & event)
{
	return Completed;
}

}}