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
#pragma warning( disable : 4275 4786 4503 4251 4250 )
#endif

#include "stdafx.h"
#include "ActionDiscovery.h"
#include "Equipment.h"

namespace DevIO { namespace DNP3IE {

ActionDiscovery::ActionDiscovery(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest)
	: Action(equipment)
	, m_discoveryRequest(discoveryRequest)
	, m_nbRetry(0)
{
}

std::string ActionDiscovery::traceName() const
{
	return "discovering equipment";
}

void ActionDiscovery::clean()
{
	Action::clean();
	m_discoveredEquipment.setState(m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION);
	m_discoveryRequest.data()->sHeader.sStatus.usEquipment = m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION;
	m_discoveredEquipment.apply(m_discoveryRequest.data());
}

void ActionDiscovery::setState(USHORT usError)
{
	m_discoveredEquipment.setState(usError);
	m_discoveryRequest.data()->sHeader.sStatus.usEquipment = usError;
	m_discoveredEquipment.apply(m_discoveryRequest.data());

	auto it = Interface::global().sessionMap().find(m_equipment.id.equipmentAddress);
	if (it != Interface::global().sessionMap().end())
	{
		SessionStruct& sessionStruct = it->second;
		mdnpsim_clear((MDNPSIM_DATABASE*)((MDNPSESN*)sessionStruct.session)->pDbHandle);
		sessionStruct.discoverRequest = false;
	}
}

Action::Result ActionDiscovery::start()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Equipment(%s): discovery Processing ........") % m_equipment.id;
	if (!checkEquipmentConnected())
	{
		setState(DEVIO_EQUIPMENT_DISCONNECTION);
		return Failed;
	}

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

	sessionStruct.discoverRequest = true;
	return storeDataBase((MDNPSIM_DATABASE *)((MDNPSESN *)sessionStruct.session)->pDbHandle, sessionStruct);
}

// Store data base
Action::Result ActionDiscovery::storeDataBase(MDNPSIM_DATABASE *database, SessionStruct& sessionStruct)
{
	if (database == TMWDEFS_NULL)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): storeDataBase no data base found")
			% m_equipment.id;
		setState(DEVIO_NO_DATA);
		return Completed;
	}

	mdnpbrm_integrityPoll(&sessionStruct.request);

	m_nbRetry = 0;
	return startSubAction(new ActionTimer(m_equipment, 1000, sessionStruct), this, &ActionDiscovery::subActionTimer);
}

Action::Result ActionDiscovery::subActionTimer(Result subActionResult, ActionTimer & subAction)
{
	if (!checkEquipmentConnected() || subAction.sessionStruct().session == TMWDEFS_NULL)
	{
		setState(DEVIO_EQUIPMENT_DISCONNECTION);
		return Failed;
	}

	if (m_nbRetry >= 1) mdnpbrm_integrityPoll(&subAction.sessionStruct().request);
	while (tmwdb_storeEntry(TMWDEFS_TRUE))
		;

	m_nbRetry += 1;
	if (!dataBaseQueueSize((MDNPSIM_DATABASE*)((MDNPSESN*)subAction.sessionStruct().session)->pDbHandle) && m_nbRetry < m_equipment.getRetryMax())
		return startSubAction(new ActionTimer(m_equipment, 1000, subAction.sessionStruct()), this, &ActionDiscovery::subActionTimer);
	
	return discoverSubAction((MDNPSIM_DATABASE *)((MDNPSESN *)subAction.sessionStruct().session)->pDbHandle);
}

bool ActionDiscovery::dataBaseQueueSize(MDNPSIM_DATABASE *database)
{
	if (database->analogInputs.size == 0 && database->analogInputs.size == 0 && database->binaryOutputs.size == 0 && database->analogOutputs.size == 0 &&
		database->stringData.size == 0 && database->doubleInputs.size == 0 && database->binaryCounters.size == 0 && database->frozenCounters.size == 0 &&
		database->frozenAnalogInputs.size == 0)
		return false;
	return true;
}

