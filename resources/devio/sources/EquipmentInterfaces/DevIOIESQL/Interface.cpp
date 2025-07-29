//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2015					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4251 4786 4275 4503 )
#endif


#include "Interface.h"	
#include "EventConnect.h"
#include "EventDiscovery.h"
#include "EventReadWriteData.h"
#include "EventHistorical.h"
#include "DevIOKitTrace.h"
#include <io.h>
#include <boost/format.hpp>
#include <memory>

namespace DevIO { namespace IESQL {

//-----------------------------------------------------------------------------
// class Interface
//-----------------------------------------------------------------------------
PCSTR Interface::m_szVersion = "V1.0";

DevIOParameterDescription Interface::m_parametersDescription[] =
{
	{ ParamIeLog,						DEVIO_PREFIXE_LOG,	DevIOParameterDescription::NoValue	},
	// Paramètres de la ligne de commande
	{ ParamIeServer,					"-SERVER"												},
	{ ParamIeName,						"-NAME"													},
	{ ParamIeProv,						"-PROV"													},
	{ ParamIeCatalog,					"-CAT"													},
	{ ParamIeSource,					"-SRC"													},
	{ ParamIeCATConf,					"-CATCONF"												},
	{ ParamIeAuth,						"-AUTH"													},
	{ ParamIeType,						"-TYPE"													},
	{ ParamIePort,						"-PORT"													},
	{ ParamIeNhisto,					"-NHISTO",		DevIOParameterDescription::NoValue		},
	{ ParamIeTrace,						"-TRACE",		DevIOParameterDescription::NoValue		},
	{ ParamEqTabN,						"-TABN"													},
	{ ParamEqId,						"-ID"													},
	{ ParamMaxDay,						"-MAXD",		DEVIO_PARAMETER_NUMBER( 0 )				},
	{ ParamMaxHour,						"-MAXH",		DEVIO_PARAMETER_NUMBER( 0 )				},
	{ ParamLocalTime,					"-LT",			DevIOParameterDescription::NoValue		},
	{ ParamIeEqInactivityTimeout,		"-IT",			DEVIO_PARAMETER_NUMBER( 60 )			},
	{ ParamIeResendTime,				"-RT",			DEVIO_PARAMETER_NUMBER( 120 )			},
	{ ParamIeConnectionTimeout,			"-CT",			DEVIO_PARAMETER_NUMBER( 15 )			},
	
	// Paramètres de recuperation d'historique
	{ ParamIeModeHisto,	        		"-MODE",												},	
	// Dernier paramètre
	{ ParamLast }
};

Interface * Interface::pInterface = 0;

//*************************************************************************************************************
Interface::Interface()
	: parameters( sizeof(m_parametersDescription) / sizeof(m_parametersDescription[0]), m_parametersDescription )
	, m_defaultTimeout( 5000 )
	, m_defaultMaxRetry( 3 )
	, m_provider("")
	, m_catalog("")
	, m_mode("")
	, m_defaultMaxHour(0)
	, m_source("")
	, m_nhisto(false)
{
}

VOID Interface::main(INT argc, CHAR *argv[])
{
	pInterface = this;

	try
	{
		DevIOScreenSet(TRUE); // à l'init on force l'affichage

		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "(c) TECHNILOG 1999-2015 %s %s" ) % ( "NULL" ) % m_szVersion;

		if (!parameters[ParamIeServer].in(argc, argv).getValue(m_szServerName) ||
			!parameters[ParamIeName].in(argc, argv).getValue(m_szInternalName) )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Bad parameters");
			throw InitError("Error: Bad parameters");
		}

		parameters[ Interface::ParamIeProv ].in(argc, argv).getValue(m_provider);
		parameters[ Interface::ParamIeCatalog ].in(argc, argv).getValue(m_catalog);
		parameters[ Interface::ParamIeSource ].in(argc, argv).getValue(m_source);
		parameters[ Interface::ParamIeCATConf ].in(argc, argv).getValue(m_catConf);
		parameters[ Interface::ParamIeModeHisto ].in(argc, argv).getValue(m_mode);
		parameters[ Interface::ParamIeEqInactivityTimeout ].in(argc, argv).getValue(m_inactivityTimeout);
		parameters[ Interface::ParamIeResendTime ].in(argc, argv).getValue(m_resendTime);
		parameters[ Interface::ParamIeConnectionTimeout ].in(argc, argv).getValue(m_connectionTimeout);
		parameters[Interface::ParamIeAuth].in(argc, argv).getValue(m_auth);
		if (parameters[Interface::ParamMaxDay].in(argc, argv).isSet())
		{
			parameters[Interface::ParamMaxDay].in(argc, argv).getValue(m_defaultMaxHour);
			m_defaultMaxHour *= 24;
		}
		else
			parameters[Interface::ParamMaxHour].in(argc, argv).getValue(m_defaultMaxHour);

		parameters[Interface::ParamIeType].in(argc, argv).getValue(m_type);
		parameters[Interface::ParamIePort].in(argc, argv).getValue(m_port);


		Initializer initializer(m_szInternalName, m_szServerName);

		m_bLog  = parameters[ParamIeLog].in(argc, argv).isSet();
		m_nhisto  = parameters[ParamIeNhisto].in(argc, argv).isSet();
		m_trace  = parameters[ParamIeTrace].in(argc, argv).isSet();

		// Démarrer les threads
		
		DevIOTimerInit(TRUE);

		eventManager.startEventProcessing();
	
		DevIOAutoRequest<DEVIO_SRV_HEADER> stopRequest;
		e_DEVIO_Status usErreur;

		

		do
		{	// on est déclaré dans le système DEVIO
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

					case DEVIO_RID_DISCOVERY:
						// auto-découverte
						eventManager.pushEvent( new EventDiscovery( request ) );
						break;
				
					case DEVIO_RID_READ:
					case DEVIO_RID_WRITE:
						// lecture/écriture de données
						eventManager.pushEvent( new EventReadWriteData( request ) );
						break;

					case DEVIO_RID_HISTORICAL:
						// Historique
						eventManager.pushEvent( new EventHistorical( request ) );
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

	m_Ihdc = parameters[ Interface::ParamIeIhdc ]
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

	DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n(c) TECHNILOG 1999-2015 %s" ) % m_szVersion;
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n <%s> - Server DevIO Connection %s \n")
		% szInternalName % DevIOStatus2Text(usErreur);

	if ( usErreur != DEVIO_OK ) throw InitError("Error: Initialization error");
}

Interface::Initializer::~Initializer()
{
	
	DevIOClose();
}


} }
