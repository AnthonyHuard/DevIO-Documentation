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
#include "ActionReadOneData.h"
#include "ActionReadFileData.h"
#include "ActionReadOneBloc.h"
#include "Equipment.h"
#include "EventChannel.h"
#include "Interface.h"

#include <DevIOKit.h>
#include <DevIOKitTrace.h>
#include <DevIOKitValue.h>

#include <boost/regex.hpp>

namespace DevIO { namespace DynaSAMIE {


// class ActionReadData

ActionReadData::ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
{
}

std::string ActionReadData::traceName() const
{
	return "reading data";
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

	if (m_readWriteRequest->aucBlocAddress[0] == '#')
		return startSubAction( new ActionReadOneBloc(m_equipment, m_readWriteRequest), this, &ActionReadData::subActionReadOneBlocCompleted);

	m_currentData = 0;

	return startSubAction( new ActionReadOneData(m_equipment, m_readWriteRequest->sObject[m_currentData]), this, &ActionReadData::subActionReadOneDataCompleted);
}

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

Action::Result ActionReadData::subActionReadOneDataCompleted(Result subActionResult, ActionReadOneData & subAction)
{
	if (subActionResult == Failed && m_nbRetry < m_equipment.getRetryMax())
	{
		m_nbRetry += 1;
		return startSubAction( new ActionReadOneData(m_equipment, m_readWriteRequest->sObject[m_currentData]), this, &ActionReadData::subActionReadOneDataCompleted);
	}

	m_nbRetry = 0;
	m_readWriteRequest->sObject[m_currentData].usState = subAction.failureReason();
	m_currentData += 1;

	addDuration(subAction.getDuration());

	if (m_currentData >= m_readWriteRequest->usNumberOfData)
	{
		m_equipment.setDuration(m_occurences == 0 ? DevIODuration() : m_duration / m_occurences);
		return Completed;
	}

	return startSubAction( new ActionReadOneData(m_equipment, m_readWriteRequest->sObject[m_currentData]), this, &ActionReadData::subActionReadOneDataCompleted);
}

ActionReadOneBloc::ActionReadOneBloc(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionData( equipment )
	, m_readWriteRequest(readWriteRequest)
{
}

std::string ActionReadOneBloc::traceName() const
{
	return "reading one bloc";
}

Action::Result ActionReadOneBloc::start()
{
	std::string command;
	m_failureReason = parseAddress(true, (PSZ)m_readWriteRequest->aucBlocAddress, command, m_descNo);
	if (m_failureReason != DEVIO_OK || commandList[m_descNo].recordDesc.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : invalid address: %s") % m_equipment.id % (PSZ)m_readWriteRequest->aucBlocAddress;
		return Failed;
	}

	if (commandList[m_descNo].needZero && m_equipment.needZero())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_WHITE, "\n Equipment(%s) : Zero needed (%s). Not transmitted.") % m_equipment.id % commandList[m_descNo].description;
		m_failureReason = DEVIO_NO_BD_REFRESH;
		return Completed;
	}

	if (commandList[m_descNo].noStreaming && m_equipment.streamingOn())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_WHITE, "\n Equipment(%s) : Streaming active (%s). Not transmitted.") % m_equipment.id% commandList[m_descNo].description;
		m_failureReason = DEVIO_NO_BD_REFRESH;
		return Completed;
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s) : Message sent: %s (%s)") % m_equipment.id % command % commandList[m_descNo].description;

	command += "\r";

	markStart();

	m_failureReason = DevIOLnkSend( (PSZ) m_equipment.id.channelInterface.c_str(),
								(PSZ) m_equipment.id.channelAddress.c_str(),
								(PSZ) m_equipment.id.equipmentCallAddress.c_str(),
								DEVIO_RID_SEND_WITH_NO_ACK,
								static_cast<ULONG>( command.size() ),
								(PBYTE) command.data(),
								m_equipment.id.handle );
	
	m_equipment.startTimer();

	return m_failureReason == DEVIO_OK ? StillActive : Failed;
}