Action::Result ActionDiscovery::discoverSubAction(MDNPSIM_DATABASE *database)
{
	if (database == TMWDEFS_NULL)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): discoverSubAction no data base found")
			% m_equipment.id;
		setState(DEVIO_NO_DATA);
		return Completed;
	}

	if (!dataBaseQueueSize(database))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): discoverSubAction no data found in data base")
			% m_equipment.id;
		setState(DEVIO_NO_DATA);
		return Completed;
	}

	if (!Interface::global().forceDiscoverAll())
	{
		discoveredBloc(staticData, "STATIC", !Interface::global().forceDiscoverOutput() ? DEVIO_INPUT_OUTPUT : DEVIO_INPUT, 1000);
		if(Interface::global().ihdc()) 
			discoveredBloc(eventData, "EVENT", DEVIO_INPUT, 0);
	}

	// discovering binaryInputs table.
	if (database->binaryInputs.size == 0)
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s): no binaryInputs(BI) data found in data base") % m_equipment.id;
	else
		discoverBinaryInputs(database);

	// discovering analogInputs table.
	if (database->analogInputs.size == 0)
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s): no analogInputs(AI) data found in data base") % m_equipment.id;
	else
		discoverAnalogInputs(database);
	
	// discovering binaryOutputs table.
	if (database->binaryOutputs.size == 0)
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s): no binaryOutputs(BO) data found in data base") % m_equipment.id;
	else
		discoverBinaryOutputs(database);

	// discovering analogOutputs table.
	if (database->analogOutputs.size == 0)
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s): no analogOutputs(AO) data found in data base") % m_equipment.id;
	else
		discoverAnalogOutputs(database);

	// discovering stringData table.
	if (database->stringData.size == 0)
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s): no stringData(STR) data found in data base") % m_equipment.id;
	else
		discoverStringData(database);

	// discovering doubleInputs table.
	if (database->doubleInputs.size == 0)
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s): no doubleInputs(DBI) data found in data base") % m_equipment.id;
	else
		discoverDoubleInputs(database);

	// discovering binaryCounters table.
	if (database->binaryCounters.size == 0)
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s): no binaryCounters(BC) data found in data base") % m_equipment.id;
	else
		discoverBinaryCounters(database);

	// discovering frozenCounters table.
	if (database->frozenCounters.size == 0)
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s): no frozenCounters(FC) data found in data base") % m_equipment.id;
	else
		discoverFrozenCounters(database);

	// discovering frozenAnalogInputs table.
	if (database->frozenAnalogInputs.size == 0)
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s): no frozenAnalogInputs(FAI) data found in data base") % m_equipment.id;
	else
		discoverFrozenAnalogInputs(database);

	if (!Interface::global().forceDiscoverAll())
	{
		if (!staticData.empty())
			m_discoveredEquipment.add(staticData);

		if (Interface::global().ihdc() && !eventData.empty())
			m_discoveredEquipment.add(eventData);

		if (!eventDataHisto.empty())
			m_discoveredEquipment.add(eventDataHisto);
	}

	setState(DEVIO_OK);
	return Completed;
}

