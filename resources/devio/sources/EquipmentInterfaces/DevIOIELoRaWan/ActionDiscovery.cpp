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
#include "Equipment.h"
#include "CONNIT.h"
#include "ENLESS.h"

namespace DevIO { namespace LoRaWANIE {

	/*
	("model", true)
	("cluster", false, false, "CLUSTER_DEVIO")
	("name",  true)
	("profile", false, false, "Static")
	("class", true)
	("adr", false, false, true)
	("region", true)
	("macVersion", true)
	("regionParameters", false)
	("devEui", true)
	("appEui", true)
	("appKey", true)
	*/

ActionDiscovery::ActionDiscovery(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest)
	: Action( equipment )
	, m_discoveryRequest( discoveryRequest )
{
}

std::string ActionDiscovery::traceName() const
{
	return "discovering equipment";
}

void ActionDiscovery::clean()
{
	Action::clean();
	m_discoveredEquipment.setState( m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION );
	m_discoveryRequest.data()->sHeader.sStatus.usEquipment = m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION;
	m_discoveredEquipment.apply( m_discoveryRequest.data() );
}

Action::Result ActionDiscovery::start()
{
	if ( !checkEquipmentConnected() )
	{
		m_discoveredEquipment.setState(DEVIO_EQUIPMENT_DISCONNECTION);
		m_discoveredEquipment.apply(m_discoveryRequest.data());
	}

	if (Interface::global().type() == "WMC")
		return DiscoveryLoRaWan(Interface::ParamDiscoWMC);

	return DiscoveryLoRaWan(Interface::ParamDiscoLW);
}

bool ActionDiscovery::isFr()
{
	static bool read = false;
	static bool value = false;
	if (!read) {
		value = Interface::global().parameters[Interface::ParamEqFr].in((PSZ)m_discoveryRequest.data()->aucEquipmentParameters).isSet();
		read = true;
	}
	return value;
}

bool ActionDiscovery::oneDevicedownlink()
{
	return (Interface::global().downlink() && m_equipment.oneDevice());
}

Action::Result ActionDiscovery::DiscoveryLoRaWan(Interface::Parameters discoType)
{
	USHORT usErreur = DEVIO_BAD_OBJECT;
	if (!m_equipment.forceOneDevice())
		usErreur = getDevicesOfFile(discoType);
	if ((usErreur == DEVIO_BAD_OBJECT || usErreur == DEVIO_ERROR_OPEN) && m_equipment.oneDevice())
	{
		s_DEVICE_INFO deviceData;
		deviceData.model = m_equipment.getEquipmentType();
		deviceData.FullAddress = m_equipment.id.equipmentAddress;
		deviceData.parameters  =  m_equipment.getParameters();
		IoT::DecodeTools::GetDeviceID(m_equipment.id.equipmentAddress, deviceData.devEUI, deviceData.GatewayOrDevEUI);

		usErreur = addOrUpdateParameters(&deviceData, m_equipment.id.equipmentAddress);
		if(usErreur != DEVIO_OK)
		{
			AckRequestWithError(usErreur);
			return Failed;
		}

		usErreur = insertData(deviceData);
		if(!usErreur)
		{
			m_deviceInfos.insert( std::make_pair(deviceData.GatewayOrDevEUI, deviceData) );
			flushIODevice(deviceData, DEVIO_OK);
			AckRequestWithError(DEVIO_OK);
			return Completed;
		}

		AckRequestWithError(usErreur);
		return Failed;
	}
	else if (usErreur != DEVIO_OK && usErreur != DEVIO_BAD_OBJECT)
	{
		return Failed;
	}

	if(m_deviceInfos.empty())
	{
		AckRequestWithError( DEVIO_NO_OK);
		return Failed;
	}

	insertMQTTRCNXData();
	if (Interface::global().type() == "WMC")
		return wmcGetClusterId();

	for(auto it = m_deviceInfos.begin(); it!= m_deviceInfos.end(); ++it)
	{
		flushIODevice(it->second, DEVIO_OK);
	}

	AckRequestWithError(DEVIO_OK);
	return Completed;
}

void ActionDiscovery::AckRequestWithError(USHORT usError)
{
	m_discoveredEquipment.setState( usError );
	m_discoveryRequest.data()->sHeader.sStatus.usEquipment = usError;
	m_discoveredEquipment.apply( m_discoveryRequest.data() );
}

void ActionDiscovery::AckRequestWithFailed()
{
	m_discoveredEquipment.setState( DEVIO_SYSTEM_ERROR );
	m_discoveryRequest.data()->sHeader.sStatus.usEquipment = DEVIO_SYSTEM_ERROR;
	m_discoveredEquipment.apply( m_discoveryRequest.data() );
}

void ActionDiscovery::AckRequestWithHttpError(long httpError)
{
	USHORT usError= httpStatusToDevioStatus(httpError);
	m_discoveredEquipment.setState( usError );
	m_discoveryRequest.data()->sHeader.sStatus.usEquipment = usError;
	m_discoveredEquipment.apply( m_discoveryRequest.data() );
}

USHORT ActionDiscovery::addOrUpdateParameters(s_DEVICE_INFO* deviceData, const std::string& equipmentAddress)
{
	if( !Interface::global().dataBase()->AddOrUpdateParameters(deviceData->GatewayOrDevEUI, deviceData->parameters, equipmentAddress))
		return DEVIO_BAD_CONFIG;

	return DEVIO_OK;
}

USHORT ActionDiscovery::DeleteParameters(std::string devEUI)
{
	if (!Interface::global().dataBase()->deletedeviceID(devEUI))
		return DEVIO_BAD_CONFIG;

	return DEVIO_OK;
}

void ActionDiscovery::insertMQTTRCNXData()
{
	DevIO::kit::DiscoveredData MQTTRecnx;
	MQTTRecnx.setAddress("MQTTRCNX");
	MQTTRecnx.setInfoFlags(DEVIO_NO_FLAG);
	MQTTRecnx.setType( DEVIO_DATA_BOOL );
	MQTTRecnx.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	MQTTRecnx.sHeaderIO.ulPeriodicity = 0;
	MQTTRecnx[ DEVIO_ID_PARAMETER_DESCRIPTION ] = "MQTTRCNX";
	m_discoveredEquipment.add(MQTTRecnx);
}

#define MAX_SIZE_LINE_FILE_IMPORT 2048
USHORT ActionDiscovery::getDevicesOfFile(Interface::Parameters discoType)
{
	typedef std::map<std::string, int> RefIndex;
	typedef std::map<int, std::string> OtherLines;
	RefIndex refIndex;
	OtherLines otherline;
	refIndex.clear();
	otherline.clear();
	std::string m_strfile;
	USHORT usErreur=DEVIO_OK;
	FILE *hFileImport;
	PSZ  pszLine;
	CHAR achBuffer[MAX_SIZE_LINE_FILE_IMPORT+1];
	if( !(Interface::global().parameters[ discoType ].in((PSZ)m_discoveryRequest.data()->achDiscoveryArguments).getValue(m_strfile) ) )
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
			refIndex.insert( std::make_pair( param, index ) );
		if(pos != std::string::npos)
			line.erase(0,pos+1);
		else
			line.erase(0,pos);
		index++;
	}while(!line.empty());

