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
   #pragma warning( disable : 4786 4275 )
#endif

#include "stdafx.h"
#include "ActionReadData.h"
#include "EventUnsollData.h"
#include "IncomingCallBack.h"

namespace DevIO { namespace DNP3IE {
ActionReadData::ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData(equipment, readWriteRequest)
{
}

ActionReadData::~ActionReadData()
{
}

std::string ActionReadData::traceName() const
{
	if (Interface::global().periodiqueRequests())
		return "subscribe data";

	return "reading static data";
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
	
	auto it = Interface::global().sessionMap().find(m_equipment.id.equipmentAddress);
	if (it == Interface::global().sessionMap().end())
	{
		setAllDataState(DEVIO_EQUIPMENT_DISCONNECTION);
		return Failed;
	}

	SessionStruct& sessionStruct = it->second;
	if (sessionStruct.session == TMWDEFS_NULL
		|| sessionStruct.session->online == TMWSESN_STAT_OFFLINE
		|| sessionStruct.session->online == TMWSESN_STAT_ERROR)
	{
		setAllDataState(DEVIO_EQUIPMENT_DISCONNECTION);
		return Failed;
	}

	if (Interface::global().periodiqueRequests())
	{
		std::string blocAddress((PSZ)m_readWriteRequest->aucBlocAddress);
		std::string blocParameters((PSZ)m_readWriteRequest->aucBlocParameters);
		size_t blocNo = EventUnsollData::registerBloc(m_readWriteRequest.data());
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

			registerData(dataAddress,
				blocAddress,
				(UINT)blocNo,
				type,
				usObjectType,
				usCmp,
				usLengthMax,
				object.sValue,
				it->second);
		}
	}
	else
	{
		mdnpbrm_readClass(&sessionStruct.request,
			TMWDEFS_NULL,
			DNPDEFS_QUAL_ALL_POINTS,
			0,
			TMWDEFS_TRUE,
			TMWDEFS_FALSE,
			TMWDEFS_FALSE,
			TMWDEFS_FALSE);
		return startSubAction(new ActionTimer(m_equipment, 1000, sessionStruct), this, &ActionReadData::subActionTimer);
	}

	setAllDataState(DEVIO_NO_BD_REFRESH);
	return Completed;
}

Action::Result ActionReadData::subActionTimer(Result subActionResult, ActionTimer& subAction)
{
	if (!checkEquipmentConnected() || subAction.sessionStruct().session == TMWDEFS_NULL)
	{
		setAllDataState(DEVIO_EQUIPMENT_DISCONNECTION);
		return Failed;
	}

	while (tmwdb_storeEntry(TMWDEFS_TRUE))
		;
	setAllDataState(DEVIO_NO_BD_REFRESH);
	return Completed;
}
void ActionReadData::registerData(const std::string& dataAddress, 
	const std::string& blocAddress,
	UINT blocNo, 
	USHORT type, 
	USHORT usObjectType, 
	USHORT index,
	USHORT usLengthMax,
	_DEVIO_VALUE sValue,
	SessionStruct& sessionStruct)
{
	registrationInfo  registrationInf;
	registrationInf.dataAddress = dataAddress;
	registrationInf.index = index;
	registrationInf.blocAddress = blocAddress;
	registrationInf.blocNo = blocNo;
	registrationInf.type = type;
	registrationInf.usObjectType = usObjectType;
	registrationInf.usLengthMax = usLengthMax;
	registrationInf.hHandle = m_readWriteRequest->sObject[index].hHandle;
	registrationInf.hBlocHandle = m_readWriteRequest->hBlocHandle;
	registrationInf.hEquipmentHandle = m_readWriteRequest->hEquipmentHandle;
	registrationInf.id = m_equipment.id;
	registrationInf.data = { (TMWTYPES_BOOL)sValue.b, (TMWDEFS_DPI_TYPE)sValue.by, (TMWTYPES_ULONG)sValue.l, (TMWSIM_DATA_TYPE)sValue.d };

	// data address : objectGroupPrefix[pointNumber]
	if (!dataPointNumber(dataAddress, registrationInf.objectGroup, registrationInf.pointNumber))
		return;
	
	registrationDataMap& registationData = sessionStruct.registrationData;
	iregistrationDataMap it = registationData.find(registrationInf.objectGroup);
	if (it != registationData.end())
	{
		std::map<USHORT, registrationInfo>& registrationDataItems = it->second;
		auto it1 = registrationDataItems.find(registrationInf.pointNumber);
		if (it1 != registrationDataItems.end())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n registerData Equipment(%s): [%s][%s] already registered") % m_equipment.id % dataAddress % blocAddress;
			return;
		}
		
		registrationDataItems.insert(pregistrationDataItems(registrationInf.pointNumber, registrationInf));
	}
	else
	{
		std::map<USHORT, registrationInfo> registrationDataItems;
		registrationDataItems.insert(pregistrationDataItems(registrationInf.pointNumber, registrationInf));
		registationData.insert(pregistrationDataMap(registrationInf.objectGroup, registrationDataItems));
		registrationDataItems.clear();
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n registerData Equipment(%s): [%s][%s] registred") % m_equipment.id % dataAddress % blocAddress;
}
}}
