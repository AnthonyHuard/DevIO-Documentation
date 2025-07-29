//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4251)
#endif

#include "DevIOIEVTInterface.h"
#include "DevIOIEVT.h"
#include "DevIOCreateThread.h"
#include "DevioIEVTError.h"
#include "SERV.H"
#include <fstream>

#include <sys/timeb.h>

namespace DevIO { namespace IEVT {
//-----------------------------------------------------------------------------
// DevIOIEVTInterface class
//-----------------------------------------------------------------------------
PCSTR DevIOIEVTInterface::m_szVersion		= "V1.0";

// Parameter description repository
//  Expose here all possible parameters for command line, equipement interface, equipment, blocs and data
//  
DevIOParameterDescription DevIOIEVTInterface::m_parametersDescription[] =
{
	// Command line parameters - MANDATORY
	{ ParamIeServer,					"-SERVER" },
	{ ParamIeName,						"-NAME" },
	{ ParamIeHandle,					"-HANDLE" },
	{ ParamIeNumber,					"-NUMBER" },
	{ ParamIeIhdc,						"-IHDC",			DevIOParameterDescription::NoValue },
	{ ParamIeLog,						DEVIO_PREFIXE_LOG,	DevIOParameterDescription::NoValue },
	{ ParamIeCmd,						"-CMD" },
	{ ParamIeLocalTime,					"-LT",				DevIOParameterDescription::NoValue },
	{ ParamIeAPIKey,					"-APIKEY" },
	{ ParamIePort,						"-PORT",			DEVIO_PARAMETER_NUMBER(0) },
	{ ParamIeAPIHTTP,					"-HTTP"	},
	{ ParamIeAPIHTTPS,					"-HTTPS" },
	{ ParamIeHTTPRequestTimeout,		"-RT",				DEVIO_PARAMETER_NUMBER(30) },
	{ ParamIeListenUrl,					"-LISTEN",			"" },
	{ ParamIeFileType,					"-T",				"type" },
	{ ParamIeFileName,					"-N",				"name" },
	{ ParamIeFileContent,				"-C",				"content" },
	{ ParamIeFolderMonitoring,			"-FM",				DevIOParameterDescription::NoValue },
	{ ParamIeAPICommand,				"-AC",				DevIOParameterDescription::NoValue },
	// Equipment interface parameters - MANDATORY =>	Get the path where XML files are stored MANDATORY
	{ ParamPath,						"-PATH" },
	{ ParamPathConsigne,				"-CPATH"},
	// Equipment interface parameters - MANDATORY =>	Get the type of files
	{ ParamType,						"-TYPE",			"VTXML" },
	{ ParamHUDCNX,						"-HUDCNX",			DevIOParameterDescription::NoValue },
	{ ParamEqType,						"-TEQUI"	},
	{ ParamDayTimer,					"-DTIMER"	},
	{ ParamMinFileAge,					"-MFA",				DEVIO_PARAMETER_NUMBER(300) },
	{ ParamExclude,						"-EXCL",			"" },
	// Last parameter - MANDATORY
	{ ParamLast }
};

DevIOIEVTInterface * DevIOIEVTInterface::pVTInterface = 0;

DevIOIEVTInterface::DevIOIEVTInterface()
	: parameters( sizeof(m_parametersDescription) / sizeof(m_parametersDescription[0]), m_parametersDescription )
	, m_stopping( FALSE )
	, m_dayTimer(0)
	, m_defaultTimeout(3000)
	, m_defaultMaxRetry(5)
	, m_fileMinAge(300)
	, m_requestTimeout(30)
	, m_isLocalTime(false)
	, m_http(false)
	, m_https(false)
	, m_folderMonitoring(false)
	, m_apiCommand(false)
{
}

bool DevIOIEVTInterface::ValueLerneIsTrue(std::string value)
{
	std::set<std::string>::iterator itTrue = m_trueValuesList.find(UpperCase(value));
	if(itTrue != m_trueValuesList.end())
		return true;
	else
		return false;
}

void DevIOIEVTInterface::InitTrueValue()
{
	m_trueValuesList.clear();
	FILE *hFileTrue;
	std::string file = m_dataBasePath + "\\LerneTrueList.ini";
	hFileTrue = fopen(file.c_str(),"rt");
	if(hFileTrue)
	{
		DevIOScreenMsg( DEVIO_SCR_GREEN, "\nInitTrueValue: Find \"%s\"",file.c_str());
		CHAR achBuffer[MAX_SIZE_LINE_FILE_TRUE+1];
		PSZ  pszLine;
		do{
			pszLine = fgets(achBuffer,MAX_SIZE_LINE_FILE_TRUE,hFileTrue);
			if(pszLine)
			{
				std::string line = std::string(pszLine);
				size_t cr= line.find("\n");
				if(cr != std::string::npos)
					line = line.substr(0,cr);
				if(line.size())
					m_trueValuesList.insert(UpperCase(line));
			}
		}
		while(pszLine);
		fclose(hFileTrue);
	}
	else
	{
		DevIOScreenMsg( DEVIO_SCR_RED, "\nInitTrueValue: Not find \"%s\"",file.c_str());

		m_trueValuesList.insert("VRAI");
		m_trueValuesList.insert("HAUT");
		m_trueValuesList.insert("MARCHE"); 
		m_trueValuesList.insert("TRUE");
		m_trueValuesList.insert("DEFAUT");
	}
	std::set<std::string>::iterator itTrue;
	for(itTrue = m_trueValuesList.begin(); itTrue != m_trueValuesList.end(); itTrue++)
	{
		DevIOScreenMsg( DEVIO_SCR_BLACK, "\nInitTrueValue: %s=1",(*itTrue).c_str());
	}
}



VOID DevIOIEVTInterface::main( INT argc, CHAR *argv[] )
{
	pVTInterface = this;
	try
	{
		DevIOScreenSet( TRUE ); // à l'init on force l'affichage

		setupBinPath();
		DevIOScreenMsg( DEVIO_SCR_RED, "(c) TECHNILOG 1999-2016 VIRTUAL-TRANSMITTERS %s", m_szVersion );

		if( !parameters[ParamIeServer].in( argc, argv ).getValue( m_szServerName ) ||
			!parameters[ParamIeName].in( argc, argv ).getValue( m_szInternalName ) ||
			!parameters[ParamIeHandle].in(argc, argv).getValue(m_hHandle) ||
			!parameters[ParamIeNumber].in( argc, argv ).getValue( m_usNumber ))
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\nBad parameters");
			throw InitError();
		}

		DevIOKitInitializer devIOKitInitializer( m_szInternalName, m_szServerName );
		m_bLog = parameters[ParamIeLog].in(argc, argv).isSet();
		m_bIHDC = parameters[ParamIeIhdc].in(argc, argv).isSet();
		m_isLocalTime = parameters[ParamIeLocalTime].in(argc, argv).isSet();
		parameters[ParamDayTimer].in( argc, argv ).getValue(m_dayTimer);
		parameters[ParamIeCmd].in(argc, argv).getValue(m_cmd);
		parameters[ParamMinFileAge].in( argc, argv ).getValue(m_fileMinAge);
		parameters[ParamIeAPIKey].in(argc, argv).getValue(m_apiKey);
		parameters[ParamIePort].in(argc, argv).getValue(m_port);
		parameters[ParamIeHTTPRequestTimeout].in(argc, argv).getValue(m_requestTimeout);
		parameters[ParamIeListenUrl].in(argc, argv).getValue(m_listenUrl);
		parameters[ParamIeFileType].in(argc, argv).getValue(m_fileType);
		parameters[ParamIeFileName].in(argc, argv).getValue(m_fileName);
		parameters[ParamIeFileContent].in(argc, argv).getValue(m_fileContent);

		m_timer = std::auto_ptr<DevIOTimer>(new DevIOTimer);
		m_timer->setCallBack(this, &DevIOIEVTInterface::timerTimeout);

		std::string excl;
		parameters[ParamExclude].in( argc, argv ).getValue(excl);
		try {
			m_exclude = boost::regex(excl);
		} catch(boost::bad_expression&)
		{}

		// Démarrer les threads ==> Start threads
		DevIOTimerInit( TRUE );
		m_connectedEquipments.startEventProcessing();
		DevIOAutoRequest<DEVIO_SRV_HEADER> stopRequest;
		e_DEVIO_Status usErreur;
		
		do
		{
			// The task is declared in the DEVIO system
			// it waits for messages from the DevIO server
			DevIOAutoRequest<DEVIO_SRV_HEADER> request
				= DevIOAutoRequestGeneric::waitForRequest( m_szInternalName.c_str(), m_szServerName.c_str(), usErreur );
			
			if( usErreur == DEVIO_OK )     // Step1
			{
				// Processing the request
				switch( request.rid() )
				{				  
				case DEVIO_RID_INIT_INTERFACE_EQUIPMENT:
					// Equipment interface initialisation
					setup( request );
					break;

				case DEVIO_RID_EQUIPMENT:
					// Logical equipment connection/disconnection
					m_connectedEquipments.pushConnectDisconnectEvent( request );
					break;

				case DEVIO_RID_READ:
				case DEVIO_RID_WRITE:
						m_connectedEquipments.pushReadWriteDataEvent( request );
					break;

				case DEVIO_RID_DISCOVERY:

					if( DevIOIEVTInterface::global().vtType() == VTTYPE_XILOG )
					{
						m_connectedEquipments.pushDiscovery( request );
					}
					break;

				case DEVIO_RID_HISTORICAL:
					m_connectedEquipments.pushHistoricalEvent( request );

					break;

				case DEVIO_RID_STOP:
					// interface stop
					usErreur = DEVIO_WAIT_INIT;
					stopRequest = request;
					break;

				default:
					// unsupported request
					request->sStatus.usEquipmentInterface = DEVIO_NOT_SUPPORTED;
				}

				if( request->sStatus.usEquipmentInterface != DEVIO_OK )  // Step 11
				{
					// l'interface stop => stop interface
					usErreur = DEVIO_WAIT_INIT;
				}
			}
		}
		while(( usErreur == DEVIO_OK ) || ( usErreur == DEVIO_NO_DATA )); // Step 12 ..... 

		m_timer->stop();
		m_timer.release();
		this->stopFileProcessing();
		m_connectedEquipments.stopEventProcessing();

		DevIOTimerUninit();
	}
	catch ( Error & e )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n %s", e) ;
	}
	catch( const InitError & )
	{
		// en erreur de lancement !!
		Beep( 1000,1000 );
		Sleep( 5000 );
	}
}

