//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2021					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
#pragma warning( disable : 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "Equipment.h"
#include "ActionReadHistorical.h"
#include "Interface.h"

#include <DevIoKitTime.h>

namespace DevIO { namespace DNP3IE {

const ActionReadHistorical::mapOfObjectGroup ActionReadHistorical::objectGroups = {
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
ActionReadHistorical::ActionReadHistorical(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest)
	: Action(equipment)
	, m_historicalRequest(historicalRequest)
	, m_historicalHandle(0)
{
}

std::string ActionReadHistorical::traceName() const
{
	if (Interface::global().periodiqueRequests())
		return "reading historical";

	return "reading event data";
}

bool tokenizeItemAddress(const std::string& address, std::string& blocAddress, std::string& fullAddress)
{
	// [<adresse du bloc>][<adresse de l'item>]
	size_t blocAddressBegin = address.find('[');
	if (blocAddressBegin == std::string::npos) return false;

	size_t blocAddressEnd = address.find(']', blocAddressBegin);
	if (blocAddressEnd == std::string::npos) return false;

	blocAddressBegin++;
	blocAddress = address.substr(blocAddressBegin, blocAddressEnd - blocAddressBegin);

	size_t itemAddressBegin = address.find('[', blocAddressEnd);
	if (itemAddressBegin == std::string::npos) return false;

	size_t itemAddressEnd = address.find(']', itemAddressBegin);
	if (itemAddressEnd == std::string::npos) return false;

	itemAddressBegin++;
	fullAddress = address.substr(itemAddressBegin, itemAddressEnd - itemAddressBegin + 1);

	return true;
}
void ActionReadHistorical::clean()
{
	Action::clean();
	setState(m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION);
}

Action::Result ActionReadHistorical::start()
{
	DevIOStartHistoricalRecord(m_historicalRequest.data(), &m_historicalHandle);

	auto it = Interface::global().sessionMap().find(m_equipment.id.equipmentAddress);
	if (it == Interface::global().sessionMap().end())
	{
		setState(DEVIO_EQUIPMENT_DISCONNECTION);
		return Failed;
	}

	SessionStruct& sessionStruct = it->second;
	if (sessionStruct.session == TMWDEFS_NULL
		|| sessionStruct.session->online == TMWSESN_STAT_OFFLINE
		|| sessionStruct.session->online == TMWSESN_STAT_ERROR)
	{
		setState(DEVIO_EQUIPMENT_DISCONNECTION);
		return Failed;
	}

	if (!Interface::global().periodiqueRequests())
	{
		// mdnpbrm_readClass(pReqDesc, TMWDEFS_NULL, DNPDEFS_QUAL_ALL_POINTS, 0, TMWDEFS_FALSE, TMWDEFS_TRUE, TMWDEFS_TRUE, TMWDEFS_TRUE); -> class1, class2 & class3
		if (mdnpbrm_readClass(&sessionStruct.request, TMWDEFS_NULL, DNPDEFS_QUAL_ALL_POINTS, 0,
			TMWDEFS_FALSE, TMWDEFS_TRUE, TMWDEFS_TRUE, TMWDEFS_TRUE) == TMWDEFS_NULL)
		{
			setState(DEVIO_NO_OK);
			return Failed;
		}
		return startSubAction(new ActionTimer(m_equipment, 1000, sessionStruct), this, &ActionReadHistorical::subActionTimer);
	}

	setState(DEVIO_NO_DATA);
	return Completed;
}

Action::Result ActionReadHistorical::subActionTimer(Result subActionResult, ActionTimer& subAction)
{
	if (!checkEquipmentConnected() || subAction.sessionStruct().session == TMWDEFS_NULL)
	{
		setState(DEVIO_EQUIPMENT_DISCONNECTION);
		return Failed;
	}

	while (tmwdb_storeEntry(TMWDEFS_TRUE))
		;
	setState(DEVIO_NO_DATA);
	return Completed;
}

void ActionReadHistorical::setState(USHORT usState)
{
	m_historicalRequest->usState = usState;
	m_historicalRequest->sTime = DevIOTime::now();

	if (m_historicalHandle)
	{
		DevIOStopHistoricalRecord(m_historicalHandle, usState);
	}
}

bool ActionReadHistorical::dataPointNumber(const std::string& dataAddress, DNPDEFS_OBJ_GROUP_ID& objectGroup, USHORT& pointNumber)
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
