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
#include "ActionDiscovery.h"
#include "Interface.h"
#include "Equipment.h"
#include "DefineSigfoxV2.h"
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
	m_garbages.clear();
	m_deviceTypeId = "";
	m_garbageId = "";
	m_group = "";
	m_contractId = "";
	m_callbackType = "";
	m_callBackId = "";
	m_devicesForGarbage.clear();
	m_devicesToFind.clear();
	m_devicesToDeplace.clear();
	m_devicesDeplaced.clear();
	m_devicesToCreate.clear();
	m_devicesCreated.clear();
	m_devicesforCallback.clear();
	m_enableCallBack = false;
	m_devicesTodelete.clear();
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
std::string toUpperString(std::string in)
{
	std::string out = "";
	std::locale loc;
	for (std::string::size_type i=0; i<in.length(); ++i)
		out += std::toupper(in[i],loc);
	return out;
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

	int ideviceID,iPAC,iModel,icoeffA,icoeffB,igroup,icontractId,icallbackType,icallbackEnabled,iSlaves,iparameters,iproductCertificate,iUpdateModel;
	ideviceID=iPAC=iModel=icoeffA=icoeffB=igroup=icontractId=icallbackType=icallbackEnabled=iSlaves=iparameters=iproductCertificate=iUpdateModel = -1;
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
	ii = refIndex.find(std::string("parameters"));
	if(ii != refIndex.end())
		iparameters = ii->second;
	ii = refIndex.find(std::string("productCertificate"));
	if(ii != refIndex.end())
		iproductCertificate = ii->second;
	ii = refIndex.find(std::string("updateModel"));
	if(ii != refIndex.end())
		iUpdateModel = ii->second;
	
	if(ideviceID<0 || iPAC<0 || iModel<0 || icoeffA<0 || icoeffB<0 || igroup<0 || icontractId<0)
	{
		if(hFileImport)
			fclose(hFileImport);
		return DEVIO_BAD_CONFIG;
	}
	Interface::global().dataBase()->ExecuteQuerydeviceIDs(m_equipment.id.equipmentAddress, m_devicesTodelete);
	Interface::global().dataBase()->BeginMutiTransaction();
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
					deviceData.FullAddress = toUpperString(io->second);
					IoT::DecodeTools::GetDeviceID(deviceData.FullAddress,deviceData.deviceID,deviceData.GatewayOrDeviceId);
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

				io = otherline.find(iparameters);
				if(io != otherline.end())
				{
					deviceData.parameters = io->second;
				}
				else
					deviceData.parameters = "";

				//coeffA & coeffB
				std::string coeff = "";
				if (!deviceData.coeffA.empty())
					coeff += "-coeffA " + deviceData.coeffA + (deviceData.coeffB.empty() ? "" : " ");
				if (!deviceData.coeffB.empty())
					coeff += "-coeffB " + deviceData.coeffB;

				if(!coeff.empty())
					deviceData.parameters += (deviceData.parameters.empty() ? "" : " ") + coeff; //on ajoute les Coeff aux paramètres

				io = otherline.find(iproductCertificate);
				if(io != otherline.end())
				{
					deviceData.productCertificate = io->second;
				}
				else
					deviceData.productCertificate = "";	
				io = otherline.find(iUpdateModel);
				if(io != otherline.end())
				{
					if(io->second == "true")
						deviceData.bUpdateModel = true;
					else
						deviceData.bUpdateModel = false;
				}
				else
					deviceData.bUpdateModel = false	;

				usErreur = addOrUpdateParameters(&deviceData, m_equipment.id.equipmentAddress);
				if(!usErreur)
				{
					usErreur = insertData(&deviceData);
					if(!usErreur)
					{
						ideviceTypeInfo id = m_deviceTypeInfo.find(deviceData.GatewayOrDeviceId);
						if(id == m_deviceTypeInfo.end())
						{
							m_deviceTypeInfo.insert( deviceTypeInfo_Pair(deviceData.GatewayOrDeviceId,deviceData) );
							m_devicesToFind.push_back(deviceData.GatewayOrDeviceId);
							m_devicesforCallback.push_back(deviceData.GatewayOrDeviceId);
							std::list<std::string>::iterator it;
							for (it = m_devicesTodelete.begin(); it != m_devicesTodelete.end(); ++it)
							{
								std::string device = *it;
								if (stricmp(device.c_str(), deviceData.GatewayOrDeviceId.c_str()) == 0)
								{
									break;
								}
							}
							if (it != m_devicesTodelete.end())
								m_devicesTodelete.erase(it);
						}
						else
							usErreur = DEVIO_ALREADY;
					}
				}
			}
		}

	}while(pszLine && !usErreur );

	Interface::global().dataBase()->EndMutiTransaction();

	if(hFileImport)
		fclose(hFileImport);
	return(usErreur);
}
USHORT ActionDiscovery::addOrUpdateParameters(s_DEVICE_INFO* deviceData, const std::string& equipmentAddress)
{
	if( !Interface::global().dataBase()->AddOrUpdateParameters(deviceData->deviceID, deviceData->parameters, equipmentAddress))
		return DEVIO_BAD_CONFIG;

	return DEVIO_OK;
}
USHORT ActionDiscovery::DeleteParameters(std::string deviceID)
{
	if (!Interface::global().dataBase()->deletedeviceID(deviceID))
		return DEVIO_BAD_CONFIG;

	return DEVIO_OK;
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
	information->sHeaderIO.ulPeriodicity = 3600000;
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

	/*DevIO::kit::DiscoveredData averageSNR;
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
	information->add(averageRssi);*/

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

	DevIO::kit::DiscoveredData comstate;
	std::string comstateAdd = addressPrefix + ADD_COM_STATE;
	std::string comstateName = prefix + (bFr ? "EtatCommunication":"ComState");
	comstate.setAddress( comstateAdd );
	comstate.setInfoFlags(DEVIO_NO_FLAG);
	comstate.setType( DEVIO_DATA_BYTE );
	comstate.sHeaderIO.usIOType = DEVIO_INPUT;
	comstate.sHeaderIO.ulPeriodicity = 0;
	comstate[ DEVIO_ID_PARAMETER_DESCRIPTION ] = comstateName;
	information->add(comstate);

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

	DevIO::kit::DiscoveredData CreationTime;
	std::string CreationTimeAdd = addressPrefix + ADD_CREATION_TIME;
	std::string CreationTimeName = prefix + (bFr ? "DureeCreation":"CreationTime");
	CreationTime.setAddress( CreationTimeAdd );
	CreationTime.setInfoFlags(DEVIO_NO_FLAG);
	CreationTime.setType( DEVIO_DATA_ULONG );
	CreationTime.sHeaderIO.usIOType = DEVIO_INPUT;
	CreationTime.sHeaderIO.ulPeriodicity = 0;
	CreationTime[ DEVIO_ID_PARAMETER_DESCRIPTION ] = CreationTimeName;
	information->add(CreationTime);

	DevIO::kit::DiscoveredData TokenState;
	std::string TokenStateAdd = addressPrefix + ADD_TOKEN_STATE;
	std::string TokenStateName = prefix + (bFr ? "EtatJeton":"TokenState");
	TokenState.setAddress( TokenStateAdd );
	TokenState.setInfoFlags(DEVIO_NO_FLAG);
	TokenState.setType( DEVIO_DATA_BYTE );
	TokenState.sHeaderIO.usIOType = DEVIO_INPUT;
	TokenState.sHeaderIO.ulPeriodicity = 0;
	TokenState[ DEVIO_ID_PARAMETER_DESCRIPTION ] = TokenStateName;
	information->add(TokenState);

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

bool ActionDiscovery::insertblocDownlinkData(s_DEVICE_INFO* deviceData, bool bFr)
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


	bool isBlocDownlink = false;
	Interface::global().decoderFactory.insertBlocDownlinkData(downlink, deviceData->Model, prefix, addressPrefix, bFr, isBlocDownlink);
	if(isBlocDownlink)
	{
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
	}
	return(isBlocDownlink);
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
	bool isDownlinkAllowed = false;
	insertblocInfoData(deviceData, bFr);
	if (DownlinkWorks())
		isDownlinkAllowed = insertblocDownlinkData(deviceData, bFr);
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

	if(Interface::global().callBackService() > 0)
	{
		// LNK_QUALITY 
		IoT::DecodeTools::insertBlocData("sigfox",deviceData->bloc,deviceData->histo,ADD_LNK_QUALITY,DEVIO_DATA_BYTE,bFr ? "QualiteSignal":"LNK_QUALITY","",deviceData->Model,deviceData->FullAddress, "","",m_equipment.oneDevice());
		// SEQUENCE_NUMBER
		IoT::DecodeTools::insertBlocData("sigfox",deviceData->bloc,deviceData->histo,ADD_SEQUENCE_NUMBER,DEVIO_DATA_ULONG,bFr ? "NUMERO_SEQUENCE":"SEQUENCE_NUMBER","",deviceData->Model,deviceData->FullAddress, "","",m_equipment.oneDevice());
		if(Interface::global().callBackService() > 1) //option contract duplicates 
		{
			//ADD SNR & RSSI.
			IoT::DecodeTools::insertBlocData("sigfox",deviceData->bloc,deviceData->histo,ADD_SNR,DEVIO_DATA_DOUBLE,"NiveauSignalBruit","",deviceData->Model,deviceData->FullAddress, "","",m_equipment.oneDevice());
			IoT::DecodeTools::insertBlocData("sigfox",deviceData->bloc,deviceData->histo,ADD_RSSI,DEVIO_DATA_DOUBLE,bFr ? "IndicateurForceSignal":"SignalStrengthIndicator","",deviceData->Model,deviceData->FullAddress, "","",m_equipment.oneDevice());
		}
	}
	
	if (Interface::global().callBackService() == 0 &&  Interface::global().callBackData() > 0) // option contract NETWORK METADATA
	{
		//ADD RSSI.
		IoT::DecodeTools::insertBlocData("sigfox", deviceData->bloc, deviceData->histo, ADD_RSSI, DEVIO_DATA_DOUBLE, bFr ? "IndicateurForceSignal" : "SignalStrengthIndicator", "", deviceData->Model, deviceData->FullAddress, "", "", m_equipment.oneDevice());
	}

	if (isDownlinkAllowed)
		IoT::DecodeTools::insertBlocData("sigfox", deviceData->bloc, deviceData->histo, ADD_DOWNLINK_ALLOWED, DEVIO_DATA_BOOL, bFr ? "LiaisonDescendanteValide" : "DownlinkAllowed", "", deviceData->Model, deviceData->FullAddress, bFr ? "Non" : "No", bFr ? "Oui" : "Yes", m_equipment.oneDevice());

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
		if(usErreur != DEVIO_OK)
		{
			AckRequestWithError(usErreur);
			return Failed;
		}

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

	std::string listofDevicestype = "device-types/";
	if(Interface::global().group() != "")
		listofDevicestype += std::string("?groupIds=") + Interface::global().group().c_str() + "&deep=1";
		
	return startSubAction( new ActionHttpGet(m_equipment, listofDevicestype), this, &ActionDiscovery::subActionHttpGetDeviceTypeList);
}

