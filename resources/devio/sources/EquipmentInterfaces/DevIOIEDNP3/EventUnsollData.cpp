//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2021					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#include "stdafx.h"
#include "EventUnsollData.h"

namespace DevIO { namespace DNP3IE {

BlocDescList EventUnsollData::m_blocList;
DevIOMutex EventUnsollData::m_blocListMutex;

// class EventUnsollData
EventUnsollData::EventUnsollData(registrationInfo item, DNPDEFS_OBJ_GROUP_ID objectGroup, bool isEvent)
	: m_item(item)
	, m_objectGroup(objectGroup)
	, m_isEvent(isEvent)
{
}

std::string groupString(
	TMWTYPES_UCHAR group)
{
	switch (group)
	{
	case DNPDEFS_OBJ_0_DEVICE_ATTRIBUTES:   return("Device Attribute");
	case DNPDEFS_OBJ_1_BIN_INPUTS:          return("Binary Input");
	case DNPDEFS_OBJ_2_BIN_CHNG_EVENTS:     return("Binary Input Change");
	case DNPDEFS_OBJ_3_DBL_INPUTS:          return("Double Bit Input");
	case DNPDEFS_OBJ_4_DBL_CHNG_EVENTS:     return("Double Bit Input Change");
	case DNPDEFS_OBJ_10_BIN_OUT_STATUSES:   return("Binary Output");
	case DNPDEFS_OBJ_11_BIN_OUT_EVENTS:     return("Binary Output Event");
	case DNPDEFS_OBJ_13_BIN_CMD_EVENTS:     return("Binary Output Command Event");
	case DNPDEFS_OBJ_12_BIN_OUT_CTRLS:      return("Control Relay Output Block");
	case DNPDEFS_OBJ_20_RUNNING_CNTRS:      return("Binary Counter");
	case DNPDEFS_OBJ_21_FROZEN_CNTRS:       return("Frozen Counter");
	case DNPDEFS_OBJ_22_CNTR_EVENTS:        return("Counter Change Event");
	case DNPDEFS_OBJ_23_FCTR_EVENTS:        return("Frozen Counter Event");
	case DNPDEFS_OBJ_30_ANA_INPUTS:         return("Analog Input");
	case DNPDEFS_OBJ_31_FRZN_ANA_INPUTS:    return("Frozen Analog Input");
	case DNPDEFS_OBJ_32_ANA_CHNG_EVENTS:    return("Analog Change Event");
	case DNPDEFS_OBJ_33_FRZN_ANA_EVENTS:    return("Frozen Analog Event");
	case DNPDEFS_OBJ_34_ANA_INPUT_DBANDS:   return("Analog Input Deadband");
	case DNPDEFS_OBJ_40_ANA_OUT_STATUSES:   return("Analog Output");
	case DNPDEFS_OBJ_41_ANA_OUT_CTRLS:      return("Analog Output Block");
	case DNPDEFS_OBJ_42_ANA_OUT_EVENTS:     return("Analog Output Event");
	case DNPDEFS_OBJ_43_ANA_CMD_EVENTS:     return("Analog Output Command Event");
	case DNPDEFS_OBJ_50_TIME_AND_DATE:      return("Time and Date");
	case DNPDEFS_OBJ_51_TIME_DATE_CTO:      return("Common Time of Occurrence");
	case DNPDEFS_OBJ_52_TIME_DELAY:         return("Time Delay");
	case DNPDEFS_OBJ_60_CLASS_SCANS:        return("Class Data");
	case DNPDEFS_OBJ_70_FILE_IDENTIFIER:    return("File Identifier");
	case DNPDEFS_OBJ_80_IIN_BITS:           return("Internal Indications");
	case DNPDEFS_OBJ_85_DATASET_PROTO:      return("Data Set Prototype");
	case DNPDEFS_OBJ_86_DATASET_DESCR:      return("Data Set Descriptor");
	case DNPDEFS_OBJ_87_DATASET_VALUE:      return("Data Set Present Value");
	case DNPDEFS_OBJ_88_DATASET_EVENTS:     return("Data Set Snapshot Event");
	case DNPDEFS_OBJ_91_ACTIVATE_STATUS:    return("Activate Config Status");
	case DNPDEFS_OBJ_110_STRING_DATA:       return("Octet String Object");
	case DNPDEFS_OBJ_111_STRING_EVENTS:     return("Octet String Event Object");
	case DNPDEFS_OBJ_112_VTERM_OUTPUT:      return("Virtual Terminal Output Block");
	case DNPDEFS_OBJ_113_VTERM_EVENTS:      return("Virtual Terminal Event Data");
	case DNPDEFS_OBJ_114_EXT_STR_DATA:      return("Extended Octet String Object");
	case DNPDEFS_OBJ_115_EXT_STR_EVENTS:    return("Extended Octet String Event Object");
	case DNPDEFS_OBJ_120_AUTHENTICATION:    return("Authentication");
	case DNPDEFS_OBJ_121_AUTHSECSTATS:      return("Authentication Security Statistics");
	case DNPDEFS_OBJ_122_AUTHSTATEVENTS:    return("Authentication Security Statistics Event");

	default:                                return("Unknown");
	}
}
void EventUnsollData::process()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n EventCallbackUnsollDataChange :: Processing EventCallbackUnsollDataChange objectGroup(%s) pointNumber(%d)")
		% groupString(m_objectGroup) %m_item.pointNumber;

