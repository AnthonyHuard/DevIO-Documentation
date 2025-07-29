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
   #pragma warning( disable : 4275 4786 4503 4251)
#endif

#include "ActionReadWriteData.h"
#include "Equipment.h"
#include "Interface.h"
#include "DevIoKitTime.h"
#include "DevIOKitTrace.h"
#include <boost/tokenizer.hpp>

namespace DevIO { namespace TrsIIIE {

ActionReadWriteData::ActionReadWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionTRSII( equipment )
	, m_readWriteRequest( readWriteRequest )
{
}

void ActionReadWriteData::clean()
{
	Action::clean();
	setAllDataState( DEVIO_MAX_ECHANGES );
	m_readWriteRequest->sHeader.sStatus.usEquipment = DEVIO_MAX_ECHANGES;
}

bool ActionReadWriteData::setup()
{
	return true;
}

void ActionReadWriteData::setAllDataState(USHORT usState)
{
	DevIOTime now = DevIOTime::now();

	for ( USHORT usDataIndex = 0; usDataIndex < m_readWriteRequest->usNumberOfData; usDataIndex++ )
	{
		m_readWriteRequest->sObject[usDataIndex].usState = usState;
		m_readWriteRequest->sObject[usDataIndex].sTime = now;
	}
}


} }
