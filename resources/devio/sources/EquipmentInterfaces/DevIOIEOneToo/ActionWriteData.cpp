//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251 )
#endif

#include "Equipment.h"
#include "ActionWriteData.h"
#include "ActionWriteOneData.h"
#include "ActionRearmWrench.h"
#include "ActionDeleteSequence.h"
#include "ActionAddSequence.h"
#include "ActionStartSequence.h"
#include "ActionManageSequence.h"
#include "ActionStartStreaming.h"
#include "ActionResetZero.h"
#include "EventChannel.h"

#include <DevIOKitTrace.h>
#include <DevIOKitValue.h>

namespace DevIO { namespace OneTooIE {


// class ActionWriteData

ActionWriteData::ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
{
}

std::string ActionWriteData::traceName() const
{
	return "writing data";
}

Action::Result ActionWriteData::start()
{
	if ( !checkEquipmentConnected() )
	{
		setAllDataState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if ( (m_readWriteRequest->aucBlocAddress[0] == '\0' && m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT) ||
		(m_readWriteRequest->aucBlocAddress[0] != '\0' && m_readWriteRequest->usBlocTypeIO == DEVIO_INPUT) )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad IO Type for output")
			% m_equipment.id;
		setAllDataState( DEVIO_ILLEGAL );
		return Failed;
	}

	m_currentData = 0;

	return startSubAction( new ActionWriteOneData(m_equipment, m_readWriteRequest->sObject[m_currentData]), this, &ActionWriteData::subActionWriteOneDataCompleted);
}

Action::Result ActionWriteData::subActionWriteOneDataCompleted(Result subActionResult, ActionWriteOneData & subAction)
{
	m_readWriteRequest->sObject[m_currentData].usState = subAction.failureReason();
	m_currentData += 1;

	addDuration(subAction.getDuration());

	if (m_currentData >= m_readWriteRequest->usNumberOfData)
	{
		if (m_occurences != 0)
			m_equipment.setDuration( m_duration / m_occurences);
		return Completed;
	}

	return startSubAction( new ActionWriteOneData(m_equipment, m_readWriteRequest->sObject[m_currentData]), this, &ActionWriteData::subActionWriteOneDataCompleted);
}

ActionWriteOneData::ActionWriteOneData(Equipment & equipment, DEVIO_SRV_OBJECT & sObject)
	: ActionData( equipment, opUnknown )
	, m_object(sObject)
{
}

std::string ActionWriteOneData::traceName() const
{
	return "writing one data";
}

Action::Result ActionWriteOneData::start()
{
	std::string unused;
	size_t descNo;
	std::string param;
	if (parseAddress(false, m_object.aucAddress, unused, descNo, param) != DEVIO_OK)
		return Failed;

	const CommandDesc& cmd = commandList.find(descNo)->second; // Existe puisque parse OK

	if (cmd.request & CompensationFactor)
	{
		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(m_object.usType), m_object.sValue);
		double cf;
		devioValue >> cf;
		m_equipment.torqueCompensationFactor(cf);
		return Completed;
	}

	if (cmd.request & AddSequence)
	{
		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(m_object.usType), m_object.sValue);
		if (param.empty() && cmd.field_write != opUnknown)
			m_equipment.setParameter(devioValue, static_cast<ActionData::FieldCode>(cmd.field_write));
		else if (param.empty())
			return Failed;
		else
		{
			int hexCode = 0;
			std::istringstream iss(param);
			iss >> std::hex >> hexCode;
			if (hexCode != 0)
				m_equipment.setParameter(devioValue, static_cast<ActionData::FieldCode>(hexCode));
			else
				return Failed;
		}
		return Completed;
	}

