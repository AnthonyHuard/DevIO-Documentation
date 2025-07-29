//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2012					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4251 )
#endif

#include "DevIOIEModbusActionHistorical.h"
#include "DevIOIEModbusEquipments.h"
#include "DevIOIEModbusInterface.h"
#include "DevIOCreateThread.h"
#include "DevIoKitTime.h"

#include <curl/curl.h>

#include <sstream>
#include <iomanip>
#include <boost/shared_ptr.hpp>

DevIOIEModbusActionHistorical::DevIOIEModbusActionHistorical(
		DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest,
		DevIOSharedPtr<DevIOIEModbusFtpTransfer> ft
	)
	: m_historicalRequest(historicalRequest)
	, m_active(FALSE)
	, m_ceh(0)
	, m_ftpTransfer(ft)
	, m_hasHeader(false)
	, m_separator(",")
	, m_decimal(".")
	, m_doPostDele(false)
	, m_doPostRename(false)
	, m_ftpPostInProgress(false)
	, m_ftpPostCommandList(0)
	, m_alarms(false)
	, m_equipment(0)
	, m_lastModbus( 0 )
{
	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n New historical action : <%s>", m_historicalRequest->sHeader.sPassport.sId.aucName);
}

DevIOIEModbusActionHistorical::~DevIOIEModbusActionHistorical()
{
	if (m_ceh != 0)
		m_ftpTransfer->removeFtpTransfer(m_ceh);

	if (m_ceh != 0)
	{
		curl_easy_cleanup(m_ceh);
		m_ceh = 0;
	}

	if (m_ftpPostCommandList != 0)
	{
		curl_slist_free_all(m_ftpPostCommandList);
		m_ftpPostCommandList = 0;
	}
}

BOOL DevIOIEModbusActionHistorical::active()
{
	return m_active;
}

