//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2018					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icmqtt_interface_h_
#define _icmqtt_interface_h_

#include "stdafx.h"
#include "EventManager.h"
#include "EventIncomingCallDestination.h"
#include "EventPublish.h"
#include "Topics.h"
#include "MqttClient.h"

#define URI_SSL "ssl://"
#define URI_TCP "tcp://"
#define URI_WS  "ws://"
#define URI_WSS "wss://"

namespace DevIO { namespace ICMqtt {

	class Interface
	{
		public:
			
			enum Qos
			{
				Qos0 = 0,	///< Le message est distribué une fois tout au plus, ou n'est pas distribué du tout
				Qos1 = 1,	///< Le message est toujours distribué au moins une fois
				Qos2 = 2,	///< Le message est toujours distribué une seule fois
			};

			Interface();

			/// @brief Fonction principale appelée par ::main
			VOID main(INT Argc, CHAR *Argv[]);

			static Interface & global()
				{ return *pInterface; }

			const std::string & serverName() const
				{ return m_szServerName; }

			_DEVIO_OBJECT_HANDLE handle() const
				{	return m_hHandle; }

			const std::string & dataBasePath() const
				{ return m_dataBasePath;}

			Qos qualityOfService() const
				{ return m_qualityOfService;}

			const std::string &	brokerAddress() const
				{ return m_broker;}

			const std::string & clientId() const
				{return m_clientId;}

			const std::string & trustStore() const
				{ return m_trustStore;}

			const std::string & keyStore() const
				{ return m_keyStore;}

			const std::string & user() const
				{	return m_user;}

			const std::string & pwd() const
				{	return m_pwd;}

			mqtt::async_client* mqttClient()
				{ return m_mqttClient;}

			bool connected() const
				{ return m_mqttClient->is_connected(); }

			bool alreadySubscribed() const
				{ return m_already; }

			void subscribed(bool already)
				{ m_already = already; }

			void setTopics(const EventIncomingCallDestination::topicInfoList& topicInfo)
				{ m_topicInfoList = topicInfo; }

			EventIncomingCallDestination::topicInfoList getTopics()
				{	return m_topicInfoList;}

			long keepaliveInterval() const
				{ return m_keepaliveInterval; }
			
			_DEVIO_CHANNEL & channel()
				{ return m_channel; }

			bool cleanSession()
				{ return m_cleanSession; }

			bool ack()
				{ return m_ack;}

			bool trace()
				{ return m_trace;}

			ULONG minInterval()
				{ return m_minInterval;}

			ULONG maxInterval()
				{ return m_maxInterval;}

			enum Parameters
			{
				ParamIcServer,					///< Nom du serveur Devio
				ParamIcName,					///< Nom de l'IE
				ParamIcHandle,					///< Handle de l'interface
				ParamIcBroker,					///< Adresse du broker mqtt
				ParamIcId,						///< Identifiant du client mqtt(unique)
				ParamIcTrustStore,				///< Le fichier au format PEM contenant les certificats numériques publics approuvés par le client
				ParamIcKeyStore,				
				ParamIcQos,						///< Qualités de service fournies par un client MQTT
				ParamIcUser,
				ParamIcPwd,
				ParamIcKeepAliveInterval,		///< Valeur de keepalive interval
				ParamIcLog,						///< Indicateur de journalisation
				ParamIcTopicsPath,				///< la liste des topics (Subscriber)
				ParamIcCleanSession,
				ParamIcWebSocket,
				ParamIcAck,
				ParamIcTrace,
				ParamIcMinInterval,				///< minRetryInterval Intervalle de relance minimum en secondes. Doubler à chaque tentative échouée.
				ParamIcMaxInterval,				///< maxRetryInterval Intervalle de relance maximal en secondes. Le doublage s'arrête ici lors de tentatives infructueuses.
				ParamLast
			};

			DevIOParameters parameters;			///< Liste des paramètres formels
			volatile EventManager eventManager;
			Topics mqttTopics;
			MqttClient mqttclients;
			
			static PCSTR m_szVersion;			///< Version de l'IE

		private:

			void initInterface(DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_CHANNEL> initInterfaceRequest);
			void getBrokerAddress(std::string addrStr);
			bool isWS();
			bool isTLS();

			std::string m_szServerName;
			std::string m_szInternalName;
			std::string m_dataBasePath;
			std::string m_broker;
			std::string m_clientId;
			std::string m_trustStore;
			std::string m_keyStore;
			std::string m_user;
			std::string m_pwd;
			Qos m_qualityOfService;
			mqtt::async_client *m_mqttClient;
			BOOL m_bLog;
			bool m_cleanSession;
			BOOL m_webSocket;
			bool m_ack;
			bool m_trace;
			bool m_already;
			ULONG m_minInterval;
			ULONG m_maxInterval;
			_DEVIO_CHANNEL m_channel;
			EventIncomingCallDestination::topicInfoList m_topicInfoList;
			long m_keepaliveInterval;
			
			_DEVIO_OBJECT_HANDLE m_hHandle;		/// handle du canal dans la base.

			static DevIOParameterDescription m_parametersDescription[];

			static Interface * pInterface;		///< Objet statique principal

			class Initializer
			{
				public:
					Initializer(const std::string & szInternalName, const std::string & szServerName);
					~Initializer();
			};
	};
}}

#endif