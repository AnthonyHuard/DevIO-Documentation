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
#include "ActionDiscovery.h"
#include "Interface.h"
#include "Equipment.h"
#include "ATIM.h"
#include "ENLESS.h"
#include "SECBOX.h"
#include "Connit.h"
#include "ADEUNIS.h"

namespace DevIO { namespace SigFoxIE {

// class ActionDiscovery

ActionDiscovery::ActionDiscovery(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest)
	: Action( equipment )
	, m_discoveryRequest( discoveryRequest )
{
	m_deviceTypeInfo.clear();
	m_deviceTypeId = "";
	m_garbageId = "";
	m_group = "";
	m_contractId = "";
	m_callbackType = "";
	m_devicesForGarbage.clear();
	m_devicesToFind.clear();
	m_devicesToDeplace.clear();
	m_devicesToCreate.clear();
	m_devicesforCallback.clear();
	m_enableCallBack = false;
}

Equipment & ActionDiscovery::equipment() const
{
	return m_equipment;
}

std::string ActionDiscovery::traceName() const
{
	return "discovering equipment";
}

void ActionDiscovery::clean()
{
	Action::clean();
	discoveredEquipment.setState( m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION );
	m_discoveryRequest.data()->sHeader.sStatus.usEquipment = m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION;
	discoveredEquipment.apply( m_discoveryRequest.data() );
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
	if( !(Interface::global().parameters[ Interface::ParamEqSigfox ].in((PSZ)m_discoveryRequest.data()->achDiscoveryArguments).getValue(m_strfile) ) )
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

	int ideviceID,iPAC,iModel,icoeffA,icoeffB,igroup,icontractId,icallbackType,icallbackEnabled,iSlaves;
	ideviceID=iPAC=iModel=icoeffA=icoeffB=igroup=icontractId=icallbackType=icallbackEnabled=iSlaves = -1;
	irefIndex ii = refIndex.find(std::string("deviceID"));
	if(ii != refIndex.end())
		ideviceID = ii->second;
	ii = refIndex.find(std::string("PAC"));
	if(ii != refIndex.end())
		iPAC = ii->second;
	ii = refIndex.find(std::string("Model"));
	if(ii != refIndex.end())
		iModel = ii->second;
	ii = refIndex.find(std::string("coeffA"));
	if(ii != refIndex.end())
		icoeffA = ii->second;
	ii = refIndex.find(std::string("coeffB"));
	if(ii != refIndex.end())
		icoeffB = ii->second;
	ii = refIndex.find(std::string("contractId"));
	if(ii != refIndex.end())
		icontractId = ii->second;
	ii = refIndex.find(std::string("group"));
	if(ii != refIndex.end())
		igroup = ii->second;
	ii = refIndex.find(std::string("slaves"));
	if(ii != refIndex.end())
		iSlaves = ii->second;
	ii = refIndex.find(std::string("callbackType"));
	if(ii != refIndex.end())
		icallbackType = ii->second;
	ii = refIndex.find(std::string("callbackEnabled"));
	if(ii != refIndex.end())
		icallbackEnabled = ii->second;
	
	if(ideviceID<0 || iPAC<0 || iModel<0 || icoeffA<0 || icoeffB<0 || igroup<0 || icontractId<0)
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
				s_DEVICE_INFO deviceData;
				iotherline io = otherline.find(ideviceID);
				if(io != otherline.end())
				{
					deviceData.FullAddress = io->second;
					IoT::DecodeTools::GetDeviceID(io->second,deviceData.deviceID,deviceData.GatewayOrDeviceId);
				}
				else
					usErreur = DEVIO_BAD_CONFIG;
				io = otherline.find(iPAC);
				if(io != otherline.end())
					deviceData.PAC = io->second;			
				else
					usErreur = DEVIO_BAD_CONFIG;
				io = otherline.find(iModel);
				if(io != otherline.end())
					deviceData.Model = io->second;			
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
				io = otherline.find(igroup);
				if(io != otherline.end())
					m_group = io->second;			
				else
					usErreur = DEVIO_BAD_CONFIG;
				io = otherline.find(icontractId);
				if(io != otherline.end())
					m_contractId = io->second;			
				else
					usErreur = DEVIO_BAD_CONFIG;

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
				if(icallbackType>=0)
				{
					io = otherline.find(icallbackType);
					if(io != otherline.end())
						m_callbackType = io->second;			
					else
						usErreur = DEVIO_BAD_CONFIG;
				}
				if(icallbackEnabled >= 0)
				{
					io = otherline.find(icallbackEnabled);
					if(io != otherline.end())
					{
						if(io->second == "true")
							m_enableCallBack = true;
					}
					else
						usErreur = DEVIO_BAD_CONFIG;
				}

				usErreur = insertData(&deviceData);
				if(!usErreur)
				{
					ideviceTypeInfo id = m_deviceTypeInfo.find(deviceData.GatewayOrDeviceId);
					if(id == m_deviceTypeInfo.end())
					{
						m_deviceTypeInfo.insert( deviceTypeInfo_Pair(deviceData.GatewayOrDeviceId,deviceData) );
						m_devicesToFind.push_back(deviceData.GatewayOrDeviceId);
						m_devicesforCallback.push_back(deviceData.GatewayOrDeviceId);
					}
					else
						usErreur = DEVIO_ALREADY;
				}
			}
		}
						
	}while(pszLine && !usErreur );

	if(hFileImport)
		fclose(hFileImport);
	return(usErreur);
}