VOID DevIOIEModbusActionHistorical::start(DevIOIEModbusEquipment & equipment)
{
	// Verifier que les conditions de lecture sont remplies
	if ( !equipment.connected() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment not connected");
		setAllDataState( DEVIO_MAX_ECHANGES );
		return;
	}

	if ( !equipment.ftpOk() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment not configured to support FTP Historicals");
		setAllDataState( DEVIO_BAD_CONFIG );
		return;
	}

	m_ftpAddress = equipment.ftpAddress();
	if ( m_ftpAddress.empty() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Invalid equipment call address. Only numerical IPV4 addresses are supported");
		setAllDataState( DEVIO_BAD_CONFIG );
		return;
	}

	for ( DEVIO_OBJECT_NUMBER i = 0; i < m_historicalRequest->usNumberOfData; ++i )
	{
		DEVIO_SRV_OBJECT &object = m_historicalRequest->sObject[ i ];
		std::string address = (PSZ)object.aucAddress;
		std::string::size_type p = address.find( '[' );
		if ( p == std::string::npos )
			continue;
		address.erase( 0, p+1 );

		p = address.find( "][" );
		if ( p == std::string::npos )
			continue;
		std::string block = address.substr( 0, p );
		address.erase( 0, p + 2 );

		p = address.find( "]" );
		if ( p == std::string::npos )
			continue;
		address.erase( p );

		LinkData data;
		data.index = i;
		data.block = block;
		m_linkMap.insert( std::make_pair( address, data ) );
	}

	m_alarms = DevIOIEModbusInterface::global()
		.parameters[ DevIOIEModbusInterface::ParamHistoAlarms ]
		.in( (PSZ)m_historicalRequest->aucParameters )
		.isSet();

	m_hasHeader = DevIOIEModbusInterface::global()
		.parameters[ DevIOIEModbusInterface::ParamHistoHasHeader ]
		.in( (PSZ)m_historicalRequest->aucParameters )
		.isSet();

	m_doPostDele = DevIOIEModbusInterface::global()
		.parameters[ DevIOIEModbusInterface::ParamHistoDoPostDele ]
		.in( (PSZ)m_historicalRequest->aucParameters )
		.isSet();

	DevIOParameter separatorParam =
		DevIOIEModbusInterface::global()
		.parameters[ DevIOIEModbusInterface::ParamHistoSeparator ]
		.in( (PSZ)m_historicalRequest->aucParameters );
	if (separatorParam.isSet())
	{
		separatorParam.getValue( m_separator );
	}

	DevIOParameter decimalParam =
		DevIOIEModbusInterface::global()
		.parameters[ DevIOIEModbusInterface::ParamHistoDecimal ]
		.in( (PSZ)m_historicalRequest->aucParameters );
	if (decimalParam.isSet())
	{
		decimalParam.getValue( m_decimal );
	}

	DevIOParameter renameToParam =
		DevIOIEModbusInterface::global()
		.parameters[ DevIOIEModbusInterface::ParamHistoRenameTo ]
		.in( (PSZ)m_historicalRequest->aucParameters );
	if (renameToParam.isSet())
	{
		m_doPostRename = renameToParam.getValue( m_renamePath );
	}
	else
	{
		m_doPostRename = false;
	}

	std::string context = m_historicalRequest->sHistorical.achIEContext;
	if (!context.empty())
		parseDatetime( context, m_context );


	std::string filePath = (PSZ)m_historicalRequest->sHistorical.aucDirFileEquipment;
	std::string::size_type p = filePath.rfind('/');
	if ( p != std::string::npos )
		m_currentDir = filePath.substr(0, p);

	m_ceh = curl_easy_init();

	if (DevIOIEModbusInterface::global().doScreen())
	{
		curl_easy_setopt( m_ceh, CURLOPT_VERBOSE, 1 );
		curl_easy_setopt( m_ceh, CURLOPT_DEBUGFUNCTION, &DevIOIEModbusActionHistorical::curlDebug_cb );
		curl_easy_setopt( m_ceh, CURLOPT_DEBUGDATA, this );
	}

	m_equipment = &equipment;

	curl_easy_setopt( m_ceh, CURLOPT_UPLOAD, 0 );
	std::ostringstream url;
	url << "ftp://" << m_ftpAddress << "/" << filePath;
	curl_easy_setopt( m_ceh, CURLOPT_URL, url.str().c_str() );
	curl_easy_setopt( m_ceh, CURLOPT_WILDCARDMATCH, 1L);
	curl_easy_setopt( m_ceh, CURLOPT_WRITEFUNCTION, &DevIOIEModbusActionHistorical::curlWrite_cb );
	curl_easy_setopt( m_ceh, CURLOPT_CHUNK_BGN_FUNCTION, &DevIOIEModbusActionHistorical::curlBeginChunk_cb);
	curl_easy_setopt( m_ceh, CURLOPT_CHUNK_END_FUNCTION, &DevIOIEModbusActionHistorical::curlEndChunk_cb);
	curl_easy_setopt( m_ceh, CURLOPT_WRITEDATA, this );
	curl_easy_setopt( m_ceh, CURLOPT_CHUNK_DATA, this );
	curl_easy_setopt( m_ceh, CURLOPT_TIMEOUT, 600 );

	if (DevIOIEModbusInterface::global().ftpForbidReuse())
	{
		DevIOScreenMsg(DEVIO_SCR_BLACK, "\n  curl_easy_setopt( m_ceh, CURLOPT_FORBID_REUSE, 1 )");
		curl_easy_setopt( m_ceh, CURLOPT_FORBID_REUSE, 1 );
	}

	if (DevIOIEModbusInterface::global().ftpUseFreshAlways() || (DevIOIEModbusInterface::global().ftpUseFreshOnFirst() && equipment.nbHistoInSession() == 0))
	{
		DevIOScreenMsg(DEVIO_SCR_BLACK, "\n  curl_easy_setopt( m_ceh, CURLOPT_FRESH_CONNECT, 1 )");
		curl_easy_setopt( m_ceh, CURLOPT_FRESH_CONNECT, 1 );
	}

	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Add new ftp transfer for : <%s>", m_historicalRequest->sHeader.sPassport.sId.aucName);
	if ( m_ftpTransfer->addNewFtpTransfer(m_ceh, m_historicalRequest) )
	{
		equipment.beginHisto();
		DevIOStartHistoricalRecord(m_historicalRequest.data(), &m_historicalHandle);
		m_active = TRUE;
	}
	else
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n curl_multi_perform returned %s", m_ftpTransfer->getLastError());
		setAllDataState( DEVIO_SYSTEM_ERROR );
		return;
	}
}

VOID DevIOIEModbusActionHistorical::processTimerEvent( DevIOIEModbusEquipment & equipment )
{
	sendModbusKeepAlive();
}