	int idevEUI, iname, imodel, ideviceStatus, iactivationType, iappEUI, iappKey, iprofile;
	int icoeffA, icoeffB, iSlaves, iGroup, iCnxOptions, iProperties, idownLink, iclass, icluster, iparameters;
	idevEUI = imodel = iname = ideviceStatus = iactivationType = iappEUI = iappEUI = iprofile = -1;
	icoeffA = icoeffB = iSlaves = iGroup = iCnxOptions = iProperties = idownLink = iclass = icluster = iparameters = -1;

	RefIndex::iterator ii = refIndex.find(std::string("devEUI"));
	if(ii != refIndex.end())
		idevEUI = ii->second;

	ii = refIndex.find(std::string("name"));
	if(ii != refIndex.end())
		iname = ii->second;

	ii = refIndex.find(std::string("model"));
	if(ii != refIndex.end())
		imodel = ii->second;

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

	ii = refIndex.find(std::string("class"));
	if(ii != refIndex.end())
		iclass = ii->second;

	ii = refIndex.find(std::string("cluster"));
	if(ii != refIndex.end())
		icluster = ii->second;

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

	ii = refIndex.find(std::string("parameters"));
	if(ii != refIndex.end())
		iparameters = ii->second;

	if(Interface::global().type() == "WMC" && (idevEUI<0 || imodel<0 || iappEUI<0 || iappKey<0 || iclass<0 ))
	{
		if(hFileImport)
			fclose(hFileImport);
		return DEVIO_BAD_CONFIG;
	}

