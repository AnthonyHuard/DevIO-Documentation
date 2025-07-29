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

#ifndef _opcclient_interface_h_
#define _opcclient_interface_h_



#include "OverLoad.h"     
#include "DevIO.h"
#include "DevIOKit.h"
#include "DevIOKitParameter.h"
#include "DevIOKitAutoRequest.h"
#include "Error.h"
#include "EventManager.h"
#include "Equipments.h"
#include "Action.h"

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h> 
#include <conio.h>
#include <boost/tokenizer.hpp>
#include <sys\types.h>
#include <sys\stat.h>
#include <vector>
#include <set>
#include <string>
#include <queue>
#include <memory>

#define SIZE_MAX_MNEMO			DEVIO_LEN_OBJECT_NAME
#define SIZE_MAX_ADDRESS		DEVIO_LEN_ADDRESS
#define DEFAULT_ITEM_DELIMITER	"/"
#define DEFAULT_PROP_DELIMITER	":"


namespace DevIO { namespace IEOpcClient {


	typedef std::vector<std::string> StringList;
	/// @brief Représente l'interface OPC Client
	class Interface
	{
		public:
			
			Interface();

			typedef DevIOSharedPtr<Interface> Ptr;

			/// @brief Fonction principale appelée par ::main
			VOID main(INT Argc, CHAR *Argv[]);

			static Interface & global()
				{ return *pInterface; }

			const std::string & serverName() const
				{ return m_szServerName; }

			const std::string & dataBasePath() const
				{ return m_dataBasePath; }

			std::string getOpcServerID() const
				{ return m_progID; }
			
			std::string getServerClsid() const
				{ return m_clsid; }

			bool getArrayParam() const
				{ return m_arrayParam; }

			bool getOpcDebug() const
				{ return m_opcDebug; }

			bool isNoString() const
			{ return m_noString; }

			bool ihdc() const
				{ return m_Ihdc; }

			std::string getHostOpcServer() const
				{ return m_host;}

			std::string getSeparator() const
				{ return m_separator; }

			std::string getPropSeparator() const
				{ return m_propSeparator; }
			
			ULONG defaultTimeout() const
				{ return m_defaultTimeout; }

			USHORT defaultMaxRetry() const
			{ return m_defaultMaxRetry; }

			USHORT arraySize() const
			{ return m_arraySize; }

			bool isServerInitialized() const
			{ return m_serverInitialized; }

			bool addressID() const
			{ return m_addressID; }

			DevIOAutoRequest<DEVIO_SRV_HEADER> getRequest() const { return m_request;}
			void setRequest(DevIOAutoRequest<DEVIO_SRV_HEADER> request) { m_request=request;}

			enum Parameters
			{
				ParamIeServer,				///< Nom du serveur Devio
				ParamIeName,				///< Nom de l'IE
				ParamIeLog,					///< Indicateur de journalisation
				ParamIeNoString,
				ParamIeIhdc,
				ParamIeProgID,				///identifiant du programme du Serveur OPC
				ParamIeCLSID,				/// CLSID du serveur OPC
				ParamIeHost,				// Host du Serveur OPC (local en distant)
				ParamIeSeparator,			// Séparateur branche/item
				ParamIeSeparatorProp,		// Séparateur item/Property
				ParamIeArray,
				ParamIeArraySize,
				ParamIeOpcDebug,
				ParamIeAddressID,
				ParamBlocUpdateRate,
				ParamIePushPeriod,
				ParamLast
			};

			class InitError : public ErrorMessage<InitError> {
			public:
				InitError( const char *m ) : ErrorMessage<InitError>( m ) {}
			};
			
			DevIOAutoRequest<DEVIO_SRV_HEADER> m_request;
			static PCSTR m_szVersion;		///< Version de l'IE
			DevIOParameters parameters;		///< Liste des paramètres formels
			volatile EventManager eventManager;
			Equipments equipments;

			void disconnectAllEquipments();
			bool isDisconnectAllEquipments();

			void queueDelayedWrite(Event::Ptr evnt);
			bool executeDelayedWrites();

			//*****************************************************************************
			void restartAllOpc();
			void disconnectServer();
			void terminateEntry();
			bool checkCLSID(CLSID &CLSID_OPCServer);
			bool findOPCServer(CLSID &clsid, bool clsidParam);
			SOCmnPointer<SODaCEntry>& getEntryObject()	{ return m_entry;	}
			SOCmnPointer<Server>&	  getServer()		{ return m_pServer;	}

			//*****************************************************************************
		private:
			VOID setup( DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest );
			void connectOrDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
			bool initializeClientServer();
			bool firstInitializeEntry();
			bool startEntry();
			
			std::string m_szServerName;
			std::string m_szInternalName;
			std::string m_dataBasePath;
			std::string m_progID;
			std::string m_clsid;
			std::string m_host;
			std::string m_separator;
			std::string m_propSeparator;
			ULONG m_defaultTimeout;
			USHORT m_defaultMaxRetry;
			bool m_Ihdc;
			bool m_bLog;
			bool m_noString;
			bool m_arrayParam;
			bool m_opcDebug;
			bool m_serverInitialized;
			bool m_addressID;
			USHORT m_arraySize;

			std::auto_ptr<SOCmnTrace> m_traces;
			SOCmnPointer<SODaCEntry> m_entry;
			SOCmnPointer<Server> m_pServer;
			SOCmnPointer<Creator> m_creator;


			typedef std::queue<Event::Ptr> EventQueue;
			LONG m_pushPeriod;
			bool m_stopThreads;
			DevIOMutex m_delayedWriteMutex;
			EventQueue m_delayedWrite;
			DevIO::kit::Thread m_delayedWriteThread;
			DWORD pushAllProperties(LPVOID unused);


			static Interface * pInterface;		///< Objet statique principal

			static DevIOParameterDescription m_parametersDescription[];
						
			class Initializer
			{
				public:
					Initializer(const std::string & szInternalName, const std::string & szServerName);
					~Initializer();			
			};
	};

} }

#endif
