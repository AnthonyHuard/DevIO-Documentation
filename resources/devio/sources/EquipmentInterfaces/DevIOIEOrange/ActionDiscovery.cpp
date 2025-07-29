//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2018					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251 4250 )
#endif

#include "stdafx.h"
#include "ActionDiscovery.h"
#include "Interface.h"
#include "ATIM.h"
#include "ENLESS.h"

namespace DevIO { namespace OrangeIE {

ActionDiscovery::ActionDiscovery(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest)
	: Action( equipment )
	, m_discoveryRequest( discoveryRequest )
	, m_offset(0)
	, m_state(DEVIO_OK)
{
	m_downLinkInfo.clear();
	m_devicesToCreate.clear();
	m_devicesCreated.clear();
	m_devicesTodelete.clear();
}

std::string ActionDiscovery::traceName() const
{
	return "discovering equipment";
}
void ActionDiscovery::clean()
{
	ActionDiscovery::AckRequestWithError(DEVIO_EQUIPMENT_DISCONNECTION);
	Action::clean();
}
USHORT ActionDiscovery::getDevicesOfFile()
{
	std::map <std::string,int> refIndex;
	std::map <int,std::string> otherline;
	refIndex.clear();
	otherline.clear();
	std::string m_strfile;
	USHORT usErreur=DEVIO_OK;
	FILE *hFileImport;
	PSZ  pszLine;
	CHAR achBuffer[MAX_SIZE_LINE_FILE_IMPORT+1];
	if( !(Interface::global().parameters[ Interface::ParamEqOrange ].in((PSZ)m_discoveryRequest.data()->achDiscoveryArguments).getValue(m_strfile) ) )
		return	DEVIO_BAD_OBJECT;
	// on ouvre le fichier à importer
	hFileImport = fopen(m_strfile.c_str(),"rt");
	if(!hFileImport)
		return DEVIO_ERROR_OPEN;

	// on lit la ligne des références
	pszLine = fgets(achBuffer,MAX_SIZE_LINE_FILE_IMPORT,hFileImport);
	if(!pszLine)
	{
		if(hFileImport)
			fclose(hFileImport);
		return  DEVIO_NO_DATA;
	}
	std::string line = std::string(pszLine);
	size_t cr= line.find("\n");
	line = line.substr(0,cr);
	int index = 0;
	do
	{
		size_t pos = line.find("\t");
		std::string param = line.substr(0,pos);
		if(!param.empty() )
			refIndex.insert( refIndex_Pair( param, index ) );
		if(pos != std::string::npos)
			line.erase(0,pos+1);
		else
			line.erase(0,pos);
		index++;
	}while(!line.empty());

	int idevEUI, iname, imodel, itags, ideviceStatus, iactivationType, iappEUI, iappKey, iprofile;
	int icoeffA, icoeffB, iSlaves, iGroup, iCnxOptions, iProperties, iConnector, idownLink, iNs, iparameters;
	idevEUI = imodel = iname = itags = ideviceStatus = iactivationType = iappEUI = iappEUI = iprofile = -1;
	icoeffA = icoeffB = iSlaves = iGroup = iCnxOptions = iProperties = iConnector = idownLink = iNs = iparameters = -1;

	irefIndex ii = refIndex.find(std::string("devEUI"));
	if(ii != refIndex.end())
		idevEUI = ii->second;

	ii = refIndex.find(std::string("name"));
	if(ii != refIndex.end())
		iname = ii->second;

	ii = refIndex.find(std::string("model"));
	if(ii != refIndex.end())
		imodel = ii->second;

	ii = refIndex.find(std::string("tags"));
	if(ii != refIndex.end())
		itags = ii->second;

	ii = refIndex.find(std::string("deviceStatus"));
	if(ii != refIndex.end())
		ideviceStatus = ii->second;

	ii = refIndex.find(std::string("activationType"));
	if(ii != refIndex.end())
		iactivationType = ii->second;

	ii = refIndex.find(std::string("appEUI"));
	if(ii != refIndex.end())
		iappEUI = ii->second;

	ii = refIndex.find(std::string("appKey"));
	if(ii != refIndex.end())
		iappKey = ii->second;

	ii = refIndex.find(std::string("DownLink"));
	if(ii != refIndex.end())
		idownLink = ii->second;

	ii = refIndex.find(std::string("profile"));
	if(ii != refIndex.end())
		iprofile = ii->second;

	ii = refIndex.find(std::string("coeffA"));
	if(ii != refIndex.end())
		icoeffA = ii->second;

	ii = refIndex.find(std::string("coeffB"));
	if(ii != refIndex.end())
		icoeffB = ii->second;

	ii = refIndex.find(std::string("slaves"));
	if(ii != refIndex.end())
		iSlaves = ii->second;

	ii = refIndex.find(std::string("group"));
	if(ii != refIndex.end())
		iGroup= ii->second;

	ii = refIndex.find(std::string("connectivityOptions"));
	if(ii != refIndex.end())
		iCnxOptions = ii->second;

	ii = refIndex.find(std::string("properties"));
	if(ii != refIndex.end())
		iProperties = ii->second;

	ii = refIndex.find(std::string("connector"));
	if(ii != refIndex.end())
		iConnector= ii->second;

	ii = refIndex.find(std::string("ns"));
	if(ii != refIndex.end())
		iNs= ii->second;

	ii = refIndex.find(std::string("parameters"));
	if(ii != refIndex.end())
		iparameters = ii->second;

	if(idevEUI<0 || imodel<0 || iappEUI<0 || iappKey<0 || iprofile<0)
	{
		if(hFileImport)
			fclose(hFileImport);
		return DEVIO_BAD_CONFIG;
	}
	//on lit les autres lignes
	do{
		otherline.clear();
		pszLine = fgets(achBuffer,MAX_SIZE_LINE_FILE_IMPORT,hFileImport);
		if(pszLine)
		{
			std::string line = std::string(pszLine);
			size_t cr= line.find("\n");
			line = line.substr(0,cr);
			int index = 0;
			do
			{
				size_t pos = line.find("\t");
				std::string param = line.substr(0,pos);
				if(!param.empty() )
					otherline.insert( otherline_Pair( index, param ) );
				if(pos != std::string::npos)
					line.erase(0,pos+1);
				else
					line.erase(0,pos);
				index++;
			}while(!line.empty());
			if(otherline.size())
			{
				DEVICE_INFO deviceInfo;
				iotherline io = otherline.find(idevEUI);
				if(io != otherline.end())
				{
					deviceInfo.fullAddress = io->second;
					IoT::DecodeTools::GetDeviceID(io->second, deviceInfo.devEUI, deviceInfo.gatewayOrDevEUI);
				}
				else
					usErreur = DEVIO_BAD_CONFIG;

				io = otherline.find(imodel);
				if(io != otherline.end())
					deviceInfo.model = io->second;
				else
					usErreur = DEVIO_BAD_CONFIG;

				io = otherline.find(iname);
				if(io != otherline.end())
					deviceInfo.name = io->second;
				else
					deviceInfo.name = deviceInfo.devEUI + "_" + deviceInfo.model;

				io = otherline.find(itags);
				if(io != otherline.end())
				{
					deviceInfo.tagsStr = io->second;
					std::string tagslist = io->second;
					while(!tagslist.empty())
					{
						size_t pos = tagslist.find(",");
						if(pos !=std::string::npos)
						{
							deviceInfo.tags.push_back( tagslist.substr(0,pos));
							tagslist.erase(0,pos+1);
						}
						else
						{
							deviceInfo.tags.push_back( tagslist);
							tagslist.clear();
						}
					}
				}
				
				std::string prefixTag = Interface::global().ptag().empty()?"": (Interface::global().ptag() + "_" + m_equipment.id.equipmentAddress);
				if(!prefixTag.empty()) deviceInfo.tags.push_back(prefixTag);

				std::string filteringTag= Interface::global().tag();
				if(!filteringTag.empty()) deviceInfo.tags.push_back(filteringTag);
				
				io = otherline.find(ideviceStatus);
				if(io != otherline.end())
					deviceInfo.deviceStatus = io->second;
				else
					deviceInfo.deviceStatus = "1";

				io = otherline.find(iactivationType);
				if(io != otherline.end())
					deviceInfo.activationType = io->second;
				else
					deviceInfo.activationType = "OTAA";

				io = otherline.find(iappEUI);
				if(io != otherline.end())
					deviceInfo.appEUI = io->second;
				else
					usErreur = DEVIO_BAD_CONFIG;

				io = otherline.find(iappKey);
				if(io != otherline.end())
					deviceInfo.appKey = io->second;
				else
					usErreur = DEVIO_BAD_CONFIG;

				io = otherline.find(iprofile);
				if(io != otherline.end())
					deviceInfo.profile = io->second;
				else
					usErreur = DEVIO_BAD_CONFIG;

				io = otherline.find(icoeffA);
				if(io != otherline.end())
					deviceInfo.coeffA = io->second;
				else
					deviceInfo.coeffA = "";

				io = otherline.find(icoeffB);
				if(io != otherline.end())
					deviceInfo.coeffB = io->second;
				else
					deviceInfo.coeffB = "";

				if(iSlaves >= 0)
				{
					io = otherline.find(iSlaves);
					if(io != otherline.end())
					{
						std::string strSlaves = io->second;
						while(!strSlaves.empty())
						{
							size_t pos = strSlaves.find(",");
							std::string slave = strSlaves.substr(0,pos);
							if(!slave.empty())
							{
								size_t pos2 = slave.find("-");
								std::string slavenumberStart = slave.substr(0,pos2);
								std::string slavenumberStop;
								if(pos2 != std::string::npos)
									slavenumberStop = slave.substr(pos2+1);
								else
									slavenumberStop = slavenumberStart;
								if(!slavenumberStart.empty())
								{
									byte bystart = (byte) atoi(slavenumberStart.c_str());
									byte bystop = (byte) atoi(slavenumberStop.c_str());
									for(int by= (int) bystart;by<= (int) bystop;by++)
									{
										deviceInfo.Slaves.insert((byte) by);
									}
								}
							}
							if(pos != std::string::npos)
								strSlaves.erase(0,pos+1);
							else
								strSlaves.erase(0,pos);
							index++;
						}

					}
				}

				io = otherline.find(iGroup);
				if(io != otherline.end())
					deviceInfo.group = io->second;
				else
					deviceInfo.group = "";

				io = otherline.find(iCnxOptions);
				if(io != otherline.end())
					deviceInfo.cnxOptions = io->second;
				else
					deviceInfo.cnxOptions = "";

				io = otherline.find(iProperties);
				if(io != otherline.end())
					deviceInfo.properties = io->second;
				else
					deviceInfo.properties = "";

				io = otherline.find(iConnector);
				if(io != otherline.end())
					deviceInfo.connector = io->second;
				else
					deviceInfo.connector = "lora";

				io = otherline.find(idownLink);
				if(io != otherline.end())
					deviceInfo.s_downLink = io->second;
				else
					deviceInfo.s_downLink = "0";

				io = otherline.find(iNs);
				if(io != otherline.end())
					deviceInfo.ns = io->second;
				else
					deviceInfo.ns = "lora";

				io = otherline.find(iparameters);
				if(io != otherline.end())
					deviceInfo.parameters = io->second;
				else
					deviceInfo.parameters = "";

				usErreur = addOrUpdateParameters(&deviceInfo, m_equipment.id.equipmentAddress);
				if(!usErreur)
				{
					idevicesInfo id = m_devicesToCreate.find(deviceInfo.gatewayOrDevEUI);
					if(id == m_devicesToCreate.end())
						m_devicesToCreate.insert( devicesInfo_Pair(deviceInfo.gatewayOrDevEUI, deviceInfo) );
				}
			}
		}

	}while(pszLine && !usErreur );

	if(hFileImport)
		fclose(hFileImport);
	return(usErreur);
}
void ActionDiscovery::AckRequestWithError(USHORT usError)
{
	discoveredEquipment.setState( usError );
	m_discoveryRequest.data()->sHeader.sStatus.usEquipment = usError;
	discoveredEquipment.apply( m_discoveryRequest.data() );
}
void ActionDiscovery::AckRequestWithFailed()
{
	discoveredEquipment.setState( DEVIO_SYSTEM_ERROR );
	m_discoveryRequest.data()->sHeader.sStatus.usEquipment = DEVIO_SYSTEM_ERROR;
	discoveredEquipment.apply( m_discoveryRequest.data() );
}
void ActionDiscovery::AckRequestWithHttpError(long httpError)
{
	USHORT usError= httpStatusToDevioStatus(httpError);
	discoveredEquipment.setState( usError );
	m_discoveryRequest.data()->sHeader.sStatus.usEquipment = usError;
	discoveredEquipment.apply( m_discoveryRequest.data() );
}
USHORT ActionDiscovery::addOrUpdateParameters(DEVICE_INFO* deviceData, const std::string& equipmentAddress)
{
	std::string deviceId = "urn:lo:nsid:" + deviceData->ns + ":" + deviceData->gatewayOrDevEUI;
	if( !Interface::global().dataBase()->AddOrUpdateParameters(deviceId, deviceData->parameters, equipmentAddress))
		return DEVIO_BAD_CONFIG;

	return DEVIO_OK;
}
USHORT ActionDiscovery::DeleteParameters(std::string deviceID)
{
	if (!Interface::global().dataBase()->deletedeviceID(deviceID))
		return DEVIO_BAD_CONFIG;

	return DEVIO_OK;
}
void ActionDiscovery::insertblocDownlinkData(DEVICE_INFO* deviceInfo, bool bFr)
{
	std::string prefix;
	if (!m_equipment.oneDevice())
		prefix = deviceInfo->devEUI + ADD_RESS_SEPARATOR;
	std::string addressPrefix = deviceInfo->fullAddress + ADD_RESS_SEPARATOR;

	DevIO::kit::DiscoveredBloc& downlink = deviceInfo->downLink;
	std::string downLinkAdd = addressPrefix + ADD_DOWNLINK;
	std::string downLinkName= deviceInfo->devEUI + ADD_RESS_SEPARATOR + ADD_DOWNLINK;
	downlink.setAddress(downLinkAdd);
	downlink.setInfoFlags(DEVIO_NO_FLAG);
	downlink.sHeaderIO.ulPeriodicity = 1000;
	downlink.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	sprintf((PSZ) downlink.sHeaderIO.aucParameters ,"-SINGLEWRITE -M %s",deviceInfo->model.c_str());
	downlink[DEVIO_ID_PARAMETER_DESCRIPTION] = downLinkName;

	DevIO::kit::DiscoveredData infoCode;
	std::string infoCodeAdd = addressPrefix + ADD_DOWNLINK_INFOCODE;
	std::string infoCodeName = prefix + (bFr?"StatutTransmission":"DownlinkStatus");
	infoCode.setAddress(infoCodeAdd);
	infoCode.setInfoFlags(DEVIO_NO_FLAG);
	infoCode.setType( DEVIO_DATA_USHORT );
	infoCode.sHeaderIO.usIOType = DEVIO_INPUT;
	infoCode.sHeaderIO.ulPeriodicity = 0;
	infoCode[ DEVIO_ID_PARAMETER_DESCRIPTION ] = infoCodeName;
	downlink.add(infoCode);

	bool isBlocDownlink = false;
	Interface::global().decoderFactory.insertBlocDownlinkData(downlink, deviceInfo->model, prefix, addressPrefix, bFr, isBlocDownlink);
}
void ActionDiscovery::insertMQTTRCNXData()
{
	//insert MQTTRCNX pour la déconnexion/reconnexion manuel du broker
	DevIO::kit::DiscoveredData MQTTRecnx;
	MQTTRecnx.setAddress("MQTTRCNX");
	MQTTRecnx.setInfoFlags(DEVIO_NO_FLAG);
	MQTTRecnx.setType( DEVIO_DATA_BOOL );
	MQTTRecnx.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	MQTTRecnx.sHeaderIO.ulPeriodicity = 0;
	MQTTRecnx[ DEVIO_ID_PARAMETER_DESCRIPTION ] = "MQTTRCNX";
	discoveredEquipment.add(MQTTRecnx);
}
bool ActionDiscovery::isFr()
{
	return Interface::global().parameters[Interface::ParamEqFr].in((PSZ)m_discoveryRequest.data()->aucEquipmentParameters).isSet();
}
bool ActionDiscovery::oneDevicedownlink()
{
	return (Interface::global().downlink() && m_equipment.oneDevice());
}
USHORT ActionDiscovery::insertData(DEVICE_INFO* deviceInfo)
{
	USHORT usErreur = DEVIO_OK;
	//Create decoder
	std::unique_ptr<DevIO::IoT::IDecoder> pDecoder( Interface::global().decoderFactory.createDecoder(&(Interface::global()), deviceInfo->model, 0, Interface::global().serverName()) );
	if( pDecoder.get() == nullptr )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Decoder(%s) Not Found !!")
			% m_equipment.id
			% deviceInfo->model;
		usErreur = DEVIO_NOT_SUPPORTED;
		return usErreur;
	}