Action::Result ActionDiscovery::subActionHttpGetDeviceTypeList(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpGetDeviceTypeList for Equipment(%s) Failed")
			% m_equipment.id;
		AckRequestWithFailed();
		return Failed;
	}
	if( httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpGetDeviceTypeList for Equipment(%s) return %d")
			% m_equipment.id % subAction.httpStatus();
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
					std::string deviceTypeName = devicetype["name"].get_str();
					if(deviceTypeName == std::string((PSZ)m_discoveryRequest->aucEquipmentAddress))
					{
						DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpGetDeviceTypeList for Equipment(%s) find devicetype(name:%s)(description:%s)")
							% m_equipment.id % devicetype["name"].get_str().c_str() % devicetype["description"].get_str().c_str();
						m_deviceTypeId = devicetype["id"].get_str();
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

						if (m_group.empty())
						{
							auto itGroup = devicetype.find("group");
							if (itGroup != devicetype.end() && itGroup->second.type() == json_spirit::obj_type && !itGroup->second.is_null())
							{
								json_spirit::mObject group = itGroup->second.get_obj();
								auto itGroupId = group.find("id");
								m_group = (itGroupId != group.end() && itGroupId->second.type() == json_spirit::str_type && !itGroupId->second.is_null()) ? itGroupId->second.get_str() : "";
							}
						}
					}
					if(strstr(deviceTypeName.c_str() , std::string("GARBAGE").c_str())) // "GARBAGE_" + contractId;
					{
						std::string groupId = std::string();
						std::string garbageId = devicetype["id"].get_str();

						auto itGroup = devicetype.find("group");
						if (itGroup != devicetype.end() && itGroup->second.type() == json_spirit::obj_type && !itGroup->second.is_null())
						{
							json_spirit::mObject group = itGroup->second.get_obj();
							auto itGroupId = group.find("id");
							groupId = (itGroupId != group.end() && itGroupId->second.type() == json_spirit::str_type && !itGroupId->second.is_null()) ? itGroupId->second.get_str() : "";
						}

						if (m_group.empty()) 
							m_garbages.insert(garbages_Pair(groupId, garbageId));
						else if(groupId == m_group)
						{
							DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpGetDeviceTypeList for Equipment(%s) find devicetype(name:%s)(description:%s)")
								% m_equipment.id % devicetype["name"].get_str().c_str() % devicetype["description"].get_str().c_str();
							m_garbageId = garbageId;
						}
					}
				}
			}
			std::string nextPage = getNextPage(obj); //Lien devicetypes suivant 
			if( nextPage.length()) // il y a encore des devicetypes 
			{
				if( (m_garbageId.empty() || Interface::global().noGarbage())
					 || m_deviceTypeId.empty()) 
					return startSubAction( new ActionHttpGet(m_equipment, nextPage), this, &ActionDiscovery::subActionHttpGetDeviceTypeList);
			}
		}
		if (m_garbageId.empty() && m_garbages.size())
		{
			auto iGarbages = m_garbages.find(m_group);
			if (iGarbages != m_garbages.end())
				m_garbageId = iGarbages->second;
		}
		if(m_garbages.size()) m_garbages.clear();
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpGetDeviceTypeList for Equipment(%s) finish garbageid:%s deviceTypeId:%s")
			% m_equipment.id % m_garbageId % m_deviceTypeId;

		if(m_devicesToFind.size() == 0 && m_deviceTypeId.empty())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpGetDeviceTypeList for Equipment(%s) devicetype(name:%s) not found, already deleted")
					% m_equipment.id % m_discoveryRequest->aucEquipmentAddress;
			AckRequestWithError(DEVIO_OK);
			return Completed;
		}
		if(m_garbageId.empty() && !Interface::global().noGarbage())
			return CreateGarbage();
		if(m_deviceTypeId.empty())
			return CreateDeviceType();
		else 
			return UpDateDeviceType();
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpGetDeviceTypeList for Equipment(%s) return not JSON")
			% m_equipment.id;
		AckRequestWithError( DEVIO_MAX_ECHANGES );
		return Failed;
	}
	
}

