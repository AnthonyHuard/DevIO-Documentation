//----------------------------------------------------------------------------|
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

#ifdef _MSC_VER
	#pragma warning( disable : 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "Equipment.h"
#include "ActionReadHistorical.h"
#include "Interface.h"
#include "Action.h"
namespace DevIO { namespace QowisioIE 
{

ActionReadHistorical::ActionReadHistorical(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest)
	: Action( equipment )
	, m_historicalRequest( historicalRequest )
	, m_historicalHandle(0)
	, m_index(0)
	, m_numberOfHistoricalRecord( 0 )
	, m_totalmesures(0)
	, m_blocAddress("")
	, m_fullAddress("")
	, m_recordNbr(0)
	, m_udcnxReadHisto(false)
{
}

std::string ActionReadHistorical::traceName() const
{
	return "reading historical";
}

void ActionReadHistorical::clean()
{
	Action::clean();
	setState( m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION );
}

ActionReadHistorical::~ActionReadHistorical()
{
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nActionReadHistorical::~ActionReadHistorical" );
	
	if ( m_historicalHandle )
	{
		DevIOStopHistoricalRecord( m_historicalHandle, m_historicalRequest->usState );
	}

	// Deconnexion de l'équipement
	if( m_udcnxReadHisto)
	{
		m_equipment.unsollicitedDisconnect();
	}
}
Action::Result ActionReadHistorical::startHistoSubAction()
{
	if(!tokenizeItemAddress(std::string((char*)m_historicalRequest->sObject[m_index].aucAddress), m_blocAddress, m_fullAddress))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad Data Address") % m_equipment.id;
		setState( DEVIO_BAD_PARAMETERS );
		return Failed;
	}

	Interface::global().parameters[ Interface::ParamDataValueName ]
	.in( m_fullAddress.c_str() )
	.getValue( m_valueName );

	boost::regex re("(-[A-Z]* ?[A-Za-z_]*)");
	boost::smatch result;
	while(boost::regex_search(m_fullAddress, result, re ))
	{
		size_t found = m_fullAddress.find(result.str());
		m_fullAddress.erase(found,result.str().length());
	}

	m_fullAddress.erase(m_fullAddress.find_last_not_of(" ") +1);
	std::string Date; // date (TimeStamp) de l'échantillion le plus récent dans le context
	if (strlen(m_historicalRequest->sHistorical.achIEContext))
		Date = m_historicalRequest->sHistorical.achIEContext;

	std::stringstream url;
	bool AllMesures = false;
	url << Interface::global().baseUrl() + "measures/" + m_eqAdr + "." + m_fullAddress + "/";

	if ( Interface::global().defaultMaxDay() != 0 )
	{
		if ( Date.length() )
			url << Date + "/0";
		else
		{
			time_t ulTime = time(NULL); 
			ulTime -= Interface::global().defaultMaxDay() * 24 * 3600;

			std::ostringstream ss;
			ss.imbue(std::locale::classic());
			ss << ulTime;
			url << ss.str() + "/0";
		}
	}
	else
	{
		if ( Date.length() )
			url << Date + "/0";
		else
			AllMesures = true;
	}

	if(m_recordNbr !=0)
	{
		if(AllMesures)
		{ 
			url << "0/0";
		}
		url << "/";
		url << m_recordNbr;
	}

	return startSubAction(new ActionHttpGet(m_equipment, url.str(),m_equipment.getToken()), this, &ActionReadHistorical::subActionHttpGetCompleted);
}
Action::Result ActionReadHistorical::start()
{
	if ( !checkEquipmentConnected() )
	{
		setState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if ( m_historicalRequest->usNumberOfData == 0 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): No Data") % m_equipment.id;
		setState( DEVIO_BAD_PARAMETERS );
		return Failed;
	}
	//L'adresse de l'équipement.
	m_eqAdr = (PSZ)m_historicalRequest->aucEquipmentAddress;
	//le nombre total d’échantillons à récupérer(By default all).
	m_recordNbr = Interface::global().recordNumber();

	USHORT usErreur = DevIOStartHistoricalRecord( m_historicalRequest.data(), &m_historicalHandle);
	if(usErreur == DEVIO_OK)
	{
		return startHistoSubAction();
	}
	
	setState( usErreur );
	return Failed;
}
Action::Result ActionReadHistorical::subActionHttpGetCompleted(Result subActionResult, ActionHttp & subAction)
{
	if (subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadHistorical::subActionHttpGetCompleted HTTP Fail") % m_equipment.id;
		setState(DEVIO_NO_OK);
		m_udcnxReadHisto = true;
		return Failed;
	}

	if (subAction.httpStatus() != 200 )
	{
		setState(httpStatusToDevioStatus(subAction.httpStatus()));
		m_udcnxReadHisto = true;
		return Failed;
	}

	if(subAction.responseValue().type() != json_spirit::array_type )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadHistorical::subAction.responseValue() not a JSON") % m_equipment.id;
		setState(DEVIO_NO_OK);
		m_udcnxReadHisto = true;
		return Failed;
	}

