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
#include "ActionReadStatistics.h"
#include "Equipment.h"

namespace DevIO { namespace AK255IE {

ActionReadStatistics::ActionReadStatistics(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadData(equipment, readWriteRequest, STATISTICS_OFFSET)
{
}

std::string ActionReadStatistics::traceName() const
{
	return "reading Statistics";
}

Action::Result ActionReadStatistics::start()
{
	m_equipment.returnStatistics(m_readWriteRequest);
	return Completed;
}

}}