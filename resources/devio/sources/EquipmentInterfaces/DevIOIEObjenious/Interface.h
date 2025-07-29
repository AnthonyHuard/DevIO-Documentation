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

#ifndef _objenious_interface_h_
#define _objenious_interface_h_

#include "EventManager.h"
#include "HttpClient.h"
#include "Equipments.h"
#include "Action.h"
#include "IInterface.h"
#include "CommonMessage.h"

namespace DevIO { namespace ObjeniousIE {

	/// @brief Représente l'interface Objenious
	class Interface: public DevIO::IoT::IInterface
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

			const std::string & backUrl()const
				{ return m_backUrl; }

			bool ihdc() const
				{ return m_Ihdc; }

			ULONG defaultTimeout() const
				{ return m_defaultTimeout; }

			USHORT defaultMaxRetry() const
			{ return m_defaultMaxRetry; }

			USHORT defaultMaxDay() const
			{ return m_defaultMaxDay; }

			USHORT defaultMaxRecordDay() const
			{ return m_defaultMaxRecordDay; }

			USHORT itemsLimit() const
			{ return m_itemsLimit; }

			const std::string& baseUrl() const
			{ return m_baseUrl; }

			bool isVerbose() const
			{ return m_verbose; }

			bool isPayLoad() const
			{ return m_payLoad; }

			volatile HttpClient& httpClient()
			{ return *m_pHttpClient; }

			unsigned long inactivityTimeout() const
			{ return m_inactivityTimeout; }

			const std::string & internalName() const
			{ return m_szInternalName; }
			
			const std::string & proxy() const
				{ return m_proxy; }

			enum Parameters
			{
				ParamIeServer,				///< Nom du serveur Devio
				ParamIeName,				///< Nom de l'IE
				ParamIeLog,					///< Indicateur de journalisation
				ParamIeIhdc,
				ParamIeBaseUrl,
				ParamIeListenUrl,
				ParamIeApiKey,
				ParamIeVerbose,
				ParamIeEqInactivityTimeout,
				ParamIeMaxDay,
				ParamIeMaxRecordDay,
				ParamIEPayLoad,
				ParamEqType,
				ParamIeEqLimit,
				ParamEqPort,
				ParamEqFr,
				ParamIeProxy,
				ParamLast
			};

			DevIOParameters parameters;		///< Liste des paramètres formels

			volatile EventManager eventManager;
			Equipments equipments;
			DevIO::IoT::DecoderFactory decoderFactory;
			DevIO::IoT::EncoderFactory encoderFactory;

			static PCSTR m_szVersion;		///< Version de l'IE
			virtual bool PrepareDecode(json_spirit::mObject& obj,DevIO::IoT::IDecoder *pDecoder,DevIO::IoT::CommonMsg & commonMsg);

		private:
			VOID setup( DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest );
			void connectOrDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);

			std::string m_szServerName;
			std::string m_szInternalName;
			std::string m_dataBasePath;
			std::string m_baseUrl;
			std::string m_backUrl;
			std::string m_apiKey;
			std::string m_proxy;
			ULONG m_defaultTimeout;
			USHORT m_defaultMaxRetry;
			USHORT m_defaultMaxDay;
			USHORT m_defaultMaxRecordDay;
			USHORT m_itemsLimit;
			bool m_bLog;
			bool m_Ihdc;
			bool m_verbose;
			bool m_payLoad;

			HttpClient* m_pHttpClient;
			unsigned long m_inactivityTimeout;
			
			static Interface * pInterface;		///< Objet statique principal

			volatile DevIO::kit::Thread m_channelProcessingThread;
			volatile bool m_stopChannelProcessing;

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
