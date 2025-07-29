//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2021					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 )
#endif

#include "DevIOIEVTInterface.h"
#include "DevIOIEVTActionWriteData.h"
#include "DevIOIEVTEquipments.h"

namespace DevIO { namespace IEVT {
//-----------------------------------------------------------------------------
// class DevIOIEVTActionWriteData
//-----------------------------------------------------------------------------
DevIOIEVTActionWriteData::DevIOIEVTActionWriteData(
	DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest
	)
	: m_readWriteRequest( readWriteRequest )
{
}

BOOL DevIOIEVTActionWriteData::active()
{
	return FALSE;
}

VOID DevIOIEVTActionWriteData::clean()
{
	setAllDataState(DEVIO_NO_OK);
	m_readWriteRequest->sHeader.sStatus.usEquipment = DEVIO_NO_OK;
}

void DevIOIEVTActionWriteData::setAllDataState(USHORT usState)
{
	DevIOTime now = DevIOTime::now();

	for ( USHORT usDataIndex = 0; usDataIndex < m_readWriteRequest->usNumberOfData; usDataIndex++ )
	{
		m_readWriteRequest->sObject[usDataIndex].usState = usState;
		m_readWriteRequest->sObject[usDataIndex].sTime = now;
	}
}

VOID DevIOIEVTActionWriteData::start( DevIOIEVTEquipment & equipment )
{
	//Verify that the equipment is connected to make transaction
	if( !equipment.connected() )
	{
		DevIOScreenMsg( DEVIO_SCR_RED, "\n Equipment not connected" );
		m_readWriteRequest->sHeader.sStatus.usEquipment =  DEVIO_DISCONNECTION ;
		setAllDataState(DEVIO_EQUIPMENT_DISCONNECTION);
		return;

	}

	if (m_readWriteRequest->sHeader.usAcces == DEVIO_PERIODIC &&
		m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT_OUTPUT)
	{
		// A periodic input / output only reads
		setAllDataState( DEVIO_NO_BD_REFRESH );
		return;
	}

	if (m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT )
	{
		DevIOScreenMsg( DEVIO_SCR_RED, "\n Bad IO Type for output" );
		setAllDataState( DEVIO_ILLEGAL );
		return;
	}

	if (!strstr(reinterpret_cast<char*>(m_readWriteRequest->aucBlocAddress), ADR_BLOC_PARAMETRAGE))
	{
		DevIOScreenMsg( DEVIO_SCR_RED, "\n Wrong block address" );
		setAllDataState( DEVIO_NO_BD_REFRESH );
		return;
	
	}

	DevIOIEVTFileTAIGA::writeConfigurationFile(equipment.equipmentAddress().c_str(), m_readWriteRequest);
	setAllDataState( DEVIO_OK );
}

VOID DevIOIEVTActionWriteData::processEvent( DevIOIEVTEquipment & equipment )
{	
	// Rien, pas d'action vers l'équipement
}
}}