	if(Interface::global().type() != "WMC" && (idevEUI<0 || imodel<0))
	{
		if(hFileImport)
			fclose(hFileImport);
		return DEVIO_BAD_CONFIG;
	}

	//on lit les autres lignes
	do {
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
					otherline.insert( std::make_pair( index, param ) );
				if(pos != std::string::npos)
					line.erase(0,pos+1);
				else
					line.erase(0,pos);
				index++;
			} while(!line.empty());

			if (otherline.size())
			{
				s_DEVICE_INFO deviceData;
				OtherLines::iterator io = otherline.find(idevEUI);
				if(io != otherline.end())
				{
					deviceData.FullAddress = io->second;
					IoT::DecodeTools::GetDeviceID(io->second,deviceData.devEUI,deviceData.GatewayOrDevEUI);
				}
				else
					usErreur = DEVIO_BAD_CONFIG;

				io = otherline.find(imodel);
				if(io != otherline.end())
					deviceData.model = io->second;
				else
					usErreur = DEVIO_BAD_CONFIG;

				io = otherline.find(iname);
				if(io != otherline.end())
					deviceData.name = io->second;
				else
					deviceData.name = deviceData.devEUI + "_" + deviceData.model;

				io = otherline.find(iactivationType);
				if(io != otherline.end())
					deviceData.activationType = io->second;
				else
					deviceData.activationType = "OTAA";

				io = otherline.find(iappEUI);
				if(io != otherline.end())
					deviceData.appEUI = io->second;
				else
					usErreur = DEVIO_BAD_CONFIG;

				io = otherline.find(iappKey);
				if(io != otherline.end())
					deviceData.appKey = io->second;
				else
					usErreur = DEVIO_BAD_CONFIG;

				io = otherline.find(iprofile);
				if(io != otherline.end())
					deviceData.profile = io->second;
				else
					deviceData.profile = "STATIC";

				io = otherline.find(icluster);
				if(io != otherline.end())
					deviceData.cluster = io->second;
				else
					deviceData.cluster = "CLUSTER_DEVIO";

				io = otherline.find(iclass);
				if(io != otherline.end())
					deviceData.deviceClass = io->second;
				else
					usErreur = DEVIO_BAD_CONFIG;

				io = otherline.find(icoeffA);
				if(io != otherline.end())
					deviceData.coeffA = io->second;
				else
					deviceData.coeffA = "";

				io = otherline.find(icoeffB);
				if(io != otherline.end())
					deviceData.coeffB = io->second;
				else
					deviceData.coeffB = "";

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
										deviceData.Slaves.insert((byte) by);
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
					deviceData.group = io->second;
				else
					deviceData.group = "";

				io = otherline.find(iCnxOptions);
				if(io != otherline.end())
					deviceData.cnxOptions = io->second;
				else
					deviceData.cnxOptions = "";

				io = otherline.find(iProperties);
				if(io != otherline.end())
					deviceData.properties = io->second;
				else
					deviceData.properties = "";

				io = otherline.find(idownLink);
				if(io != otherline.end())
					deviceData.s_downLink = io->second;
				else
					deviceData.s_downLink = "0";

				io = otherline.find(iparameters);
				if(io != otherline.end())
					deviceData.parameters = io->second;
				else
					deviceData.parameters = "";

				usErreur = addOrUpdateParameters(&deviceData, m_equipment.id.equipmentAddress);
				if(!usErreur)
				{
					usErreur = insertData(deviceData);
					if(!usErreur)
					{
						DeviceInfoMap::iterator id = m_deviceInfos.find(deviceData.GatewayOrDevEUI);
						if(id == m_deviceInfos.end())
							m_deviceInfos.insert( std::make_pair(deviceData.GatewayOrDevEUI, deviceData) );
						else
							usErreur = DEVIO_ALREADY;
					}

				}
			}
		}

	}while(pszLine && !usErreur );

	if(hFileImport)
		fclose(hFileImport);
	return(usErreur);
}