Action::Result ActionReadOneBloc::processEvent(const EventChannel & evt)
{
	std::string frame = std::string((PSZ)evt.data->abyFrame, evt.data->ulNumberOfByte);
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s) : Message received: %s") % m_equipment.id % frame;

	m_response += std::string((PSZ)evt.data->abyFrame, evt.data->ulNumberOfByte);
	size_t pos = m_response.find("[");
	if (pos == std::string::npos)
	{
		m_response = "";
		return StillActive;
	}
	if (pos > 0)
		m_response.erase(0, pos);

	pos = m_response.find("]");
	if (pos == std::string::npos)
		return StillActive;

	if (pos + 1 < m_response.length())
		m_response.erase(pos + 1);

	std::string parameter, formattedString;
	TextValues textValues;
	m_failureReason = parseResponse(true, m_descNo, m_response, parameter, formattedString, textValues);

	if (m_failureReason != DEVIO_OK && m_failureReason != DEVIO_NOT_AVAILABLE)
	{
		m_equipment.processUnsollicitedEvent(m_response);
		return StillActive;
	}

	DevIOTime now = DevIOTime::now();
	boost::regex ra("\\[([0-9]+)(?:/([0-9]+))?\\]");
	std::vector<std::string> values;
	values.reserve(textValues.size());
	std::copy(textValues.begin(), textValues.end(), std::back_inserter(values));

	if (commandList[m_descNo].devioType == DEVIO_BLOC)
	{
		for (USHORT i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
		{
			DEVIO_SRV_OBJECT& object = m_readWriteRequest->sObject[i];

			object.sTime = now;

			if (m_failureReason == DEVIO_OK)
			{
				boost::cmatch mr;
				if (!boost::regex_match((PSZ)object.aucAddress, mr, ra))
				{
					object.usState = DEVIO_BAD_CONFIG;
					continue;
				}

				int idx = atoi(mr.str(1).c_str());
				if (idx >= (int)textValues.size())
				{
					object.usState = DEVIO_BAD_CONFIG;
					continue;
				}

				if (mr[2].matched)
				{
					DevIO::kit::AutoValue receivedValue(static_cast<e_DEVIO_Objects>(DEVIO_DATA_ULONG));
					USHORT state = receivedValue << values[idx];
					if (state == DEVIO_OK)
					{
						int bit = atoi(mr.str(2).c_str());

						ULONG bitField;
						receivedValue >> bitField;

						DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
						object.usState = devioValue << ((bitField & (1 << bit)) == 0 ? false : true);
					}
					else
						object.usState = DEVIO_NO_OK;
				}
				else
				{
					DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
					object.usState = devioValue << values[idx];
				}
			}
			else
			{
				object.usState = m_failureReason;
			}
		}
	}
	else if (m_failureReason == DEVIO_OK)
	{
		DevIO::kit::AutoValue receivedValue( static_cast<e_DEVIO_Objects>(commandList[m_descNo].devioType));
		USHORT state = receivedValue << textValues.front();

		if (state == DEVIO_OK)
		{
			ULONG bitField;
			receivedValue >> bitField;

			for (USHORT i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
			{
				DEVIO_SRV_OBJECT& object = m_readWriteRequest->sObject[i];

				object.sTime = now;

				boost::cmatch mr;
				if ( !boost::regex_match( (PSZ)object.aucAddress, mr, ra ) )
				{
					object.usState = DEVIO_BAD_CONFIG;
					continue;
				}

				int bit = atoi(mr.str(1).c_str());

				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << ((bitField & (1 << bit)) == 0 ? false : true);
			}
		}
	}
	else
	{
		for (USHORT i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
		{
			DEVIO_SRV_OBJECT& object = m_readWriteRequest->sObject[i];

			object.sTime = now;

			object.usState = m_failureReason;
		}
	}

	m_equipment.stopTimer();

	return m_failureReason == DEVIO_OK ? Completed : Failed;
}

ActionReadOneData::ActionReadOneData(Equipment & equipment, DEVIO_SRV_OBJECT & sObject, bool top, bool nop)
	: ActionData( equipment )
	, m_object(sObject)
	, m_top(top)
	, m_nop(nop)
{
}

std::string ActionReadOneData::traceName() const
{
	return "reading one data";
}

Action::Result ActionReadOneData::start()
{
	if (!m_nop)
	{
		std::string command;
		size_t descNo;
		m_failureReason = parseAddress(true, m_object, command, descNo);
		if (m_failureReason != DEVIO_OK || commandList[descNo].devioType == DEVIO_BLOC)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : invalid address: %s") % m_equipment.id % (PSZ)m_object.aucAddress;
			return Failed;
		}

		if (commandList[descNo].needZero && m_equipment.needZero())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_WHITE, "\n Equipment(%s) : Zero needed (%s). Not transmitted.") % m_equipment.id % commandList[descNo].description;
			m_failureReason = DEVIO_NO_BD_REFRESH;
			return Completed;
		}

		if (commandList[descNo].noStreaming && m_equipment.streamingOn())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_WHITE, "\n Equipment(%s) : Streaming active (%s). Not transmitted.") % m_equipment.id% commandList[descNo].description;
			m_failureReason = DEVIO_NO_BD_REFRESH;
			return Completed;
		}

		if (commandList[descNo].fileRequest)
			return startSubAction( new ActionReadFileData(m_equipment, m_object, descNo, command), this, &ActionReadOneData::subActionReadFileDataCompleted);

		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s) : Message sent: %s (%s)") % m_equipment.id % command % commandList[descNo].description;

		command += "\r";

		markStart();

		m_failureReason = DevIOLnkSend( (PSZ) m_equipment.id.channelInterface.c_str(),
									(PSZ) m_equipment.id.channelAddress.c_str(),
									(PSZ) m_equipment.id.equipmentCallAddress.c_str(),
									DEVIO_RID_SEND_WITH_NO_ACK,
									static_cast<ULONG>( command.size() ),
									(PBYTE) command.data(),
									m_equipment.id.handle );
	}
	else
		m_failureReason = DEVIO_OK;

	m_equipment.startTimer();

	return m_failureReason == DEVIO_OK ? StillActive : Failed;
}

