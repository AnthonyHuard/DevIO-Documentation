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
   #pragma warning( disable : 4275 4786 4503 4251 4250 )
#endif
#include "stdafx.h"
#include "DefineSigfoxV2.h"
#include "ActionDiscoveryReOrg.h"

namespace DevIO { namespace SigFoxIE {

// class ActionDiscoveryReOrg

ActionDiscoveryReOrg::ActionDiscoveryReOrg(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest)
	: ActionDiscovery( equipment , discoveryRequest)
	
{
	m_destinationDevicesCanBeReplaced.clear();
	TokenOrderMap.clear();
	m_DevicesToBeReplaced.clear();
	transfertJobIdForReplace = "";
}

std::string ActionDiscoveryReOrg::traceName() const
{
	return "discovering equipment with Backend reorganization";
}

Action::Result ActionDiscoveryReOrg::start()
{
	if ( !checkEquipmentConnected() )
	{
		AckRequestWithError( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if( !Interface::global().dataBase()->BackUp())
	{
		AckRequestWithError( DEVIO_BAD_CONFIG );
		return Failed;
	}

	USHORT usErreur = DEVIO_BAD_OBJECT;
	if (!m_equipment.forceOneDevice())
		usErreur = getDevicesOfFile();
	if ((usErreur == DEVIO_BAD_OBJECT || usErreur == DEVIO_ERROR_OPEN) && m_equipment.oneDevice())
	{
		s_DEVICE_INFO deviceData;

		deviceData.Model = m_equipment.equipmentType();
		deviceData.FullAddress = m_equipment.id.equipmentAddress;
		deviceData.parameters  =  m_equipment.equipmentParameters();
		IoT::DecodeTools::GetDeviceID(m_equipment.id.equipmentAddress,deviceData.deviceID,deviceData.GatewayOrDeviceId);

		usErreur = addOrUpdateParameters(&deviceData, m_equipment.id.equipmentAddress);
		if(!usErreur)
		{
			AckRequestWithError(usErreur);
			return Failed;
		}

		usErreur = insertData(&deviceData);
		if(usErreur)
		{
			AckRequestWithError(usErreur);
			return Failed;
		}
		else
		{
			m_deviceTypeInfo.insert( deviceTypeInfo_Pair(deviceData.GatewayOrDeviceId,deviceData) );
			m_devicesToFind.push_back(deviceData.GatewayOrDeviceId);
		}
	}
	else if(usErreur)
	{
		AckRequestWithError( usErreur );
		return Failed;
	}

	initModelsList();

	itCurrentModel = m_ModelsInfo.begin();

	if(itCurrentModel == m_ModelsInfo.end())
	{
		AckRequestWithError(DEVIO_SYSTEM_ERROR);
		return Failed;
	}
	return CheckModel();
}

MODEL_INFO::MODEL_INFO(s_DEVICE_INFO adevice)
{
	Model = adevice.Model;
	if(adevice.Model == "SUSPENDED" || adevice.Model == "OFF CONTRACT" || adevice.Model == "REPLACE")
		ModelName = adevice.Model;
	else
		ModelName = adevice.Model + "[" + Interface::global().backendId() + "]";
	productCertificate = adevice.productCertificate;
	bUpdateModel = adevice.bUpdateModel;
	devicetypeId = "";
	biDirCallBackID = "";
	devicesToResume.clear();
	devicesResumed.clear();
	devicesToSuspend.clear();
	devicesSuspended.clear();
	devicesToDeplace.clear();
	devicesDeplaced.clear();
	devicesToCreate.clear();
	devicesCreated.clear();
	callbacksToDelete.clear();
	bool isBlocDownlink = false;
	DevIO::kit::DiscoveredBloc  blocvide;
	Interface::global().decoderFactory.insertBlocDownlinkData(blocvide, adevice.Model, "", "", false, isBlocDownlink);
	bDownlink =  isBlocDownlink;
	suspendJobId = "";
	resumeJobId = "";
	transfertJobId = "";
	createJobId = "";

}


void ActionDiscoveryReOrg::initModelsList()
{
	ideviceTypeInfo itd = m_deviceTypeInfo.begin();
	for(itd = m_deviceTypeInfo.begin(); itd != m_deviceTypeInfo.end(); ++itd)
	{
		s_DEVICE_INFO infodevice = itd->second;
		
		itModelInfo itm = m_ModelsInfo.find(infodevice.Model);
		if(itm == m_ModelsInfo.end())
		{
			m_ModelsInfo.insert( ModelInfo_Pair(infodevice.Model,MODEL_INFO(infodevice)) );
		}
	}
	//SUSPENDED DEVICETYPE
	s_DEVICE_INFO infodeviceSuspend;
	infodeviceSuspend.Model = "SUSPENDED";
	infodeviceSuspend.bUpdateModel = false;
	m_ModelsInfo.insert(ModelInfo_Pair("SUSPENDED", MODEL_INFO(infodeviceSuspend)));
	std::list<std::string>::iterator it;
	for (it = m_devicesTodelete.begin(); it != m_devicesTodelete.end(); ++it)
	{
		std::string device = *it;
		MODEL_INFO &model = m_ModelsInfo.find("SUSPENDED")->second;
		model.devicesToSuspend.push_back(device);
		model.devicesToDeplace.push_back(device);
	}
	//OFF CONTRACT DEVICETYPE
	s_DEVICE_INFO infodeviceOffContract;
	infodeviceOffContract.Model = "OFF CONTRACT";
	infodeviceOffContract.bUpdateModel = false;
	m_ModelsInfo.insert(ModelInfo_Pair("OFF CONTRACT", MODEL_INFO(infodeviceOffContract)));

	//REPLACE DEVICETYPE
	s_DEVICE_INFO infodeviceReplace;
	infodeviceReplace.Model = "REPLACE";
	infodeviceReplace.bUpdateModel = false;
	m_ModelsInfo.insert(ModelInfo_Pair("REPLACE", MODEL_INFO(infodeviceReplace)));
	

}

std::string ConvertEsc(std::string In)
{
	std::string Out=In;
	CURL *curl = curl_easy_init();
	if(curl) 
	{
		char *output = curl_easy_escape(curl, In.c_str(), strlen(In.c_str()) );
		if(output) 
		{
			Out = std::string(output);
			curl_free(output);
		}
		curl_easy_cleanup(curl);
	}
	return Out;
}


Action::Result ActionDiscoveryReOrg::CheckModel()
{
	MODEL_INFO &model = itCurrentModel->second;
	
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::CheckModel for Equipment(%s) checkingModel(%s)")
							% m_equipment.id % model.ModelName;
						

	std::string listofDevicestype = "device-types/";
	listofDevicestype += std::string("?name=") + ConvertEsc(model.ModelName).c_str();
	if(Interface::global().group() != "")
		listofDevicestype += std::string("&groupIds=") + Interface::global().group().c_str() + "&deep=1";
	
	return startSubAction( new ActionHttpGet(m_equipment, listofDevicestype), this, &ActionDiscoveryReOrg::subActionHttpCheckingModelDeviceType);
}

Action::Result ActionDiscoveryReOrg::subActionHttpCheckingModelDeviceType(Result subActionResult, ActionHttp & subAction)
{
	MODEL_INFO &model = itCurrentModel->second;
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpCheckingModelDeviceType for Equipment(%s) checkingModel(%s) Failed")
			% m_equipment.id % model.ModelName;
		AckRequestWithFailed();
		return Failed;
	}
	if( httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpCheckingModelDeviceType for Equipment(%s) checkingModel(%s) return %d")
			% m_equipment.id % model.ModelName % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	
	if( subAction.responseValue().type() == json_spirit::obj_type )
	{
		json_spirit::mObject obj = subAction.responseValue().get_obj();
		if(obj.begin() != obj.end())
		{
			json_spirit::mObject::const_iterator it = obj.find("data");
			if (it != obj.end())
			{
				json_spirit::mArray deviceTypes = it->second.get_array();
				for(unsigned int i=0;i<deviceTypes.size();i++)
				{
					json_spirit::mObject devicetype = deviceTypes[i].get_obj();
					if(devicetype["name"].get_str()== model.ModelName)
					{
						DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionHttpCheckingModelDeviceType for Equipment(%s) find devicetype(name:%s)(description:%s)")
							% m_equipment.id % devicetype["name"].get_str().c_str() % devicetype["description"].get_str().c_str();
						
						model.devicetypeId = devicetype["id"].get_str();
						if(m_contractId.empty())
						{
							auto itContract = devicetype.find("contract");
							if (itContract != devicetype.end() && itContract->second.type() == json_spirit::obj_type && !itContract->second.is_null())
							{
								json_spirit::mObject contract = itContract->second.get_obj();
								auto itContractId = contract.find("id");
								m_contractId = (itContractId != contract.end() && itContractId->second.type() == json_spirit::str_type && !itContractId->second.is_null()) ? itContractId->second.get_str() : "";
							}
						}
					}
				}
			}
			std::string nextPage = getNextPage(obj); //Lien devicetypes suivant 
			if( nextPage.length()) // il y a encore des devicetypes 
			{
				if( model.devicetypeId.empty() ) 
					return startSubAction( new ActionHttpGet(m_equipment, nextPage), this, &ActionDiscoveryReOrg::subActionHttpCheckingModelDeviceType);
			}		
		}

		if(model.devicetypeId.empty())
			return CreateModelDeviceType();

		if(model.bUpdateModel)
			return UpDateModelDeviceType();

		itCurrentModel++;
		if(itCurrentModel != m_ModelsInfo.end())
		{		
			return CheckModel();
		}
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionHttpCheckingModelDeviceType for Equipment(%s) ending checking all Models")
			% m_equipment.id;
		return checkingAlldevice();
		
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpCheckingModelDeviceType for Equipment(%s) checkingModel(%s) return not JSON")
			% m_equipment.id;
		AckRequestWithError( DEVIO_MAX_ECHANGES );
		return Failed;
	}
}

Action::Result ActionDiscoveryReOrg::CreateModelDeviceType()
{
	MODEL_INFO &model = itCurrentModel->second;
	json_spirit::mObject deviceType;
	deviceType["name"] = model.ModelName.c_str();
	std::string description = "device-type for ";
	if (model.Model == "SUSPENDED")
		description += "suspended devices";
	else if(model.Model == "REPLACE")
		description += "for make replace operations";
	else if(model.Model == "OFF CONTRACT")
		description += "off contract devices";
	else
		description += model.Model + " model to " + Interface::global().backendId(); 
	deviceType["description"] =  description.c_str();
	if((model.Model == "SUSPENDED")|| (model.Model == "REPLACE")|| (model.Model == "OFF CONTRACT"))
	{
		deviceType["keepAlive"] = 0;
		deviceType["automaticRenewal"] = false;
	}
    else
		deviceType["keepAlive"] = 3600*24; //24H
    deviceType["alertEmail"] = "";
    deviceType["payloadType"] = 2;
    deviceType["groupId"] = m_group;
	if(model.bDownlink)
		deviceType["downlinkMode"] = 1;
	else
		deviceType["downlinkMode"] = 2;		
    deviceType["contractId"] = m_contractId;
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::CreateModelDeviceType for Equipment(%s) creating devicetype(name:%s)(description:%s)")
						% m_equipment.id % deviceType["name"].get_str().c_str() % deviceType["description"].get_str().c_str();
	return startSubAction( new ActionHttpPost(m_equipment, "device-types/",deviceType), this, &ActionDiscoveryReOrg::subActionHttpCreateModelDeviceType);
}

Action::Result ActionDiscoveryReOrg::subActionHttpCreateModelDeviceType(Result subActionResult, ActionHttp & subAction)
{
	
	MODEL_INFO &model = itCurrentModel->second;
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpCreateModelDeviceType for Equipment(%s) devicetypeModel(%s) Failed")
			% m_equipment.id % model.ModelName;
		AckRequestWithFailed();
		return Failed;
	}
	if( httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpCreateModelDeviceType for Equipment(%s) devicetypeModel(%s) return %d")
			% m_equipment.id % model.ModelName % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	if( subAction.responseValue().type() == json_spirit::obj_type )
	{	
		json_spirit::mObject response = subAction.responseValue().get_obj();
		model.devicetypeId  = response["id"].get_str();
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionHttpCreateModelDeviceType for Equipment(%s) devicetypeModel(%s) devicetype(id:%s) created")
							% m_equipment.id % model.ModelName % model.devicetypeId;

		if((model.Model == "SUSPENDED") || (model.Model == "REPLACE") || (model.Model == "OFF CONTRACT"))
		{
			itCurrentModel++;
			if (itCurrentModel != m_ModelsInfo.end())
			{
				return CheckModel();
			}
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionHttpCreateModelDeviceType for Equipment(%s) ending checking all Models")
				% m_equipment.id;
			return checkingAlldevice(); 
		}	
		else if(!model.bDownlink ||  (Interface::global().callBackService() > 0 ))
			return CreateModelUPLINKCallBack();
		else
			return CreateModelBIDIRCallBack();
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpCreateModelDeviceType for Equipment(%s) devicetypeModel(%s) return not JSON")
			% m_equipment.id % model.ModelName;
		AckRequestWithError( DEVIO_MAX_ECHANGES );
		return Failed;
	}
}

Action::Result ActionDiscoveryReOrg::CreateModelUPLINKCallBack()
{
	MODEL_INFO &model = itCurrentModel->second;
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::CreateModelUPLINKCallBack for Equipment(%s) for Model(%s)")
			% m_equipment.id %  model.ModelName;

	json_spirit::mObject callBack;
	callBack["channel"] = "URL";
	if(Interface::global().callBackService() > 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::CreateModelUPLINKCallBack for Equipment(%s) for Model(%s) CallBack is SERVICE DATA_ADVANCED")
			% m_equipment.id %  model.ModelName;
		callBack["callbackType"] = 1;	//service
		callBack["callbackSubtype"] = 6; //DATA_ADVANCED
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::CreateModelUPLINKCallBack for Equipment(%s) for Model(%s) CallBack is DATA UPLINK")
			% m_equipment.id %  model.ModelName;
		callBack["callbackType"] = 0;
		callBack["callbackSubtype"] = 2;
	}
	std::string url = Interface::global().backUrl();
	if(url.c_str()[url.size()-1] != '/')
		url += '/';
	url += "UPLINK";
	callBack["url"] = url.c_str();
	callBack["httpMethod"]="POST";
	callBack["enabled"] = true;
	callBack["sendDuplicate"] = false;
	callBack["sendSni"] = false;
	json_spirit::mObject bodyTemplate;

	bodyTemplate["device"] = "{device}";
	bodyTemplate["data"] = "{data}";
	bodyTemplate["time"] = "{time}";
	
	if (Interface::global().callBackService() == 0 && Interface::global().callBackData() > 0)
		bodyTemplate["rssi"] = "{rssi}";

	if(Interface::global().callBackService() > 0)
	{
		bodyTemplate["lqi"] = "{lqi}";
		bodyTemplate["seqNumber"] = "{seqNumber}";
	}
	
	std::string strbodyTemplate = json_spirit::write_string( (const json_spirit::mValue &) bodyTemplate );//, json_spirit::pretty_print );
	if(Interface::global().callBackService() > 1)
	{
		std::string key ("}");
		std::size_t found = strbodyTemplate.rfind(key);
		if (found!=std::string::npos)
			strbodyTemplate.replace(found,key.length(),",\"duplicates\":{duplicates}}");
	}
	callBack["bodyTemplate"] = strbodyTemplate.c_str();
	callBack["contentType"] = "application/json";
	std::string apikey = Interface::global().getApiKey();
	json_spirit::mObject Header;
	Header["Model"] = model.Model;
	if(apikey.size())
	{
		Header["API-KEY"] = apikey;
	}
	callBack["headers"] = Header;
	std::string Query = "device-types/";
	Query += model.devicetypeId + "/callbacks";
	return startSubAction( new ActionHttpPost(m_equipment,Query,callBack), this, &ActionDiscoveryReOrg::subActionHttpModelUPLINKCallBackCreation);

}

Action::Result ActionDiscoveryReOrg::subActionHttpModelUPLINKCallBackCreation(Result subActionResult, ActionHttp & subAction)
{
	MODEL_INFO &model = itCurrentModel->second;
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpModelUPLINKCallBackCreation for Equipment(%s) devicetypeModel(%s) Failed")
			% m_equipment.id % model.ModelName;
		AckRequestWithFailed();
		return Failed;
	}
	if( httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpModelUPLINKCallBackCreation for Equipment(%s) devicetypeModel(%s) return %d")
			% m_equipment.id % model.ModelName % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	if( subAction.responseValue().type() == json_spirit::obj_type )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionHttpModelUPLINKCallBackCreation OK for Equipment(%s) devicetypeModel(%s)")
			% m_equipment.id % model.ModelName;
		json_spirit::mObject response = subAction.responseValue().get_obj();
		if(model.bDownlink)
			return CreateModelBIDIRCallBack();

		itCurrentModel++;
		if(itCurrentModel != m_ModelsInfo.end())
		{		
			return CheckModel();
		}
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionHttpModelUPLINKCallBackCreation for Equipment(%s) ending checking all Models")
			% m_equipment.id;
		return checkingAlldevice();
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpModelUPLINKCallBackCreation for Equipment(%s) devicetypeModel(%s) return not JSON")
			% m_equipment.id % model.ModelName;
		AckRequestWithError( DEVIO_MAX_ECHANGES );
		return Failed;
	}
}

Action::Result ActionDiscoveryReOrg::CreateModelBIDIRCallBack()
{
	MODEL_INFO &model = itCurrentModel->second;
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::CreateModelBIDIRCallBack for Equipment(%s) for Model(%s) CallBack is DATA BIDIR")
			% m_equipment.id %  model.ModelName;

	json_spirit::mObject callBack;
	callBack["channel"] = "URL";	
	callBack["callbackType"] = 0;
	callBack["callbackSubtype"] = 3;
	
	std::string url = Interface::global().backUrl();
	if(url.c_str()[url.size()-1] != '/')
		url += '/';
	url += "BIDIR";
	callBack["url"] = url.c_str();
	callBack["httpMethod"]="POST";
	callBack["enabled"] = true;
	callBack["sendDuplicate"] = false;
	callBack["sendSni"] = false;
	json_spirit::mObject bodyTemplate;

	bodyTemplate["ack"] = "{ack}";
	bodyTemplate["device"] = "{device}";
	bodyTemplate["data"] = "{data}";
	bodyTemplate["time"] = "{time}";
	
	if (Interface::global().callBackData() > 0)
		bodyTemplate["rssi"] = "{rssi}";

	std::string strbodyTemplate = json_spirit::write_string( (const json_spirit::mValue &) bodyTemplate );//, json_spirit::pretty_print );
	callBack["bodyTemplate"] = strbodyTemplate.c_str();
	callBack["contentType"] = "application/json";
	std::string apikey = Interface::global().getApiKey();
	json_spirit::mObject Header;
	Header["Model"] = model.Model;
	if(apikey.size())
	{
		Header["API-KEY"] = apikey;
	}
	callBack["headers"] = Header;
	std::string Query = "device-types/";
	Query += model.devicetypeId + "/callbacks";
	return startSubAction( new ActionHttpPost(m_equipment,Query,callBack), this, &ActionDiscoveryReOrg::subActionHttpModelBIDIRCallBackCreation);

}

Action::Result ActionDiscoveryReOrg::subActionHttpModelBIDIRCallBackCreation(Result subActionResult, ActionHttp & subAction)
{
	MODEL_INFO &model = itCurrentModel->second;
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpModelBIDIRCallBackCreation for Equipment(%s) devicetypeModel(%s) Failed")
			% m_equipment.id % model.ModelName;
		AckRequestWithFailed();
		return Failed;
	}
	if( httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpModelBIDIRCallBackCreation for Equipment(%s) devicetypeModel(%s) return %d")
			% m_equipment.id % model.ModelName % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	if( subAction.responseValue().type() == json_spirit::obj_type )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionHttpModelBIDIRCallBackCreation OK for Equipment(%s) devicetypeModel(%s)")
			% m_equipment.id % model.ModelName;
		json_spirit::mObject response = subAction.responseValue().get_obj();
		model.biDirCallBackID = response["id"].get_str();
		return SelectModelDownLinkCallBack();
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpModelBIDIRCallBackCreation for Equipment(%s) devicetypeModel(%s) return not JSON")
			% m_equipment.id % model.ModelName;
		AckRequestWithError( DEVIO_MAX_ECHANGES );
		return Failed;
	}
}

Action::Result ActionDiscoveryReOrg::SelectModelDownLinkCallBack()
{
	MODEL_INFO &model = itCurrentModel->second;
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::SelectModelDownLinkCallBack for Equipment(%s) devicetypeModel(%s) id:%s callbackid:%s")
			% m_equipment.id % model.ModelName % model.devicetypeId % model.biDirCallBackID;

	std::string url = "device-types/";
	url += model.devicetypeId + "/callbacks/" + model.biDirCallBackID +"/downlink";
	json_spirit::mObject vide;
	return startSubAction( new ActionHttpPut(m_equipment, url,vide), this, &ActionDiscoveryReOrg::subActionHttpModelDownLinkSelection);
}

Action::Result ActionDiscoveryReOrg::subActionHttpModelDownLinkSelection(Result subActionResult, ActionHttp & subAction)
{
	MODEL_INFO &model = itCurrentModel->second;
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpModelDownLinkSelection for Equipment(%s) devicetypeModel(%s) Failed")
			% m_equipment.id % model.ModelName;
		AckRequestWithFailed();
		return Failed;
	}
	if( httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpModelDownLinkSelection for Equipment(%s) devicetypeModel(%s) return %d")
			% m_equipment.id % model.ModelName % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionHttpModelDownLinkSelection OK for Equipment(%s)")
			% m_equipment.id ;
	return CreateModelDownAckCallBack();
}

Action::Result ActionDiscoveryReOrg::CreateModelDownAckCallBack()
{
	MODEL_INFO &model = itCurrentModel->second;
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::CreateModelDownAckCallBack for Equipment(%s) for Model(%s) CallBack is SERVICE ACKNOWLEDGE")
			% m_equipment.id %  model.ModelName;

	json_spirit::mObject callBack;
	callBack["channel"] = "URL";	
	callBack["callbackType"] = 1;
	callBack["callbackSubtype"] = 4;
	std::string url = Interface::global().backUrl();
	if(url.c_str()[url.size()-1] != '/')
		url += '/';
	url += "ACKNOWLEDGE";
	callBack["url"] = url.c_str();
	callBack["httpMethod"]="POST";
	callBack["enabled"] = true;
	callBack["sendDuplicate"] = false;
	callBack["sendSni"] = false;
	json_spirit::mObject bodyTemplateAck;
	bodyTemplateAck["device"] = "{device}";
	bodyTemplateAck["time"] = "{time}";
	bodyTemplateAck["infoCode"] = "{infoCode}";
	bodyTemplateAck["infoMessage"] = "{infoMessage}";
	bodyTemplateAck["downlinkAck"] = "{downlinkAck}";
	bodyTemplateAck["downlinkOverusage"] = "{downlinkOverusage}";
	std::string strbodyTemplate = json_spirit::write_string( (const json_spirit::mValue &) bodyTemplateAck );
	callBack["bodyTemplate"] = strbodyTemplate.c_str();
	callBack["contentType"] = "application/json";
	std::string apikey = Interface::global().getApiKey();
	json_spirit::mObject Header;
	Header["Model"] = model.Model;
	if(apikey.size())
	{
		Header["API-KEY"] = apikey;
	}
	callBack["headers"] = Header;
	std::string Query = "device-types/";
	Query += model.devicetypeId + "/callbacks";
	return startSubAction( new ActionHttpPost(m_equipment,Query,callBack), this, &ActionDiscoveryReOrg::subActionHttpModelDownAckCallBackCreation);

}

Action::Result ActionDiscoveryReOrg::subActionHttpModelDownAckCallBackCreation(Result subActionResult, ActionHttp & subAction)
{
	MODEL_INFO &model = itCurrentModel->second;
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpModelDownAckCallBackCreation for Equipment(%s) devicetypeModel(%s) Failed")
			% m_equipment.id % model.ModelName;
		AckRequestWithFailed();
		return Failed;
	}
	if( httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpModelDownAckCallBackCreation for Equipment(%s) devicetypeModel(%s) return %d")
			% m_equipment.id % model.ModelName % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	if( subAction.responseValue().type() == json_spirit::obj_type )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionHttpModelDownAckCallBackCreation OK for Equipment(%s) devicetypeModel(%s)")
			% m_equipment.id % model.ModelName;

		itCurrentModel++;
		if(itCurrentModel != m_ModelsInfo.end())
		{		
			return CheckModel();
		}
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionHttpModelDownAckCallBackCreation for Equipment(%s) ending checking all Models")
			% m_equipment.id;
		return checkingAlldevice();
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpModelDownAckCallBackCreation for Equipment(%s) devicetypeModel(%s) return not JSON")
			% m_equipment.id % model.ModelName;
		AckRequestWithError( DEVIO_MAX_ECHANGES );
		return Failed;
	}
}

Action::Result ActionDiscoveryReOrg::UpDateModelDeviceType()
{
	
	MODEL_INFO &model = itCurrentModel->second;
	
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::UpDateModelDeviceType for Equipment(%s) devicetypeModel(%s) updating devicetype")
						% m_equipment.id % model.ModelName;

	json_spirit::mObject deviceType;
	if ((model.Model == "SUSPENDED") || (model.Model == "REPLACE") || (model.Model == "OFF CONTRACT"))
	{
		deviceType["keepAlive"] = 0;
		deviceType["automaticRenewal"] = false;
	}
	else
		deviceType["keepAlive"] = 3600*24; //24H
	if(model.bDownlink)
		deviceType["downlinkMode"] = 1;
	else
		deviceType["downlinkMode"] = 2;		
    deviceType["contractId"] = m_contractId;
	std::string Query = "device-types/";
	Query += model.devicetypeId.c_str();
	
	return startSubAction( new ActionHttpPut(m_equipment,Query,deviceType), this, &ActionDiscoveryReOrg::subActionHttpUpDateModelDeviceType);
}

Action::Result ActionDiscoveryReOrg::subActionHttpUpDateModelDeviceType(Result subActionResult, ActionHttp & subAction)
{
	MODEL_INFO &model = itCurrentModel->second;
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpUpDateModelDeviceType for Equipment(%s) devicetypeModel(%s) Failed")
			% m_equipment.id % model.ModelName;
		AckRequestWithFailed();
		return Failed;
	}
	if( httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpUpDateModelDeviceType for Equipment(%s) devicetypeModel(%s) return %d")
			% m_equipment.id % model.ModelName % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionHttpUpDateModelDeviceType for Equipment(%s) devicetypeModel(%s) Finish OK")
				% m_equipment.id % model.ModelName ;
	return GetModelCallbacksList();
}

Action::Result ActionDiscoveryReOrg::GetModelCallbacksList()
{
	MODEL_INFO &model = itCurrentModel->second;
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::GetModelCallbacksList for Equipment(%s) devicetypeModel(%s) get callbacks")
		% m_equipment.id % model.ModelName;
	std::string url = "device-types/";
	url += model.devicetypeId + "/callbacks";
	return startSubAction( new ActionHttpGet(m_equipment, url), this, &ActionDiscoveryReOrg::subActionHttpModelCallbacksList);
}

Action::Result ActionDiscoveryReOrg::subActionHttpModelCallbacksList(Result subActionResult, ActionHttp & subAction)
{
	MODEL_INFO &model = itCurrentModel->second;
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpModelCallbacksList for Equipment(%s) devicetypeModel(%s) Failed")
			% m_equipment.id % model.ModelName;
		AckRequestWithFailed();
		return Failed;
	}
	if( httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpModelCallbacksList for Equipment(%s) devicetypeModel(%s) return %d")
			% m_equipment.id % model.ModelName % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	if( subAction.responseValue().type() == json_spirit::obj_type )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionHttpModelCallbacksList OK for Equipment(%s) devicetypeModel(%s)")
			% m_equipment.id % model.ModelName;
		json_spirit::mObject response = subAction.responseValue().get_obj();
		m_callbacksToDelete.clear();
		json_spirit::mArray data = response["data"].get_array();
		for(int i=0; i < (int) data.size();i++)
		{
			json_spirit::mObject callback = data[i].get_obj();
			std::string id = callback["id"].get_str();
			bool bDelete= false;
			boost::smatch result;
			if(boost::regex_match(callback["url"].get_str(), result, boost::regex(".+\\/BIDIR") ))
				bDelete = true;
			if(boost::regex_match(callback["url"].get_str(), result, boost::regex(".+\\/UPLINK") ))
				bDelete = true;
			if(boost::regex_match(callback["url"].get_str(), result, boost::regex(".+\\/ACKNOWLEDGE") ))
				bDelete = true;
			if(bDelete)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionHttpModelCallbacksList for Equipment(%s) find DATA callback(id:%s) for remove")
					% m_equipment.id % id;
				model.callbacksToDelete.push_back(id);
			}
		}
		if(model.callbacksToDelete.size())
			return DeleteModelCallback();

