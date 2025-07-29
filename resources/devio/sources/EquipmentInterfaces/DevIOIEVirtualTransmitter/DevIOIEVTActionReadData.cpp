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
#include "DevIOIEVTActionReadData.h"
#include "DevIOIEVTEquipments.h"


namespace DevIO { namespace IEVT {
//-----------------------------------------------------------------------------
// class DevIOIEPeraxActionReadData
//-----------------------------------------------------------------------------
DevIOIEVTActionReadData::DevIOIEVTActionReadData(
	DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest
	)
	: m_readWriteRequest( readWriteRequest )
{
}

BOOL DevIOIEVTActionReadData::active()
{
	return m_active;
}

VOID DevIOIEVTActionReadData::clean()
{
	setAllDataState(DEVIO_NO_OK);
	m_readWriteRequest->sHeader.sStatus.usEquipment = DEVIO_NO_OK;
}

void DevIOIEVTActionReadData::setAllDataState(USHORT usState)
{
	DevIOTime now = DevIOTime::now();

	for ( USHORT usDataIndex = 0; usDataIndex < m_readWriteRequest->usNumberOfData; usDataIndex++ )
	{
		m_readWriteRequest->sObject[usDataIndex].usState = usState;
		m_readWriteRequest->sObject[usDataIndex].sTime = now;
	}
}

VOID DevIOIEVTActionReadData::start( DevIOIEVTEquipment & equipment )
{

	//Verify that the equipment is connected to make transaction
	if( !equipment.connected() )
	{
		DevIOScreenMsg( DEVIO_SCR_RED, "\n Equipment not connected" );
		m_readWriteRequest->sHeader.sStatus.usEquipment =  DEVIO_DISCONNECTION ;
		setAllDataState(DEVIO_EQUIPMENT_DISCONNECTION);
		m_active = FALSE;
		return ;

	}

	setAllDataState(DEVIO_NO_BD_REFRESH);
	m_active = FALSE;
}


VOID DevIOIEVTActionReadData::processEvent( DevIOIEVTEquipment & equipment )
{	
	// Rien, pas d'action vers l'équipement
}
}}