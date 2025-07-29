//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2016					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "ActionReadWritePlannings.h"
#include "Equipment.h"

namespace DevIO { namespace CarelIE {

// class ActionReadWritePlannings

ActionReadWritePlannings::ActionReadWritePlannings(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest)
	: Action( equipment )
	, m_fileRequest( fileRequest )
{
}

void ActionReadWritePlannings::clean()
{
	Action::clean();
	setState( m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION );
}

void ActionReadWritePlannings::setState(USHORT usState)
{
	m_fileRequest->usState = usState;
	m_fileRequest->sTime = DevIOTime::now();
}

} }