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
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "EventCallBack.h"
#include "Interface.h"
#include "ActionUnsollData.h"
#include "ActionAcknowledgeUnsollData.h"

#include <DevIOKitXmlTimeZone.h>

namespace DevIO { namespace SigFoxIE {


//-----------------------------------------------------------------------------
// class EventUpLinkCallBack
//-----------------------------------------------------------------------------
EventCallBack::EventCallBack(unsigned long receptionNumber, std::string data, std::string model, bool Misc)
	: m_receptionNumber( receptionNumber )
	, m_data(data)
	, m_model(model)
	, m_Misc(Misc)
	, m_BiDir(false)
	, m_Ack(false)
	, m_Acknowledge(false)
	, m_OneDevice(false)
{
}

bool EventCallBack::oneDevice() const
{
	return( m_OneDevice || Interface::global().oneDevice());
}

void EventCallBack::process()
{
	json_spirit::mValue JsonData;
	
	if(!json_spirit::read_string(m_data, JsonData))
	{
		if(m_Misc)
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error Processing EventCallBack number:MISC json_spirit::read_string(%d)") % m_data.c_str();
		else
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error Processing EventCallBack number:%d  json_spirit::read_string(%d)")% m_receptionNumber % m_data.c_str();
	}
	else
	{
		json_spirit::mObject response = JsonData.get_obj();
		std::string downlinkAck="";
		try
		{
			downlinkAck = response["downlinkAck"].get_str();
			m_Acknowledge = true;
		}
		catch(const std::exception&)
		{
			m_Acknowledge = false;
		}

		std::string ack="";
		try
		{
			ack = response["ack"].get_str();
			m_BiDir = true;
		}
		catch(const std::exception&)
		{
			m_BiDir = false;
		}
		if(ack == "true")
			m_Ack = true;
		std::string OneDevice="";
		try
		{
			OneDevice = response["oneDevice"].get_str();
		}
		catch(const std::exception&)
		{
		}
		if(OneDevice == "true")
			m_OneDevice = true;
			
		try
		{
			std::string addressUTF8 = oneDevice() ? response["device"].get_str() : response["deviceType"].get_str();
			int addressUTF8Size = addressUTF8.size();
			std::string address = DevIO::kit::UTF8Toisolat1(DevIO::kit::XmlString(reinterpret_cast<const xmlChar *>(addressUTF8.c_str()), addressUTF8Size));
			if(m_Misc)
				DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Processing EventCallBack number:MISC for address:<%s>") % address.c_str();
			else
				DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Processing EventCallBack number:%d for address:<%s>")% m_receptionNumber % address.c_str();
			EquipmentId equipmentId(address);
			EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );
			if ( !equipment )
			{
				if(!m_Misc && !m_Acknowledge)
				{
					DevIO::kit::ScreenMsg( DEVIO_SCR_YELLOW, "\nProcessing EventCallBack number:%d Equipment(%s) not connected " )% m_receptionNumber  % equipmentId;	
					USHORT unsollicitedCallResult = DevIOReqUnsollicitedCall(
						(PSZ) Interface::global().serverName().c_str(),
						DEVIO_RID_UNSOLLICITED_CONNECTION,
						"",
						"",
						(PSZ) equipmentId.equipmentAddress.c_str(),
						""
						);
					if ( unsollicitedCallResult != DEVIO_OK )
					{
						DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error:%s Processing EventCallBack number:%d in DevIOReqUnsollicitedCall(UNSOLLICITED_CONNECTION, %s)")
							% DevIOStatus2Text((e_DEVIO_Status) unsollicitedCallResult)
							% m_receptionNumber
							% equipmentId.equipmentAddress;
						return;
					}
				}
				equipment = Interface::global().equipments.findOrCreate( equipmentId );
				if(!m_Misc && !m_Acknowledge)
				{
					equipment->setInactivityTimeout(10);
					equipment->setConnected(true);
					try{
						std::string device = response["device"].get_str();
						equipment->m_devicesCallback.insert(device);
					}
					catch(const std::exception&)
					{
						DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error Processing EventCallBack number:%d  no device ")% m_receptionNumber;
					}
				}
			}
			if(!m_Misc && m_Ack)
			{
				try{
					std::string data = response["data"].get_str();
					std::string device = response["device"].get_str();
					Equipment::s_BIDIR sdataCtx;
					sdataCtx.ctx = m_receptionNumber;
					sdataCtx.message = data;
					Equipment::itDownlinkToDo it = equipment->m_DownlinkToDo.end();
					for(it = equipment->m_DownlinkToDo.begin();it != equipment->m_DownlinkToDo.end();it++)
					{
						if( boost::iequals(device.c_str(), (it->first).c_str()) )
							break;		
					}
					if(it != equipment->m_DownlinkToDo.end() )
						equipment->m_DownlinkToDo.erase(it);
					equipment->m_DownlinkToDo.insert(Equipment::DownlinkToDo_Pair(device,sdataCtx));
				}
				catch(const std::exception&)
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error Processing EventCallBack number:%d no data or no device ")% m_receptionNumber;
				}
			}


			if(!m_Misc && m_BiDir && !m_Ack)
			{
				DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN, "\nProcessing EventCallBack number:%d can ack directly this BIBIR callBack with HTTP.NO_CONTENT " )% m_receptionNumber ;	
				Interface::global().setDownlinks(m_receptionNumber, 204, "");
			}
			if(Interface::global().UnsolicitedData() || m_Misc)
			{
				if(!m_Acknowledge)
					equipment->startAction( new ActionUnsollData(*equipment, m_receptionNumber, JsonData, m_model, m_Misc) );
				else
					equipment->startAction( new ActionAcknowledgeUnsollData(*equipment, m_receptionNumber, JsonData, m_Misc) );
			}
		}
		catch(const std::exception&)
		{
			if(m_Misc)
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error Processing EventCallBack number:MISC no devicetype ")% m_receptionNumber;
			else
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error Processing EventCallBack number:%d no devicetype ")% m_receptionNumber;
		}
	}
}
} }