	if (cmd.request & StartSequence)
	{
		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(m_object.usType), m_object.sValue);
		BOOL start;
		devioValue >> start;
		return startSubAction( new ActionRearmWrench(m_equipment, start != 0), this, &ActionWriteOneData::subActionRearmWrenchCompleted);
	}

	if (cmd.request & GetCurrentValues)
	{
		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(m_object.usType), m_object.sValue);
		ULONG duration;
		devioValue >> duration;
		return startSubAction( new ActionStartStreaming(m_equipment, duration), this, &ActionWriteOneData::subActionStartStreamingCompleted);
	}

	if (cmd.request & ResetZero)
	{
		return startSubAction( new ActionResetZero(m_equipment), this, &ActionWriteOneData::subActionResetZeroCompleted);
	}

	return Completed;
}

Action::Result ActionWriteOneData::subActionRearmWrenchCompleted(Result subActionResult, ActionRearmWrench & subAction)
{
	addDuration(subAction.getDuration());

	m_failureReason = subActionResult == Completed ? DEVIO_OK : DEVIO_ILLEGAL;
	return subActionResult;
}

Action::Result ActionWriteOneData::subActionStartStreamingCompleted(Result subActionResult, ActionStartStreaming & subAction)
{
	addDuration(subAction.getDuration());

	ValueMap::const_iterator vit = subAction.valueList().find(opStopStreaming);
	if (vit != subAction.valueList().end())
	{
		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(m_object.usType), m_object.sValue);

		_DEVIO_VALUE& v = vit->second->devioValue;
		switch (vit->second->devioType)
		{
		case DEVIO_DATA_BOOL:
			m_object.usState = devioValue << v.b;
			break;
		case DEVIO_DATA_BYTE:
			m_object.usState = devioValue << v.by;
			break;
		case DEVIO_DATA_USHORT:
			m_object.usState = devioValue << v.us;
			break;
		case DEVIO_DATA_ULONG:
			m_object.usState = devioValue << v.ul;
			break;
		case DEVIO_DATA_FLOAT:
			m_object.usState = devioValue << v.f;
			break;
		case DEVIO_DATA_STRING:
			{
			std::string tmp;
			DevIO::kit::RefValue vTmp(static_cast<e_DEVIO_Objects>(DEVIO_DATA_STRING), v);
			vTmp >> tmp;
			m_object.usState = devioValue << tmp;
			break;
			}
		}
	}

	m_failureReason = subAction.failureReason();
	if (subActionResult == Failed)
		m_failureReason = DEVIO_ILLEGAL;
	return subActionResult;
}

Action::Result ActionWriteOneData::subActionResetZeroCompleted(Result subActionResult, ActionResetZero & subAction)
{
	addDuration(subAction.getDuration());

	m_failureReason = subAction.failureReason();
	if (subActionResult == Failed)
		m_failureReason = DEVIO_ILLEGAL;
	return subActionResult;
}

ActionRearmWrench::ActionRearmWrench(Equipment& equipment, bool s)
	: ActionData(equipment)
	, m_start(s)
{
}

std::string ActionRearmWrench::traceName() const
{
	return "rearming wrench";
}

Action::Result ActionRearmWrench::start()
{
	if (m_start)
		return startSubAction( new ActionDeleteSequence(m_equipment), this, &ActionRearmWrench::subActionDeleteSequenceStartCompleted);
	else
		return startSubAction( new ActionManageSequence(m_equipment, 1), this, &ActionRearmWrench::subActionManageSequenceCompleted);
}

Action::Result ActionRearmWrench::subActionDeleteSequenceStartCompleted(Result subActionResult, ActionDeleteSequence & subAction)
{
	addDuration(subAction.getDuration());

	return startSubAction( new ActionAddSequence(m_equipment), this, &ActionRearmWrench::subActionAddSequenceCompleted);
}

Action::Result ActionRearmWrench::subActionAddSequenceCompleted(Result subActionResult, ActionAddSequence & subAction)
{
	addDuration(subAction.getDuration());

	if (subActionResult == Failed)
		return Failed;
	return startSubAction( new ActionStartSequence(m_equipment), this, &ActionRearmWrench::subActionStartSequenceCompleted);
}

