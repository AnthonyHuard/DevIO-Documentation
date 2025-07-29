// #include "include\envtech.hpp"
#ifdef _MSC_VER
#pragma warning( disable : 4275 )
#endif

#ifdef TECH_WIN32
   #pragma warning( disable : 4251 4275 )
#endif

#include "ntservice.h"
#include "ntserviceerror.h"
#include <DevIOKitFormat.h>

//#include "ntservice\ntservicei18n.hpp"
#define TI18N_CATALOG TI18N_MODULE_NTSERVICE

NtService * NtService::m_ntService = 0;
const std::string NtService::m_consoleModeToken = "-consoleMode";
const std::string NtService::m_serviceModeToken = "-serviceMode";
const std::string NtService::m_installServiceToken = "-installService";
const std::string NtService::m_uninstallServiceToken = "-uninstallService";
const std::string NtService::m_startServiceToken = "-startService";
const std::string NtService::m_stopServiceToken = "-stopService";
const std::string NtService::m_serviceNameToken = "-serviceName";
const std::string NtService::m_serviceDisplayNameToken = "-serviceDisplayName";

#ifndef SERVICE_CONTROL_PRESHUTDOWN
#	define SERVICE_CONTROL_PRESHUTDOWN		0x0000000F
#endif

#ifndef SERVICE_ACCEPT_PRESHUTDOWN
#	define SERVICE_ACCEPT_PRESHUTDOWN		0x00000100
#endif

NtService::NtService(int &argc, char **argv, PauseSupport pauseSupport, std::string defaultServiceName)
: m_argc( argc )
, m_argv( argv )
, m_pauseSupport( pauseSupport )
, m_mode( ConsoleMode )
, m_serviceName( defaultServiceName )
, m_serviceDisplayName( defaultServiceName )
{
	//TECH_TRACE_FUNC(  "NtService::NtService_DF",
	//	     "NtService::NtService" );

	// Une seule instance de NtService peut être créée
	if ( m_ntService )
	{
		//TECH_TRACE_OUT(   "NtService::NtService_ERR",
		//	<< "Erreur: il est interdit de creer plus d'un NtService"
		//	<< std::endl );
		throw NtServiceErrorMoreThanOneService::create("Il est interdit de creer plus d'un NtService");
	}

	parseArgs();
}

NtService::~NtService()
{
	m_ntService = 0;
}

std::string NtService::serviceName() const
{
	return m_serviceName;
}

std::string NtService::serviceDisplayName() const
{
	return m_serviceDisplayName;
}

NtService::Mode NtService::mode() const
{
	return m_mode;
}

void NtService::start()
{
	//TECH_TRACE_FUNC(  "NtService::start_DF",
	//	     "NtService::start" );

	switch ( m_mode )
	{
		case ServiceMode:
		{
			// Enregistrer la fonction NtService::serviceMain()
			m_serviceTableEntry[0].lpServiceName = const_cast<char *>(m_serviceName.c_str());
			m_serviceTableEntry[0].lpServiceProc = serviceMainStatic;
			m_serviceTableEntry[1].lpServiceName = 0;
			m_serviceTableEntry[1].lpServiceProc = 0;

			// Démarrer la fonction NtService::serviceMain()
			if ( StartServiceCtrlDispatcher( m_serviceTableEntry ) == 0 )
			{
				throw NtServiceErrorSystem::create(GetLastError(), "StartServiceCtrlDispatcher");
			}
			break;
		}

		case ConsoleMode:
		{
			// Enregistrer la fonction NtService::consoleCtrlHandler()
			if ( SetConsoleCtrlHandler( consoleCtrlHandlerStatic, true ) == 0 )
			{
				throw NtServiceErrorSystem::create(GetLastError(), "SetConsoleCtrlHandler");
			}

			// Appeler le thread principal
			mainServiceThread(m_argc, m_argv);
			break;
		}

		case InstallServiceMode:
		{
			installService();
			break;
		}

		case UninstallServiceMode:
		{
			uninstallService();
			break;
		}

		case StartServiceMode:
		{
			startService();
			break;
		}

		case StopServiceMode:
		{
			stopService();
			break;
		}
	}
}