VOID DevIOIEModbusActionHistorical::processFtpTransfer( DevIOIEModbusEquipment & equipment, CURLcode result )
{
	sendModbusKeepAlive();

	if (m_ftpPostInProgress)
	{
		Sleep(1000);

		m_active = false;
		return;
	}

	if (result != CURLE_OK)
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Transfer ended with error <%s>", curl_easy_strerror(result) );
		setAllDataState(DEVIO_MAX_ECHANGES);
		m_active = false;
		return;
	}

	DevIOTime lastTime;

	typedef boost::shared_ptr<_DEVIO_HISTO_RECORD> _DEVIO_HISTO_RECORD_Ptr;
	typedef std::vector<_DEVIO_HISTO_RECORD_Ptr> RecordVec;
	typedef std::map<DevIOTime, RecordVec> RecordMap;
	RecordMap recordMap;
	ULONG count1 = 0, count2 = 0;

	for (FtpDataMap::iterator ii = m_ftpDataMap.begin(); ii != m_ftpDataMap.end(); ++ii )
	{
		unsigned int linenum = 0;
		std::string ftpData = ii->second;

		std::istringstream iss(ftpData);

		std::vector<std::string> variables;

		std::string line;
		if (m_hasHeader)
		{
			std::getline(iss,line);
			std::string line_0 = line;

			while (line.size() > 0 && std::string("\n\r").find(line[line.size()-1]) != std::string::npos)
				line.erase(line.size()-1);

			if (!iss.eof())
			{
				while (line.size() > 0 && std::string("\n\r").find(line[line.size()-1]) != std::string::npos)
					line.erase(line.size()-1);

				std::string token;
				while ( !line.empty() )
				{
					std::string::size_type pos = line.find(m_separator);
					if ( pos == std::string::npos )
					{
						token = line;
						line = "";
					}
					else
					{
						token = line.substr( 0, pos );
						line.erase( 0, pos + 1 );
					}
					variables.push_back( token );
				}
			}

			if (variables.size() < 2)
			{
				DevIOScreenMsg(DEVIO_SCR_RED, "\n Incorrect header line : <%s>", line_0.c_str());
				continue;
			}
		}

		while ( iss.good() )
		{
			++linenum;
			std::getline(iss, line);
			if (!iss.good())
				break;

			std::string line_0 = line;

			while (line.size() > 0 && std::string("\n\r").find(line[line.size()-1]) != std::string::npos)
				line.erase(line.size()-1);

			std::vector<std::string> elements;
			std::string token;
			while ( !line.empty() )
			{
				std::string::size_type pos = line.find(m_separator);
				if ( pos == std::string::npos )
				{
					token = line;
					line = "";
				}
				else
				{
					token = line.substr( 0, pos );
					line.erase( 0, pos + 1 );
				}
				elements.push_back( token );
			}

			if (elements.size() < 1 && elements.size() < variables.size())
			{
				DevIOScreenMsg(DEVIO_SCR_RED, "\n Incorrect line %s:%u : <%s>", ii->first.c_str(), linenum, line_0.c_str());
				continue;
			}

			DevIOTime recordTime;
			if (!parseDatetime( elements[0], recordTime ))
			{
				DevIOScreenMsg(DEVIO_SCR_RED, "\n Incorrect line %s:%u : <%s>", ii->first.c_str(), linenum, line_0.c_str());
				continue;
			}

			if ( !(recordTime > m_context) )
				continue;

			if (recordTime > lastTime)
				lastTime = recordTime;

			for ( size_t i = 1; i < elements.size(); ++i )
			{
				_DEVIO_HISTO_RECORD_Ptr record( new _DEVIO_HISTO_RECORD );
				memset( record.get(), 0, sizeof( _DEVIO_HISTO_RECORD ) );

				record->usState = record->usFreeState = DEVIO_OK;

				std::string variable;
				if (m_hasHeader && i >= variables.size())
					break;

				if (m_hasHeader)
					variable = variables[i];
				else
				{
					variable = elements[i];
					++i;
					if (i >= elements.size())
						break;
				}

				std::string valeur = elements[i];

				variable.copy( (PSZ)record->aucDataAddress, DEVIO_LEN_ADDRESS );

				LinkMap::const_iterator ii = m_linkMap.find( variable );
				if ( ii != m_linkMap.end() )
				{
					DEVIO_SRV_OBJECT &object = m_historicalRequest->sObject[ ii->second.index ];

					object.sValue = record->sValue = parseValue( valeur );
					record->sTime = object.sTime = recordTime;
					record->usRecordType = (m_alarms ? HISTO_RECORD_TYPE_ALARM : HISTO_RECORD_TYPE_MEASURE_STATE);
					ii->second.block.copy( (PSZ)record->aucBlocAddress, DEVIO_LEN_ADDRESS );
					record->usObjectType = m_historicalRequest->sObject[ ii->second.index ].usType;

					recordMap[ recordTime ].push_back( record );
					count1 += 1;
				}
			}
		}

		sendModbusKeepAlive();
	}

	USHORT cnt = 0;
	for (RecordMap::iterator i1 = recordMap.begin(); i1 != recordMap.end(); ++i1)
	{
		for (size_t i = 0; i < i1->second.size(); ++i)
		{
			_DEVIO_HISTO_RECORD_Ptr record = i1->second[i];
			DevIOSetHistoricalRecord( m_historicalHandle, *record );
			count2 += 1;

			if (++cnt >= 101)
			{
				cnt = 0;
				sendModbusKeepAlive();
			}
		}
	}

	if (count1 != count2)
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Wrong record count : %lu %lu", count1, count2);
	}

	m_active = false;

	if (m_doPostDele)
	{
		m_ftpTransfer->removeFtpTransfer(m_ceh);
		curl_easy_cleanup(m_ceh);

		m_ceh = curl_easy_init();

		curl_easy_setopt( m_ceh, CURLOPT_VERBOSE, 1 );
		curl_easy_setopt( m_ceh, CURLOPT_DEBUGFUNCTION, &DevIOIEModbusActionHistorical::curlDebug_cb );
		curl_easy_setopt( m_ceh, CURLOPT_DEBUGDATA, this );

		std::ostringstream url;
		url << "ftp://" << m_ftpAddress;
		curl_easy_setopt( m_ceh, CURLOPT_URL, url.str().c_str() );

		m_ftpPostCommands.push_back(std::string("CWD /") + m_currentDir);
		
		// Deux boucles pour éviter les réallocations qui changent les pointeurs
		for (FtpDataMap::iterator ii = m_ftpDataMap.begin(); ii != m_ftpDataMap.end(); ++ii )
		{
			const std::string &name = ii->first;
			m_ftpPostCommands.push_back(std::string("DELE ") + name);
			DevIOScreenMsg(DEVIO_SCR_BLACK, "\n About to delete <%s>", name.c_str());
		}
		m_ftpPostCommands.push_back("XPWD");

		for (size_t i = 0; i < m_ftpPostCommands.size(); ++i)
		{
			m_ftpPostCommandList = curl_slist_append(m_ftpPostCommandList, m_ftpPostCommands[i].c_str());
		}

		curl_easy_setopt( m_ceh, CURLOPT_QUOTE, m_ftpPostCommandList );

		m_ftpTransfer->addNewFtpTransfer(m_ceh, m_historicalRequest);

		m_active = true;
		m_ftpPostInProgress = true;
	}

	USHORT usState = DEVIO_OK; //FIXME
	m_historicalRequest->usState = usState;
	m_historicalRequest->sTime = DevIOTime::now();

	if ( m_historicalHandle )
	{
		DevIOStopHistoricalRecord(m_historicalHandle, usState);
	}

	if (lastTime.ulTimeT != 0)
	{
		std::ostringstream lastTimeStr;
		time_t t = lastTime.ulTimeT;
		struct tm* ti = localtime( &t );
		if ( ti )
		{
			lastTimeStr << std::setw(4) << std::setfill('0') << (ti->tm_year+1900) << "-" 
				<< std::setw(2) << std::setfill('0') << (ti->tm_mon+1) << "-"
				<< std::setw(2) << std::setfill('0') << (ti->tm_mday) << " "
				<< std::setw(2) << std::setfill('0') << (ti->tm_hour) << ":"
				<< std::setw(2) << std::setfill('0') << (ti->tm_min) << ":"
				<< std::setw(2) << std::setfill('0') << (ti->tm_sec);
			std::string lts = lastTimeStr.str();
			lts.copy( m_historicalRequest->sHistorical.achIEContext, DEVIO_LEN_PARAMETERS );
		}
	}
}

