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

#ifndef _phabitat_Interface_h_
#define _phabitat_Interface_h_

#include "EventManager.h"
#include "HttpClient.h"
#include "Equipments.h"
#include "Action.h"

namespace DevIO { namespace PhabitatIE
{
	class Interface
	{
		public:
			Interface();

			/// @brief Fonction principale appelée par ::main
			VOID main(INT Argc, CHAR *Argv[]);

			static Interface & global()
				{ return *pInterface; }

			const std::string & serverName() const
				{ return m_szServerName; }

			const std::string & internalName() const
				{ return m_szInternalName; }

			bool ihdc() const
				{ return m_ihdc; }

			bool unsollRead() const
				{ return m_unsollRead; }

			ULONG defaultTimeout() const
				{ return m_defaultTimeout; }

			USHORT defaultMaxRetry() const
				{ return m_defaultMaxRetry; }

			USHORT defaultMaxDay() const
				{ return m_defaultMaxDay; }

			const std::string& baseUrl() const
				{ return m_baseUrl; }

			const std::string& envUrl() const
				{ return m_envUrl; }

			const std::string& indexUrl() const
				{ return m_indexUrl; }

			const std::string& email() const
				{ return m_user; }

			const std::string& pwd() const
				{ return m_pwd; }

			const std::string& appId() const
				{ return m_appId;}

			const std::string& authMethod() const
				{ return m_authMethod;}

			bool isVerbose() const
				{ return m_verbose; }

			bool acceptUnavailableData() const
				{ return m_acceptUnavailableData; }

			volatile HttpClient& httpClient()
				{ return *m_pHttpClient; }

			unsigned long inactivityTimeout() const
				{ return m_inactivityTimeout; }

			enum Parameters
			{
				ParamIeServer,				///< Nom du serveur Devio
				ParamIeName,				///< Nom de l'IE
				ParamIeLog,					///< Indicateur de journalisation
				ParamIeIhdc,
				ParamIeAuthUrl,
				ParamIeEnvUrl,
				ParamIeIndexUrl,
				ParamIeAppId,
				ParamIeBaseUrl,
				ParamIeUser,
				ParamIePwd,
				ParamIeEqInactivityTimeout,
				ParamMaxDay,
				ParamIeVerbose,
				ParamIeAuthMethod,
				ParamIeUnsollRead,
				ParamIeAcceptUnavailableData,
				ParamLast
			};
			DevIOParameters parameters;		///< Liste des paramètres formels

			volatile EventManager eventManager;

			Equipments equipments;
			static PCSTR m_szVersion;		///< Version de l'IE

		private:

			VOID setup( DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest );
			void connectOrDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);

			std::string m_szServerName;
			std::string m_szInternalName;
			std::string m_dataBasePath;
			std::string m_baseUrl;
			std::string m_envUrl;
			std::string m_indexUrl;
			std::string m_user;
			std::string m_pwd;
			std::string m_appId;
			std::string m_authMethod;
			ULONG m_defaultTimeout;
			USHORT m_defaultMaxRetry;
			USHORT m_defaultMaxDay;
			bool m_verbose;
			bool m_bLog;
			bool m_ihdc;
			bool m_unsollRead;
			bool m_acceptUnavailableData;
			HttpClient* m_pHttpClient;
			unsigned long m_inactivityTimeout;

			volatile DevIO::kit::Thread m_channelProcessingThread;
			volatile bool m_stopChannelProcessing;

			static Interface * pInterface;		///< Objet statique principal

			static DevIOParameterDescription m_parametersDescription[];

			// class Initializer
			class Initializer
			{
				public:
					Initializer(const std::string & szInternalName, const std::string & szServerName);
					~Initializer();
			};
	};
}}
#endif