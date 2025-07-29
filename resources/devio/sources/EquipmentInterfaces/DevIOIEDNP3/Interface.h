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

#ifndef _dnp3_interface_h_
#define _dnp3_interface_h_

#include "Equipments.h"
#include "EventManager.h"
#include "Action.h"
#include "SecureAuthentification.h"
#include "IncomingCallBack.h"


namespace DevIO { namespace DNP3IE {

/// @brief Représente l'interface DNP3
	typedef boost::shared_ptr<DEVIO_SRV_READ> ReadRequestPtr;
	typedef std::set<USHORT> DataPresence;
	struct BlocDesc {
		USHORT numberOfData;
		ULONG additionalLength;
	};
	typedef boost::shared_ptr<BlocDesc> BlocDescPtr;
	typedef boost::weak_ptr<BlocDesc> BlocDescWeakPtr;
	struct Bloc {
		BlocDescWeakPtr blocDesc;
		ReadRequestPtr request;
		ULONG currentAdditionalLength;
		DataPresence presence;
	};
	typedef boost::shared_ptr<Bloc> BlocPtr;
	typedef std::vector<BlocDescPtr> BlocDescList;
	typedef std::map<size_t, BlocPtr> BlocList;
	typedef std::map<EquipmentId, BlocList> AllBlocList;
	typedef std::map<std::string, SessionStruct> SessionMap;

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

			const std::string & internalName() const
			{
				return m_szInternalName;
			}

			const std::string & dataBasePath() const
			{
				return m_dataBasePath;
			}

			const std::string& configurationFile() const
			{
				return m_configurationFile;
			}

			ULONG defaultTimeout() const
			{
				return m_defaultTimeout;
			}

			ULONG integrityInterval() const
			{
				return m_integrityInterval;
			}

			ULONG linkStatusPeriod() const
			{
				return m_linkStatusPeriod;
			}

			ULONG responseTimeout() const
			{
				return m_responseTimeout;
			}

			USHORT defaultMaxRetry() const
			{
				return m_defaultMaxRetry;
			}

			USHORT tcpPortListener() const
			{
				return m_tcpPortListener;
			}

			USHORT localUdpPort() const
			{
				return m_localUdpPort;
			}

			TMWAPPL * applContext() const
			{
				return m_applContext;
			}

			bool isVerbose() const
			{
				return m_verbose;
			}

			bool closeSession() const
			{
				return m_closeSession;
			}

			bool periodiqueRequests() const
			{
				return m_periodiqueRequests;
			}

			bool dualEndPointEnabled() const
			{
				return m_dualEndPointEnabled;
			}

			bool unsolEnabled() const
			{
				return m_unsolEnabled;
			}

			bool openSession() const
			{
				return m_openSession;
			}

			bool forceDiscoverAll() const
			{
				return m_forceDiscoverAll;
			}

			bool forceDiscoverOutput() const
			{
				return m_forceDiscoverOutput;
			}

			bool noDiscoverEvenFamilly() const
			{
				return m_noDiscoverEvenFamilly;
			}

			bool ihdc() const
			{
				return m_ihdc;
			}

			bool qual16Bit() const
			{
				return m_qual16Bit;
			}

			TlsInfo tlsInfo() const
			{
				return m_tlsInfo;
			}

			SAInfo saInfo() const
			{
				return m_saInfo;
			}