// DNPDEFS_OBJ_1_BIN_INPUTS
void ActionDiscovery::discoverBinaryInputs(MDNPSIM_DATABASE * database)
{
	DevIO::kit::DiscoveredBloc binaryInputsBloc;
	if(Interface::global().forceDiscoverAll())
		discoveredBloc(binaryInputsBloc, "BI", DEVIO_INPUT, 1000);
	
	TMWSIM_POINT *dataPoint = TMWDEFS_NULL;
	while ((dataPoint = tmwsim_tableGetNextPoint(
		&database->binaryInputs, dataPoint)) != TMWDEFS_NULL)
	{
		TMWDEFS_CLASS_MASK eventClass = tmwsim_getEventClass(dataPoint);
		bool class0 = eventClass == TMWDEFS_CLASS_MASK_NONE ? true : false;

		ULONG pointNumber = tmwsim_getPointNumber(dataPoint);
		std::string desc(""/*tmwsim_getDescription(dataPoint)*/);

		DevIO::kit::DiscoveredData binaryInputsData;
		discoveredData(binaryInputsData, pointNumber, "BI", DEVIO_DATA_BOOL, DEVIO_INPUT, desc, !class0 ? true: false);
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s): BI[%d][BI]") % m_equipment.id% pointNumber;

		if (!Interface::global().forceDiscoverAll())
		{
			staticData.add(binaryInputsData);
			if (Interface::global().ihdc())
			{
				binaryInputsData.setInfoFlags(DEVIO_FLAG_HISTORICAL);
				eventData.add(binaryInputsData);
			}
			continue;
		}
		else
			binaryInputsBloc.add(binaryInputsData);
	}

	if (!binaryInputsBloc.empty())
		m_discoveredEquipment.add(binaryInputsBloc);
}
// DNPDEFS_OBJ_3_DBL_INPUTS
void ActionDiscovery::discoverDoubleInputs(MDNPSIM_DATABASE * database)
{
	DevIO::kit::DiscoveredBloc doubleInputsBloc;
	if (Interface::global().forceDiscoverAll())
		discoveredBloc(doubleInputsBloc, "DBI", DEVIO_INPUT, 1000);

	TMWSIM_POINT *dataPoint = TMWDEFS_NULL;
	while ((dataPoint = tmwsim_tableGetNextPoint(
		&database->doubleInputs, dataPoint)) != TMWDEFS_NULL)
	{
		TMWDEFS_CLASS_MASK eventClass = tmwsim_getEventClass(dataPoint);
		bool class0 = eventClass == TMWDEFS_CLASS_MASK_NONE ? true : false;

		ULONG pointNumber = tmwsim_getPointNumber(dataPoint);
		std::string desc(""/*tmwsim_getDescription(dataPoint)*/);

		DevIO::kit::DiscoveredData doubleInputsData;
		discoveredData(doubleInputsData, pointNumber, "DBI", DEVIO_DATA_BYTE, DEVIO_INPUT, desc, !class0 ? true : false);
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s): DBI[%d][DBI]") % m_equipment.id % pointNumber;

		if (!Interface::global().forceDiscoverAll())
		{
			staticData.add(doubleInputsData);
			if (Interface::global().ihdc())
			{
				doubleInputsData.setInfoFlags(DEVIO_FLAG_HISTORICAL);
				eventData.add(doubleInputsData);
			}
			continue;
		}
		else
			doubleInputsBloc.add(doubleInputsData);
	}

	if (!doubleInputsBloc.empty())
		m_discoveredEquipment.add(doubleInputsBloc);
}
// DNPDEFS_OBJ_10_BIN_OUTS
void ActionDiscovery::discoverBinaryOutputs(MDNPSIM_DATABASE * database)
{
	// usIOType : DEVIO_INPUT -> DNP3 control is never done directly to the binary outputs.
	// a second block is necessary to send the controls -> Control Relay Output Block-CROB (object group 12).
	DevIO::kit::DiscoveredBloc binaryOutputsBloc;
	DevIO::kit::DiscoveredBloc CROBBloc;
	if (Interface::global().forceDiscoverOutput())
		discoveredBloc(CROBBloc, "CROB", DEVIO_INPUT_OUTPUT, 0);
	if (Interface::global().forceDiscoverAll())
		discoveredBloc(binaryOutputsBloc, "BO", !Interface::global().forceDiscoverOutput() ? DEVIO_INPUT_OUTPUT : DEVIO_INPUT, 1000);

		

	TMWSIM_POINT *dataPoint = TMWDEFS_NULL;
	while ((dataPoint = tmwsim_tableGetNextPoint(
		&database->binaryOutputs, dataPoint)) != TMWDEFS_NULL)
	{
		TMWDEFS_CLASS_MASK eventClass = tmwsim_getEventClass(dataPoint);
		bool class0 = eventClass == TMWDEFS_CLASS_MASK_NONE ? true : false;

		ULONG pointNumber = tmwsim_getPointNumber(dataPoint);
		std::string desc(""/*tmwsim_getDescription(dataPoint)*/);

		DevIO::kit::DiscoveredData binaryOutputsData;
		discoveredData(binaryOutputsData, pointNumber, "BO", DEVIO_DATA_BOOL, !Interface::global().forceDiscoverOutput() ? DEVIO_INPUT_OUTPUT : DEVIO_INPUT, desc, !class0 ? true : false);
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s): BO[%d][BO]") % m_equipment.id% pointNumber;

		if (!Interface::global().forceDiscoverAll())
		{
			staticData.add(binaryOutputsData);
			if (Interface::global().ihdc())
			{
				binaryOutputsData.setInfoFlags(DEVIO_FLAG_HISTORICAL);
				eventData.add(binaryOutputsData);
			}
		}
		else
			binaryOutputsBloc.add(binaryOutputsData);
		
		if (Interface::global().forceDiscoverOutput())
		{
			DevIO::kit::DiscoveredData CROBData;
			if (!desc.empty()) desc = "CROB_" + desc;
			discoveredData(CROBData, pointNumber, "CROB", DEVIO_DATA_BOOL, DEVIO_INPUT_OUTPUT, desc);
			CROBBloc.add(CROBData);
		}
	}

	if (!binaryOutputsBloc.empty())
		m_discoveredEquipment.add(binaryOutputsBloc);

	if (!CROBBloc.empty())
		m_discoveredEquipment.add(CROBBloc);
}
// DNPDEFS_OBJ_20_RUNNING_CNTRS
void ActionDiscovery::discoverBinaryCounters(MDNPSIM_DATABASE * database)
{
	DevIO::kit::DiscoveredBloc binaryCountersBloc;
	if (Interface::global().forceDiscoverAll())
		discoveredBloc(binaryCountersBloc, "BC", DEVIO_INPUT, 1000);

	TMWSIM_POINT *dataPoint = TMWDEFS_NULL;
	while ((dataPoint = tmwsim_tableGetNextPoint(
		&database->binaryCounters, dataPoint)) != TMWDEFS_NULL)
	{
		TMWDEFS_CLASS_MASK eventClass = tmwsim_getEventClass(dataPoint);
		bool class0 = eventClass == TMWDEFS_CLASS_MASK_NONE ? true : false;

		ULONG pointNumber = tmwsim_getPointNumber(dataPoint);
		std::string desc(""/*tmwsim_getDescription(dataPoint)*/);

		DevIO::kit::DiscoveredData  binaryCountersData;
		discoveredData(binaryCountersData, pointNumber, "BC", DEVIO_DATA_ULONG, DEVIO_INPUT, desc, !class0 ? true : false);
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s): BC[%d][BC]") % m_equipment.id% pointNumber;

		if (!Interface::global().forceDiscoverAll())
		{
			staticData.add(binaryCountersData);
			if (Interface::global().ihdc())
			{
				binaryCountersData.setInfoFlags(DEVIO_FLAG_HISTORICAL);
				eventData.add(binaryCountersData);
			}
			continue;
		}
		else
			binaryCountersBloc.add(binaryCountersData);
	}

	if (!binaryCountersBloc.empty())
		m_discoveredEquipment.add(binaryCountersBloc);
}
// DNPDEFS_OBJ_21_FROZEN_CNTRS
void ActionDiscovery::discoverFrozenCounters(MDNPSIM_DATABASE * database)
{
	DevIO::kit::DiscoveredBloc frozenCountersBloc;
	if (Interface::global().forceDiscoverAll())
		discoveredBloc(frozenCountersBloc, "FC", DEVIO_INPUT, 1000);

	TMWSIM_POINT *dataPoint = TMWDEFS_NULL;
	while ((dataPoint = tmwsim_tableGetNextPoint(
		&database->frozenCounters, dataPoint)) != TMWDEFS_NULL)
	{
		TMWDEFS_CLASS_MASK eventClass = tmwsim_getEventClass(dataPoint);
		bool class0 = eventClass == TMWDEFS_CLASS_MASK_NONE ? true : false;

		ULONG pointNumber = tmwsim_getPointNumber(dataPoint);
		std::string desc(""/*tmwsim_getDescription(dataPoint)*/);

		DevIO::kit::DiscoveredData  frozenCountersData;
		discoveredData(frozenCountersData, pointNumber, "FC", DEVIO_DATA_ULONG, DEVIO_INPUT, desc, !class0 ? true : false);
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s): FC[%d][FC]") % m_equipment.id% pointNumber;

		if (!Interface::global().forceDiscoverAll())
		{
			staticData.add(frozenCountersData);
			if (Interface::global().ihdc())
			{
				frozenCountersData.setInfoFlags(DEVIO_FLAG_HISTORICAL);
				eventData.add(frozenCountersData);
			}
			continue;
		}
		else
			frozenCountersBloc.add(frozenCountersData);
	}

	if (!frozenCountersBloc.empty())
		m_discoveredEquipment.add(frozenCountersBloc);
}
// DNPDEFS_OBJ_30_ANA_INPUTS
void ActionDiscovery::discoverAnalogInputs(MDNPSIM_DATABASE * database)
{
	DevIO::kit::DiscoveredBloc analogInputsBloc;
	if (Interface::global().forceDiscoverAll())
		discoveredBloc(analogInputsBloc, "AI", DEVIO_INPUT, 1000);

	TMWSIM_POINT *dataPoint = TMWDEFS_NULL;
	while ((dataPoint = tmwsim_tableGetNextPoint(
		&database->analogInputs, dataPoint)) != TMWDEFS_NULL)
	{
		TMWDEFS_CLASS_MASK eventClass = tmwsim_getEventClass(dataPoint);
		bool class0 = eventClass == TMWDEFS_CLASS_MASK_NONE ? true : false;

		ULONG pointNumber = tmwsim_getPointNumber(dataPoint);
		std::string desc(""/*tmwsim_getDescription(dataPoint)*/);

		DevIO::kit::DiscoveredData  analogInputsData;
		discoveredData(analogInputsData, pointNumber, "AI", DEVIO_DATA_DOUBLE, DEVIO_INPUT, desc, !class0 ? true : false);
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s): AI[%d][AI]") % m_equipment.id% pointNumber;

		if (!Interface::global().forceDiscoverAll())
		{
			staticData.add(analogInputsData);
			if (Interface::global().ihdc())
			{
				analogInputsData.setInfoFlags(DEVIO_FLAG_HISTORICAL);
				eventData.add(analogInputsData);
			}
			continue;
		}
		else
			analogInputsBloc.add(analogInputsData);
	}

	if (!analogInputsBloc.empty())
		m_discoveredEquipment.add(analogInputsBloc);
}
// DNPDEFS_OBJ_31_FRZN_ANA_INPUTS
void ActionDiscovery::discoverFrozenAnalogInputs(MDNPSIM_DATABASE * database)
{
	DevIO::kit::DiscoveredBloc frozenAnalogInputsBloc;
	if (Interface::global().forceDiscoverAll())
		discoveredBloc(frozenAnalogInputsBloc, "FAI", DEVIO_INPUT, 1000);

	TMWSIM_POINT *dataPoint = TMWDEFS_NULL;
	while ((dataPoint = tmwsim_tableGetNextPoint(
		&database->frozenAnalogInputs, dataPoint)) != TMWDEFS_NULL)
	{
		TMWDEFS_CLASS_MASK eventClass = tmwsim_getEventClass(dataPoint);
		bool class0 = eventClass == TMWDEFS_CLASS_MASK_NONE ? true : false;

		ULONG pointNumber = tmwsim_getPointNumber(dataPoint);
		std::string desc(""/*tmwsim_getDescription(dataPoint)*/);

		DevIO::kit::DiscoveredData  frozenAnalogInputsData;
		discoveredData(frozenAnalogInputsData, pointNumber, "FAI", DEVIO_DATA_DOUBLE, DEVIO_INPUT, desc, !class0 ? true : false);
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s): FAI[%d][FAI]") % m_equipment.id% pointNumber;

		if (!Interface::global().forceDiscoverAll())
		{
			staticData.add(frozenAnalogInputsData);
			if (Interface::global().ihdc())
			{
				frozenAnalogInputsData.setInfoFlags(DEVIO_FLAG_HISTORICAL);
				eventData.add(frozenAnalogInputsData);
			}
			continue;
		}
		else
			frozenAnalogInputsBloc.add(frozenAnalogInputsData);
	}

	if (!frozenAnalogInputsBloc.empty())
		m_discoveredEquipment.add(frozenAnalogInputsBloc);
}
// DNPDEFS_OBJ_40_ANA_OUT_STATUSES
void ActionDiscovery::discoverAnalogOutputs(MDNPSIM_DATABASE * database)
{
	// usIOType : DEVIO_INPUT -> DNP3 control is never done directly to the analog output.
	// a second block is necessary to send the controls -> Analog Output Block (object group 41).
	DevIO::kit::DiscoveredBloc analogOutputsBloc;
	DevIO::kit::DiscoveredBloc analogOutputsCtrlBloc;
	if (Interface::global().forceDiscoverOutput())
		discoveredBloc(analogOutputsCtrlBloc, "AOB", DEVIO_INPUT_OUTPUT, 0);
	if (Interface::global().forceDiscoverAll())
		discoveredBloc(analogOutputsBloc, "AO", !Interface::global().forceDiscoverOutput() ? DEVIO_INPUT_OUTPUT : DEVIO_INPUT, 1000);

	TMWSIM_POINT *dataPoint = TMWDEFS_NULL;
	while ((dataPoint = tmwsim_tableGetNextPoint(
		&database->analogInputs, dataPoint)) != TMWDEFS_NULL)
	{
		TMWDEFS_CLASS_MASK eventClass = tmwsim_getEventClass(dataPoint);
		bool class0 = eventClass == TMWDEFS_CLASS_MASK_NONE ? true : false;

		ULONG pointNumber = tmwsim_getPointNumber(dataPoint);
		std::string desc(""/*tmwsim_getDescription(dataPoint)*/);

		DevIO::kit::DiscoveredData analogOutputsData;
		discoveredData(analogOutputsData, pointNumber, "AO", DEVIO_DATA_FLOAT, !Interface::global().forceDiscoverOutput() ? DEVIO_INPUT_OUTPUT : DEVIO_INPUT, desc, !class0 ? true : false);
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s): AO[%d][AO]") % m_equipment.id% pointNumber;

		if (!Interface::global().forceDiscoverAll())
		{
			staticData.add(analogOutputsData);
			if (Interface::global().ihdc())
			{
				analogOutputsData.setInfoFlags(DEVIO_FLAG_HISTORICAL);
				eventData.add(analogOutputsData);
			}
		}
		else
			analogOutputsBloc.add(analogOutputsData);
		
		if (Interface::global().forceDiscoverOutput())
		{
			DevIO::kit::DiscoveredData analogOutputsCtrlData;
			if (!desc.empty())
				desc = "AOB_" + desc;
			discoveredData(analogOutputsCtrlData, pointNumber, "AOB", DEVIO_DATA_FLOAT, DEVIO_INPUT_OUTPUT, desc);
			analogOutputsCtrlBloc.add(analogOutputsCtrlData);
		}
	}

	if (!analogOutputsBloc.empty())
		m_discoveredEquipment.add(analogOutputsBloc);

	if (!analogOutputsCtrlBloc.empty())
		m_discoveredEquipment.add(analogOutputsCtrlBloc);
}
// DNPDEFS_OBJ_110_STRING_DATA
void ActionDiscovery::discoverStringData(MDNPSIM_DATABASE * database)
{
	DevIO::kit::DiscoveredBloc stringDataBloc;
	if (Interface::global().forceDiscoverAll())
		discoveredBloc(stringDataBloc, "STR", DEVIO_INPUT_OUTPUT, 1000);

	TMWSIM_POINT *dataPoint = TMWDEFS_NULL;
	while ((dataPoint = tmwsim_tableGetNextPoint(
		&database->stringData, dataPoint)) != TMWDEFS_NULL)
	{
		TMWDEFS_CLASS_MASK eventClass = tmwsim_getEventClass(dataPoint);
		bool class0 = eventClass == TMWDEFS_CLASS_MASK_NONE ? true : false;

		ULONG pointNumber = tmwsim_getPointNumber(dataPoint);
		std::string desc(""/*tmwsim_getDescription(dataPoint)*/);

		DevIO::kit::DiscoveredData stringData;
		discoveredData(stringData, pointNumber, "STR", DEVIO_DATA_STRING, DEVIO_INPUT_OUTPUT, desc, !class0 ? true : false);
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s): STR[%d][STR]") % m_equipment.id% pointNumber;

		if (!Interface::global().forceDiscoverAll())
		{
			staticData.add(stringData);
			if (Interface::global().ihdc())
			{
				stringData.setInfoFlags(DEVIO_FLAG_HISTORICAL);
				eventData.add(stringData);
			}
			continue;
		}
		else
			stringDataBloc.add(stringData);
	}

	if (!stringDataBloc.empty())
		m_discoveredEquipment.add(stringDataBloc);
}