		if ((model.Model == "SUSPENDED") || (model.Model == "REPLACE") || (model.Model == "OFF CONTRACT"))
		{
			itCurrentModel++;
			if (itCurrentModel != m_ModelsInfo.end())
			{
				return CheckModel();
			}
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionHttpModelCallbacksList for Equipment(%s) ending checking all Models")
				% m_equipment.id;
			return checkingAlldevice();
		}
		else if(!model.bDownlink ||  (Interface::global().callBackService() > 0 ))
			return CreateModelUPLINKCallBack();
		else
			return CreateModelBIDIRCallBack();
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpModelCallbacksList for Equipment(%s) devicetypeModel(%s) return not JSON")
			% m_equipment.id  % model.ModelName;
		AckRequestWithError( DEVIO_MAX_ECHANGES );
		return Failed;
	}
}

Action::Result ActionDiscoveryReOrg::DeleteModelCallback()
{
	MODEL_INFO &model = itCurrentModel->second;
	std::string id = model.callbacksToDelete.front();
	model.callbacksToDelete.pop_front();
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::DeleteModelCallback for Equipment(%s) devicetypeModel(%s) try to delete callback(id:%s)")
			% m_equipment.id % model.ModelName %  id;

	std::string url = "device-types/";
	url += model.devicetypeId + "/callbacks/" + id;
	
	return startSubAction( new ActionHttpDelete(m_equipment, url), this, &ActionDiscoveryReOrg::subActionHttpDeleteModelCallback);
}