USHORT ActionDiscovery::insertData(s_DEVICE_INFO& deviceData)
{
	USHORT usErreur = DEVIO_OK;
	//Create decoder
	std::unique_ptr<DevIO::IoT::IDecoder> pDecoder( Interface::global().decoderFactory.createDecoder(&Interface::global(), deviceData.model, 0, Interface::global().serverName()) );
	if( pDecoder.get() == nullptr )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Decoder <%s> Not Found !!") % m_equipment.id % deviceData.model;
		usErreur = DEVIO_NOT_SUPPORTED;
		return usErreur;
	}

	bool bFr = isFr();

	//create downlink block
	bool isDownlink = false, blocDownLink =false;
	if(m_equipment.oneDevice())
		blocDownLink = oneDevicedownlink();
	else if(!deviceData.s_downLink.empty())
		blocDownLink = boost::lexical_cast<bool>(deviceData.s_downLink);

	idownLinkInfo it = m_downLinkInfo.find(deviceData.GatewayOrDevEUI);
	if(it == m_downLinkInfo.end())
		m_downLinkInfo.insert(downLinkInfo_Pair(deviceData.GatewayOrDevEUI,blocDownLink));

	if (blocDownLink)
		insertBlocDownlinkData(deviceData, bFr);

	std::string blocAdd	 = deviceData.FullAddress;
	std::string blocName = deviceData.devEUI;
	deviceData.bloc.setAddress(blocAdd);
	deviceData.bloc.sHeaderIO.ulPeriodicity = 0;
	deviceData.bloc.sHeaderIO.usIOType = DEVIO_INPUT;
	deviceData.bloc[DEVIO_ID_PARAMETER_DESCRIPTION] = blocName;
	std::string HistoAd		= deviceData.FullAddress + ADD_RESS_SEPARATOR + "H";
	std::string HistoName	= deviceData.devEUI + ADD_RESS_SEPARATOR + "H";
	deviceData.histo.setAddress(HistoAd);
	deviceData.histo.setName(HistoName);
	std::string param = "-ETYPE "+  deviceData.model + " " + DEVIO_PARAMETER_ALARMS;
	deviceData.histo.setParameters( param );

	//ADD SNR & RSSI & SL & FCNT.
	IoT::DecodeTools::insertBlocData("LoRaWan", deviceData.bloc, deviceData.histo, ADD_SNR, DEVIO_DATA_DOUBLE, bFr ? "RapportSignalBruit" : "SignalToNoiseRatio", "", deviceData.model, deviceData.FullAddress, "", "", m_equipment.oneDevice());
	IoT::DecodeTools::insertBlocData("LoRaWan", deviceData.bloc, deviceData.histo, ADD_RSSI, DEVIO_DATA_DOUBLE, bFr ? "IndicateurForceSignal" : "SignalStrengthIndicator", "", deviceData.model, deviceData.FullAddress, "", "", m_equipment.oneDevice());
	IoT::DecodeTools::insertBlocData("LoRaWan", deviceData.bloc, deviceData.histo, ADD_FCNT, DEVIO_DATA_UINT, bFr ? "CompteurTrames" : "FrameCounter", "", deviceData.model, deviceData.FullAddress, "", "", m_equipment.oneDevice());

	//coeffA & coeffB
	std::string coeff = "";
	if (!deviceData.coeffA.empty())
		coeff += "-coeffA " + deviceData.coeffA + (deviceData.coeffB.empty() ? "" : " ");
	if (!deviceData.coeffB.empty())
		coeff += "-coeffB " + deviceData.coeffB;

	pDecoder->DataDiscovery(deviceData.bloc, deviceData.histo, deviceData.downLink, bFr, isDownlink, deviceData.model, true, deviceData.FullAddress, m_equipment.oneDevice(), coeff, deviceData.Slaves);

	return usErreur;
}

