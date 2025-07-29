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

#ifndef _jsonmqttie_interface_h_
#define _jsonmqttie_interface_h_

#include "Equipments.h"
#include "EventManager.h"
#include "Action.h"

namespace DevIO { namespace JsonMQTTIE {


	/// @brief Représente l'interface JSONMQTT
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

			const std::string & replyTopic() const
				{ return m_replyTopic; }

			const std::string & requestTopic() const
				{ return m_requestTopic; }

			const std::string & writeTopic() const
				{ return m_writeTopic; }

			bool noRefresh() const
				{ return m_noRefresh; }

			bool incomingRemoteCnx() const
				{ return m_incomingRemoteCnx; }

			bool unsollData() const
				{ return m_unsollData; }

			bool readData() const
				{ return m_readData; }

			bool discoverParam() const
				{ return m_discoverParam; }

			bool noSynchronization() const
				{ return m_noSynchronization; }

			ULONG defaultTimeout() const
				{ return m_defaultTimeout; }

			USHORT defaultMaxRetry() const
				{ return m_defaultMaxRetry; }

			USHORT defaultMaxDay() const
				{ return m_defaultMaxDay; }

			unsigned long inactivityTimeout() const
				{ return m_inactivityTimeout; }

			short deviceIdTopic() const
				{ return m_deviceIdTopic; }

			short ioctrl() const
				{ return m_ioctrl; }

			const std::string & deviceIdKey() const
				{ return m_deviceIdKey; }

			const std::string & blocIdKey() const
				{ return m_blocIdKey; }

			const std::string & sensorIdKey() const
				{ return m_sensorIdKey; }

			const std::string & valueKey() const
				{ return m_valueKey; }

			const std::string & stateKey() const
				{ return m_stateKey; }

			const std::string& typeKey() const
				{ return m_typeKey; }

			const std::string& descrKey() const
				{ return m_descrKey; }

			const std::string& histoValue() const
				{ return m_histoValue; }

			const std::string& recordType() const
				{ return m_recordType; }

			const std::string & timestampKey() const
				{ return m_timestampKey; }

			enum Parameters
			{
				ParamIeServer,				///< Nom du serveur Devio
				ParamIeName,				///< Nom de l'IE
				ParamIeLog,					///< Indicateur de journalisation
				ParamIeReplyTopic,
				ParamIeRequestTopic,
				ParamIeWriteTopic,
				ParamIeNoRefresh,
				ParamIePushPeriod,
				ParamIeIncomingRemoteCnx,
				ParamIeUnsollData,
				ParamIeReadData,
				ParamIeDiscoverParam,
				ParamIeNoSynchronization,
				ParamIeIOCTRL,
				ParamIeDeviceIdKey,
				ParamIeBlocIdKey,
				ParamIeSensorIdKey,
				ParamIeValueKey,
				ParamIeStateKey,
				ParamIeTsmpKey,
				ParamIeTypeKey,
				ParamIeDescrKey,
				ParamIeHistoValue,
				ParamIeRecordType,
				ParamIeEqInactivityTimeout,
				ParamEqRemoteCnx,
				ParamIeDeviceIdTopic,
				ParamLast
			};

			DevIOParameters parameters;		///< Liste des paramètres formels

			volatile EventManager eventManager;
			Equipments equipments;
			static PCSTR m_szVersion;		///< Version de l'IE

			void queueDelayedWrite(Event::Ptr evnt);
			bool executeDelayedWrites();

			void opcState2DevioState(enum e_DEVIO_Status & usDevioStatus, USHORT usOPCState);
			bool getTime(const std::string& timestamp, _DEVIO_TIME& sTime);

		private:
			VOID setup( DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest );
			void connectOrDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
			long timeZone(const std::string& tz);

			std::string m_szServerName;
			std::string m_szInternalName;
			std::string m_replyTopic;
			std::string m_requestTopic;
			std::string m_writeTopic;
			std::string m_deviceIdKey;
			std::string m_blocIdKey;
			std::string m_sensorIdKey;
			std::string m_valueKey;
			std::string m_stateKey;
			std::string m_timestampKey;
			std::string m_typeKey;
			std::string m_descrKey;
			std::string m_histoValue;
			std::string m_recordType;
			bool m_bLog;
			bool m_noRefresh;
			bool m_incomingRemoteCnx;
			bool m_unsollData;
			bool m_readData;
			bool m_discoverParam;
			bool m_noSynchronization;
			ULONG m_defaultTimeout;
			USHORT m_defaultMaxRetry;
			USHORT m_defaultMaxDay;
			unsigned long m_inactivityTimeout;
			short m_deviceIdTopic;
			short m_ioctrl;
				
			volatile DevIO::kit::Thread m_channelProcessingThread;
			volatile bool m_stopChannelProcessing;


			static Interface * pInterface;		///< Objet statique principal
			static DevIOParameterDescription m_parametersDescription[];

			typedef std::queue<Event::Ptr> EventQueue;
			LONG m_pushPeriod;
			bool m_stopThreads;
			DevIOMutex m_delayedWriteMutex;
			EventQueue m_delayedWrite;
			DevIO::kit::Thread m_delayedWriteThread;
			DWORD pushAllProperties(LPVOID unused);
			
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