Action::Result ActionRearmWrench::subActionManageSequenceCompleted(Result subActionResult, ActionManageSequence & subAction)
{
	addDuration(subAction.getDuration());

	if (subActionResult == Completed)
	{
		ValueMap vl;
		vl[opIdSeq].reset(new Value(DEVIO_DATA_STRING, 20*2));
		m_equipment.processValues("", vl);

		return startSubAction( new ActionDeleteSequence(m_equipment), this, &ActionRearmWrench::subActionDeleteSequenceStopCompleted);
	}
	return subActionResult;
}

Action::Result ActionRearmWrench::subActionDeleteSequenceStopCompleted(Result subActionResult, ActionDeleteSequence & subAction)
{
	addDuration(subAction.getDuration());

	m_failureReason = DEVIO_OK;
	return Completed;
}

Action::Result ActionRearmWrench::subActionStartSequenceCompleted(Result subActionResult, ActionStartSequence & subAction)
{
	addDuration(subAction.getDuration());

	if (subActionResult == Completed)
	{
		ValueMap vl;
		ValueMap::const_iterator ii = subAction.valueList().find(opErrCode);
		if (ii == subAction.valueList().end())
		{
			m_failureReason = DEVIO_ILLEGAL;
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): failed to get the error code") % m_equipment.id;
			return Failed;
		}

		if (ii->second->devioValue.us == 0 || ii->second->devioValue.us == 4)
		{
			ii = subAction.valueList().find(opIdSeq);
			if (ii != subAction.valueList().end())
			{
				vl.insert(*ii);
				m_equipment.processValues("", vl);
			}
		}
		else if (ii->second->devioValue.us == 2)
		{
			m_failureReason = DEVIO_ILLEGAL;
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): wrench absent / not connected") % m_equipment.id;
			m_equipment.unsollicitedDisconnect();
		}
	}
	return subActionResult;
}

ActionStartStreaming::ActionStartStreaming(Equipment & equipment, ULONG d)
	: ActionData( equipment, opGetCurrentValues, GetCurrentValues )
	, m_duration((USHORT)(d / 1000)) // Compatibilité SAM
{
}

std::string ActionStartStreaming::traceName() const
{
	return "requesting current values";
}

Action::Result ActionStartStreaming::start()
{
	if (m_duration == 0)
	{
		m_failureReason = DEVIO_ILLEGAL;
		return Failed;
	}

	std::string command = (RequestBuilder(m_equipment, GetCurrentValues, m_equipment.id.equipmentAddress)
								<< Field<USHORT>(m_duration)).str();
	return startCommand(command);
}

Action::Result ActionStartStreaming::processEvent(const EventChannel & evt)
{
	//RECEIVE:04
	//RECEIVE:560001000000000000000001ab0204ff

	m_response += std::string((PSZ)evt.data->abyFrame, evt.data->ulNumberOfByte);
	bool ok = false, error = false;
	size_t rawlen;
	std::string response = cleanUp(m_response, ok, error, rawlen);
	if (error)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): stuffing error") % m_equipment.id.equipmentAddress;
		m_equipment.stopTimer();
		return Failed;
	}

	if (!ok)
		return StillActive;

	m_equipment.stopTimer();

	if (m_response.length() < 16 && m_response.length() != 4)
		return Failed;

	size_t len;
	if (!processGetCurrentValues(m_equipment, m_response, m_valueList, len))
		return Failed;

	if (len == 4)
		return Completed;

	m_equipment.processValues("CURRENT_VALUES", m_valueList);
	return Completed;
}

ActionResetZero::ActionResetZero(Equipment & equipment)
	: ActionData( equipment, opResetZero, ResetZero )
{
}

std::string ActionResetZero::traceName() const
{
	return "resetting zero";
}

Action::Result ActionResetZero::start()
{
	if (m_duration == 0)
	{
		m_failureReason = DEVIO_ILLEGAL;
		return Failed;
	}

	std::string command = (RequestBuilder(m_equipment, ResetZero, m_equipment.id.equipmentAddress)).str();
	return startCommand(command);
}