void ActionDiscovery::insertBlocDownlinkData(s_DEVICE_INFO& deviceData, bool bFr)
{
	std::string prefix;
	if (!m_equipment.oneDevice())
		prefix = deviceData.devEUI + ADD_RESS_SEPARATOR;
	std::string addressPrefix = deviceData.FullAddress + ADD_RESS_SEPARATOR;

	DevIO::kit::DiscoveredBloc& downlink = deviceData.downLink;
	std::string downLinkAdd = addressPrefix + ADD_DOWNLINK;
	std::string downLinkName= deviceData.devEUI + ADD_RESS_SEPARATOR + ADD_DOWNLINK;
	downlink.setAddress(downLinkAdd);
	downlink.setInfoFlags(DEVIO_NO_FLAG);
	downlink.sHeaderIO.ulPeriodicity = 1000;
	downlink.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	sprintf((PSZ) downlink.sHeaderIO.aucParameters ,"-SINGLEWRITE -M %s", deviceData.model.c_str());	
	downlink[DEVIO_ID_PARAMETER_DESCRIPTION] = downLinkName;

	DevIO::kit::DiscoveredData infoCode;
	std::string infoCodeAdd = addressPrefix + ADD_DOWNLINK_INFOCODE;
	std::string infoCodeName = prefix + (bFr ? "StatutTransmission" : "DownlinkStatus");
	infoCode.setAddress(infoCodeAdd);
	infoCode.setInfoFlags(DEVIO_NO_FLAG);
	infoCode.setType( DEVIO_DATA_USHORT );
	infoCode.sHeaderIO.usIOType = DEVIO_INPUT;
	infoCode.sHeaderIO.ulPeriodicity = 0;
	infoCode[ DEVIO_ID_PARAMETER_DESCRIPTION ] = infoCodeName;
	downlink.add(infoCode);

	bool isBlocDownlink = false;
	Interface::global().decoderFactory.insertBlocDownlinkData(downlink, deviceData.model, prefix, addressPrefix, bFr, isBlocDownlink);
}

Action::Result ActionDiscovery::wmcGetClusterId()
{
	if (m_deviceInfos.empty())
	{
		AckRequestWithError(DEVIO_OK);
		return Completed;
	}

	auto it = m_deviceInfos.begin();
	s_DEVICE_INFO deviceInfo = it->second;
	m_deviceInfos.erase(it);

	json_spirit::mObject search;
	search["operation"] = "eq";
	json_spirit::mArray values;
	values.push_back(deviceInfo.cluster);
	search["values"] = values;
	search["operand"] = "name";
	std::string searchStr = json_spirit::write_string(static_cast<const json_spirit::mValue&>(search));
	std::string query = "search=";
	char* escaped = curl_easy_escape(0, searchStr.c_str(), searchStr.length());
	query += escaped;
	curl_free(escaped);

	return startSubAction( new ActionHttpGet(m_equipment, "/gms/application/clusters?fields=id,name&" + query, deviceInfo), this, &ActionDiscovery::subActionGetClusterCompleted);	
}