Action::Result ActionDiscoveryReOrg::subActionHttpDeleteModelCallback(Result subActionResult, ActionHttp & subAction)
{
	MODEL_INFO &model = itCurrentModel->second;
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpDeleteModelCallback for Equipment(%s) devicetypeModel(%s) Failed")
			% m_equipment.id % model.ModelName;
		AckRequestWithFailed();
		return Failed;
	}
	if( httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpDeleteModelCallback for Equipment(%s) devicetypeModel(%s) return %d")
			% m_equipment.id % model.ModelName % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionHttpDeleteModelCallback OK for Equipment(%s) devicetypeModel(%s)")
			% m_equipment.id % model.ModelName;
	if(model.callbacksToDelete.size())
		return DeleteModelCallback();

	if((model.Model == "SUSPENDED") || (model.Model == "REPLACE") || (model.Model == "OFF CONTRACT"))
	{
		itCurrentModel++;
		if (itCurrentModel != m_ModelsInfo.end())
		{
			return CheckModel();
		}
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionHttpDeleteModelCallback for Equipment(%s) ending checking all Models")
			% m_equipment.id;
		return checkingAlldevice();
	}
	if(!model.bDownlink ||  (Interface::global().callBackService() > 0 ))
		return CreateModelUPLINKCallBack();
	else
		return CreateModelBIDIRCallBack();
	
}