	if(m_isEvent)
		unsollicitedHisto(m_item);
	else if(Interface::global().periodiqueRequests())
		unsollicitedRead(m_item);
	else
		unsollicitedReadWithNoRegistration(m_item);
}

void EventUnsollData::unsollicitedHisto(registrationInfo& item)
{
	std::unique_ptr<DEVIO_SRV_HISTORICAL> pHistoReq((PDEVIO_SRV_HISTORICAL)new char[sizeof(DEVIO_SRV_HISTORICAL) + sizeof(DEVIO_SRV_OBJECT)]);
	DEVIO_SRV_HISTORICAL& historicalRequest = *pHistoReq;
	memset(&historicalRequest, 0, sizeof(historicalRequest));
	historicalRequest.hEquipmentHandle = DEVIO_NO_HANDLE;
	historicalRequest.hHandle = DEVIO_NO_HANDLE;

	item.id.equipmentAddress.copy((PSZ)historicalRequest.aucEquipmentAddress, min(item.id.equipmentAddress.length(), DEVIO_LEN_ADDRESS_EQUIPMENT));
	strcpy((PSZ)historicalRequest.sHistorical.aucDirFileEquipment, "HISTO");
	strcpy((PSZ)historicalRequest.aucBlocAddress, item.blocAddress.c_str());

	HANDLE historicalHandle;
	historicalRequest.usNumberOfData = 1;
	DevIOStartHistoricalRecord(&historicalRequest, &historicalHandle);

	DEVIO_SRV_OBJECT& object = historicalRequest.sObject[0];
	strcpy((PSZ)object.aucAddress, item.dataAddress.c_str());
	object.hHandle = DEVIO_NO_HANDLE;
	object.usType = item.type;
	
	_DEVIO_HISTO_RECORD devioHistoRecord;
	memset(&devioHistoRecord, 0, sizeof(devioHistoRecord));
	devioHistoRecord.usState = DEVIO_OK;
	strcpy((PSZ)devioHistoRecord.aucBlocAddress, item.blocAddress.c_str());
	strcpy(reinterpret_cast<char*>(devioHistoRecord.aucDataAddress), item.dataAddress.c_str());
	devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
	devioHistoRecord.usObjectType = item.type;
	devioHistoRecord.usState = item.usState;
	devioHistoRecord.sValue = item.sValue;
	devioHistoRecord.sTime = item.sTime;

	DevIOSetHistoricalRecord(historicalHandle, devioHistoRecord);
	DevIOStopHistoricalRecord(historicalHandle, DEVIO_OK);
}

void EventUnsollData::unsollicitedReadWithNoRegistration(registrationInfo& item)
{
	ULONG usLen = sizeof(DEVIO_SRV_READ);
	DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead((PDEVIO_SRV_READ)DevIOMemAlloc(usLen));
	memset(pSrvRead.get(), 0, usLen);
	PCHAR pvData = (PCHAR)pSrvRead.get() + sizeof(DEVIO_SRV_READ);

	pSrvRead->sHeader.usAcces = DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment = DEVIO_OK;
	pSrvRead->hEquipmentHandle = DEVIO_NO_HANDLE;
	pSrvRead->hBlocHandle = DEVIO_NO_HANDLE;
	pSrvRead->sHeader.sPassport.ulNumBloc = DEVIO_UNSIGNIFIANT;
	pSrvRead->usBlocTypeIO = DEVIO_INPUT_OUTPUT;
	pSrvRead->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
	pSrvRead->usNumberOfData = 1;
	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), item.id.equipmentAddress.c_str());
	strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), item.blocAddress.c_str());

	USHORT devioTypeIO = DEVIO_INPUT_OUTPUT;

	DEVIO_SRV_OBJECT& object = pSrvRead->sObject[0];
	strcpy(reinterpret_cast<char*>(object.aucAddress), item.dataAddress.c_str());
	object.usType = item.type;
	object.usTypeIO = devioTypeIO;
	object.sTime = item.sTime;
	object.usState = item.usState;
	object.hHandle = DEVIO_NO_HANDLE;
	object.sValue = item.sValue;

	DevIOReqSendL((PSZ)Interface::global().serverName().c_str(),
		DEVIO_RID_UNSOLLICITED_READ,
		pSrvRead.get(),
		usLen,
		DEVIO_PRIORITY_MIDLE_HIGHT);

	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());
}