	bool bFr = isFr();

	//create downlink block
	bool isDownlink = false, blocDownLink =false;
	if(m_equipment.oneDevice())
		blocDownLink = oneDevicedownlink();
	else if(!deviceInfo->s_downLink.empty())
		blocDownLink = boost::lexical_cast<bool>(deviceInfo->s_downLink);

	idownLinkInfo it = m_downLinkInfo.find(deviceInfo->gatewayOrDevEUI);
	if(it == m_downLinkInfo.end())
		m_downLinkInfo.insert(downLinkInfo_Pair(deviceInfo->gatewayOrDevEUI,blocDownLink));

	if (blocDownLink)
		insertblocDownlinkData(deviceInfo, bFr);

	std::string blocAdd	 = deviceInfo->fullAddress;
	std::string blocName = deviceInfo->devEUI;
	deviceInfo->bloc.setAddress(blocAdd);
	deviceInfo->bloc.sHeaderIO.ulPeriodicity = 0;
	deviceInfo->bloc.sHeaderIO.usIOType = DEVIO_INPUT;
	deviceInfo->bloc[DEVIO_ID_PARAMETER_DESCRIPTION] = blocName;
	std::string HistoAd		= deviceInfo->fullAddress + ADD_RESS_SEPARATOR + "H";
	std::string HistoName	= deviceInfo->devEUI + ADD_RESS_SEPARATOR + "H";
	deviceInfo->histo.setAddress(HistoAd);
	deviceInfo->histo.setName(HistoName);
	std::string param = "-ETYPE "+  deviceInfo->model + " " + DEVIO_PARAMETER_ALARMS;
	deviceInfo->histo.setParameters( param );

