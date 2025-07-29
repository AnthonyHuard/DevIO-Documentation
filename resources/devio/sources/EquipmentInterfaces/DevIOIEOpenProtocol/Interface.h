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

#ifndef _IEOpPr_interface_h_
#define _IEOpPr_interface_h_

#include <windows.h>	      

#include <DevIO.h>
#include <DevIOKit.h>
#include <DevIOKitParameter.h>
#include <DevIOKitAutoRequest.h>
#include <DevIOKitThreads.h>
#include "EventManager.h"
#include "Equipments.h"

#include <fstream>

#include <gcroot.h>
using namespace System;
using namespace System::Reflection;

namespace DevIO { namespace IEOpenProtocol {

	/// @brief Représente l'interface SigFox
	class Interface
	{
		public:
			Interface();

			/// @brief Fonction principale appelée par ::main
			VOID main(INT Argc, CHAR *Argv[]);

			static Interface & global(){ return *pInterface; }

			const std::string & serverName() const{ return m_szServerName; }

			const std::string & dataBasePath() const{ return m_dataBasePath; }

			bool ihdc() const{ return m_Ihdc; }

			ULONG defaultTimeout() const{ return m_defaultTimeout; }

			USHORT defaultMaxRetry() const{ return m_defaultMaxRetry; }

			unsigned long inactivityTimeout() const	{ return m_inactivityTimeout; }

			const std::string & internalName() const { return m_szInternalName; }

			bool ignoreCallAddress() const{ return m_ignoreCallAddress; }
			
			USHORT _getRevNumParam() const{ return m_RevNumParam;}

			bool getSysMsgSubsC() const{return m_MsgSyst;}

			bool _getSafeMode() const { return m_ModeSafe; }

			const std::string pathToPsetFiles() const{return m_pathXML;}

			USHORT getSeqNumber() const{return m_SeqNumber;}
		
			void setSeqNumber()	{ if (m_SeqNumber < 99) m_SeqNumber++; else m_SeqNumber = 0; }
			
			void resetSeqNumber(){m_SeqNumber = 0;}

			bool getFlgKA() { return m_FlgKA; }
			void setFlgKA() { m_FlgKA = !m_FlgKA; }
			
			void setNumRevRES(USHORT &RevResValue) { m_RevResValue = RevResValue; }
			USHORT _getNumRevRES() const { return m_RevResValue; }

			bool curveHistory() const { return m_curveHistory; }

			ref class BLMApiManagerHandlers {
			public:
				BLMApiManagerHandlers(unsigned short loglevel);

				Object^ getConnectionInfo(String^ a, int p);
				Object^ getDeviceInfo(Object^ cr);
				int getDeviceIdFromDeviceInfo(Object^ di);
				Object^ ConnectTo(Object^ ci);
				void Disconnect(Object^ di);
				bool isConnected(Object^ cr);
				Object^ getActiveProgramMessageTrapPrototype(bool enabled);
				void sendMessageToDevice(Object^ di, Object^ m);
				Object^ findDeviceById(int id);

				void DeviceDisconnected(System::Object^ sender, EventArgs^ e);
				void ActiveProgramCallback(int sourceDeviceId, Object^ activeProgramMessage, Object^ asyncStatus);
				//void LogMessageTrapped(System::Object^ o, EventArgs^ e);
				void LogMessageTrapped(System::Object^ o, EventArgs^ e);

				void logVersion();

			private:
				Assembly^ blmAssembly;
				Type^ blmApiManagerType;
				Type^ ConnectionInfoType;
				Type^ ConnectionResultType;
				Type^ DeviceInfoType;
				Type^ GetActiveProgramMessageType;
				Type^ GetActiveProgramMessageTrapPrototypeType;
				Type^ SetTrapSubscriptionMessageType;
				Type^ SetTrapSubscriptionMessage_GetActiveProgramMessageType;
				Type^ TrapMessageCallbackType;
				Type^ TrapMessageCallback_GetActiveProgramMessageType;
				Object^ blmApiManager;
				MethodInfo^ getTorqueMI;
				MethodInfo^ getTorqueValueMI;
				MethodInfo^ getAngleMI;
				MethodInfo^ getAngleValueMI;
				MethodInfo^ getTimeMI;
				MethodInfo^ getTimeValueMI;
				MethodInfo^ getLogMessageMI;
			};
			bool useBlmStreaming() const { return m_BLMApiManagerHandlers.operator->() != nullptr; }
			BLMApiManagerHandlers^ BLMApiMgr() const { return m_BLMApiManagerHandlers; }
			bool getBLMDevice(int d, EquipmentId& id) const { auto ii = m_BLMDeviceMap.find(d); return ii == m_BLMDeviceMap.end() ? false : (id = ii->second, true); }
			void setBLMDevice(int d, EquipmentId const& id) { m_BLMDeviceMap[d] = id; }
			void resetBLMDevice(int d) { m_BLMDeviceMap.erase(d); }
			