Action::Result ActionResetZero::processEvent(const EventChannel & evt)
{
	return ActionData::processEvent(evt);
}

ActionDeleteSequence::ActionDeleteSequence(Equipment& equipment)
	: ActionData(equipment, opDelSeq, DeleteSequence)
{
}

std::string ActionDeleteSequence::traceName() const
{
	return "deleting a sequence";
}

Action::Result ActionDeleteSequence::start()
{
//	std::string command = std::string("0438" "5f") + std::string("0001") + std::string("04ff");

	ValueMap valueList;
	m_equipment.getParameters(valueList);
	ValueMap::iterator ii = valueList.find(opSeqNum);
	short seqn = m_equipment.sequenceNumber();
	if (ii != valueList.end())
		seqn = ii->second->devioValue.us;
	std::string command = (RequestBuilder(m_equipment, DeleteSequence, m_equipment.id.equipmentAddress) << Field<short>(opSeqNum, seqn)).str();

	return startCommand(command);
}

ActionAddSequence::ActionAddSequence(Equipment& equipment)
	: ActionData(equipment, opAddSeq, AddSequence)
{
}

std::string ActionAddSequence::traceName() const
{
	return "adding a sequence";
}

Action::Result ActionAddSequence::start()
{
//	std::string command("0439" "5F0001" "410D" "7501" "6D00000000" "6F000182B8" "5400003A38" "04FF");
/*	std::string command = (RequestBuilder(AddSequence)
							<< Field<USHORT>(opSeqNum, 1)
							<< Field<const char*>(opSeqName, "SequenceDevIO")
							<< Field<BYTE>(opProgAccessory, 13)
							<< Field<BYTE>(opProgType, 1)
							<< Field<LONG>(opProgMinAngle, 0)
							<< Field<LONG>(opProgMaxAngle, 99000)
							<< Field<LONG>(opProgTorqueTarget, 15000)
							<< Field<const char*>(opProgName, "ProgDevIO")
							).str();
*/
	ValueMap valueList;
	m_equipment.getParameters(valueList);
	RequestBuilder rb(m_equipment, AddSequence, m_equipment.id.equipmentAddress);
	ValueMap::iterator ii = valueList.find(opSeqNum);
	if (ii != valueList.end())
	{
		rb << Field<USHORT>(opSeqNum, ii->second->devioValue.us);
		valueList.erase(ii);
	}
	rb << valueList;
	return startCommand(rb.str());
}

ActionStartSequence::ActionStartSequence(Equipment& equipment)
	: ActionData(equipment, opStartSeq, StartSequence)
{
}

std::string ActionStartSequence::traceName() const
{
	return "starting a sequence";
}

Action::Result ActionStartSequence::start()
{
//	std::string command("0433" "530001" "04FF");
	ValueMap valueList;
	m_equipment.getParameters(valueList);
	ValueMap::iterator ii = valueList.find(opSeqNum);
	short seqn = m_equipment.sequenceNumber();
	if (ii != valueList.end())
		seqn = ii->second->devioValue.us;

	std::string command = (RequestBuilder(m_equipment, StartSequence, m_equipment.id.equipmentAddress)
		<< Field<USHORT>(opSeqNum, seqn)
							).str();
	return startCommand(command);
}

ActionManageSequence::ActionManageSequence(Equipment& equipment, BYTE a)
	: ActionData(equipment, opManageSeq, ManageSequence)
	, m_action(a)
{
}

std::string ActionManageSequence::traceName() const
{
	return "managing a sequence";
}

Action::Result ActionManageSequence::start()
{
//	std::string command("0433" "530001" "04FF");
	std::string command = (RequestBuilder(m_equipment, ManageSequence, m_equipment.id.equipmentAddress)
							<< Field<BYTE>(opAction, m_action)
//							<< Field<USHORT>(opSeqNum, m_equipment.sequenceNumber())
							).str();
	return startCommand(command);
}

} }