	//ADD SNR & RSSI & SL & FCNT.
	IoT::DecodeTools::insertBlocData("orange",deviceInfo->bloc,deviceInfo->histo,ADD_SNR,DEVIO_DATA_DOUBLE,"NiveauSignalBruit","",deviceInfo->model,deviceInfo->fullAddress, "","",m_equipment.oneDevice());
	IoT::DecodeTools::insertBlocData("orange",deviceInfo->bloc,deviceInfo->histo,ADD_RSSI,DEVIO_DATA_DOUBLE,bFr ? "IndicateurForceSignal":"SignalStrengthIndicator","",deviceInfo->model,deviceInfo->fullAddress, "","",m_equipment.oneDevice());
	IoT::DecodeTools::insertBlocData("orange",deviceInfo->bloc,deviceInfo->histo,ADD_SIGNAL_LEVEL,DEVIO_DATA_BYTE,bFr ? "IndicateurQualiteSignal":"SignalLevelIndicator","",deviceInfo->model,deviceInfo->fullAddress, "","",m_equipment.oneDevice());
	IoT::DecodeTools::insertBlocData("orange",deviceInfo->bloc,deviceInfo->histo,ADD_FCNT,DEVIO_DATA_UINT,bFr ? "Compteur":"Counter","",deviceInfo->model,deviceInfo->fullAddress, "","",m_equipment.oneDevice());

