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
#include "ActionWriteFileData.h"
#include "ActionWriteDateTime.h"
#include "ActionWriteButton.h"
#include "EventChannel.h"
#include "Interface.h"

#include <DevIOKitTrace.h>
#include <DevIOKitValue.h>
#include <fstream>
#include <sstream>

namespace DevIO { namespace DynaSAMIE {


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
		m_equipment.setDuration(m_occurences == 0 ? DevIODuration() : m_duration / m_occurences);
		return Completed;
	}

	return startSubAction( new ActionWriteOneData(m_equipment, m_readWriteRequest->sObject[m_currentData]), this, &ActionWriteData::subActionWriteOneDataCompleted);
}

ActionWriteOneData::ActionWriteOneData(Equipment & equipment, DEVIO_SRV_OBJECT & sObject)
	: ActionData( equipment )
	, m_object(sObject)
{
}

std::string ActionWriteOneData::traceName() const
{
	return "writing one data";
}

Action::Result ActionWriteOneData::start()
{
	std::string command;
	m_failureReason = parseAddress(false, m_object, command, m_descNo);
	if (m_failureReason != DEVIO_OK)
		return Failed;

	if (commandList[m_descNo].needZero && m_equipment.needZero())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_WHITE, "\n Equipment(%s) : Zero needed (%s). Not transmitted.") % m_equipment.id % commandList[m_descNo].description;
		m_failureReason = DEVIO_NO_BD_REFRESH;
		return Completed;
	}

	if (m_descNo == 44)
	{
		std::string lastStreamingParameter = command.substr(4);
		size_t pos = lastStreamingParameter.find('&');
		if (pos != std::string::npos)
		{
			lastStreamingParameter.erase(pos);
			m_equipment.setLastStreamingParameter(lastStreamingParameter);
		}
	}

	if (commandList[m_descNo].fileRequest)
		return startSubAction( new ActionWriteFileData(m_equipment, m_object, m_descNo, command), this, &ActionWriteOneData::subActionWriteFileDataCompleted);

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
	
	if (commandList[m_descNo].writeResponse.empty())
	{
		Interface::global().eventManager.pushEvent(new EventChannel(m_equipment.id)); // Activer une déconnexion non sollicitée
		return m_failureReason == DEVIO_OK ? Completed : Failed;
	}

	m_equipment.startTimer();

	return m_failureReason == DEVIO_OK ? StillActive : Failed;
}

Action::Result ActionWriteOneData::processEvent(const EventChannel & evt)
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

	m_failureReason = parseResponse(false, m_object, m_response);

	if (m_failureReason == DEVIO_NO_DATA)
	{
		m_failureReason = DEVIO_OK;
		m_equipment.stopTimer();
		m_equipment.processUnsollicitedEvent(m_response);
		m_response = "";
		return Completed;
	}

	if (m_failureReason != DEVIO_OK)
		m_equipment.processUnsollicitedEvent(m_response);
	else
		m_equipment.stopTimer();

	m_response = "";

	if (m_descNo == 29)
		m_equipment.needZero( m_object.sValue.b != 0 );

	return m_failureReason == DEVIO_OK ? Completed : StillActive;
}

Action::Result ActionWriteOneData::subActionWriteFileDataCompleted(Result subActionResult, ActionWriteFileData & subAction)
{
	m_object.usState = subAction.failureReason();

	return subActionResult;
}


ActionWriteDateTime::ActionWriteDateTime(Equipment & equipment, bool d)
	: ActionData(equipment)
	, m_descNo(0)
	, m_date(d)
{
}

std::string ActionWriteDateTime::traceName() const
{
	return std::string("writing current ") + (m_date ? "date" : "time");
}

Action::Result ActionWriteDateTime::start()
{
	std::string command;
	DEVIO_SRV_OBJECT object;
	strcpy((PSZ) object.aucAddress, m_date ? "#41" : "#40");

	m_failureReason = parseAddress(false, object, command, m_descNo);
	if (m_failureReason != DEVIO_OK)
		return Failed;

	if (commandList[m_descNo].needZero && m_equipment.needZero())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_WHITE, "\n Equipment(%s) : Zero needed (%s). Not transmitted.") % m_equipment.id % commandList[m_descNo].description;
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