Action::Result ActionDiscovery::subActionGetClusterCompleted(Result subActionResult, ActionHttp & subAction)
{
	if (subAction.httpStatus() == 200)
	{
		json_spirit::mValue& response = subAction.responseValue();
		json_spirit::mObject::iterator ii = response.get_obj().find("list");
		if (ii != response.get_obj().end())
		{
			json_spirit::mArray& list = ii->second.get_array();
			if (list.size() == 1)
			{
				json_spirit::mObject& cluster = list[0].get_obj();
				int clusterId = cluster["id"].get_int();

				s_DEVICE_INFO deviceInfo = subAction.deviceInfo();
				deviceInfo.clusterId = clusterId;
				return wmcGetEndDevice(deviceInfo);
			}
		}
	}

	return Failed;
}

Action::Result ActionDiscovery::wmcGetEndDevice(s_DEVICE_INFO deviceInfo)
{
	return startSubAction( new ActionHttpGet(m_equipment, "/gms/application/endDevices/" + deviceInfo.devEUI /* + "&fields=devEUI,name" */, deviceInfo), this, &ActionDiscovery::subActionGetEndDeviceCompleted);	
}

Action::Result ActionDiscovery::subActionGetEndDeviceCompleted(Result subActionResult, ActionHttp & subAction)
{
	if (subAction.httpStatus() == 404)
	{
		return wmcCreateDevice(subAction.deviceInfo());
	}

	if (subAction.httpStatus() == 200)
	{
		json_spirit::mObject resp = subAction.responseValue().get_obj();
		json_spirit::mObject::iterator ii = resp.find("cluster");
		if (ii == resp.end())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): invalid GET response. No cluster") % m_equipment.id;
			AckRequestWithError(DEVIO_NO_OK);
			return Failed;
		}

		json_spirit::mObject& cluster = ii->second.get_obj();
		ii = cluster.find("id");
		if (ii == cluster.end())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): invalid GET response. No cluster id") % m_equipment.id;
			AckRequestWithError(DEVIO_NO_OK);
			return Failed;
		}

		if (ii->second.get_int() != subAction.deviceInfo().clusterId)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): device already used with another cluster <%s>") % m_equipment.id % cluster["name"].get_str();
			AckRequestWithError(DEVIO_ACCES_DENIED);
			return Failed;
		}
	}

	flushIODevice(subAction.deviceInfo(), DEVIO_OK);
	return wmcGetClusterId();
}

Action::Result ActionDiscovery::wmcCreateDevice(s_DEVICE_INFO deviceInfo)
{
	json_spirit::mObject createDevice;
	json_spirit::mObject cluster;

	cluster["id"] = deviceInfo.clusterId;
	createDevice["devEui"] = deviceInfo.devEUI;
	createDevice["appEui"] = deviceInfo.appEUI;
	createDevice["appKey"] = deviceInfo.appKey;
	createDevice["name"] = deviceInfo.name;
	createDevice["cluster"] = cluster;
	createDevice["profile"] = deviceInfo.profile;
	createDevice["classType"] = deviceInfo.deviceClass;
	createDevice["rfRegion"] = "EU868";
	createDevice["macVersion"] = "1.0.1";
	createDevice["geolocation"] = "INHERITED";
	createDevice["activation"] = "OTAA";
	createDevice["adrEnabled"] = true;
	createDevice["cfList"] = json_spirit::mArray();
	createDevice["regParamsRevision"] = "";

	return startSubAction( new ActionHttpPut(m_equipment, "/gms/application/endDevices/" + deviceInfo.devEUI, createDevice, deviceInfo), this, &ActionDiscovery::subActionCreateDeviceCompleted);	
}

Action::Result ActionDiscovery::subActionCreateDeviceCompleted(Result subActionResult, ActionHttp & subAction)
{
	if (subAction.httpStatus() == 201)
	{
		flushIODevice(subAction.deviceInfo(), DEVIO_OK);
		return wmcGetClusterId();
	}

	AckRequestWithError(DEVIO_NO_OK);
	return Failed;
}