	//coeffA & coeffB
	std::string coeff = "";
	if(!deviceInfo->coeffA.empty())
		coeff += "-coeffA " + deviceInfo->coeffA + (deviceInfo->coeffB.empty() ? "" : " ");
	if(!deviceInfo->coeffB.empty())
		coeff += "-coeffB " + deviceInfo->coeffB;

	pDecoder->DataDiscovery(deviceInfo->bloc,deviceInfo->histo,deviceInfo->downLink,bFr,isDownlink,deviceInfo->model,Interface::global().isPayLoad(),deviceInfo->fullAddress,m_equipment.oneDevice(),coeff,deviceInfo->Slaves);

	return usErreur;
}
void ActionDiscovery::flushIODevice(DEVICE_INFO deviceInfo, USHORT usError)
{
	deviceInfo.bloc.setState(usError);
	deviceInfo.histo.setState(usError);
	discoveredEquipment.add(deviceInfo.bloc);
	discoveredEquipment.add(deviceInfo.histo);

	idownLinkInfo it = m_downLinkInfo.find(deviceInfo.gatewayOrDevEUI);
	if(it != m_downLinkInfo.end() && it->second)
	{
		deviceInfo.downLink.setState(usError);
		discoveredEquipment.add(deviceInfo.downLink);
	}
}
Action::Result ActionDiscovery::start()
{
	if ( !checkEquipmentConnected() )
	{
		AckRequestWithError( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	USHORT usErreur = DEVIO_BAD_OBJECT;
	if (!m_equipment.forceOneDevice())
		usErreur = getDevicesOfFile();
	if ((usErreur == DEVIO_BAD_OBJECT || usErreur == DEVIO_ERROR_OPEN) && m_equipment.oneDevice())
	{
		DEVICE_INFO deviceInfo;
		deviceInfo.model = m_equipment.equipmentType();
		deviceInfo.fullAddress = m_equipment.id.equipmentAddress;
		deviceInfo.parameters  =  m_equipment.equipmentParameters();
		deviceInfo.ns  = "lora";
		IoT::DecodeTools::GetDeviceID(m_equipment.id.equipmentAddress,deviceInfo.devEUI, deviceInfo.gatewayOrDevEUI);

		usErreur = addOrUpdateParameters(&deviceInfo, m_equipment.id.equipmentAddress);
		if(usErreur != DEVIO_OK)
		{
			AckRequestWithError(usErreur);
			return Failed;
		}

		usErreur = insertData(&deviceInfo);
		if(!usErreur)
		{
			flushIODevice(deviceInfo, DEVIO_OK);
			insertMQTTRCNXData();
			AckRequestWithError(DEVIO_OK);
			return Completed;
		}

		AckRequestWithError(usErreur);
		return Failed;
	}
	else if(usErreur)
	{
		AckRequestWithError( usErreur );
		return Failed;
	}

	return getDevices();
}
Action::Result ActionDiscovery::discoverDevices()
{
	if (m_devicesToCreate.size())
	{
		auto it = m_devicesToCreate.begin();
		DEVICE_INFO deviceInfo = it->second;
		m_devicesToCreate.erase(it);
		return createDevice(deviceInfo);
	}

	if (m_devicesCreated.size())
	{
		auto it = m_devicesCreated.begin();
		DEVICE_INFO deviceInfo = *it;
		m_devicesCreated.erase(it);
		return updateDevice(deviceInfo);
	}

	if (m_devicesTodelete.size())
	{
		auto it = m_devicesTodelete.begin();
		DEVICE_INFO deviceInfo = *it;
		m_devicesTodelete.erase(it);
		return deleteInterface(deviceInfo);
	}

	insertMQTTRCNXData();
	AckRequestWithError(m_state);
	return Completed;
}
Action::Result ActionDiscovery::getDevices()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n list devices <%s>")
		% m_equipment.id.equipmentAddress;

	std::string tag = Interface::global().ptag() + "_" + m_equipment.id.equipmentAddress;
	// limit: maximum number of items to return
	// offset: number of items to skip(starts at 0).
	std::stringstream l;
	l << "&limit=" << Interface::global().discoveryLimit();
	l << "&offset=" << m_offset;	

	return startSubAction(new ActionHttpGet(m_equipment, "v1/deviceMgt/devices?tags=" + tag + l.str()), this, &ActionDiscovery::subActionHttpCheckDevices);
}
Action::Result ActionDiscovery::subActionHttpCheckDevices(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpCheckDevices for Equipment(%s) Failed")
			% m_equipment.id;
		AckRequestWithFailed();
		return Failed;
	}

	// 400 : GENERIC_INVALID_PARAMETER_ERROR
	// 403 : GENERIC_ACTION_FORBIDDEN_ERROR
	if( subAction.httpStatus() != 200 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpCheckDevices for Equipment(%s) return %d")
			% m_equipment.id % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}

	if (subAction.responseValue().type() != json_spirit::array_type)
	{
		AckRequestWithError(DEVIO_NO_OK);
		return Failed;
	}

	size_t count = subAction.responseValue().get_array().size();
	json_spirit::mArray devices = subAction.responseValue().get_array();	
	for (size_t i = 0; i < devices.size(); i++)
	{
		json_spirit::mObject device = devices[i].get_obj();
		json_spirit::mObject::iterator it = device.find("id");
		if (it == device.end())
			continue;
		
		const boost::regex deveuiFilter("urn:lo:nsid:([a-zA-Z0-9]+):([a-zA-Z0-9]+)");
		boost::smatch what;
		std::string deveui = it->second.get_str();
		if (!boost::regex_match(deveui, what, deveuiFilter))
			continue;
		
		std::string GatewayOrDevEUI = what[2].str();
		std::string ns = what[1].str();
		auto it1 = m_devicesToCreate.find(GatewayOrDevEUI);
		// devices to delete
		if (it1 == m_devicesToCreate.end())
		{
			DEVICE_INFO deviceInfo;
			deviceInfo.gatewayOrDevEUI = GatewayOrDevEUI;
			deviceInfo.ns = ns;
			m_devicesTodelete.push_back(deviceInfo);
		}

		// devices to update
		if (it1 != m_devicesToCreate.end())
		{
			m_devicesCreated.push_back(it1->second);
			m_devicesToCreate.erase(GatewayOrDevEUI);
		}
	}

	if (count == Interface::global().discoveryLimit()) // On relance l'action de lecture GET
	{
		m_offset += (ULONG)count;
		return getDevices();
	}

	return discoverDevices();
}
// creat new device
Action::Result ActionDiscovery::createDevice(DEVICE_INFO& deviceInfo)
{
	std::string gatewayOrDevEUI = deviceInfo.gatewayOrDevEUI;
	std::string ns = deviceInfo.ns;
	std::string deviceId = "urn:lo:nsid:"+ ns +":" + gatewayOrDevEUI;

	json_spirit::mObject device;
	device["id"] = deviceId;
	device["name"] = deviceInfo.name.c_str() ;
	device["description"] = deviceInfo.name.c_str() ;
	device["defaultDataStreamId"] = device["id"];

	json_spirit::mArray tagsArray;
	for(std::list<std::string>::iterator s = deviceInfo.tags.begin(); s != deviceInfo.tags.end(); s++)
	{
		tagsArray.push_back(*s);
	}

	device["tags"] = tagsArray;

	//register device with properties
	std::string propertiesList = deviceInfo.properties;
	json_spirit::mObject properties;
	propertiesJson(propertiesList,properties);
	if(!properties.empty())
		device["properties"] = properties;

	//register device with interface
	json_spirit::mArray intrfArray;
	interfacesJson(intrfArray, deviceInfo.appEUI, gatewayOrDevEUI, deviceInfo.profile,
				deviceInfo.appKey, deviceInfo.activationType, deviceInfo.connector,
				deviceInfo.deviceStatus, deviceInfo.cnxOptions);
	device["interfaces"] = intrfArray;

	//register device with group
	json_spirit::mObject group;
	std::string groupId, groupPath;
	getJsonParam(deviceInfo.group,groupId, groupPath);
	groupJson(group,groupId,groupPath);
	if(!group.empty()) device["group"] = group;

	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Register device <%s>")
			% gatewayOrDevEUI;
	return startSubAction( new ActionHttpPost(m_equipment, "v1/deviceMgt/devices", device, deviceInfo), this, &ActionDiscovery::subActionHttpCreateDevice);
}
Action::Result ActionDiscovery::subActionHttpCreateDevice(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpCreateDevice for Equipment(%s) Failed")
			% m_equipment.id;
		AckRequestWithFailed();
		return Failed;
	}