VOID DevIOIEVTInterface::setupBinPath()
{
	HKEY hKey;
	LONG rc = RegOpenKeyEx(HKEY_LOCAL_MACHINE,
		"Software\\TECHNILOG\\DevIOParameters",
		0,
		KEY_QUERY_VALUE,
		&hKey);

	if (rc != ERROR_SUCCESS)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Can't open HKLM\\Software\\TECHNILOG\\DevIOParameters");
		throw InitError();
	}

	DWORD size = 0;
	rc = RegQueryValueEx(hKey, "PATH_BIN", 0, 0, 0, &size);

	if (rc != ERROR_SUCCESS && rc != ERROR_MORE_DATA)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Can't query value HKLM\\Software\\TECHNILOG\\DevIOParameters\\PATH_BIN");
		RegCloseKey(hKey);
		throw InitError();
	}

	std::auto_ptr<char> buffer(new char[size]);

	rc = RegQueryValueEx(hKey,
		"PATH_BIN",
		0,
		0,
		reinterpret_cast<BYTE*>(buffer.get()),
		&size);

	if ((rc != ERROR_SUCCESS) || (size < 1))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Can't query value HKLM\\Software\\TECHNILOG\\DevIOParameters\\PATH_BIN");
		RegCloseKey(hKey);
		throw InitError();
	}

	m_binPath = std::string(buffer.get(), size - 1);

	if (!m_binPath.empty() && *m_binPath.rbegin() != '\\')
	{
		m_binPath += '\\';
	}

	RegCloseKey(hKey);
}