VOID DevIOIEModbusActionHistorical::setAllDataState(USHORT usState)
{
	_DEVIO_TIME sTime;
	DevIOGetTime( &sTime );
	m_historicalRequest->usState = usState;

	for ( USHORT usDataIndex = 0; usDataIndex < m_historicalRequest->usNumberOfData; usDataIndex++ )
	{
		m_historicalRequest->sObject[usDataIndex].usState = usState;
		m_historicalRequest->sObject[usDataIndex].sTime = sTime;
	}
}

size_t DevIOIEModbusActionHistorical::curlWrite_cb( char *ptr, size_t size, size_t nmemb, void *userdata)
{
	return static_cast<DevIOIEModbusActionHistorical*>(userdata)->curlWriteCallback(ptr, size, nmemb);
}

void DevIOIEModbusActionHistorical::sendModbusKeepAlive()
{
	if (m_equipment != 0)
	{
		clock_t now = clock();

		if ( (now - m_lastModbus) >= 5 * CLOCKS_PER_SEC )
		{
			DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Sending KeepAlive message");

			DEVIOIEDLLSENDRECEIVE sSend;
			sSend.ulControlFlag = m_equipment->socket();
			setReqHeader(*m_equipment, sSend);

			sSend.byModbusAddress = m_equipment->modbusAddress();
			sSend.byModbusFunction = 3;

			*(PUSHORT)&sSend.abyPDU[0] = 1;
			std::swap( sSend.abyPDU[0], sSend.abyPDU[1] );

			*(PUSHORT)&sSend.abyPDU[2] = 1;
			std::swap( sSend.abyPDU[2], sSend.abyPDU[3] );

			sSend.usPDULen = 4;

			// Envoyer la trame de lecture de table de données
			DevIOIEModbusInterface::global().m_modbusDllFctSend(&sSend);

			m_lastModbus = now;
		}
	}
}

