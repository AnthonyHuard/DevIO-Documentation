//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "Equipment.h"
#include "ActionWriteData.h"
#include "Connit.h"
#include "STREGA.h"
#include "NKE.h"

namespace DevIO { namespace ObjeniousIE {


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

	if (m_readWriteRequest->sHeader.usAcces == DEVIO_PERIODIC &&
		m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT_OUTPUT)
	{
		// Un input/output périodique ne fait que du read
		setAllDataState( DEVIO_NO_BD_REFRESH );
		return Completed;
	}

	if (m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad IO Type for output")
			% m_equipment.id;
		setAllDataState( DEVIO_ILLEGAL );
		return Failed;
	}

	std::string blocAddress((PSZ)m_readWriteRequest->aucBlocAddress);
	std::stringstream ssDownlink;

	if (m_readWriteRequest->usNumberOfData == 1)
	{
		std::string dataAddr = std::string((PSZ) m_readWriteRequest->sObject[0].aucAddress);
		boost::regex reRelayxCMD(ADD_RELAYx_CMD_RE); boost::smatch mr;
		boost::regex reRealyxToggle(ADD_RELAYx_TOGGLE_RE);
	
		if(strstr(dataAddr.c_str(),ADD_PAY_LOAD_W))
			ssDownlink << std::string((char*) m_readWriteRequest->sObject[0].sValue.sBuffer.pvData, (size_t)  m_readWriteRequest->sObject[0].sValue.sBuffer.usLength );
		else if(strstr(dataAddr.c_str(),ADD_VALVE_CMD))
			ssDownlink << std::string(m_readWriteRequest->sObject[0].sValue.b ? "01":"00");
		else if(strstr(dataAddr.c_str(),ADD_MODE_CMD))
		{	
			byte mode =  m_readWriteRequest->sObject[0].sValue.by;
			if(mode > 5)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): ModeCMD greater than 5") % m_equipment.id;
				return Failed;
			}

			ssDownlink << "11050013005520";
			ssDownlink << std::hex << std::setfill('0') 
					   << std::setw(2) << (USHORT)mode;
		}
		else if(boost::regex_match(dataAddr, mr, reRelayxCMD))
		{
			bool relayCmd = m_readWriteRequest->sObject[0].sValue.b;
			int index = atoi(mr.str(1).c_str());
			ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (((index - 1) & 0x07 )<< 5) + 0x11;
			ssDownlink << "500006" << std::string(relayCmd ? "01":"00");
		}
		else if(boost::regex_match(dataAddr, mr, reRealyxToggle))
		{
			bool relayToggle = m_readWriteRequest->sObject[0].sValue.b;
			int index = atoi(mr.str(1).c_str());
			if(relayToggle)
			{
				ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (((index - 1) & 0x07) << 5) + 0x11;
				ssDownlink << "50000602";
			}
			else
				ssDownlink << "";
		}
		else
		{
			setAllDataState( DEVIO_NOT_SUPPORTED );
			return Completed;
		}
	}
	else if((m_readWriteRequest->usNumberOfData == 2) && (blocAddress.find("_PULSE") != std::string::npos))
	{
		boost::regex reRelayxPulse(ADD_RELAYx_PULSE_RE); boost::smatch mr;
		for(USHORT usCmp = 0 ; usCmp < m_readWriteRequest->usNumberOfData ; usCmp++)
		{
			std::string dataAddr = std::string((PSZ) m_readWriteRequest->sObject[usCmp].aucAddress);
			if(boost::regex_match(dataAddr, mr, reRelayxPulse))
			{
				bool relayPulse = m_readWriteRequest->sObject[usCmp].sValue.b;
				int index = atoi(mr.str(1).c_str());
				USHORT usIndexRelayPulseTime;
				if(relayPulse && findAddress(m_readWriteRequest.data(), (boost::format(ADD_RELAYx_PULSETIME) % index).str(), &usIndexRelayPulseTime))
				{
					ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (((index - 1) & 0x07) << 5) + 0x11;
					ssDownlink << "500006F0";
					ssDownlink << std::hex << std::setfill('0') 
							   << std::setw(2) << (USHORT)m_readWriteRequest->sObject[usIndexRelayPulseTime].sValue.by;
				}
			}
		}
	}
	else
	{
		setAllDataState( DEVIO_NOT_SUPPORTED );
		return Completed;
	}

	
	std::string downlinkDataToSend = ssDownlink.str();
	if (downlinkDataToSend == "")
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s): no DOWNLINK to do") % m_equipment.id;
		setAllDataState( DEVIO_NO_BD_REFRESH );
		return Completed;
	}
	else
	{
		json_spirit::mObject Downlink;
		Downlink["cleartext"] = downlinkDataToSend;
		Downlink["confirmed"] = true;
		
		if(m_equipment.usePort())
		{
			json_spirit::mObject protocol_data;
			protocol_data["port"] = m_equipment.getPort();
			Downlink["protocol_data"] = protocol_data;
		}

		return startSubAction( new ActionHttpPost(m_equipment, "devices/" + m_equipment.getDeviceId() + "/downlinks", Downlink), this, &ActionWriteData::subActionHttp);
	}
	
	setAllDataState( DEVIO_NOT_SUPPORTED );
	return Completed;
}
Action::Result ActionWriteData::subActionHttp(Result subActionResult, ActionHttp & subAction)
{
	if (subActionResult == Failed || subAction.httpStatus() != 202 || subAction.responseValue().type() != json_spirit::obj_type)
	{
		setAllDataState(DEVIO_ILLEGAL/*httpStatusToDevioStatus(subAction.httpStatus())*/);
		return Failed;
	}
	setAllDataState( DEVIO_OK );
	return Completed;
}

bool ActionWriteData::findAddress(PDEVIO_SRV_READWRITE pRequest, std::string address, PUSHORT pusIndexfound)
{
	for (*pusIndexfound = 0; *pusIndexfound < pRequest->usNumberOfData; (*pusIndexfound)++ )
	{
		DEVIO_SRV_OBJECT& object = pRequest->sObject[*pusIndexfound];
		std::string dataAdr((PSZ)object.aucAddress);
		if (dataAdr == address)
			return true;
		else
		{
			size_t found = dataAdr.find(ADD_RESS_SEPARATOR);
			if (found != std::string::npos)
			{
				std::string key = dataAdr.substr(found+1);
				if (key == address)
					return true;
			}
		}
	}
	return false;
}
} }