Action::Result ActionDiscovery::CreateGarbage()
{
	json_spirit::mObject deviceType;
	deviceType["name"] = "GARBAGE_" + m_contractId;
	deviceType["description"] =  "DeviceType for remove device";
	deviceType["keepAlive"] = 0;
	deviceType["alertEmail"] = "";
	deviceType["payloadType"] = 2;
	deviceType["groupId"] = m_group;
	deviceType["downlinkMode"] = 2;
	deviceType["contractId"] = m_contractId;
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::CreateGarbage for Equipment(%s) creating devicetype(name:%s)(description:%s)")
						% m_equipment.id % deviceType["name"].get_str().c_str() % deviceType["description"].get_str().c_str();
	return startSubAction( new ActionHttpPost(m_equipment, "device-types/",deviceType), this, &ActionDiscovery::subActionHttpCreateGarbage);
}

Action::Result ActionDiscovery::CreateDeviceType()
{
	json_spirit::mObject deviceType;
	deviceType["name"] = std::string((PSZ)m_discoveryRequest->aucEquipmentAddress).c_str();
	deviceType["description"] =  std::string((PSZ)m_discoveryRequest->aucEquipmentAddress).c_str();
	deviceType["keepAlive"] = 3600*24; //24H
	deviceType["alertEmail"] = "";
	deviceType["payloadType"] = 2;
	deviceType["groupId"] = m_group;
	if(DownlinkWorks())
		deviceType["downlinkMode"] = 1;
	else
		deviceType["downlinkMode"] = 2;
	deviceType["contractId"] = m_contractId;
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::CreateDeviceType for Equipment(%s) creating devicetype(name:%s)(description:%s)")
						% m_equipment.id % deviceType["name"].get_str().c_str() % deviceType["description"].get_str().c_str();
	return startSubAction( new ActionHttpPost(m_equipment, "device-types/",deviceType), this, &ActionDiscovery::subActionHttpCreateDeviceType);
}