size_t DevIOIEModbusActionHistorical::curlWriteCallback( char *ptr, size_t size, size_t nmemb)
{
	m_ftpData.append(ptr, size * nmemb);

	return nmemb;
}

long DevIOIEModbusActionHistorical::curlBeginChunk_cb(const curl_fileinfo *finfo, void *ptr, int remains)
{
	return static_cast<DevIOIEModbusActionHistorical*>(ptr)->curlBeginChunkCallback(finfo, remains);
}

long DevIOIEModbusActionHistorical::curlBeginChunkCallback(const curl_fileinfo *finfo, int remains)
{
	m_ftpData = "";

	if (finfo->filetype != CURLFILETYPE_FILE)
		return CURL_CHUNK_BGN_FUNC_OK;

	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n <%s> Start reading file <%s>", m_historicalRequest->sHeader.sPassport.sId.aucName, finfo->filename);

	m_currentFtpTransfer = finfo->filename;
	return CURL_CHUNK_BGN_FUNC_OK;
}

long DevIOIEModbusActionHistorical::curlEndChunk_cb(void *ptr)
{
	return static_cast<DevIOIEModbusActionHistorical*>(ptr)->curlEndChunkCallback();
}

long DevIOIEModbusActionHistorical::curlEndChunkCallback()
{
	if (m_ftpData.size() == 0)
		return CURL_CHUNK_END_FUNC_OK;

	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n <%s> Stop reading file <%s>", m_historicalRequest->sHeader.sPassport.sId.aucName, m_currentFtpTransfer.c_str());

	m_ftpDataMap.insert( std::make_pair( m_currentFtpTransfer, m_ftpData ) );
	return CURL_CHUNK_END_FUNC_OK;
}

int DevIOIEModbusActionHistorical::curlDebug_cb(CURL *ceh, curl_infotype itype, char *msg, size_t len, void *ptr)
{
	return static_cast<DevIOIEModbusActionHistorical*>(ptr)->curlDebugCallback(ceh, itype, msg, len);
}

int DevIOIEModbusActionHistorical::curlDebugCallback(CURL *ceh, curl_infotype itype, char *msg, size_t len)
{
	std::string t(msg, len);
	while (t.size() > 0 && std::string("\n\r").find( t[t.size() - 1] ) != std::string::npos)
		t.erase(t.size()-1);

	DevIOScreenMsg(DEVIO_SCR_YELLOW, "\n Ftp debug %d: %s", itype, t.c_str());

	return 0;
}

