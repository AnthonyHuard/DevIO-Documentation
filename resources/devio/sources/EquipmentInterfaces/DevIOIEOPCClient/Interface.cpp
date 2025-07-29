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
   #pragma warning( disable : 4786 4275 4503 )
#endif


#include "Interface.h"	
#include "EventConnect.h"
#include "EventDiscovery.h"
#include "EventReadWriteData.h"
#include "DevIOKitTrace.h"
#include "DevIOKitTrace.h"
#include <memory>
//#include <boost/regex.hpp>

namespace DevIO { namespace IEOpcClient {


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
	{ ParamIeLog,						DEVIO_PREFIXE_LOG,	DevIOParameterDescription::NoValue	},
	{ ParamIeNoString,					"-NS",				DevIOParameterDescription::NoValue	},
	{ ParamIeArray,						"-ARRAY",			DevIOParameterDescription::NoValue	},
	{ ParamIeOpcDebug,					"-DEBUG",			DevIOParameterDescription::NoValue	},
	{ ParamIeProgID,					"-PROGID"												},
	{ ParamIeCLSID,						"-CLSID"												},
	{ ParamIeHost,						"-HOST",			"localhost"							},
	{ ParamIeSeparator,					"-BSEP",			""									},
	{ ParamIeSeparatorProp,				"-PSEP",			""									},
	{ ParamIeAddressID,					"-AID",				DevIOParameterDescription::NoValue	},
	{ ParamIeArraySize,					"-ASIZE",			"255"	},
	{ ParamBlocUpdateRate,				"-UR",				"1000"	},
	{ ParamIePushPeriod,				"-PP",				"45" },
	// Dernier paramètre
	{ ParamLast }
};

Interface * Interface::pInterface = 0;

//*************************************************************************************************************
Interface::Interface()
	: parameters( sizeof(m_parametersDescription) / sizeof(m_parametersDescription[0]), m_parametersDescription )
	, m_defaultTimeout( 5000 )
	, m_defaultMaxRetry( 3 )
	, m_host("localhost")
	, m_separator("")
	, m_propSeparator("")
	, m_clsid("")
	, m_progID("")
	, m_bLog(false)
	, m_noString(false)
	, m_arrayParam(false)
	, m_opcDebug(false)
	, m_serverInitialized(false)
	, m_arraySize(255)
	, m_pushPeriod(15)
	, m_stopThreads(false)
{
}

VOID Interface::main(INT argc, CHAR *argv[])
{
	pInterface = this;

	try
	{
		DevIOScreenSet(TRUE); // à l'init on force l'affichage

		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "(c) TECHNILOG 1999-2016 %s %s" ) % ( "NULL" ) % m_szVersion;

		if (!parameters[ParamIeServer].in(argc, argv).getValue(m_szServerName) ||
			!parameters[ParamIeName].in(argc, argv).getValue(m_szInternalName) )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Bad parameters");
			throw InitError("Error: Bad parameters");
		}

		parameters[ ParamIeProgID ].in(argc, argv).getValue(m_progID);
		parameters[ ParamIeCLSID ].in(argc, argv).getValue(m_clsid);
		parameters[ ParamIeHost ].in(argc, argv).getValue(m_host);
		parameters[ ParamIeSeparator ].in(argc, argv).getValue(m_separator);
		parameters[ ParamIeSeparatorProp ].in(argc, argv).getValue(m_propSeparator);
		parameters[ ParamIeArraySize ].in(argc, argv).getValue(m_arraySize);
		parameters[ ParamIePushPeriod ].in(argc, argv).getValue(m_pushPeriod);
		m_bLog  = parameters[ParamIeLog].in(argc, argv).isSet();
		m_noString  = parameters[ParamIeNoString].in(argc, argv).isSet();
		m_arrayParam  = parameters[ParamIeArray].in(argc, argv).isSet();
		m_opcDebug  = parameters[ParamIeOpcDebug].in(argc, argv).isSet();
		m_addressID  = parameters[ParamIeAddressID].in(argc, argv).isSet();

		if( !firstInitializeEntry() ) throw InitError("Error: Dcom Initialization error");

		Initializer initializer(m_szInternalName, m_szServerName);

		m_delayedWriteThread.start(this, &Interface::pushAllProperties);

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

		m_stopThreads = true;
		m_delayedWriteThread.wait();