Action::Result ActionReadOneData::processEvent(const EventChannel & evt)
{
	std::string frame = std::string((PSZ)evt.data->abyFrame, evt.data->ulNumberOfByte);
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s) : Message received: %s") % m_equipment.id % frame;

	m_response += frame;
	size_t pos = m_response.find("[");
	if (pos == std::string::npos)
	{
		m_response = "";
		return StillActive;
	}
	if (pos > 0)
		m_response.erase(0, pos);

	pos = m_response.find("]");
	if (pos == std::string::npos)
		return StillActive;

	if (pos + 1 < m_response.length())
		m_response.erase(pos + 1);

	m_failureReason = parseResponse(true, m_object, m_response);

	if (m_failureReason != DEVIO_OK && m_failureReason != DEVIO_NOT_AVAILABLE)
	{
		std::string param;
		ActionData::TextValues values;
		if (parseResponse("[ER&1&_v]", "", m_response, param, values) == DEVIO_OK)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : Error received: %s - Wrong parameter %s") % m_equipment.id % m_response % (*values.begin());
			m_equipment.stopTimer();
			m_failureReason = DEVIO_ILLEGAL;
		}
		else if (parseResponse("[ER&2&_v&_v]", "", m_response, param, values) == DEVIO_OK)
		{
			ActionData::TextValues::iterator i1 = values.begin();
			std::string p1 = *(i1++), p2 = *i1;

			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : Error received: %s - Wrong parameter number (expected: %s, received: %s)") % m_equipment.id % m_response % p1 % p2;
			m_equipment.stopTimer();
			m_failureReason = DEVIO_ILLEGAL;
		}
		else if (parseResponse("[ER&3]", "", m_response, param, values) == DEVIO_OK)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : Error received: %s - Unknown command") % m_equipment.id % m_response;
			m_equipment.stopTimer();
			m_failureReason = DEVIO_ILLEGAL;
		}
		else
			m_equipment.processUnsollicitedEvent(m_response);
	}
	else
		m_equipment.stopTimer();

	m_response = "";

	return m_failureReason == DEVIO_OK || m_failureReason == DEVIO_ILLEGAL || m_failureReason == DEVIO_NOT_AVAILABLE ? Completed : StillActive;
}