void ActionDiscovery::insertblocInfoData(s_DEVICE_INFO* deviceData, bool bFr)
{
	std::string prefix;
	if (!m_equipment.oneDevice())
		prefix = deviceData->deviceID + ADD_RESS_SEPARATOR;
	std::string addressPrefix = deviceData->FullAddress + ADD_RESS_SEPARATOR;

	DevIO::kit::DiscoveredBloc* information;
	information = &deviceData->info;
	std::string informationAdd  = addressPrefix + ADD_INFORMATION;
	std::string informationName = deviceData->deviceID + ADD_RESS_SEPARATOR + ADD_INFORMATION;
	information->setAddress(informationAdd);
	information->setInfoFlags(DEVIO_NO_FLAG);
	information->sHeaderIO.ulPeriodicity = 1000;
	information->sHeaderIO.usIOType = DEVIO_INPUT;
	(*information)[DEVIO_ID_PARAMETER_DESCRIPTION] = informationName;

	DevIO::kit::DiscoveredData lastMessage;
	std::string lastMessageAdd = addressPrefix + ADD_LAST_MESSAGE;
	std::string lastMessageName = prefix + (bFr ? "DernierMessage":"LastMessage");
	lastMessage.setAddress( lastMessageAdd );
	lastMessage.setInfoFlags(DEVIO_NO_FLAG);
	lastMessage.setType( DEVIO_DATA_ULONG );
	lastMessage.sHeaderIO.usIOType = DEVIO_INPUT;
	lastMessage.sHeaderIO.ulPeriodicity = 0;
	lastMessage[ DEVIO_ID_PARAMETER_DESCRIPTION ] = lastMessageName;
	information->add(lastMessage);

	DevIO::kit::DiscoveredData averageSNR;
	std::string averageSNRAdd = addressPrefix + ADD_AVERAGE_SNR;
	std::string averageSNRName = prefix + (bFr ? "MoyenneSNR":"AverageSNR");
	averageSNR.setAddress( averageSNRAdd );
	averageSNR.setInfoFlags(DEVIO_NO_FLAG);
	averageSNR.setType( DEVIO_DATA_DOUBLE );
	averageSNR.sHeaderIO.usIOType = DEVIO_INPUT;
	averageSNR.sHeaderIO.ulPeriodicity = 0;
	averageSNR[ DEVIO_ID_PARAMETER_DESCRIPTION ] = averageSNRName;
	information->add(averageSNR);

	DevIO::kit::DiscoveredData averageRssi;
	std::string averageRssiAdd = addressPrefix + ADD_AVERAGE_RSII;
	std::string averageRssiName = prefix + (bFr ? "MoyenneRssi":"AverageRssi");
	averageRssi.setAddress( averageRssiAdd );
	averageRssi.setInfoFlags(DEVIO_NO_FLAG);
	averageRssi.setType( DEVIO_DATA_DOUBLE );
	averageRssi.sHeaderIO.usIOType = DEVIO_INPUT;
	averageRssi.sHeaderIO.ulPeriodicity = 0;
	averageRssi[ DEVIO_ID_PARAMETER_DESCRIPTION ] = averageRssiName;
	information->add(averageRssi);

	DevIO::kit::DiscoveredData state;
	std::string stateAdd = addressPrefix + ADD_STATE;
	std::string stateName = prefix + (bFr ? "Etat":"State");
	state.setAddress( stateAdd );
	state.setInfoFlags(DEVIO_NO_FLAG);
	state.setType( DEVIO_DATA_BYTE );
	state.sHeaderIO.usIOType = DEVIO_INPUT;
	state.sHeaderIO.ulPeriodicity = 0;
	state[ DEVIO_ID_PARAMETER_DESCRIPTION ] = stateName;
	information->add(state);

	DevIO::kit::DiscoveredData ActivationTime;
	std::string ActivationTimeAdd = addressPrefix + ADD_ACTIVATION_TIME;
	std::string ActivationTimeName = prefix + (bFr ? "DureeActivation":"ActivationTime");
	ActivationTime.setAddress( ActivationTimeAdd );
	ActivationTime.setInfoFlags(DEVIO_NO_FLAG);
	ActivationTime.setType( DEVIO_DATA_ULONG );
	ActivationTime.sHeaderIO.usIOType = DEVIO_INPUT;
	ActivationTime.sHeaderIO.ulPeriodicity = 0;
	ActivationTime[ DEVIO_ID_PARAMETER_DESCRIPTION ] = ActivationTimeName;
	information->add(ActivationTime);

	DevIO::kit::DiscoveredData tokenType;
	std::string tokenTypeAdd = addressPrefix + ADD_TOKEN_TYPE;
	std::string tokenTypeName = prefix + (bFr ? "TypeJeton":"TokenType");
	tokenType.setAddress( tokenTypeAdd );
	tokenType.setInfoFlags(DEVIO_NO_FLAG);
	tokenType.setType( DEVIO_DATA_BYTE );
	tokenType.sHeaderIO.usIOType = DEVIO_INPUT;
	tokenType.sHeaderIO.ulPeriodicity = 0;
	tokenType[ DEVIO_ID_PARAMETER_DESCRIPTION ] = tokenTypeName;
	information->add(tokenType);

	DevIO::kit::DiscoveredData freeMessages;
	std::string freeMessagesAdd = addressPrefix + ADD_FREE_MESSAGES;
	std::string freeMessagesName = prefix + (bFr ? "MessageLibreRestant":"FreeMessages");
	freeMessages.setAddress( freeMessagesAdd );
	freeMessages.setInfoFlags(DEVIO_NO_FLAG);
	freeMessages.setType( DEVIO_DATA_INT );
	freeMessages.sHeaderIO.usIOType = DEVIO_INPUT;
	freeMessages.sHeaderIO.ulPeriodicity = 0;
	freeMessages[ DEVIO_ID_PARAMETER_DESCRIPTION ] = freeMessagesName;
	information->add(freeMessages);

	DevIO::kit::DiscoveredData tokenEnd;
	std::string tokenEndAdd = addressPrefix + ADD_TOKEN_END;
	std::string tokenEndName = prefix + (bFr ? "FinJeton":"TokenEnd");
	tokenEnd.setAddress( tokenEndAdd );
	tokenEnd.setInfoFlags(DEVIO_NO_FLAG);
	tokenEnd.setType( DEVIO_DATA_ULONG );
	tokenEnd.sHeaderIO.usIOType = DEVIO_INPUT;
	tokenEnd.sHeaderIO.ulPeriodicity = 0;
	tokenEnd[ DEVIO_ID_PARAMETER_DESCRIPTION ] = tokenEndName;
	information->add(tokenEnd);
}

void ActionDiscovery::insertblocDownlinkData(s_DEVICE_INFO* deviceData, bool bFr)
{
	std::string prefix;
	if (!m_equipment.oneDevice())
		prefix = deviceData->deviceID + ADD_RESS_SEPARATOR;
	std::string addressPrefix = deviceData->FullAddress + ADD_RESS_SEPARATOR;

	DevIO::kit::DiscoveredBloc& downlink = deviceData->downLink;
	std::string downLinkAdd = addressPrefix + ADD_DOWNLINK;
	std::string downLinkName= deviceData->deviceID + ADD_RESS_SEPARATOR + ADD_DOWNLINK;
	downlink.setAddress(downLinkAdd);
	downlink.setInfoFlags(DEVIO_NO_FLAG);
	downlink.sHeaderIO.ulPeriodicity = 1000;
	downlink.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	sprintf((PSZ) downlink.sHeaderIO.aucParameters ,"-SINGLEWRITE -M %s",deviceData->Model.c_str());	
	downlink[DEVIO_ID_PARAMETER_DESCRIPTION] = downLinkAdd;

	DevIO::kit::DiscoveredData downLinkAck;
	std::string downLinkAckAdd = addressPrefix + ADD_DOWNLINK_ACK;
	std::string downLinkAckName = prefix + (bFr?"AcquitTransmission":"DownlinkAck");
	downLinkAck.setAddress( downLinkAckAdd );
	downLinkAck.setInfoFlags(DEVIO_NO_FLAG);
	downLinkAck.setType( DEVIO_DATA_BOOL );
	downLinkAck.sHeaderIO.usIOType = DEVIO_INPUT;
	downLinkAck.sHeaderIO.ulPeriodicity = 0;
	downLinkAck[ DEVIO_ID_PARAMETER_DESCRIPTION ] = downLinkAckName;
	downlink.add(downLinkAck);

	DevIO::kit::DiscoveredData downLinkOverusage;
	std::string downLinkOverusageAdd = addressPrefix + ADD_DOWNLINK_OVERUSAGE;
	std::string downLinkOverusageName = prefix + (bFr?"QuotaQuotidien":"DailyQuota");
	downLinkOverusage.setAddress( downLinkOverusageAdd );
	downLinkOverusage.setInfoFlags(DEVIO_NO_FLAG);
	downLinkOverusage.setType( DEVIO_DATA_BOOL );
	downLinkOverusage.sHeaderIO.usIOType = DEVIO_INPUT;
	downLinkOverusage.sHeaderIO.ulPeriodicity = 0;
	downLinkOverusage[ DEVIO_ID_PARAMETER_DESCRIPTION ] = downLinkOverusageName;
	downlink.add(downLinkOverusage);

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
	Interface::global().decoderFactory.insertBlocDownlinkData(downlink, deviceData->Model, prefix, addressPrefix, bFr, isBlocDownlink);
}
bool ActionDiscovery::isFr()
{
	return Interface::global().parameters[Interface::ParamEqFr].in((PSZ)m_discoveryRequest.data()->aucEquipmentParameters).isSet();
}
USHORT ActionDiscovery::insertData(s_DEVICE_INFO* deviceData)
{
	USHORT usErreur = DEVIO_OK;
	//Create decoder
	std::unique_ptr<DevIO::IoT::IDecoder> pDecoder( Interface::global().decoderFactory.createDecoder(&(Interface::global()),deviceData->Model, 0, Interface::global().serverName()) );
	if( pDecoder.get() == nullptr )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Decoder Not Found !!") % m_equipment.id;
		usErreur = DEVIO_NOT_SUPPORTED;
		return usErreur;
	}

	bool bFr = isFr();
	bool isDownlink = false;
	insertblocInfoData(deviceData, bFr);
	if (DownlinkWorks())
		insertblocDownlinkData(deviceData, bFr);
	std::string blocAdd	 = deviceData->FullAddress + ADD_RESS_SEPARATOR + deviceData->Model;
	std::string blocName = deviceData->deviceID + ADD_RESS_SEPARATOR + deviceData->Model;
	deviceData->bloc.setAddress(blocAdd);
	deviceData->bloc.sHeaderIO.ulPeriodicity = 0;
	deviceData->bloc.sHeaderIO.usIOType = DEVIO_INPUT;
	deviceData->bloc[DEVIO_ID_PARAMETER_DESCRIPTION] = blocName;
	std::string HistoAd		= deviceData->FullAddress + ADD_RESS_SEPARATOR + "H";
	std::string HistoName	= deviceData->deviceID + ADD_RESS_SEPARATOR + "H";
	deviceData->histo.setAddress(HistoAd);
	deviceData->histo.setName(HistoName);
	deviceData->histo.setParameters( DEVIO_PARAMETER_ALARMS );

	//ADD SNR & LNK_QUALITY & RSSI.
	IoT::DecodeTools::insertBlocData("sigfox",deviceData->bloc,deviceData->histo,ADD_SNR,DEVIO_DATA_DOUBLE,"NiveauSignalBruit","",deviceData->Model,deviceData->FullAddress, "","",m_equipment.oneDevice());
	IoT::DecodeTools::insertBlocData("sigfox",deviceData->bloc,deviceData->histo,ADD_LNK_QUALITY,DEVIO_DATA_BYTE,bFr ? "QualiteSignal":"LNK_QUALITY","",deviceData->Model,deviceData->FullAddress, "","",m_equipment.oneDevice());
	IoT::DecodeTools::insertBlocData("sigfox",deviceData->bloc,deviceData->histo,ADD_RSSI,DEVIO_DATA_DOUBLE,bFr ? "IndicateurForceSignal":"SignalStrengthIndicator","",deviceData->Model,deviceData->FullAddress, "","",m_equipment.oneDevice());

	//coeffA & coeffB
	std::string coeff = "";
	if (!deviceData->coeffA.empty())
		coeff += "-coeffA " + deviceData->coeffA + (deviceData->coeffB.empty() ? "" : " ");
	if (!deviceData->coeffB.empty())
		coeff += "-coeffB " + deviceData->coeffB;	
	
	pDecoder->DataDiscovery(deviceData->bloc,
							deviceData->histo,
							deviceData->downLink,
							bFr,
							isDownlink,
							deviceData->Model,
							Interface::global().isPayload(),
							deviceData->FullAddress,
							m_equipment.oneDevice(),
							coeff,
							deviceData->Slaves);

	return usErreur;
}