			enum Parameters
			{
				ParamIeServer,				///< Nom du serveur Devio
				ParamIeName,				///< Nom de l'IE
				ParamIeLog,					///< Indicateur de journalisation
				ParamIeIhdc,
				ParamIeVerbose,
				ParamIeEqInactivityTimeout, ///
				ParamIePathToPsetFiles,
				ParamIeModeSafe,			///< ACK des MIDS
				ParamEqModeNotSafe,			///< NOACK des MIDS
				ParamEqSubscriptions,		///< Abonnements à la connexion
				ParamIeRevNumber,			///< Numero de revision 3 par defaut
				ParamIeRevResVal,			///< Numéro de révision des results  3 par defaut
				ParamDataRevision,
				ParamDataProgramId,
				ParamIeCurveHistory,
				ParamIeEqUseBlmStreaming,
				ParamIeBlmStreamingLogLevel,
				ParamBlocSubscribe,
				ParamIeMidFunction,
				ParamEqMessageAck,
				ParamLast
			};

			DevIOParameters parameters;		///< Liste des paramètres formels

			volatile EventManager eventManager;
		
			Equipments equipments;
			static PCSTR m_szVersion;		///< Version de l'IE

			typedef DevIOScopedLockPtr<Interface> Locked;
			volatile DevIOMutex & mutex() volatile;
			
			typedef std::map<USHORT, std::string> MidFunctionMap;
			MidFunctionMap & midFunctionMap() { return m_midFunctionMap; }

		private:
			VOID setup( DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest );
			void connectOrDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
			void midFunction();

			std::string m_szServerName;
			std::string m_szInternalName;
			std::string m_dataBasePath;
			ULONG m_defaultTimeout;
			USHORT m_defaultMaxRetry;
			bool m_bLog;
			bool m_Ihdc;
			bool m_verbose;
			bool m_ignoreCallAddress;
			unsigned long m_inactivityTimeout;
			std::string m_pathXML;
			bool m_ModeSafe;
			bool m_MsgSyst;
			USHORT m_RevNumParam;
			USHORT m_RevResValue;
			USHORT m_SeqNumber;
			bool m_FlgKA;
			bool m_curveHistory;
		
			USHORT m_DataRev;
			USHORT m_SendAlt;
			int m_DataFirstIdx;
			int m_DataLastIdx;
			int m_TraceTyp;	
			
			std::string m_midFunction;
			MidFunctionMap m_midFunctionMap;

			volatile DevIO::kit::Thread m_channelProcessingThread;
			volatile bool m_stopChannelProcessing;

			static Interface * pInterface;		///< Objet statique principal
			
			static DevIOParameterDescription m_parametersDescription[];

			volatile DevIO::kit::Thread m_pollingDirThread;
			volatile bool m_stopPollingDir;
			DWORD fileProcessing( LPVOID lpParameter ) volatile ; 
			VOID startFileProcessing() volatile;
			VOID stopFileProcessing() volatile;
			VOID startPollingDir(std::string &m_XmlPath);
			
			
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


			// Protocol BLM
			std::map<int, EquipmentId> m_BLMDeviceMap;

			gcroot<BLMApiManagerHandlers^> m_BLMApiManagerHandlers;
	};

} }

#endif
