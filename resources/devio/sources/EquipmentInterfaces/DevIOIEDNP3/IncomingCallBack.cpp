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
//                     Copyright (C) TECHNILOG 2000-2023					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#include "stdafx.h"
#include "IncomingCallBack.h"
#include "EventUnsollData.h"
#include "EventConnect.h"

namespace DevIO { namespace DNP3IE {

const IncomingCallBack::mapOfObjectGroupEvent IncomingCallBack::objectGroupsEvent = {
		{ DNPDEFS_OBJ_2_BIN_CHNG_EVENTS,	DNPDEFS_OBJ_1_BIN_INPUTS },
		{ DNPDEFS_OBJ_3_DBL_INPUTS,			DNPDEFS_OBJ_4_DBL_CHNG_EVENTS },
		{ DNPDEFS_OBJ_11_BIN_OUT_EVENTS,	DNPDEFS_OBJ_10_BIN_OUTS  },
		{ DNPDEFS_OBJ_22_CNTR_EVENTS,		DNPDEFS_OBJ_20_RUNNING_CNTRS },
		{ DNPDEFS_OBJ_23_FCTR_EVENTS,		DNPDEFS_OBJ_21_FROZEN_CNTRS },
		{ DNPDEFS_OBJ_32_ANA_CHNG_EVENTS,	DNPDEFS_OBJ_30_ANA_INPUTS },
		{ DNPDEFS_OBJ_33_FRZN_ANA_EVENTS,	DNPDEFS_OBJ_31_FRZN_ANA_INPUTS },
		{ DNPDEFS_OBJ_42_ANA_OUT_EVENTS,	DNPDEFS_OBJ_40_ANA_OUT_STATUSES },
		{ DNPDEFS_OBJ_111_STRING_EVENTS,	DNPDEFS_OBJ_110_STRING_DATA },
		{ DNPDEFS_OBJ_115_EXT_STR_EVENTS,	DNPDEFS_OBJ_114_EXT_STR_DATA }
	};

std::string unsolBuffer(const std::vector<uint8_t> buffer)
{
	std::stringstream ss;
	ss << std::hex;

	size_t len = buffer.size();
	for (int i(0); i < len; ++i)
		ss << std::setw(2) << std::setfill('0') << (int)buffer[i];

	return ss.str();
}

std::string dnpchnlRespStatus(DNPCHNL_RESP_STATUS respStatus)
{
	std::string status = std::string();
	switch (respStatus)
	{
	case DNPCHNL_RESP_STATUS_SUCCESS:
		status = "DNPCHNL_RESP_STATUS_SUCCESS";
		break;
	case DNPCHNL_RESP_STATUS_INTERMEDIATE:
		status = "DNPCHNL_RESP_STATUS_INTERMEDIATE";
		break;
	case DNPCHNL_RESP_STATUS_TIMEOUT:
		status = "DNPCHNL_RESP_STATUS_TIMEOUT";
		break;
	case DNPCHNL_RESP_STATUS_FAILURE:
		status = "DNPCHNL_RESP_STATUS_FAILURE";
		break;
	case DNPCHNL_RESP_STATUS_MISMATCH:
		status = "DNPCHNL_RESP_STATUS_MISMATCH";
		break;
	case DNPCHNL_RESP_STATUS_STATUSCODE:
		status = "DNPCHNL_RESP_STATUS_STATUSCODE";
		break;
	case DNPCHNL_RESP_STATUS_IIN:
		status = "DNPCHNL_RESP_STATUS_IIN";
		break;
	default:
		break;
	}

	return status;
}

// TMWSESN_UNSOL_CALLBACK
void IncomingCallBack::unsolCallback(void* pCallbackParam, MDNPSESN_UNSOL_RESP_INFO* pResponse)
{
	TMWTARG_UNUSED_PARAM(pCallbackParam);
	TMWTARG_UNUSED_PARAM(pResponse);

	if (pResponse->pRxData == TMWDEFS_NULL)
		return;

	std::vector<unsigned char> buffer(pResponse->pRxData->pMsgBuf, pResponse->pRxData->pMsgBuf + pResponse->pRxData->msgLength);
	// Application Header, Unsolicited 
	// fb 82 90 00 33 02 07 01 cc 74 5f 0f 8e 01 04(objectGroup) 03(variation) 17(qualifier) 01 17(pointNumber) 01 00 00 (valeur)
	// fb DNPDEFS_AH_INDEX_APPL_CTRL -> FIR(1)& 0x80 FIN(1)& 0x40 CON(1)& 0x20 UNS(1)& 0x10 SEQ# 11& 0x0f
	// 82 DNPDEFS_FC_UNSOLICITED
	if (buffer[DNPDEFS_AH_INDEX_FUNC_CODE] != DNPDEFS_FC_UNSOLICITED)
		return;

	std::string equipmentAddress(static_cast<char*>(pCallbackParam));
	if (equipmentAddress.empty())
		return;

	auto it = Interface::global().sessionMap().find(equipmentAddress);
	if (it == Interface::global().sessionMap().end())
		return;

	if (it->second.session == TMWDEFS_NULL)
		return;

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nEquipment(%s): DNP3 session receiving unsolicited messages with status %s")
		% equipmentAddress
		% dnpchnlRespStatus(pResponse->status);

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find(it->second.equipmentId);
	if (equipment)
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nEquipment(%s): already connected") % equipment->id;
	else
	{
		equipment = Interface::global().equipments.findOrCreate(it->second.equipmentId);
		equipment->unsollicitedConnect();
	}	
}
// MDNPSESN_SA_CALLBACK
void IncomingCallBack::saCallBack(void* pCallbackParam, MDNPSESN_SA_RESP_INFO* pResponse)
{
	TMWTARG_UNUSED_PARAM(pCallbackParam);
	TMWTARG_UNUSED_PARAM(pResponse);

	std::string equipmentAddress(static_cast<char*>(pCallbackParam));
	if (equipmentAddress.empty())
		return;

	auto it = Interface::global().sessionMap().find(equipmentAddress);
	if (it == Interface::global().sessionMap().end())
		return;

	// Both devices also need to be provided with a pre-shared private Update Key.
	if (it->second.saInfo.updateKeyChangeSym)
	{
		// register a callback function to complete the remote update process
		it->second.SArequest.pUserCallbackParam = (void*)it->first.c_str();
		it->second.SArequest.pUserCallback = &SecureAuthentification::updateKeySymCallback;
		SecureAuthentification::symmetricUpdateKey(it->second, equipmentAddress);
	}	
	else
	{
		// register a callback function to complete the remote update process
		it->second.SArequest.pUserCallbackParam = (void*)it->first.c_str();
		it->second.SArequest.pUserCallback = &SecureAuthentification::updateKeyAsymCallback;
		SecureAuthentification::asymmetricUpdateKey(it->second, equipmentAddress);
	}
}
// MDNPSESN_UPDATE_CALLBACK
void IncomingCallBack::dataCallBack(void* pCallbackParam, TMWSIM_POINT* pPoint, TMWSIM_EVENT_TYPE type, DNPDEFS_OBJ_GROUP_ID objectGroup, TMWTYPES_USHORT pointNumber)
{
	try
	{
		// type values : TMWSIM_POINT_ADD, TMWSIM_POINT_UPDATE, TMWSIM_POINT_DELETE, TMWSIM_CLEAR_DATABASE
		if (type == TMWSIM_POINT_DELETE || type == TMWSIM_CLEAR_DATABASE)
			return;

		TMWTARG_UNUSED_PARAM(pCallbackParam);
		std::string equipmentAddress(static_cast<char*>(pCallbackParam));
		if (equipmentAddress.empty())
			return;

		auto it = Interface::global().sessionMap().find(equipmentAddress);
		if (it == Interface::global().sessionMap().end())
			return;

		if (it->second.session == TMWDEFS_NULL)
			return;

		if (pPoint->isEvent)
		{
			registrationInfo item;
			item.objectGroup = objectGroup;
			item.pointNumber = pointNumber;
			item.id = it->second.equipmentId;
			item.blocAddress = Interface::global().ihdc() ? "EVENT" : "STATIC";
			item.usState = DEVIO_OK;

			if (!dnp3ToDevIOWithNoRegistration(it->second.session, pPoint, item))
				return;

			Interface::global().queueDelayedWrite(Event::Ptr(new EventUnsollData(item, objectGroup, true)));
		}
		else if(Interface::global().periodiqueRequests())
		{
			std::map<DNPDEFS_OBJ_GROUP_ID, std::map<USHORT, registrationInfo>>& registrationData = it->second.registrationData;
			DNPDEFS_OBJ_GROUP_ID obj = objectGroup;
			auto ir = registrationData.find(obj);
			if (ir == registrationData.end())
				return;

			std::map<USHORT, registrationInfo>& registrationDataItems = ir->second;
			auto ii = registrationDataItems.find(pointNumber);
			if (ii == registrationDataItems.end())
				return;

			registrationInfo& item = ii->second;
			item.usState = DEVIO_OK;
			item.changed = false;

			if (item.type == DEVIO_DATA_ARRAY || item.type == DEVIO_DATA_STRING)
			{
				item.arrayMemory.reset(new BYTE[item.usLengthMax]);
				item.sValue.sBuffer.pvData = item.arrayMemory.get();
				memset(item.sValue.sBuffer.pvData, 0, item.usLengthMax);
			}

			if (!dnp3ToDevIO(it->second.session, pPoint, item))
				return;

			if (!item.changed)
				return;

			Interface::global().queueDelayedWrite(Event::Ptr(new EventUnsollData(item, objectGroup)));
		}
		else
		{
			TMWDEFS_CHANGE_REASON reason;
			if(!tmwsim_getChanged(pPoint, &reason))
				return;

			registrationInfo item;
			item.objectGroup = objectGroup;
			item.pointNumber = pointNumber;
			item.id = it->second.equipmentId;	
			item.blocAddress = "STATIC";
			item.usState = DEVIO_OK;
			item.changed = false;

			if (!dnp3ToDevIOWithNoRegistration(it->second.session, pPoint, item))
				return;

			Interface::global().queueDelayedWrite(Event::Ptr(new EventUnsollData(item, objectGroup)));
		}
	}
	catch (const std::exception& e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nException in data dataCallBack\n%s")
			% e.what();
	}
}
// TMWSESN_STAT_CALLBACK
void IncomingCallBack::statCallback(void* pCallbackParam, TMWSESN_STAT_EVENT eventType, void* pEventData)
{
	TMWTARG_UNUSED_PARAM(pCallbackParam);
	std::string equipmentAddress(static_cast<char*>(pCallbackParam));
	if (equipmentAddress.empty())
		return;

	auto it = Interface::global().sessionMap().find(equipmentAddress);
	if (it == Interface::global().sessionMap().end())
		return;

	if (eventType == TMWSESN_STAT_DNPLINKSTATUS_RECEIVED)
	{
#if TMWCNFG_SUPPORT_DIAG
		//Indicates a link status frame was received.
		TMWDIAG_MESSAGE((boost::format("Equipment(%1%):DNP3 session statCallback TMWSESN_STAT_DNPLINKSTATUS_RECEIVED")
			% it->second.equipmentId).str().c_str(), TMWDIAG_ID_TARGET);
#endif
		return;
	}

	if (eventType == TMWSESN_STAT_ASDU_RECEIVED)
	{
#if TMWCNFG_SUPPORT_DIAG
		TMWDIAG_MESSAGE((boost::format("Equipment(%1%):DNP3 session statCallback TMWSESN_STAT_ASDU_RECEIVED")
			% it->second.equipmentId).str().c_str(), TMWDIAG_ID_TARGET);
#endif
		return;
	}

	if (eventType == TMWSESN_STAT_ASDU_SENT)
	{
#if TMWCNFG_SUPPORT_DIAG
		TMWDIAG_MESSAGE((boost::format("Equipment(%1%):DNP3 session statCallback TMWSESN_STAT_ASDU_SENT")
			% it->second.equipmentId).str().c_str(), TMWDIAG_ID_TARGET);
#endif
		return;
	}

	if (eventType == TMWSESN_STAT_ONLINE)
	{
		Interface::global().eventManager.pushEvent(new EventCallbackConnect(it->second.equipmentId));
		return;
	}

	if (eventType == TMWSESN_STAT_OFFLINE)
	{
		EquipmentAutoErasePtr equipment = Interface::global().equipments.find(it->second.equipmentId);
		if (equipment)
		{
			if (equipment->dual())
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): DNP3 session statCallback OFFLINE  -> Dual End Point Connection")
					% it->second.equipmentId;
				return;
			}

			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): DNP3 session statCallback OFFLINE")
				% it->second.equipmentId;
			equipment->unsollicitedDisconnect();
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) not connected")
				% it->second.equipmentId;
		}
	}
}