bool ActionDiscovery::CallBackWorks()
{
	if( ((m_callbackType == "UPLINK")||(m_callbackType == "BIDIR") )&&
		(Interface::global().backUrl() != "")	)
		return true;
	return false;
}
bool ActionDiscovery::DownlinkWorks()
{
	return (m_callbackType == "BIDIR" && Interface::global().backUrl() != "") || (Interface::global().bidir() && m_equipment.oneDevice() && m_equipment.bidir());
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
		s_DEVICE_INFO deviceData;

		deviceData.Model = m_equipment.equipmentType();
		deviceData.FullAddress = m_equipment.id.equipmentAddress;
		IoT::DecodeTools::GetDeviceID(m_equipment.id.equipmentAddress,deviceData.deviceID,deviceData.GatewayOrDeviceId);

		usErreur = insertData(&deviceData);
		if(!usErreur)
		{
			m_deviceTypeInfo.insert( deviceTypeInfo_Pair(deviceData.GatewayOrDeviceId,deviceData) );

			flushIODevice(deviceData.GatewayOrDeviceId, DEVIO_OK);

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

	return startSubAction( new ActionHttpGet(m_equipment, "devicetypes"), this, &ActionDiscovery::subActionHttpCheckDeviceType);
}
Action::Result ActionDiscovery::subActionHttpCheckDeviceType(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpCheckDeviceType for Equipment(%s) Failed")
			% m_equipment.id;
		AckRequestWithFailed();
		return Failed;
	}
	if( subAction.httpStatus() != 200 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpCheckDeviceType for Equipment(%s) return %d")
			% m_equipment.id % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	if( subAction.responseValue().type() == json_spirit::obj_type )
	{
		json_spirit::mObject obj = subAction.responseValue().get_obj();
		if(obj.begin() != obj.end())
		{
			json_spirit::mObject::iterator it = obj.begin();
			if(boost::iequals(it->first, "data") )
			{
				json_spirit::mArray deviceTypes = it->second.get_array();
				for(unsigned int i=0;i<deviceTypes.size();i++)
				{
					json_spirit::mObject devicetype = deviceTypes[i].get_obj();
					if(devicetype["name"].get_str()== std::string((PSZ)m_discoveryRequest->aucEquipmentAddress))
					{
						DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpCheckDeviceType for Equipment(%s) find devicetype(name:%s)(description:%s)")
							% m_equipment.id % devicetype["name"].get_str().c_str() % devicetype["description"].get_str().c_str();
						m_deviceTypeId = devicetype["id"].get_str();
						if(m_contractId.empty())
						{
							m_contractId = devicetype["contract"].get_str();
						}
					}
				}
				for(unsigned int i=0;i<deviceTypes.size();i++)
				{
					json_spirit::mObject devicetype = deviceTypes[i].get_obj();
					if(strstr( devicetype["name"].get_str().c_str() , std::string("GARBAGE").c_str()))
					{
						if(devicetype["contract"].get_str() == m_contractId)
						{
							DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpCheckDeviceType for Equipment(%s) find devicetype(name:%s)(description:%s)")
								% m_equipment.id % devicetype["name"].get_str().c_str() % devicetype["description"].get_str().c_str();
							m_garbageId = devicetype["id"].get_str();
						}
					}
				}
			}
		}
	}
	if(m_devicesToFind.size() == 0 && m_deviceTypeId.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpCheckDeviceType for Equipment(%s) devicetype(name:%s) not found, already deleted")
				% m_equipment.id % m_discoveryRequest->aucEquipmentAddress;
		AckRequestWithError(DEVIO_OK);
		return Completed;
	}
	if(m_garbageId.empty() && !Interface::global().noGarbage())
	{
		json_spirit::mObject deviceType;
		deviceType["name"] = "GARBAGE_" + m_contractId ;
		deviceType["description"] =  "DeviceType for remove device";
		deviceType["keepAlive"] = 0;
		deviceType["alertEmail"] = "";
		deviceType["payloadType"] = "None";
		deviceType["group"] = m_group;
		deviceType["downlinkMode"] = 0;
		deviceType["downlinkDataString"] = "deadbeefcafebabe";
		deviceType["contractId"] = m_contractId;
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpCheckDeviceType for Equipment(%s) creating devicetype(name:%s)(description:%s)")
							% m_equipment.id % deviceType["name"].get_str().c_str() % deviceType["description"].get_str().c_str();
		return startSubAction( new ActionHttpPost(m_equipment, "devicetypes/create",deviceType), this, &ActionDiscovery::subActionHttpCreateGarbage);
	}
	if(m_deviceTypeId.empty())
	{
		json_spirit::mObject deviceType;
		deviceType["name"] = std::string((PSZ)m_discoveryRequest->aucEquipmentAddress).c_str();
		deviceType["description"] =  std::string((PSZ)m_discoveryRequest->aucEquipmentAddress).c_str();
        deviceType["keepAlive"] = 1440;
        deviceType["alertEmail"] = "";
        deviceType["payloadType"] = "None";
        deviceType["group"] = m_group;
		if(DownlinkWorks())
			deviceType["downlinkMode"] = 1;
		else
		{
			deviceType["downlinkMode"] = 0;
			deviceType["downlinkDataString"] = "deadbeefcafebabe";
		}
        deviceType["contractId"] = m_contractId;
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpCheckDeviceType for Equipment(%s) creating devicetype(name:%s)(description:%s)")
							% m_equipment.id % deviceType["name"].get_str().c_str() % deviceType["description"].get_str().c_str();
		return startSubAction( new ActionHttpPost(m_equipment, "devicetypes/create",deviceType), this, &ActionDiscovery::subActionHttpCreateDeviceType);
	}
	else 
	{
		json_spirit::mObject deviceType;
		deviceType["id"] = m_deviceTypeId.c_str();
		deviceType["keepAlive"] = 1440;
		if(DownlinkWorks())
			deviceType["downlinkMode"] = 1;
		else
		{
			deviceType["downlinkMode"] = 0;
			deviceType["downlinkDataString"] = "deadbeefcafebabe";
		}
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpCheckDeviceType for Equipment(%s) update deviceType(id:%s)")
							% m_equipment.id % m_deviceTypeId;
		return startSubAction( new ActionHttpPost(m_equipment, "devicetypes/edit",deviceType), this, &ActionDiscovery::subActionHttpUpDateDeviceType);
	}
	std::string listofdevices = "devicetypes/";
	listofdevices += m_deviceTypeId + "/id-pac" ;
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpCheckDeviceType for Equipment(%s) get list of devices for deviceType(id:%s)")
							% m_equipment.id % m_deviceTypeId;
	return startSubAction( new ActionHttpGet(m_equipment, listofdevices), this, &ActionDiscovery::subActionHttpGetDeviceAssociated);
	
}
Action::Result ActionDiscovery::subActionHttpCreateGarbage(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpCreateGarbage for Equipment(%s) Failed")
			% m_equipment.id;
		AckRequestWithFailed();
		return Failed;
	}
	if( subAction.httpStatus() != 200 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpCreateGarbage for Equipment(%s) return %d")
			% m_equipment.id % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	if( subAction.responseValue().type() == json_spirit::obj_type )
	{	
		json_spirit::mObject response = subAction.responseValue().get_obj();
		m_garbageId  = response["id"].get_str();
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpCreateGarbage for Equipment(%s) garbage devicetype(id:%s) created")
							% m_equipment.id % m_garbageId;
		if(m_deviceTypeId.empty())
		{
			json_spirit::mObject deviceType;
			deviceType["name"] = std::string((PSZ)m_discoveryRequest->aucEquipmentAddress).c_str();
			deviceType["description"] =  std::string((PSZ)m_discoveryRequest->aucEquipmentAddress).c_str();
			deviceType["keepAlive"] = 1440;
			deviceType["alertEmail"] = "";
			deviceType["payloadType"] = "None";
			deviceType["group"] = m_group;
			if(DownlinkWorks())
				deviceType["downlinkMode"] = 1;
			else
			{
				deviceType["downlinkMode"] = 0;
				deviceType["downlinkDataString"] = "deadbeefcafebabe";
			}
			deviceType["contractId"] = m_contractId;
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpCreateGarbage for Equipment(%s) creating devicetype(name:%s)(description:%s)")
								% m_equipment.id % deviceType["name"].get_str().c_str() % deviceType["description"].get_str().c_str();
			return startSubAction( new ActionHttpPost(m_equipment, "devicetypes/create",deviceType), this, &ActionDiscovery::subActionHttpCreateDeviceType);
		}
		else
		{
			json_spirit::mObject deviceType;
			deviceType["id"] = m_deviceTypeId.c_str();
			deviceType["keepAlive"] = 1440;
			if(DownlinkWorks())
				deviceType["downlinkMode"] = 1;
			else
			{
				deviceType["downlinkMode"] = 0;
				deviceType["downlinkDataString"] = "deadbeefcafebabe";
			}
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpCreateGarbage for Equipment(%s) update deviceType(id:%s)")
								% m_equipment.id % m_deviceTypeId;
			return startSubAction( new ActionHttpPost(m_equipment, "devicetypes/edit",deviceType), this, &ActionDiscovery::subActionHttpUpDateDeviceType);
		}
		std::string listofdevices = "devicetypes/";
		listofdevices += m_deviceTypeId + "/id-pac" ;
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpCreateGarbage for Equipment(%s) get list of devices for deviceType(id:%s)")
								% m_equipment.id % m_deviceTypeId;
		return startSubAction( new ActionHttpGet(m_equipment, listofdevices), this, &ActionDiscovery::subActionHttpGetDeviceAssociated);

	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpCreateGarbage for Equipment(%s) return not JSON")
			% m_equipment.id;
		AckRequestWithError( DEVIO_MAX_ECHANGES );
		return Failed;
	}
}
Action::Result ActionDiscovery::subActionHttpCreateDeviceType(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpCreateDeviceType for Equipment(%s) Failed")
			% m_equipment.id;
		AckRequestWithFailed();
		return Failed;
	}
	if( subAction.httpStatus() != 200 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpCreateDeviceType for Equipment(%s) return %d")
			% m_equipment.id % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	if( subAction.responseValue().type() == json_spirit::obj_type )
	{	
		json_spirit::mObject response = subAction.responseValue().get_obj();
		m_deviceTypeId  = response["id"].get_str();
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpCreateDeviceType for Equipment(%s) devicetype(id:%s) created")
							% m_equipment.id % m_garbageId;
		std::string listofdevices = "devicetypes/";
		listofdevices += m_deviceTypeId + "/id-pac" ;
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpCreateDeviceType for Equipment(%s) get list of devices for deviceType(id:%s)")
								% m_equipment.id % m_deviceTypeId;
		return startSubAction( new ActionHttpGet(m_equipment, listofdevices), this, &ActionDiscovery::subActionHttpGetDeviceAssociated);
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpCreateDeviceType for Equipment(%s) return not JSON")
			% m_equipment.id;
		AckRequestWithError( DEVIO_MAX_ECHANGES );
		return Failed;
	}
}
Action::Result ActionDiscovery::subActionHttpUpDateDeviceType(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpUpDateDeviceType for Equipment(%s) Failed")
			% m_equipment.id;
		AckRequestWithFailed();
		return Failed;
	}
	if( subAction.httpStatus() != 200 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpUpDateDeviceType for Equipment(%s) return %d")
			% m_equipment.id % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	std::string listofdevices = "devicetypes/";
	listofdevices += m_deviceTypeId + "/id-pac" ;
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpUpDateDeviceType for Equipment(%s) get list of devices for deviceType(id:%s)")
							% m_equipment.id % m_deviceTypeId;
	return startSubAction( new ActionHttpGet(m_equipment, listofdevices), this, &ActionDiscovery::subActionHttpGetDeviceAssociated);
}
Action::Result ActionDiscovery::subActionHttpGetDeviceAssociated(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpGetDeviceAssociated for Equipment(%s) Failed")
			% m_equipment.id;
		AckRequestWithFailed();
		return Failed;
	}
	if( subAction.httpStatus() != 200 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpGetDeviceAssociated for Equipment(%s) return %d")
			% m_equipment.id % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	if( subAction.responseValue().type() == json_spirit::obj_type )
	{
		json_spirit::mObject obj = subAction.responseValue().get_obj();
		if(obj.begin() != obj.end())
		{
			json_spirit::mObject::iterator it = obj.begin();
			if(boost::iequals(it->first, "data") )
			{
				json_spirit::mArray devices = it->second.get_array();
				for(unsigned int i=0;i<devices.size();i++)
				{
					json_spirit::mObject device = devices[i].get_obj();
					ideviceTypeInfo id = m_deviceTypeInfo.find(device["id"].get_str());
					if(id == m_deviceTypeInfo.end())
						m_devicesForGarbage.push_back( device["id"].get_str() );
				}
			}
		}
	}
	if(!Interface::global().noGarbage() && m_devicesForGarbage.size())
	{
		json_spirit::mArray jsonArray;
		while(m_devicesForGarbage.size())
		{
			json_spirit::mObject device;
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpGetDeviceAssociated for Equipment(%s) move device(id:%s) to the Garbage")
				% m_equipment.id % m_devicesForGarbage.front().c_str();
			device["id"] = m_devicesForGarbage.front().c_str();
			device["deviceTypeId"] = m_garbageId.c_str();
			jsonArray.push_back(device);
			m_devicesForGarbage.pop_front();
		}	
		return startSubAction( new ActionHttpPost(m_equipment, "devices/bulk/edit",jsonArray), this, &ActionDiscovery::subActionHttpBulkEditForGarbage);
	}
	if(m_devicesToFind.size())
	{
		m_currentDevice = m_devicesToFind.front();
		m_devicesToFind.pop_front();
		std::string device = "devices/";
		device += m_currentDevice;
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpGetDeviceAssociated for Equipment(%s) get device(id:%s) information")
								% m_equipment.id % m_currentDevice;
		return startSubAction( new ActionHttpGet(m_equipment, device), this, &ActionDiscovery::subActionHttpGetDeviceInformation);
	}
	else if (!Interface::global().noGarbage())
	{
		json_spirit::mObject deviceType;
		deviceType["id"] = m_deviceTypeId;	
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpGetDeviceAssociated for Equipment(%s) delete devicetype(id:%s)")
								% m_equipment.id % deviceType["id"].get_str() ;
		return startSubAction( new ActionHttpPost(m_equipment, "devicetypes/delete",deviceType), this, &ActionDiscovery::subActionHttpDeleteDeviceType);
	}

	return Failed;
}

void ActionDiscovery::insertParameterDevice(std::string currentDevice,json_spirit::mObject obj)
{

}
void ActionDiscovery::flushIODevice(std::string currentDevice,USHORT usError)
{
	ideviceTypeInfo id = m_deviceTypeInfo.find(currentDevice);
	if(id != m_deviceTypeInfo.end())
	{
		s_DEVICE_INFO info = id->second;
		info.bloc.setState(usError);
		info.info.setState(usError);
		info.histo.setState(usError);
		discoveredEquipment.add(info.bloc);
		discoveredEquipment.add(info.info);
		if(DownlinkWorks())
			discoveredEquipment.add(info.downLink);
		discoveredEquipment.add(info.histo);
	}

}

Action::Result ActionDiscovery::subActionHttpGetDeviceInformation(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed )
		m_devicesToCreate.push_back(m_currentDevice);
	else if( subAction.httpStatus() != 200 )
		m_devicesToCreate.push_back(m_currentDevice);
	else if( subAction.responseValue().type() != json_spirit::obj_type )
		m_devicesToCreate.push_back(m_currentDevice);
	else
	{
		json_spirit::mObject obj = subAction.responseValue().get_obj();
	
		if(obj["type"].get_str() == m_deviceTypeId)
		{
			insertParameterDevice(m_currentDevice,obj);
			flushIODevice(m_currentDevice,DEVIO_OK);
		}
		else 
		{
			insertParameterDevice(m_currentDevice,obj);
			m_devicesToDeplace.push_back(m_currentDevice);
		}
	}

	if(m_devicesToFind.size())
	{
		m_currentDevice = m_devicesToFind.front();
		m_devicesToFind.pop_front();
		std::string device = "devices/";
		device += m_currentDevice;
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpGetDeviceInformation for Equipment(%s) get device(id:%s) information")
								% m_equipment.id % m_currentDevice;
		return startSubAction( new ActionHttpGet(m_equipment, device), this, &ActionDiscovery::subActionHttpGetDeviceInformation);
	}
	if(!Interface::global().noGarbage() && m_devicesToDeplace.size())
	{
		m_devicesDeplaced.clear();
		json_spirit::mArray jsonArray;
		int job=1;
		while(m_devicesToDeplace.size())
		{
			json_spirit::mObject device;
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpGetDeviceInformation for Equipment(%s) move device(id:%s) to devicetype(id:%s)")
				% m_equipment.id % m_devicesToDeplace.front().c_str() % m_deviceTypeId.c_str();
			device["id"] = m_devicesToDeplace.front().c_str();
			device["deviceTypeId"] = m_deviceTypeId.c_str();
			jsonArray.push_back(device);
			m_devicesDeplaced.insert(devicesDeplaced_Pair(job,m_devicesToDeplace.front().c_str()));
			m_devicesToDeplace.pop_front();
			job++;
		}	
		return startSubAction( new ActionHttpPost(m_equipment, "devices/bulk/edit",jsonArray), this, &ActionDiscovery::subActionHttpBulkEditForDeviceType);
	}
	if(m_devicesToCreate.size())
	{
		/* https://backend.sigfox.com/api/devicetypes/{devicetype-id}/devices/bulk/create/async instead)
		{
		  "prefix" : "test-device-",
		  "ids" : [
			{ "id" : "C031", "pac": "6A757C859B23471B" },
			{ "id" : "C032", "pac": "374FC61194FC4DA8" },
			...
		  ],
		  "productCertificate" : "P_0004_D356_03"
		}*/
		m_devicesCreated.clear();
		json_spirit::mObject create;
		create["prefix"] = "";
		json_spirit::mArray devices;
		int job=1;
		while(m_devicesToCreate.size())
		{
			
			ideviceTypeInfo id = m_deviceTypeInfo.find(m_devicesToCreate.front());
			if(id != m_deviceTypeInfo.end())
			{
				
				json_spirit::mObject device;
				DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpGetDeviceInformation for Equipment(%s) create device(id:%s,PAC:%s) to devicetype(id:%s)")
					% m_equipment.id % (id->second).GatewayOrDeviceId.c_str() % (id->second).PAC.c_str() %  m_deviceTypeId.c_str();
				device["id"] = (id->second).GatewayOrDeviceId.c_str();
				device["pac"] = (id->second).PAC.c_str();
				devices.push_back(device);
				m_devicesCreated.insert(devicesCreated_Pair((id->second).GatewayOrDeviceId,job));
				job++;
			}
			m_devicesToCreate.pop_front();
		}	
		create["ids"] = devices;
		std::string url = "devicetypes/";
		url += m_deviceTypeId + "/devices/bulk/create/async";
		return startSubAction( new ActionHttpPost(m_equipment, url,create), this, &ActionDiscovery::subActionHttpBulkCreateForDeviceType);
	}
	if(!CallBackWorks())
	{
		AckRequestWithError(DEVIO_OK);
		return Completed;
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpGetDeviceInformation for Equipment(%s) get callbacks list for devicetype(id:%s)")
				% m_equipment.id %  m_deviceTypeId.c_str();
		std::string url = "devicetypes/";
		url += m_deviceTypeId + "/callbacks";
		return startSubAction( new ActionHttpGet(m_equipment, url), this, &ActionDiscovery::subActionHttpcallbacksListForDelete);
	}
}

