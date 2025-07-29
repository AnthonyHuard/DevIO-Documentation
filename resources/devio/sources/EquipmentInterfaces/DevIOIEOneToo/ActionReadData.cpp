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

#include "ActionReadData.h"
#include "ActionReadStatus.h"
#include "ActionReadResult.h"
#include "ActionReadWrenchInfo.h"
#include "ActionStartStreaming.h"
#include "ActionReadParameters.h"
#include "ActionReadOneBloc.h"
#include "Equipment.h"
#include "EventChannel.h"
#include "Value.h"

#include <DevIOKit.h>
#include <DevIOKitTrace.h>
#include <DevIOKitValue.h>

#include <boost/regex.hpp>

namespace DevIO { namespace OneTooIE {


// class ActionReadData

ActionReadData::ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
{
}

std::string ActionReadData::traceName() const
{
	return "reading data";
}

Action::Result ActionReadData::startNextSubaction()
{
	if (m_requestList.size() == 0)
	{
		m_equipment.setDuration(m_occurences == 0 ? DevIODuration() : m_duration / m_occurences);
		return Completed;
	}

	ValuedRequest vr = *m_requestList.begin();
	m_requestList.erase(m_requestList.begin());

	Result result = Failed;
	switch (vr.request)
	{
		case GetStatus: result = startSubAction( new ActionReadStatus(m_equipment), this, &ActionReadData::subActionDataCompleted); break;
		case GetResult: result = startSubAction( new ActionReadResult(m_equipment), this, &ActionReadData::subActionDataCompleted); break;
		case AddSequence: result = startSubAction( new ActionReadParameters(m_equipment), this, &ActionReadData::subActionDataCompleted); break;
		case GetWrenchInfo: result = m_equipment.version() >= 2 ?
								startSubAction( new ActionReadWrenchInfo(m_equipment, vr.value), this, &ActionReadData::subActionDataCompleted) :
								Completed; break;
	}
	if (result == Completed)
		m_equipment.setDuration(m_occurences == 0 ? DevIODuration() : m_duration / m_occurences);

	return result;
}

Action::Result ActionReadData::start()
{
	if ( !checkEquipmentConnected() )
	{
		setAllDataState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if ( (m_readWriteRequest->aucBlocAddress[0] == '\0' && m_readWriteRequest->sObject[0].usTypeIO == DEVIO_OUTPUT) ||
		(m_readWriteRequest->aucBlocAddress[0] != '\0' && m_readWriteRequest->usBlocTypeIO == DEVIO_OUTPUT) )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : Bad IO Type for input")
			% m_equipment.id;
		setAllDataState( DEVIO_ILLEGAL );
		return Failed;
	}

	if (m_readWriteRequest->aucBlocAddress[0] != '\0')
	{
		std::string unused, param;
		size_t descNo;
		if (parseAddress(true, m_readWriteRequest->aucBlocAddress, unused, descNo, param) != DEVIO_OK)
		{
			setAllDataState(DEVIO_BAD_CONFIG);
			return Failed; // passe à la suivante
		}

		const CommandDesc& cmd = commandList.find(descNo)->second; // Existe puisque parse OK
		int request = cmd.request;
		if (request != 0)
		{
			Request req = static_cast<Request>(request & (-request)); // premier bit à 1
			if (req == GetResult)
			{
				m_requestList.insert(ValuedRequest(req, static_cast<FieldCode>(opUnknown)));

				m_currentData = 0;

				return startNextSubaction();
			}
		}
	}

	for (USHORT i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
	{
		DEVIO_SRV_OBJECT& object = m_readWriteRequest->sObject[i];
		object.usState = DEVIO_NO_BD_REFRESH;

		std::string unused, param;
		size_t descNo;
		if (parseAddress(true, object.aucAddress, unused, descNo, param) != DEVIO_OK)
		{
			object.usState = DEVIO_BAD_CONFIG;
			continue; // passe à la suivante
		}

		const CommandDesc& cmd = commandList.find(descNo)->second; // Existe puisque parse OK
		int request = cmd.request;
		while (request != 0)
		{
			Request req = static_cast<Request>(request & (-request)); // premier bit à 1
			if (req == GetWrenchInfo && m_equipment.version() >= 2)
			{
				int field = cmd.field_read;
				if (field == ActionData::wiInAddress)
				{
					std::istringstream iss(param);
					iss >> std::hex >> field;

					if (wrenchInfoCodeList.find(field) == wrenchInfoCodeList.end())
					{
						DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : Unknown wrench info code: %s")
							% m_equipment.id
							% field;
						object.usState = DEVIO_BAD_CONFIG;
						continue;
					}
				}
				m_requestList.insert(ValuedRequest(req, static_cast<FieldCode>(field)));
			}
			else if (req == CompensationFactor)
			{
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << m_equipment.torqueCompensationFactor();
				continue;
			}
			else
				m_requestList.insert(req);

			request &= ~req; // bit examiné mis à 0;
		}
	}

	m_currentData = 0;

	return startNextSubaction();
}
/*
Action::Result ActionReadData::subActionReadOneBlocCompleted(Result subActionResult, ActionReadOneBloc & subAction)
{
	if (subActionResult == Failed && m_nbRetry < m_equipment.getRetryMax())
	{
		m_nbRetry += 1;
		return startSubAction( new ActionReadOneBloc(m_equipment, m_readWriteRequest), this, &ActionReadData::subActionReadOneBlocCompleted);
	}

	if (subActionResult == Failed)
	{
		setAllDataState(subAction.failureReason());
		return Failed;
	}

	m_nbRetry = 0;
	return Completed;
}
*/

Action::Result ActionReadData::subActionDataCompleted(Result subActionResult, ActionData & subAction)
{
	addDuration(subAction.getDuration());

	for (USHORT i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
	{
		DEVIO_SRV_OBJECT& object = m_readWriteRequest->sObject[i];
		if (object.usState != DEVIO_NO_BD_REFRESH)
			continue;

		std::string unused, param;
		size_t descNo;
		if (parseAddress(true, object.aucAddress, unused, descNo, param) != DEVIO_OK)
			continue; // passe à la suivante

		const CommandDesc& cmd = commandList.find(descNo)->second; // Existe puisque parse OK

		if ((cmd.request & subAction.request()) == 0)
			continue;

		int field = cmd.field_read;
		if (field == ActionData::opInAddress)
		{
			std::istringstream iss(param);
			iss >> std::hex >> field;
		}
		else if (field == ActionData::opUnknown)
		{
			object.usState = DEVIO_NO_BD_REFRESH;
			continue;
		}

		ValueMap::const_iterator vit = subAction.valueList().find(field);
		if (vit != subAction.valueList().end())
		{
			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);

			_DEVIO_VALUE& v = vit->second->devioValue;
			switch (vit->second->devioType)
			{
			case DEVIO_DATA_BOOL:
				object.usState = devioValue << v.b;
				break;
			case DEVIO_DATA_BYTE:
				object.usState = devioValue << v.by;
				break;
			case DEVIO_DATA_USHORT:
				object.usState = devioValue << v.us;
				break;
			case DEVIO_DATA_ULONG:
				object.usState = devioValue << v.ul;
				break;
			case DEVIO_DATA_FLOAT:
				object.usState = devioValue << v.f;
				break;
			case DEVIO_DATA_STRING:
				{
				std::string tmp;
				DevIO::kit::RefValue vTmp(static_cast<e_DEVIO_Objects>(DEVIO_DATA_STRING), v);
				vTmp >> tmp;
				object.usState = devioValue << tmp;
				break;
				}
			}
		}
	}

	return startNextSubaction();
}

Action::Result ActionReadData::subActionStartStreamingCompleted(Result subActionResult, ActionStartStreaming & subAction)
{
	addDuration(subAction.getDuration());
	return startNextSubaction();
}

ActionReadOneBloc::ActionReadOneBloc(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionData( equipment, opUnknown )
	, m_readWriteRequest(readWriteRequest)
{
}

std::string ActionReadOneBloc::traceName() const
{
	return "reading one bloc";
}

Action::Result ActionReadOneBloc::start()
{
	
	m_equipment.startTimer();

	return m_failureReason == DEVIO_OK ? StillActive : Failed;
}

Action::Result ActionReadOneBloc::processEvent(const EventChannel & evt)
{
	m_equipment.stopTimer();

	return m_failureReason == DEVIO_OK ? Completed : Failed;
}

ActionReadStatus::ActionReadStatus(Equipment & equipment)
	: ActionData( equipment, opGetStatus, GetStatus )
{
}

std::string ActionReadStatus::traceName() const
{
	return "reading status";
}

Action::Result ActionReadStatus::start()
{
	std::string command = RequestBuilder(m_equipment, GetStatus, m_equipment.id.equipmentAddress).str();
	return startCommand(command);
}

Action::Result ActionReadStatus::processEvent(const EventChannel & evt)
{
	Result result = ActionData::processEvent(evt);

	if (result == Completed)
	{
		ValueMap::const_iterator it = valueList().find(ActionData::opStatus);
		if (it == valueList().end())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): failed to get status") % m_equipment.id;
			m_equipment.unsollicitedDisconnect();
			return Failed;
		}
		if (it->second->devioValue.us == 5)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): wrench absent / not connected") % m_equipment.id;
			m_equipment.unsollicitedDisconnect();
			return Failed;
		}

