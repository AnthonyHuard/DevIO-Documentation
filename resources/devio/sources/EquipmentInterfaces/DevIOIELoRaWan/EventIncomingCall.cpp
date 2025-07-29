//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2018					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4251 )
#endif

#include "stdafx.h"
#include "EventIncomingCall.h"
#include "Interface.h"
#include "Equipments.h"
#include "ActionIncomingCall.h"

namespace DevIO { namespace LoRaWANIE {

EventIncomingCall::EventIncomingCall(DevIOAutoRequest<DEVIO_SRV_SEND> channelData)
	: m_data( channelData )
	, m_equipmentAddress("")
{
}

void EventIncomingCall::process()
{
	if(!decodeChannelData())
		return;

	EquipmentId equipmentId(
		reinterpret_cast<const unsigned char *>(m_data.source()),
		m_data->aucChannelAddress, 
		reinterpret_cast<const unsigned char *>(m_equipmentAddress.c_str()),
		m_data->aucEquipmentCallAddress );

	bool create = false;
	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );
	if(!equipment)
	{
		equipment = Interface::global().equipments.findOrCreate( equipmentId );
		create = true;
	}

	equipment->pushBackMsgInfo(m_msgInfo);
	if(create)
		equipment->startAction( new ActionIncomingCall(*equipment) );
	else
	{
		//MAJ de la CallAddress avec celle du dernier Message;
		equipment->id.equipmentCallAddress = equipmentId.equipmentCallAddress;
		DevIO::kit::ScreenMsg( DEVIO_SCR_YELLOW, "\nProcessing EventIncomingCall Equipment(%s) connected " )% equipmentId;	
		USHORT unsollicitedIoCtrl = DevIOReqUnsollicitedIoCtrl((PSZ) Interface::global().serverName().c_str(),
																(PSZ) equipmentId.equipmentAddress.c_str(),
																equipment->getEquipmentHandle(),
																Interface::global().ioctrl());
		if ( unsollicitedIoCtrl!= DEVIO_OK )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error:%s Processing EventIncomingCall in DevIOReqUnsollicitedIoCtrl( %s, %s )")
				% DevIOStatus2Text((e_DEVIO_Status) unsollicitedIoCtrl)
				% equipmentId.equipmentAddress
				% Interface::global().ioctrl();
		}
	}
}

bool EventIncomingCall::decodeChannelData()
{
	if(!getmsgInfos())
		return false;

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Message received: [<%s><%s><%s>]")% m_msgInfo.topicName %m_msgInfo.qos % m_msgInfo.frame;

	json_spirit::mValue jsonData;
	if(!json_spirit::read_string(m_msgInfo.frame, jsonData))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n decodeChannelData: JSON data error") ;
		return false;
	}

	if(jsonData.is_null())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n decodeChannelData: JSON data is_null !!");
		return false;
	}

	m_msgInfo.obj = jsonData.get_obj();
	//Get device EUI
	if(!getdevEui(m_msgInfo.devEUI,m_msgInfo.obj))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n decodeChannelData: JSON data error(devEUI not found");
		return false;
	}

	//Get equipment address
	Interface::global().dataBase()->ExecuteQueryEquipmentAddress(m_msgInfo.devEUI, m_equipmentAddress);
	if(m_equipmentAddress.empty() && Interface::global().oneDevice())
		m_equipmentAddress = m_msgInfo.devEUI;

	if(m_equipmentAddress.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n decodeChannelData: EquipmentAddress not found for %s")%m_msgInfo.devEUI;
		return false;
	}
	return true;
}

bool EventIncomingCall::getmsgInfos()
{
	m_msgInfo.frame = std::string((PSZ)m_data->abyFrame, m_data->ulNumberOfByte);
	if (m_msgInfo.frame.empty())
		return false;

	std::size_t found = m_msgInfo.frame.find('\0');
	if (found != std::string::npos)
	{
		if (found > 0 && (found + 1 < m_msgInfo.frame.length()))
		{
			m_msgInfo.topicName = m_msgInfo.frame.substr(0, found );
			m_msgInfo.frame.erase(0, found + 1);
			std::size_t foundQos = m_msgInfo.frame.find('\0');
			if ((foundQos != std::string::npos) && (foundQos > 0) && (foundQos + 1 < m_msgInfo.frame.length()))
			{
				m_msgInfo.qos = m_msgInfo.frame.substr(0, foundQos);
				m_msgInfo.frame.erase(0, foundQos + 1);

				std::size_t foundmsgid = m_msgInfo.frame.find('\0');
				if ((foundmsgid != std::string::npos) && (foundmsgid > 0) && (foundmsgid + 1 < m_msgInfo.frame.length()))
				{
					m_msgInfo.msgid= m_msgInfo.frame.substr(0, foundmsgid);
					m_msgInfo.frame.erase(0, foundmsgid + 1);
				}
				else
					return false;
			}
			else
				return false;
		}
		else
		{	
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n Buffer(%s): topic or qos not found") % m_msgInfo.frame;
			return false;
		}
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n Buffer(%s) error") % m_msgInfo.frame;
		return false;
	}

	return true;
}

bool EventIncomingCall::getdevEui(std::string & deveui,json_spirit::mObject obj)
{
	json_spirit::mObject::iterator it = obj.find("deveui");
	if (it != obj.end())
	{
		deveui = it->second.get_str();
		return true;
	}

	it = obj.find("endDevice");
	if (it != obj.end())
	{
		json_spirit::mObject::iterator it2 = it->second.get_obj().find("devEui");
		if (it2 != it->second.get_obj().end())
		{
			deveui = it2->second.get_str();
			return true;
		}
	}

	return false;
}
}}