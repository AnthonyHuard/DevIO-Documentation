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
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "Equipment.h"
#include "ActionReadWriteData.h"
#include "ENLESS.h"

namespace DevIO { namespace SigFoxIE {

ActionReadWriteData::ActionReadWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: Action( equipment )
	, m_readWriteRequest( readWriteRequest )
{
}

void ActionReadWriteData::clean()
{
	Action::clean();

	std::string blocAdr((PSZ)m_readWriteRequest->aucBlocAddress);
	if(strstr(blocAdr.c_str(),ADD_DOWNLINK))
		setAllDataState(  DEVIO_NO_BD_REFRESH );
	else
		setAllDataState( m_equipment.connected() ? DEVIO_NO_OK : DEVIO_NO_BD_REFRESH );
}


void ActionReadWriteData::setAllDataState(USHORT usState)
{
	DevIOTime now = DevIOTime::now();

	for ( USHORT usDataIndex = 0; usDataIndex < m_readWriteRequest->usNumberOfData; usDataIndex++ )
	{
		if(m_readWriteRequest->sObject[usDataIndex].usState != DEVIO_TEMPORIZE)
		{
			m_readWriteRequest->sObject[usDataIndex].usState = usState;
			if(m_readWriteRequest->sObject[usDataIndex].usState != DEVIO_NO_BD_REFRESH) 
				m_readWriteRequest->sObject[usDataIndex].sTime = now;
		}
	}
}

} }