Action::Result ActionReadOneData::processEvent(const EventTimerEquipment & evt)
{
	if (m_nop)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Equipment(%s) : initial wait ended") % m_equipment.id;
		m_failureReason = DEVIO_TIMEOUT_RESPONSE;
		return Failed;
	}

	if (m_top)
	{
		m_equipment.unsollicitedDisconnect();
		return Failed;
	}

	return ActionData::processEvent(evt);
}

Action::Result ActionReadOneData::subActionReadFileDataCompleted(Result subActionResult, ActionReadFileData & subAction)
{
	m_object.usState = subAction.failureReason();

	return subActionResult;
}


ActionReadFileData::ActionReadFileData(Equipment & equipment, DEVIO_SRV_OBJECT & sObject, size_t d, const std::string& c)
	: ActionData( equipment )
	, m_object(sObject)
	, m_descNo(d)
	, m_command(c)
{
}

std::string ActionReadFileData::traceName() const
{
	return "reading config file";
}

Action::Result ActionReadFileData::start()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s) : Message sent: %s (%s)") % m_equipment.id % m_command % commandList[m_descNo].description;

	m_command += "\r";

	markStart();

	m_failureReason = DevIOLnkSend( (PSZ) m_equipment.id.channelInterface.c_str(),
								(PSZ) m_equipment.id.channelAddress.c_str(),
								(PSZ) m_equipment.id.equipmentCallAddress.c_str(),
								DEVIO_RID_SEND_WITH_NO_ACK,
								static_cast<ULONG>( m_command.size() ),
								(PBYTE) m_command.data(),
								m_equipment.id.handle );

	m_equipment.startTimer();

	return m_failureReason == DEVIO_OK ? StillActive : Failed;
}

Action::Result ActionReadFileData::processEvent(EventChannel const &evt)
{
	std::string frame = std::string((PSZ)evt.data->abyFrame, evt.data->ulNumberOfByte);
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s) : Message received: %s") % m_equipment.id % frame;

	m_response += frame;

	size_t pos;
	if (m_data.empty())
	{
		if ((pos = m_response.find("#BEGIN FILE#")) == std::string::npos)
			return StillActive;
		else if (pos > 0)
			m_response.erase(0, pos);

		if ((pos = m_response.find("#END OF FILE#\r\n")) == std::string::npos)
			return StillActive;

		pos += strlen("#END OF FILE#\r\n");
		m_data = m_response.substr(0, pos);
		m_response.erase(0, pos);
	}

	pos = m_response.find("[");
	if (pos == std::string::npos)
		return StillActive;

	if (pos > 0)
		m_response.erase(0, pos);

	pos = m_response.find("]");
	if (pos == std::string::npos)
		return StillActive;

	if (pos + 1 < m_response.length())
		m_response.erase(pos + 1);

	std::string parameter, formattedString;
	TextValues textValues;
	m_failureReason = parseResponse(true, m_descNo, m_response, parameter, formattedString, textValues);

	if (m_failureReason != DEVIO_OK)
		m_equipment.processUnsollicitedEvent(m_response);
	else
	{
		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(m_object.usType), m_object.sValue);
		m_object.usState = devioValue << m_data;
		m_equipment.stopTimer();
	}

	m_response = "";

	return m_failureReason == DEVIO_OK ? Completed : StillActive;
}

} }