Action::Result ActionWriteDateTime::processEvent(const EventChannel & evt)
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

	TextValues textValues;
	std::string parameter;
	m_failureReason = parseResponse(false, m_descNo, m_response, parameter, textValues);

	if (m_failureReason == DEVIO_NO_DATA)
	{
		m_failureReason = DEVIO_OK;
		m_equipment.stopTimer();
		m_response = "";
		return Completed;
	}

	if (m_failureReason != DEVIO_OK)
		m_equipment.processUnsollicitedEvent(m_response);
	else
		m_equipment.stopTimer();

	m_response = "";

	return m_failureReason == DEVIO_OK ? Completed : StillActive;
}

ActionWriteFileData::ActionWriteFileData(Equipment & equipment, DEVIO_SRV_OBJECT & sObject, size_t d, const std::string& c)
	: ActionData( equipment )
	, m_object(sObject)
	, m_descNo(d)
	, m_command(c)
	, m_dataSent(false)
{
}

std::string ActionWriteFileData::traceName() const
{
	return "writing config file";
}

Action::Result ActionWriteFileData::start()
{
	DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(m_object.usType), m_object.sValue);
	std::string value;
	devioValue >> value;
	std::string fileName = Interface::global().configPath() + "\\" + (boost::format(commandList[m_descNo].fileFormat) % value).str();

	std::ifstream ifs(fileName.c_str(), std::ios::binary);
	if (!ifs)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : unable to open file <%s>") % m_equipment.id % fileName;
		m_failureReason = DEVIO_NO_OK;
		return Failed;
	}

	std::stringstream iss;
	iss << ifs.rdbuf();

	m_data = iss.str();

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
	
	if (commandList[m_descNo].writeResponse.empty())
	{
		Interface::global().eventManager.pushEvent(new EventChannel(m_equipment.id)); // Activer une déconnexion non sollicitée
		return m_failureReason == DEVIO_OK ? Completed : Failed;
	}

	m_equipment.startTimer();

	return m_failureReason == DEVIO_OK ? StillActive : Failed;
}

static std::string configFields(long flags)
{
	std::string reasons;
	while (flags != 0)
	{
		int flag = (flags & -flags);
		std::string reason;
		switch (flag)
		{
			case 1<<0:	reason = "BEGIN_FILE"; break;
			case 1<<1:	reason = "configurationName"; break;
			case 1<<2:	reason = "ssid"; break;
			case 1<<3:	reason = "psk"; break;
			case 1<<4:	reason = "band"; break;
			case 1<<5:	reason = "connectionTimeout"; break;
			case 1<<6:	reason = "ipMode"; break;
			case 1<<7:	reason = "hostNameState"; break;
			case 1<<8:	reason = "hostName"; break;
			case 1<<9:	reason = "wrenchIp"; break;
			case 1<<10:	reason = "wrenchMask"; break;
			case 1<<11:	reason = "wrenchGateway"; break;
			case 1<<12:	reason = "roaming"; break;
			case 1<<13:	reason = "tcpMode"; break;
			case 1<<14:	reason = "serverMaxClients"; break;
			case 1<<15:	reason = "serverPort"; break;
			case 1<<16:	reason = "hostIp"; break;
			case 1<<17:	reason = "hostPort"; break;
			case 1<<18:	reason = "wrenchPort"; break;
			case 1<<19:	reason = "eapState"; break;
			case 1<<20:	reason = "eapUserIdentity"; break;
			case 1<<21:	reason = "eapUserPassword"; break;
			case 1<<22:	reason = "eapPrivateKeyPassword"; break;
			case 1<<23:	reason = "END_OF_FILE"; break;
		}

		if (reasons != "" && reason != "")
			reasons += ",";
		reasons += reason;

		flags = flags & ~flag;
	}
	return reasons;
}