Action::Result ActionDiscoveryReOrg::checkingAlldevice()
{
	if(m_devicesToFind.size())
		return GetDeviceInformation();
	if (m_devicesTodelete.size())
	{
		itCurrentModel = m_ModelsInfo.begin();
		return CreateJobs();
	}

	AckRequestWithError( DEVIO_NO_DATA );
	return Failed;
}

Action::Result ActionDiscoveryReOrg::GetDeviceInformation()
{
	m_currentDevice = m_devicesToFind.front();
	m_devicesToFind.pop_front();
	std::string device = "devices/?id=";
	device += m_currentDevice;
	device += "&deep=true";
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::GetDeviceInformation for Equipment(%s) get device(id:%s) information")
							% m_equipment.id % m_currentDevice;
	return startSubAction( new ActionHttpGet(m_equipment, device), this, &ActionDiscoveryReOrg::subActionHttpGetDeviceInformation);
}

itModelInfo	ActionDiscoveryReOrg::GetDeviceModelIt(std::string adevice)
{
	itModelInfo itm = m_ModelsInfo.end();
	ideviceTypeInfo id = m_deviceTypeInfo.find(adevice);
	if(id != m_deviceTypeInfo.end())
	{
		s_DEVICE_INFO info = id->second;
		itm = m_ModelsInfo.find(info.Model);
	}
	return itm;
}
Action::Result ActionDiscoveryReOrg::subActionHttpGetDeviceInformation(Result subActionResult, ActionHttp & subAction)
{
	itCurrentModel = GetDeviceModelIt(m_currentDevice);
	if(itCurrentModel == m_ModelsInfo.end())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpGetDeviceInformation for Equipment(%s) Failed to find device(%s) Model")
			% m_equipment.id % m_currentDevice;
		AckRequestWithError(DEVIO_SYSTEM_ERROR);
		return Failed;
	}
	MODEL_INFO &model = itCurrentModel->second;

	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpGetDeviceInformation for Equipment(%s) Failed")
			% m_equipment.id;
		AckRequestWithFailed();
		return Failed;
	}
	if( httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n ActionDiscoveryReOrg::subActionHttpGetDeviceInformation for Equipment(%s) return %d")
			% m_equipment.id % subAction.httpStatus();
		if((subAction.httpStatus() == 403)|| (subAction.httpStatus() == 404))
			model.devicesToCreate.push_back(m_currentDevice);
		else
		{
			AckRequestWithHttpError(subAction.httpStatus());
			return Failed;
		}
	}
	else if( subAction.responseValue().type() == json_spirit::obj_type )
	{
		json_spirit::mObject obj = subAction.responseValue().get_obj();
		if(obj.begin() != obj.end())
		{
			json_spirit::mObject::const_iterator it = obj.find("data");
			if (it != obj.end())
			{
				json_spirit::mArray devices = it->second.get_array();
				if(devices.size() == 0)
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionHttpGetDeviceInformation for Equipment(%s) must create device(%s) to device-type(%s)")
						% m_equipment.id % m_currentDevice % model.ModelName;
					model.devicesToCreate.push_back(m_currentDevice);
				}
				else
				{
					//normalement 1 seul élément.
					json_spirit::mObject obj = devices[0].get_obj();
					if(obj["deviceType"].get_obj()["id"].get_str() == model.devicetypeId)
					{
						DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionHttpGetDeviceInformation for Equipment(%s) device(%s) is already in device-type(%s)")
						% m_equipment.id % m_currentDevice % model.ModelName;
						if(obj["state"].get_int() != 6) 
							flushIODevice(m_currentDevice,DEVIO_OK);
					}
					else 
					{
						DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionHttpGetDeviceInformation for Equipment(%s) must transfert device(%s) to device-type(%s)")
						% m_equipment.id % m_currentDevice % model.ModelName;
						model.devicesToDeplace.push_back(m_currentDevice);
						if (obj["state"].get_int() == 2 || obj["state"].get_int() == 7 || obj["activable"].get_bool() == false )
						{
							DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n ActionDiscoveryReOrg::subActionHttpGetDeviceInformation for Equipment(%s) device(%s) doesn't have Token")
								% m_equipment.id % m_currentDevice;
							m_destinationDevicesCanBeReplaced.push_back(m_currentDevice);
						}
					}				

					if (obj["state"].get_int() == 6)
					{
						DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n ActionDiscoveryReOrg::subActionHttpGetDeviceInformation for Equipment(%s) device(%s) is suspended ")
							% m_equipment.id % m_currentDevice ;
						model.devicesToResume.push_back(m_currentDevice);
					}
					
				}
			}
		}
	}

	if(m_devicesToFind.size())
		return GetDeviceInformation();
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionHttpGetDeviceInformation for Equipment(%s) Finish")
				% m_equipment.id ;

	if(m_destinationDevicesCanBeReplaced.size())
		return GetTheReserveOfTokens();

	itCurrentModel = m_ModelsInfo.begin();
		
	return CreateJobs();
}
Action::Result ActionDiscoveryReOrg::AbortReplace()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::AbortReplace for Equipment(%s)")
		% m_equipment.id;
	itCurrentModel = m_ModelsInfo.begin();

	return CreateJobs();
}
Action::Result ActionDiscoveryReOrg::GetTheReserveOfTokens()
{
	std::string devices = "devices/?deviceTypeId=";
	devices += m_ModelsInfo.find("SUSPENDED")->second.devicetypeId;
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::GetTheReserveOfTokens for Equipment(%s) in DeviceType(%s)")
		% m_equipment.id %  m_ModelsInfo.find("SUSPENDED")->second.ModelName;
	return startSubAction(new ActionHttpGet(m_equipment, devices), this, &ActionDiscoveryReOrg::subActionHttpGetTheReserveOfTokens);
}
Action::Result ActionDiscoveryReOrg::subActionHttpGetTheReserveOfTokens(Result subActionResult, ActionHttp & subAction)
{
	if (subActionResult == Failed)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpGetTheReserveOfTokens for Equipment(%s) Failed")
			% m_equipment.id;
		return AbortReplace();
	}
	if (httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpGetTheReserveOfTokens for Equipment(%s) return %d")
			% m_equipment.id  % subAction.httpStatus();
		return AbortReplace();
	}

	if (subAction.responseValue().type() == json_spirit::obj_type)
	{
		json_spirit::mObject obj = subAction.responseValue().get_obj();
		if (obj.begin() != obj.end())
		{
			json_spirit::mObject::const_iterator it = obj.find("data");
			if (it != obj.end())
			{
				json_spirit::mArray devices = it->second.get_array();
				if (devices.size() == 0)
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionHttpGetTheReserveOfTokens for Equipment(%s) no devices in SUSPENDED")
						% m_equipment.id ;
					return AbortReplace();
				}
				for (unsigned int i = 0; i<devices.size(); i++)
				{
					json_spirit::mObject device = devices[i].get_obj();
					std::string deviceid = device["id"].get_str();
					try
					{						
						json_spirit::mObject token = device["token"].get_obj();
						unsigned long long Timestamp = static_cast<unsigned long long>(token["end"].get_int64());
						int state = token["state"].get_int();
						DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionHttpGetTheReserveOfTokens for Equipment(%s) device(%s) have a TOKEN end=%lu state=%d")
							% m_equipment.id % deviceid % Timestamp % state;		

						ideviceTypeInfo id = m_deviceTypeInfo.find(deviceid);
						if (id == m_deviceTypeInfo.end())
						{
							if(state == 0)
								TokenOrderMap.insert(std::make_pair(Timestamp, deviceid));
							else
								m_ModelsInfo.find("OFF CONTRACT")->second.devicesToDeplace.push_back(deviceid);
						}
						else
						{
							DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n ActionDiscoveryReOrg::subActionHttpGetTheReserveOfTokens for Equipment(%s) But device(%s) must be reused by this discovery!")
								% m_equipment.id % deviceid;
						}

					}
					catch(const std::exception&)
					{
						DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpGetTheReserveOfTokens for Equipment(%s) device(%s) doen't have a TOKEN")
							% m_equipment.id % deviceid;
						ideviceTypeInfo id = m_deviceTypeInfo.find(deviceid);
						if (id == m_deviceTypeInfo.end())
						{
							DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n ActionDiscoveryReOrg::subActionHttpGetTheReserveOfTokens for Equipment(%s) device(%s) can move to the devicetype(OFF CONTRACT)")
								% m_equipment.id % deviceid;
							m_ModelsInfo.find("OFF CONTRACT")->second.devicesToDeplace.push_back(deviceid);
						}
					}
				}
				
			}
			std::string nextPage = getNextPage(obj); //Lien devicetypes suivant 
			if (nextPage.length()) // il y a encore des devicetypes 
			{
				return startSubAction(new ActionHttpGet(m_equipment, nextPage), this, &ActionDiscoveryReOrg::subActionHttpGetTheReserveOfTokens);
			}
		}
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionHttpGetTheReserveOfTokens for Equipment(%s) ending get list of devices validToken number = %u")
			% m_equipment.id % TokenOrderMap.size();

		if (TokenOrderMap.size())
			return TransferDevicesForReplaces();

		return AbortReplace();
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpGetTheReserveOfTokens for Equipment(%s) return not JSON")
			% m_equipment.id;
		return AbortReplace();
	}
}
Action::Result ActionDiscoveryReOrg::TransferDevicesForReplaces()
{
	MODEL_INFO &model = m_ModelsInfo.find("REPLACE")->second;
	json_spirit::mObject body;
	body["deviceTypeId"] = model.devicetypeId.c_str();
	json_spirit::mArray jsonArray;
	std::multimap<unsigned long long, std::string>::reverse_iterator ri;
	for(ri = TokenOrderMap.rbegin(); ri != TokenOrderMap.rend() && m_destinationDevicesCanBeReplaced.size(); ++ri)
	{
		json_spirit::mObject devicesource;
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::TransferDevicesForReplaces for Equipment(%s) move a source device(id:%s) to devicetype(name:%s id:%s)")
			% m_equipment.id % ri->second % model.ModelName % model.devicetypeId.c_str();
		devicesource["id"] = ri->second;
		devicesource["keepHistory"] = true;
		jsonArray.push_back(devicesource);
		json_spirit::mObject devicedestination;
		devicedestination["id"] = m_destinationDevicesCanBeReplaced.front();
		devicedestination["keepHistory"] = true;
		devicedestination["activable"] = false;
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::TransferDevicesForReplaces for Equipment(%s) move a destination device(id:%s) to devicetype(name:%s id:%s)")
			% m_equipment.id % m_destinationDevicesCanBeReplaced.front() % model.ModelName % model.devicetypeId.c_str();
		jsonArray.push_back(devicedestination);
		m_DevicesToBeReplaced.insert(std::make_pair(ri->second, m_destinationDevicesCanBeReplaced.front()));
		m_destinationDevicesCanBeReplaced.pop_front();
	}
	body["data"] = jsonArray;
	return startSubAction(new ActionHttpPost(m_equipment, "devices/bulk/transfer", body), this, &ActionDiscoveryReOrg::subActionHttpTransferDevicesForReplaces);
}
Action::Result ActionDiscoveryReOrg::subActionHttpTransferDevicesForReplaces(Result subActionResult, ActionHttp & subAction)
{
	if (subActionResult == Failed)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpTransferDevicesForReplaces for Equipment(%s) devicetypeModel(%s) Failed")
			% m_equipment.id % m_ModelsInfo.find("REPLACE")->second.ModelName;
		return AbortReplace();
	}
	if (httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpTransferDevicesForReplaces for Equipment(%s) devicetypeModel(%s) return %d")
			% m_equipment.id % m_ModelsInfo.find("REPLACE")->second.ModelName % subAction.httpStatus();
		return AbortReplace();
	}
	if (subAction.responseValue().type() == json_spirit::obj_type)
	{
		json_spirit::mObject response = subAction.responseValue().get_obj();
		transfertJobIdForReplace = response["jobId"].get_str();
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionHttpTransferDevicesToModelDeviceType for Equipment(%s) devicetypeModel(%s) JobId:%s")
			% m_equipment.id % m_ModelsInfo.find("REPLACE")->second.ModelName % transfertJobIdForReplace;
		return checkingJobTransferForReplaces();
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpTransferDevicesToModelDeviceType for Equipment(%s) devicetypeModel(%s) return not JSON")
			% m_equipment.id % m_ModelsInfo.find("REPLACE")->second.ModelName;
		return AbortReplace();
	}
}
Action::Result ActionDiscoveryReOrg::checkingJobTransferForReplaces()
{
	std::string url;
	url = "devices/bulk/";
	url += transfertJobIdForReplace;
	return startSubAction(new ActionHttpGet(m_equipment, url), this, &ActionDiscoveryReOrg::subActionHttpcheckingJobTransferForReplaces);
}
Action::Result ActionDiscoveryReOrg::subActionHttpcheckingJobTransferForReplaces(Result subActionResult, ActionHttp & subAction)
{
	if (subActionResult == Failed)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpcheckingJobTransferForReplaces for Equipment(%s) devicetypeModel(%s) Failed")
			% m_equipment.id % m_ModelsInfo.find("REPLACE")->second.ModelName;
		return AbortReplace();
	}
	if (httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpcheckingJobTransferForReplaces for Equipment(%s) devicetypeModel(%s) return %d")
			% m_equipment.id % m_ModelsInfo.find("REPLACE")->second.ModelName % subAction.httpStatus();
		return AbortReplace();
	}
	if (subAction.responseValue().type() == json_spirit::obj_type)
	{
		json_spirit::mObject response = subAction.responseValue().get_obj();
		if (response["jobDone"].get_bool() == false)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n ActionDiscoveryReOrg::subActionHttpcheckingJobTransferForReplaces for Equipment(%s) devicetypeModel(%s) Job(id:%s) not finish")
				% m_equipment.id % m_ModelsInfo.find("REPLACE")->second.ModelName % transfertJobIdForReplace;
			return startSubAction(new ActionTimer(m_equipment, 1000), this, &ActionDiscoveryReOrg::subActionTimerReCheckingJobTransferForReplaces);
		}
		else if (response["total"].get_int() == response["status"].get_obj()["success"].get_int())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionHttpcheckingJobTransferForReplaces for Equipment(%s) devicetypeModel(%s) Job(id:%s) finish OK")
				% m_equipment.id % m_ModelsInfo.find("REPLACE")->second.ModelName % transfertJobIdForReplace;
			return ReplaceDevices();
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpcheckingJobTransferForReplaces for Equipment(%s) devicetypeModel(%s) Job(id:%s) finish KO")
				% m_equipment.id % m_ModelsInfo.find("REPLACE")->second.ModelName % transfertJobIdForReplace;
			json_spirit::mArray error = response["status"].get_obj()["errors"].get_array();
			for (int i = 0; i < (int)error.size(); i++)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpcheckingJobTransferForReplaces for Equipment(%s) devicetypeModel(%s) error[%d]:type=%d entity:%s message:%s")
					% m_equipment.id % m_ModelsInfo.find("REPLACE")->second.ModelName % i % error[i].get_obj()["type"].get_int() % error[i].get_obj()["entity"].get_str() % error[i].get_obj()["message"].get_str();
				std::map<std::string, std::string>::iterator it;
				for (it = m_DevicesToBeReplaced.begin(); it != m_DevicesToBeReplaced.end(); ++it)
				{
					std::string devicesource = it->first;
					std::string devicedestination = it->second;
					if (stricmp(devicesource.c_str(), error[i].get_obj()["entity"].get_str().c_str()) == 0)
					{
						DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpcheckingJobTransferForReplaces for Equipment(%s) devicetypeModel(%s) error transfert for source device[%d]")
							% m_equipment.id % m_ModelsInfo.find("REPLACE")->second.ModelName % devicesource;
						break;
					}
					else if(stricmp(devicedestination.c_str(), error[i].get_obj()["entity"].get_str().c_str()) == 0)
					{
						DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpcheckingJobTransferForReplaces for Equipment(%s) devicetypeModel(%s) error transfert for destination device[%d]")
							% m_equipment.id % m_ModelsInfo.find("REPLACE")->second.ModelName % devicedestination;
						break;
					}
				}
				if (it != m_DevicesToBeReplaced.end())
					m_DevicesToBeReplaced.erase(it);
			}
			
			if(m_DevicesToBeReplaced.size())
				return ReplaceDevices();

			return AbortReplace();
		}
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpcheckingJobTransferForReplaces for Equipment(%s) devicetypeModel(%s) return not JSON")
			% m_equipment.id % m_ModelsInfo.find("REPLACE")->second.ModelName;
		return AbortReplace();
	}
}
Action::Result ActionDiscoveryReOrg::subActionTimerReCheckingJobTransferForReplaces(Result subActionResult, ActionTimer & subAction)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionTimerReCheckingJobTransferForReplaces for Equipment(%s)")
		% m_equipment.id;
	return checkingJobTransferForReplaces();
}
Action::Result ActionDiscoveryReOrg::ReplaceDevices()
{
    json_spirit::mObject body;
	json_spirit::mArray jsonArray;
	std::map<std::string, std::string>::iterator it;
	for(it = m_DevicesToBeReplaced.begin(); it != m_DevicesToBeReplaced.end(); ++it)
	{
		json_spirit::mObject transfert;
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::ReplaceDevices for Equipment(%s) Token source device (id:%s) move to target device( id:%s)")
			% m_equipment.id % it->first % it->second;
		transfert["deviceId"] = it->first;
		transfert["targetDeviceId"] = it->second;
		jsonArray.push_back(transfert);
	}
	body["data"] = jsonArray;
	return startSubAction(new ActionHttpPost(m_equipment, "devices/bulk/replace", body), this, &ActionDiscoveryReOrg::subActionHttpReplaceDevices);
}
Action::Result ActionDiscoveryReOrg::subActionHttpReplaceDevices(Result subActionResult, ActionHttp & subAction)
{
	if (subActionResult == Failed)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpReplaceDevices for Equipment(%s) devicetypeModel(%s) Failed")
			% m_equipment.id % m_ModelsInfo.find("REPLACE")->second.ModelName;
		return AbortReplace();
	}
	if (httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpReplaceDevices for Equipment(%s) devicetypeModel(%s) return %d")
			% m_equipment.id % m_ModelsInfo.find("REPLACE")->second.ModelName % subAction.httpStatus();
		return AbortReplace();
	}
	if (subAction.responseValue().type() == json_spirit::obj_type)
	{
		json_spirit::mObject response = subAction.responseValue().get_obj();
		if (response["total"].get_int() == response["status"].get_obj()["success"].get_int())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionHttpReplaceDevices for Equipment(%s) devicetypeModel(%s)  finish OK")
				% m_equipment.id % m_ModelsInfo.find("REPLACE")->second.ModelName;

			std::map<std::string, std::string>::iterator it;
			for (it = m_DevicesToBeReplaced.begin(); it != m_DevicesToBeReplaced.end(); ++it)
			{
				m_ModelsInfo.find("OFF CONTRACT")->second.devicesToDeplace.push_back(it->first);
			}	
			return AbortReplace();
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpReplaceDevices for Equipment(%s) devicetypeModel(%s) finish KO")
				% m_equipment.id % m_ModelsInfo.find("REPLACE")->second.ModelName ;
			json_spirit::mArray error = response["status"].get_obj()["errors"].get_array();
			for (int i = 0; i < (int)error.size(); i++)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpReplaceDevices for Equipment(%s) devicetypeModel(%s) error[%d]:type=%d entity:%s message:%s")
					% m_equipment.id % m_ModelsInfo.find("REPLACE")->second.ModelName % i % error[i].get_obj()["type"].get_int() % error[i].get_obj()["entity"].get_str() % error[i].get_obj()["message"].get_str();
				std::map<std::string, std::string>::iterator it;
				for (it = m_DevicesToBeReplaced.begin(); it != m_DevicesToBeReplaced.end(); ++it)
				{
					std::string devicesource = it->first;
					std::string devicedestination = it->second;
					if (stricmp(devicesource.c_str(), error[i].get_obj()["entity"].get_str().c_str()) == 0)
					{
						DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpReplaceDevices for Equipment(%s) devicetypeModel(%s) error replace for source device[%d]")
							% m_equipment.id % m_ModelsInfo.find("REPLACE")->second.ModelName % devicesource;
						break;
					}
					else if (stricmp(devicedestination.c_str(), error[i].get_obj()["entity"].get_str().c_str()) == 0)
					{
						DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpcheckingJobTransferForReplaces for Equipment(%s) error replace for target device[%d]")
							% m_equipment.id % m_ModelsInfo.find("REPLACE")->second.ModelName % devicedestination;
						break;
					}
					
				}
				if (it != m_DevicesToBeReplaced.end())
					m_DevicesToBeReplaced.erase(it);
			}
			std::map<std::string, std::string>::iterator it;
			for (it = m_DevicesToBeReplaced.begin(); it != m_DevicesToBeReplaced.end(); ++it)
			{
				m_ModelsInfo.find("OFF CONTRACT")->second.devicesToDeplace.push_back(it->first);
			}
			return AbortReplace();
		}
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpReplaceDevices for Equipment(%s) devicetypeModel(%s) return not JSON")
			% m_equipment.id % m_ModelsInfo.find("REPLACE")->second.ModelName;
		return AbortReplace();
	}
}
Action::Result ActionDiscoveryReOrg::CreateJobs()
{
	while(itCurrentModel != m_ModelsInfo.end())
	{
		MODEL_INFO &model = itCurrentModel->second;

		if (model.devicesToSuspend.size())
			return SuspendDevices();
		if (model.devicesToResume.size())
			return ResumeDevices();
		if(model.devicesToDeplace.size())
			return TransferDevicesToModelDeviceType();
		if(model.devicesToCreate.size())
			return CreateDevicesToModelDeviceType();
		itCurrentModel++;
	}
	lastCheckJobs.clear();
	itCurrentModel = m_ModelsInfo.begin();
	return CheckingJobs();
	AckRequestWithError(DEVIO_OK);
	return Completed;
}

