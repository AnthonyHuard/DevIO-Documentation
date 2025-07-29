//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4251 )
#endif

#include <winsock2.h> // must be included before windows.h
#include "Interface.h"
#include "EventConnect.h"
#include "EventReadWriteData.h"
#include "EventWindowsMessage.h"
#include "ActionFocas.h"
#include <DevIOKitTrace.h>
#include <DevIoKitValue.h>

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h> 
#include <conio.h>

#include <sys\types.h>
#include <sys\stat.h>

#include <vector>
#include <set>

#include <memory>
#include <boost/regex.hpp>

namespace DevIO { namespace Focas {

//-----------------------------------------------------------------------------
// class Interface
//-----------------------------------------------------------------------------
PCSTR Interface::m_szVersion = "V1.0";

DevIOParameterDescription Interface::m_parametersDescription[] =
{
	// Paramètres de la ligne de commande
	{ ParamIeServer,					"-SERVER" },
	{ ParamIeName,						"-NAME" },
	{ ParamIeLog,						DEVIO_PREFIXE_LOG,	DevIOParameterDescription::NoValue },

	// Paramètres de l'interface équipement
	{ ParamIeDLL,						"-DLL" },
	{ ParamIeConnectTO,					"-CTO" },

	// Paramètres de l'interface équipement, ou des équipements
	{ ParamIePort,						"-PORT",			DEVIO_PARAMETER_NUMBER(3010) },
	{ ParamIeThreadCount,				"-THC",				DEVIO_PARAMETER_NUMBER(-1) },
	{ ParamIeUnsolicited,				"-UNSOL",			DevIOParameterDescription::NoValue },
	{ ParamIeSimulate,					"-SIM",				DevIOParameterDescription::NoValue },

	// Paramètres de l'équipement

	// Adresses des données

	// Paramètres des données
	{ ParamEsBinaryMacro,				"-BIN",				DevIOParameterDescription::NoValue },

	// Adresses des données historiques

	// Dernier paramètre
	{ ParamLast }
};

Interface * Interface::pInterface = 0;

Interface::Interface()
	: parameters( sizeof(m_parametersDescription) / sizeof(m_parametersDescription[0]), m_parametersDescription )
	, m_defaultTimeout( 5000 )
	, m_defaultMaxRetry( 3 )
	, m_connectTimeout( 0UL )
	, m_unsolicited( false )
{
}

VOID Interface::main(INT argc, CHAR *argv[])
{
	pInterface = this;

	try
	{
		DevIOScreenSet(TRUE); // à l'init on force l'affichage

		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "(c) TECHNILOG 1999-2014 SINCOM %s" ) % m_szVersion;

		if (!parameters[ParamIeServer].in(argc, argv).getValue(m_szServerName) ||
			!parameters[ParamIeName].in(argc, argv).getValue(m_szInternalName) )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Bad parameters");
			throw InitError::create("Error: Bad parameters");
		}

		Initializer initializer(m_szInternalName, m_szServerName);

		m_bLog = parameters[ParamIeLog].in(argc, argv).isSet();

		// Démarrer les threads
		DevIOTimerInit(FALSE); // Pb de deadlock entre les timers et modbus ip sinon
		eventManager.startEventProcessing();

		DevIOAutoRequest<DEVIO_SRV_HEADER> stopRequest;
		e_DEVIO_Status usErreur;

		do
		{
			// on est déclaré dans le système DEVIO
			// on se place à l'écoute de demandes issues du serveur
			DevIOAutoRequest<DEVIO_SRV_HEADER> request = DevIOAutoRequestGeneric::waitForRequest(
				m_szInternalName.c_str(), m_szServerName.c_str(), usErreur );

			if ( usErreur == DEVIO_OK )
			{
				// on traite la demande.
				switch ( request.rid() )
				{
					case DEVIO_RID_INIT_INTERFACE_EQUIPMENT :
						// initialisation de l'interface equipement
						setup(request);
						break;

					case DEVIO_RID_EQUIPMENT:
						// commande de connexion/déconnexion logique équipement
						connectOrDisconnect( request );
						break;

					case DEVIO_RID_READ:
					case DEVIO_RID_WRITE:
						// lecture/écriture de données
						eventManager.pushEvent( new EventReadWriteData( request ) );
						break;

					case DEVIO_RID_READ_DAYTIME:
					case DEVIO_RID_WRITE_DAYTIME:
						request->sStatus.usBoard = DEVIO_OK;
						request->sStatus.usEquipmentInterface = DEVIO_OK;
						break;

					case DEVIO_RID_HISTORICAL:
						// lecture d'historique
						break;

					case DEVIO_RID_FILE:
						// lecture/écriture de fichier
						break;

					case DEVIO_RID_DISCOVERY:
						// auto-découverte
						break;

					case DEVIO_RID_STOP :
						// arret de l'interface
						usErreur = DEVIO_WAIT_INIT; 
						stopRequest = request;
						break;

					default :
						// la demande est inconnue : on signale l'erreur dans le statut
						request->sStatus.usEquipmentInterface = DEVIO_NOT_SUPPORTED;
				}

				if ( request->sStatus.usEquipmentInterface != DEVIO_OK )
				{
					// arret de l'interface
					usErreur = DEVIO_WAIT_INIT;
				}
			}
		}
		while( (usErreur == DEVIO_OK) || (usErreur == DEVIO_NO_DATA) );