Action::Result ActionDiscovery::UpDateDeviceType()
{
	json_spirit::mObject deviceType;
		
	deviceType["keepAlive"] = 3600*24; //24H
	if(DownlinkWorks())
		deviceType["downlinkMode"] = 1;
	else
		deviceType["downlinkMode"] = 2;
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::UpDateDeviceType for Equipment(%s) update deviceType(id:%s)")
						% m_equipment.id % m_deviceTypeId;
	std::string Query = "device-types/";
	Query += m_deviceTypeId.c_str();
	return startSubAction( new ActionHttpPut(m_equipment,Query,deviceType), this, &ActionDiscovery::subActionHttpUpDateDeviceType);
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
	if( httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK )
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
			return CreateDeviceType();
		else
			return UpDateDeviceType();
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
	if( httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK )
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
							% m_equipment.id % m_deviceTypeId;
		if(m_devicesToFind.size())
			return GetDeviceInformation();
		AckRequestWithError( DEVIO_NO_DATA );
		return Failed;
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
	if( httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpUpDateDeviceType for Equipment(%s) return %d")
			% m_equipment.id % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpUpDateDeviceType for Equipment(%s) Finish OK")
				% m_equipment.id ;
	return GetDeviceAssociated();
}

Action::Result ActionDiscovery::GetDeviceAssociated()
{
	std::string listofdevices = "/devices/?deviceTypeId=";
	listofdevices += m_deviceTypeId ;
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::GetDeviceAssociated for Equipment(%s) get list of devices for deviceType(id:%s)")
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
	if( httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK )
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
			json_spirit::mObject::const_iterator it = obj.find("data");
			if (it != obj.end())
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
			std::string nextPage = getNextPage(obj); //Lien devices suivant 
			if( nextPage.length() ) // il y a encore des devices
			{
				return startSubAction( new ActionHttpGet(m_equipment, nextPage), this, &ActionDiscovery::subActionHttpGetDeviceAssociated);
			}
		}
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpGetDeviceAssociated for Equipment(%s) Finish devicesForGarbage:%d")
				% m_equipment.id % m_devicesForGarbage.size() ;
		if(!Interface::global().noGarbage() && m_devicesForGarbage.size())
			return TransferDevicesToTheGarbage();
		if(m_devicesToFind.size())
			return GetDeviceInformation();
		else if (!Interface::global().noGarbage())
			return DeleteDeviceType();

		AckRequestWithError( DEVIO_NO_DATA );
		return Failed;
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpGetDeviceAssociated for Equipment(%s) return not JSON")
			% m_equipment.id;
		AckRequestWithError( DEVIO_MAX_ECHANGES );
		return Failed;
	}

}

Action::Result ActionDiscovery::TransferDevicesToTheGarbage()
{
	json_spirit::mObject body;
	body["deviceTypeId"] = m_garbageId.c_str();
	json_spirit::mArray jsonArray;
	while(m_devicesForGarbage.size())
	{
		json_spirit::mObject device;
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::TransferDevicesToTheGarbage for Equipment(%s) move device(id:%s) to the Garbage")
			% m_equipment.id % m_devicesForGarbage.front().c_str();
		device["id"] = m_devicesForGarbage.front().c_str();
		device["keepHistory"] = true;
		jsonArray.push_back(device);
		m_devicesForGarbage.pop_front();
	}
	body["data"] = jsonArray;
	return startSubAction( new ActionHttpPost(m_equipment, "devices/bulk/transfer",body), this, &ActionDiscovery::subActionHttpBulkTransferForGarbage);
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
		if(!info.downLink.empty())
			discoveredEquipment.add(info.downLink);
		discoveredEquipment.add(info.histo);
	}

}

Action::Result ActionDiscovery::subActionHttpGetDeviceInformation(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpGetDeviceInformation for Equipment(%s) Failed")
			% m_equipment.id;
		AckRequestWithFailed();
		return Failed;
	}
	if( httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n ActionDiscovery::subActionHttpGetDeviceInformation for Equipment(%s) return %d")
			% m_equipment.id % subAction.httpStatus();
		if ((subAction.httpStatus() == 403) || (subAction.httpStatus() == 404))
			m_devicesToCreate.push_back(m_currentDevice);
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
					m_devicesToCreate.push_back(m_currentDevice);
				else
				{
					//normalement 1 seul élément.
					json_spirit::mObject obj = devices[0].get_obj();
					if(obj["deviceType"].get_obj()["id"].get_str() == m_deviceTypeId)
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
			}
		}
	}

	if(m_devicesToFind.size())
		return GetDeviceInformation();
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpGetDeviceInformation for Equipment(%s) Finish devicesTodeplace:%d devicesToCreate:%d")
				% m_equipment.id % m_devicesToDeplace.size() % m_devicesToCreate.size();
	if(!Interface::global().noGarbage() && m_devicesToDeplace.size())
		return TransferDevicesToTheDeviceType();
	if(m_devicesToCreate.size())
		return CreateDevicesToTheDeviceType();
	if(CallBackWorks())
		return GetCallbacksList();

	AckRequestWithError( DEVIO_OK );
	return Completed;
}

Action::Result ActionDiscovery::TransferDevicesToTheDeviceType()
{
	json_spirit::mObject body;
	body["deviceTypeId"] = m_deviceTypeId.c_str();
	json_spirit::mArray jsonArray;
	while(m_devicesToDeplace.size())
	{
		json_spirit::mObject device;
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::TransferDevicesToTheDeviceType for Equipment(%s) move device(id:%s) to devicetype(id:%s)")
			% m_equipment.id % m_devicesToDeplace.front().c_str() % m_deviceTypeId.c_str();
		device["id"] = m_devicesToDeplace.front().c_str();
		device["keepHistory"] = true;
		jsonArray.push_back(device);
		m_devicesDeplaced.push_back(m_devicesToDeplace.front().c_str());
		m_devicesToDeplace.pop_front();
	}
	body["data"] = jsonArray;
	return startSubAction( new ActionHttpPost(m_equipment, "devices/bulk/transfer",body), this, &ActionDiscovery::subActionHttpBulkTransferForDeviceType);
}