bool IncomingCallBack::dnp3ToDevIOWithNoRegistration(TMWSESN* session, TMWSIM_POINT* pPoint, registrationInfo& item)
{
	if (session == TMWDEFS_NULL)
		return false;

	switch (item.objectGroup)
	{
		case DNPDEFS_OBJ_1_BIN_INPUTS:		//(Read Only).
		case DNPDEFS_OBJ_2_BIN_CHNG_EVENTS: // Reflected in object 1
		{
			std::ostringstream oss;
			oss << "BI[" << pPoint->pointNumber << "]";
			item.dataAddress = oss.str();
			item.type = DEVIO_DATA_BOOL;

			TMWTYPES_BOOL binaryValue = mdnpsim_binaryInputGetValue((void*)pPoint);
			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(item.type), item.sValue);
			item.usState = devioValue << binaryValue;
		}
		break;
		case DNPDEFS_OBJ_3_DBL_INPUTS: // Byte : TMWDEFS_DPI_INTERMEDIATE,TMWDEFS_DPI_OFF,TMWDEFS_DPI_ON,TMWDEFS_DPI_INDETERMINATE(Read Only).
		case DNPDEFS_OBJ_4_DBL_CHNG_EVENTS: // Reflected in object 3
		{
			std::ostringstream oss;
			oss << "DBI[" << pPoint->pointNumber << "]";
			item.dataAddress = oss.str();
			item.type = DEVIO_DATA_BYTE;

			TMWDEFS_DPI_TYPE doubleBinaryValue = (TMWDEFS_DPI_TYPE)mdnpsim_doubleInputGetValue((void*)pPoint);
			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(item.type), item.sValue);
			item.usState = devioValue << doubleBinaryValue;	
		}
		break;
		case DNPDEFS_OBJ_10_BIN_OUTS:		//(Read/Write).
		case DNPDEFS_OBJ_11_BIN_OUT_EVENTS: // Reflected in object 10
		case DNPDEFS_OBJ_12_BIN_OUT_CTRLS:  // Reflected in object 10
		case DNPDEFS_OBJ_13_BIN_CMD_EVENTS: // Reflected in object 10
		{
			std::ostringstream oss;
			oss << "BO[" << pPoint->pointNumber << "]";
			item.dataAddress = oss.str();
			item.type = DEVIO_DATA_BOOL;

			TMWTYPES_BOOL binaryValue = mdnpsim_binaryOutputGetValue((void*)pPoint);
			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(item.type), item.sValue);
			item.usState = devioValue << binaryValue;
		}
		break;
		case DNPDEFS_OBJ_20_RUNNING_CNTRS:	//(Read Only).
		case DNPDEFS_OBJ_22_CNTR_EVENTS:	// Reflected in object 20
		{
			std::ostringstream oss;
			oss << "BC[" << pPoint->pointNumber << "]";
			item.dataAddress = oss.str();
			item.type = DEVIO_DATA_ULONG;

			TMWTYPES_ULONG counterValue = mdnpsim_binaryCounterGetValue((void*)pPoint);
			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(item.type), item.sValue);
			item.usState = devioValue << counterValue;
		}
		break;
		case DNPDEFS_OBJ_21_FROZEN_CNTRS:	//(Read Only).
		case DNPDEFS_OBJ_23_FCTR_EVENTS:	// Reflected in object 21
		{
			std::ostringstream oss;
			oss << "FC[" << pPoint->pointNumber << "]";
			item.dataAddress = oss.str();
			item.type = DEVIO_DATA_ULONG;

			TMWTYPES_ULONG counterValue = mdnpsim_frozenCounterGetValue((void*)pPoint);
			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(item.type), item.sValue);
			item.usState = devioValue << counterValue;
		}
		break;
		case DNPDEFS_OBJ_30_ANA_INPUTS:		//(Read Only).
		case DNPDEFS_OBJ_32_ANA_CHNG_EVENTS:// Reflected in object 30
		{
			std::ostringstream oss;
			oss << "AI[" << pPoint->pointNumber << "]";
			item.dataAddress = oss.str();
			item.type = DEVIO_DATA_DOUBLE;

			TMWSIM_DATA_TYPE analogValue = mdnpsim_analogInputGetValue((void*)pPoint);
			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(item.type), item.sValue);
			item.usState = devioValue << analogValue;
		}
		break;
		case DNPDEFS_OBJ_31_FRZN_ANA_INPUTS: //(Read Only).
		case DNPDEFS_OBJ_33_FRZN_ANA_EVENTS:
		{
			std::ostringstream oss;
			oss << "FAI[" << pPoint->pointNumber << "]";
			item.dataAddress = oss.str();
			item.type = DEVIO_DATA_DOUBLE;

			TMWSIM_DATA_TYPE analogValue = mdnpsim_frozenAnalogInputGetValue((void*)pPoint);
			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(item.type), item.sValue);
			item.usState = devioValue << analogValue;
		}
		break;
		case DNPDEFS_OBJ_40_ANA_OUT_STATUSES: //(Read/Write).
		case DNPDEFS_OBJ_41_ANA_OUT_CTRLS:	// Reflected in object 40
		case DNPDEFS_OBJ_42_ANA_OUT_EVENTS: // Reflected in object 40
		case DNPDEFS_OBJ_43_ANA_CMD_EVENTS: // Reflected in object 40
		{
			std::ostringstream oss;
			oss << "AO[" << pPoint->pointNumber << "]";
			item.dataAddress = oss.str();
			item.type = DEVIO_DATA_FLOAT;

			TMWSIM_DATA_TYPE analogValue = mdnpsim_analogOutputGetValue((void*)pPoint);
			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(item.type), item.sValue);
			item.usState = devioValue << analogValue;
		}
		break;
		case DNPDEFS_OBJ_110_STRING_DATA: //(Read/Write)
		case DNPDEFS_OBJ_111_STRING_EVENTS: // Reflected in object 110
		{
			unsigned char buffer[DNPDEFS_MAX_STRING_LENGTH + 1];
			unsigned char length;
			tmwsim_getStringValue(pPoint, DNPDEFS_MAX_STRING_LENGTH, buffer, &length);
			buffer[length] = '\0';
			std::string string_value = std::string(reinterpret_cast<char*>(buffer));
			if (string_value.length() != 0)
			{
				std::ostringstream oss;
				oss << "STR[" << pPoint->pointNumber << "]";
				item.dataAddress = oss.str();
				item.type = DEVIO_DATA_STRING;

				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(item.type), item.sValue);
				devioValue.value().sBuffer.usObjectType = item.usObjectType;
				devioValue.value().sBuffer.usLength = 0;
				devioValue.value().sBuffer.usLengthMax = item.usLengthMax;
				item.usState = devioValue << string_value;
			}
		}
		break;
		// extended strings are in same list as strings.
		case DNPDEFS_OBJ_114_EXT_STR_DATA: //(Read Only).
		case DNPDEFS_OBJ_115_EXT_STR_EVENTS: // Reflected in object 114
		{
			unsigned char buffer[DNPDEFS_MAX_STRING_LENGTH + 1];
			unsigned short length;
			tmwsim_getExtStringValue(pPoint, DNPCNFG_MAX_EXT_STRING_LENGTH, buffer, &length);
			buffer[length] = '\0';
			std::string string_value = std::string(reinterpret_cast<char*>(buffer));
			if (string_value.length() != 0)
			{
				std::ostringstream oss;
				oss << "STR[" << pPoint->pointNumber << "]";
				item.dataAddress = oss.str();
				item.type = DEVIO_DATA_STRING;

				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(item.type), item.sValue);
				devioValue.value().sBuffer.usObjectType = item.usObjectType;
				devioValue.value().sBuffer.usLength = 0;
				devioValue.value().sBuffer.usLengthMax = item.usLengthMax;
				item.usState = devioValue << string_value;
			}
		}
		break;
		default:
			return false;
		}

	dnp3Timestamp(pPoint, item);
	return true;
}

