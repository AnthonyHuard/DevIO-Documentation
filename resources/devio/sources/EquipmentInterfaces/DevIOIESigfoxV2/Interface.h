//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _sigfox_interface_h_
#define _sigfox_interface_h_

#include "EventManager.h"
#include "HttpClient.h"
#include "Equipments.h"
#include "Action.h"
#include "IInterface.h"
#include "CommonMessage.h"
#include "DataBase.h"

namespace DevIO { namespace SigFoxIE {


	/// @brief Représente l'interface SigFox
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

			const std::string & dataBasePath() const
				{ return m_dataBasePath; }

			const std::string & backUrl()const
				{ return m_backUrl; }

			const std::string & backendId()const
				{ return m_backendId; }

			const std::string & group()const
				{ return m_Group; }

			const std::string & listenUrl()const
				{ return m_listenUrl; }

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

			const std::string& baseUrl() const
			{ return m_baseUrl; }

			bool isVerbose() const
			{ return m_verbose; }

			bool isPayload() const
			{ return m_payload; }

			bool boolAreAlarms() const
			{ return m_boolAreAlarms; }

			bool noGarbage() const
			{ return m_noGarbage; }

			bool oneDevice() const
			{ return m_oneDevice; }

			bool forceOneDevice() const
			{ return m_forceOneDevice; }

			bool bidir() const
			{ return m_bidir; }

			bool UnsolicitedData() const
			{ return (!m_bNoUnsolicitedData); }

			std::string getApiKey();
			std::string getMiscApisCtx();
			void setMiscApisCtx(std::string line);

			DataBase::Ptr dataBase()
			{ return m_pDataBase; }

			volatile HttpClient& httpClient()
			{ return *m_pHttpClient; }

			unsigned long inactivityTimeout() const
				{ return m_inactivityTimeout; }

			unsigned long miscTimer() const
				{ if(m_Group != "")
					return m_miscTimer;
				  else
					return 0;}

			USHORT callBackService() const
				{ return m_callBackService;}

			USHORT callBackData() const
				{ return m_callBackData;}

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
				ParamIeBackUrl,
				ParamIeListenUrl,
				ParamIeNoUnsolicitedData,
				ParamIeUser,
				ParamIePwd,
				ParamIeGroup,
				ParamIeVerbose,
				ParamIeMISC,
				ParamIeEqInactivityTimeout,
				ParamIeCallBackService,
				ParamIeCallBackData,
				ParamEqSigfox,
				ParamEqFr,
				ParamMaxDay,
				ParamIeMaxRecordDay,
				ParamIEPayload,
				ParamIEBoolAreAlarms,
				ParamIeNoGarbage,
				ParamIeEqOneDevice,
				ParamIeEqForceOneDevice,
				ParamIeBidir,
				ParamIeBackendId,
				ParamEqType,
				ParamBlocModel,
				ParamIeProxy,
				ParamLast
			};

			DevIOParameters parameters;		///< Liste des paramètres formels

			volatile EventManager eventManager;
			Equipments equipments;
			DevIO::IoT::DecoderFactory decoderFactory;
			DevIO::IoT::EncoderFactory EncoderFactory;
			static PCSTR m_szVersion;		///< Version de l'IE
			
			typedef DevIOScopedLockPtr<Interface> Locked;
			struct DOWNLINK_INFO{
				unsigned int ctx;
				unsigned int Http;
				std::string data;
			};
			std::list<DOWNLINK_INFO> m_DownlinkList;
			void setDownlinks(unsigned int ctx,unsigned int Http,std::string data);
			bool GetDownLinks(DOWNLINK_INFO *info);
			volatile DevIOMutex & mutex() volatile;
			virtual bool PrepareDecode(json_spirit::mObject& obj,DevIO::IoT::IDecoder *pDecoder,DevIO::IoT::CommonMsg & commonMsg);

			bool isSetupDo() { return m_SetupDo; }
			void SetupDo() { m_SetupDo = true; }

		private:

			bool m_SetupDo;
			volatile DevIOMutex			m_DownlinkMutex;
			VOID setup( DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest );
			void connectOrDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
			void initSQLiteDataBase();

			virtual bool canStoreStates();
			virtual json_spirit::mValue retrieveStates(const std::string& deviceId);
			virtual void storeStates(const std::string& deviceId, const json_spirit::mValue& states);

			std::string m_szServerName;
			std::string m_szInternalName;
			std::string m_dataBasePath;
			std::string m_baseUrl;
			std::string m_backUrl;
			std::string m_listenUrl;
			bool m_bNoUnsolicitedData;
			std::string m_user;
			std::string m_pwd;
			std::string m_Group;
			std::string m_backendId;
			std::string m_proxy;
			ULONG m_defaultTimeout;
			USHORT m_defaultMaxRetry;
			USHORT m_defaultMaxDay;
			USHORT m_defaultMaxRecordDay;
			bool m_bLog;
			bool m_Ihdc;
			bool m_verbose;
			bool m_payload;
			bool m_boolAreAlarms;
			bool m_noGarbage;
			bool m_oneDevice;
			bool m_forceOneDevice;
			bool m_bidir;
			HttpClient* m_pHttpClient;
			DataBase::Ptr m_pDataBase;
			unsigned long m_inactivityTimeout;
			unsigned long m_miscTimer;
			USHORT m_callBackService;
			USHORT m_callBackData;
			
			volatile DevIO::kit::Thread m_channelProcessingThread;
			volatile bool m_stopChannelProcessing;

			volatile DevIO::kit::Thread m_MiscProcessingThread;
			volatile bool m_stopMiscProcessing;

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
			// class MiscInitializer
			class MiscInitializer
			{
				public:
					MiscInitializer(volatile DevIO::kit::Thread& m_MiscProcessingThread);
					~MiscInitializer();

					DWORD MiscProcessing(LPVOID unused);

				private:
					 volatile DevIO::kit::Thread &m_MiscProcessingThread;
					 bool m_stopMiscProcessing;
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