	DEVICE_INFO deviceInfo = subAction.deviceInfo();
	// 409 : DM_DEVICE_DUPLICATE(Conflict on device id)
	// 409 : DM_INTERFACE_DUPLICATE(Interface already exists. Conflict on (connector/nodeId))
	if( subAction.httpStatus() == 409 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpCreateDevice for Equipment(%s) return %d")
			% m_equipment.id % subAction.httpStatus();
		
		// DEVICE created manually but without Tags
		// DEVICE assigned to another equipment
		// GET/api/v1/deviceMgt/devices, which does not pull up the list of all DEVICES

		m_equipment.restartInactivityTimer();
		return getConnectorNode(deviceInfo);
	}

	// 400 : GENERIC_INVALID_PARAMETER_ERROR
	// 403 : GENERIC_OFFER_DISABLED_ERROR
	// 403 : GENERIC_ACTION_FORBIDDEN_ERROR
	// 404 : DM_GROUP_NOT_FOUND
	insertData(&deviceInfo);
	if( subAction.httpStatus() != 200 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpCreateDevice for Equipment(%s) return %d")
			% m_equipment.id % subAction.httpStatus();	
		if (subAction.responseValue().type() == json_spirit::obj_type)
		{
			json_spirit::mObject response = subAction.responseValue().get_obj();
			try
			{
				std::string details = response["details"].get_str();
				if(strstr(details.c_str(), "Field [devEUI]"))
					flushIODevice(deviceInfo, DEVIO_DATA_ERROR);
				else if (strstr(details.c_str(), "Field [appKey]"))
					flushIODevice(deviceInfo, DEVIO_BAD_OBJECT);
				else if (strstr(details.c_str(), "Field [appEui]"))
					flushIODevice(deviceInfo, DEVIO_BAD_CONFIG);
				else
					flushIODevice(deviceInfo, DEVIO_BAD_PARAMETERS);
			}
			catch (const std::exception&)
			{
				flushIODevice(deviceInfo, DEVIO_BAD_PARAMETERS);
			}
		}
		else
			flushIODevice(deviceInfo, DEVIO_BAD_PARAMETERS);

		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}