Action::Result ActionDiscoveryReOrg::SuspendDevices()
{
	MODEL_INFO &model = itCurrentModel->second;
	json_spirit::mObject body;
	json_spirit::mArray jsonArray;
	while (model.devicesToSuspend.size())
	{
		json_spirit::mObject device;
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::SuspendDevices for Equipment(%s) Suspend device(id:%s)")
			% m_equipment.id % model.devicesToSuspend.front().c_str();
		jsonArray.push_back(model.devicesToSuspend.front().c_str());
		model.devicesSuspended.push_back(model.devicesToSuspend.front().c_str());
		model.devicesToSuspend.pop_front();
	}
	body["data"] = jsonArray;
	return startSubAction(new ActionHttpPost(m_equipment, "devices/bulk/suspend", body), this, &ActionDiscoveryReOrg::subActionHttpSuspendDevices);
}

Action::Result ActionDiscoveryReOrg::subActionHttpSuspendDevices(Result subActionResult, ActionHttp & subAction)
{
	MODEL_INFO &model = itCurrentModel->second;
	if (subActionResult == Failed)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpSuspendDevices for Equipment(%s) devicetypeModel(%s) Failed")
			% m_equipment.id % model.ModelName;
		AckRequestWithFailed();
		return Failed;
	}
	if (httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpSuspendDevices for Equipment(%s) devicetypeModel(%s) return %d")
			% m_equipment.id % model.ModelName % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	if (subAction.responseValue().type() == json_spirit::obj_type)
	{
		json_spirit::mObject response = subAction.responseValue().get_obj();
		model.suspendJobId = response["jobId"].get_str();
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionHttpSuspendDevices for Equipment(%s) devicetypeModel(%s) JobId:%s")
			% m_equipment.id % model.ModelName % model.suspendJobId;
		return CreateJobs();
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpSuspendDevices for Equipment(%s) devicetypeModel(%s) return not JSON")
			% m_equipment.id % model.ModelName;
		AckRequestWithError(DEVIO_MAX_ECHANGES);
		return Failed;
	}
}

