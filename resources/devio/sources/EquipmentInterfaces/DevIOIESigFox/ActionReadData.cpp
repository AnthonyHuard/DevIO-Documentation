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
#include "ActionReadData.h"
#include "Equipment.h"
#include "ATIM.h"
#include "ENLESS.h"
#include "interface.h"

namespace DevIO { namespace SigFoxIE {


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
		setAllDataState( DEVIO_NO_BD_REFRESH );
		return Failed;
	}

	if (m_readWriteRequest->sObject[0].usTypeIO != DEVIO_INPUT &&
		m_readWriteRequest->sObject[0].usTypeIO != DEVIO_INPUT_OUTPUT)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad IO Type for input") % m_equipment.id;
		setAllDataState( DEVIO_ILLEGAL );
		return Failed;
	}

	std::string blocAdr((PSZ)m_readWriteRequest->aucBlocAddress);
	size_t found = blocAdr.find(ADD_RESS_SEPARATOR);

	if( found == std::string::npos )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad Bloc Address") % m_equipment.id;
		setAllDataState( DEVIO_BAD_PARAMETERS );
		return Failed;

	}
	std::string deviceId = blocAdr.substr(0,found);

	if( boost::iequals(blocAdr.substr(found+1), ADD_INFORMATION) )
	{
		if(!m_equipment.m_DownlinkToDo.size())
		{
			if(!m_equipment.m_devicesCallback.size())
				return startSubAction( new ActionHttpGet(m_equipment, "devices/"+ deviceId), this, &ActionReadData::subActionHttpGetCompleted);
			else
			{
				Equipment::itDevicesCallback it = m_equipment.m_devicesCallback.end();
				for(it = m_equipment.m_devicesCallback.begin();it != m_equipment.m_devicesCallback.end();it++)
				{
					if( boost::iequals(deviceId.c_str(), (*it).c_str()) )
						return startSubAction( new ActionHttpGet(m_equipment, "devices/"+ deviceId), this, &ActionReadData::subActionHttpGetCompleted);	
				}
				DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s): give priority to the Bloc INFO of the callback(s)") % m_equipment.id;
				setAllDataState( DEVIO_NO_BD_REFRESH );
				return Completed;
			}

		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s): give priority to DOWNLINK Blocs") % m_equipment.id;
			setAllDataState( DEVIO_NO_BD_REFRESH );
			return Completed;
		}
	}
	else if( boost::iequals(blocAdr.substr(found+1), ADD_DOWNLINK) )
	{
		Equipment::itDownlinkToDo it = m_equipment.m_DownlinkToDo.end();
		for(it = m_equipment.m_DownlinkToDo.begin();it != m_equipment.m_DownlinkToDo.end();it++)
		{
			if( boost::iequals(deviceId.c_str(), (it->first).c_str()) )
				break;		
		}
		if(it != m_equipment.m_DownlinkToDo.end())
		{
			std::string Model;
			Interface::global().parameters[Interface::ParamBlocModel].in((PSZ)m_readWriteRequest->aucBlocParameters).getValue(Model);
			Equipment::s_BIDIR structDownlink = it->second;
			std::string DownlinkDataToSend = Interface::global().EncoderFactory.DownlinkEncoder(structDownlink.message,m_readWriteRequest.data(),Model);
			if(DownlinkDataToSend == "")
			{
				Interface::global().setDownlinks(it->second.ctx,204,"");
			}
			else
			{
				json_spirit::mObject Downlink;
				json_spirit::mObject DownlinkData;
				DownlinkData["downlinkData"] = DownlinkDataToSend.c_str();
				Downlink[deviceId.c_str()] = DownlinkData;
				Interface::global().setDownlinks(it->second.ctx,200,json_spirit::write_string( (const json_spirit::mValue &) Downlink ));
			}
			m_equipment.m_DownlinkToDo.erase(it);
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s): not find a DOWNLINK to do for device(%s)") % m_equipment.id % deviceId;
			setAllDataState( DEVIO_NO_BD_REFRESH );
		}
		return Completed;
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad Suffix Bloc Address") % m_equipment.id;
	setAllDataState( DEVIO_BAD_PARAMETERS );
	return Failed;
}