Action::Result ActionDiscovery::subActionHttpBulkEditForGarbage(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpBulkEditForGarbage for Equipment(%s) Failed")
			% m_equipment.id;
		AckRequestWithFailed();
		return Failed;
	}
	if( subAction.httpStatus() != 200 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpBulkEditForGarbage for Equipment(%s) return %d")
			% m_equipment.id % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	if( subAction.responseValue().type() == json_spirit::obj_type )
	{
		json_spirit::mObject response = subAction.responseValue().get_obj();
		if( response["error"].get_int() == 0 )
		{
			if(m_devicesToFind.size())
			{
				m_currentDevice = m_devicesToFind.front();
				m_devicesToFind.pop_front();
				std::string device = "devices/";
				device += m_currentDevice;
				DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpBulkEditForGarbage for Equipment(%s) get device(id:%s) information")
										% m_equipment.id % m_currentDevice;
				return startSubAction( new ActionHttpGet(m_equipment, device), this, &ActionDiscovery::subActionHttpGetDeviceInformation);
			}
			else
			{
				json_spirit::mObject deviceType;
				deviceType["id"] = m_deviceTypeId;	
				DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpBulkEditForGarbage for Equipment(%s) delete devicetype(id:%s)")
										% m_equipment.id % deviceType["id"].get_str() ;
				return startSubAction( new ActionHttpPost(m_equipment, "devicetypes/delete",deviceType), this, &ActionDiscovery::subActionHttpDeleteDeviceType);
			}
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpBulkEditForGarbage for Equipment(%s) return %d errors")
			% m_equipment.id % response["error"].get_int();
			json_spirit::mArray logs = response["log"].get_array();
			for(int i=0;i < (int) logs.size();i++)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpBulkEditForGarbage for Equipment(%s) Log[%d]:%s")
					% m_equipment.id % i % logs[i].get_str();
			}
			AckRequestWithError( DEVIO_MAX_ECHANGES );
			return Failed;
		}
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpBulkEditForGarbage for Equipment(%s) return not JSON")
			% m_equipment.id;
		AckRequestWithError( DEVIO_MAX_ECHANGES );
		return Failed;
	}
}

