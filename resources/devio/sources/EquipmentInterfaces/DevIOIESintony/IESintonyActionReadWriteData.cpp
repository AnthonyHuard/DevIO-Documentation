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

#include "stdafx.h"

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4251 )
#endif

#include "IESintonyActionReadWriteData.h"
#include "IESintonyEquipment.h"
#include "DevIoKitTime.h"

IESintonyActionReadWriteData::IESintonyActionReadWriteData(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: m_active(false)
	, m_readWriteRequest(readWriteRequest)
{
}

bool IESintonyActionReadWriteData::active()
{
	return m_active;
}

void IESintonyActionReadWriteData::clean()
{
	setAllDataState( DEVIO_EQUIPMENT_DISCONNECTION );
}

void IESintonyActionReadWriteData::setAllDataState(e_DEVIO_Status usState)
{
	DevIOTime now = DevIOTime::now();

	for ( USHORT usDataIndex = 0; usDataIndex < m_readWriteRequest->usNumberOfData; usDataIndex++ )
	{
		m_readWriteRequest->sObject[usDataIndex].usState = usState;
		m_readWriteRequest->sObject[usDataIndex].sTime = now;
	}
}
