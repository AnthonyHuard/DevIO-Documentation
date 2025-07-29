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
//----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251)
#endif

#include "stdafx.h"
#include "Equipment.h"
#include "Action.h"
#include "ActionReadHistorical.h"

namespace DevIO { namespace GeneriqueIE {

ActionReadHistorical::ActionReadHistorical(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest)
	: Action( equipment )
	, m_historicalRequest( historicalRequest )
	, m_ackFile(true)
	, m_numberofRecord(0)
	, m_historicalHandle(0)
{
}
ActionReadHistorical::~ActionReadHistorical()
{
}
void ActionReadHistorical::clean()
{
	Action::clean();
	setState( m_equipment.connected() ? DEVIO_NO_OK : DEVIO_NO_BD_REFRESH );
}
std::string ActionReadHistorical::traceName() const
{
	if(_stricmp (Interface::global().mode().c_str(),"ATLANTICV2") == 0)
		return "reading historical";
	else
		return "reading data file";
}
bool tokenizeItemAddress(const std::string & address, std::string & blocAddress, std::string & fullAddress)
{
	// address contient [<adresse du bloc>][<adresse de l'item>]
	// Exemple: [BlocSensorOne][DataAdress] ===>  blocAddress = BlocSensorOne; fullAddress = DataAdress;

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
Action::Result ActionReadHistorical::start()
{
	if ( !checkEquipmentConnected() )
	{
		setState( DEVIO_NO_BD_REFRESH );
		return Failed;
	}

	if ( m_historicalRequest->usNumberOfData == 0 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionReadHistorical Equipment(%s): No Data Historical request") % m_equipment.id;
		setState( DEVIO_BAD_PARAMETERS );
		return Failed;
	}

	if(_stricmp (Interface::global().mode().c_str(),"ATLANTICV2") == 0)
		return readHistorical();
	else
	{
		historicalContext();
		return readFile();
	}
	return Completed;	
}
Action::Result ActionReadHistorical::readFile()
{
	if(m_equipment.filedata().size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n ActionReadHistorical Equipment(%s): No file received") % m_equipment.id;
		setState( DEVIO_NO_BD_REFRESH );
		return Completed;
	}

	std::string blocAddress;
	std::string dataAddress;
	HistoricalAddrMap historicalAddress;
	for( int i = 0; i < m_historicalRequest->usNumberOfData; i++ )
	{
		DEVIO_SRV_OBJECT& object = m_historicalRequest->sObject[i];
		if(!tokenizeItemAddress((PSZ)m_historicalRequest->sObject[i].aucAddress, blocAddress, dataAddress) ) 
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionReadHistorical Equipment(%s): Bad Data Address %s") 
				% m_equipment.id 
				% (PSZ) m_historicalRequest->sObject[i].aucAddress ;
			setState( DEVIO_BAD_PARAMETERS );
			return Failed;
		}
		historicalAddress.insert(historicalAddrMapPair(dataAddress,i));
	}
	DevIOStartHistoricalRecord( m_historicalRequest.data(), &m_historicalHandle);
	
	while(m_equipment.filedata().size())
	{
		Equipment::s_LINE_DATA sample = m_equipment.filedata().front();
		m_equipment.filedata().pop_front();
		itHistoricalAddrMap it = historicalAddress.find(sample.sensorId);
		if(it != historicalAddress.end())
		{
			std::string blocAddress;
			std::string dataAddress;
			_DEVIO_HISTO_RECORD sRecord;
			tokenizeItemAddress((PSZ)m_historicalRequest->sObject[it->second].aucAddress, blocAddress, dataAddress); 
			memset(&sRecord, 0, sizeof(sRecord));
			sRecord.usRecordType = strstr((PSZ)m_historicalRequest->sObject[it->second].aucParameters,"-ALARM")? HISTO_RECORD_TYPE_ALARM:HISTO_RECORD_TYPE_MEASURE_STATE;
			strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), blocAddress.c_str());
			strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), dataAddress.c_str());
			sRecord.usObjectType = m_historicalRequest->sObject[it->second].usType;
			sRecord.usState = DEVIO_NO_OK;
			if(stringtoDevioDate(sample.timestamp,&sRecord.sTime))
			{
				if(DevIOTime(sRecord.sTime) > m_lastRecordInCtx)
				{
					DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(sRecord.usObjectType), sRecord.sValue);
					sRecord.usState = devioValue << sample.value;
					if(sRecord.usState == DEVIO_OK)
					{
						DevIOSetHistoricalRecord( m_historicalHandle, sRecord );
						m_numberofRecord++;
						m_saveLastRecord = sRecord.sTime;
						m_historicalRequest->sObject[it->second].sValue = sRecord.sValue;
						m_historicalRequest->sObject[it->second].sTime = sRecord.sTime;
						m_historicalRequest->sObject[it->second].usState = sRecord.usState;
						m_lastValue.insert(it->second);
					}
					else
					{
						DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionReadHistorical Equipment(%s): record(%s;%s;%s;%s) bad value")
							% m_equipment.id
							% sample.deviceId
							% sample.sensorId
							% sample.value
							% sample.timestamp ;
						m_ackFile = false;
					}
				}
				else
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n ActionReadHistorical Equipment(%s): old record(%s;%s;%s;%s) ")
							% m_equipment.id
							% sample.deviceId
							% sample.sensorId
							% sample.value
							% sample.timestamp ;
				}
			}
			else
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionReadHistorical Equipment(%s): record(%s;%s;%s;%s) bad time format")
							% m_equipment.id
							% sample.deviceId
							% sample.sensorId
							% sample.value
							% sample.timestamp ;
				m_ackFile = false;
			}
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n ActionReadHistorical Equipment(%s): record(%s;%s;%s;%s) sensorId not found in historical")
							% m_equipment.id
							% sample.deviceId
							% sample.sensorId
							% sample.value
							% sample.timestamp ;
		}
	}

	return ack();
}
Action::Result ActionReadHistorical::ack()
{
	Action::Result ret=Completed; 
	Interface::ideviceService it = Interface::global().m_deviceServiceMap.find( m_equipment.id.equipmentAddress);
	if(it != Interface::global().m_deviceServiceMap.end())
	{
		std::string url = it->second.url;
		std::string httpMethod = it->second.httpMethod;
		std::string contentType = it->second.contentType;
		std::string bodytemplate = it->second.bodytemplate;

		if(httpMethod =="POST")
		{
			replace(bodytemplate, "{sensor}", "101");
			replace(bodytemplate, "{value}", (m_ackFile?"1":"0"));
			return startSubAction( new ActionHttpPost(m_equipment,url,bodytemplate,contentType), this, &ActionReadHistorical::subActionHttpGetPostCompleted);
		}
		else if(httpMethod =="GET")
		{
			replace(url, "{sensor}", "101");
			replace(url, "{value}", m_ackFile?"1":"0");
			return startSubAction(new ActionHttpGet(m_equipment, url,contentType), this, &ActionReadHistorical::subActionHttpGetPostCompleted);
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionReadHistorical Equipment(%s): Bad httpMethod %s") % m_equipment.id  %httpMethod;
			setState( DEVIO_BAD_PARAMETERS );
			ret = Failed;
		}
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionReadHistorical Equipment(%s): callback not found ") % m_equipment.id ;
		ret = Failed;
	}

	if(m_ackFile)
		setState( m_numberofRecord? DEVIO_OK: DEVIO_NO_DATA);
	else
		setState(DEVIO_BAD_OBJECT);
	return ret;
}
Action::Result ActionReadHistorical::subActionHttpGetPostCompleted(Result subActionResult, ActionHttp & subAction)
{
	Action::Result ret =  Completed; 
	if( subActionResult == Failed  || subAction.httpStatus() != 200 )
		ret = Failed;
	
	if(m_ackFile)
		setState( m_numberofRecord? DEVIO_OK: DEVIO_NO_DATA);
	else
		setState(DEVIO_BAD_OBJECT);

	return ret;
}
Action::Result ActionReadHistorical::readHistorical()
{
	if(m_equipment.historicaldata().size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n ActionReadHistorical Equipment(%s): No historical data received") % m_equipment.id;
		setState( DEVIO_NO_BD_REFRESH );
		return Completed;
	}

	std::string blocAddress;
	std::string dataAddress;
	HistoricalAddrMap historicalAddress;
	for( int i = 0; i < m_historicalRequest->usNumberOfData; i++ )
	{
		DEVIO_SRV_OBJECT& object = m_historicalRequest->sObject[i];
		if(!tokenizeItemAddress((PSZ)m_historicalRequest->sObject[i].aucAddress, blocAddress, dataAddress) ) 
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionReadHistorical Equipment(%s): Bad Data Address %s") 
				% m_equipment.id 
				% (PSZ) m_historicalRequest->sObject[i].aucAddress ;	
			setState( DEVIO_BAD_PARAMETERS );
			return Failed;
		}
		historicalAddress.insert(historicalAddrMapPair(dataAddress,i));
	}
	DevIOStartHistoricalRecord( m_historicalRequest.data(), &m_historicalHandle);

	while(m_equipment.historicaldata().size())
	{
		Equipment::s_LINE_DATA sample = m_equipment.historicaldata().front();
		m_equipment.historicaldata().pop_front();
		itHistoricalAddrMap it = historicalAddress.find(sample.sensorId);
		if(it == historicalAddress.end())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n ActionReadHistorical Equipment(%s): record(%s;%s;%s;%s) sensorId not found in historical")
							% m_equipment.id
							% sample.deviceId
							% sample.sensorId
							% sample.value
							% sample.timestamp ;
			continue;
		}

		std::string blocAddress;
		std::string dataAddress;
		_DEVIO_HISTO_RECORD sRecord;
		tokenizeItemAddress((PSZ)m_historicalRequest->sObject[it->second].aucAddress, blocAddress, dataAddress); 
		memset(&sRecord, 0, sizeof(sRecord));
		sRecord.usRecordType = strstr((PSZ)m_historicalRequest->sObject[it->second].aucParameters,"-ALARM")? HISTO_RECORD_TYPE_ALARM:HISTO_RECORD_TYPE_MEASURE_STATE;
		strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), blocAddress.c_str());
		strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), dataAddress.c_str());
		sRecord.usObjectType = m_historicalRequest->sObject[it->second].usType;
		sRecord.usState = DEVIO_NO_OK;
		if(!stringtoDevioDate(sample.timestamp,&sRecord.sTime))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionReadHistorical Equipment(%s): record(%s;%s;%s;%s) bad time format")
							% m_equipment.id
							% sample.deviceId
							% sample.sensorId
							% sample.value
							% sample.timestamp ;
			continue;
		}
		
		DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(sRecord.usObjectType), sRecord.sValue);
		if(boost::regex_match(sample.value, boost::regex("^[+|-]?[0-9]+(\\.[0-9]+)?([e|E][-|+]?[0-9]+)?")))
			sRecord.usState = devioValue << sample.value;
		else if(!_stricmp(sample.value.c_str(), "NaN"))
			sRecord.usState = devioValue << std::numeric_limits<double>::quiet_NaN();
		else if(!_stricmp(sample.value.c_str(), "INF"))
			sRecord.usState = devioValue << std::numeric_limits<double>::infinity();
		else if(!_stricmp(sample.value.c_str(), "-INF"))
			sRecord.usState = devioValue << std::numeric_limits<double>::infinity() * -1;
		else
		{
			int index = Interface::global().findAtlanticString(sample.value);
			if(index == -1)
				continue;
			else
				sRecord.usState = devioValue << index;	
		}
				
		if(sRecord.usState != DEVIO_OK)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionReadHistorical Equipment(%s): record(%s;%s;%s;%s) bad value")
				% m_equipment.id
				% sample.deviceId
				% sample.sensorId
				% sample.value
				% sample.timestamp;
			continue;
		}
			
		DevIOSetHistoricalRecord( m_historicalHandle, sRecord );
		m_numberofRecord++;
		m_historicalRequest->sObject[it->second].sValue = sRecord.sValue;
		m_historicalRequest->sObject[it->second].sTime = sRecord.sTime;
		m_historicalRequest->sObject[it->second].usState = sRecord.usState;
		m_lastValue.insert(it->second);	
	}

	setState( m_numberofRecord? DEVIO_OK: DEVIO_NO_DATA);
	return Completed;
}
bool ActionReadHistorical::stringtoDevioDate(std::string horo,_DEVIO_TIME *pTime)
{
	const boost::regex itemDatetime("([0-9]{4})-([0-9]{2})-([0-9]{2})T([0-9]{2}):([0-9]{2}):([0-9]{2})");
	const boost::regex itemDatetimeMs("([0-9]{4})-([0-9]{2})-([0-9]{2})T([0-9]{2}):([0-9]{2}):([0-9]{2}).([0-9]{3})");
	boost::smatch what;
	boost::smatch what2;
	if(horo.size() == 10) // UNIX timestamp.
	{
		unsigned long ultimestamp;
		if( !StringToValue<unsigned long>(horo.c_str(), ultimestamp))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad time, format(UNIX timestamp)") % m_equipment.id;
			return false;
		}
			
		pTime->ulTimeT = ultimestamp;
		pTime->usMs = 0; // 0 milliseconde
		return true;
	}
	else if(horo.size() == 13)// Timestamp in milliseconds
	{
		unsigned long long ultimestamp;
		if( !StringToValue<unsigned long long>(horo.c_str(), ultimestamp))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad time, format(Timestamp in milliseconds)") % m_equipment.id;
			return false;
		}

		//1000 milliseconds in a second
		pTime->ulTimeT = ULONG(ultimestamp / 1000);
		pTime->usMs = USHORT(ultimestamp - 1000 * pTime->ulTimeT);
		return true;
	}	
	else if (boost::regex_search(horo, what, itemDatetime))
	{
		struct tm Tm;
		Tm.tm_year = atoi(what[1].str().c_str()) - 1900;
		Tm.tm_mon = atoi(what[2].str().c_str()) - 1;
		Tm.tm_mday = atoi(what[3].str().c_str());
		Tm.tm_hour = atoi(what[4].str().c_str());
		Tm.tm_min = atoi(what[5].str().c_str());
		Tm.tm_sec = atoi(what[6].str().c_str());
		Tm.tm_isdst = -1;
		pTime->ulTimeT = (ULONG) mktime(&Tm);
		pTime->usMs = 0;
		if(boost::regex_search(horo, what2, itemDatetimeMs))
			pTime->usMs = atoi(what2[7].str().c_str());
		return true;
	}
	return false;
}
void ActionReadHistorical::replace(std::string& str, const std::string& from, const std::string& to) 
{
	if(from.empty())
		return;
	size_t pos = 0;
	if((pos = str.find(from, pos)) != std::string::npos) 
		str.replace(pos, from.length(), to);
}
void ActionReadHistorical::sendLastValueRealTime()
{
	if(m_lastValue.size())
	{
		ULONG usLen = sizeof(DEVIO_SRV_READ) + (m_lastValue.size() - 1) * sizeof( DEVIO_SRV_OBJECT );
		PDEVIO_SRV_READ pSrvRead = (PDEVIO_SRV_READ)DevIOMemAlloc(usLen);
		memset(pSrvRead,0,usLen);
			
		pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
		pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
		pSrvRead->hEquipmentHandle						= DEVIO_UNSIGNIFIANT;
		pSrvRead->hBlocHandle							= DEVIO_UNSIGNIFIANT;
		pSrvRead->sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
		pSrvRead->usBlocTypeIO							= DEVIO_INPUT_OUTPUT;
		pSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;
		pSrvRead->usNumberOfData						= m_lastValue.size();
	
		strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), reinterpret_cast<char*>(m_historicalRequest->aucEquipmentAddress));
		int io=0;
		for (auto it = m_lastValue.begin(); it != m_lastValue.end(); ++it)
		{
			std::string blocAddress,dataAddress;	
			tokenizeItemAddress(std::string((char*)m_historicalRequest->sObject[*it].aucAddress), blocAddress, dataAddress);
			if(strlen((PSZ)pSrvRead->aucBlocAddress)==0)
				strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), blocAddress.c_str());
			strcpy(reinterpret_cast<char*>(pSrvRead->sObject[io].aucAddress), dataAddress.c_str());
			pSrvRead->sObject[io].usTypeIO = m_historicalRequest->sObject[*it].usTypeIO;
			pSrvRead->sObject[io].usState = DEVIO_OK;
			pSrvRead->sObject[io].usType = m_historicalRequest->sObject[*it].usType;
			pSrvRead->sObject[io].sValue = m_historicalRequest->sObject[*it].sValue;
			pSrvRead->sObject[io].sTime = m_historicalRequest->sObject[*it].sTime;
			io++;
		}
		DevIOReqSendL( (char*)Interface::global().serverName().c_str(),
				DEVIO_RID_UNSOLLICITED_READ,
				pSrvRead,
				usLen,
				DEVIO_PRIORITY_MIDLE_HIGHT);

		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead);
		DevIOMemFree( (PCHAR)pSrvRead );
	}
}
void ActionReadHistorical::setState(USHORT usState)
{
	if(usState == DEVIO_OK && _stricmp(Interface::global().mode().c_str(),"ATLANTICV2") != 0)
	{
		std::ostringstream oss;
		oss << m_saveLastRecord.ulTimeT << '.' << m_saveLastRecord.usMs;
		strcpy((char*)m_historicalRequest->sHistorical.achIEContext,oss.str().c_str());
	}

	if ( m_historicalHandle )
		DevIOStopHistoricalRecord( m_historicalHandle, usState );

	m_historicalRequest->usState = usState;
	m_historicalRequest->sTime = DevIOTime::now();
	sendLastValueRealTime();
}
void ActionReadHistorical::historicalContext() 
{
	m_lastRecordInCtx = DevIOTime(0,0);
	if (strlen(m_historicalRequest->sHistorical.achIEContext))
	{
		std::string sDate(m_historicalRequest->sHistorical.achIEContext);
		std::stringstream seconde;
		std::stringstream ms;	
		size_t point = sDate.find('.'); 
		if ( point != std::string::npos )
		{
			seconde << sDate.substr(0,point);
			point++;
			ms << sDate.substr(point);
			seconde >> m_lastRecordInCtx.ulTimeT; 
			ms >> m_lastRecordInCtx.usMs; 
		}
		else
		{
			seconde << sDate;
			seconde >> m_lastRecordInCtx.ulTimeT; 
			m_lastRecordInCtx.usMs = 0;
		}			
	}

	m_saveLastRecord = m_lastRecordInCtx;	
}
} }