void NtService::state(State state)
{
	//TECH_TRACE_FUNC(  "NtService::state_DF",
	//	     "NtService::state" );

	switch ( m_mode )
	{
		case ServiceMode:
		{
			switch ( state )
			{
				case Running:
				{
					m_status.dwCurrentState = SERVICE_RUNNING;
					break;
				}

				case PausePending:
				{
					m_status.dwCurrentState = SERVICE_PAUSE_PENDING;
					break;
				}

				case Paused:
				{
					m_status.dwCurrentState = SERVICE_PAUSED;
					break;
				}

				case ContinuePending:
				{
					m_status.dwCurrentState = SERVICE_CONTINUE_PENDING;
					break;
				}

				case StopPending:
				{
					m_status.dwCurrentState = SERVICE_STOP_PENDING;
					break;
				}
			}

			if ( SetServiceStatus( m_statusHandle, &m_status ) == 0 )
			{
				throw NtServiceErrorSystem::create(GetLastError(), "SetServiceStatus");
			}
			break;
		}

		case ConsoleMode:
		{
			if ( state == StopPending )
			{
				// Supprimer l'enregistrement de la fonction NtService::consoleCtrlHandler()
				if ( SetConsoleCtrlHandler( consoleCtrlHandlerStatic, false ) == 0 )
				{
					throw NtServiceErrorSystem::create(GetLastError(), "SetConsoleCtrlHandler");
				}
			}
			break;
		}
	}
}

NtService & NtService::service()
{
	return *m_ntService;
}

void NtService::parseArgs()
{
	// Analyser les arguments
	Args args;
	for ( int i = 1; i != m_argc; ++i )
	{
		args.push_back( m_argv[i] );
	}

	parseArgsForServiceName(args);
	parseArgsForServiceDisplayName(args);
	parseArgsForMode(args);

	// Construire la ligne d'arguments du service
	for ( Args::const_iterator it = args.begin(); it != args.end(); ++it )
	{
		if ( it->find_first_of(" \t") != Args::value_type::npos )
		{
			m_serviceArgs += " \"" + *it + "\"";
		}
		else
		{
			m_serviceArgs += " " + *it;
		}
	}
}

void NtService::parseArgsForServiceName(Args & args)
{
	Args::iterator it = std::find( args.begin(), args.end(), m_serviceNameToken );
	if ( it != args.end() )
	{
		++it;

		if ( it == args.end() )
		{
			throw NtServiceErrorMessage::create( DevIO::kit::FormatedString("Erreur de syntaxe: l'argument %s doit être suivi du nom du service.")
					% m_serviceNameToken );
		}

		m_serviceName = *it;
	}
	else if ( m_serviceName.empty() )
	{
		throw NtServiceErrorMessage::create( DevIO::kit::FormatedString("Erreur de syntaxe: l'argument %s n'est pas présent.")
					% m_serviceNameToken );
	}
}

void NtService::parseArgsForServiceDisplayName(Args & args)
{
	Args::iterator it = std::find( args.begin(), args.end(), m_serviceDisplayNameToken );
	if ( it != args.end() )
	{
		it = args.erase( it );

		if ( it == args.end() )
		{
			throw NtServiceErrorMessage::create( DevIO::kit::FormatedString("Erreur de syntaxe: l'argument %s doit être suivi du nom visible du service.")
							% m_serviceDisplayNameToken );
		}

		m_serviceDisplayName = *it;
		args.erase( it );
	}
}

void NtService::parseArgsForMode(Args & args)
{
	bool modeSelected = false;
	Args::iterator it = args.begin();
	while ( it != args.end() )
	{
		if ( !modeSelected )
		{
			if ( *it == m_consoleModeToken )
			{
				m_mode = ConsoleMode;
				modeSelected = true;
			}
			else if ( *it == m_serviceModeToken )
			{
				m_mode = ServiceMode;
				modeSelected = true;
			}
			else if ( *it == m_installServiceToken )
			{
				m_mode = InstallServiceMode;
				modeSelected = true;
			}
			else if ( *it == m_uninstallServiceToken )
			{
				m_mode = UninstallServiceMode;
				modeSelected = true;
			}
			else if ( *it == m_startServiceToken )
			{
				m_mode = StartServiceMode;
				modeSelected = true;
			}
			else if ( *it == m_stopServiceToken )
			{
				m_mode = StopServiceMode;
				modeSelected = true;
			}

			if ( modeSelected )
			{
				it = args.erase( it );
			}
			else
			{
				++it;
			}
		}
		else
		{
			if (  (*it == m_consoleModeToken) ||
					(*it == m_serviceModeToken) ||
					(*it == m_installServiceToken) ||
					(*it == m_uninstallServiceToken) ||
					(*it == m_startServiceToken) ||
					(*it == m_stopServiceToken)
				)
			{
				std::string exclusiveArgs
						=        m_consoleModeToken
						+ ", " + m_serviceModeToken
						+ ", " + m_installServiceToken
						+ ", " + m_uninstallServiceToken
						+ ", " + m_startServiceToken
						+ ", " + m_stopServiceToken;
				throw NtServiceErrorMessage::create( DevIO::kit::FormatedString("Erreur de syntaxe: un seul des arguments %s doit être présent.")
								% exclusiveArgs );
			}

			++it;
		}
	}
}