Action::Result ActionDiscoveryReOrg::ResumeDevices()
{
	MODEL_INFO &model = itCurrentModel->second;
	json_spirit::mObject body;
	json_spirit::mArray jsonArray;
	while (model.devicesToResume.size())
	{
		json_spirit::mObject device;
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::resumeDevices for Equipment(%s) Resume device(id:%s)")
			% m_equipment.id % model.devicesToResume.front().c_str();
		jsonArray.push_back(model.devicesToResume.front().c_str());
		model.devicesResumed.push_back(model.devicesToResume.front().c_str());
		model.devicesToResume.pop_front();
	}
	body["data"] = jsonArray;
	return startSubAction(new ActionHttpPost(m_equipment, "devices/bulk/resume", body), this, &ActionDiscoveryReOrg::subActionHttpResumeDevices);
}

Action::Result ActionDiscoveryReOrg::subActionHttpResumeDevices(Result subActionResult, ActionHttp & subAction)
{
	MODEL_INFO &model = itCurrentModel->second;
	if (subActionResult == Failed)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpResumeDevices for Equipment(%s) devicetypeModel(%s) Failed")
			% m_equipment.id % model.ModelName;
		AckRequestWithFailed();
		return Failed;
	}
	if (httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpResumeDevices for Equipment(%s) devicetypeModel(%s) return %d")
			% m_equipment.id % model.ModelName % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	if (subAction.responseValue().type() == json_spirit::obj_type)
	{
		json_spirit::mObject response = subAction.responseValue().get_obj();
		model.resumeJobId = response["jobId"].get_str();
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionHttpResumeDevices for Equipment(%s) devicetypeModel(%s) JobId:%s")
			% m_equipment.id % model.ModelName % model.resumeJobId;
		return CreateJobs();
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpResumeDevices for Equipment(%s) devicetypeModel(%s) return not JSON")
			% m_equipment.id % model.ModelName;
		AckRequestWithError(DEVIO_MAX_ECHANGES);
		return Failed;
	}
}

Action::Result ActionDiscoveryReOrg::TransferDevicesToModelDeviceType()
{
	MODEL_INFO &model = itCurrentModel->second;
	json_spirit::mObject body;
	body["deviceTypeId"] = model.devicetypeId.c_str();
	json_spirit::mArray jsonArray;
	while(model.devicesToDeplace.size())
	{
		json_spirit::mObject device;
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::TransferDevicesToModelDeviceType for Equipment(%s) move device(id:%s) to devicetype(name:%s id:%s)")
			% m_equipment.id % model.devicesToDeplace.front().c_str() % model.ModelName % model.devicetypeId.c_str();
		device["id"] = model.devicesToDeplace.front().c_str();
		device["keepHistory"] = true;
		if(model.Model == "OFF CONTRACT")
			device["activable"] = false;
		else if(model.Model != "SUSPENDED") 
			device["activable"] = true;
		jsonArray.push_back(device);
		if(model.Model != "SUSPENDED" && model.Model != "OFF CONTRACT")
			model.devicesDeplaced.push_back(model.devicesToDeplace.front().c_str());
		model.devicesToDeplace.pop_front();		
	}	
	body["data"] = jsonArray;
	return startSubAction( new ActionHttpPost(m_equipment, "devices/bulk/transfer",body), this, &ActionDiscoveryReOrg::subActionHttpTransferDevicesToModelDeviceType);
}

Action::Result ActionDiscoveryReOrg::subActionHttpTransferDevicesToModelDeviceType(Result subActionResult, ActionHttp & subAction)
{
	MODEL_INFO &model = itCurrentModel->second;
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpTransferDevicesToModelDeviceType for Equipment(%s) devicetypeModel(%s) Failed")
			% m_equipment.id % model.ModelName;
		AckRequestWithFailed();
		return Failed;
	}
	if( httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpTransferDevicesToModelDeviceType for Equipment(%s) devicetypeModel(%s) return %d")
			% m_equipment.id % model.ModelName % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	if( subAction.responseValue().type() == json_spirit::obj_type )
	{	
		json_spirit::mObject response = subAction.responseValue().get_obj();
		model.transfertJobId = response["jobId"].get_str();
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionHttpTransferDevicesToModelDeviceType for Equipment(%s) devicetypeModel(%s) JobId:%s")
				% m_equipment.id % model.ModelName % model.transfertJobId;
		return CreateJobs();
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpTransferDevicesToModelDeviceType for Equipment(%s) devicetypeModel(%s) return not JSON")
			% m_equipment.id % model.ModelName;
		AckRequestWithError( DEVIO_MAX_ECHANGES );
		return Failed;
	}
}

