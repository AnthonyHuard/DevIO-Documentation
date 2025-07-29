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

#include "stdafx.h"
#include "ActionUnsollData.h"
#include "Equipment.h"
#include "Interface.h"
#include "ATIM.h"

namespace DevIO { namespace SigFoxIE {


// class ActionConnect
ActionUnsollData::ActionUnsollData(Equipment & equipment, int receptionNumber, json_spirit::mValue data, const std::string& model, bool Misc)
	: Action( equipment )
	, m_receptionNumber( receptionNumber )
	, m_data( data )
	, m_Misc( Misc )
	, m_model( model )
{
}

std::string ActionUnsollData::traceName() const
{
	if(m_Misc)
		return "replaying unsollicited Data";
	return "receiving unsollicited Data";
}

void ActionUnsollData::clean()
{
	Action::clean();
}

Action::Result ActionUnsollData::start()
{
	/*{
			"data" : "cf20264d29e50c07",
			"decoders" : [
				{
					"18DF8" : "ACW-v2-TM2"
				},
				{
					"18DF3" : "ACW-v2-TM2"
				}
			],
			"device" : "18DF8",
			"deviceType" : "ADAC",
			"time" : "1460728700"
	}*/
	try{
		json_spirit::mObject response = m_data.get_obj();
		std::string device = response["device"].get_str();
		std::string time = response["time"].get_str();  
		std::string data = response["data"].get_str();
		std::string snr = response["snr"].get_str();
		std::string rssi = "";
		std::string decoder = "";
		std::string parameter = "";
		std::string fullDeviceId = "";
		int nbDecoderFound = 0;
		bool Isrssi=false;

		json_spirit::mObject::iterator it = response.find("rssi");
		if(it != response.end())
		{
			rssi = response["rssi"].get_str();
			Isrssi = true;
		}

		boost::regex expr("([A-Z0-9]+)\\[([A-Z0-9]{2,})\\]");
		try {
			json_spirit::mArray decoders = response["decoders"].get_array();
			for(unsigned int i=0;i<decoders.size();i++)
			{
				json_spirit::mObject devicedecoder = decoders[i].get_obj();

				for (json_spirit::mObject::iterator it = devicedecoder.begin(); it != devicedecoder.end(); ++it)
				{
					bool found=false;
					std::string propertyName = it->first;
					boost::smatch result;
					if(boost::regex_match(propertyName, result, expr ))
					{
						std::string gatewayId = result.str(1);
						if(device == gatewayId)
						{
							std::string deviceId = result.str(2);
							if(data.size() >= 24)
							{
								if(_stricmp((data.substr(22, 2)).c_str(),(deviceId.substr(deviceId.length() - 2, 2)).c_str())==0)
								{
									found=true;
								}
							}
						}
					}
					else if(boost::iequals(device.c_str(), propertyName.c_str()))
					{
						found=true;
					}

					if(found)
					{
						fullDeviceId  = propertyName;
						decoder = it->second.get_str();
						++nbDecoderFound;
						json_spirit::mObject::iterator itp = devicedecoder.find("parameter");
						if(itp != devicedecoder.end())
							parameter = itp->second.get_str();
					}
				}
			}
		}
		catch (const std::exception&)
		{
			decoder = "";
		}

		if (nbDecoderFound > 1)
			decoder = "";

		if (decoder == "")
			decoder = m_model;

		if(decoder == "")
		{
			if(m_Misc)
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nActionUnsollData Equipment(%s): MISC Message can't find decoder for device\"%s\"") % m_equipment.id % device;
			else
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nActionUnsollData Equipment(%s): unsollicited Message(%d) can't find decoder for device\"%s\"") % m_equipment.id % m_receptionNumber % device;
			return Failed;
		}

		device = fullDeviceId;

		if(m_Misc)
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\nActionUnsollData Equipment(%s): MISC Message find device\"%s\" decoder : %s") % m_equipment.id % device % decoder;
		else
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\nActionUnsollData Equipment(%s): unsollicited Message(%d) find device\"%s\" decoder : %s") % m_equipment.id % m_receptionNumber % device % decoder;

		DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest = DevIOAutoRequestGeneric::createEmptyRequest(DEVIO_RID_HISTORICAL, sizeof(DEVIO_SRV_HISTORICAL));
		memset( historicalRequest.data(), 0, sizeof(historicalRequest) );
		historicalRequest->hEquipmentHandle = DEVIO_NO_HANDLE;
		m_equipment.id.equipmentAddress.copy( (PSZ) historicalRequest->aucEquipmentAddress, DEVIO_LEN_ADDRESS_EQUIPMENT );
		historicalRequest->hHandle = DEVIO_NO_HANDLE;
		std::string historicalAddress = device + "_H";
		historicalAddress.copy( (PSZ) historicalRequest->sHistorical.aucDirFileEquipment, MAX_PATH );
		
		std::unique_ptr<DevIO::IoT::IDecoder> pDecoder( Interface::global().decoderFactory.createDecoder(&Interface::global(),decoder, historicalRequest, Interface::global().serverName(), 0, m_equipment.kamstrupKey()));
		if( pDecoder.get() == nullptr )
		{
			if(m_Misc)
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nActionUnsollData Equipment(%s): Misc Message(%d) Decoder(%d) Not Found !!") % m_equipment.id % decoder;
			else
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nActionUnsollData Equipment(%s): unsollicited Message(%d) Decoder(%d) Not Found !!") % m_equipment.id % m_receptionNumber % decoder;
			return Failed;
		}
		TransformForDecoder(device,time,data,snr,rssi,Isrssi);
		pDecoder->DecodeMessage(m_dataArray);
		pDecoder->SendUnsollData(parameter);
		pDecoder->SendUnsollRealTimeData();
	}
	catch(const std::exception&)
	{
		if(m_Misc)
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nActionUnsollData Equipment(%s): Cant Read Misc Message") % m_equipment.id;
		else
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nActionUnsollData Equipment(%s): Cant Read unsollicited Message(%d)") % m_equipment.id % m_receptionNumber;
		return Failed;
	}
	return Completed;
}
void ActionUnsollData::TransformForDecoder(std::string device,std::string time,std::string data,std::string snr,std::string rssi,bool Isrssi)
{
	json_spirit::mObject dataObj;
	dataObj["data"] = data.c_str();
	dataObj["device"] = device.c_str();
	dataObj["snr"] = snr.c_str();
	if(Isrssi)
	{
		dataObj["rssi"] = rssi.c_str();
	}
	std::istringstream sst(time);
	int itime;
	sst >> itime;
	dataObj["time"] = itime;
	m_dataArray.push_back(dataObj);
}
}}