void WINAPI NtService::serviceMainStatic(DWORD argc, LPSTR * argv)
{
	m_ntService->serviceMain(argc, argv);
}

void NtService::serviceMain(DWORD argc, LPSTR * argv)
{
	//TECH_TRACE_FUNC(  "NtService::serviceMain_DF",
	//	     "NtService::serviceMain" );

	try
	{
		// Enregistrer la fonction NtService::serviceCtrlHandler()
		m_statusHandle = RegisterServiceCtrlHandlerEx( m_serviceName.c_str(), serviceCtrlHandlerStatic, 0 );
		if ( m_statusHandle == 0)
		{
			throw NtServiceErrorSystem::create(GetLastError(), "RegisterServiceCtrlHandler");
		}

		// Indiquer que le service est en cours de démarrage:
		m_status.dwServiceType = SERVICE_WIN32_OWN_PROCESS | SERVICE_INTERACTIVE_PROCESS;
		m_status.dwCurrentState = SERVICE_START_PENDING;
		m_status.dwControlsAccepted = SERVICE_ACCEPT_STOP | SERVICE_ACCEPT_SHUTDOWN | SERVICE_ACCEPT_PRESHUTDOWN;
		if ( m_pauseSupport == AcceptPause ) m_status.dwControlsAccepted |= SERVICE_ACCEPT_PAUSE_CONTINUE;
		m_status.dwWin32ExitCode = 0;
		m_status.dwServiceSpecificExitCode = 0;
		m_status.dwCheckPoint = 0;
		m_status.dwWaitHint = 60000;
		if ( SetServiceStatus( m_statusHandle, &m_status ) == 0 )
		{
			throw NtServiceErrorSystem::create(GetLastError(), "SetServiceStatus");
		}

		// Appeler le thread principal
		try
		{
			mainServiceThread(m_argc, m_argv);
		}
		catch (ServNT::Error &)
		{
			//TECH_TRACE_OUT(   "NtService::serviceMain_ERR",
			//				<< "Exception dans le thread principal du service:" << std::endl
			//				<< FormatForTrace(e) << std::endl );
		}
#ifndef _DEBUG
		catch (...)
		{
			//TECH_TRACE_OUT(   "NtService::serviceMain_ERR",
			//			<< "Exception inconnue dans le thread principal du service"
			//			<< std::endl );
		}
#endif //_DEBUG

		// Indiquer que le service est arrêté:
		m_status.dwCurrentState = SERVICE_STOPPED;
		if ( SetServiceStatus( m_statusHandle, &m_status ) == 0 )
		{
			throw NtServiceErrorSystem::create(GetLastError(), "SetServiceStatus");
		}
	}
	catch (ServNT::Error &)
	{
		//TECH_TRACE_OUT(   "NtService::serviceMain_ERR",
		//	<< "Exception dans:" << std::endl
		//	<< FormatForTrace(e) << std::endl );
	}
}

DWORD WINAPI NtService::serviceCtrlHandlerStatic(DWORD controlCode, DWORD dwEventType, LPVOID lpEventData, LPVOID lpContext)
{
	return m_ntService->serviceCtrlHandler(controlCode, dwEventType, lpEventData, lpContext);
}