Action::Result ActionDiscovery::subActionHttpBulkEditForDeviceType(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpBulkEditForDeviceType for Equipment(%s) Failed")
			% m_equipment.id;
		AckRequestWithFailed();
		return Failed;
	}
	if( subAction.httpStatus() != 200 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpBulkEditForDeviceType for Equipment(%s) return %d")
			% m_equipment.id % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	if( subAction.responseValue().type() == json_spirit::obj_type )
	{
		json_spirit::mObject response = subAction.responseValue().get_obj();
		if( response["error"].get_int() == 0 )
		{
			for(int job=1;job <= response["total"].get_int();job++)
			{
				idevicesDeplaced it = m_devicesDeplaced.find(job);
				if(it != m_devicesDeplaced.end())
					flushIODevice(it->second,DEVIO_OK);
			}
			if(m_devicesToCreate.size())
			{
				m_devicesCreated.clear();
				json_spirit::mObject create;
				create["prefix"] = "";
				json_spirit::mArray devices;
				int job=1;
				while(m_devicesToCreate.size())
				{	
					ideviceTypeInfo id = m_deviceTypeInfo.find(m_devicesToCreate.front());
					if(id != m_deviceTypeInfo.end())
					{
						json_spirit::mObject device;
						DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpBulkEditForDeviceType for Equipment(%s) create device(id:%s,PAC:%s) to devicetype(id:%s)")
							% m_equipment.id % (id->second).GatewayOrDeviceId.c_str() % (id->second).PAC.c_str() %  m_deviceTypeId.c_str();
						device["id"] = (id->second).GatewayOrDeviceId.c_str();
						device["pac"] = (id->second).PAC.c_str();
						devices.push_back(device);
						m_devicesCreated.insert(devicesCreated_Pair((id->second).GatewayOrDeviceId,job));			
						job++;
					}
					m_devicesToCreate.pop_front();
				}	
				create["ids"] = devices;
				std::string url = "devicetypes/";
				url += m_deviceTypeId + "/devices/bulk/create/async";
				return startSubAction( new ActionHttpPost(m_equipment, url,create), this, &ActionDiscovery::subActionHttpBulkCreateForDeviceType);
			}
			if(!CallBackWorks())
			{
				AckRequestWithError( DEVIO_OK );
				return Completed;
			}
			else
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpBulkEditForDeviceType for Equipment(%s) get callbacks list for devicetype(id:%s)")
					% m_equipment.id %  m_deviceTypeId.c_str();
				std::string url = "devicetypes/";
				url += m_deviceTypeId + "/callbacks";
				return startSubAction( new ActionHttpGet(m_equipment, url), this, &ActionDiscovery::subActionHttpcallbacksListForDelete);
			}
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpBulkEditForDeviceType for Equipment(%s) return %d errors")
			% m_equipment.id % response["error"].get_int();
			json_spirit::mArray logs = response["log"].get_array();
			for(int i=0;i < (int) logs.size();i++)
			{
				/*"log" : ["Object 1 - Field lat : A floating point value is expected", "Object 3 - Field deviceTypeId : Invalid device type"] */
				std::string msg= logs[i].get_str();
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpBulkEditForDeviceType for Equipment(%s) log[%d]:%s")
					% m_equipment.id % i % msg;
				const boost::regex itemInfoFilter("Object ([0-9]+) ");
				boost::smatch what;
				if ( boost::regex_search(msg, what, itemInfoFilter ) )
				{
					int job= atoi(what[1].str().c_str());
					idevicesDeplaced it = m_devicesDeplaced.find(job);
					if(it != m_devicesDeplaced.end())
					{
						flushIODevice(it->second,DEVIO_NOT_AVAILABLE);
						m_devicesDeplaced.erase(it);
					}
				}
			}
			while(m_devicesDeplaced.size())
			{
				idevicesDeplaced it = m_devicesDeplaced.begin();
				flushIODevice(it->second,DEVIO_OK);
				m_devicesDeplaced.erase(it);
			}
			AckRequestWithError( DEVIO_NOT_AVAILABLE );
			return Failed;
		}
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpBulkEditForDeviceType for Equipment(%s) return not JSON")
			% m_equipment.id;
		AckRequestWithError( DEVIO_MAX_ECHANGES );
		return Failed;
	}
}

