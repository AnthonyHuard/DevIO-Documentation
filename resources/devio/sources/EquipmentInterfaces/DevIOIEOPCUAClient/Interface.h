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

#ifndef _opcuaclient_interface_h_
#define _opcuaclient_interface_h_

#include "Equipments.h"
#include "EventManager.h"
#include "Action.h"
#include <gcroot.h>
#include <msclr\marshal_cppstd.h>

#define QUEUE_SIZE 1

using namespace System;
using namespace Opc::Ua;
using namespace Opc::Ua::Client;
using namespace Opc::Ua::Client::Controls;
namespace DevIO { namespace OPCUAClientIE {

	/// @brief Représente l'interface OPCUAClient
	class Interface
	{
	public:
		Interface();

		/// @brief Fonction principale appelée par ::main
		VOID main(INT Argc, CHAR *Argv[]);

		static Interface & global()
		{
			return *pInterface;
		}

		const std::string & serverName() const
		{
			return m_szServerName;
		}

		const std::string & serverOPC() const
		{
			return m_szServerOPCUrl;
		}

		const std::string & internalName() const
		{
			return m_szInternalName;
		}

		const std::string & getSeparator() const
		{
			return m_separator;
		}

		const std::string & getAbsolutePath() const
		{
			return m_absolutePath;
		}

		const std::string& getNamespaceIndex() const
		{
			return m_namespaceIndex;
		}

		const std::string& dataBasePath() const
		{
			return m_dataBasePath;
		}

		const std::string& certStorePath() const
		{
			return m_certStorePath;
		}

		LONG publishingInterval() const
		{
			return m_publishingInterval;
		}

		ULONG defaultTimeout() const
		{
			return m_defaultTimeout;
		}

		INT discoverTimeout() const
		{
			return (INT)m_discoverTimeout;
		}

		UINT maxReturned() const
		{
			return (UINT)m_maxReturned;
		}

		ULONG queueSize() const
		{
			return ((m_queueSize == 0)? QUEUE_SIZE : m_queueSize);
		}

		USHORT defaultMaxRetry() const
		{
			return m_defaultMaxRetry;
		}

		USHORT defaultMaxDay() const
		{
			return m_defaultMaxDay;
		}

		bool addressID() const
		{
			return m_addressID;
		}

		bool nodeID() const
		{
			return m_nodeID;
		}

		bool useSecurity() const
		{
			return m_useSecurity;
		}

		bool discoverProperties() const
		{
			return m_discoverProperties;
		}

		bool discoverEvents() const
		{
			return m_discoverEvents;
		}

		bool discoverMethods() const
		{
			return m_discoverMethods;
		}

		bool closeSession() const
		{
			return m_closeSession;
		}

		bool read() const
		{
			return m_read;
		}

		bool ihdc() const
		{
			return m_ihdc;
		}

		unsigned long inactivityTimeout() const
		{
			return m_inactivityTimeout;
		}

		bool acceptUntrusted() const { return m_acceptUntrusted; }
		bool certificateStore() const { return m_certificateStore; }
		bool currentUser() const { return m_currentUser; }

		enum Parameters
		{
			ParamIeServer,				///< Nom du serveur Devio
			ParamIeName,				///< Nom de l'IE
			ParamIeLog,					///< Indicateur de journalisation
			ParamIeIhdc,
			ParamIeServerOPC,
			ParamIeUseSecurity,
			ParamIePublishInterval,
			ParamIeInactivityTimeout,
			ParamIeSeparator,
			ParamIeAddressID,
			ParamIePushPeriod,
			ParamIeAbsolutePath,
			ParamIeMaxDay,
			ParamIeMaxReturned,
			ParamIeReconnectPeriod,
			ParamIeTraceMask,
			ParamIeProperties,
			ParamIeEvents,
			ParamIeMethods,
			ParamIeCheckDomain,
			ParamIeAcceptUntrusted,
			ParamIeEqNamespaceIndex,
			ParamIeEqNodeID,
			ParamIeCloseSession,
			ParamIeDiscoverTimeout,
			ParamIeCertStorePath,
			ParamIeEqQueueSize,
			ParamIeEqRead,
			ParamEqURLDirectory,
			ParamEqBranch,
			ParamEqProtocol,
			ParamEqReverseConnect,
			ParamEqGetReverseConnectEndpoint,
			ParamEqSecurityMode,		///< None_1, Sign_2, SignAndEncrypt_3. par défaut : None_1
			ParamEqSecurityPolicy,		///< None, Basic128Rsa15, Basic256, Aes128_Sha256_RsaOaep, Basic256Sha256, Aes256_Sha256_RsaPss. par défaut : None
			ParamEqServerCertificate,	///< Nom commun du certificat serveur(pour l'option CertificateStore)/ nom du fichier de certificat serveur 
			ParamEqCertStoreW,
			ParamEqCurrentUser,
			ParamMethod,
			ParamEvent,
			ParamFileMethodIndex,
			ParamLast
		};