	if( subAction.responseValue().type() != json_spirit::obj_type )
	{
		AckRequestWithError(DEVIO_NO_OK);
		return Failed;
	}

	flushIODevice(deviceInfo, DEVIO_OK);
	return discoverDevices();
}
// delete device
Action::Result ActionDiscovery::deleteDevice(DEVICE_INFO& deviceInfo)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n delete device <%s>")
		% deviceInfo.gatewayOrDevEUI;
	std::string deviceId = "urn:lo:nsid:" + deviceInfo.ns + ":" + deviceInfo.gatewayOrDevEUI;
	return startSubAction(new ActionHttpDelete(m_equipment, "v1/deviceMgt/devices/" + deviceId, deviceInfo), this, &ActionDiscovery::subActionHttpDeleteDevice);
}
Action::Result ActionDiscovery::subActionHttpDeleteDevice(Result subActionResult, ActionHttp& subAction)
{
	if (subActionResult == Failed)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpDeleteDevice for Equipment(%s) Failed")
			% m_equipment.id;
		AckRequestWithFailed();
		return Failed;
	}

	// 204 : NO CONTENT - OK
	// 404 : DM_DEVICE_NOT_FOUND
	if (subAction.httpStatus() != 204 && subAction.httpStatus() != 404)
	{
		// 400 : GENERIC_INVALID_PARAMETER_ERROR
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpDeleteDevice for Equipment(%s) return %d")
			% m_equipment.id% subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	
	if (subAction.httpStatus() != 200 ) m_equipment.restartInactivityTimer();
	return discoverDevices();
}
// delete an interface
Action::Result ActionDiscovery::deleteInterface(DEVICE_INFO& deviceInfo)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n delete device interface <%s>")
		% deviceInfo.gatewayOrDevEUI;
	std::string deviceId = "urn:lo:nsid:" + deviceInfo.ns + ":" + deviceInfo.gatewayOrDevEUI;
	return startSubAction(new ActionHttpDelete(m_equipment, "v1/deviceMgt/connectors/" + deviceInfo.ns + "/nodes/" + deviceInfo.gatewayOrDevEUI, deviceInfo), this, &ActionDiscovery::subActionHttpDeleteInterface);
}
Action::Result ActionDiscovery::subActionHttpDeleteInterface(Result subActionResult, ActionHttp& subAction)
{
	if (subActionResult == Failed)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpDeleteDevice for Equipment(%s) Failed")
			% m_equipment.id;
		AckRequestWithFailed();
		return Failed;
	}

	// 204 : NO CONTENT - OK
	// 404 : DM_CONNECTOR_UNAVAILABLE
	//	   : DM_INTERFACE_NOT_FOUND
	//     : DM_DEVICE_NOT_FOUND
	if (subAction.httpStatus() != 204 && subAction.httpStatus() != 404)
	{
		// 403 : NO GENERIC_OFFER_DISABLED_ERROR
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpDeleteDevice for Equipment(%s) return %d")
			% m_equipment.id% subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}

	if (subAction.httpStatus() != 200) m_equipment.restartInactivityTimer();
	return deleteDevice(subAction.deviceInfo());
}
// update device
Action::Result ActionDiscovery::updateDevice(DEVICE_INFO& deviceInfo)
{
	std::string gatewayOrDevEUI = deviceInfo.gatewayOrDevEUI;
	std::string ns = deviceInfo.ns;
	std::string deviceId = "urn:lo:nsid:"+ ns +":" + gatewayOrDevEUI;

	json_spirit::mObject device;
	device["id"] = deviceId;
	device["name"] = deviceInfo.name.c_str() ;
	device["description"] = deviceInfo.name.c_str() ;
	device["defaultDataStreamId"] = deviceId;

	//update device tags
	json_spirit::mArray tagsArray;
	for(std::list<std::string>::iterator s = deviceInfo.tags.begin(); s != deviceInfo.tags.end(); s++)
	{
		tagsArray.push_back(*s);
	}

	device["tags"] = tagsArray;

	//update device properties
	std::string propertiesList = deviceInfo.properties;
	json_spirit::mObject properties;
	propertiesJson(propertiesList, properties);
	if(!properties.empty())
		device["properties"] = properties;

	//update device group
	json_spirit::mObject group;
	std::string groupId, groupPath;
	getJsonParam(deviceInfo.group, groupId, groupPath);
	groupJson(group,groupId, groupPath);
	if(!group.empty())
		device["group"] = group;

	//Update a device
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Update device <%s>")
			% gatewayOrDevEUI;
	return startSubAction( new ActionHttpPatch(m_equipment, "v1/deviceMgt/devices/"+ deviceId, device, deviceInfo), this, &ActionDiscovery::subActionHttpUpDateDevice);
}
Action::Result ActionDiscovery::subActionHttpUpDateDevice(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpUpDateDevice for Equipment(%s) Failed")
			% m_equipment.id;
		AckRequestWithFailed();
		return Failed;
	}

	// 400 : The device EUI validation has failed (must be an hexadecimal string of size 16)
	// 404 : The device was not found
	// 500 : Internal error. Please, contact the assistance.
	if( subAction.httpStatus() != 200 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpUpDateDevice for Equipment(%s) return %d")
			% m_equipment.id % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}

	return updateDeviceInterface(subAction.deviceInfo());

}
Action::Result ActionDiscovery::updateDeviceInterface(DEVICE_INFO& deviceInfo)
{
	//update device interface:
	std::string gatewayOrDevEUI = deviceInfo.gatewayOrDevEUI;
	std::string ns = !deviceInfo.ns.empty() ? deviceInfo.ns:"lora";

	json_spirit::mObject device;
	device["deviceId"] = "urn:lo:nsid:" + ns + ":" + gatewayOrDevEUI;
	device["enabled"] = boost::lexical_cast<bool>(deviceInfo.deviceStatus);
	//device interface
	json_spirit::mObject definition;
	definitionJson(definition, deviceInfo.appEUI, gatewayOrDevEUI, deviceInfo.profile,
		deviceInfo.appKey, deviceInfo.activationType);
	device["interfaces"] = definition;

	//Update a connector node(interface of a device)
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Update device interface <%s>")
			% gatewayOrDevEUI;
	return startSubAction( new ActionHttpPatch(m_equipment, "v1/deviceMgt/connectors/" + ns + "/nodes/"+ gatewayOrDevEUI, device, deviceInfo), this, &ActionDiscovery::subActionHttpUpDateDeviceInterface);
}
Action::Result ActionDiscovery::subActionHttpUpDateDeviceInterface(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpUpDateDeviceInterface for Equipment(%s) Failed")
			% m_equipment.id;
		AckRequestWithFailed();
		return Failed;
	}

	if( subAction.httpStatus() != 200 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpUpDateDeviceInterface for Equipment(%s) return %d")
			% m_equipment.id % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}

	if( subAction.responseValue().type() != json_spirit::obj_type )
	{
		AckRequestWithError(DEVIO_NO_OK);
		return Failed;
	}

	DEVICE_INFO deviceInfo = subAction.deviceInfo();
	insertData(&deviceInfo);
	flushIODevice(deviceInfo, DEVIO_OK);

	return discoverDevices();
}
// get Connector node
Action::Result ActionDiscovery::getConnectorNode(DEVICE_INFO& deviceInfo)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n get Connector node <%s>")
		% deviceInfo.gatewayOrDevEUI;

	return startSubAction(new ActionHttpGet(m_equipment, "v1/deviceMgt/connectors/" + deviceInfo.ns + "/nodes/" + deviceInfo.gatewayOrDevEUI, deviceInfo), this, &ActionDiscovery::subActionHttpGetConnectorNode);
}
Action::Result ActionDiscovery::subActionHttpGetConnectorNode(Result subActionResult, ActionHttp& subAction)
{
	if (subActionResult == Failed)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpGetConnectorNode for Equipment(%s) Failed")
			% m_equipment.id;
		AckRequestWithFailed();
		return Failed;
	}

	// 200 : OK
	if (subAction.httpStatus() == 200)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n ActionDiscovery::subActionHttpGetConnectorNode for Equipment(%s) return %d")
			% m_equipment.id% subAction.httpStatus();

		// DEVICE created manually but without Tags
		// DEVICE assigned to another equipment
		// GET/api/v1/deviceMgt/devices, which does not pull up the list of all DEVICES

		return updateDevice(subAction.deviceInfo());
	}

	// 400 : Bad request
	// 404 : Not found
	if (subAction.httpStatus() == 400 || subAction.httpStatus() == 404)
	{
		// The device does not exist but cannot be created (createDevice return httpStatus 409)
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpGetConnectorNode for Equipment(%s) return %d")
			% m_equipment.id% subAction.httpStatus();
		m_state = DEVIO_NO_OK;

		DEVICE_INFO deviceInfo = subAction.deviceInfo();
		insertData(&deviceInfo);
		flushIODevice(deviceInfo, DEVIO_MAX_ECHANGES);
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpGetConnectorNode for Equipment(%s) return %d")
			% m_equipment.id% subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}

	if (subAction.httpStatus() != 200) m_equipment.restartInactivityTimer();
	return discoverDevices();
}
// common functions
void ActionDiscovery::interfacesJson(json_spirit::mArray& intrfArray,const std::string& appeui,const std::string& deveui,
									const std::string& profile,const std::string appkey,const std::string& activationType,
									const std::string& connector, const std::string& deviceStatus, std::string& cnxOptions)
{
	json_spirit::mObject js_interface;
	js_interface["connector"] = connector;
	js_interface["enabled"] = boost::lexical_cast<bool>(deviceStatus);

	json_spirit::mObject definition;
	definitionJson(definition,appeui,deveui,profile,appkey,activationType);	
	if(!cnxOptions.empty())
	{
		json_spirit::mObject connectivityOptions;
		std::string acKUl, tdoa;
		getJsonParam(cnxOptions,acKUl, tdoa);
		if(!acKUl.empty())
			connectivityOptions["ackUl"] = boost::lexical_cast<bool>(acKUl);

		if(!tdoa.empty())
			connectivityOptions["tdoa"] = boost::lexical_cast<bool>(tdoa);

		definition["connectivityOptions"] = connectivityOptions;
		
	}

	js_interface["definition"] = definition;
	intrfArray.push_back(js_interface);
}
void ActionDiscovery::definitionJson(json_spirit::mObject& definition,const std::string& appeui,const std::string& deveui,
									const std::string& profile,const std::string appkey,const std::string& activationType)
{
	definition["devEUI"] = deveui.c_str();
	definition["profile"] = profile.c_str();
	definition["appEUI"] = appeui.c_str();
	definition["appKey"] = appkey.c_str();
	definition["activationType"] = activationType.c_str();
}
void ActionDiscovery::groupJson(json_spirit::mObject& group,const std::string& groupId, const std::string& groupPath)
{
	if(!groupId.empty())
		group["id"] = groupId.c_str();

	if(!groupPath.empty())
		group["path"] = groupPath.c_str();
}
void ActionDiscovery::propertiesJson(std::string& propertiesList, json_spirit::mObject& properties)
{
	std::string key, value;
	while(!propertiesList.empty())
	{
		size_t pos = propertiesList.find(",");
		if(pos !=std::string::npos)
		{
			getJsonParam(propertiesList.substr(0,pos),key, value);
			propertiesList.erase(0,pos+1);
		}
		else
		{
			getJsonParam(propertiesList,key, value);
			propertiesList.clear();
		}

		properties[key] = value;
	}
}
void ActionDiscovery::getJsonParam(std::string& param,std::string& param1, std::string& param2)
{
	size_t pos = param.find("|");
	if(pos !=std::string::npos)
	{
		param1 = param.substr(0,pos);
		param.erase(0,pos+1);
		if(!param.empty())
			param2 = param;
	}
}
}}