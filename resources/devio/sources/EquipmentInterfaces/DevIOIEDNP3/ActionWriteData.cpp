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
#include "Equipment.h"
#include "ActionWriteData.h"

namespace DevIO { namespace DNP3IE {
// class ActionWriteData
ActionWriteData::ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData(equipment, readWriteRequest)
	, m_commandQualifier(DNPDEFS_QUAL_8BIT_INDEX)
{
}

std::string ActionWriteData::traceName() const
{
	return "writing data";
}

Action::Result ActionWriteData::start()
{
	if (!checkEquipmentConnected())
	{
		setAllDataState(DEVIO_EQUIPMENT_DISCONNECTION);
		return Failed;
	}

	if (!m_readWriteRequest->usNumberOfData)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): No Data") % m_equipment.id;
		setAllDataState(DEVIO_ILLEGAL);
		return Failed;
	}

	if (m_readWriteRequest->sHeader.usAcces == DEVIO_PERIODIC &&
		m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT_OUTPUT)
	{
		// Un input/output périodique ne fait que du read
		setAllDataState(DEVIO_NO_BD_REFRESH);
		return Completed;
	}

	if (m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad IO Type for output")
			% m_equipment.id;
		setAllDataState(DEVIO_ILLEGAL);
		return Failed;
	}

	std::string equipmentAddress(m_equipment.id.equipmentAddress);
	std::string blocAddress((PSZ)m_readWriteRequest->aucBlocAddress);
	for (USHORT usCmp = 0; usCmp < m_readWriteRequest->usNumberOfData; ++usCmp)
	{
		DEVIO_SRV_OBJECT& object = m_readWriteRequest->sObject[usCmp];
		std::string dataAddress((PSZ)object.aucAddress);

		DNPDEFS_OBJ_GROUP_ID objectGroup;
		USHORT pointNumber;
		if (dataPointNumber(dataAddress, objectGroup, pointNumber) && devIOToDnp3(object, objectGroup, pointNumber))
			setDataState(usCmp, DEVIO_OK);
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Failed to write data(%s)")
				% m_equipment.id
				% dataAddress;
			setDataState(usCmp, DEVIO_NO_BD_REFRESH);
		}
	}

	return Completed;
}

void ActionWriteData::writeCallback(void *pCallbackParam, void *pPoint)
{
}

void ActionWriteData::analogValue(USHORT usType, _PDEVIO_VALUE psValue, TMWTYPES_ANALOG_VALUE& value, unsigned char& variation)
{
	// variation: 1 - 32 bit, 2 - 16 bit, 3 - Single Precision Floating Point, 4 - Double Precision Floating Point.
	switch (usType)
	{
	case DEVIO_DATA_UCHAR:
	case DEVIO_DATA_CHAR:
		value.value.cval = psValue->c;
		value.type = TMWTYPES_ANALOG_TYPE_CHAR;
		variation = 2;
		break;
	case DEVIO_DATA_USHORT:
	case DEVIO_DATA_SHORT:
		value.value.sval = psValue->s;
		value.type = TMWTYPES_ANALOG_TYPE_SHORT;
		variation = 2;
		break;
	case DEVIO_DATA_UINT:
	case DEVIO_DATA_INT:
	case DEVIO_DATA_ULONG:
	case DEVIO_DATA_LONG:
		value.value.lval = psValue->l;
		value.type = TMWTYPES_ANALOG_TYPE_LONG;
		variation = 1;
		break;
	case DEVIO_DATA_FLOAT:
		value.value.fval = psValue->f;
		value.type = TMWTYPES_ANALOG_TYPE_SFLOAT;
		variation = 3;
	case DEVIO_DATA_DOUBLE:
		value.value.dval = psValue->d;
		value.type = TMWTYPES_ANALOG_TYPE_DOUBLE;
		variation = 4;
		break;
	default:
		break;
	}
}

