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
   #pragma warning( disable : 4275 4786 4503 4251 )
#endif

#include "Equipment.h"
#include "ActionReadWriteData.h"

#include <DevIOKitValue.h>
#include <DevIOKitTrace.h>

#define BOOST_ASSIGN_MAX_PARAMS	10
#include "boost/assign.hpp"
#include "boost/regex.hpp"

namespace DevIO { namespace CognexIE {

ActionReadWriteData::ActionReadWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: Action( equipment )
	, m_readWriteRequest( readWriteRequest )
	, m_nbRetry(0)
{
}

void ActionReadWriteData::clean()
{
	Action::clean();

	setAllDataState( m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION );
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