Action::Result ActionReadData::subActionHttpGetCompleted(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed  || subAction.httpStatus() != 200  || subAction.responseValue().type() != json_spirit::obj_type )
	{
		setAllDataState( httpStatusToDevioStatus(subAction.httpStatus()) );
		return Failed;
	}

	json_spirit::mObject obj = subAction.responseValue().get_obj();
	setInfos(obj);
	return Completed;
}

void ActionReadData::setInfos(json_spirit::mObject& obj)
{
	DevIOTime now = DevIOTime::now();
	for ( unsigned short i = 0; i < m_readWriteRequest->usNumberOfData; ++i )
	{
		std::string DataAdr((PSZ)m_readWriteRequest->sObject[i].aucAddress);
		size_t found = DataAdr.find(ADD_RESS_SEPARATOR);

		m_readWriteRequest->sObject[i].sTime = now;
		m_readWriteRequest->sObject[i].usState = DEVIO_OK;

		if( found != std::string::npos )
		{
			std::string key = DataAdr.substr(found+1);

			if(key == ADD_LAST_MESSAGE)
			{
				try
				{
					m_readWriteRequest->sObject[i].sValue.ul = static_cast<unsigned long>(obj["last"].get_uint64());
				}
				catch(const std::exception&)
				{
					m_readWriteRequest->sObject[i].usState = DEVIO_NOT_FOUND;
				}
			}
			else if(key == ADD_AVERAGE_SNR)
			{
				try
				{
					m_readWriteRequest->sObject[i].sValue.d = obj["averageSnr"].get_real();
				}
				catch(const std::exception&)
				{
					m_readWriteRequest->sObject[i].usState = DEVIO_NO_BD_REFRESH;
				}
			}
			else if(key == ADD_AVERAGE_RSII)
			{
				try
				{
					m_readWriteRequest->sObject[i].sValue.d = obj["averageRssi"].get_real();
				}
				catch(const std::exception&)
				{
					m_readWriteRequest->sObject[i].usState = DEVIO_NO_BD_REFRESH;
				}
			}
			else if(key == ADD_STATE)
			{
				try
				{
					m_readWriteRequest->sObject[i].sValue.by = obj["state"].get_int();
				}
				catch(const std::exception&)
				{
					m_readWriteRequest->sObject[i].usState = DEVIO_NOT_FOUND;
				}
			}
			else if(key == ADD_ACTIVATION_TIME)
			{
				try
				{
					m_readWriteRequest->sObject[i].sValue.ul = static_cast<unsigned long >(obj["activationTime"].get_uint64()/1000);
				}
				catch(const std::exception&)
				{
					m_readWriteRequest->sObject[i].sValue.ul = 0;
				}
			}
			else if(key == ADD_TOKEN_TYPE)
			{
				try
				{
					if(obj["tokenType"].get_str() == "CONTRACT")
						m_readWriteRequest->sObject[i].sValue.by= CONTRACT;
					else if( obj["tokenType"].get_str() == "FREE")
						m_readWriteRequest->sObject[i].sValue.by= FREE;
					else
						m_readWriteRequest->sObject[i].sValue.by = NO_TOKEN;
				}
				catch(const std::exception&)
				{
					m_readWriteRequest->sObject[i].sValue.by = NO_TOKEN;
				}
			}
			else if(key == ADD_FREE_MESSAGES)
			{
				try
				{
					m_readWriteRequest->sObject[i].sValue.i = obj["freeMessages"].get_int();
				}
				catch(const std::exception&)
				{
					m_readWriteRequest->sObject[i].sValue.i = -1;
				}
			}
			else if(key == ADD_TOKEN_END)
			{
				try
				{
					m_readWriteRequest->sObject[i].sValue.ul = static_cast<unsigned long >(obj["tokenEnd"].get_uint64()/1000);
				}
				catch(const std::exception&)
				{
					m_readWriteRequest->sObject[i].sValue.ul = 0;
				}
			}
			else
			{
				m_readWriteRequest->sObject[i].usState = DEVIO_NOT_SUPPORTED;
			}
		}
		else
		{
			m_readWriteRequest->sObject[i].usState = DEVIO_BAD_CONFIG;
		}
	}
}

} }
