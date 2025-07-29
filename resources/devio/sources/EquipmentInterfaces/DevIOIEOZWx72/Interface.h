//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2020					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _ozwx72ie_interface_h_
#define _ozwx72ie_interface_h_

#include "EventManager.h"
#include "HttpClient.h"
#include "Equipments.h"
#include "Action.h"

namespace DevIO { namespace OZWx72IE {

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

			volatile HttpClient& httpClient()
				{ return *m_pHttpClient; }

			ULONG defaultTimeout() const
				{ return m_defaultTimeout; }

			USHORT defaultMaxRetry() const
				{ return m_defaultMaxRetry; }

			USHORT defaultMaxDay() const
				{ return m_defaultMaxDay; }

			USHORT trendChannels() const
				{ return m_trendChannels; }

			unsigned long inactivityTimeout() const
				{ return m_inactivityTimeout; }

			bool isVerbose() const
				{ return m_verbose; }

			bool isHttp() const
				{ return m_http; }

			enum Parameters
			{
				ParamIeServer,				///< Nom du serveur Devio
				ParamIeName,				///< Nom de l'IE
				ParamIeLog,					///< Indicateur de journalisation
				ParamIeVerbose,
				ParamIeEqInactivityTimeout,
				ParamIeMaxDay,
				ParamIeHttp,
				ParamIeTrendChannels,
				ParamEqTreeName,			///< Currently, only sub-menu trees “Web” (menu tree for web operation) and “Mobile” (optimized device status pages for smartphone Apps) are supported.
				ParamEqIndirectAccess,
				ParamEqNoHistorical,
				ParamEqNoData,
				ParamLast
			};

			DevIOParameters parameters;		///< Liste des paramètres formels

			volatile EventManager eventManager;
			Equipments equipments;
			static PCSTR m_szVersion;		///< Version de l'IE

			typedef DevIOScopedLockPtr<Interface> Locked;
			volatile DevIOMutex & mutex() volatile;
			
			private:
				VOID setup( DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest );
				void connectOrDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);

				std::string m_szServerName;
				std::string m_szInternalName;
				std::string m_dataBasePath;
				std::string m_user;
				std::string m_pwd;
				ULONG m_defaultTimeout;
				USHORT m_defaultMaxRetry;
				USHORT m_defaultMaxDay;
				USHORT m_trendChannels;
				bool m_bLog;
				bool m_verbose;
				bool m_http;
				HttpClient* m_pHttpClient;
				unsigned long m_inactivityTimeout;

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