Action::Result ActionDiscovery::subActionHttpBulkCreateForDeviceType(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpBulkCreateForDeviceType for Equipment(%s) Failed")
			% m_equipment.id;
		AckRequestWithFailed();
		return Failed;
	}
	if( subAction.httpStatus() != 200 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpBulkCreateForDeviceType for Equipment(%s) return %d")
			% m_equipment.id % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	if( subAction.responseValue().type() == json_spirit::obj_type )
	{
		json_spirit::mObject response = subAction.responseValue().get_obj();
		
		json_spirit::mArray transferFailed = response["transferFailed"].get_array();
		for(int i=0;i < (int) transferFailed.size();i++)
		{	
			std::string device = transferFailed[i].get_str();
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpBulkCreateForDeviceType for Equipment(%s) transfert Failed for device(id:%s)")
			% m_equipment.id % device;
			flushIODevice(device,DEVIO_BAD_PARAMETERS);
			idevicesCreated it = m_devicesCreated.find(device);
			if(it != m_devicesCreated.end() )
			{
				m_devicesCreated.erase(it);
			}
		}
		int total = response["total"].get_int();
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n ActionDiscovery::subActionHttpBulkCreateForDeviceType for Equipment(%s) total transfert:%d")
			% m_equipment.id % total;
		if(total)
		{
			m_jobId = response["jobId"].get_str();
			return startSubAction( new ActionTimer(m_equipment, 1000), this, &ActionDiscovery::subActionTimer);
		}
		else
		{
			AckRequestWithError( DEVIO_BAD_PARAMETERS );
			return Failed;
		}
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpBulkCreateForDeviceType for Equipment(%s) return HTTP %d JOB ALREADY DONE")
			% m_equipment.id % subAction.httpStatus();
	while(m_devicesCreated.size())
	{
		idevicesCreated it = m_devicesCreated.begin();	
		flushIODevice(it->first,DEVIO_OK);
		m_devicesCreated.erase(it);
	}
	if(!CallBackWorks())
	{
		AckRequestWithError( DEVIO_OK );
		return Completed;
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpBulkCreateForDeviceType for Equipment(%s) get callbacks list for devicetype(id:%s)")
					% m_equipment.id %  m_deviceTypeId.c_str();
		std::string url = "devicetypes/";
		url += m_deviceTypeId + "/callbacks";
		return startSubAction( new ActionHttpGet(m_equipment, url), this, &ActionDiscovery::subActionHttpcallbacksListForDelete);
	}

}

Action::Result ActionDiscovery::subActionTimer(Result subActionResult, ActionTimer & subAction)
{
	/*GET https://backend.sigfox.com/api/devicetypes/{devicetype-id}/registration/{job-id} */
	std::string url = "devicetypes/";
	url += m_deviceTypeId + "/registration/" + m_jobId;
	return startSubAction( new ActionHttpGet(m_equipment, url), this, &ActionDiscovery::subActionHttpCheckingBulkCreate);

}
Action::Result ActionDiscovery::subActionHttpCheckingBulkCreate(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpCheckingBulkCreate for Equipment(%s) Failed")
			% m_equipment.id;
		AckRequestWithFailed();
		return Failed;
	}
	if( subAction.httpStatus() != 200)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpCheckingBulkCreate for Equipment(%s) return %d")
			% m_equipment.id % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	if( subAction.responseValue().type() == json_spirit::obj_type )
	{
		json_spirit::mObject response = subAction.responseValue().get_obj();
		if( response["jobDone"].get_bool() == false)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n ActionDiscovery::subActionHttpCheckingBulkCreate for Equipment(%s) Job Not Done")
			% m_equipment.id;
			return startSubAction( new ActionTimer(m_equipment, 5000), this, &ActionDiscovery::subActionTimer);
		}
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpCheckingBulkCreate for Equipment(%s) Job Done")
			% m_equipment.id;
		json_spirit::mObject status = response["status"].get_obj();
		json_spirit::mArray errors = status["errors"].get_array();
		for(int i=0; i < (int) errors.size();i++)
		{
			std::string error = errors[i].get_str();
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpCheckingBulkCreate for Equipment(%s) error(%d):%s")
			% m_equipment.id % i % error;
			idevicesCreated it = m_devicesCreated.end();
			for(it = m_devicesCreated.begin();it != m_devicesCreated.end();it++)
			{
				const boost::regex itemInfoFilter("\\[([0-9a-fA-F]+)\\]");
				const boost::regex itemInfoFilter2("([0-9a-fA-F]+):.*");
				boost::smatch what;
				boost::smatch what2;
				if ( boost::regex_search(error, what, itemInfoFilter ) )
				{
					if( boost::iequals(what[1].str().c_str(), (it->first).c_str()) )
						break;
				}
				else if ( boost::regex_match(error, what2, itemInfoFilter2 ) )
				{
					if( boost::iequals(what2[1].str().c_str(), (it->first).c_str()) )
						break;
				}
			}
			if(it != m_devicesCreated.end())
			{
				if(strstr(error.c_str(),"Invalid PAC"))
					flushIODevice(it->first,DEVIO_DATA_ERROR);
				else
				flushIODevice(it->first,DEVIO_BAD_PARAMETERS);
				m_devicesCreated.erase(it);
			}
		}
		while(m_devicesCreated.size())
		{
			idevicesCreated it = m_devicesCreated.begin();	
			flushIODevice(it->first,DEVIO_OK);
			m_devicesCreated.erase(it);
		}
		if(status["success"].get_int() == response["total"].get_int())
		{
			if(!CallBackWorks())
			{
				AckRequestWithError( DEVIO_OK);
				return Completed;
			}
			else
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpCheckingBulkCreate for Equipment(%s) get callbacks list for devicetype(id:%s)")
					% m_equipment.id %  m_deviceTypeId.c_str();
				std::string url = "devicetypes/";
				url += m_deviceTypeId + "/callbacks";
				return startSubAction( new ActionHttpGet(m_equipment, url), this, &ActionDiscovery::subActionHttpcallbacksListForDelete);
			}
		}
		AckRequestWithError( DEVIO_BAD_PARAMETERS);
		return Failed;
	}
	AckRequestWithError( DEVIO_SYSTEM_ERROR);
	return Failed;
}