void ActionDiscovery::discoveredData(DevIO::kit::DiscoveredData& discoveredData, 
	ULONG pointNumber, 
	const std::string& objectGroupPrefix, 
	e_DEVIO_Objects type, 
	USHORT usIOType, 
	const std::string& desc,
	bool eventClass)
{
	std::ostringstream dataName;
	if (desc.empty())
		dataName << objectGroupPrefix << "_" << pointNumber;
	else
		dataName << desc;
	discoveredData[DEVIO_ID_PARAMETER_DESCRIPTION] = dataName.str();

	std::ostringstream dataAddress;
	dataAddress << objectGroupPrefix << "[" << pointNumber << "]";
	discoveredData.setAddress(dataAddress.str());
	discoveredData.setType(type);
	discoveredData.sHeaderIO.usIOType = usIOType;
	discoveredData.sHeaderIO.ulPeriodicity = 0;
	if(!Interface::global().noDiscoverEvenFamilly()) discoveredData.sHeader.usEvenFamilly = DEVIO_ALWAY_EVENT;
	discoveredData.setInfoFlags(DEVIO_NO_FLAG);

	if (type == DEVIO_DATA_STRING)
	{
		discoveredData.sElectricalValue.sBuffer.usLength = 0;
		discoveredData.sElectricalValue.sBuffer.usLengthMax = 255;
		discoveredData.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
	}

	if (!Interface::global().forceDiscoverAll())
	{
		discoveredHisto(Interface::global().ihdc() ? "EVENT" :"STATIC",
			dataAddress.str(),
			discoveredData[DEVIO_ID_PARAMETER_DESCRIPTION]);
	}
}

