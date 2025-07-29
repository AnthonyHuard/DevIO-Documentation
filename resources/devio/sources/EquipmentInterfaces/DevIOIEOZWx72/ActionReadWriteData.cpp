//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2020					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "Equipment.h"
#include "ActionReadWriteData.h"

namespace DevIO { namespace OZWx72IE {

ActionReadWriteData::ActionReadWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: Action( equipment )
	, m_readWriteRequest( readWriteRequest )
{
}

void ActionReadWriteData::clean()
{
	Action::clean();
}

void ActionReadWriteData::setDataState(USHORT usDataIndex, USHORT usState)
{
	DevIOTime now = DevIOTime::now();
	m_readWriteRequest->sObject[usDataIndex].usState = usState;
	m_readWriteRequest->sObject[usDataIndex].sTime = now;
}

void ActionReadWriteData::setAllDataState(USHORT usState)
{
	DevIOTime now = DevIOTime::now();

	for ( USHORT usDataIndex = 0; usDataIndex < m_readWriteRequest->usNumberOfData; usDataIndex++ )
	{
		if(m_readWriteRequest->sObject[usDataIndex].usState != DEVIO_TEMPORIZE)
		{
			m_readWriteRequest->sObject[usDataIndex].usState = usState;
			m_readWriteRequest->sObject[usDataIndex].sTime = now;
		}
	}
}

} }