//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2016					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _MCX_interface_h_
#define _MCX_interface_h_

#include "EventManager.h"
#include "HttpClient.h"
#include "Equipments.h"
#include "Action.h"

namespace DevIO { namespace MCXIE {


	/// @brief Représente l'interface MCX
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

			const std::string & dataBasePath() const
				{ return m_dataBasePath; }

			bool ihdc() const
				{ return m_Ihdc; }

			ULONG defaultTimeout() const
				{ return m_defaultTimeout; }

			USHORT defaultMaxRetry() const
			{ return m_defaultMaxRetry; }

			USHORT defaultMaxDay() const
			{ return m_defaultMaxDay; }

			bool isVerbose() const
			{ return m_verbose; }

			volatile HttpClient& httpClient()
			{ return *m_pHttpClient; }

			unsigned long inactivityTimeout() const
				{ return m_inactivityTimeout; }

			unsigned long recordNumber() const
				{ return m_recordNumber; }

			const std::string & internalName() const
				{ return m_szInternalName; }


			enum Parameters
			{
				ParamIeServer,				///< Nom du serveur Devio
				ParamIeName,				///< Nom de l'IE
				ParamIeLog,					///< Indicateur de journalisation
				ParamIeIhdc,
				ParamIeUser,
				ParamIePwd,
				ParamIeVerbose,
				ParamIeEqInactivityTimeout,
				ParamIeRecordNumber,
				ParamEqFr,
				ParamEqHttps,
				ParamDataLen,
				ParamMaxDay,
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
			std::string m_user;
			std::string m_pwd;
			ULONG m_defaultTimeout;
			USHORT m_defaultMaxRetry;
			USHORT m_defaultMaxDay;
			bool m_bLog;
			bool m_Ihdc;
			bool m_verbose;
			HttpClient* m_pHttpClient;
			unsigned long m_inactivityTimeout;
			unsigned long m_recordNumber;
			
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

} }

#endif
