//----------------------------------------------------------------------------|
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
//----------------------------------------------------------------------------|

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 )
#endif

#include "stdafx.h"
#include "Interface.h"
#include "EventConnect.h"
#include "EventReadHistorical.h"
#include "EventReadWriteData.h"

namespace DevIO { namespace PhabitatIE
{
class InitError : public ServNT::ErrorMessage<InitError> {};

//-----------------------------------------------------------------------------
// class Interface
//-----------------------------------------------------------------------------
PCSTR  Interface::m_szVersion = "V1.0";

DevIOParameterDescription Interface::m_parametersDescription[] =
{
	// Paramètres de la ligne de commande
	{ ParamIeServer,					"-SERVER" },
	{ ParamIeName,						"-NAME" },
	{ ParamIeLog,						DEVIO_PREFIXE_LOG,	DevIOParameterDescription::NoValue	},
	// Paramètres des interfaces
	{ ParamIeIhdc,						"-IHDC",			DevIOParameterDescription::NoValue	},
	{ ParamIeBaseUrl,					"-BASEURL",			"https://engie-c3iot.okta.com/"		},
	{ ParamIeIndexUrl,					"-INDEXURL",		"https://nemocollect-stage.c3iot.com/api/1/engie-nemo-collect/QA1/"},
	{ ParamIeEnvUrl,					"-ENVURL"												},
	{ ParamIeAppId,						"-APPID"												},
	{ ParamIeUser,						"-USER"													},
	{ ParamIePwd,						"-PWD"													},
	{ ParamIeEqInactivityTimeout,		"-IT",				DEVIO_PARAMETER_NUMBER(60)			},
	{ ParamMaxDay,						"-MAXD",			DEVIO_PARAMETER_NUMBER(0)			},
	{ ParamIeVerbose,					"-VERBOSE",			DevIOParameterDescription::NoValue	},
	{ ParamIeAuthMethod,				"-AUTHMET",			"app/template_saml_2_0/"			},
	{ ParamIeUnsollRead,				"-UR",				DevIOParameterDescription::NoValue	},
	{ ParamIeAcceptUnavailableData,		"-AUD",				DevIOParameterDescription::NoValue	},
	// Dernier paramètre
	{ ParamLast }
};

Interface * DevIO::PhabitatIE::Interface::pInterface = 0;

//*************************************************************************************************************
Interface::Interface()
	: parameters( sizeof(m_parametersDescription) / sizeof(m_parametersDescription[0]), m_parametersDescription )
	, m_defaultTimeout( 5000 )
	, m_defaultMaxRetry( 3 )
	, m_defaultMaxDay(0)
	, m_bLog(false)
	, m_ihdc(false)
	, m_verbose(false)
	, m_unsollRead(false)
	, m_acceptUnavailableData(false)
{
}

VOID Interface::main(INT argc, CHAR *argv[])
{
	pInterface = this;

	try
	{
		DevIOScreenSet(TRUE); // à l'init on force l'affichage

		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "(c) TECHNILOG 1999-2018 %s %s" ) % "PARIS HABITAT" % m_szVersion;

		if (!parameters[Interface::ParamIeServer].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_szServerName)) ||
			!parameters[Interface::ParamIeName].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_szInternalName)) )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Bad parameters");
			throw InitError::create("Error: Bad parameters");
		}

		m_verbose = parameters[Interface::ParamIeVerbose].in(argc, argv).isSet();
		m_bLog = parameters[Interface::ParamIeLog].in(argc, argv).isSet();
		m_unsollRead = parameters[Interface::ParamIeUnsollRead].in(argc, argv).isSet();
		m_acceptUnavailableData = parameters[Interface::ParamIeUnsollRead].in(argc, argv).isSet();
		
		if( !parameters[ Interface::ParamIeUser ].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_user)) || 
			!parameters[ Interface::ParamIePwd ].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_pwd)))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Bad parameters User/Password");
			throw InitError::create("Error: Bad parameters User/Password");
		}
		
		parameters[ Interface::ParamIeBaseUrl ].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_baseUrl));
		parameters[ Interface::ParamIeEnvUrl ].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_envUrl));
		parameters[ Interface::ParamIeIndexUrl ].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_indexUrl));
		parameters[ Interface::ParamIeAppId ].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_appId));
		parameters[ Interface::ParamIeAuthMethod ].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_authMethod));
		parameters[ Interface::ParamIeEqInactivityTimeout ].in(argc, argv).getValue(m_inactivityTimeout);
		parameters[Interface::ParamMaxDay].in(argc, argv).getValue(m_defaultMaxDay);

		// Démarrer les threads
		Initializer initializer(m_szInternalName, m_szServerName);

		DevIOAutoRequest<DEVIO_SRV_HEADER> stopRequest;

		DevIOTimerInitializer timerInitializer( TRUE );
		std::auto_ptr<HttpClient> pHttpClient(new HttpClient(""));
		m_pHttpClient = pHttpClient.get();
		EventManagerStarter eventManagerStarter(eventManager);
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

					case DEVIO_RID_HISTORICAL:
						// lecture d'historique
						eventManager.pushEvent( new EventReadHistorical( request ) );
						break;

					case DEVIO_RID_READ:
					case DEVIO_RID_WRITE:
						// lecture/écriture de données
						eventManager.pushEvent( new EventReadWriteData( request ) );
						break;

					case DEVIO_RID_DISCOVERY:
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
	}
	catch (const ServNT::Error &e)
	{
		// en erreur de lancement !!
		std::cout << std::endl << " " << e << std::endl;
		Beep(1000,1000);
		Sleep(5000);
	}
	catch (const std::exception &e)
	{
		std::cout << std::endl << " " << e.what() << std::endl;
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

	m_ihdc = parameters[ Interface::ParamIeIhdc ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.isSet();
	setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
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

//-----------------------------------------------------------------------------
// class Initializer
//-----------------------------------------------------------------------------
Interface::Initializer::Initializer(const std::string & szInternalName, const std::string & szServerName)
{
	e_DEVIO_Status usErreur = (e_DEVIO_Status) DevIOOpen( (PUCHAR)szInternalName.c_str(), (PUCHAR)szServerName.c_str() );

	DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n(c) TECHNILOG 1999-2018 PARIS HABITAT %s" ) % m_szVersion;
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n <%s> - Server DevIO Connection %s \n")
		% szInternalName % DevIOStatus2Text(usErreur);

	if ( usErreur != DEVIO_OK ) throw InitError::create("Error: Initialization error");
}

Interface::Initializer::~Initializer()
{
	DevIOClose();
}
}}