		DevIOParameters parameters;		///< Liste des paramètres formels

		volatile EventManager eventManager;
		Equipments equipments;
		static PCSTR m_szVersion;		///< Version de l'IE

		ref class EquipmentCallback {
		public:
			EquipmentCallback(bool s, std::string const& a, std::string const& ca)
				: m_selectEndpoint(s)
				, m_address(msclr::interop::marshal_as<String^>(a))
				, m_callAddress(msclr::interop::marshal_as<String^>(ca)) {}
			void endWaitingForConnection(Threading::Tasks::Task<ITransportWaitingConnection^>^);

			String^ address() { return m_address; }
			String^ callAddress() { return m_callAddress; }
			bool selectEndpoint() { return m_selectEndpoint; }
		private:
			String^ m_address;
			String^ m_callAddress;
			bool m_selectEndpoint;
		};
		ref class SessionData {
		public:
			SessionData() : session(nullptr), reverseConnectManager(nullptr), equipments(nullptr){}
			ISession^ session;
			ReverseConnectManager^ reverseConnectManager;
			Collections::Generic::List<String^>^ equipments;
		};
		typedef Collections::Generic::Dictionary<String ^, SessionData ^> SessionIdentityMap;
		typedef Collections::Generic::Dictionary<String ^, SessionIdentityMap ^> SessionDictionary;
		gcroot<SessionDictionary ^> sessionDictionary = gcnew SessionDictionary(); ///< Map of OPCUA CLIENT Session 
		gcroot<ReverseConnectManager ^> reverseConnectManager;

		NodeId ^ GetNodeId(ISession ^session, String ^ nodeName);

		void queueDelayedWrite(Event::Ptr evnt);
		bool executeDelayedWrites();

		Action::Result initializeClientServer(String ^serverUrl, IUserIdentity^ identity, bool reverse, bool getReverseEndpoint, std::string const& address, std::string const& callAddress, ULONG ulTimeOut);
		void sessionInit(String^ serverUrl, IUserIdentity^ identity, String^ equipmentAddress,EndpointDescription^ endpointDescription, ITransportWaitingConnection^ connection = nullptr);

		ApplicationConfiguration^ configuration() const { return m_applicationInstance->ApplicationConfiguration; }

	private:
		VOID setup(DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest);
		void connectOrDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
		void disconnectAll(ISession ^session);
		void closeAll();
		void sessionKeepAlive(ISession ^session, KeepAliveEventArgs ^e);

		std::string m_szServerName;
		std::string m_szInternalName;
		std::string m_szServerOPCUrl;
		std::string m_separator;
		std::string m_namespaceIndex;
		std::string m_absolutePath;
		std::string m_configFile;
		std::string m_dataBasePath;
		std::string m_certStorePath;
		bool m_bLog;
		bool m_useSecurity;
		bool m_addressID;
		bool m_nodeID;
		bool m_discoverProperties;
		bool m_discoverEvents;
		bool m_discoverMethods;
		bool m_checkDomain;
		bool m_acceptUntrusted;
		bool m_closeSession;
		bool m_certificateStore;
		bool m_currentUser;
		bool m_read;
		bool m_ihdc;
		unsigned long m_inactivityTimeout;
		LONG m_publishingInterval;
		LONG m_discoverTimeout;
		ULONG m_queueSize;
		ULONG m_defaultTimeout;
		ULONG m_maxReturned;
		USHORT m_defaultMaxRetry;
		USHORT m_defaultMaxDay;
		ULONG m_traceMask;

		volatile DevIO::kit::Thread m_channelProcessingThread;
		volatile bool m_stopChannelProcessing;

		static const std::set<std::string> m_addressSeparator;

		typedef std::queue<Event::Ptr> EventQueue;
		LONG m_pushPeriod;
		bool m_stopThreads;
		DevIOMutex m_delayedWriteMutex;
		EventQueue m_delayedWrite;
		DevIO::kit::Thread m_delayedWriteThread;
		DWORD pushAllProperties(LPVOID unused);

		static Interface * pInterface;		///< Objet statique principal
		static DevIOParameterDescription m_parametersDescription[];
		static void sessionKeepAliveEvent(ISession ^session, KeepAliveEventArgs ^e);
		static void OpcTrace(System::Object^ sender, Opc::Ua::TraceEventArgs^ e);
		static void certificateValidator_CertificateValidation(CertificateValidator ^sender, CertificateValidationEventArgs ^e);
		static bool foundSession(ISession ^session);

		gcroot<Opc::Ua::Configuration::ApplicationInstance ^> m_applicationInstance;
		gcroot<SessionReconnectHandler ^> m_reconnectHandler;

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