void EventUnsollData::unsollicitedRead(registrationInfo& item)
{
	try
	{
		int usCmp = 0;
		BlocPtr bloc;
		{
			DevIOScopedLock sl(Interface::m_allBlocListMutex);
			bloc = Interface::m_allBlocList[item.id][item.blocNo];
		}

		BlocDescPtr blocDesc;
		if (bloc.get() == 0)
		{
			DevIOScopedLock sl(m_blocListMutex);
			blocDesc = m_blocList[item.blocNo];
		}

		if (bloc.get() == 0 && blocDesc.get() != 0)
		{
			bloc.reset(new Bloc);
			bloc->request.reset(reinterpret_cast<PDEVIO_SRV_READ>(new char[sizeof(DEVIO_SRV_READ) + (blocDesc->numberOfData - 1) * sizeof(DEVIO_SRV_OBJECT) + blocDesc->additionalLength]));
			memset(bloc->request.get(), 0, sizeof(DEVIO_SRV_READ)); // header only
			bloc->currentAdditionalLength = 0;
			bloc->blocDesc = blocDesc;

			ReadRequestPtr pSrvRead = bloc->request;
			pSrvRead->sHeader.usAcces = DEVIO_ASYNCHRONE;
			pSrvRead->sHeader.sStatus.usEquipment = DEVIO_OK;
			pSrvRead->hEquipmentHandle = item.hEquipmentHandle;
			pSrvRead->hBlocHandle = item.hBlocHandle;
			pSrvRead->sHeader.sPassport.ulNumBloc = DEVIO_UNSIGNIFIANT;
			pSrvRead->usBlocTypeIO = DEVIO_INPUT_OUTPUT;
			pSrvRead->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;

			strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), item.id.equipmentAddress.c_str());
			strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentCallAddress), item.id.equipmentCallAddress.c_str());
			strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), item.blocAddress.c_str());

			DevIOScopedLock sl(Interface::m_allBlocListMutex);
			Interface::m_allBlocList[item.id][item.blocNo] = bloc;

		}

		if (bloc.get() == 0)
		{
			ULONG usLen = 0;
			ULONG usPvDataPos = 0;

			if (item.type == DEVIO_DATA_ARRAY || item.type == DEVIO_DATA_STRING)
			{
				if (item.sValue.sBuffer.usLength != 0 && item.sValue.sBuffer.usLength <= item.sValue.sBuffer.usLengthMax)
				{
					usLen = sizeof(DEVIO_SRV_READ) + item.sValue.sBuffer.usLengthMax;
					usPvDataPos = sizeof(DEVIO_SRV_READ);
				}
				else
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nUnsollicitedRead :: Size Error !!");
					return;
				}

			}
			else
				usLen = sizeof(DEVIO_SRV_READ);

			DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead;
			pSrvRead.reset((PDEVIO_SRV_READ)DevIOMemAlloc(usLen));
			memset(pSrvRead.get(), 0, usLen);

			pSrvRead->sHeader.usAcces = DEVIO_ASYNCHRONE;
			pSrvRead->sHeader.sStatus.usEquipment = DEVIO_OK;
			pSrvRead->hEquipmentHandle = item.hEquipmentHandle;
			pSrvRead->hBlocHandle = item.hBlocHandle;
			pSrvRead->sHeader.sPassport.ulNumBloc = DEVIO_UNSIGNIFIANT;
			pSrvRead->usBlocTypeIO = DEVIO_INPUT_OUTPUT;
			pSrvRead->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;

			pSrvRead->usNumberOfData = 1;

			strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), item.id.equipmentAddress.c_str());
			strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentCallAddress), item.id.equipmentCallAddress.c_str());
			strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), item.blocAddress.c_str());

			DEVIO_SRV_OBJECT& object = pSrvRead->sObject[usCmp];
			usPvDataPos = 0;
			if (setObjectValue(object, item, (PCHAR)(pSrvRead.get() + 1), usPvDataPos))
			{
				DevIOReqSendL((char*)Interface::global().serverName().c_str(),
					DEVIO_RID_UNSOLLICITED_READ,
					pSrvRead.get(),
					usLen,
					DEVIO_PRIORITY_MIDLE_HIGHT);

				DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());
			}

			return;
		}

		DEVIO_SRV_READ& request = *bloc->request;
		DataPresence::iterator already = bloc->presence.find(item.index);
		if (already != bloc->presence.end())
		{
			while (!readBloc(bloc))
			{
				DevIOScopedLock sl(m_blocListMutex);
				blocDesc = m_blocList[item.blocNo];
				if (blocDesc.get() == 0)
					break;
			}
		}

		usCmp = request.usNumberOfData;
		DEVIO_SRV_OBJECT& object = request.sObject[usCmp];

		bool first = true;
		while (blocDesc.get() == 0)
		{
			blocDesc = bloc->blocDesc.lock();
			if (blocDesc.get() == 0 && first)
			{
				DevIOScopedLock sl(m_blocListMutex);
				bloc->blocDesc = m_blocList[item.blocNo];
				first = false;
			}
			else if (!first)
				break;
		}

		if (blocDesc.get() != 0 && setObjectValue(object, item, (PCHAR)&request.sObject[blocDesc->numberOfData], bloc->currentAdditionalLength))
		{
			bloc->presence.insert(item.index);
			request.usNumberOfData += 1;
		}
	}
	catch (...)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nUnsollicitedRead :: Erreur !!");
	}
}

