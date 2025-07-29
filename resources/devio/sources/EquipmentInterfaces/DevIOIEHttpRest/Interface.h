//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _generiqueie_interface_h_
#define _generiqueie_interface_h_

#include "EventManager.h"
#include "HttpClient.h"
#include "Equipments.h"
#include "Action.h"

namespace DevIO { namespace GeneriqueIE {

	/// @brief Représente l'interface Generique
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

			ULONG defaultTimeout() const
				{ return m_defaultTimeout; }

			USHORT defaultMaxRetry() const
				{ return m_defaultMaxRetry; }

			unsigned long inactivityTimeout() const
				{ return m_inactivityTimeout; }

			const std::string & listenUrl()const
				{ return m_listen; }

			const std::string & Proxy()const
				{ return m_Proxy; }

			const std::string & backUrl()const
				{ return m_backUrl; }

			const std::string & deviceIdKey() const
				{ return m_deviceIdKey; }

			const std::string & sensorIdKey() const
				{ return m_sensorIdKey; }

			const std::string & valueKey() const
				{ return m_valueKey; }

			const std::string & tsmpKey() const
				{ return m_tsmpKey; }

			const std::string & mode() const
				{ return m_mode; }

			const std::string & baseUrl()const
				{ return m_baseUrl; }

			const std::string & authorization()const
				{ return m_authorization; }

			const std::string & secret()const
				{ return m_secret; }

			volatile HttpClient& httpClient()
				{ return *m_pHttpClient; }

			bool isVerbose() const
				{ return m_verbose; }

			bool ihdc() const
				{ return m_Ihdc; }

			bool noIp() const
				{ return m_noIp; }

			enum Parameters
			{
				ParamIeServer,				///< Nom du serveur Devio
				ParamIeName,				///< Nom de l'IE
				ParamIeListen,
				ParamIeBackUrl,
				ParamIeLog,					///< Indicateur de journalisation
				ParamIeIhdc,
				ParamIeVerbose,
				ParamIeEqInactivityTimeout,
				ParamIeProxy,
				ParamIeDeviceIdKey,
				ParamIeSensorIdKey,
				ParamIeValueKey,
				ParamIeTsmpKey,
				ParamIeMode,
				ParamIeBaseUrl,
				ParamIeAuthorization,
				ParamIeSecret,
				ParamIeNoIP,
				ParamEqCnxGetFile,
				ParamCached,
				ParamStringData,
				ParamLast
			};

			DevIOParameters parameters;		///< Liste des paramètres formels

			volatile EventManager eventManager;
			Equipments equipments;
			static PCSTR m_szVersion;		///< Version de l'IE

			typedef DevIOScopedLockPtr<Interface> Locked;
			struct RESPONSE_INFO{
				unsigned int ctx;
				unsigned int Http;
			};
			std::list<RESPONSE_INFO> m_ResponseInfoList;
			void SetHttpResponse(unsigned int ctx,unsigned int Http);
			bool GetHttpResponse(RESPONSE_INFO *info);
			int findAtlanticString(const std::string& str);
			std::string findAtlanticStringByIndex(int index);

			struct s_SERVICE
			{
				std::string url;
				std::string httpMethod;
				std::string contentType;
				std::string bodytemplate;
			};
			std::map<std::string,s_SERVICE> m_deviceServiceMap;
			typedef std::map<std::string,s_SERVICE>::iterator ideviceService;
			typedef std::pair<std::string,s_SERVICE> deviceService_Pair;
			typedef std::vector<std::string> stringVector;

			volatile DevIOMutex & mutex() volatile;
		
			private:
				volatile DevIOMutex			m_Mutex;
				VOID setup( DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest );
				void connectOrDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
				void AtlanticString();
				void AtlanticAuthorization();

				std::string m_szServerName;
				std::string m_szInternalName;
				std::string m_dataBasePath;
				std::string m_szPort;
				std::string m_listen;
				std::string m_Proxy;
				std::string m_backUrl;
				std::string m_deviceIdKey;
				std::string m_sensorIdKey;
				std::string m_valueKey;
				std::string m_tsmpKey;
				std::string m_mode;
				std::string m_baseUrl;
				std::string m_authorization;
				std::string m_secret;
				std::string m_authorizationFile;
				ULONG m_defaultTimeout;
				USHORT m_defaultMaxRetry;
				bool m_bLog;
				bool m_Ihdc;
				bool m_verbose;
				bool m_noIp;
				HttpClient* m_pHttpClient;
				unsigned long m_inactivityTimeout;

				stringVector m_AtlanticStrList; //liste des valeurs string disponible(Atlantic).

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

			// class ChannelInitializer
			class ChannelInitializer
			{
				public:
					ChannelInitializer(volatile DevIO::kit::Thread& m_channelProcessingThread);
					~ChannelInitializer();

					DWORD channelProcessing(LPVOID unused);

				private:
					 volatile DevIO::kit::Thread &m_channelProcessingThread;
					 bool m_stopChannelProcessing;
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