VOID DevIOIEVTInterface::setup( DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest )
{
	// Store path for description display in trace mode
	DevIOSetDataBasePath( setupRequest->pszDataBase );

	DevIOScreenMsgLog( m_bLog, (PSZ)m_szInternalName.c_str(), DEVIO_DEFAULT_LOG_SIZE );
	DevIOScreenSet( setupRequest->sEquipmentInterface.bScreen ); // à l'init on force l'affichage

	m_dataBasePath = setupRequest->pszDataBase;
	m_defaultTimeout = (USHORT)setupRequest->sEquipmentInterface.ulTimeOut;
	m_defaultMaxRetry = setupRequest->sEquipmentInterface.usMaxRetry;

	// We should find the -PATH <xxxx> argument where <xxxx> is the path where xml files are stored
	parameters[ParamPath]
		.in( (PCSTR)setupRequest->sEquipmentInterface.aucArguments )
		.getValue( m_pathXML );

	parameters[ParamPathConsigne]
		.in( (PCSTR)setupRequest->sEquipmentInterface.aucArguments )
		.getValue( m_pathConsigne );

	// type d'equipement (XML par defaut)
	parameters[ParamType]
		.in( (PCSTR)setupRequest->sEquipmentInterface.aucArguments )
		.getValue( m_type );

	if (m_type.length())
	{
		if (!m_type.compare(ARGTYPE_VTXML))
			m_vtType = VTTYPE_VTXML;
		else if (!m_type.compare(ARGTYPE_EWON))
			m_vtType = VTTYPE_EWON;
		else if (!m_type.compare(ARGTYPE_LERNE))
		{
			m_vtType = VTTYPE_LERNE;
			InitTrueValue();
		}
		else if (!m_type.compare(ARGTYPE_IJINUS))
			m_vtType = VTTYPE_IJINUS;
		else if (!m_type.compare(ARGTYPE_PCVUE))
			m_vtType = VTTYPE_PCVUE;
		else if (!m_type.compare(ARGTYPE_XILOG))
			m_vtType = VTTYPE_XILOG;
		else if (!m_type.compare(ARGTYPE_SCHNEIDER))
			m_vtType = VTTYPE_SCHNEIDER;
		else if (!m_type.compare(ARGTYPE_TAIGA))
			m_vtType = VTTYPE_TAIGA;
		else if (!m_type.compare(ARGTYPE_PROTIGHT))
			m_vtType = VTTYPE_PROTIGHT;
		else if (!m_type.compare(ARGTYPE_PROTIGHT2))
			m_vtType = VTTYPE_PROTIGHT2;
		else if (!m_type.compare(ARGTYPE_MANG))
			m_vtType = VTTYPE_MANG;
		else if (!m_type.compare(ARGTYPE_DTU2))
			m_vtType = VTTYPE_DTU2;
		else if (!m_type.compare(ARGTYPE_NITROLOG))
			m_vtType = VTTYPE_NITROLOG;
		else if (!m_type.compare(ARGTYPE_CASIP))
			m_vtType = VTTYPE_CASIP;
		else
			m_vtType = VTTYPE_VTXML;
	}
	else
		m_vtType = VTTYPE_VTXML;

	m_historicalUDCNX = parameters[ParamHUDCNX]
		.in( (PCSTR)setupRequest->sEquipmentInterface.aucArguments )
		.isSet();

	m_http = parameters[ParamIeAPIHTTP]
		.in((PCSTR)setupRequest->sEquipmentInterface.aucArguments)
		.isSet();

	m_https = parameters[ParamIeAPIHTTPS]
		.in((PCSTR)setupRequest->sEquipmentInterface.aucArguments)
		.isSet();

	m_folderMonitoring = parameters[ParamIeFolderMonitoring]
		.in((PCSTR)setupRequest->sEquipmentInterface.aucArguments)
		.isSet();

	m_apiCommand = parameters[ParamIeAPICommand]
		.in((PCSTR)setupRequest->sEquipmentInterface.aucArguments)
		.isSet();

	if (m_http || m_https)
	{
		pHttpFileImportApi.reset(new DevIOIEVTHttpFileImportApi());
		if (!pHttpFileImportApi->startHttpServer())
		{
			setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_CONFIG;
			return;
		}

		if (!m_folderMonitoring)
		{
			// check if the path exists
			setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
			return;
		}
	}

	if( m_pathXML.length() )
	{
		DevIOScreenMsg( DEVIO_SCR_BLACK, "\nMonitoring folder %s", m_pathXML.c_str() );

		//Created the thread to read the XML files
		this->startFileProcessing();

		// check if the path exists
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
	}
	else
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_CONFIG;
}