bool IncomingCallBack::dnp3ToDevIO(TMWSESN* session, TMWSIM_POINT* pPoint, registrationInfo& item)
{
	if (session == TMWDEFS_NULL)
		return false;

	DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(item.type), item.sValue);
	switch (item.objectGroup)
	{
		case DNPDEFS_OBJ_1_BIN_INPUTS:		//(Read Only).
		case DNPDEFS_OBJ_2_BIN_CHNG_EVENTS: // Reflected in object 1
			{
				TMWTYPES_BOOL binaryValue = mdnpsim_binaryInputGetValue((void*)pPoint);
				if (item.data.binaryLastReportedValue != binaryValue)
				{
					item.usState = devioValue << binaryValue;
					item.data.binaryLastReportedValue = binaryValue;
					item.changed = true;
				}
			}
			break;
		case DNPDEFS_OBJ_3_DBL_INPUTS: // Byte : TMWDEFS_DPI_INTERMEDIATE,TMWDEFS_DPI_OFF,TMWDEFS_DPI_ON,TMWDEFS_DPI_INDETERMINATE(Read Only).
		case DNPDEFS_OBJ_4_DBL_CHNG_EVENTS: // Reflected in object 3
			{
				TMWDEFS_DPI_TYPE doubleBinaryValue = (TMWDEFS_DPI_TYPE)mdnpsim_doubleInputGetValue((void*)pPoint);
				if (item.data.doubleBinaryLastReportedValue != doubleBinaryValue)
				{
					item.usState = devioValue << doubleBinaryValue;
					item.data.doubleBinaryLastReportedValue = doubleBinaryValue;
					item.changed = true;
				}
			}
			break;
		case DNPDEFS_OBJ_10_BIN_OUTS:		//(Read/Write).
		case DNPDEFS_OBJ_11_BIN_OUT_EVENTS: // Reflected in object 10
		case DNPDEFS_OBJ_12_BIN_OUT_CTRLS:  // Reflected in object 10
		case DNPDEFS_OBJ_13_BIN_CMD_EVENTS: // Reflected in object 10
			{
				TMWTYPES_BOOL binaryValue = mdnpsim_binaryOutputGetValue((void*)pPoint);
				if (item.data.binaryLastReportedValue != binaryValue)
				{
					item.usState = devioValue << binaryValue;
					item.data.binaryLastReportedValue = binaryValue;
					item.changed = true;
				}
			}
			break;
		case DNPDEFS_OBJ_20_RUNNING_CNTRS:	//(Read Only).
		case DNPDEFS_OBJ_22_CNTR_EVENTS:	// Reflected in object 20
			{
				TMWTYPES_ULONG counterValue = mdnpsim_binaryCounterGetValue((void*)pPoint);
				if (item.data.counterLastReportedValue != counterValue)
				{
					item.usState = devioValue << counterValue;
					item.data.counterLastReportedValue = counterValue;
					item.changed = true;
				}
			}
			break;
		case DNPDEFS_OBJ_21_FROZEN_CNTRS:	//(Read Only).
		case DNPDEFS_OBJ_23_FCTR_EVENTS:	// Reflected in object 21
			{
				TMWTYPES_ULONG counterValue = mdnpsim_frozenCounterGetValue((void*)pPoint);
				if (item.data.counterLastReportedValue != counterValue)
				{
					item.usState = devioValue << counterValue;
					item.data.counterLastReportedValue = counterValue;
					item.changed = true;
				}
			}
			break;
		case DNPDEFS_OBJ_30_ANA_INPUTS:		//(Read Only).
		case DNPDEFS_OBJ_32_ANA_CHNG_EVENTS:// Reflected in object 30
			{
				TMWSIM_DATA_TYPE analogValue = mdnpsim_analogInputGetValue((void*)pPoint);
				if (item.data.analogLastReportedValue != analogValue)
				{
					item.usState = devioValue << analogValue;
					item.data.analogLastReportedValue = analogValue;
					item.changed = true;
				}
			}
			break;
		case DNPDEFS_OBJ_31_FRZN_ANA_INPUTS: //(Read Only).
		case DNPDEFS_OBJ_33_FRZN_ANA_EVENTS:
			{
				TMWSIM_DATA_TYPE analogValue = mdnpsim_frozenAnalogInputGetValue((void*)pPoint);
				if (item.data.analogLastReportedValue != analogValue)
				{
					item.usState = devioValue << analogValue;
					item.data.analogLastReportedValue = analogValue;
					item.changed = true;
				}
			}
			break;
		case DNPDEFS_OBJ_40_ANA_OUT_STATUSES: //(Read/Write).
		case DNPDEFS_OBJ_41_ANA_OUT_CTRLS:	// Reflected in object 40
		case DNPDEFS_OBJ_42_ANA_OUT_EVENTS: // Reflected in object 40
		case DNPDEFS_OBJ_43_ANA_CMD_EVENTS: // Reflected in object 40
			{
				TMWSIM_DATA_TYPE analogValue = mdnpsim_analogOutputGetValue((void*)pPoint);
				if (item.data.analogLastReportedValue != analogValue)
				{
					item.usState = devioValue << analogValue;
					item.data.analogLastReportedValue = analogValue;
					item.changed = true;
				}
			}
			break;
		case DNPDEFS_OBJ_110_STRING_DATA: //(Read/Write)
		case DNPDEFS_OBJ_111_STRING_EVENTS: // Reflected in object 110
			{
				unsigned char buffer[DNPDEFS_MAX_STRING_LENGTH + 1];
				unsigned char length;
				tmwsim_getStringValue(pPoint, DNPDEFS_MAX_STRING_LENGTH, buffer, &length);
				buffer[length] = '\0';
				std::string string_value = std::string(reinterpret_cast<char*>(buffer));
				if (string_value.length() != 0)
				{
					devioValue.value().sBuffer.usObjectType = item.usObjectType;
					devioValue.value().sBuffer.usLength = 0;
					devioValue.value().sBuffer.usLengthMax = item.usLengthMax;
					devioValue << string_value;
				}
				item.changed = true;
			}
			break;
		// extended strings are in same list as strings.
		case DNPDEFS_OBJ_114_EXT_STR_DATA: //(Read Only).
		case DNPDEFS_OBJ_115_EXT_STR_EVENTS: // Reflected in object 114
			{
				unsigned char buffer[DNPDEFS_MAX_STRING_LENGTH + 1];
				unsigned short length;
				tmwsim_getExtStringValue(pPoint, DNPCNFG_MAX_EXT_STRING_LENGTH, buffer, &length);
				buffer[length] = '\0';
				std::string string_value = std::string(reinterpret_cast<char*>(buffer));
				if (string_value.length() != 0)
				{
					devioValue.value().sBuffer.usObjectType = item.usObjectType;
					devioValue.value().sBuffer.usLength = 0;
					devioValue.value().sBuffer.usLengthMax = item.usLengthMax;
					devioValue << string_value;
				}
				item.changed = true;
			}
		break;
		default:
			return false;
	}

	dnp3Timestamp(pPoint, item);
	return true;
}

void IncomingCallBack::dnp3Timestamp(TMWSIM_POINT* point, registrationInfo& item)
{
	struct tm Tm;
	TMWDTIME timeStamp = point->timeStamp;
	Tm.tm_year = timeStamp.year - 1900;
	Tm.tm_mon = timeStamp.month - 1;
	Tm.tm_mday = timeStamp.dayOfMonth;
	Tm.tm_hour = timeStamp.hour;
	Tm.tm_min = timeStamp.minutes;
	Tm.tm_sec = timeStamp.mSecsAndSecs / 1000;
	Tm.tm_isdst = -1;
	item.sTime.ulTimeT = (ULONG)mktime(&Tm);
	item.sTime.usMs = timeStamp.mSecsAndSecs % 1000;
}
}}