Action::Result ActionDiscovery::subActionHttpBulkTransferForGarbage(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpBulkTransferForGarbage for Equipment(%s) Failed")
			% m_equipment.id;
		AckRequestWithFailed();
		return Failed;
	}
	if( httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpBulkTransferForGarbage for Equipment(%s) return %d")
			% m_equipment.id % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	if( subAction.responseValue().type() == json_spirit::obj_type )
	{
		json_spirit::mObject response = subAction.responseValue().get_obj();
		m_jobId = response["jobId"].get_str();
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpBulkTransferForGarbage for Equipment(%s) JobId:%s")
				% m_equipment.id % m_jobId;
		return startSubAction( new ActionTimer(m_equipment, 1000), this, &ActionDiscovery::subActionTimerTransferForGarbage);
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpBulkTransferForGarbage for Equipment(%s) return not JSON")
			% m_equipment.id;
		AckRequestWithError( DEVIO_MAX_ECHANGES );
		return Failed;
	}
}

Action::Result ActionDiscovery::subActionTimerTransferForGarbage(Result subActionResult, ActionTimer & subAction)
{
	std::string url = "devices/bulk/";
	url += m_jobId;
	return startSubAction( new ActionHttpGet(m_equipment, url), this, &ActionDiscovery::subActionHttpCheckingTransferForGarbage);
}

Action::Result ActionDiscovery::subActionHttpCheckingTransferForGarbage(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpCheckingTransferForGarbage for Equipment(%s) Failed")
			% m_equipment.id;
		AckRequestWithFailed();
		return Failed;
	}
	if( httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpCheckingTransferForGarbage for Equipment(%s) return %d")
			% m_equipment.id % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	if( subAction.responseValue().type() == json_spirit::obj_type )
	{
		json_spirit::mObject response = subAction.responseValue().get_obj();
		if( response["jobDone"].get_bool() == false)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n ActionDiscovery::subActionHttpCheckingTransferForGarbage for Equipment(%s) Job not finish")
				% m_equipment.id ;
			return startSubAction( new ActionTimer(m_equipment, 3000), this, &ActionDiscovery::subActionTimerTransferForGarbage);
		}
		else if(response["total"].get_int() == response["status"].get_obj()["success"].get_int())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpCheckingTransferForGarbage for Equipment(%s) Job finish OK")
				% m_equipment.id ;
			if(m_devicesToFind.size())
				return GetDeviceInformation();
			else
				return DeleteDeviceType();
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpCheckingTransferForGarbage for Equipment(%s) Job finish KO")
				% m_equipment.id ;
			json_spirit::mArray error = response["status"].get_obj()["errors"].get_array();
			for(int i=0;i < (int) error.size();i++)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpCheckingTransferForGarbage for Equipment(%s) error[%d]:type=%d entity:%s message:%s")
					% m_equipment.id % i % error[i].get_obj()["type"].get_int() % error[i].get_obj()["entity"].get_str() % error[i].get_obj()["message"].get_str();
			}
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpCheckingTransferForGarbage for Equipment(%s) return error")
			% m_equipment.id;
			AckRequestWithError( DEVIO_ACCES_DENIED );
			return Failed;
		}
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpCheckingTransferForGarbage for Equipment(%s) return not JSON")
			% m_equipment.id;
		AckRequestWithError( DEVIO_MAX_ECHANGES );
		return Failed;
	}
}

Action::Result ActionDiscovery::GetDeviceInformation()
{
	m_currentDevice = m_devicesToFind.front();
	m_devicesToFind.pop_front();
	std::string device = "devices/?id=";
	device += m_currentDevice;
	device += "&deep=true";
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::GetDeviceInformation for Equipment(%s) get device(id:%s) information")
							% m_equipment.id % m_currentDevice;
	return startSubAction( new ActionHttpGet(m_equipment, device), this, &ActionDiscovery::subActionHttpGetDeviceInformation);
}

Action::Result ActionDiscovery::DeleteDeviceType()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::DeleteDeviceType for Equipment(%s) delete devicetype(id:%s)")
							% m_equipment.id % m_deviceTypeId.c_str() ;
	std::string Query = "device-types/";
	Query += m_deviceTypeId.c_str();
	return startSubAction( new ActionHttpDelete(m_equipment, Query), this, &ActionDiscovery::subActionHttpDeleteDeviceType);
}

Action::Result ActionDiscovery::subActionHttpBulkTransferForDeviceType(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpBulkTransferForDeviceType for Equipment(%s) Failed")
			% m_equipment.id;
		AckRequestWithFailed();
		return Failed;
	}
	if( httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpBulkTransferForDeviceType for Equipment(%s) return %d")
			% m_equipment.id % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	if( subAction.responseValue().type() == json_spirit::obj_type )
	{
		json_spirit::mObject response = subAction.responseValue().get_obj();
		m_jobId = response["jobId"].get_str();
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpBulkTransferForDeviceType for Equipment(%s) JobId:%s")
				% m_equipment.id % m_jobId;
		return startSubAction( new ActionTimer(m_equipment, 1000), this, &ActionDiscovery::subActionTimerTransferForDeviceType);
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpBulkTransferForDeviceType for Equipment(%s) return not JSON")
			% m_equipment.id;
		AckRequestWithError( DEVIO_MAX_ECHANGES );
		return Failed;
	}
}