volatile DevIOMutex & DevIOIEVTInterface::mutex() volatile
{
	return m_fileProcessingMutex;
}

VOID DevIOIEVTInterface::startFileProcessing() volatile
{
	DevIOIEVTInterfaceLocked selfLocked(this);
	m_fileProcessingThread.start(selfLocked.get(), &DevIOIEVTInterface::fileProcessing );
}

VOID DevIOIEVTInterface::stopFileProcessing() volatile
{
	DevIOIEVTInterfaceLocked selfLocked(this);

	// positionner l'arret
	m_stopping = TRUE;

	// Attendre la fin du traitement
	m_fileProcessingThread.wait();

}
unsigned long  DevIOIEVTInterface::FileTimeToPosix(const FILETIME ft)
{
	ULARGE_INTEGER uli;
	ULONGLONG time;

	uli.LowPart = ft.dwLowDateTime;
	uli.HighPart = ft.dwHighDateTime;
	time = uli.QuadPart/TICKS_PER_SECOND - EPOCH_DIFFERENCE ;
	return (unsigned long)time;
}

VOID DevIOIEVTInterface::autoDeleteFile()
{
	std::string pathFileG, pathFile;
	HANDLE hFirstFile;
	BOOL bNextFile;
	WIN32_FIND_DATA sJobInfos;
	time_t now; time(&now);
	unsigned long fileTime = 0;

	pathFileG= m_pathXML.c_str();
	pathFileG += "\\*.";
	pathFileG += EXT_END;

	try
	{
		hFirstFile = FindFirstFile( pathFileG.c_str(), &sJobInfos );

		if( hFirstFile != INVALID_HANDLE_VALUE )
		{
			do
			{		// fichier present
				pathFile = m_pathXML.c_str();
				pathFile += "\\";
				pathFile += sJobInfos.cFileName;

				fileTime = FileTimeToPosix(sJobInfos.ftCreationTime);

				if( now - fileTime > DevIOIEVTInterface::global().getDayTimer()*3600 )
				{
					DeleteFile(pathFile.c_str());
				}

				bNextFile = FindNextFile( hFirstFile, &sJobInfos );

			} while( bNextFile );

			FindClose( hFirstFile );
		}
	}
	catch ( Error & e )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n %s") % e;
	}
}

bool DevIOIEVTInterface::compareTime(FILETIME const& ft, FILETIME const& now)
{
#define _SECOND ((ULONGLONG) 10000000)
	ULONGLONG fileDateUL = (((ULONGLONG)ft.dwHighDateTime) << 32) + ft.dwLowDateTime;
	fileDateUL += m_fileMinAge * _SECOND;
	FILETIME fileDate;
	fileDate.dwLowDateTime = (DWORD)(fileDateUL & 0xFFFFFFFF);
	fileDate.dwHighDateTime = (DWORD)(fileDateUL >> 32);

	return CompareFileTime(&fileDate, &now) > 0;
}

