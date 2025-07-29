//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2021					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _nexcapie_interface_h_
#define _nexcapie_interface_h_

#include "EventManager.h"
#include "HttpClient.h"
#include "Equipments.h"
#include "Action.h"

namespace DevIO { namespace nexcapIE {

	/// @brief Représente l'interface Nexcap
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

			const std::string & dataBasePath() const
				{ return m_dataBasePath; }

			const std::string & oauth2Certificate() const
				{ return m_oauth2Certificate; }

			const std::string & oauth2CertKey() const
				{ return m_oauth2CertKey; }

			const std::string & oauth2CertPassword() const
				{ return m_oauth2CertPassword; }

			const std::string & clientId() const
				{ return m_clientId; }

			const std::string & scope() const
				{ return m_scope; }

			const std::string & user() const
				{ return m_user; }

			const std::string & pwd() const
				{ return m_pwd; }

			const std::string & signature() const
				{ return m_signature; }

			USHORT historicalCount() const
				{ return m_historicalCount; }

			ULONG defaultTimeout() const
				{ return m_defaultTimeout; }

			USHORT defaultMaxRetry() const
				{ return m_defaultMaxRetry; }

			USHORT searchLimit() const
				{ return m_searchLimit; }

			unsigned long inactivityTimeout() const
				{ return m_inactivityTimeout; }

			const std::string & baseUrl()const
				{ return m_baseUrl; }

			const std::string & ssoBrokerUrl()const
				{ return m_ssoBrokerUrl; }

			const std::string & searchFilterProperty()const
				{ return m_searchFilterProp; }

			const std::string & searchFilterComparison()const
				{ return m_searchFilterComp; }

			bool isVerbose() const
				{ return m_verbose; }

			bool ihdc() const
				{ return m_Ihdc; }

			bool OAuth2() const
				{ return m_OAuth2; }

			volatile HttpClient& httpClient()
				{ return *m_pHttpClient; }

			enum Parameters
			{
				ParamIeServer,				///< Nom du serveur Devio
				ParamIeName,				///< Nom de l'IE
				ParamIeLog,					///< Indicateur de journalisation
				ParamIeIhdc,
				ParamIeVerbose,
				ParamIeEqInactivityTimeout,
				ParamIeUser,
				ParamIePwd,
				ParamIeShowRecord,
				ParamIeLogMask,
				ParamIeConfigurationFile,
				ParamIeCertificatePassword,
				ParamProperties,
				ParamLast
			};

			DevIOParameters parameters;		///< Liste des paramètres formels

			volatile EventManager eventManager;
			Equipments equipments;
			static PCSTR m_szVersion;		///< Version de l'IE

			private:
				VOID setup( DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest );
				void connectOrDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
				void readConfigurationFile();

				std::string m_szServerName;
				std::string m_szInternalName;
				std::string m_dataBasePath;
				std::string m_szPort;
				std::string m_baseUrl;	
				std::string m_ssoBrokerUrl;
				std::string m_oauth2Certificate;
				std::string m_oauth2CertKey;
				std::string m_oauth2CertPassword;
				std::string m_user;
				std::string m_pwd;
				std::string m_clientId;
				std::string m_scope;
				std::string m_signature;
				std::string m_searchFilterProp;
				std::string m_searchFilterComp;
				std::string m_configurationFile;
				ULONG m_defaultTimeout;
				USHORT m_defaultMaxRetry;
				USHORT m_expirationDays;
				USHORT m_defaultMaxDay;
				USHORT m_historicalCount;
				USHORT m_searchLimit;
				short m_logMask;
				bool m_bLog;
				bool m_Ihdc;
				bool m_verbose;
				bool m_OAuth2;
				bool m_showRecord;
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

			// class EquipmentsInitializer
			class EquipmentsInitializer
			{
				public:
					EquipmentsInitializer(Equipments& equipments);
					~EquipmentsInitializer();

			private:
				Equipments &m_equipments;
			};
	};
}}
#endif