		m_equipment.processValues("", valueList());
	}

	return result;
}

ActionReadResult::ActionReadResult(Equipment & equipment)
	: ActionData( equipment, opGetResult, GetResult )
{
}

std::string ActionReadResult::traceName() const
{
	return "reading result";
}

Action::Result ActionReadResult::start()
{
	std::string command = (RequestBuilder(m_equipment, GetResult, m_equipment.id.equipmentAddress)
							<< Field<BYTE>(opCurve, 0)
							<< Field<BYTE>(opShowIndex, 1)).str();
	return startCommand(command);
}

Action::Result ActionReadResult::processEvent(const EventChannel & evt)
{
	Result result = ActionData::processEvent(evt);
	if (result == Completed)
	{
		m_equipment.processValues("#36/0", m_valueList);

		ValueMap::const_iterator ii = m_valueList.find(opStatus);
		if (ii != m_valueList.end() && (ii->second->devioValue.us == 3))
		{
			ValueMap vl;
			vl[opIdSeq].reset(new Value(DEVIO_DATA_STRING, 20*2));
			m_equipment.processValues("", vl);
		}
	}

	return result;
}

ActionReadWrenchInfo::ActionReadWrenchInfo(Equipment & equipment, unsigned int c)
	: ActionData( equipment, opGetWrenchInfo, GetWrenchInfo )
	, code(c)
{
}

std::string ActionReadWrenchInfo::traceName() const
{
	return "reading wrench info";
}

Action::Result ActionReadWrenchInfo::start()
{
	std::string command = (RequestBuilder(m_equipment, GetWrenchInfo, m_equipment.id.equipmentAddress)
							<< Field<USHORT>(opInfoCode, code)).str();
	return startCommand(command);
}

Action::Result ActionReadWrenchInfo::processEvent(const EventChannel & evt)
{
	Result result = ActionData::processEvent(evt);
	return result;
}

ActionReadParameters::ActionReadParameters(Equipment & equipment)
	: ActionData( equipment, opUnknown, AddSequence )
{
}

std::string ActionReadParameters::traceName() const
{
	return "reading parameters";
}

Action::Result ActionReadParameters::start()
{
	m_equipment.getParameters(m_valueList);
	return Completed;
}

} }