DWORD DevIOIEVTInterface::httpCommandsProcessing(const std::string& equipmentAdress, const std::string& requestId)
{
	m_connectedEquipments.pushHttpCmmandsEvent(equipmentAdress, requestId);
	return DEVIO_OK;
}

void DevIOIEVTInterface::saveQueryFile(const std::string& fileName, const std::string& content, const std::string& fileExt)
{
	struct timeb t;
	ftime(&t);
	struct tm* psTime = localtime(&t.time);
	std::ostringstream time;
	time << std::setw(4) << std::setfill('0') << psTime->tm_year + 1900
		<< std::setw(2) << std::setfill('0') << psTime->tm_mon + 1
		<< std::setw(2) << std::setfill('0') << psTime->tm_mday
		<< std::setw(2) << std::setfill('0') << psTime->tm_hour
		<< std::setw(2) << std::setfill('0') << psTime->tm_min
		<< std::setw(2) << std::setfill('0') << psTime->tm_sec
		<< std::setw(3) << std::setfill('0') << t.millitm;

	std::string filePath = DevIOIEVTInterface::global().pathXML();
	filePath += "\\";
	filePath += fileName + "_";
	filePath += time.str();
	filePath += ".tmp";

	std::ofstream queryFile(filePath.c_str(), std::ios::out | std::ios::binary);
	if (!queryFile.good())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nsaveQueryFile : save query file Error in(%s)") % filePath.c_str();
		return;
	}
	queryFile << content;
	queryFile.close();

	std::string renameFile = filePath;
	size_t pos = renameFile.rfind('.', renameFile.length());
	renameFile.erase(pos);
	renameFile += fileExt;

	if (!MoveFileEx(filePath.c_str(), renameFile.c_str(), MOVEFILE_REPLACE_EXISTING))
		DevIOScreenMsg(DEVIO_SCR_RED, "\nsaveQueryFile : Error rename file: %s -> %s", filePath.c_str(), renameFile.c_str());
	else
		DevIOScreenMsg(DEVIO_SCR_BLACK, "\nsaveQueryFile : Rename file : %s -> %s", filePath.c_str(), renameFile.c_str());
}

