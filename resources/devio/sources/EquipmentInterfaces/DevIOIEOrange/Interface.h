//-----------------------------------------------------------------------------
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
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _orangeie_interface_h_
#define _orangeie_interface_h_

#include "EventManager.h"
#include "HttpClient.h"
#include "Equipments.h"
#include "Action.h"
#include "IInterface.h"
#include "CommonMessage.h"
#include "DataBase.h"

namespace DevIO { namespace OrangeIE {

	/// @brief Représente l'interface Orange
	class Interface : public DevIO::IoT::IInterface
	{
		public:
			Interface();

			/// @brief Fonction principale appelée par ::main
			VOID main(INT Argc, CHAR *Argv[]);

			static Interface & global()
				{ return *pInterface; }

			const std::string & serverName() const
				{ return m_szServerName; }

			bool isVerbose() const
				{ return m_verbose; }

			bool oneDevice() const
				{ return m_oneDevice; }

			bool ihdc() const
				{ return m_Ihdc; }

			bool isPayLoad() const
				{ return m_payLoad; }

			bool forceOneDevice() const
				{ return m_forceOneDevice; }

			const std::string& baseUrl() const
				{ return m_baseUrl; }

			const std::string& ptag() const
				{ return m_ptag; }

			const std::string& tag() const
				{ return m_tag; }

			bool downlink() const
				{ return m_downlink; }

			DataBase::Ptr dataBase()
				{ return m_pDataBase; }

			volatile HttpClient& httpClient()
				{ return *m_pHttpClient; }

			ULONG defaultTimeout() const
				{ return m_defaultTimeout; }

			ULONG discoveryLimit() const
				{ return m_discoveryLimit;}

			USHORT defaultMaxRetry() const
				{ return m_defaultMaxRetry; }

			USHORT defaultMaxDay() const
				{ return m_defaultMaxDay; }

			const std::string & internalName() const
				{ return m_szInternalName; }

			unsigned long inactivityTimeout() const
				{ return m_inactivityTimeout; }

			enum Parameters
			{
				ParamIeServer,				///< Nom du serveur Devio
				ParamIeName,				///< Nom de l'IE
				ParamIeLog,					///< Indicateur de journalisation
				ParamIeIhdc,
				ParamIePayLoad,
				ParamIeBaseUrl,
				ParamIeApiKey,
				ParamIePrefixTag,
				ParamIeTag,
				ParamIeVerbose,
				ParamEqOrange,
				ParamEqFr,
				ParamEqType,
				ParamEqPort,
				ParamIeEqOneDevice,
				ParamIeEqForceOneDevice,
				ParamIeEqInactivityTimeout,
				ParamIeDownlink,
				ParamMaxDay,
				ParamIeDiscoveryLimit,
				ParamBlocModel,
				ParamLast
			};

			DevIOParameters parameters;		///< Liste des paramètres formels

			volatile EventManager eventManager;
			Equipments equipments;
			DevIO::IoT::DecoderFactory decoderFactory;
			DevIO::IoT::EncoderFactory EncoderFactory;
			static PCSTR m_szVersion;		///< Version de l'IE

			virtual bool PrepareDecode(json_spirit::mObject& obj,DevIO::IoT::IDecoder *pDecoder,DevIO::IoT::CommonMsg & commonMsg);

		private:
			VOID setup( DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest );
			void connectOrDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
			void initSQLiteDataBase();

			std::string m_szServerName;
			std::string m_szInternalName;
			std::string m_baseUrl;
			std::string m_apiKey;
			std::string m_ptag;
			std::string m_tag;
			std::string m_dataBasePath;
			bool m_bLog;
			bool m_verbose;
			bool m_oneDevice;
			bool m_forceOneDevice;
			bool m_downlink;
			bool m_Ihdc;
			bool m_payLoad;
			DataBase::Ptr m_pDataBase;
			HttpClient* m_pHttpClient;
			ULONG m_defaultTimeout;
			ULONG m_discoveryLimit;
			USHORT m_defaultMaxRetry;
			USHORT m_defaultMaxDay;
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
} }

#endif
