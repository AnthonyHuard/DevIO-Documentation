//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2019					  |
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
				ParamIeReplyTopic,
				ParamIeRequestTopic,
				ParamIeWriteTopic,
				ParamIeEqInactivityTimeout,
				ParamIeNoRefresh,	
				ParamIeHisto,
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
			std::string m_replyTopic;
			std::string m_requestTopic;
			std::string m_writeTopic;
			bool m_bLog;
			bool m_noRefresh;
			bool m_histo;
			ULONG m_defaultTimeout;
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