DWORD DevIOIEVTInterface::httpFileProcessing(std::map<std::string, std::string> query)
{
	auto it = query.find("requestId");
	HTTP_REQUEST_ID requestId;
	if (it != query.end())
	{
		std::stringstream id(it->second);
		id >> requestId;
	}

	it = query.find("type");
	std::string vtType = (it != query.end()) ? it->second : m_type;
	if (!vtType.length())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nhttpFileProcessing file type not found");
		DevIOIEVTInterface::global().pHttpFileImportApi->httpResponse(
			requestId,
			400,
			"Bad request",
			"httpFileProcessing(file type not found)");
		return DEVIO_OK;
	}

	if (vtType != ARGTYPE_VTXML && vtType != ARGTYPE_EWON &&
		vtType != ARGTYPE_LERNE && vtType != ARGTYPE_IJINUS && vtType != ARGTYPE_PCVUE &&
		vtType != ARGTYPE_XILOG && vtType != ARGTYPE_SCHNEIDER && vtType != ARGTYPE_TAIGA && 
		vtType != ARGTYPE_PROTIGHT && vtType != ARGTYPE_PROTIGHT2 && vtType != ARGTYPE_MANG && 
		vtType != ARGTYPE_DTU2 && vtType != ARGTYPE_NITROLOG && vtType != ARGTYPE_CASIP)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nhttpFileProcessing unauthorized file type");
		DevIOIEVTInterface::global().pHttpFileImportApi->httpResponse(
			requestId,
			400,
			"Bad request",
			"httpFileProcessing(unauthorized file type)");
		return DEVIO_OK;
	}

	it = query.find("name");
	std::string fileName = (it != query.end()) ? it->second : std::string();
	if (!fileName.length())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nhttpFileProcessing file name not found");
		DevIOIEVTInterface::global().pHttpFileImportApi->httpResponse(
			requestId,
			400,
			"Bad request",
			"httpFileProcessing(file name not found)");
		return DEVIO_OK;
	}

	if (fileName.length() > 100)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nhttpFileProcessing file name length exceeds limit");
		DevIOIEVTInterface::global().pHttpFileImportApi->httpResponse(
			requestId,
			400,
			"Bad request",
			"httpFileProcessing(file name length exceeds limit)");
		return DEVIO_OK;
	}

	it = query.find("content");
	if (it == query.end())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nhttpFileProcessing content not found: %s")
			% fileName;
		DevIOIEVTInterface::global().pHttpFileImportApi->httpResponse(
			requestId,
			400,
			"Bad request",
			"httpFileProcessing(content not found)");
		return DEVIO_OK;
	}

	if (vtType.length())
	{
		if (vtType.compare(ARGTYPE_IJINUS) == 0)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nReceiving IJINUS file: %s")
				% fileName;
			if (m_folderMonitoring)
			{
				DevIOIEVTInterface::global().pHttpFileImportApi->httpResponse(
					requestId,
					202,
					"Accepted",
					"");
			}
			else
				m_connectedEquipments.pushHttpIjinusEvent(query);
		}
		else if (vtType.compare(ARGTYPE_NITROLOG) == 0)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nReceiving NITROLOG file: %s")
				% fileName;
			if (m_folderMonitoring)
			{
				DevIOIEVTInterface::global().pHttpFileImportApi->httpResponse(
					requestId,
					202,
					"Accepted",
					"");
			}
			else
				m_connectedEquipments.pushHttpNitrologEvent(query);
		}
		else if (vtType.compare(ARGTYPE_PROTIGHT) == 0 || vtType.compare(ARGTYPE_PROTIGHT2) == 0)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nReceiving PROTIGHT file: %s")
				% fileName;
			DevIOIEVTInterface::global().pHttpFileImportApi->httpResponse(
				requestId,
				400,
				"Bad request",
				"httpFileProcessing(file type not available)");
		}
		else if (vtType.compare(ARGTYPE_MANG) == 0)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nReceiving MANG file: %s")
				% fileName;
			DevIOIEVTInterface::global().pHttpFileImportApi->httpResponse(
				requestId,
				400,
				"Bad request",
				"httpFileProcessing(file type not available)");
		}
		else if (vtType.compare(ARGTYPE_DTU2) == 0)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nReceiving DTU2 file: %s")
				% fileName;
			DevIOIEVTInterface::global().pHttpFileImportApi->httpResponse(
				requestId,
				400,
				"Bad request",
				"httpFileProcessing(file type not available)");
		}
		else if (vtType.compare(ARGTYPE_LERNE) == 0)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nReceiving LERNE file: %s")
				% fileName;
			DevIOIEVTInterface::global().pHttpFileImportApi->httpResponse(
				requestId,
				400,
				"Bad request",
				"httpFileProcessing(file type not available)");
		}
		else if (vtType.compare(ARGTYPE_PCVUE) == 0)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nReceiving PCVUE file: %s")
				% fileName;
			DevIOIEVTInterface::global().pHttpFileImportApi->httpResponse(
				requestId,
				400,
				"Bad request",
				"httpFileProcessing(file type not available)");
		}
		else if (vtType.compare(ARGTYPE_XILOG) == 0)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nReceiving XILOG file: %s")
				% fileName;
			DevIOIEVTInterface::global().pHttpFileImportApi->httpResponse(
				requestId,
				400,
				"Bad request",
				"httpFileProcessing(file type not available)");
		}
		else if (vtType.compare(ARGTYPE_SCHNEIDER) == 0)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nReceiving SCHNEIDER zip file: %s")
				% fileName;
			DevIOIEVTInterface::global().pHttpFileImportApi->httpResponse(
				requestId,
				400,
				"Bad request",
				"httpFileProcessing(file type not available)");
		}
		else if (vtType.compare(ARGTYPE_TAIGA) == 0)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nReceiving TAIGA CSV file: %s")
				% fileName;
			DevIOIEVTInterface::global().pHttpFileImportApi->httpResponse(
				requestId,
				400,
				"Bad request",
				"httpFileProcessing(file type not available)");
		}
		else if (vtType.compare(ARGTYPE_CASIP) == 0)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nReceiving CASIP file: %s")
				% fileName;
			if(m_folderMonitoring)
			{
				saveQueryFile(fileName, query["content"], ".dat");
				DevIOIEVTInterface::global().pHttpFileImportApi->httpResponse(
					requestId,
					202,
					"Accepted",
					"");
			}
			else
				m_connectedEquipments.pushHttpCasipEvent(query);
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nReceiving XML file: %s")
				% fileName;
			DevIOIEVTInterface::global().pHttpFileImportApi->httpResponse(
				requestId,
				400,
				"Bad request",
				"httpFileProcessing(file type not available)");
		}
	}
	return DEVIO_OK;
}

