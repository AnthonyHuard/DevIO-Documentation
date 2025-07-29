//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2024					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _hs_technik_interface_h_
#define _hs_technik_interface_h_

#include <windows.h>	

#include <DevIO.h>
#include <DevIOKit.h>
#include <DevIOKitParameter.h>
#include <DevIOKitAutoRequest.h>
#include <DevIOKitThreads.h>

#include "EventManager.h"
#include "Equipments.h"

namespace DevIO { namespace HSTechnikIE {

	/// @brief Représente l'interface SigFox
	class Interface
	{
		public:

			typedef std::map<std::string, std::map<long, std::string> > AddressMap;
			typedef std::map<std::string, std::string> WrenchMap;
			typedef std::set<EquipmentId> PendingConnect;

			Interface();

			/// @brief Fonction principale appelée par ::main
			VOID main(INT Argc, CHAR *Argv[]);

			static Interface & global()
				{ return *pInterface; }

			const std::string & serverName() const
				{ return m_szServerName; }

			const std::string & dataBasePath() const
				{ return m_dataBasePath; }

			bool ihdc() const
				{ return m_Ihdc; }

			bool traceAllData() const
				{ return m_traceAllData; }

			ULONG defaultTimeout() const
				{ return m_defaultTimeout; }

			USHORT defaultMaxRetry() const
				{ return m_defaultMaxRetry; }

			USHORT errorSize() const
				{ return m_errorSize; }

			unsigned long inactivityTimeout() const
				{ return m_inactivityTimeout; }

			const std::string & internalName() const
				{ return m_szInternalName; }

			bool noCRC() const
				{ return m_noCRC; }

			bool nocheckTelegramNumber() const
				{ return m_noCheckTelegramNumber; }

			std::string wrenchStartMessage(const std::string& ad);
			void setWrenchStartMessage(const std::string& ad, const std::string& sm){ m_wrenchMap[ad] = sm; }

			std::string eqFromAddress(const std::string& ad, long h) { return m_addressMap[ad][h]; }
			void setEqFromAddress(const std::string& ad, long h, const std::string& eq) { m_addressMap[ad][h] = eq; }
			void resetEqFromAddress(const std::string& ad, long h);

			enum Parameters
			{
				ParamIeServer,				///< Nom du serveur Devio
				ParamIeName,				///< Nom de l'IE
				ParamIeLog,					///< Indicateur de journalisation
				ParamIeIhdc,
				ParamIeTraceAllData,
				ParamIeEqInactivityTimeout,
				ParamIeNoCRC,
				ParamIeNocheckTelegramNumber,
				ParamIeErrorSize,
				ParamEqProtocolVersion,
				ParamLast
			};

			DevIOParameters parameters;		///< Liste des paramètres formels

			volatile EventManager eventManager;
			Equipments equipments;
			static PCSTR m_szVersion;		///< Version de l'IE

			PendingConnect pendingConnect;

			typedef DevIOScopedLockPtr<Interface> Locked;
			volatile DevIOMutex & mutex() volatile;

		private:
			VOID setup( DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest );
			void connectOrDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);

			std::string m_szServerName;
			std::string m_szInternalName;
			std::string m_dataBasePath;
			ULONG m_defaultTimeout;
			USHORT m_defaultMaxRetry;
			USHORT m_errorSize;
			bool m_bLog;
			bool m_Ihdc;
			bool m_traceAllData;
			bool m_noCRC;
			bool m_noCheckTelegramNumber;
			unsigned long m_inactivityTimeout;

			AddressMap m_addressMap;
			WrenchMap m_wrenchMap;
			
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
