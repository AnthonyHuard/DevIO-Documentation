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
#include "DefineSigfoxV2.h"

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
	try {
		json_spirit::mObject response = m_data.get_obj();
		std::string device = response["device"].get_str();
		std::string time = response["time"].get_str();  
		std::string data = response["data"].get_str();
		std::string decoder = "";
		std::string parameter = "";
		std::string fullDeviceId = "";
		std::string lqi = "";
		try {
			lqi = response["lqi"].get_str();
		}
		catch (const std::exception&)
		{

		}
		std::string seqNumber = "";
		try {
			seqNumber = response["seqNumber"].get_str();
		}
		catch (const std::exception&)
		{

		}
		std::string ack = "";
		try {
			ack = response["ack"].get_str();
		}
		catch (const std::exception&)
		{

		}
		int nbDecoderFound = 0;
		double snr=0;
		double rssi=0;

		json_spirit::mObject::iterator it = response.find("rssi");
		if (it != response.end() && it->second.type() == json_spirit::str_type && !it->second.is_null())
		{
			std::string sRSSI = it->second.get_str();
			if(!sRSSI.empty() && boost::regex_match(sRSSI, boost::regex("^[+|-]?[0-9]+(\\.[0-9]+)?([e|E][-|+]?[0-9]+)?")))
				rssi = std::stod(sRSSI.c_str());
		}

		try
		{
			json_spirit::mArray duplicates = response["duplicates"].get_array();
			for (unsigned int i = 0; i < duplicates.size(); i++)
			{
				json_spirit::mObject station = duplicates[i].get_obj();
				auto it = station.find("rssi");
				if (it != station.end() && it->second.type() == json_spirit::real_type && !it->second.is_null())
				{
					if (rssi == 0)
						rssi = it->second.get_real();
					else if (it->second.get_real() > rssi)
						rssi = it->second.get_real();
				}

				it = station.find("snr");
				if (it != station.end() && it->second.type() == json_spirit::real_type && !it->second.is_null())
				{
					if (snr == 0)
						snr = it->second.get_real();
					else if (it->second.get_real() > snr)
						snr = it->second.get_real();
				}
			}
		}
		catch (const std::exception&)
		{

		}

		boost::regex expr("([A-Z0-9]+)\\[([A-Z0-9]{2,})\\]");
		try 
		{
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

		if(fullDeviceId != "")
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
		
		//Récupérer les paramètres depuis la base de données SQLite.
		std::string parameters = "";
		Interface::global().dataBase()->ExecuteQueryParameters(device, parameters);
		if(parameters == "") //sinon depuis le champ parameter des anciennes callbacks
			parameters = parameter;
		
		std::unique_ptr<DevIO::IoT::IDecoder> pDecoder( Interface::global().decoderFactory.createDecoder(&Interface::global(), decoder, historicalRequest, Interface::global().serverName() , 0, parameters));
		if( pDecoder.get() == nullptr )
		{
			if(m_Misc)
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nActionUnsollData Equipment(%s): Misc Message(%d) Decoder(%d) Not Found !!") % m_equipment.id % decoder;
			else
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nActionUnsollData Equipment(%s): unsollicited Message(%d) Decoder(%d) Not Found !!") % m_equipment.id % m_receptionNumber % decoder;
			return Failed;
		}
		TransformForDecoder(device, time, data, lqi, seqNumber, rssi, snr,ack, m_Misc);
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
void ActionUnsollData::TransformForDecoder(std::string device, std::string time, std::string data, std::string lqi, std::string seqNumber, double rssi, double snr, std::string ack, bool bMisc)
{
	json_spirit::mObject dataObj;
	dataObj["data"] = data.c_str();
	dataObj["device"] = device.c_str();
	std::istringstream sst(time);
	unsigned long long  lltime;
	sst >> lltime;
	lltime = lltime * 1000;
	dataObj["time"] = lltime;
	if (lqi.length())
	{
		if (boost::iequals(lqi.c_str(), "Limit"))
		{
			dataObj["lqi"] = DevIO::IoT::IDecoder::LIMIT;
		}
		else if (boost::iequals(lqi.c_str(), "Average"))
		{
			dataObj["lqi"] = DevIO::IoT::IDecoder::AVERAGE;
		}
		else if (boost::iequals(lqi.c_str(), "Good"))
		{
			dataObj["lqi"] = DevIO::IoT::IDecoder::GOOD;
		}
		else if (boost::iequals(lqi.c_str(), "Excellent"))
		{
			dataObj["lqi"] = DevIO::IoT::IDecoder::EXCELLENT;
		}
		else
			dataObj["lqi"] = atoi(lqi.c_str());
	}
	if (seqNumber.length())
		dataObj["seqNumber"] = atoi(seqNumber.c_str());	
	if( rssi != 0)
		dataObj["rssi"] = rssi;	
	if( snr != 0)
		dataObj["snr"] = snr;
	if (!bMisc)
	{
		if (ack == "true")
			dataObj["downlinkAllowed"] = "true";
		else
			dataObj["downlinkAllowed"] = "false";
	}
	m_dataArray.push_back(dataObj);
}
}}