DWORD DevIOIEVTInterface::fileProcessing(LPVOID unused)
{
	std::string pathFile, pathLastFile;
	HANDLE hFirstFile;
	BOOL bNextFile;
	m_Ready = true;
	WIN32_FIND_DATA sJobInfos;

	pathFile = m_pathXML.c_str();
	
	std::string fileExt;
	// type de fichier scrutés
	switch( m_vtType )
	{
	case VTTYPE_EWON:
		fileExt += "\\*.eWON.txt";
		break;
	case VTTYPE_LERNE:
		fileExt += "\\*.lerne";
		break;
	case VTTYPE_IJINUS:
	case VTTYPE_NITROLOG:
		fileExt += "\\*";
		break;
	case VTTYPE_PCVUE:
		fileExt += "\\*.xml";
		break;
	case VTTYPE_XILOG:
		fileExt += "\\*.txt";
		break;
	case VTTYPE_SCHNEIDER:
		fileExt += "\\*.zip";
		break;
	case VTTYPE_TAIGA:
	case VTTYPE_MANG:
	case VTTYPE_DTU2:
		fileExt += "\\*.csv";
		break;
	case VTTYPE_CASIP:
		fileExt += "\\*.dat";
		break;
	default:
		fileExt += "\\*.xml";
		break;
	}

	if( DevIOIEVTInterface::global().getDayTimer() != 0 )
	{
		autoDeleteFile(); //Nettoyer les fichiers ".ended" au lancement
		DevIOIEVTInterface::global().startTimer(DevIOIEVTInterface::global().getDayTimer()*3600*1000);
	}

	pathFile += fileExt;
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nStart file polling - type : %s", pathFile.c_str() );

	do {

		FILETIME now;
		GetSystemTimeAsFileTime(&now);
		try
		{
			hFirstFile = FindFirstFile( pathFile.c_str(), &sJobInfos );
			if( hFirstFile != INVALID_HANDLE_VALUE )
			{
				do
				{
					if (m_vtType != VTTYPE_IJINUS && m_vtType != VTTYPE_NITROLOG && (compareTime(sJobInfos.ftLastWriteTime, now) || excludeFile(sJobInfos.cFileName)))
					{
						bNextFile = FindNextFile(hFirstFile, &sJobInfos);
						continue;
					}

					// fichier present
					m_fileXML = m_pathXML.c_str();
					m_fileXML += "\\";
					m_fileXML += sJobInfos.cFileName;
					
					if(m_vtType == VTTYPE_IJINUS)
					{
						std::string pathFile2;
						HANDLE hFirstFile2;
						BOOL bNextFile2;
						WIN32_FIND_DATA sJobInfos2;

						pathFile2 = m_fileXML + "\\DATA\\*.bin";
						hFirstFile2 = FindFirstFile( pathFile2.c_str(), &sJobInfos2 );
						if( hFirstFile2 != INVALID_HANDLE_VALUE )
						{
							do
							{
								if (compareTime(sJobInfos2.ftLastWriteTime, now) || excludeFile(sJobInfos2.cFileName))
								{
									bNextFile2 = FindNextFile(hFirstFile2, &sJobInfos2);
									continue;
								}

								m_fileXML = m_pathXML.c_str();
								m_fileXML += "\\";
								m_fileXML += sJobInfos.cFileName;
								m_fileXML += "\\DATA\\";
								m_fileXML += sJobInfos2.cFileName;

								std::ifstream inputFile( m_fileXML.c_str(),std::ifstream::binary);
								if (inputFile)
								{
									inputFile.close();
									DevIOScreenMsg( DEVIO_SCR_BLACK, "\nFound IJINUS file: %s", sJobInfos.cFileName );
									m_connectedEquipments.pushIjinusEvent( m_fileXML.c_str(), sJobInfos.cFileName );
								}

								bNextFile2 = FindNextFile( hFirstFile2, &sJobInfos2 );
							}while(bNextFile2);

							FindClose( hFirstFile2 );
						}
					}
					else if (m_vtType == VTTYPE_NITROLOG)
					{
						std::string pathFileNitrolog;
						HANDLE hFirstFileNitrolog;
						BOOL bNextFileNitrolog;
						WIN32_FIND_DATA sJobInfosNitrolog;

						pathFileNitrolog = m_fileXML + "\\*.csv";
						hFirstFileNitrolog = FindFirstFile(pathFileNitrolog.c_str(), &sJobInfosNitrolog);
						if (hFirstFileNitrolog != INVALID_HANDLE_VALUE)
						{
							do
							{
								if (compareTime(sJobInfosNitrolog.ftLastWriteTime, now) || excludeFile(sJobInfosNitrolog.cFileName))
								{
									bNextFileNitrolog = FindNextFile(hFirstFileNitrolog, &sJobInfosNitrolog);
									continue;
								}

								m_fileXML = m_pathXML.c_str();
								m_fileXML += "\\";
								m_fileXML += sJobInfos.cFileName;
								m_fileXML += "\\";
								m_fileXML += sJobInfosNitrolog.cFileName;

								std::ifstream inputFile(m_fileXML.c_str(), std::ifstream::binary);
								if (inputFile)
								{
									inputFile.close();
									DevIOScreenMsg(DEVIO_SCR_BLACK, "\nFound NITROLOG file: %s", sJobInfos.cFileName);
									m_connectedEquipments.pushNitrologEvent(m_fileXML.c_str(), sJobInfos.cFileName);
								}

								bNextFileNitrolog = FindNextFile(hFirstFileNitrolog, &sJobInfosNitrolog);
							} while (bNextFileNitrolog);

							FindClose(hFirstFileNitrolog);
						}
					}
					else if(m_vtType == VTTYPE_PROTIGHT || m_vtType == VTTYPE_PROTIGHT2)
					{
						DevIOScreenMsg( DEVIO_SCR_BLACK, "\nFound ProTight file: %s", sJobInfos.cFileName );
						m_connectedEquipments.pushProtightEvent( m_fileXML.c_str() );
					}
					else if(m_vtType == VTTYPE_MANG)
					{
						DevIOScreenMsg( DEVIO_SCR_BLACK, "\nFound Mang file: %s", m_fileXML.c_str() );
						m_connectedEquipments.pushIncomingCallEvent( m_fileXML.c_str() );
					}
					else if(m_vtType == VTTYPE_DTU2)
					{
						DevIOScreenMsg( DEVIO_SCR_BLACK, "\nFound DTU2 file: %s", m_fileXML.c_str() );
						m_connectedEquipments.pushIncomingCallEvent( m_fileXML.c_str() );
					}
					else if(m_vtType == VTTYPE_LERNE)
					{
						DevIOScreenMsg( DEVIO_SCR_BLACK, "\nFound LERNE file: %s", m_fileXML.c_str() );
						m_connectedEquipments.pushLerneEvent( m_fileXML.c_str() );
					}
					else if(m_vtType == VTTYPE_PCVUE)
					{
						DevIOScreenMsg( DEVIO_SCR_BLACK, "\nFound PCVUE file: %s", m_fileXML.c_str() );
						m_connectedEquipments.pushPcVueEvent( m_fileXML.c_str() );
					}
					else if(m_vtType == VTTYPE_XILOG)
					{
						DevIOScreenMsg( DEVIO_SCR_BLACK, "\nFound Xilog file: %s", m_fileXML.c_str() );
						m_connectedEquipments.pushXilogEvent( m_fileXML.c_str(), "");
					}
					else if(m_vtType == VTTYPE_SCHNEIDER)
					{
						DevIOScreenMsg( DEVIO_SCR_BLACK, "\nFound zip file: %s", m_fileXML.c_str() );
						m_connectedEquipments.pushIncomingCallEvent( m_fileXML.c_str() );
					}
					else if(m_vtType == VTTYPE_TAIGA)
					{
						DevIOScreenMsg( DEVIO_SCR_BLACK, "\nFound Taiga CSV file: %s", m_fileXML.c_str() );
						m_connectedEquipments.pushIncomingCallEvent( m_fileXML.c_str() );
					}
					else if (m_vtType == VTTYPE_CASIP)
					{
						DevIOScreenMsg(DEVIO_SCR_BLACK, "\nFound CASIP file: %s", m_fileXML.c_str());
						m_connectedEquipments.pushCasipEvent(m_fileXML.c_str());
					}
					else
					{
						DevIOScreenMsg( DEVIO_SCR_BLACK, "\nFound XML file: %s", m_fileXML.c_str() );
						m_connectedEquipments.pushIncomingCallEvent( m_fileXML.c_str() );
					}

					bNextFile = FindNextFile( hFirstFile, &sJobInfos );
				} while( bNextFile );

				FindClose( hFirstFile );
			}

			Sleep( 2000 );
		}
		catch ( Error & e )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n %s") % e;
		}
	}
	while ( !m_stopping );

	return DEVIO_OK;
}