DWORD NtService::serviceCtrlHandler(DWORD controlCode, DWORD dwEventType, LPVOID lpEventData, LPVOID lpContext)
{
	//TECH_TRACE_FUNC(  "NtService::serviceCtrlHandler_DF",
	//	     "NtService::serviceCtrlHandler" );

	try
	{
		try
		{
			switch( controlCode )
			{
				case SERVICE_CONTROL_STOP:
				case SERVICE_CONTROL_SHUTDOWN:
				case SERVICE_CONTROL_PRESHUTDOWN:
				{
					signalMainServiceThread( Stop );
					break;
				}

				case SERVICE_CONTROL_PAUSE:
				{
					signalMainServiceThread( Pause );
					break;
				}

				case SERVICE_CONTROL_CONTINUE:
				{
					signalMainServiceThread( Continue );
					break;
				}
			}
		}
		catch (ServNT::Error &)
		{
			//TECH_TRACE_OUT(   "NtService::serviceCtrlHandler_ERR",
			//	<< "Exception dans la fonction signal du service:" << std::endl
			//	<< FormatForTrace(e) << std::endl );
		}
#ifndef _DEBUG
		catch (...)
		{
			//TECH_TRACE_OUT(   "NtService::serviceCtrlHandler_ERR",
			//		<< "Exception inconnue dans la fonction signal du service"
			//		<< std::endl );
		}
#endif //_DEBUG

		if ( SetServiceStatus( m_statusHandle, &m_status ) == 0 )
		{
			throw NtServiceErrorSystem::create(GetLastError(), "SetServiceStatus");
		}
	}
	catch (ServNT::Error &)
	{
		//TECH_TRACE_OUT(   "NtService::serviceCtrlHandler_ERR",
		//	<< "Exception dans:" << std::endl
		//	<< FormatForTrace(e) << std::endl );
	}

	return NO_ERROR;
}

BOOL WINAPI NtService::consoleCtrlHandlerStatic(DWORD controlCode)
{
	return m_ntService->consoleCtrlHandler(controlCode);
}

bool NtService::consoleCtrlHandler(DWORD controlCode)
{
	//TECH_TRACE_FUNC(  "NtService::consoleCtrlHandler_DF",
	//	     "NtService::consoleCtrlHandler" );

	bool result = false;

	try
	{
		switch ( controlCode )
		{
			case CTRL_BREAK_EVENT:
			{
				signalMainServiceThread( Break );
				result = TRUE;
				break;
			}

			case CTRL_C_EVENT:
			{
				signalMainServiceThread( Interrupt );
				result = TRUE;
				break;
			}

			case CTRL_CLOSE_EVENT:
			case CTRL_SHUTDOWN_EVENT:
			case CTRL_LOGOFF_EVENT:
			{
				signalMainServiceThread( Stop );
				result = TRUE;
				break;
			}
		}
	}
	catch (ServNT::Error &)
	{
		//TECH_TRACE_OUT(   "NtService::consoleCtrlHandler_ERR",
		//	<< "Exception dans la fonction signal du service:" << std::endl
		//	<< FormatForTrace(e) << std::endl );
	}
#ifndef _DEBUG
	catch (...)
	{
		//TECH_TRACE_OUT(   "NtService::consoleCtrlHandler_ERR",
		//	<< "Exception inconnue dans la fonction signal du service"
		//	<< std::endl );
	}
#endif //_DEBUG

	return result;
}

void NtService::installService()
{
	//TECH_TRACE_FUNC(  "NtService::installService_DF",
	//	     "NtService::installService" );

	std::string serviceFileName = "\"" + fullPathToSelf() + "\" " + m_serviceModeToken + m_serviceArgs;

	// Obtenir le manager de service
	ServiceHandle hManager( openSCManager(SC_MANAGER_CREATE_SERVICE) );

	// Creer le service
	ServiceHandle hService( CreateService( hManager,
					 m_serviceName.c_str(),
					 m_serviceDisplayName.c_str(),
					 SERVICE_ALL_ACCESS,
					 SERVICE_WIN32_OWN_PROCESS | SERVICE_INTERACTIVE_PROCESS,
					 SERVICE_AUTO_START,
					 SERVICE_ERROR_NORMAL,
					 serviceFileName.c_str(),
					 0,
					 0,
					 0,
					 0,
					 0 ) );
	if ( hService == 0 )
	{
		throw NtServiceErrorSystem::create(GetLastError(), "CreateService");
	}
}