Action::Result ActionDiscovery::subActionTimerTransferForDeviceType(Result subActionResult, ActionTimer & subAction)
{
	std::string url = "devices/bulk/";
	url += m_jobId;
	return startSubAction( new ActionHttpGet(m_equipment, url), this, &ActionDiscovery::subActionHttpCheckingTransferForDeviceType);
}

Action::Result ActionDiscovery::subActionHttpCheckingTransferForDeviceType(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpCheckingTransferForDeviceType for Equipment(%s) Failed")
			% m_equipment.id;
		AckRequestWithFailed();
		return Failed;
	}
	if( httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpCheckingTransferForDeviceType for Equipment(%s) return %d")
			% m_equipment.id % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	if( subAction.responseValue().type() == json_spirit::obj_type )
	{
		json_spirit::mObject response = subAction.responseValue().get_obj();
		if( response["jobDone"].get_bool() == false)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n ActionDiscovery::subActionHttpCheckingTransferForDeviceType for Equipment(%s) Job not finish")
				% m_equipment.id ;
			return startSubAction( new ActionTimer(m_equipment, 3000), this, &ActionDiscovery::subActionTimerTransferForDeviceType);
		}
		else if(response["total"].get_int() == response["status"].get_obj()["success"].get_int())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpCheckingTransferForDeviceType for Equipment(%s) Job finish OK")
				% m_equipment.id ;
			while(m_devicesDeplaced.size())
			{
				flushIODevice(m_devicesDeplaced.front(),DEVIO_OK);
				m_devicesDeplaced.pop_front();
			}
			if(m_devicesToCreate.size())
				return CreateDevicesToTheDeviceType();
			if(CallBackWorks())
				return GetCallbacksList();
			AckRequestWithError( DEVIO_OK );
			return Completed;
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpCheckingTransferForDeviceType for Equipment(%s) Job finish KO")
				% m_equipment.id ;
			json_spirit::mArray error = response["status"].get_obj()["errors"].get_array();
			for(int i=0;i < (int) error.size();i++)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpCheckingTransferForDeviceType for Equipment(%s) error[%d]:type=%d entity:%s message:%s")
					% m_equipment.id % i % error[i].get_obj()["type"].get_int() % error[i].get_obj()["entity"].get_str() % error[i].get_obj()["message"].get_str();
				std::list<std::string>::iterator it; 
				for (it = m_devicesDeplaced.begin(); it != m_devicesDeplaced.end(); ++it)
				{
					std::string device = *it;
					if(stricmp(device.c_str(),error[i].get_obj()["entity"].get_str().c_str())==0)
					{
						flushIODevice(device,DEVIO_NOT_AVAILABLE);
						break;
					}
				}
				if(it != m_devicesDeplaced.end())
					m_devicesDeplaced.erase(it);
			}
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpCheckingTransferForDeviceType for Equipment(%s) return error")
			% m_equipment.id;
			while(m_devicesDeplaced.size())
			{
				flushIODevice(m_devicesDeplaced.front(),DEVIO_OK);
				m_devicesDeplaced.pop_front();
			}
			AckRequestWithError( DEVIO_NOT_AVAILABLE );
			return Failed;
		}
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpCheckingTransferForGarbage for Equipment(%s) return not JSON")
			% m_equipment.id;
		AckRequestWithError( DEVIO_MAX_ECHANGES );
		return Failed;
	}
}