Action::Result ActionDiscovery::subActionHttpDeleteDeviceType(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpDeleteDeviceType for Equipment(%s) Failed")
			% m_equipment.id;
		AckRequestWithFailed();
		return Failed;
	}
	DevIO::kit::ScreenMsg((subAction.httpStatus()==200)? DEVIO_SCR_GREEN:DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpDeleteDeviceType for Equipment(%s) return HTTP %d")
			% m_equipment.id % subAction.httpStatus();
	AckRequestWithHttpError(subAction.httpStatus());
	return (subAction.httpStatus()==200)? Completed:Failed;
}

Action::Result ActionDiscovery::subActionHttpcallbacksListForDelete(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpcallbacksListForDelete for Equipment(%s) Failed")
			% m_equipment.id;
		AckRequestWithFailed();
		return Failed;
	}
	if( subAction.httpStatus() != 200)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpcallbacksListForDelete for Equipment(%s) return %d")
			% m_equipment.id % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	if( subAction.responseValue().type() == json_spirit::obj_type )
	{
		json_spirit::mObject response = subAction.responseValue().get_obj();
		m_callbacksToDelete.clear();
		json_spirit::mArray data = response["data"].get_array();
		for(int i=0; i < (int) data.size();i++)
		{
			json_spirit::mObject callback = data[i].get_obj();
			std::string id = callback["id"].get_str();
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpcallbacksListForDelete for Equipment(%s) find DATA callback(id:%s) for remove")
				% m_equipment.id % id;
			m_callbacksToDelete.push_back(id);
		}
		json_spirit::mArray error = response["error"].get_array();
		for(int i=0; i < (int) error.size();i++)
		{
			json_spirit::mObject callback = error[i].get_obj();
			std::string id = callback["id"].get_str();
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpcallbacksListForDelete for Equipment(%s) find ERROR callback(id:%s) for remove")
				% m_equipment.id % id;
			m_callbacksToDelete.push_back(id);
		}
		json_spirit::mArray service = response["service"].get_array();
		for(int i=0; i < (int) service.size();i++)
		{
			json_spirit::mObject callback = service[i].get_obj();
			std::string id = callback["id"].get_str();
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpcallbacksListForDelete for Equipment(%s) find SERVICE callback(id:%s) for remove")
				% m_equipment.id % id;
			m_callbacksToDelete.push_back(id);
		}
		if(m_callbacksToDelete.size())
		{
			std::string id = m_callbacksToDelete.front();
			m_callbacksToDelete.pop_front();
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpcallbacksListForDelete for Equipment(%s) try to delete callback(id:%s)")
					% m_equipment.id %  id;
			//https://backend.sigfox.com/api/devicetypes/{devicetype-id}/callbacks/{callback-id}/delete
			std::string url = "devicetypes/";
			url += m_deviceTypeId + "/callbacks/" + id + "/delete";
			json_spirit::mObject vide;
			return startSubAction( new ActionHttpPost(m_equipment, url,vide), this, &ActionDiscovery::subActionHttpcallbackDelete);
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpcallbacksListForDelete for Equipment(%s) create CallBack")
					% m_equipment.id;
			json_spirit::mArray callBacks;
			encodeCallBack(&callBacks);
			//POST https://backend.sigfox.com/api/devicetypes/{devicetype-id}/callbacks/new
			std::string url = "devicetypes/";
			url += m_deviceTypeId + "/callbacks/new";
			return startSubAction( new ActionHttpPost(m_equipment, url,callBacks), this, &ActionDiscovery::subActionHttpcallbackCreation);
		}
	}
	AckRequestWithError( DEVIO_SYSTEM_ERROR);
	return Failed;
}
void ActionDiscovery::encodeCallBack(json_spirit::mArray *callBacks)
{
	json_spirit::mObject callBack;
	callBack["channel"] = "URL";
	callBack["callbackType"] = 0;
	if(m_callbackType == "UPLINK")
	callBack["callbackSubtype"] = 2;
	else if(m_callbackType == "BIDIR")
		callBack["callbackSubtype"] = 3;
	std::string url = Interface::global().backUrl();
	if(url.c_str()[url.size()-1] != '/')
		url += '/';
	url += m_callbackType;
	callBack["url"] = url.c_str();
	callBack["httpMethod"]="POST";
	callBack["enabled"] = m_enableCallBack;
	callBack["sendDuplicate"] = false;
	callBack["sendSni"] = false;
	json_spirit::mObject bodyTemplate;
	bodyTemplate["deviceType"] = std::string((PSZ)m_discoveryRequest->aucEquipmentAddress).c_str();
	bodyTemplate["device"] = "{device}";
	bodyTemplate["data"] = "{data}";
	bodyTemplate["time"] = "{time}";
	bodyTemplate["snr"] = "{snr}";
	bodyTemplate["rssi"] = "{rssi}";
	if(m_callbackType == "BIDIR")
		bodyTemplate["ack"] = "{ack}";
	json_spirit::mArray decoder;
	while(m_devicesforCallback.size())
	{
		ideviceTypeInfo id = m_deviceTypeInfo.find(m_devicesforCallback.front());
		if(id != m_deviceTypeInfo.end())
		{		
			json_spirit::mObject device;	
			device[(id->second).FullAddress.c_str()] = (id->second).Model.c_str();
			std::string coeff = "";
			if(!(id->second).coeffA.empty())
				coeff += "-coeffA " + (id->second).coeffA + ((id->second).coeffB.empty()? "":" ");
			if(!(id->second).coeffB.empty())
				coeff += "-coeffB " + (id->second).coeffB;
			if(coeff.size())
				device["parameter"] = coeff;
			decoder.push_back(device);
		}
		m_devicesforCallback.pop_front();
	}
	bodyTemplate["decoders"] = decoder;
	std::string strbodyTemplate = json_spirit::write_string( (const json_spirit::mValue &) bodyTemplate );//, json_spirit::pretty_print );
	callBack["bodyTemplate"] = strbodyTemplate.c_str();
	callBack["contentType"] = "application/json";
	std::string apikey = Interface::global().getApiKey();
	if(apikey.size())
	{
		json_spirit::mObject ApiKey;
		ApiKey["API-KEY"] = apikey;
		callBack["headers"] = ApiKey;
	}
	callBacks->push_back(callBack);
	if(m_callbackType == "BIDIR")
	{
		json_spirit::mObject callBackAck;
		callBackAck["channel"] = "URL";
		callBackAck["callbackType"] = 1;
		callBackAck["callbackSubtype"] = 4;
		std::string url = Interface::global().backUrl();
		if(url.c_str()[url.size()-1] != '/')
			url += '/';
		url += "ACKNOWLEDGE";
		callBackAck["url"] = url.c_str();
		callBackAck["httpMethod"]="POST";
		callBackAck["enabled"] = m_enableCallBack;
		callBackAck["sendDuplicate"] = false;
		callBackAck["sendSni"] = false;
		json_spirit::mObject bodyTemplateAck;
		bodyTemplateAck["deviceType"] = std::string((PSZ)m_discoveryRequest->aucEquipmentAddress).c_str();
		bodyTemplateAck["device"] = "{device}";
		bodyTemplateAck["time"] = "{time}";
		bodyTemplateAck["snr"] = "{snr}";
		bodyTemplateAck["rssi"] = "{rssi}";
		bodyTemplateAck["infoCode"] = "{infoCode}";
		bodyTemplateAck["infoMessage"] = "{infoMessage}";
		bodyTemplateAck["downlinkAck"] = "{downlinkAck}";
		bodyTemplateAck["downlinkOverusage"] = "{downlinkOverusage}";
		std::string strbodyTemplate2 = json_spirit::write_string( (const json_spirit::mValue &) bodyTemplateAck );
		callBackAck["bodyTemplate"] = strbodyTemplate2.c_str();
		callBackAck["contentType"] = "application/json";
		apikey = Interface::global().getApiKey();
		if(apikey.size())
		{
			json_spirit::mObject ApiKey;
			ApiKey["API-KEY"] = apikey;
			callBackAck["headers"] = ApiKey;
		}
		callBacks->push_back(callBackAck);
	}

}