bool EventUnsollData::setObjectValue(DEVIO_SRV_OBJECT& object, registrationInfo& item, PCHAR requestTail, ULONG& currentAdditionalLength)
{
	USHORT devioTypeIO = DEVIO_INPUT_OUTPUT;

	memset(&object, 0, sizeof(DEVIO_SRV_OBJECT));
	strcpy(reinterpret_cast<char*>(object.aucAddress), item.dataAddress.c_str());
	object.usType = item.type;
	object.usTypeIO = devioTypeIO;
	object.sTime = item.sTime;
	object.usState = item.usState;
	object.hHandle = item.hHandle;

	if (object.usType == DEVIO_DATA_ARRAY)
	{
		USHORT typeObject = item.sValue.sBuffer.usObjectType;

		switch (typeObject)
		{
		case DEVIO_DATA_BYTE:
		case DEVIO_DATA_UCHAR:
		case DEVIO_DATA_CHAR:
		case DEVIO_DATA_USHORT:
		case DEVIO_DATA_SHORT:
		case DEVIO_DATA_UINT:
		case DEVIO_DATA_BOOL:
		case DEVIO_DATA_INT:
		case DEVIO_DATA_ULONG:
		case DEVIO_DATA_LONG:
		case DEVIO_DATA_FLOAT:
		case DEVIO_DATA_DOUBLE:
			setPvData(object, requestTail + currentAdditionalLength);
			currentAdditionalLength += object.sValue.sBuffer.usLengthMax;
			break;

		default:
			break;
		}
	}
	else if (object.usType == DEVIO_DATA_STRING)
	{
		USHORT typeObject = item.sValue.sBuffer.usObjectType;
		switch (typeObject)
		{
		case DEVIO_DATA_USHORT:
			setPvData(object, requestTail + currentAdditionalLength);
			currentAdditionalLength += object.sValue.sBuffer.usLengthMax;
			break;

		default:
			break;
		}
	}
	else
	{
		object.sValue = item.sValue;
	}

	return true;
}

