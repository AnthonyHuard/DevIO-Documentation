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
   #pragma warning( disable : 4275 4503 4786)
#endif

#include "stdafx.h"
#include "ActionReadData.h"
#include "interface.h"

namespace DevIO { namespace EventHubIE {

// class ActionReadData
ActionReadData::ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
{
}

std::string ActionReadData::traceName() const
{
	return "register data";
}

Action::Result ActionReadData::start()
{
	if (!checkEquipmentConnected())
	{
		setAllDataState(DEVIO_EQUIPMENT_DISCONNECTION);
		return Failed;
	}

	if (m_readWriteRequest->sObject[0].usTypeIO != DEVIO_INPUT &&
		m_readWriteRequest->sObject[0].usTypeIO != DEVIO_INPUT_OUTPUT)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad IO Type for input") % m_equipment.id;
		setAllDataState(DEVIO_ILLEGAL);
		return Failed;
	}

	std::string blocParameters((PSZ)m_readWriteRequest->aucBlocParameters);
	std::string blocAddress((PSZ)m_readWriteRequest->aucBlocAddress);
	size_t blocNo = m_equipment.registerBloc(m_readWriteRequest.data());

	for (USHORT usCmp = 0; usCmp < m_readWriteRequest->usNumberOfData; ++usCmp)
	{
		DEVIO_SRV_OBJECT& object = m_readWriteRequest->sObject[usCmp];
		std::string dataAddress((PSZ)object.aucAddress);
		USHORT type = object.usType;
		USHORT usLengthMax = 0, usObjectType = DEVIO_MAX_OBJECTS;
		if (type == DEVIO_DATA_ARRAY || type == DEVIO_DATA_STRING)
		{
			usLengthMax = object.sValue.sBuffer.usLengthMax;
			usObjectType = object.sValue.sBuffer.usObjectType;
		}

		registerData(dataAddress, blocAddress, blocNo, type, usObjectType, usCmp, usLengthMax);
	}

	return Completed;
}

void ActionReadData::registerData(const std::string& dataAddress, const std::string& blocAddress, UINT blocNo, USHORT type, USHORT usObjectType, USHORT index, USHORT usLengthMax)
{
	Equipment::registrationInfo  registrationInfo;
	registrationInfo.dataAddress = dataAddress;
	registrationInfo.index = index;
	registrationInfo.blocAddress = blocAddress;
	registrationInfo.blocNo = blocNo;
	registrationInfo.type = type;
	registrationInfo.usObjectType = usObjectType;
	registrationInfo.usLengthMax = usLengthMax;
	registrationInfo.hHandle = m_readWriteRequest->sObject[index].hHandle;
	registrationInfo.hBlocHandle = m_readWriteRequest->hBlocHandle;
	registrationInfo.hEquipmentHandle = m_readWriteRequest->hEquipmentHandle;

	Equipment::iregistrationDataMap it = m_equipment.m_registrationDataMap.find(blocAddress);
	if (it != m_equipment.m_registrationDataMap.end())
	{
		 auto it1 = std::find_if(std::begin(it->second), std::end(it->second), [=] (Equipment::registrationInfo & item) { 
					return item.dataAddress == dataAddress;
					});
		if(it1 != std::end(it->second))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n registerData Equipment(%s): [%s][%s] already registered") % m_equipment.id %dataAddress %blocAddress;
			return;
		}

		it->second.push_back(registrationInfo);
	}
	else
	{
		Equipment::registrationDataList registrationDataList;
		registrationDataList.push_back(registrationInfo);
		m_equipment.m_registrationDataMap.insert(Equipment::registrationDataMap_pair(blocAddress, registrationDataList));
		registrationDataList.clear();
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n registerData Equipment(%s): [%s][%s] registred") % m_equipment.id %dataAddress %blocAddress;
}
}}