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

#ifndef _lacbusie_interface_h_
#define _lacbusie_interface_h_

#include <windows.h>	      

#include "DevIO.h"
#include "DevIOKit.h"
#include "DevIOKitParameter.h"
#include "DevIOKitAutoRequest.h"

extern "C"
{
#include "DevioIEDLLModbus.h"
}

#include "EventManager.h"
#include "Equipments.h"
#include "Error.h"

#include <string>

namespace DevIO { namespace LacbusIE {

	/// @brief Représente l'interface BACnet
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

			const std::string & binPath() const
				{ return m_binPath; }

			const std::string & dataBasePath() const
				{ return m_dataBasePath; }

			short centralStation() const
				{ return m_centralStation; }

			bool ihdc() const
				{ return m_Ihdc; }

			bool sofbusPL() const
				{ return m_sofbusPL; }

			bool sofbusPLForced() const
				{ return m_sofbusPLForced; }

			ULONG defaultTimeout() const
				{ return m_defaultTimeout; }

			USHORT defaultMaxRetry() const
				{ return m_defaultMaxRetry; }

			ULONG connectTimeout() const
				{ return m_connectTimeout; }

			bool nolock() const
				{ return m_noLock; }

			BYTE slaveAddress() const
				{ return m_slaveAddress; }

			USHORT keepAlivePeriod() const { return m_keepAlivePeriod; }
			USHORT keepAliveMax() const { return m_keepAliveMax; }

			bool useSerialNumber() const
				{ return m_useSerialNumber; }
			
			USHORT defaultMaxDay() const
				{ return m_defaultMaxDay; }


			enum Parameters
			{
				ParamIeServer,					///< Nom du serveur Devio
				ParamIeName,					///< Nom de l'IE
				ParamIeLog,						///< Indicateur de journalisation
				ParamIeDLL,
				ParamIeConnectTO,
				ParamIeAddressIsSN,
				ParamIeEqPCNumber,
				ParamIeEqSofbusPL,
				ParamIeIhdc,
				ParamIeNoLock,
				ParamMaxDay,
				ParamIeSlaveAddress,
				ParamEqUpdateTime,
				ParamEqFullHisto,
				ParamEqAcqAlarms,
				ParamEqDiscoverTC,
				ParamEqEquipmentType,
				ParamEqLacbusRTU,
				ParamAdrMod,
				ParamAdrId1,
				ParamAdrId2,
				ParamIeEqKeepAlivePeriod,
				ParamIeEqKeepAliveMax,
				ParamLast
			};

			struct DllEntry {
				std::string dll;

				HMODULE modbusDllHandle;
				CALLBACKDEVIOIEDLLINIT modbusDllFctInit;
				CALLBACKDEVIOIEDLLCNX modbusDllFctCnxDcnx;
				CALLBACKDEVIOIEDLLSEND modbusDllFctSend;
				CALLBACKDEVIOIEDLLRECEIVE modbusDllFctReceive;

				CALLBACKDEVIOIEDLLIOCTRL modbusDllFctIoCtrl;
			};

			DevIOParameters parameters;					///< Liste des paramètres formels

			volatile EventManager eventManager;
			Equipments equipments;

			const DllEntry& getModbusDll( std::string channel ) const;

			static PCSTR m_szVersion;							///< Version de l'IE

			class InitError : public ErrorMessage<InitError> {
			public:
				InitError( const char *m ) : ErrorMessage<InitError>( m ) {}
			};
			class DllNotFound : public ErrorMessage<DllNotFound> {
			public:
				DllNotFound( const char *m ) : ErrorMessage<DllNotFound>( m ) {}
			};

		private:
			VOID setupBinPath();
			VOID setup( DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest );
			void connectOrDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
			DWORD channelProcessing(LPVOID unused);
			bool loadEntry( DllEntry &e, DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest, bool init );
			static USHORT modbusDllCallBackReceive(PDEVIOIEDLLSENDRECEIVE psReceive);

			std::string m_szServerName;
			std::string m_szInternalName;
			BOOL m_bLog;
			std::string m_binPath;
			std::string m_dataBasePath;
			short m_centralStation;
			bool m_Ihdc;
			bool m_sofbusPL;
			bool m_sofbusPLForced;
			ULONG m_defaultTimeout;
			USHORT m_defaultMaxRetry;
			ULONG m_connectTimeout;
			bool m_noLock;
			BYTE m_slaveAddress;
			USHORT m_keepAlivePeriod;
			USHORT m_keepAliveMax;
			bool m_useSerialNumber;
			USHORT m_defaultMaxDay;

			volatile DevIO::kit::Thread m_channelProcessingThread;
			volatile bool m_stopChannelProcessing;

			static DevIOParameterDescription m_parametersDescription[];
			typedef std::map<std::string,DllEntry> DllMap;

			DllMap m_dllMap;

			static Interface * pInterface;		///< Objet statique principal

			class Initializer
			{
				public:
					Initializer(const std::string & szInternalName, const std::string & szServerName, bool sofbus);
					~Initializer();
			};
	};

} }

#endif