			enum Parameters
			{
				ParamIeServer,				///< Nom du serveur Devio
				ParamIeName,				///< Nom de l'IE
				ParamIeLog,					///< Indicateur de journalisation
				ParamIeLinkStatusPeriod,
				ParamIeResponseTimeout,
				ParamIeVerbose, 
				ParamIeIhdc,
				ParamIeDBQueueSize,
				ParamIePushPeriod,
				ParamIeEventPeriod,
				ParamIeIntegrityPollInterval,
				ParamIeTraceMask,
				ParamIeOpenSession,
				ParamIeCloseSession,
				ParamIePeriodiqueRequests,
				ParamIeForceDiscoverAll,
				ParamIeForceDiscoverOutput,
				ParamIeNoDiscoverEvenFamilly,
				ParamIeLogMask,
				ParamIeCommandQualifier,
				ParamIeEqConfigurationFile,
				ParamCRBOPulseOn,
				ParamCRBOPulseOff,
				ParamCRBOClear,
				ParamCRBOTrip,
				ParamCRBOClose,
				ParamCRBONull,
				ParamCRBOLatchOn,
				ParamCRBOLatchOff,
				ParamOperate,
				ParamDirectOperate,
				ParamDirectOperateNoack,
				ParamSelect,
				ParamLast
			};

			DevIOParameters parameters;		///< Liste des paramètres formels


			volatile EventManager eventManager;
			Equipments equipments;
			static PCSTR m_szVersion;		///< Version de l'IE

			
			static void getAllBlocList(AllBlocList& allBlocList);

			static AllBlocList m_allBlocList;
			static DevIOMutex m_allBlocListMutex;
			
			void queueDelayedWrite(Event::Ptr evnt);
			bool executeDelayedWrites();

			bool readConfigurationFile(const std::string& configurationFile, SAInfo& saInfo, TlsInfo& tlsInfo,
				bool& unsolEnabled, bool& dualEndPointEnabled, USHORT& tcpPortListener, USHORT& localUdpPort);

			SessionMap& sessionMap() { return m_sessionMap; }

		private:
			VOID setup(DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest);
			VOID stop();
			void connectOrDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
			void initTls(TMWTARGIO_CONFIG& IOCnfg);
			static void messageCallback(const TMWDIAG_ANLZ_ID* anlzId, const TMWTYPES_CHAR* msg);
			bool timeForIntegrity(SessionStruct& sessionStruct);
			bool timeForUpdateKey(SessionStruct& sessionStruct);
			bool openDNP3session(const std::string& equipmentAddress, const std::string& equipmentCallAddress);
			bool ioCnfg(const std::string& equipmentAddress, const std::string& equipmentCallAddress, TMWTARGIO_CONFIG& IOCnfg);
		
			std::string m_szServerName;
			std::string m_szInternalName;
			std::string m_dataBasePath;
			std::string m_configurationFile;
			bool m_bLog;
			bool m_verbose;
			bool m_openSession;
			bool m_closeSession;
			bool m_periodiqueRequests;
			bool m_dualEndPointEnabled;
			bool m_unsolEnabled;
			bool m_forceDiscoverAll;
			bool m_forceDiscoverOutput;
			bool m_noDiscoverEvenFamilly;
			bool m_ihdc;
			bool m_qual16Bit;
			ULONG m_dbQueueSize;
			ULONG m_defaultTimeout;
			ULONG m_integrityInterval;
			ULONG m_linkStatusPeriod;
			ULONG m_responseTimeout;
			ULONG m_traceMask;
			LONG m_pushPeriod;
			LONG m_eventPeriod;
			USHORT m_defaultMaxRetry;
			USHORT m_tcpPortListener;
			USHORT m_localUdpPort;
			short m_logMask;
			TMWAPPL* m_applContext;
			SessionMap m_sessionMap;
			TlsInfo m_tlsInfo;
			SAInfo m_saInfo;

			volatile DevIO::kit::Thread m_channelProcessingThread;
			volatile bool m_stopChannelProcessing;

			typedef std::queue<Event::Ptr> EventQueue;
			bool m_stopThreads;
			DevIO::kit::Thread m_eventThread;
			DWORD pushAllRequests(LPVOID unused);
	
			DevIOMutex m_delayedWriteMutex;
			EventQueue m_delayedWrite;
			DevIO::kit::Thread m_delayedWriteThread;
			DWORD pushAllData(LPVOID unused);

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
	};
}}
#endif