bool ActionWriteData::devIOToDnp3(DEVIO_SRV_OBJECT& object, DNPDEFS_OBJ_GROUP_ID objectGroup, USHORT pointNumber)
{
	auto it = Interface::global().sessionMap().find(m_equipment.id.equipmentAddress);
	if (it == Interface::global().sessionMap().end())
		return false;

	SessionStruct& sessionStruct = it->second;
	if (sessionStruct.session == TMWDEFS_NULL
		|| sessionStruct.session->online == TMWSESN_STAT_OFFLINE
		|| sessionStruct.session->online == TMWSESN_STAT_ERROR)
		return false;

	_PDEVIO_VALUE psValue = &object.sValue;
	std::string dataParameters = (PCSTR)object.aucParameters;
	if (strstr(reinterpret_cast<char*>(m_readWriteRequest->aucBlocParameters), "-QUAL16BIT") ||
		Interface::global().qual16Bit())
		m_commandQualifier = DNPDEFS_QUAL_16BIT_INDEX;

	if (objectGroup == DNPDEFS_OBJ_10_BIN_OUTS) objectGroup = DNPDEFS_OBJ_12_BIN_OUT_CTRLS;
	if (objectGroup == DNPDEFS_OBJ_40_ANA_OUT_STATUSES) objectGroup = DNPDEFS_OBJ_41_ANA_OUT_CTRLS;
	switch (objectGroup)
	{
	// DNP3 control is never done directly to the binary outputs,
	// but rather indirectly using the Control Relay Output Block-CROB (object group 12) function.
	case DNPDEFS_OBJ_12_BIN_OUT_CTRLS:
		{
			if(object.usType != DEVIO_DATA_BOOL)
				return false;

			MDNPBRM_CROB_INFO CROBInfo;
			CROBInfo.pointNumber = pointNumber;
				/*
			   *  control code
			   *    low 4 bits is Op Type
			   *      DNPDEFS_CROB_CTRL_NUL, DNPDEFS_CROB_CTRL_PULSE_ON, DNPDEFS_CROB_CTRL_PULSE_OFF,
			   *      DNPDEFS_CROB_CTRL_LATCH_ON, or DNPDEFS_CROB_CTRL_LATCH_OFF
			   *    Then the Queue Field which is obsolete
			   *    Then the Clear Field DNPDEFS_CROB_CTRL_CLEAR
			   *    Then the two bit Trip-Close field  0, or DNPDEFS_CROB_CTRL_PAIRED_CLOSE or DNPDEFS_CROB_CTRL_PAIRED_TRIP
			   */
			if (Interface::global().parameters[Interface::ParamCRBOLatchOn].in((PCSTR)dataParameters.c_str()).isSet())
				CROBInfo.control = (TMWTYPES_UCHAR)DNPDEFS_CROB_CTRL_LATCH_ON;
			else if(Interface::global().parameters[Interface::ParamCRBOLatchOff].in((PCSTR)dataParameters.c_str()).isSet())
				CROBInfo.control = (TMWTYPES_UCHAR)DNPDEFS_CROB_CTRL_LATCH_OFF;
			else if (Interface::global().parameters[Interface::ParamCRBOPulseOn].in((PCSTR)dataParameters.c_str()).isSet())
				CROBInfo.control = (TMWTYPES_UCHAR)DNPDEFS_CROB_CTRL_PULSE_ON;
			else if (Interface::global().parameters[Interface::ParamCRBOPulseOff].in((PCSTR)dataParameters.c_str()).isSet())
				CROBInfo.control = (TMWTYPES_UCHAR)DNPDEFS_CROB_CTRL_PULSE_OFF;
			else
				CROBInfo.control = (TMWTYPES_UCHAR)DNPDEFS_CROB_CTRL_NUL;

			if (Interface::global().parameters[Interface::ParamCRBOClear].in((PCSTR)dataParameters.c_str()).isSet())
				CROBInfo.control += (TMWTYPES_UCHAR)DNPDEFS_CROB_CTRL_CLEAR;

			if (Interface::global().parameters[Interface::ParamCRBOTrip].in((PCSTR)dataParameters.c_str()).isSet())
			{
				if (object.sValue.b) object.sValue.b = FALSE;
				CROBInfo.control += (TMWTYPES_UCHAR)DNPDEFS_CROB_CTRL_PAIRED_TRIP;
			}		
			else if (Interface::global().parameters[Interface::ParamCRBOClose].in((PCSTR)dataParameters.c_str()).isSet())
			{
				if (object.sValue.b) object.sValue.b = FALSE;
				CROBInfo.control += (TMWTYPES_UCHAR)DNPDEFS_CROB_CTRL_PAIRED_CLOSE;
			}	
			else if (Interface::global().parameters[Interface::ParamCRBONull].in((PCSTR)dataParameters.c_str()).isSet())
			{
				if (object.sValue.b) 
					object.sValue.b = FALSE;
			}
			else 
			{
				if (!object.sValue.b)
					CROBInfo.control += (TMWTYPES_UCHAR)DNPDEFS_CROB_CTRL_PAIRED_TRIP;
				else
					CROBInfo.control += (TMWTYPES_UCHAR)DNPDEFS_CROB_CTRL_PAIRED_CLOSE;
			}

			CROBInfo.onTime = 0;
			CROBInfo.offTime = 0;
			// funcCode : DNPDEFS_FC_SELECT, DNPDEFS_FC_OPERATE, DNPDEFS_FC_DIRECT_OP, or DNPDEFS_FC_DIRECT_OP_NOACK.
			TMWTYPES_UCHAR funcCode = (TMWTYPES_UCHAR)DNPDEFS_FC_DIRECT_OP;
			if (Interface::global().parameters[Interface::ParamOperate].in((PCSTR)dataParameters.c_str()).isSet())
				funcCode = (TMWTYPES_UCHAR)DNPDEFS_FC_OPERATE;
			else if (Interface::global().parameters[Interface::ParamDirectOperate].in((PCSTR)dataParameters.c_str()).isSet())
				funcCode = (TMWTYPES_UCHAR)DNPDEFS_FC_DIRECT_OP;
			else if (Interface::global().parameters[Interface::ParamDirectOperateNoack].in((PCSTR)dataParameters.c_str()).isSet())
				funcCode = (TMWTYPES_UCHAR)DNPDEFS_FC_DIRECT_OP_NOACK;
			else if (Interface::global().parameters[Interface::ParamSelect].in((PCSTR)dataParameters.c_str()).isSet())
				funcCode = (TMWTYPES_UCHAR)DNPDEFS_FC_SELECT;

			// qualifier :  DNPDEFS_QUAL_8BIT_INDEX or DNPDEFS_QUAL_16BIT_INDEX.
			// numCROBs : number of Control Relay Output Blocks in this request.
			mdnpbrm_binaryCommand(&sessionStruct.request, TMWDEFS_NULL, funcCode,
				MDNPBRM_AUTO_MODE_OPERATE, 0, m_commandQualifier, 1, &CROBInfo);
		}
		break;
	// DNP3 control is never done directly to the analog output,
	// but rather indirectly using the Analog Output Block (object group 41) function.
	case DNPDEFS_OBJ_41_ANA_OUT_CTRLS: 
		{
			TMWTYPES_ANALOG_VALUE value;
			unsigned char variation;
			analogValue(object.usType, psValue, value, variation);

			MDNPBRM_ANALOG_INFO AnlgInfo;
			AnlgInfo.pointNumber = pointNumber;
			AnlgInfo.value = value;
			// funcCode : DNPDEFS_FC_SELECT, DNPDEFS_FC_OPERATE, DNPDEFS_FC_DIRECT_OP, or DNPDEFS_FC_DIRECT_OP_NOACK.
			TMWTYPES_UCHAR funcCode = DNPDEFS_FC_DIRECT_OP;
			if (Interface::global().parameters[Interface::ParamOperate].in((PCSTR)dataParameters.c_str()).isSet())
				funcCode = (TMWTYPES_UCHAR)DNPDEFS_FC_OPERATE;
			else if (Interface::global().parameters[Interface::ParamDirectOperate].in((PCSTR)dataParameters.c_str()).isSet())
				funcCode = (TMWTYPES_UCHAR)DNPDEFS_FC_DIRECT_OP;
			else if (Interface::global().parameters[Interface::ParamDirectOperateNoack].in((PCSTR)dataParameters.c_str()).isSet())
				funcCode = (TMWTYPES_UCHAR)DNPDEFS_FC_DIRECT_OP_NOACK;
			else if (Interface::global().parameters[Interface::ParamSelect].in((PCSTR)dataParameters.c_str()).isSet())
				funcCode = (TMWTYPES_UCHAR)DNPDEFS_FC_SELECT;

			// qualifier : DNPDEFS_QUAL_8BIT_INDEX or DNPDEFS_QUAL_16BIT_INDEX.
			// variation : the format of the information being sent(1, 2, 3 or 4).
			// numObjects : number of Analog Output Blocks in this request.
			mdnpbrm_analogCommand(&sessionStruct.request, TMWDEFS_NULL, funcCode,
				MDNPBRM_AUTO_MODE_OPERATE, 0, m_commandQualifier, variation, 1, &AnlgInfo);
		}
		break;
	case DNPDEFS_OBJ_110_STRING_DATA:
		{
			if (object.usType != DEVIO_DATA_STRING)
				return false;

			std::auto_ptr<char> buffer(new char[object.sValue.sBuffer.usLengthMax]);
			size_t s = wcstombs(buffer.get(), reinterpret_cast<const wchar_t *>(object.sValue.sBuffer.pvData), object.sValue.sBuffer.usLength);
			if (s != (size_t)-1)
				buffer.get()[s] = '\0';

			mdnpbrm_writeString(&sessionStruct.request, TMWDEFS_NULL, pointNumber,
				reinterpret_cast<unsigned char *>(buffer.get()), (UCHAR)object.sValue.sBuffer.usLength /2);
		}	
		break;
	default:
		return false;
	}

	// init data callback
	//point->pCallbackFunc = &ActionReadWriteData::writeCallback;
	//point->pCallbackParam = TMWDEFS_NULL;
	return true;
}
}}