void EventUnsollData::setPvData(DEVIO_SRV_OBJECT& object, PCHAR data)
{
	object.sValue.sBuffer.usObjectType = m_item.sValue.sBuffer.usObjectType;
	object.sValue.sBuffer.usLengthMax = m_item.sValue.sBuffer.usLengthMax;
	object.sValue.sBuffer.usLength = m_item.sValue.sBuffer.usLength;
	object.sValue.sBuffer.pvData = data;
	memcpy(object.sValue.sBuffer.pvData, m_item.sValue.sBuffer.pvData, object.sValue.sBuffer.usLength);
}

size_t EventUnsollData::registerBloc(PDEVIO_SRV_READ readRequest)
{
	BlocDescPtr bloc(new BlocDesc);
	bloc->numberOfData = readRequest->usNumberOfData;
	bloc->additionalLength = 0;
	for (USHORT usCmp = 0; usCmp < readRequest->usNumberOfData; ++usCmp)
	{
		if (readRequest->sObject[usCmp].usType == DEVIO_DATA_STRING || readRequest->sObject[usCmp].usType == DEVIO_DATA_ARRAY)
			bloc->additionalLength += readRequest->sObject[usCmp].sValue.sBuffer.usLengthMax;
	}

	DevIOScopedLock sl(m_blocListMutex);

	size_t blocNo = m_blocList.size();
	m_blocList.push_back(bloc);

	return blocNo;
}

bool EventUnsollData::readBloc(BlocPtr bloc)
{
	BlocDescPtr blocDesc = bloc->blocDesc.lock();
	if (blocDesc.get() == 0)
		return false;

	DEVIO_SRV_READ& request = *bloc->request;
	ULONG ulLength0 = sizeof(DEVIO_SRV_READ) + (blocDesc->numberOfData - 1) * sizeof(DEVIO_SRV_OBJECT);
	ULONG ulLength = sizeof(DEVIO_SRV_READ) + (request.usNumberOfData - 1) * sizeof(DEVIO_SRV_OBJECT);
	memmove((PCHAR)(&request) + ulLength, (PCHAR)(&request) + ulLength0, bloc->currentAdditionalLength);
	ulLength += bloc->currentAdditionalLength;

	DevIOReqSendL((char*)Interface::global().serverName().c_str(),
		DEVIO_RID_UNSOLLICITED_READ,
		&request,
		ulLength,
		DEVIO_PRIORITY_MIDLE_HIGHT);

	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, &request);

	request.usNumberOfData = 0;
	bloc->currentAdditionalLength = 0;
	bloc->presence.clear();

	return true;
}
}}