void DevIOIEVTInterface::tokenize( std::vector<std::string> &Field, std::string header, std::string delim )
{
	while (header.size() != 0)
	{
		std::string::size_type p = header.find( delim );
		if (p == std::string::npos)
		{
			Field.push_back(header);
			header = "";
		}
		else
		{
			if(p == 0)
			{
				Field.push_back("");
				header.erase( 0, p + 1 );
			}
			else
			{
				Field.push_back(header.substr( 0, p )) ;
				header.erase( 0, p + 1 );
			}
		}
	}
}

//********************		TIMER	****************************
void DevIOIEVTInterface::timerTimeout(const DevIOTimerEvent & event)
{
	m_connectedEquipments.pushTimerInterfaceEvent( event );
}

void DevIOIEVTInterface::startTimer(unsigned long delay)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n TIMER::Waiting  %d s in INTERFACE")
		% (delay/1000);

	m_timer->start(delay);
}
//*****
void DevIOIEVTInterface::stopTimer()
{
	if( m_timer->isRunning())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Stop Timer s in INTERFACE");
		m_timer->stop();
	}
}

//-----------------------------------------------------------------------------
// class DevIOIEVTInterface::DevIOKitInitializer
//-----------------------------------------------------------------------------
DevIOIEVTInterface::DevIOKitInitializer::DevIOKitInitializer( const std::string & szInternalName, const std::string & szServerName )
{
	e_DEVIO_Status usErreur = (e_DEVIO_Status)DevIOOpen2( (PUCHAR)szInternalName.c_str(), (PUCHAR)szServerName.c_str(), MBX_FIFO );

	DevIOScreenMsg( DEVIO_SCR_RED, "\n <%s> - Server DevIO Connection %s \n",
					szInternalName.c_str(),
					DevIOStatus2Text(usErreur) );

	if( usErreur != DEVIO_OK ) throw InitError();
}

DevIOIEVTInterface::DevIOKitInitializer::~DevIOKitInitializer()
{
	DevIOClose();
}
}}