Action::Result ActionWriteFileData::processEvent(EventChannel const &evt)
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

	std::string parameter;
	TextValues textValues;

	if (parseResponse("[ER&_v?&_v?&_v]", "", m_response, parameter, textValues) == DEVIO_OK) // Erreur
	{
		std::string errorMessage;
		std::vector<std::string> msg(textValues.begin(), textValues.end());
		int err = atoi(msg[0].c_str());
		switch (err)
		{
		case 1:
			if (msg.size() < 2) break;
			errorMessage = "wrong parameter received (" + msg[1] + ")";
			break;
		case 2:
			if (msg.size() < 3) break;
			errorMessage = "wrong parameter number received (expected: " + msg[1] + ", actual: " + msg[2] + ")";
			break;
		case 3:
			errorMessage = "unknown command";
			break;
		case 4:
			errorMessage = "time out";
			break;
		case 5:
		{
			if (msg.size() < 2) break;
			long flags = atol(msg[1].c_str());
			errorMessage = "missing fields : " + configFields(flags);
			break;
		}
		case 6:
		{
			if (msg.size() < 2) break;
			long flags = atol(msg[1].c_str());
			errorMessage = "incorrect values in fields : " + configFields(flags);
			break;
		}
		default:
			break;
		}
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : Error: %s") % m_equipment.id % errorMessage;
		m_failureReason = DEVIO_NO_OK;

		m_equipment.stopTimer();
		return Failed;
	}

	if (!m_dataSent && parseResponse(false, 61, m_response, parameter, textValues) == DEVIO_OK) // [@W&x]
	{
		if (textValues.size() < 1 || commandList[m_descNo].fileWaitIndex != textValues.front())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : inconsistent reply. Expected: %s, received: %s") % m_equipment.id % commandList[m_descNo].fileWaitIndex % textValues.front();
			return Failed;
		}

		m_failureReason = DevIOLnkSend( (PSZ) m_equipment.id.channelInterface.c_str(),
									(PSZ) m_equipment.id.channelAddress.c_str(),
									(PSZ) m_equipment.id.equipmentCallAddress.c_str(),
									DEVIO_RID_SEND_WITH_NO_ACK,
									static_cast<ULONG>( m_data.size() ),
									(PBYTE) m_data.c_str(),
									m_equipment.id.handle );

		m_dataSent = true;

		if (m_failureReason != DEVIO_OK)
		{
			m_equipment.stopTimer();
			return Failed;
		}

		m_response = "";

		return StillActive;
	}

	m_failureReason = parseResponse(false, m_descNo, m_response, parameter, textValues);

	if (m_failureReason == DEVIO_NO_DATA)
	{
		m_failureReason = DEVIO_OK;
		m_equipment.stopTimer();
		m_equipment.processUnsollicitedEvent(m_response);
		m_response = "";
		return Completed;
	}

	if (m_failureReason != DEVIO_OK)
		m_equipment.processUnsollicitedEvent(m_response);
	else
		m_equipment.stopTimer();

	m_response = "";

	return m_failureReason == DEVIO_OK ? Completed : StillActive;
}


ActionWriteButton::ActionWriteButton(Equipment & equipment, bool s)
	: ActionData(equipment)
	, m_descNo(0)
	, m_short(s)
{
}

std::string ActionWriteButton::traceName() const
{
	return std::string("enabling ") + (m_short ? "short" : "long") + " button click";
}

Action::Result ActionWriteButton::start()
{
	std::string command;
	DEVIO_SRV_OBJECT object;
	memset( &object, 0, sizeof object );
	strcpy((PSZ) object.aucAddress, m_short ? "#63" : "#64");
	object.usType = DEVIO_DATA_BOOL;
	object.sValue.b = TRUE;

	m_failureReason = parseAddress(false, object, command, m_descNo);
	if (m_failureReason != DEVIO_OK)
		return Failed;

	if (commandList[m_descNo].needZero && m_equipment.needZero())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_WHITE, "\n Equipment(%s) : Zero needed (%s). Not transmitted.") % m_equipment.id % commandList[m_descNo].description;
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

Action::Result ActionWriteButton::processEvent(const EventChannel & evt)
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

	TextValues textValues;
	std::string parameter;
	m_failureReason = parseResponse(false, m_descNo, m_response, parameter, textValues);

	if (m_failureReason == DEVIO_NO_DATA)
	{
		m_failureReason = DEVIO_OK;
		m_equipment.stopTimer();
		m_response = "";
		return Completed;
	}

	if (m_failureReason != DEVIO_OK)
		m_equipment.processUnsollicitedEvent(m_response);
	else
		m_equipment.stopTimer();

	m_response = "";

	return m_failureReason == DEVIO_OK ? Completed : StillActive;
}

} }