_DEVIO_VALUE DevIOIEModbusActionHistorical::parseValue( const std::string &val )
{
	_DEVIO_VALUE v;

	std::string::size_type p;
	if ( (p = val.find(m_decimal)) != std::string::npos )
	{
		std::string value = val;

		value.replace(p, m_decimal.size(), ".");
		std::istringstream iss(value);
		iss >> v.d;
	}
	else
	{
		std::istringstream iss(val);
		iss >> v.ul;
	}

	return v;
}

bool DevIOIEModbusActionHistorical::parseDatetime( const std::string &val, DevIOTime& date )
{
	DevIOTime t = DevIOTime::now();
	bool valid = false;

	std::istringstream iss(val);
	USHORT annee, mois = 0, jour, heure, minute, seconde;
	char c1, c2, c4, c5;
	iss >> annee >> c1>> mois >> c2>> jour >> heure >> c4>> minute >> c5>> seconde;
	if (c1 == '/' && c2 == '/' && c4 == ':' && c5 == ':')
	{
		std::swap(jour, annee);
	}
	else if (c1 != '-' || c2 != '-' || c4 != ':' || c5 != ':')
	{
		std::string moisT;
		iss.clear();
		iss.str(val);
		iss >> jour >> moisT >> annee >> heure >> c4>> minute >> c5>> seconde;
		if (c4 == ':' && c5 == ':')
		{
			size_t pos;
			if ((pos = std::string("JanFebMarAprMayJunJulAugSepOctNovDec").find(moisT))!= std::string::npos)
				mois = static_cast<USHORT>((pos / 3) + 1);
			else if ((pos = std::string("janv.févr.mars avr. mai  juin juil.août sept.oct. nov. déc. ").find(moisT))!= std::string::npos)
				mois = static_cast<USHORT>((pos / 5) + 1);
			else if ((pos = std::string("janvier  février  mars     avril    mai      juin     juillet  août     septembreoctobre  novembre décembre ").find(moisT))!= std::string::npos)
				mois = static_cast<USHORT>((pos / 9) + 1);
			else if ((pos = std::string("January  February March    April    May      June     July     August   SeptemberOctober  November December ").find(moisT))!= std::string::npos)
				mois = static_cast<USHORT>((pos / 9) + 1);
		}
	}
	else
	{
		std::string ampm;
		iss >> ampm;
		if (ampm == "PM" && heure != 12)
			heure += 12;
		else if (ampm == "AM" && heure == 12)
			heure = 0;
	}

	if (mois >= 1 && mois <= 12)
	{
		tm sTm;
		sTm.tm_year	= annee - 1900;
		sTm.tm_mon	= mois - 1;
		sTm.tm_mday	= jour;
		sTm.tm_hour	= heure;
		sTm.tm_min	= minute;
		sTm.tm_sec	= seconde;
		sTm.tm_isdst = -1;

		t.ulTimeT = static_cast<ULONG>(mktime( &sTm ));
		t.usMs = 0;

		valid = true;
	}

	date = t;
	return valid;
}


DevIOIEModbusFtpTransfer::DevIOIEModbusFtpTransfer()
: m_err(CURLM_OK)
, m_stopping(false)
{
	m_cmh = curl_multi_init();
	if (m_cmh != 0 && DevIOIEModbusInterface::global().ftpMaxConnects() != -1)
	{
		DevIOScreenMsg(DEVIO_SCR_BLACK, "\n  curl_multi_setopt( m_cmh, CURLMOPT_MAXCONNECTS, %d )", DevIOIEModbusInterface::global().ftpMaxConnects());
		curl_multi_setopt( m_cmh, CURLMOPT_MAXCONNECTS, DevIOIEModbusInterface::global().ftpMaxConnects() );
	}
}

DevIOIEModbusFtpTransfer::~DevIOIEModbusFtpTransfer()
{
	if (m_cmh != 0)
	{
		curl_multi_cleanup(m_cmh);
		m_cmh = 0;
	}
}

VOID DevIOIEModbusFtpTransfer::startFtpTransferProcessing()
{
	DevIOIEModbusFtpTransferLocked selfLocked(this);
	m_ftpTransferProcessingThread = DevIOCreateThread(0, 0, &DevIOIEModbusFtpTransfer::ftpTransferProcessing, selfLocked.get(), 0, 0);
}