Action::Result ActionDiscoveryReOrg::CreateDevicesToModelDeviceType()
{
	MODEL_INFO &model = itCurrentModel->second;
	json_spirit::mObject create;
	create["deviceTypeId"] =  model.devicetypeId.c_str();
	if(model.productCertificate == "")
		create["prototype"] = true;
	else
	{
		create["prototype"] = false;
		json_spirit::mObject Key;
		Key["key"] = model.productCertificate.c_str();
		create["productCertificate"] = Key;
	}
	json_spirit::mArray devices;
	while(model.devicesToCreate.size())
	{	
		ideviceTypeInfo id = m_deviceTypeInfo.find(model.devicesToCreate.front());
		if(id != m_deviceTypeInfo.end())
		{
			json_spirit::mObject device;
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::CreateDevicesToModelDeviceType for Equipment(%s) create device(id:%s,PAC:%s) to devicetype(name:%s id:%s)")
				% m_equipment.id % (id->second).GatewayOrDeviceId.c_str() % (id->second).PAC.c_str() % model.ModelName % model.devicetypeId.c_str();
			device["id"] = (id->second).GatewayOrDeviceId.c_str();
			device["pac"] = (id->second).PAC.c_str();
			devices.push_back(device);
			model.devicesCreated.push_back((id->second).GatewayOrDeviceId);			
		}
		model.devicesToCreate.pop_front();
	}	
	create["data"] = devices;
	return startSubAction( new ActionHttpPost(m_equipment, "devices/bulk",create), this, &ActionDiscoveryReOrg::subActionHttpCreateDevicesToModelDeviceType);
}
Action::Result ActionDiscoveryReOrg::subActionHttpCreateDevicesToModelDeviceType(Result subActionResult, ActionHttp & subAction)
{
	MODEL_INFO &model = itCurrentModel->second;
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpCreateDevicesToModelDeviceType for Equipment(%s) devicetypeModel(%s) Failed")
			% m_equipment.id % model.ModelName;
		AckRequestWithFailed();
		return Failed;
	}
	if( httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpCreateDevicesToModelDeviceType for Equipment(%s) devicetypeModel(%s) return %d")
			% m_equipment.id % model.ModelName % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	if( subAction.responseValue().type() == json_spirit::obj_type )
	{	
		json_spirit::mObject response = subAction.responseValue().get_obj();
		model.createJobId = response["jobId"].get_str();
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionHttpCreateDevicesToModelDeviceType for Equipment(%s) devicetypeModel(%s) JobId:%s")
				% m_equipment.id % model.ModelName % model.createJobId;
		return CreateJobs();
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpCreateDevicesToModelDeviceType for Equipment(%s) devicetypeModel(%s) return not JSON")
			% m_equipment.id % model.ModelName;
		AckRequestWithError( DEVIO_MAX_ECHANGES );
		return Failed;
	}
}
bool ActionDiscoveryReOrg::ThereAreJobs()
{	
	itModelInfo it = m_ModelsInfo.begin();
	while(it != m_ModelsInfo.end())
	{
		MODEL_INFO &model = it->second;
		if(model.suspendJobId != "")
			return true;
		if(model.resumeJobId != "")
			return true;
		if(model.transfertJobId != "")
			return true;
		if(model.createJobId != "")
			return true;
		it++;
	}
	return false;
}

Action::Result ActionDiscoveryReOrg::CheckingJobs()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::CheckingJobs for Equipment(%s) checking all Jobs")
				% m_equipment.id ;

	while(itCurrentModel != m_ModelsInfo.end())
	{
		MODEL_INFO &model = itCurrentModel->second;
		if(model.suspendJobId != "" && lastCheckJobs.find(model.suspendJobId) == lastCheckJobs.end())
			return checkingJob(Job::suspend);
		if (model.resumeJobId != "" && lastCheckJobs.find(model.resumeJobId) == lastCheckJobs.end())
			return checkingJob(Job::resume);
		if(model.transfertJobId != "" && lastCheckJobs.find(model.transfertJobId) == lastCheckJobs.end())
			return checkingJob(Job::transfert);
		if(model.createJobId != "" && lastCheckJobs.find(model.createJobId) == lastCheckJobs.end())
			return checkingJob(Job::create);
		itCurrentModel++;
	}

	if(ThereAreJobs())
		return startSubAction( new ActionTimer(m_equipment, 3000), this, &ActionDiscoveryReOrg::subActionTimerReCheckingJobs);

	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::CheckingJobs for Equipment(%s) there is no more Jobs")
				% m_equipment.id ;


	AckRequestWithError(DEVIO_OK);
	return Completed;
}

Action::Result ActionDiscoveryReOrg::subActionTimerReCheckingJobs(Result subActionResult, ActionTimer & subAction)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionTimerReCheckingJobs ReCheking all Jobs for Equipment(%s)")
				% m_equipment.id ;
	lastCheckJobs.clear();
	itCurrentModel = m_ModelsInfo.begin();
	return CheckingJobs();
}

Action::Result ActionDiscoveryReOrg::checkingJob(int aJob)
{
	MODEL_INFO &model = itCurrentModel->second;
	std::string url; 
	
	
	switch (aJob)
	{
		case Job::create:
			url = "devices/bulk/";
			url += model.createJobId;
			lastCheckJobs.insert(model.createJobId);
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::checkingJob for Equipment(%s) devicetypeModel(%s) checking Create Job(id:%s) ")
				% m_equipment.id % model.ModelName % model.createJobId;
			return startSubAction(new ActionHttpGet(m_equipment, url), this, &ActionDiscoveryReOrg::subActionHttpcheckingCreateJob);
			break;
		case Job::transfert :
			url = "devices/bulk/";
			url += model.transfertJobId;
			lastCheckJobs.insert(model.transfertJobId);
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::checkingJob for Equipment(%s) devicetypeModel(%s) checking transfert Job(id:%s) ")
				% m_equipment.id % model.ModelName % model.transfertJobId;
			return startSubAction(new ActionHttpGet(m_equipment, url), this, &ActionDiscoveryReOrg::subActionHttpcheckingTransfertJob);
			break;
		case Job::suspend :
			url = "devices/bulk/suspend/";
			url += model.suspendJobId;
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::checkingJob for Equipment(%s) devicetypeModel(%s) checking Suspend Job(id:%s) ")
				% m_equipment.id % model.ModelName % model.suspendJobId;
			lastCheckJobs.insert(model.suspendJobId);
			return startSubAction(new ActionHttpGet(m_equipment, url), this, &ActionDiscoveryReOrg::subActionHttpcheckingSuspendJob);
			break;
		case Job::resume :
			url = "devices/bulk/resume/";
			url += model.resumeJobId;
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::checkingJob for Equipment(%s) devicetypeModel(%s) checking Resume Job(id:%s) ")
				% m_equipment.id % model.ModelName % model.resumeJobId;
			lastCheckJobs.insert(model.resumeJobId);
			return startSubAction(new ActionHttpGet(m_equipment, url), this, &ActionDiscoveryReOrg::subActionHttpcheckingResumeJob);
			break;
		default:
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::checkingJob for Equipment(%s) devicetypeModel(%s) checking Job Not supported ")
				% m_equipment.id % model.ModelName;
			AckRequestWithError(DEVIO_NOT_SUPPORTED);
			return Failed;
			break;

	}
}

Action::Result ActionDiscoveryReOrg::subActionHttpcheckingSuspendJob(Result subActionResult, ActionHttp & subAction)
{
	MODEL_INFO &model = itCurrentModel->second;
	if (subActionResult == Failed)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpcheckingSuspendJob for Equipment(%s) devicetypeModel(%s) Failed")
			% m_equipment.id % model.ModelName;
		AckRequestWithFailed();
		return Failed;
	}
	if (httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpcheckingSuspendJob for Equipment(%s) devicetypeModel(%s) return %d")
			% m_equipment.id % model.ModelName % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	if (subAction.responseValue().type() == json_spirit::obj_type)
	{
		json_spirit::mObject response = subAction.responseValue().get_obj();
		if (response["jobDone"].get_bool() == false)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n ActionDiscoveryReOrg::subActionHttpcheckingSuspendJob for Equipment(%s) devicetypeModel(%s) Job(id:%s) not finish")
				% m_equipment.id % model.ModelName % model.suspendJobId;
			return CheckingJobs();
		}
		else if (response["status"].get_obj()["total"].get_int() == response["status"].get_obj()["nbSuccess"].get_int())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionHttpcheckingSuspendJob for Equipment(%s) devicetypeModel(%s) Job(id:%s) finish OK")
				% m_equipment.id % model.ModelName % model.suspendJobId;

			Interface::global().dataBase()->BeginMutiTransaction();
			while (model.devicesSuspended.size())
			{
				DeleteParameters(model.devicesSuspended.front());
				model.devicesSuspended.pop_front();
			}
			Interface::global().dataBase()->EndMutiTransaction();

			model.suspendJobId = "";
			return CheckingJobs();
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionHttpcheckingSuspendJob for Equipment(%s) devicetypeModel(%s) Job(id:%s) finish KO")
				% m_equipment.id % model.ModelName % model.suspendJobId;;
			json_spirit::mArray error = response["status"].get_obj()["errors"].get_array();
			for (int i = 0; i < (int)error.size(); i++)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpcheckingSuspendJob for Equipment(%s) devicetypeModel(%s) error[%d]:type=%d entity:%s message:%s")
					% m_equipment.id % model.ModelName % i % error[i].get_obj()["type"].get_int() % error[i].get_obj()["entity"].get_str() % error[i].get_obj()["message"].get_str();
				std::list<std::string>::iterator it;
				for (it = model.devicesSuspended.begin(); it != model.devicesSuspended.end(); ++it)
				{
					std::string device = *it;
					if (stricmp(device.c_str(), error[i].get_obj()["entity"].get_str().c_str()) == 0)
					{
						break;
					}
				}
				if (it != model.devicesSuspended.end())
					model.devicesSuspended.erase(it);
			}

			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpcheckingSuspendJob for Equipment(%s) devicetypeModel(%s) return error")
				% m_equipment.id % model.ModelName;

			Interface::global().dataBase()->BeginMutiTransaction();
			while (model.devicesSuspended.size())
			{
				DeleteParameters(model.devicesSuspended.front());
				model.devicesSuspended.pop_front();
			}
			Interface::global().dataBase()->EndMutiTransaction();

			AckRequestWithError(DEVIO_TASK_INHIBITION_OFF);
			return Failed;
		}
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpcheckingSuspendJob for Equipment(%s) devicetypeModel(%s) return not JSON")
			% m_equipment.id % model.ModelName;
		AckRequestWithError(DEVIO_MAX_ECHANGES);
		return Failed;
	}
}