		equipments.clear();
		m_traces.release();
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

void Interface::disconnectAllEquipments()
{
	Equipments::iterator it;

	for(it = equipments.begin(); it != equipments.end(); it++ )
	{
		it->second->wantToStop(true);
		DevIOReqUnsollicitedCall( (PSZ)Interface::global().serverName().c_str(),
								DEVIO_RID_UNSOLLICITED_DISCONNECTION,
								"",
								"",
								(PSZ)it->first.equipmentAddress.c_str(),
								"");
	}
}


bool Interface::isDisconnectAllEquipments()
{
	Equipments::iterator it;

	for(it = equipments.begin(); it != equipments.end(); it++ )
	{
		if( it->second->connected() )
			return true;
	}

	return false;
}

//-----------------------------------------------------------------------------
// class Initializer
//-----------------------------------------------------------------------------
Interface::Initializer::Initializer(const std::string & szInternalName, const std::string & szServerName)
{
	e_DEVIO_Status usErreur = (e_DEVIO_Status) DevIOOpen( (PUCHAR)szInternalName.c_str(), (PUCHAR)szServerName.c_str() );

	DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n(c) TECHNILOG 1999-2016 %s" ) % m_szVersion;
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n <%s> - Server DevIO Connection %s \n")
		% szInternalName % DevIOStatus2Text(usErreur);

	if ( usErreur != DEVIO_OK ) throw InitError("Error: Initialization error");
}

Interface::Initializer::~Initializer()
{

	Interface::global().disconnectServer();
	Interface::global().terminateEntry();
	DevIOClose();
}

bool Interface::firstInitializeEntry()
{
	if(FAILED(CoInitializeEx(NULL, COINIT_MULTITHREADED)))
	{
        CoUninitialize();
		 return false;
	}

	if( SUCCEEDED(CoInitializeSecurity(NULL, -1, NULL, NULL, RPC_C_AUTHN_LEVEL_NONE, RPC_C_IMP_LEVEL_IMPERSONATE, NULL, EOAC_NONE, NULL)) )
	//CoInitializeSecurity(NULL, -1, NULL, NULL, RPC_C_AUTHN_LEVEL_DEFAULT, RPC_C_IMP_LEVEL_DEFAULT, NULL, EOAC_DEFAULT, NULL);
	{

		if(m_opcDebug )
		{
			m_traces  = std::auto_ptr<SOCmnTrace>(::getOPCTrace());
			m_traces->setTraceHandler( new OPCTraceHandler() );
			m_traces->setLevels( SOCMNTRACE_G_ALL,
								SOCMNTRACE_G_ALL,
								SOCMNTRACE_G_ALL,
								SOCMNTRACE_G_ALL & (~SOCMNTRACE_G_OBJ_REF) );
		}

	// Intialize SODAC library
		m_entry = ::getSODaCEntry();

		if( !m_entry.isNotNull() )
			return false;

		if( !m_entry->initialize(COINIT_MULTITHREADED) )
			return false;

		if( !m_entry->start() )
			return false;

		return true;
	}

	return false;
}

bool Interface::startEntry()
{
	if( !m_entry.isNotNull() )
		return false;

	m_creator = new Creator;
	// Set the customized creator object
	m_entry->setCreator(m_creator);

	if( !m_entry->start() )
		return false;

	return true;
}

bool Interface::initializeClientServer()
{
	CLSID CLSID_OPCServer;
	
	if( m_clsid.length() == 38 ) // {XXXXXXXX-XXXX-XXXX-XXXX-XXXXXXXXXXXX} paramétre CLSID prsent (prioritaire) donc on ignore le ProgrammeID s'il est présent dans les paramètres
	{
		if( checkCLSID(CLSID_OPCServer) )
		{
			if( findOPCServer(CLSID_OPCServer, true) )
			{
				m_pServer = (Server*)m_entry->addServer(_T(m_progID.c_str()), _T(m_host.c_str()), CLSID_OPCServer);
				m_pServer.addRef();

				if( m_pServer.isNotNull() )
				{
					if( m_pServer->start() )
					{
						return true;
					}
				}
				else
				{
					DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\nConnection To OPC Server (%s) (%s) Failed" )%m_host %m_clsid;
					return false;
				}
			}
			else
			{
				DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n OPC Server not found (%s) (%s) Failed" )%m_host %m_progID;
				return false;
			}
		}
		else
		{
			DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\nCLSID OPC Server not found (%s) (%s) Failed" )%m_host %m_progID;
			return false;
		}
	}
	else if( m_progID.length() != 0 ) //Paramètre ProgrammeID présent
	{
		if( findOPCServer(CLSID_OPCServer,  false) )
		{
			m_pServer = (Server*)m_entry->addServer(_T(m_progID.c_str()), _T(m_host.c_str()), CLSID_OPCServer);
			m_pServer.addRef();

				if( m_pServer.isNotNull() )
				{
					if( m_pServer->start() )
					{
						return true;
					}
				}
			else
			{
				DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\nConnection To OPC Server (%s) (%s) Failed" )%m_host %m_progID;
				return false;
			}
		}
		else
		{
			DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n OPC Server not found (%s) (%s) Failed" )%m_host %m_progID;
			return false;
		}

	}
	else
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\nBad Parameters OPC Server Identification (%s) (%s) (%s) Failed" )%m_host %m_progID %m_clsid;
		return false;
	}