Action::Result ActionDiscovery::subActionHttpcallbackDelete(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpcallbackDelete for Equipment(%s) Failed")
			% m_equipment.id;
		AckRequestWithFailed();
		return Failed;
	}
	if( subAction.httpStatus() != 200)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpcallbackDelete for Equipment(%s) return %d")
			% m_equipment.id % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	if(m_callbacksToDelete.size())
	{
		std::string id = m_callbacksToDelete.front();
		m_callbacksToDelete.pop_front();
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpcallbackDelete for Equipment(%s) try to delete callback(id:%s)")
				% m_equipment.id %  id;
		//https://backend.sigfox.com/api/devicetypes/{devicetype-id}/callbacks/{callback-id}/delete
		std::string url = "devicetypes/";
		url += m_deviceTypeId + "/callbacks/" + id + "/delete";
		json_spirit::mObject vide;
		return startSubAction( new ActionHttpPost(m_equipment, url,vide), this, &ActionDiscovery::subActionHttpcallbackDelete);
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpcallbacksListForDelete for Equipment(%s) create CallBack")
					% m_equipment.id;
		json_spirit::mArray callBacks;
		encodeCallBack(&callBacks);
		//POST https://backend.sigfox.com/api/devicetypes/{devicetype-id}/callbacks/new
		std::string url = "devicetypes/";
		url += m_deviceTypeId + "/callbacks/new";
		return startSubAction( new ActionHttpPost(m_equipment, url,callBacks), this, &ActionDiscovery::subActionHttpcallbackCreation);
	}
}
Action::Result ActionDiscovery::subActionHttpcallbackCreation(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpcallbackCreation for Equipment(%s) Failed")
			% m_equipment.id;
		AckRequestWithFailed();
		return Failed;
	}
	if( subAction.httpStatus() != 200)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpcallbackCreation for Equipment(%s) return %d")
			% m_equipment.id % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpcallbackCreation for Equipment(%s) get callbacks list Get Id of Callback")
				% m_equipment.id %  m_deviceTypeId.c_str();
	std::string url = "devicetypes/";
	url += m_deviceTypeId + "/callbacks";
	return startSubAction( new ActionHttpGet(m_equipment, url), this, &ActionDiscovery::subActionHttpcallbacksList);
	
}
Action::Result ActionDiscovery::subActionHttpcallbacksList(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpcallbacksList for Equipment(%s) Failed")
			% m_equipment.id;
		AckRequestWithFailed();
		return Failed;
	}
	if( subAction.httpStatus() != 200)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpcallbacksList for Equipment(%s) return %d")
			% m_equipment.id % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	if( subAction.responseValue().type() == json_spirit::obj_type )
	{
		json_spirit::mObject response = subAction.responseValue().get_obj();
		json_spirit::mArray data = response["data"].get_array();
		if( data.size())
		{
			json_spirit::mObject callback = data[0].get_obj();
			std::string id = "EnableCallBack_" + m_deviceTypeId + "_" + callback["id"].get_str();
			DevIO::kit::DiscoveredData enableCallBack;
			enableCallBack.setAddress( id );
			enableCallBack.setInfoFlags(DEVIO_NO_FLAG);
			enableCallBack.setType( DEVIO_DATA_BOOL );
			enableCallBack.sDefaultValue.b = m_enableCallBack ? TRUE:FALSE;
			enableCallBack.sHeaderIO.usIOType = DEVIO_OUTPUT;
			enableCallBack.sHeaderIO.ulPeriodicity = 0;
			enableCallBack[ DEVIO_ID_PARAMETER_DESCRIPTION ] = "EnableCallBack";
			discoveredEquipment.add(enableCallBack);
			if(m_callbackType == "BIDIR")
			{
				std::string url = "devicetypes/";
				url += m_deviceTypeId + "/callbacks/" + callback["id"].get_str() + "/downlink";
				json_spirit::mObject empty;
				DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpcallbacksList for Equipment(%s) Select for devicetype(id:%s) a dowlink callback(id:%s)")
					% m_equipment.id %  m_deviceTypeId.c_str() % callback["id"].get_str();
				return startSubAction( new ActionHttpPost(m_equipment, url, empty), this, &ActionDiscovery::subActionHttpDownLinkSelection);
			}
		}
	}
	AckRequestWithError( DEVIO_OK);
	return Completed;
}

Action::Result ActionDiscovery::subActionHttpDownLinkSelection(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpDownLinkSelection for Equipment(%s) Failed")
			% m_equipment.id;
		AckRequestWithFailed();
		return Failed;
	}
	if( subAction.httpStatus() != 200)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpDownLinkSelection for Equipment(%s) return %d")
			% m_equipment.id % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpDownLinkSelection for Equipment(%s) return %d")
			% m_equipment.id % subAction.httpStatus();
	}
	AckRequestWithError( DEVIO_OK);
	return Completed;
}


} }