void ActionDiscovery::discoveredHisto(const std::string& blocAddress,
	const std::string& dataAddress,
	const std::string& dataDescription)
{
	eventDatahlink.setBlocAddress(blocAddress);
	eventDatahlink.setDataLinkAddress(dataAddress);
	eventDatahlink.setDataAddress(dataAddress);
	eventDatahlink[DEVIO_ID_PARAMETER_DESCRIPTION] = dataDescription;
	eventDatahlink.setInfoFlags(Interface::global().ihdc() ? DEVIO_FLAG_HISTORICAL : DEVIO_NO_FLAG);
	eventDataHisto.setAddress("HISTO");
	eventDataHisto.setName("HISTO");

	eventDataHisto.add(eventDatahlink);
}

void ActionDiscovery::discoveredBloc(DevIO::kit::DiscoveredBloc& discoveredBloc, const std::string& objectGroupPrefix, USHORT usIOType, ULONG periodicity)
{
	discoveredBloc.setAddress(objectGroupPrefix);
	discoveredBloc[DEVIO_ID_PARAMETER_DESCRIPTION] = objectGroupPrefix;
	discoveredBloc.sHeaderIO.ulPeriodicity = periodicity;
	discoveredBloc.sHeaderIO.usIOType = usIOType;
	discoveredBloc.setParameters((usIOType == DEVIO_INPUT_OUTPUT) ? "-SINGLEWRITE" : "");
}
}}