Action::Result ActionDiscoveryReOrg::subActionHttpcheckingResumeJob(Result subActionResult, ActionHttp & subAction)
{
	MODEL_INFO &model = itCurrentModel->second;
	if (subActionResult == Failed)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpcheckingResumeJob for Equipment(%s) devicetypeModel(%s) Failed")
			% m_equipment.id % model.ModelName;
		AckRequestWithFailed();
		return Failed;
	}
	if (httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpcheckingResumeJob for Equipment(%s) devicetypeModel(%s) return %d")
			% m_equipment.id % model.ModelName % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	if (subAction.responseValue().type() == json_spirit::obj_type)
	{
		json_spirit::mObject response = subAction.responseValue().get_obj();
		if (response["jobDone"].get_bool() == false)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n ActionDiscoveryReOrg::subActionHttpcheckingResumeJob for Equipment(%s) devicetypeModel(%s) Job(id:%s) not finish")
				% m_equipment.id % model.ModelName % model.suspendJobId;
			return CheckingJobs();
		}
		else if (response["status"].get_obj()["total"].get_int() == response["status"].get_obj()["nbSuccess"].get_int())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionHttpcheckingResumeJob for Equipment(%s) devicetypeModel(%s) Job(id:%s) finish OK")
				% m_equipment.id % model.ModelName % model.suspendJobId;
			while (model.devicesResumed.size())
			{
				std::list<std::string>::iterator iter = std::find(model.devicesDeplaced.begin(), model.devicesDeplaced.end(), model.devicesResumed.front());
				if (iter == model.devicesDeplaced.end()) //Si il n'y a plus d'action de transfert en cours sur ce device!
					flushIODevice(model.devicesResumed.front(), DEVIO_OK);
				model.devicesResumed.pop_front();
			}
			model.resumeJobId = "";		
			return CheckingJobs();
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionHttpcheckingResumeJob for Equipment(%s) devicetypeModel(%s) Job(id:%s) finish KO")
				% m_equipment.id % model.ModelName % model.suspendJobId;;
			json_spirit::mArray error = response["status"].get_obj()["errors"].get_array();
			for (int i = 0; i < (int)error.size(); i++)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpcheckingResumeJob for Equipment(%s) devicetypeModel(%s) error[%d]:type=%d entity:%s message:%s")
					% m_equipment.id % model.ModelName % i % error[i].get_obj()["type"].get_int() % error[i].get_obj()["entity"].get_str() % error[i].get_obj()["message"].get_str();
				std::list<std::string>::iterator it;
				for (it = model.devicesResumed.begin(); it != model.devicesResumed.end(); ++it)
				{
					std::string device = *it;
					if (stricmp(device.c_str(), error[i].get_obj()["entity"].get_str().c_str()) == 0)
					{
						flushIODevice(device, DEVIO_TASK_INHIBITION_ON);
						break;
					}
				}
				if (it != model.devicesResumed.end())
					model.devicesResumed.erase(it);

			}
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpcheckingResumeJob for Equipment(%s) devicetypeModel(%s) return error")
				% m_equipment.id % model.ModelName;
			while (model.devicesResumed.size())
			{
				flushIODevice(model.devicesDeplaced.front(), DEVIO_OK);
				model.devicesResumed.pop_front();
			}
			AckRequestWithError(DEVIO_TASK_INHIBITION_ON);
			return Failed;
		}
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpcheckingResumeJob for Equipment(%s) devicetypeModel(%s) return not JSON")
			% m_equipment.id % model.ModelName;
		AckRequestWithError(DEVIO_MAX_ECHANGES);
		return Failed;
	}
}

Action::Result ActionDiscoveryReOrg::subActionHttpcheckingTransfertJob(Result subActionResult, ActionHttp & subAction)
{
	MODEL_INFO &model = itCurrentModel->second;
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpcheckingTransfertJob for Equipment(%s) devicetypeModel(%s) Failed")
			% m_equipment.id % model.ModelName;
		AckRequestWithFailed();
		return Failed;
	}
	if( httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpcheckingTransfertJob for Equipment(%s) devicetypeModel(%s) return %d")
			% m_equipment.id % model.ModelName % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	if( subAction.responseValue().type() == json_spirit::obj_type )
	{
		json_spirit::mObject response = subAction.responseValue().get_obj();
		if( response["jobDone"].get_bool() == false)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n ActionDiscoveryReOrg::subActionHttpcheckingTransfertJob for Equipment(%s) devicetypeModel(%s) Job(id:%s) not finish")
				% m_equipment.id % model.ModelName % model.transfertJobId;
			return CheckingJobs();
		}
		else if(response["total"].get_int() == response["status"].get_obj()["success"].get_int())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionHttpcheckingTransfertJob for Equipment(%s) devicetypeModel(%s) Job(id:%s) finish OK")
				% m_equipment.id % model.ModelName % model.transfertJobId;
			while(model.devicesDeplaced.size())
			{
				std::list<std::string>::iterator iter = std::find(model.devicesResumed.begin(), model.devicesResumed.end(), model.devicesDeplaced.front());
				if(iter == model.devicesResumed.end()) //Si il y a encore une action de Resume en cours sur ce device!
					flushIODevice(model.devicesDeplaced.front(),DEVIO_OK);
				model.devicesDeplaced.pop_front();	
			}
			model.transfertJobId = "";
			return CheckingJobs();
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionHttpcheckingTransfertJob for Equipment(%s) devicetypeModel(%s) Job(id:%s) finish KO")
				% m_equipment.id % model.ModelName % model.transfertJobId;;
			json_spirit::mArray error = response["status"].get_obj()["errors"].get_array();
			for(int i=0;i < (int) error.size();i++)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpcheckingTransfertJob for Equipment(%s) devicetypeModel(%s) error[%d]:type=%d entity:%s message:%s")
					% m_equipment.id % model.ModelName % i % error[i].get_obj()["type"].get_int() % error[i].get_obj()["entity"].get_str() % error[i].get_obj()["message"].get_str();
				std::list<std::string>::iterator it; 
				for (it = model.devicesDeplaced.begin(); it != model.devicesDeplaced.end(); ++it)
				{
					std::string device = *it;
					if(stricmp(device.c_str(),error[i].get_obj()["entity"].get_str().c_str())==0)
					{
						flushIODevice(device,DEVIO_NOT_AVAILABLE);
						break;
					}
				}
				if(it !=  model.devicesDeplaced.end())
					 model.devicesDeplaced.erase(it);
			}
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpcheckingTransfertJob for Equipment(%s) devicetypeModel(%s) return error")
			% m_equipment.id % model.ModelName;
			while(model.devicesDeplaced.size())
			{
				flushIODevice(model.devicesDeplaced.front(),DEVIO_OK);
				model.devicesDeplaced.pop_front();	
			}
			AckRequestWithError( DEVIO_NOT_AVAILABLE );
			return Failed;
		}
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpcheckingTransfertJob for Equipment(%s) devicetypeModel(%s) return not JSON")
			% m_equipment.id % model.ModelName;
		AckRequestWithError( DEVIO_MAX_ECHANGES );
		return Failed;
	}
}

Action::Result ActionDiscoveryReOrg::subActionHttpcheckingCreateJob(Result subActionResult, ActionHttp & subAction)
{
	MODEL_INFO &model = itCurrentModel->second;
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpcheckingCreateJob for Equipment(%s) devicetypeModel(%s) Failed")
			% m_equipment.id % model.ModelName;
		AckRequestWithFailed();
		return Failed;
	}
	if( httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpcheckingCreateJob for Equipment(%s) devicetypeModel(%s) return %d")
			% m_equipment.id % model.ModelName % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	if( subAction.responseValue().type() == json_spirit::obj_type )
	{
		json_spirit::mObject response = subAction.responseValue().get_obj();
		if( response["jobDone"].get_bool() == false)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n ActionDiscoveryReOrg::subActionHttpcheckingCreateJob for Equipment(%s) devicetypeModel(%s) Job(id:%s) not finish")
				% m_equipment.id % model.ModelName % model.createJobId;
			return CheckingJobs();
		}
		else if(response["total"].get_int() == response["status"].get_obj()["success"].get_int())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionHttpcheckingCreateJob for Equipment(%s) devicetypeModel(%s) Job(id:%s) finish OK")
				% m_equipment.id % model.ModelName % model.createJobId;
			while(model.devicesCreated.size())
			{
				flushIODevice(model.devicesCreated.front(),DEVIO_OK);
				model.devicesCreated.pop_front();	
			}
			model.createJobId = "";
			return CheckingJobs();
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscoveryReOrg::subActionHttpcheckingCreateJob for Equipment(%s) devicetypeModel(%s) Job(id:%s) finish KO")
				% m_equipment.id % model.ModelName % model.createJobId;
			json_spirit::mArray error = response["status"].get_obj()["errors"].get_array();
			for(int i=0;i < (int) error.size();i++)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpcheckingCreateJob for Equipment(%s) devicetypeModel(%s) error[%d]:type=%d entity:%s message:%s")
					% m_equipment.id % model.ModelName % i % error[i].get_obj()["type"].get_int() % error[i].get_obj()["entity"].get_str() % error[i].get_obj()["message"].get_str();
				std::list<std::string>::iterator it; 
				for (it = model.devicesCreated.begin(); it != model.devicesCreated.end(); ++it)
				{
					std::string device = *it;
					if(stricmp(device.c_str(),error[i].get_obj()["entity"].get_str().c_str())==0)
					{
						if(strstr(error[i].get_obj()["message"].get_str().c_str(),"Invalid PAC"))
							flushIODevice(device,DEVIO_DATA_ERROR);
						else if(strstr(error[i].get_obj()["message"].get_str().c_str(),"Invalid Product certificate"))
							flushIODevice(device,DEVIO_BAD_OBJECT);
						else
							flushIODevice(device,DEVIO_BAD_PARAMETERS);
						break;
					}
				}
				if(it !=  model.devicesCreated.end())
					 model.devicesCreated.erase(it);
			}
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpcheckingCreateJob for Equipment(%s) devicetypeModel(%s) return error")
			% m_equipment.id % model.ModelName;
			while(model.devicesCreated.size())
			{
				flushIODevice(model.devicesCreated.front(),DEVIO_OK);
				model.devicesCreated.pop_front();	
			}
			AckRequestWithError( DEVIO_BAD_PARAMETERS );
			return Failed;
		}
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscoveryReOrg::subActionHttpcheckingCreateJob for Equipment(%s) devicetypeModel(%s) return not JSON")
			% m_equipment.id % model.ModelName;
		AckRequestWithError( DEVIO_MAX_ECHANGES );
		return Failed;
	}
}

} }