void ActionDiscovery::flushIODevice(s_DEVICE_INFO deviceInfo, USHORT usError)
{
	deviceInfo.bloc.setState(usError);
	deviceInfo.histo.setState(usError);
	m_discoveredEquipment.add(deviceInfo.bloc);
	m_discoveredEquipment.add(deviceInfo.histo);

	idownLinkInfo it = m_downLinkInfo.find(deviceInfo.GatewayOrDevEUI);
	if(it != m_downLinkInfo.end() && it->second)
	{
		deviceInfo.downLink.setState(usError);
		m_discoveredEquipment.add(deviceInfo.downLink);
	}
}

USHORT ActionDiscovery::DiscoveryLoRaWan()
{
	USHORT usErreur = DEVIO_OK;

	//Create decoder
	std::unique_ptr<DevIO::IoT::IDecoder> pDecoder( Interface::global().decoderFactory.createDecoder(&Interface::global(), m_equipment.getEquipmentType(), 0, Interface::global().serverName()) );
	if( pDecoder.get() == nullptr )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Decoder Not Found !!") % m_equipment.id;
		usErreur = DEVIO_NOT_SUPPORTED;
		return usErreur;
	}

	bool bFr = isFr();
	bool isBlocDownlink = false;
	DevIO::kit::DiscoveredHistorical discoHistoMesure;
	discoHistoMesure.setAddress(ADD_HISTO_OBJ);
	discoHistoMesure.setName(ADD_HISTO_OBJ);
	discoHistoMesure.setParameters( DEVIO_PARAMETER_ALARMS );

	std::string block = ADD_BLOC;
	DevIO::kit::DiscoveredBloc bloc;
	bloc.setAddress(block);
	bloc.setParameters("");
	bloc.sHeaderIO.ulPeriodicity = 0;
	bloc.sHeaderIO.usIOType = DEVIO_INPUT;

	IoT::DecodeTools::insertBlocData("LoRaWan", bloc, discoHistoMesure, ADD_RSSI, DEVIO_DATA_DOUBLE, bFr ? "IndicateurForceSignal":"SignalStrengthIndicator", "", m_equipment.getEquipmentType(), "", "", "", false);
	IoT::DecodeTools::insertBlocData("LoRaWan", bloc, discoHistoMesure, ADD_SNR, DEVIO_DATA_DOUBLE, bFr ? "RapportSignalBruit":"SignalNoiseRatio", "", m_equipment.getEquipmentType(), "", "", "", false);
	IoT::DecodeTools::insertBlocData("LoRaWan", bloc, discoHistoMesure, ADD_FCNT, DEVIO_DATA_UINT, "FCnt", "", m_equipment.getEquipmentType(), "", "", "", false);

	DevIO::kit::DiscoveredBloc downlink;
	std::string downLinkAdd = ADD_DOWNLINK;
	std::string downLinkName= ADD_DOWNLINK;
	downlink.setAddress(downLinkAdd);
	downlink.setInfoFlags(DEVIO_NO_FLAG);
	downlink.sHeaderIO.ulPeriodicity = 1000;
	downlink.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	sprintf((PSZ) downlink.sHeaderIO.aucParameters ,"-SINGLEWRITE -M %s", m_equipment.getEquipmentType().c_str());	
	downlink[DEVIO_ID_PARAMETER_DESCRIPTION] = downLinkName;
	Interface::global().decoderFactory.insertBlocDownlinkData(downlink, m_equipment.getEquipmentType(), "", "", bFr, isBlocDownlink);

	pDecoder->DataDiscovery(bloc,
							discoHistoMesure,
							downlink,
							bFr,
							isBlocDownlink,
							m_equipment.getEquipmentType(),
							false);

	m_discoveredEquipment[DEVIO_ID_PARAMETER_DESCRIPTION] = (PCHAR)m_discoveryRequest->aucEquipmentDescription;
	m_discoveredEquipment.add(bloc);
	if(isBlocDownlink)
		m_discoveredEquipment.add(downlink);
	m_discoveredEquipment.add(discoHistoMesure);
	m_discoveredEquipment.setState(DEVIO_OK);
	m_discoveredEquipment.apply(m_discoveryRequest.data());
	return usErreur;
}
}}