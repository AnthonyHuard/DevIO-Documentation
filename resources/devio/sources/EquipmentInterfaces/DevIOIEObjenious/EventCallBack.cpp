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
#include "CONNIT.h"


namespace DevIO { namespace ObjeniousIE {


//-----------------------------------------------------------------------------
// class EventCallBack
//-----------------------------------------------------------------------------
EventCallBack::EventCallBack(unsigned long receptionNumber, std::string data, std::string model)
	: m_receptionNumber( receptionNumber )
	, m_data(data)
	, m_model(model)
{
}

void EventCallBack::process()
{
	json_spirit::mValue JsonData;
	
	if(!json_spirit::read_string(m_data, JsonData))
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error Processing EventCallBack number:%d  json_spirit::read_string(%s)")% m_receptionNumber % m_data.c_str();
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\nProcessing EventCallBack number:%d model:%s data:\n%s")% m_receptionNumber % m_model.c_str() %json_spirit::write_string( JsonData, json_spirit::pretty_print ).c_str();
		json_spirit::mObject response = JsonData.get_obj();
		try
		{
			unsigned long long ullDevice_id = response["device_id"].get_uint64();
			std::ostringstream oss;
			oss << ullDevice_id;
			std::string device_id = oss.str();
			json_spirit::mObject device_properties = response["device_properties"].get_obj();
			std::string deveui = device_properties["deveui"].get_str();
			std::string type = response["type"].get_str();
			if(type != "uplink")
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Processing EventCallBack type of msg is not uplink number:%d for device_id:%s deveui:%s type:%s" )% m_receptionNumber % device_id.c_str() % deveui.c_str() % type.c_str();
				return ;
			}

			std::string payload_cleartext = response["payload_cleartext"].get_str();
			DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Processing EventCallBack number:%d for device_id:%s deveui:%s payload_cleartext:%s" )% m_receptionNumber % device_id.c_str() % deveui.c_str() % payload_cleartext.c_str();
			
			std::string device_eui = "["+deveui;
			if(m_model != "")
			{
				DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest = DevIOAutoRequestGeneric::createEmptyRequest(DEVIO_RID_HISTORICAL, sizeof(DEVIO_SRV_HISTORICAL));
				memset( historicalRequest.data(), 0, sizeof(historicalRequest) );
				historicalRequest->hEquipmentHandle = DEVIO_NO_HANDLE;
				device_eui.copy( (PSZ) historicalRequest->aucEquipmentAddress, DEVIO_LEN_ADDRESS_EQUIPMENT );
				historicalRequest->hHandle = DEVIO_NO_HANDLE;
				std::string historicalAddress = ADD_HISTO_OBJ;
				historicalAddress.copy( (PSZ) historicalRequest->sHistorical.aucDirFileEquipment, MAX_PATH );
		
				std::unique_ptr<DevIO::IoT::IDecoder> pDecoder( Interface::global().decoderFactory.createDecoder(&Interface::global(),m_model, historicalRequest, Interface::global().serverName()));
				if( pDecoder.get() == nullptr )
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Processing EventCallBack number:%d Decoder for %s not found !!") % m_receptionNumber % m_model;
					return ;
				}

				if(!pDecoder->MessageIsComplete(payload_cleartext))
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Processing EventCallBack number:%d payload_cleartext:%s is not a completed message") % m_receptionNumber % m_model;
					return ;
				}
			}

			EquipmentId equipmentId(device_eui);
			EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId);		
			if ( !equipment )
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
		}
		catch(const std::exception&)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error Processing EventCallBack number:%d Unexpected JSON structure ")% m_receptionNumber;
		}
	}
}
} }