		// Arrêter les threads
		eventManager.stopEventProcessing();

		equipments.clear();

		DevIOTimerUninit();
	}
	catch (const InitError &)
	{
		// en erreur de lancement !!
		Beep(1000,1000);
		Sleep(5000);
	}
}

VOID Interface::setup(DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest)
{
	DevIOSetDataBasePath(setupRequest->pszDataBase);
	DevIOScreenMsgLog(m_bLog, (PSZ)m_szInternalName.c_str(), DEVIO_DEFAULT_LOG_SIZE);
	DevIOScreenSet(setupRequest->sEquipmentInterface.bScreen);

	m_dataBasePath = setupRequest->pszDataBase;

	m_defaultTimeout = setupRequest->sEquipmentInterface.ulTimeOut;
	m_defaultMaxRetry = setupRequest->sEquipmentInterface.usMaxRetry;

	DevIOParameter connectTimeoutParam = parameters[ Interface::ParamIeConnectTO ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments );
	if ( connectTimeoutParam.isSet() )
		connectTimeoutParam.getValue( m_connectTimeout );

	parameters[ ParamIePort ].in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments ).getValue( m_hostPort );
	m_simulate = parameters[ParamIeSimulate].in((PCSTR) setupRequest->sEquipmentInterface.aucArguments).isSet();

	short threadCount;
	parameters[ ParamIeThreadCount ].in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments ).getValue( threadCount );
	ActionFocas::prepareJobThreads(threadCount);

	char buffer[ 256 ];
	if ( gethostname( buffer, sizeof(buffer) ) != 0 )
	{
		int error = WSAGetLastError();
//		throw RpcHost::RpcError::create( DevIO::kit::FormatedString("Erreur: gethostname()=%s") % error );
	}

	m_hostName = buffer;

	setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
	m_unsolicited = parameters[ParamIeUnsolicited].in((PCSTR) setupRequest->sEquipmentInterface.aucArguments).isSet();

	registerWindowClass();
}

void Interface::connectOrDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
{
	if ( connectRequest->usNumberOfEquipment != 1 )
	{
		connectRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_CONFIG;
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n No equipment to connect or disconnect");
		return;
	}

	switch ( connectRequest->sIoCtrl.usClass )
	{
		case DEVIO_CNX:
		{
			eventManager.pushEvent( new EventConnect(connectRequest) );
			break;
		}

		case DEVIO_DISCNX:
		{
			eventManager.pushEvent( new EventDisconnect(connectRequest) );
			break;
		}

		default:
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Unsupported request");
			connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_NOT_SUPPORTED;
	}
}

LRESULT CALLBACK windowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message > WM_APP )
		Interface::global().eventManager.pushEvent( new EventWindowsMessage(hwnd, message, wParam, lParam) );

	return TRUE;
}

bool Interface::registerWindowClass()
{
    char title[500];

    GetConsoleTitleA( title, 500 ); 
	HWND hwndConsole = FindWindowA( NULL, title );

	m_hInstance = (HINSTANCE)GetWindowLongPtr(hwndConsole, GWLP_HINSTANCE);

	WNDCLASS wndClass;
	wndClass.style = CS_HREDRAW | CS_VREDRAW;
	wndClass.lpfnWndProc = windowProc;
	wndClass.cbClsExtra = 0;
	wndClass.cbWndExtra = 0;
	wndClass.hInstance = m_hInstance;
	wndClass.hIcon = LoadIcon(m_hInstance ,IDI_APPLICATION);
	wndClass.hCursor = LoadCursor(m_hInstance ,IDC_ARROW);
	wndClass.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
	wndClass.lpszMenuName = NULL;
	wndClass.lpszClassName = TEXT("FocasWindowClass");

	if( !RegisterClass(&wndClass) )
	{
		DevIOScreenMsg( DEVIO_SCR_RED, "\n Error RegisterClass");
		return false;
	}
	m_hwnd = CreateWindow(	TEXT("FocasWindowClass"),
								TEXT(""),
								WS_DISABLED,
								0,0,0,0,
								(HWND)NULL,
								(HMENU)NULL,
								m_hInstance,
								(LPVOID)NULL );

	m_windowMessageThread.start(this, &Interface::windowMessageProcessing);

	return true;
}

DWORD Interface::windowMessageProcessing(LPVOID)
{
	MSG msg;
	while ( GetMessage( &msg, m_hwnd, 0, 0 ) )
	{
		TranslateMessage(&msg); 
		DispatchMessage(&msg); 
	}

	return 0;
}

//-----------------------------------------------------------------------------
// class Initializer
//-----------------------------------------------------------------------------
Interface::Initializer::Initializer(const std::string & szInternalName, const std::string & szServerName)
{
	WORD wVersionVoulue = MAKEWORD( 2, 2 );

	WSADATA	data;
	WSAStartup( wVersionVoulue, &data );

	e_DEVIO_Status usErreur = (e_DEVIO_Status) DevIOOpen( (PUCHAR)szInternalName.c_str(), (PUCHAR)szServerName.c_str() );

	DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n(c) TECHNILOG 1999-2014 SINCOM %s" ) % m_szVersion;
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n <%s> - Server DevIO Connection %s \n")
		% szInternalName % DevIOStatus2Text(usErreur);

	if ( usErreur != DEVIO_OK ) throw InitError::create("Error: Initialization error");
}

Interface::Initializer::~Initializer()
{
	DevIOClose();
}

} }