Action::Result ActionDiscovery::CreateDevicesToTheDeviceType()
{
	json_spirit::mObject create;
	create["deviceTypeId"] =  m_deviceTypeId.c_str();
	create["prototype"] = true;
	json_spirit::mArray devices;
	while(m_devicesToCreate.size())
	{
		ideviceTypeInfo id = m_deviceTypeInfo.find(m_devicesToCreate.front());
		if(id != m_deviceTypeInfo.end())
		{
			json_spirit::mObject device;
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::CreateDevicesToTheDeviceType for Equipment(%s) create device(id:%s,PAC:%s) to devicetype(id:%s)")
				% m_equipment.id % (id->second).GatewayOrDeviceId.c_str() % (id->second).PAC.c_str() %  m_deviceTypeId.c_str();;
			device["id"] = (id->second).GatewayOrDeviceId.c_str();
			device["pac"] = (id->second).PAC.c_str();
			devices.push_back(device);
			m_devicesCreated.push_back((id->second).GatewayOrDeviceId);
		}
		m_devicesToCreate.pop_front();
	}
	create["data"] = devices;
	return startSubAction( new ActionHttpPost(m_equipment, "devices/bulk",create), this, &ActionDiscovery::subActionHttpBulkCreateForDeviceType);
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
	if( httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpBulkCreateForDeviceType for Equipment(%s) return %d")
			% m_equipment.id % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	if( subAction.responseValue().type() == json_spirit::obj_type )
	{
		json_spirit::mObject response = subAction.responseValue().get_obj();
		m_jobId = response["jobId"].get_str();
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpBulkCreateForDeviceType for Equipment(%s) JobId:%s")
				% m_equipment.id % m_jobId;
		return startSubAction( new ActionTimer(m_equipment, 1000), this, &ActionDiscovery::subActionTimerCreateForDeviceType);
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpBulkCreateForDeviceType for Equipment(%s) return not JSON")
			% m_equipment.id;
		AckRequestWithError( DEVIO_MAX_ECHANGES );
		return Failed;
	}
}

Action::Result ActionDiscovery::subActionTimerCreateForDeviceType(Result subActionResult, ActionTimer & subAction)
{
	std::string url = "devices/bulk/";
	url += m_jobId;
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
	if( httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK )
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
			DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n ActionDiscovery::subActionHttpCheckingBulkCreate for Equipment(%s) Job not finish")
				% m_equipment.id ;
			return startSubAction( new ActionTimer(m_equipment, 3000), this, &ActionDiscovery::subActionTimerCreateForDeviceType);
		}
		else if(response["total"].get_int() == response["status"].get_obj()["success"].get_int())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpCheckingBulkCreate for Equipment(%s) Job finish OK")
				% m_equipment.id ;
			while(m_devicesCreated.size())
			{
				flushIODevice(m_devicesCreated.front(),DEVIO_OK);
				m_devicesCreated.pop_front();
			}
			if(CallBackWorks())
				return GetCallbacksList();

			AckRequestWithError( DEVIO_OK );
			return Completed;
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpCheckingBulkCreate for Equipment(%s) Job finish KO")
				% m_equipment.id ;
			json_spirit::mArray error = response["status"].get_obj()["errors"].get_array();
			for(int i=0;i < (int) error.size();i++)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpCheckingBulkCreate for Equipment(%s) error[%d]:type=%d entity:%s message:%s")
					% m_equipment.id % i % error[i].get_obj()["type"].get_int() % error[i].get_obj()["entity"].get_str() % error[i].get_obj()["message"].get_str();
				std::list<std::string>::iterator it; 
				for (it = m_devicesCreated.begin(); it != m_devicesCreated.end(); ++it)
				{
					std::string device = *it;
					if(stricmp(device.c_str(),error[i].get_obj()["entity"].get_str().c_str())==0)
					{
						if(strstr(error[i].get_obj()["message"].get_str().c_str(),"Invalid PAC"))
							flushIODevice(device,DEVIO_DATA_ERROR);
						else
							flushIODevice(device,DEVIO_BAD_PARAMETERS);
						break;
					}
				}
				if(it != m_devicesCreated.end())
					m_devicesCreated.erase(it);
			}
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpCheckingBulkCreate for Equipment(%s) return error")
			% m_equipment.id;
			while(m_devicesCreated.size())
			{
				flushIODevice(m_devicesCreated.front(),DEVIO_OK);
				m_devicesCreated.pop_front();	
			}
			AckRequestWithError( DEVIO_BAD_PARAMETERS );
			return Failed;
		}
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpCheckingBulkCreate for Equipment(%s) return not JSON")
			% m_equipment.id;
		AckRequestWithError( DEVIO_MAX_ECHANGES );
		return Failed;
	}
}

Action::Result ActionDiscovery::GetCallbacksList()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::GetCallbacksList for Equipment(%s) get callbacks list for devicetype(id:%s)")
		% m_equipment.id %  m_deviceTypeId.c_str();
	std::string url = "device-types/";
	url += m_deviceTypeId + "/callbacks";
	return startSubAction( new ActionHttpGet(m_equipment, url), this, &ActionDiscovery::subActionHttpcallbacksListForDelete);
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
	return (subAction.httpStatus()==204)? Completed:Failed;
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
	if( httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpcallbacksListForDelete for Equipment(%s) return %d")
			% m_equipment.id % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	if( subAction.responseValue().type() == json_spirit::obj_type )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpcallbacksListForDelete OK for Equipment(%s)")
			% m_equipment.id ;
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
				DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpcallbacksListForDelete for Equipment(%s) find DATA callback(id:%s) for remove")
					% m_equipment.id % id;
				m_callbacksToDelete.push_back(id);
			}
		}
		if(m_callbacksToDelete.size())
			return DeleteCallback();
		else if(Interface::global().callBackService() > 0)
			return CreateDataAdvancedCallBack();
		else
			return CreateCallBack();
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpcallbacksListForDelete for Equipment(%s) return not JSON")
			% m_equipment.id;
		AckRequestWithError( DEVIO_MAX_ECHANGES );
		return Failed;
	}
}

Action::Result ActionDiscovery::DeleteCallback()
{
	std::string id = m_callbacksToDelete.front();
	m_callbacksToDelete.pop_front();
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::DeleteCallback for Equipment(%s) try to delete callback(id:%s)")
			% m_equipment.id %  id;

	std::string url = "device-types/";
	url += m_deviceTypeId + "/callbacks/" + id;

	return startSubAction( new ActionHttpDelete(m_equipment, url), this, &ActionDiscovery::subActionHttpcallbackDelete);
}

Action::Result  ActionDiscovery::CreateDataAdvancedCallBack()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::CreateDataAdvancedCallBack for Equipment(%s) devicetype(id:%s)")
			% m_equipment.id %  m_deviceTypeId.c_str();

	json_spirit::mObject callBack;
	callBack["channel"] = "URL";
	callBack["callbackType"] = 1;	//service
	callBack["callbackSubtype"] = 6; //DATA_ADVANCED
	std::string url = Interface::global().backUrl();
	if(url.c_str()[url.size()-1] != '/')
		url += '/';
	url += "UPLINK";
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
	json_spirit::mArray decoder;
	std::list<std::string> devicesforCallback = m_devicesforCallback;
	while(devicesforCallback.size())
	{
		ideviceTypeInfo id = m_deviceTypeInfo.find(devicesforCallback.front());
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
		devicesforCallback.pop_front();
	}
	bodyTemplate["decoders"] = decoder;

	bodyTemplate["lqi"] = "{lqi}";
	bodyTemplate["seqNumber"] = "{seqNumber}";
	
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
	if(apikey.size())
	{
		json_spirit::mObject ApiKey;
		ApiKey["API-KEY"] = apikey;
		callBack["headers"] = ApiKey;
	}
	std::string Query = "device-types/";
	Query += m_deviceTypeId + "/callbacks";
	return startSubAction( new ActionHttpPost(m_equipment,Query,callBack), this, &ActionDiscovery::subActionHttpDataAdvancedcallbackCreation);
}
Action::Result  ActionDiscovery::CreateCallBack()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::CreateCallBack for Equipment(%s) devicetype(id:%s)")
			% m_equipment.id %  m_deviceTypeId.c_str();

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

	if (Interface::global().callBackData() > 0)
		bodyTemplate["rssi"] = "{rssi}";

	if(m_callbackType == "BIDIR")
		bodyTemplate["ack"] = "{ack}";
	json_spirit::mArray decoder;
	std::list<std::string> devicesforCallback = m_devicesforCallback;
	while(devicesforCallback.size())
	{
		ideviceTypeInfo id = m_deviceTypeInfo.find(devicesforCallback.front());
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
		devicesforCallback.pop_front();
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
	std::string Query = "device-types/";
	Query += m_deviceTypeId + "/callbacks";
	return startSubAction( new ActionHttpPost(m_equipment,Query,callBack), this, &ActionDiscovery::subActionHttpcallbackCreation);
}

