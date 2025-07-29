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
   #pragma warning( disable : 4786 4275 )
#endif

//DLLGEN
#include "stdafx.h"
#include <winsock.h>
#include "APIGEN.h"

#include "DevIOCreateThread.h"
#include "DevIOIELISAHInterface.h"

LRESULT CALLBACK wndProc(HWND hwnd,UINT message,WPARAM wParam,LPARAM lParam);


//-----------------------------------------------------------------------------
// DevIOIELISAHInterface class
//-----------------------------------------------------------------------------
PCSTR DevIOIELISAHInterface::m_szVersion = "V1.0";

// Parameter description repository
//  Expose here all possible parameters for command line, equipement interface, equipment, blocs and data
//  
DevIOParameterDescription DevIOIELISAHInterface::m_parametersDescription[] =
{
	// Command line parameters - MANDATORY
	{ ParamIeServer,					"-SERVER" },
	{ ParamIeName,						"-NAME" },
	{ ParamIeHandle,					"-HANDLE" },
	{ ParamIeNumber,					"-NUMBER" },
	{ ParamIeLog,						DEVIO_PREFIXE_LOG,	DevIOParameterDescription::NoValue },


	// Last parameter - MANDATORY
	{ ParamLast }
};

DevIOIELISAHInterface * DevIOIELISAHInterface::pLISAHInterface = 0;

DevIOIELISAHInterface::DevIOIELISAHInterface()
	: parameters( sizeof(m_parametersDescription) / sizeof(m_parametersDescription[0]), m_parametersDescription )
{
}


VOID DevIOIELISAHInterface::main( INT argc, CHAR *argv[] )
{
	pLISAHInterface = this;
	try
	{
		DevIOScreenSet( TRUE ); // à l'init on force l'affichage

		DevIOScreenMsg( DEVIO_SCR_RED, "(c) TECHNILOG 1999-2008 SIMPLE %s", m_szVersion );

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

				/*case DEVIO_RID_READ:
					m_connectedEquipments.pushReadWriteDataEvent( request );
					break;*/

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
		while(( usErreur == DEVIO_OK ) || ( usErreur == DEVIO_NO_DATA )); // Step 12 ..... coucou saly 

		m_connectedEquipments.stopEventProcessing();

		DevIOTimerUninit();
	}
	catch( const InitError & )
	{
		// en erreur de lancement !!
		Beep( 1000,1000 );
		Sleep( 5000 );
	}
}

VOID DevIOIELISAHInterface::setup( DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest )
{
	// Store path for description display in trace mode
	DevIOSetDataBasePath( setupRequest->pszDataBase );

	DevIOScreenMsgLog( m_bLog, (PSZ)m_szInternalName.c_str(), DEVIO_DEFAULT_LOG_SIZE );
	DevIOScreenSet( setupRequest->sEquipmentInterface.bScreen ); // à l'init on force l'affichage

	m_dataBasePath = setupRequest->pszDataBase;

	if( ! regClass() )
	{
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_NO_OK;
		return;
	}

	setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
}
BOOL DevIOIELISAHInterface::regClass()
{
    char title[500];

    GetConsoleTitleA( title, 500 ); 
	HWND hwndConsole = FindWindowA( NULL, title );

	m_hInstance = (HINSTANCE)GetWindowLong(hwndConsole, GWL_HINSTANCE);

	WNDCLASS wndClass;
	wndClass.style=CS_HREDRAW|CS_VREDRAW;
	wndClass.lpfnWndProc=wndProc;
	wndClass.cbClsExtra=0;
	wndClass.cbWndExtra=0;
	wndClass.hInstance=m_hInstance;
	wndClass.hIcon=LoadIcon(m_hInstance ,IDI_APPLICATION);
	wndClass.hCursor=LoadCursor(m_hInstance ,IDC_ARROW);
	wndClass.hbrBackground=(HBRUSH)GetStockObject(WHITE_BRUSH);
	wndClass.lpszMenuName=NULL;
	wndClass.lpszClassName=TEXT(WNDCLASSENAME);

	if( !RegisterClass(&wndClass) )
	{
		DevIOScreenMsg( DEVIO_SCR_RED, "\n Error RegisterClass : %s",TEXT(WNDCLASSENAME));
		return FALSE;
	}
return TRUE;
}

LRESULT CALLBACK wndProc(HWND hwnd,UINT message,WPARAM wParam,LPARAM lParam)
{
	if( message == WM_COLLECT_FINISH )
	{
		DevIOScreenMsg(DEVIO_SCR_BLACK, "\n pushHwndEvent ! ; hwnd : %i ; message : %i ; wParam : %i ", hwnd, message, wParam);

		DevIOIELISAHInterface::global().connectedEquipments().pushHwndEvent(hwnd, message, wParam, lParam);
	}
return TRUE;
}

HINSTANCE DevIOIELISAHInterface::getHinstance()
{
	return m_hInstance;
}


//-----------------------------------------------------------------------------
// class DevIOIELISAHInterface::DevIOKitInitializer
//-----------------------------------------------------------------------------
DevIOIELISAHInterface::DevIOKitInitializer::DevIOKitInitializer( const std::string & szInternalName, const std::string & szServerName )
{
	e_DEVIO_Status usErreur = (e_DEVIO_Status)DevIOOpen( (PUCHAR)szInternalName.c_str(), (PUCHAR)szServerName.c_str() );

	DevIOScreenMsg( DEVIO_SCR_RED, "\n <%s> - Server DevIO Connection %s \n",
					szInternalName.c_str(),
					DevIOStatus2Text(usErreur) );

	if( usErreur != DEVIO_OK ) throw InitError();
}

DevIOIELISAHInterface::DevIOKitInitializer::~DevIOKitInitializer()
{
	DevIOClose();
}