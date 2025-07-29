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

#ifndef _sql_interface_h_
#define _sql_interface_h_

    
#include "DevIO.h"
#include "DevIOKit.h"
#include "DevIOKitParameter.h"
#include "DevIOKitAutoRequest.h"
#include "Error.h"
#include "EventManager.h"
#include "Equipments.h"
#include "Action.h"
#include "Database.h"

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


#define SIZE_MAX_MNEMO			40
#define SIZE_MAX_ADDRESS		50
#define BUFFER_LENGTH_MAX		256

#define SEPARATOR				"|"
#define ID_SEPARATOR			"#"
#define NUL						"NULL"

namespace DevIO { namespace IESQL {


	class Database;
	/// @brief Représente l'interface BACnet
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

			bool ihdc() const
				{ return m_Ihdc; }

			bool nhisto() const
				{ return m_nhisto; }

			bool trace() const
				{ return m_trace; }

			std::string getSource() const
				{ return m_source; }

			std::string getCatalog() const
				{ return m_catalog;}

			std::string getProvider() const
				{ return m_provider;}

			std::string getMode() const
				{ return m_mode; }

			std::string getAuth() const
				{ return m_auth; }
			
			std::string getCatConf() const
				{ return m_catConf; }

			std::string getType() const
				{ return m_type;}

			std::string getPort() const
				{ return m_port;}

			ULONG defaultTimeout() const
				{ return m_defaultTimeout; }

			USHORT defaultMaxRetry() const
				{ return m_defaultMaxRetry; }

			ULONG defaultMaxHour() const
			{ return m_defaultMaxHour; }

			const std::string & internalName() const
				{ return m_szInternalName; }

			unsigned long inactivityTimeout() const
				{ return m_inactivityTimeout; }

			unsigned long resendTime() const
				{ return m_resendTime; }

			unsigned long connectionTimeout() const
				{ return m_connectionTimeout; }


			DevIOAutoRequest<DEVIO_SRV_HEADER> getRequest() const { return m_request;}
			void setRequest(DevIOAutoRequest<DEVIO_SRV_HEADER> request) { m_request=request;}

			enum Parameters
			{
				ParamIeServer,				///< Nom du serveur Devio
				ParamIeName,				///< Nom de l'IE
				ParamIeLog,					///< Indicateur de journalisation
				ParamIeIhdc,
				ParamIeProv,				///< Provider
				ParamIeCatalog,				///< Catalog
				ParamIeSource,				///< Source
				ParamEqTabN,				///< TABLE_NAME
				ParamEqId,					///< ID
				ParamIeAuth,				///< AuthType
			    ParamIeModeHisto,			///< MODE NAME
				ParamIeType,
				ParamIePort,
				ParamIeNhisto,
				ParamIeTrace,
			    ParamMaxDay,
			    ParamMaxHour,
				ParamIeCATConf,             //< DB CONF
				ParamHUDCNX,				/// deconnexion 
				ParamLocalTime,
				ParamIeEqInactivityTimeout,
				ParamIeResendTime,
				ParamIeConnectionTimeout,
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

		private:
			VOID setup( DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest );
			void connectOrDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);

			std::string m_szServerName;
			std::string m_szInternalName;
			std::string m_dataBasePath;
			std::string m_provider;
			std::string m_catalog;
			std::string m_source;
			std::string	m_mode;
			std::string	m_catConf;
			std::string	m_auth;
			std::string m_type;
			std::string m_port;
            ULONG m_defaultTimeout;
			USHORT m_defaultMaxRetry;
			ULONG m_defaultMaxHour;
			unsigned long m_inactivityTimeout;
			unsigned long m_resendTime;
			unsigned long m_connectionTimeout;
			bool m_Ihdc;
			bool m_bLog;
			bool m_nhisto;
			bool m_trace;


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