Action::Result  ActionDiscovery::CreateDownAckCallBack()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::CreateDownAckCallBack for Equipment(%s) devicetype(id:%s)")
			% m_equipment.id %  m_deviceTypeId.c_str();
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
	bodyTemplateAck["infoCode"] = "{infoCode}";
	bodyTemplateAck["infoMessage"] = "{infoMessage}";
	bodyTemplateAck["downlinkAck"] = "{downlinkAck}";
	bodyTemplateAck["downlinkOverusage"] = "{downlinkOverusage}";
	std::string strbodyTemplate2 = json_spirit::write_string( (const json_spirit::mValue &) bodyTemplateAck );
	callBackAck["bodyTemplate"] = strbodyTemplate2.c_str();
	callBackAck["contentType"] = "application/json";
	std::string apikey = Interface::global().getApiKey();
	if(apikey.size())
	{
		json_spirit::mObject ApiKey;
		ApiKey["API-KEY"] = apikey;
		callBackAck["headers"] = ApiKey;
	}
	std::string Query = "device-types/";
	Query += m_deviceTypeId + "/callbacks";
	return startSubAction( new ActionHttpPost(m_equipment,Query,callBackAck), this, &ActionDiscovery::subActionHttpDownAckCallBackCreation);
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
	if( httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpcallbackDelete for Equipment(%s) return %d")
			% m_equipment.id % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpcallbackDelete OK for Equipment(%s)")
			% m_equipment.id ;
	if(m_callbacksToDelete.size())
		return DeleteCallback();
	else if(Interface::global().callBackService() > 0)
			return CreateDataAdvancedCallBack();
		else
			return CreateCallBack();

}

Action::Result ActionDiscovery::subActionHttpDataAdvancedcallbackCreation(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpDataAdvancedcallbackCreation for Equipment(%s) Failed")
			% m_equipment.id;
		AckRequestWithFailed();
		return Failed;
	}
	if( httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpDataAdvancedcallbackCreation for Equipment(%s) return %d")
			% m_equipment.id % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	if( subAction.responseValue().type() == json_spirit::obj_type )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpDataAdvancedcallbackCreation OK for Equipment(%s)")
			% m_equipment.id ;
		json_spirit::mObject response = subAction.responseValue().get_obj();

		if(m_callbackType == "BIDIR")
			return CreateCallBack();
		AckRequestWithError( DEVIO_OK);
		return Completed;
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpDataAdvancedcallbackCreation for Equipment(%s) return not JSON")
			% m_equipment.id;
		AckRequestWithError( DEVIO_MAX_ECHANGES );
		return Failed;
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
	if( httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpcallbackCreation for Equipment(%s) return %d")
			% m_equipment.id % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	if( subAction.responseValue().type() == json_spirit::obj_type )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpcallbackCreation OK for Equipment(%s)")
			% m_equipment.id ;
		json_spirit::mObject response = subAction.responseValue().get_obj();
		m_callBackId = response["id"].get_str();
		if(m_callbackType == "BIDIR")
			return SelectDownLinkCallBack();
		AckRequestWithError( DEVIO_OK);
		return Completed;
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpcallbacksListForDelete for Equipment(%s) return not JSON")
			% m_equipment.id;
		AckRequestWithError( DEVIO_MAX_ECHANGES );
		return Failed;
	}
}

Action::Result ActionDiscovery::SelectDownLinkCallBack()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::SelectDownLinkCallBack for Equipment(%s) id:%s callbackid:%s")
			% m_equipment.id % m_deviceTypeId % m_callBackId;

	std::string url = "device-types/";
	url += m_deviceTypeId + "/callbacks/" + m_callBackId +"/downlink";
	json_spirit::mObject vide;
	return startSubAction( new ActionHttpPut(m_equipment, url,vide), this, &ActionDiscovery::subActionHttpDownLinkSelection);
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
	if( httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpDownLinkSelection for Equipment(%s) return %d")
			% m_equipment.id % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpDownLinkSelection OK for Equipment(%s)")
			% m_equipment.id ;
	return CreateDownAckCallBack();
}

Action::Result ActionDiscovery::subActionHttpDownAckCallBackCreation(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpDownAckCallBackCreation for Equipment(%s) Failed")
			% m_equipment.id;
		AckRequestWithFailed();
		return Failed;
	}
	if( httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionDiscovery::subActionHttpDownAckCallBackCreation for Equipment(%s) return %d")
			% m_equipment.id % subAction.httpStatus();
		AckRequestWithHttpError(subAction.httpStatus());
		return Failed;
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDiscovery::subActionHttpDownAckCallBackCreation OK for Equipment(%s)")
			% m_equipment.id ;
	AckRequestWithError( DEVIO_OK);
	return Completed;
}

} }
