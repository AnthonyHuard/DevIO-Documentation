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
#pragma warning( disable : 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "Interface.h"
#include "ActionReadWriteData.h"

namespace DevIO { namespace DNP3IE {

const ActionReadWriteData::mapOfObjectGroup ActionReadWriteData::objectGroups = {
	// Binary Input, Binary Input Change, Double Bit Input
	{ "BI", DNPDEFS_OBJ_1_BIN_INPUTS },{ "BIC", DNPDEFS_OBJ_2_BIN_CHNG_EVENTS },{ "DBI", DNPDEFS_OBJ_3_DBL_INPUTS },
	// Double Bit Input Change, Binary Output, Binary Output Event
	{ "DBIC", DNPDEFS_OBJ_4_DBL_CHNG_EVENTS },{ "BO", DNPDEFS_OBJ_10_BIN_OUTS },{ "BOS", DNPDEFS_OBJ_10_BIN_OUT_STATUSES },{ "BOE", DNPDEFS_OBJ_11_BIN_OUT_EVENTS },
	// Control Relay Output Block, Binary Output Command Event, Binary Counter
	{ "CROB", DNPDEFS_OBJ_12_BIN_OUT_CTRLS },{ "BOCE", DNPDEFS_OBJ_13_BIN_CMD_EVENTS },{ "BC", DNPDEFS_OBJ_20_RUNNING_CNTRS },
	// Frozen Counter, Counter Change Event, Frozen Counter Event
	{ "FC", DNPDEFS_OBJ_21_FROZEN_CNTRS },{ "CCE", DNPDEFS_OBJ_22_CNTR_EVENTS },{ "FCE", DNPDEFS_OBJ_23_FCTR_EVENTS },
	// Analog Input, Frozen Analog Input, Analog Change Event
	{ "AI", DNPDEFS_OBJ_30_ANA_INPUTS },{ "FAI", DNPDEFS_OBJ_31_FRZN_ANA_INPUTS },{ "ACE", DNPDEFS_OBJ_32_ANA_CHNG_EVENTS },
	// Frozen Analog Event, Analog Input Deadband, Analog Output
	{ "FAE", DNPDEFS_OBJ_33_FRZN_ANA_EVENTS },{ "AID", DNPDEFS_OBJ_34_ANA_INPUT_DBANDS },{ "AO", DNPDEFS_OBJ_40_ANA_OUT_STATUSES },
	// Analog Output Block, Analog Output Event, Analog Output Command Event
	{ "AOB", DNPDEFS_OBJ_41_ANA_OUT_CTRLS },{ "AOE", DNPDEFS_OBJ_42_ANA_OUT_EVENTS },{ "AOCE", DNPDEFS_OBJ_43_ANA_CMD_EVENTS },
	// Octet String Object, Octet String Event Object, Extended Octet String Object, Extended Octet String Event Object
	{ "STR", DNPDEFS_OBJ_110_STRING_DATA },{ "STRE", DNPDEFS_OBJ_111_STRING_EVENTS },{ "ESTR", DNPDEFS_OBJ_114_EXT_STR_DATA },{ "ESTRE", DNPDEFS_OBJ_115_EXT_STR_EVENTS },
};
ActionReadWriteData::ActionReadWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: Action(equipment)
	, m_readWriteRequest(readWriteRequest)
{
}

void ActionReadWriteData::clean()
{
	Action::clean();
}

void ActionReadWriteData::setAllDataState(USHORT usState)
{
	DevIOTime now = DevIOTime::now();

	for (USHORT usDataIndex = 0; usDataIndex < m_readWriteRequest->usNumberOfData; ++usDataIndex)
	{
		if (m_readWriteRequest->sObject[usDataIndex].usState != DEVIO_TEMPORIZE)
		{
			m_readWriteRequest->sObject[usDataIndex].usState = usState;
			m_readWriteRequest->sObject[usDataIndex].sTime = now;
		}
	}
}

void ActionReadWriteData::setDataState(USHORT usDataIndex, USHORT usState)
{
	DevIOTime now = DevIOTime::now();
	m_readWriteRequest->sObject[usDataIndex].usState = usState;
	m_readWriteRequest->sObject[usDataIndex].sTime = now;
}

bool ActionReadWriteData::dataPointNumber(const std::string& dataAddress, DNPDEFS_OBJ_GROUP_ID& objectGroup, USHORT& pointNumber)
{
	// address contient : objectGroup[PointNumber]
	std::string address = dataAddress;
	size_t found = address.find('[');
	if (found == std::string::npos) return false;
	std::string objectGroupPrefix = address.substr(0, found);

	auto it = objectGroups.find(objectGroupPrefix);
	if (it == objectGroups.end())
		return false;

	objectGroup = it->second;
	address.erase(0, found + 1);

	found = address.find(']');
	if (found == std::string::npos) return false;
	std::string sPointNumber = address.substr(0, found);
	if (!StringToValue(sPointNumber.c_str(), pointNumber))
		return false;

	return true;
}
}}