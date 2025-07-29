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
#include "Equipment.h"
#include "Interface.h"
#include "ActionReadWriteData.h"

namespace DevIO { namespace AK255IE {

ActionReadWriteData::ActionReadWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: Action( equipment )
	, m_readWriteRequest( readWriteRequest )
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
		m_readWriteRequest->sObject[usDataIndex].usState = usState;
		m_readWriteRequest->sObject[usDataIndex].sTime = now;
	}
}

UINT ActionReadWriteData::getOffset(IN const std::string& adrBloc)
{
	if (Interface::global().ihdc())
	{
		if (adrBloc.find(BLOC_INPUT_H) != std::string::npos || adrBloc.find(BLOC_RELAYS_H) != std::string::npos || adrBloc.find(BLOC_SENSOR_H) != std::string::npos
			 || adrBloc.find(BLOC_OUTPUT_H) != std::string::npos || adrBloc.find(BLOC_GD_PARAMETERS_H) != std::string::npos || adrBloc.find(BLOC_GD_H) != std::string::npos 
			 || adrBloc.find(BLOC_METER_H) != std::string::npos || adrBloc.find(BLOC_ZONE_STATE_H) != std::string::npos)
		{
			return UNKNOWN_NODE_OFFSET;
		}
	}

	if (adrBloc.find(BLOC_INPUT) != std::string::npos)
	{
		return INPUT_NODE_OFFSET;
	}
	else if (adrBloc.find(BLOC_RELAYS) != std::string::npos)
	{
		return RELAYS_NODE_OFFSET;
	}
	else if (adrBloc.find(BLOC_SENSOR) != std::string::npos)
	{
		return SENSOR_NODE_OFFSET;
	}
	else if (adrBloc.find(BLOC_OUTPUT) != std::string::npos)
	{
		return OUTPUT_NODE_OFFSET;
	}
	else if (adrBloc.find(BLOC_GD_PARAMETERS) != std::string::npos)
	{
		return GD_PARAM_NODE_OFFSET;
	}
	else if (adrBloc.find(BLOC_GD) != std::string::npos)
	{
		return GD_NODE_OFFSET;
	}
	else if (adrBloc.find(BLOC_METER) != std::string::npos)
	{
		return METER_NODE_OFFSET;
	}
	else if (adrBloc.find(BLOC_ZONE_STATE) != std::string::npos)
	{
		return ZONE_NODE_OFFSET;
	}
	else if (adrBloc.find(BLOC_STATISTICS) != std::string::npos)
	{
		return STATISTICS_OFFSET;
	}

	return UNKNOWN_NODE_OFFSET;
}

bool ActionReadWriteData::getInfosDataAddress(IN std::string adr, OUT std::string& node, OUT std::string& infos1, OUT std::string& infos2)
{
	size_t found = adr.find("-");
	if (found == std::string::npos)
		return false;

	node = adr.substr(0, found);
	adr = adr.substr(found + 1);

	found = adr.find(".");
	if (found == std::string::npos)
		return false;

	infos1 = adr.substr(0, found);
	infos2 = adr.substr(found + 1);
	return true;
}


} }
