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

#ifndef _rotronicRMSie_interface_h_
#define _rotronicRMSie_interface_h_

#include "EventManager.h"
#include "HttpClient.h"
#include "Equipments.h"
#include "Action.h"

namespace DevIO { namespace rotronicRMSIE {

	/// @brief Représente l'interface ROTRONIC RMS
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

			const std::string & certificateName() const
				{	return m_certificateName; }

			USHORT historicalCount() const
				{ return m_historicalCount; }

			ULONG defaultTimeout() const
				{ return m_defaultTimeout; }

			USHORT defaultMaxRetry() const
				{ return m_defaultMaxRetry; }

			USHORT expirationDays() const
				{ return m_expirationDays; }

			USHORT defaultMaxDay() const
				{ return m_defaultMaxDay; }

			unsigned long inactivityTimeout() const
				{ return m_inactivityTimeout; }

			const std::string & baseUrl()const
				{ return m_baseUrl; }

			bool isVerbose() const
				{ return m_verbose; }

			bool ihdc() const
				{ return m_Ihdc; }

			bool useSecurity() const
				{ return m_useSecurity; }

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
				ParamIeBaseUrl,
				ParamIeExpirationDays,
				ParamIeMaxDay,
				ParamIeHistoricalCount,
				ParamIeUseSecurity,
				ParamIeCertificateName,
				ParamEqRequestType,
				ParamEqUser,
				ParamEqPwd,
				ParamEqUserId,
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
				std::string m_szPort;
				std::string m_baseUrl;	
				std::string m_certificateName;
				ULONG m_defaultTimeout;
				USHORT m_defaultMaxRetry;
				USHORT m_expirationDays;
				USHORT m_defaultMaxDay;
				USHORT m_historicalCount;
				bool m_bLog;
				bool m_Ihdc;
				bool m_verbose;
				bool m_useSecurity;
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