void NtService::uninstallService()
{
	//TECH_TRACE_FUNC(  "NtService::uninstallService_DF",
	//	     "NtService::uninstallService" );

	// Obtenir le manager de service
	ServiceHandle hManager( openSCManager(SC_MANAGER_CONNECT) );

	// Obtenir le service
	ServiceHandle hService( openService(hManager, m_serviceName.c_str(), DELETE) );

	// Supprimer le service
	if ( DeleteService( hService ) == 0 )
	{
		throw NtServiceErrorSystem::create(GetLastError(), "DeleteService");
	}
}

void NtService::startService()
{
	//TECH_TRACE_FUNC(  "NtService::startService_DF",
	//	     "NtService::startService" );

	// Obtenir le manager de service
	ServiceHandle hManager( openSCManager(SC_MANAGER_CONNECT) );

	// Obtenir le service
	ServiceHandle hService( openService(hManager, m_serviceName.c_str(), SERVICE_START) );

	// Demarrer le service
	if ( StartService(hService, 0, 0) == 0 )
	{
		throw NtServiceErrorSystem::create(GetLastError(), "StartService");
	}

	// Attendre la fin du démarrage
	waitForServiceState(WaitForRunning);
}

void NtService::stopService()
{
	//TECH_TRACE_FUNC(  "NtService::stopService_DF",
	//	     "NtService::stopService" );

	// Obtenir le manager de service
	ServiceHandle hManager( openSCManager(SC_MANAGER_CONNECT) );

	// Obtenir le service
	ServiceHandle hService( openService(hManager, m_serviceName.c_str(), SERVICE_STOP) );

	// Stopper le service
	SERVICE_STATUS status;
	if ( ControlService(hService, SERVICE_CONTROL_STOP, &status) == 0 )
	{
		throw NtServiceErrorSystem::create(GetLastError(), "ControlService");
	}

	// Attendre la fin du démarrage
	waitForServiceState(WaitForStopped);
}

void NtService::waitForServiceState(WaitedState waitedState)
{
	DWORD waitedStatusState;
	std::string stateName;

	switch ( waitedState )
	{
		case WaitForRunning:
		{
			waitedStatusState = SERVICE_RUNNING;
			stateName = "démarré";
			break;
		}

		case WaitForStopped:
		{
			waitedStatusState = SERVICE_STOPPED;
			break;
		}
	}

	// Obtenir le manager de service
	ServiceHandle hManager( openSCManager(SC_MANAGER_CONNECT) );

	// Obtenir le service
	ServiceHandle hService( openService(hManager, m_serviceName.c_str(), SERVICE_QUERY_STATUS) );

	while ( true )
	{
		// Interroger le service:
		SERVICE_STATUS status;
		if ( QueryServiceStatus(hService, &status) == 0 )
		{
			throw NtServiceErrorSystem::create(GetLastError(), "QueryServiceStatus");
		}

		if ( status.dwCurrentState == waitedStatusState )
		{
			// Fin de l'attente:
			break;
		}
		else if ( status.dwCurrentState == SERVICE_STOPPED )
		{
			// Etat stable qui ne pourra jamais atteindre wantedState
			throw NtServiceErrorMessage::create( DevIO::kit::FormatedString("Le service s'est arrêté avant d'atteindre l'état %s.")
							% stateName );
		}
		else
		{
			// Attendre 1/2 seconde
			Sleep( 500 );
		}
	}
}

SC_HANDLE NtService::openSCManager(DWORD desiredAccess)
{
	ServiceHandle hManager( OpenSCManager(0, 0, desiredAccess) );
	if ( hManager == 0 )
	{
		throw NtServiceErrorSystem::create(GetLastError(), "OpenSCManager");
	}
	return hManager.release();
}

SC_HANDLE NtService::openService(SC_HANDLE hManager, const char * serviceName, DWORD desiredAccess)
{
	ServiceHandle hService( OpenService(hManager, serviceName, desiredAccess) );
	if ( hService == 0 )
	{
		throw NtServiceErrorSystem::create(GetLastError(), "OpenService");
	}
	return hService.release();
}

std::string NtService::fullPathToSelf()
{
	//TECH_TRACE_FUNC(  "NtService::fullShortPathToSelf_DF",
	//	     "NtService::fullShortPathToSelf" );

	char buffer[MAX_PATH];
	DWORD size = GetModuleFileName( 0, buffer, sizeof(buffer) );
	if ( size == 0 )
	{
		throw NtServiceErrorSystem::create(GetLastError(), "GetModuleFileName");
	}

	return std::string(buffer, size);
}
