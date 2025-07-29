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

#ifndef _eventhubie_interface_h_
#define _eventhubie_interface_h_

#include "Equipments.h"
#include "EventManager.h"
#include "Action.h"

#pragma managed
#include <gcroot.h>
#include <msclr\marshal_cppstd.h>
#include "EventProcessor.h"

using namespace System;
using namespace Microsoft::Azure::EventHubs;
using namespace Microsoft::Azure::EventHubs::Processor;

namespace DevIO { namespace EventHubIE {

	struct eventHubConfiguration
	{
		std::string eventHubName;
		std::string eventHubConnectionString;
		std::string storageConnectionString;
		std::string storageContainerName;
		std::string consumerGroup;
	};
	typedef Collections::Generic::Dictionary<String ^, EventProcessorHost ^> processorHostDictionary;

	/// @brief Représente l'interface EventHub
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

			const std::string & deviceIdKey() const
				{	return m_deviceIdKey; }

			const std::string & blocIdKey() const
				{	return m_blocIdKey;	}

			const std::string & sensorIdKey() const
				{ return m_sensorIdKey; }

			const std::string & valueKey() const
				{ return m_valueKey; }

			const std::string & stateKey() const
				{ return m_stateKey; }

			const std::string & timestampKey() const
				{	return m_timestampKey;	}

			bool histo() const 
				{ return m_histo; }

			ULONG defaultTimeout() const
				{ return m_defaultTimeout; }

			USHORT defaultMaxRetry() const
				{ return m_defaultMaxRetry; }

			USHORT defaultMaxDay() const
				{ return m_defaultMaxDay; }

			unsigned long inactivityTimeout() const
				{ return m_inactivityTimeout; }

			enum Parameters
			{
				ParamIeServer,				///< Nom du serveur Devio
				ParamIeName,				///< Nom de l'IE
				ParamIeLog,					///< Indicateur de journalisation
				ParamIeHisto,	
				ParamIePushPeriod,
				ParamIeDeviceIdKey,
				ParamIeBlocIdKey,
				ParamIeSensorIdKey,
				ParamIeValueKey,
				ParamIeStateKey,
				ParamIeTsmpKey,
				ParamIeConfigurationFile,
				ParamIqConfigurationName,
				ParamLast
			};
			DevIOParameters parameters;		///< Liste des paramètres formels
			
			gcroot<processorHostDictionary ^>& eventProcessorHostDictionary() { return m_eventProcessorHostDictionary; }
			
			volatile EventManager eventManager;
			Equipments equipments;
			static PCSTR m_szVersion;		///< Version de l'IE

			void queueDelayedWrite(Event::Ptr evnt);
			bool eventProcessorHostInit(const std::string& configurationName);
			bool executeDelayedWrites();

		private:
			VOID setup( DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest );
			void connectOrDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);

			std::string m_szServerName;
			std::string m_szInternalName;
			std::string m_configurationFilePath;
			std::string m_configurationFileName;
			std::string m_deviceIdKey;
			std::string m_blocIdKey;
			std::string m_sensorIdKey;
			std::string m_valueKey;
			std::string m_stateKey;
			std::string m_timestampKey;
			std::string m_pathBase;
			bool m_bLog;
			bool m_histo;
			bool m_stopThreads;
			ULONG m_defaultTimeout;
			USHORT m_defaultMaxRetry;
			USHORT m_defaultMaxDay;
			unsigned long m_inactivityTimeout;
			time_t m_lastWriteTime;

			typedef std::queue<Event::Ptr> EventQueue;
			LONG m_pushPeriod;
			DevIOMutex m_delayedWriteMutex;
			EventQueue m_delayedWrite;
			HANDLE m_hConfigFile;
			boost::shared_ptr<DevIO::kit::Thread> m_thread;
			
			static Interface * pInterface;		///< Objet statique principal
			static DevIOParameterDescription m_parametersDescription[];

			gcroot<processorHostDictionary ^> m_eventProcessorHostDictionary = gcnew processorHostDictionary(); ///< Map of event processor host 


			bool parseConfigurationFile(const std::string& configurationName, eventHubConfiguration& eventHubConf);
			void getConfiguration(json_spirit::mObject & configuration, eventHubConfiguration& eventHubConf);
			DWORD pushAllProperties(LPVOID unused);
		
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