	return false;
}
//**************************************************************************
bool Interface::findOPCServer(CLSID &clsid, bool clsidParam)
{
	std::string acAdrServer;
	USHORT i = 0, usTestComp = 0;
	SOCmnList<CLSID> clsidList;
	SOCmnListPosition pos;
	SOCmnString descr;
	SOCmnString progID;
	SOCmnPointer<SOCltServerBrowser> psvrbrw = new SOCltServerBrowser();

	psvrbrw.addRef();
	psvrbrw->setNodeName(_T(m_host.c_str()));
	psvrbrw->browseServer( SOCLT_BROWSE_SERVER_DA20 | SOCLT_BROWSE_SERVER_DA10A, clsidList);
	pos = clsidList.getStartPosition();

	while(pos)
	{	
		CLSID Clsid = *(clsidList.getNext(pos));

		if( clsidParam)
		{
			if(Clsid.Data1 == clsid.Data1 && Clsid.Data2 == clsid.Data2 && Clsid.Data2 == clsid.Data2 )
			{
				if(	psvrbrw->getServerProgId(clsid, progID))
				{
					m_progID = progID;
					return true;
				}
			}
		}
		else
		{
			clsid = Clsid;

			if ( psvrbrw->getServerDescription(clsid, descr) && psvrbrw->getServerProgId(clsid, progID) )
			{
				if( (usTestComp = strcmp(m_progID.c_str(), (LPCTSTR)progID) == 0) || (usTestComp = strcmp(m_progID.c_str(), (LPCTSTR)descr) == 0) )
				{
				  return true;
				}
			}
		}
	}
	return false;
}

bool Interface::checkCLSID(CLSID &CLSID_OPCServer)
{
	size_t p1, p2;
	p1 = m_clsid.find("{");
	p2 = m_clsid.find("}");

	if( p1 != std::string::npos && p2 != std::string::npos )
	{
		int len = 0;
		int slength = m_clsid.length() + 1;
		len = MultiByteToWideChar(CP_ACP, 0, m_clsid.c_str(), slength, 0, 0); 
		wchar_t* buf = new wchar_t[len];
		MultiByteToWideChar(CP_ACP, 0, m_clsid.c_str(), slength, buf, len);

		if(FAILED(CLSIDFromString(buf, &CLSID_OPCServer)) ) // get CLSID from wide string
		{
				delete[] buf;
				return false;
		}
		
		delete[] buf;
		return true;
	}

	return false;
}

void Interface::restartAllOpc()
{
	terminateEntry();

	if( startEntry() )
		m_serverInitialized = initializeClientServer();
}

void Interface::disconnectServer()
{
	if( Interface::global().getServer().isNotNull() )
	{
		Interface::global().getServer()->disconnect();
		Interface::global().getServer()->removeAllAdditionalElements();
		Interface::global().getServer()->removeAllLeaves();
		Interface::global().getServer()->removeAllBranches();
		Interface::global().getServer().release();
	}
}

void Interface::terminateEntry()
{
	if( Interface::global().getEntryObject().isNotNull() )
	{
		Interface::global().getEntryObject()->disconnect();
		Interface::global().getEntryObject()->removeAllAdditionalElements();
		Interface::global().getEntryObject()->removeAllLeaves();
		Interface::global().getEntryObject()->removeAllBranches();
		Interface::global().getEntryObject()->terminate();
	}

	m_serverInitialized = false;
}

void Interface::queueDelayedWrite(Event::Ptr evnt)
{
	DevIOScopedLock sl(m_delayedWriteMutex);
	m_delayedWrite.push(evnt);
}

bool Interface::executeDelayedWrites()
{
	bool ret = false;
	EventQueue delayedWrite;
	{
		DevIOScopedLock sl(m_delayedWriteMutex);
		std::swap(m_delayedWrite, delayedWrite);
	}
	ret = !delayedWrite.empty();
	while (!delayedWrite.empty())
	{
		Event::Ptr evnt = delayedWrite.front();
		evnt->process();
		delayedWrite.pop();
	}
	return ret;
}

DWORD Interface::pushAllProperties(LPVOID unused)
{
	while (!m_stopThreads)
	{
		bool hasMessages = executeDelayedWrites();

		if (hasMessages)
		{
			Equipment::AllBlocList newList;
			Equipment::getAllBlocList(newList); // Récupérer la liste
			for (Equipment::AllBlocList::iterator it = newList.begin(); it != newList.end(); ++it)
			{
				Equipment::BlocList& liste = it->second;
				for (Equipment::BlocList::iterator it2 = liste.begin(); it2 != liste.end(); ++it2)
				{
					Equipment::BlocPtr bloc = it2->second;
					if (bloc.get() == 0 || bloc->request.get() == 0 || bloc->request->usNumberOfData == 0)
						continue;

					Equipment::sendBloc(bloc);
				}
			}
			Equipment::getAllBlocList(newList); // La remettre à sa place
			if (!newList.empty())
			{
				/** problem **/
			}
		}

		Sleep(m_pushPeriod);
	}
	return 0;
}

} }
