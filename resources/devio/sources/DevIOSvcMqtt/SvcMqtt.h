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

#ifndef _svcm_SvcMqtt_h_
#define _svcm_SvcMqtt_h_

#include <unordered_map>
#include <unordered_set>
#include <memory>
#include <set>
#include <list>
#include <future>
#include <vector>
#include <memory>
#include <string>

#include <DevIOKitError.h>
#include <DevIOKitTrace.h>
#include <DevIOKitThreads.h>
// JSON
#include <json_spirit_reader_template.h>
#include <json_spirit_writer_template.h>

//PAHO-MQTT
#include <mqtt/async_client.h>
#include "MqttCallback.h"

//BOOST
#include <boost/property_tree/ptree.hpp>
#include <boost/regex.hpp>
#include <boost/shared_array.hpp>
#include <boost/property_tree/xml_parser.hpp>

#define URI_SSL "ssl://"
#define URI_TCP "tcp://"
#define URI_WS  "ws://"
#define URI_WSS "wss://"

#define  MAX_TEXTE_VALEURARRAY		 50	    // pour recevoir les valeurs des octets d'array en texte.
#define  MAX_TEXTE_VALEUR2TEXTE		 8192	// pour recevoir les valeurs d'object en texte

namespace DevIO { namespace SvcMqtt {

	class SvcMqtt
	{
		public:
			SvcMqtt();

			static SvcMqtt & global()
			{
				return *psvcMqtt;
			}

			struct FunctionConfig {
				std::string type;
				std::string publishTopic;
				int qos;
			};
			typedef std::map<std::string, FunctionConfig> functionMap;
			
			struct FieldDesc {
				FieldDesc() : id(0), type(json_spirit::null_type), isKey(false) {}
				FieldDesc(int i, json_spirit::Value_type t, bool k) : id(i), type(t), isKey(k) {}

				int id;
				json_spirit::Value_type type;
				bool isKey;
			};

			const std::string & hostName() { return m_hostName; }
			FunctionConfig& functionConfig(const std::string& type) { return m_functionConfig[type]; }
			MqttCallback::Ptr callback() { return m_cb; }

			bool init(const std::string& pathBin, const std::string& pathBase);
			bool connectMQTTAsync();
			bool parseConfigFile(const std::string& file);
			bool parseFunction(FunctionConfig &function, const boost::property_tree::ptree& m);
			void publish(const std::string& message, const std::string& type);
			void initMQTTAsync(const std::string& pathBin, const std::string& pathBase);
			void logMessage(const std::string& message);
			void closingSvcMqtt();
			void replaceAll(std::string& str, const std::string& from, const std::string& to);
			std::string currentDate();
			
		private:
			json_spirit::mValue getValue(int position);
			void replace(std::string& strToReplace);
			std::string getServerName();

			time_t m_logTime;
			FILE* m_logFile;
			size_t m_logMessageCount;
			size_t m_logFileCount;
			size_t m_logBufferSize;
			bool m_logBufferFlush;
			boost::shared_array<char> m_logBuffer;
			std::string m_logDirectory;

			mqtt::async_client *m_mqttClient;
			mqtt::connect_options_ptr m_connOptsPtr;
			MqttCallback::Ptr m_cb;
			delivery_listener::Ptr m_cbPubListener;

			std::string m_user;
			std::string m_pwd;
			std::string m_certStore;
			std::string m_caCertificate;
			std::string m_pathCACertFile;
			std::string m_clientCertificate;
			std::string m_pathClientCertFile;
			std::string m_clientPrivateKey;
			std::string m_clientPrivateKeyPassword;
			std::string m_pathClientPrivateKeyFile;
			std::string m_hostName;
			std::string m_clientId;
			std::string m_endpoint;
			bool m_websocket;
			int m_port;
			int m_minInterval;
			int m_maxInterval;
			int m_keepaliveInterval;
			int m_connectTimeout;
			bool m_cleanSession;
			bool m_ack;

			functionMap m_functionConfig;
			static SvcMqtt * psvcMqtt;
	};
}}
#endif