VOID DevIOIEModbusFtpTransfer::stopFtpTransferProcessing()
{
	// Envoyer l'évenement d'arret
	m_stopping = true;
	m_ftpTransferSemaphore.signal();

	// Attendre la fin du traitement
	WaitForSingleObject(m_ftpTransferProcessingThread, INFINITE);

	CloseHandle(m_ftpTransferProcessingThread);
}

DWORD WINAPI DevIOIEModbusFtpTransfer::ftpTransferProcessing(LPVOID lpParameter)
{
	DevIOIEModbusFtpTransfer & ftpTransfer = *reinterpret_cast<DevIOIEModbusFtpTransfer *>(lpParameter);

	ftpTransfer.m_cmh = curl_multi_init();
	if (ftpTransfer.m_cmh == 0)
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Unable to initialize curl multi interface");
		return 0;
	}

	int currentTransfer = 0;
	do
	{
		ftpTransfer.m_ftpTransferSemaphore.wait();

		DevIOScopedLock lock(ftpTransfer.m_ftpTransferMutex);

		do {
			fd_set fdread;
			fd_set fdwrite;
			fd_set fdexcep;
			int maxfd = -1;

			FD_ZERO(&fdread);
			FD_ZERO(&fdwrite);
			FD_ZERO(&fdexcep);

			/* set a suitable timeout to play around with */ 
			struct timeval timeout;
			timeout.tv_sec = 1;
			timeout.tv_usec = 0;

			long curl_timeo = -1;

			curl_multi_timeout(ftpTransfer.m_cmh, &curl_timeo);
			if(curl_timeo >= 0)
			{
				timeout.tv_sec = curl_timeo / 1000;
				if(timeout.tv_sec > 1)
					timeout.tv_sec = 1;
				else
					timeout.tv_usec = (curl_timeo % 1000) * 1000;
			}

			curl_multi_fdset(ftpTransfer.m_cmh, &fdread, &fdwrite, &fdexcep, &maxfd );

			int rc;
			{
				DevIOScopedUnLock unlock( ftpTransfer.m_ftpTransferMutex );
				rc = select(maxfd+1, &fdread, &fdwrite, &fdexcep, &timeout);
			}

			switch(rc)
			{
			case -1:
				break;
			case 0:
			default:
				/* timeout or readable/writable sockets */
				curl_multi_perform(ftpTransfer.m_cmh, &currentTransfer);
				CURLMsg* msg;
				int nbmsg;
				while (msg = curl_multi_info_read(ftpTransfer.m_cmh, &nbmsg))
				{
					if (msg->msg == CURLMSG_DONE)
					{
						ftpTransfer.transferEnded(msg->easy_handle, msg->data.result);
					}
				}

				break;
			}
		} while (currentTransfer != 0);
	}
	while ( !ftpTransfer.m_stopping );

	curl_multi_cleanup(ftpTransfer.m_cmh);

	return 0;
}

bool DevIOIEModbusFtpTransfer::addNewFtpTransfer(void* ceh, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest)
{
	DevIOScopedLock lock(m_ftpTransferMutex);

	curl_multi_add_handle(m_cmh, ceh);

	int nbh = 0;
	CURLMcode err = curl_multi_perform(m_cmh, &nbh);

	if (err == CURLM_OK)
	{
		m_requests.insert( std::make_pair(ceh, historicalRequest) );
		m_ftpTransferSemaphore.signal();
	}

	return err == CURLM_OK;
}

void DevIOIEModbusFtpTransfer::removeFtpTransfer(void* ceh)
{
	DevIOScopedLock lock(m_ftpTransferMutex);

	RequestMap::iterator ii = m_requests.find(ceh);
	if (ii != m_requests.end())
		m_requests.erase(ii);

	curl_multi_remove_handle( m_cmh, ceh );
}

const char *DevIOIEModbusFtpTransfer::getLastError()
{
	return curl_multi_strerror(m_err);
}

VOID DevIOIEModbusFtpTransfer::transferEnded(void* ceh, CURLcode result)
{
	curl_multi_remove_handle(m_cmh, ceh);

	RequestMap::iterator ii = m_requests.find(ceh);
	if (ii != m_requests.end())
	{
		DevIOIEModbusInterface::global().pushFtpTransferEnded(ii->second, result);

		m_requests.erase(ii);
	}
}