	json_spirit::mArray objArray = subAction.responseValue().get_array();
	if (objArray.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s): JSON Object null") % m_equipment.id;
		setState(DEVIO_OK);
		m_index++;
		if(m_index < m_historicalRequest->usNumberOfData)
			return startHistoSubAction();
		else
			return Completed;
	}
	std::string mesure,timstamp;
	unsigned long m_mesuresnumber = 0;
	for(unsigned int i=0;i<objArray.size();i++)
	{
		m_mesuresnumber++;
		if(m_recordNbr !=0)
			m_totalmesures++;

		json_spirit::mObject mesuresObj = objArray[i].get_obj();
		json_spirit::mObject::const_iterator itMesures = mesuresObj.find(m_valueName);
		if (itMesures != mesuresObj.end())
		{
			mesure = itMesures->second.get_str();
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadHistorical::subActionHttpGetCompleted Invalid Value Name") % m_equipment.id;
			setState(DEVIO_BAD_CONFIG);
			m_udcnxReadHisto = true;
			return Failed;
		}

		itMesures = mesuresObj.find("timestamplog");
		if(itMesures != mesuresObj.end())
			timstamp = itMesures->second.get_str();

		size_t found = timstamp.find(TMP_SEPARATOR);
		if( found != std::string::npos )
			timstamp	= timstamp.erase(found);

		m_Mesures[timstamp]			= mesure;
		m_LastTimstamp[NXTMP]		= timstamp;
	}

	if(m_recordNbr !=0 && m_totalmesures < m_recordNbr && m_mesuresnumber == 1000)
	{
		unsigned long dif = m_recordNbr - m_totalmesures;
		std::stringstream url;
		url << Interface::global().baseUrl() + "measures/" + m_eqAdr + "." + m_fullAddress + "/0/" + m_LastTimstamp[NXTMP] +"/";
		url << dif;
		return startSubAction(new ActionHttpGet(m_equipment, url.str(),m_equipment.getToken()), this, &ActionReadHistorical::subActionHttpGetCompleted);
	}

	if(m_recordNbr == 0 && m_mesuresnumber == 1000)
	{
		std::stringstream url;
		url << Interface::global().baseUrl() + "measures/" + m_eqAdr + "." + m_fullAddress + "/0/" + m_LastTimstamp[NXTMP];
		return startSubAction(new ActionHttpGet(m_equipment, url.str(),m_equipment.getToken()), this, &ActionReadHistorical::subActionHttpGetCompleted);
	}

	if(!recordMesures(m_index,m_fullAddress))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Cannot Create recordMesures !!") % m_equipment.id;
		m_udcnxReadHisto = true;
		return Failed;
	}

	m_Mesures.clear();
	m_index++;
	m_totalmesures = 0 ;
	if(m_index < m_historicalRequest->usNumberOfData)
	{
		return startHistoSubAction();
	}
	
	if(m_index == m_historicalRequest->usNumberOfData && m_lastValues.size()!=0)
	{
		//unsolicitedRead du dernier historique
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s): Start unsolicitedRead") % m_equipment.id;
		unsolicitedReadData(m_lastValues);
	}

	setState(DEVIO_OK);
	return Completed;
}
bool ActionReadHistorical::recordMesures(int index,std::string dataAdress)
{
	std::string blocAddress,fullAddress;
	if(!tokenizeItemAddress(std::string((char*)m_historicalRequest->sObject[m_index].aucAddress), blocAddress, fullAddress))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad Data Address") % m_equipment.id;
		setState( DEVIO_BAD_PARAMETERS );
		return false;
	}

	_DEVIO_HISTO_RECORD sRecord;
	memset(&sRecord, 0, sizeof(sRecord));
	sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;	
	std::map<std::string,std::string> lastHistoTime;

	strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), blocAddress.c_str());
	strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), fullAddress.c_str());
	sRecord.usObjectType = m_historicalRequest->sObject[index].usType;

	for( std::map<std::string,std::string>::iterator it= m_Mesures.begin(); it!=m_Mesures.end(); ++it)
	{
		unsigned long HistoDate;
		if( StringToValue<unsigned long>(it->first.c_str(), HistoDate))
			sRecord.sTime.ulTimeT = HistoDate;
		else
			return false;

		DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(sRecord.usObjectType), sRecord.sValue);
		sRecord.usState = devioValue << it->second;

		if( DevIOSetHistoricalRecord( m_historicalHandle, sRecord ) == DEVIO_OK )
		{
			m_numberOfHistoricalRecord++;
			
			m_lastValues[dataAdress].usState			= sRecord.usState;	
			m_lastValues[dataAdress].sValue				= sRecord.sValue;
			m_lastValues[dataAdress].sTime.ulTimeT		= sRecord.sTime.ulTimeT;
			m_lastValues[dataAdress].usType				= sRecord.usObjectType;
			
			lastHistoTime[LSTMP] = it->first;
		}
		else
		{
			return false;
		}
	}

	if(!m_lastValues.empty())
	{
		m_historicalRequest->sObject[index].sValue			= m_lastValues[dataAdress].sValue;
		m_historicalRequest->sObject[index].sTime.ulTimeT	= m_lastValues[dataAdress].sTime.ulTimeT;
		m_historicalRequest->sObject[index].usState			= m_lastValues[dataAdress].usState;
		
		unsigned long tsmp;
		if( StringToValue<unsigned long>(lastHistoTime[LSTMP].c_str(), tsmp) )
			tsmp = tsmp + 1;
		else
			return false;

		strcpy(m_historicalRequest->sHistorical.achIEContext,ValueToString<unsigned long>(tsmp).c_str());
	}
	// termine: positionnement statut sur le nb d' enregistrements envoyes
	if( m_numberOfHistoricalRecord )
	{
		setState( DEVIO_OK );
	}
	else
	{
		setState( DEVIO_NO_DATA);
	}
	return true;
}
void ActionReadHistorical::unsolicitedReadData(std::map<std::string,LastValues> UMesures)
{
	PDEVIO_SRV_READ pSrvRead;
	size_t usLen = 0;

	usLen = sizeof(DEVIO_SRV_READ) + (UMesures.size() - 1) * sizeof( DEVIO_SRV_OBJECT );

	pSrvRead = (PDEVIO_SRV_READ)DevIOMemAlloc(usLen);
	memset(pSrvRead,0,usLen);
			
	pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
	pSrvRead->hEquipmentHandle						= DEVIO_NO_HANDLE;
	pSrvRead->hBlocHandle							= DEVIO_NO_HANDLE;
	pSrvRead->sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
	pSrvRead->usBlocTypeIO							= DEVIO_INPUT_OUTPUT;
	pSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;
	pSrvRead->usNumberOfData						= static_cast<USHORT>(UMesures.size());
	
	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), reinterpret_cast<char*>(m_historicalRequest->aucEquipmentAddress));

	for(DEVIO_OBJECT_NUMBER i=0; i < m_historicalRequest->usNumberOfData; i++)
	{
		std::string blocAddress,fullAddress;	
		if(!tokenizeItemAddress(std::string((char*)m_historicalRequest->sObject[i].aucAddress), blocAddress, fullAddress))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad Data Address") % m_equipment.id;
			setState( DEVIO_BAD_PARAMETERS );
			return;
		}
		boost::regex re("(-[A-Z]* ?[A-Za-z_]*)");
		boost::smatch result;
		while(boost::regex_search(fullAddress, result, re ))
		{
			size_t found = fullAddress.find(result.str());
			fullAddress.erase(found,result.str().length());
		}

		fullAddress.erase(fullAddress.find_last_not_of(" ") +1);

		strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), blocAddress.c_str());
		strcpy(reinterpret_cast<char*>(pSrvRead->sObject[i].aucAddress), fullAddress.c_str());
		for( std::map<std::string,LastValues>::iterator it= UMesures.begin(); it!=UMesures.end(); ++it)
		{
			if(it->first == fullAddress)
			{
				pSrvRead->sObject[i].usTypeIO			= DEVIO_INPUT;
				pSrvRead->sObject[i].usType				= it->second.usType;
				pSrvRead->sObject[i].sValue				= it->second.sValue;
				pSrvRead->sObject[i].sTime.ulTimeT		= DevIOTime::now().ulTimeT;
			}
		}
	}

	DevIOReqSendL( (char*)Interface::global().serverName().c_str(),
				DEVIO_RID_UNSOLLICITED_READ,
				pSrvRead,
				usLen,
				DEVIO_PRIORITY_MIDLE_HIGHT);

	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead);
}
bool ActionReadHistorical::tokenizeItemAddress(const std::string & address, std::string & blocAddress, std::string & fullAddress)
{
	// address contient [<adresse du bloc>][<adresse de l'item>]
	size_t blocAddressBegin = address.find('[');
	if ( blocAddressBegin == std::string::npos ) return false;

	size_t blocAddressEnd = address.find(']', blocAddressBegin);
	if ( blocAddressEnd == std::string::npos ) return false;

	blocAddressBegin++;
	blocAddress = address.substr(blocAddressBegin, blocAddressEnd - blocAddressBegin);

	size_t itemAddressBegin = address.find('[', blocAddressEnd);
	if ( itemAddressBegin == std::string::npos ) return false;

	size_t itemAddressEnd = address.find(']', itemAddressBegin);
	if ( itemAddressEnd == std::string::npos ) return false;

	itemAddressBegin++;
	fullAddress = address.substr(itemAddressBegin, itemAddressEnd - itemAddressBegin);

	return true;
}
void ActionReadHistorical::setState(USHORT usState)
{
	m_historicalRequest->usState = usState;
	m_historicalRequest->sTime = DevIOTime::now();
}
} }
