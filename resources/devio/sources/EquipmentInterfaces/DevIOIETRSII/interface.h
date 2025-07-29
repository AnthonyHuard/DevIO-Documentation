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

#ifndef _trsiiie_interface_h_
#define _trsiiie_interface_h_

#include <windows.h>	      

#include "DevIO.h"
#include "DevIOKit.h"
#include "DevIOKitParameter.h"
#include "DevIOKitAutoRequest.h"

#include "Error.h"
#include "EventManager.h"
#include "Equipments.h"

#include <string>

namespace DevIO { namespace TrsIIIE {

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

			const std::string & dataBasePath() const
				{ return m_dataBasePath; }

			bool ihdc() const
				{ return m_Ihdc; }
			bool isAlarmHistoryBool() const
				{ return m_bAlarmHistoryBool; }
			bool useDesc() const
				{ return m_useDesc; }

			bool isWit() const
				{ return m_bWit;}

			ULONG defaultTimeout() const
				{ return m_defaultTimeout; }

			USHORT defaultMaxRetry() const
				{ return m_defaultMaxRetry; }

			USHORT defaultDirectionNumber() const
				{ return m_directionNumber; }

			std::string defaultAckJ() const
				{ return m_AckJ; }

			bool callback() const { return m_callback; }
			bool simulConnect() const { return m_simulConnect; }

			USHORT keepAlivePeriod() const { return m_keepAlivePeriod; }
			USHORT keepAliveMax() const { return m_keepAliveMax; }

			enum Parameters
			{
				ParamIeServer,				///< Nom du serveur Devio
				ParamIeName,				///< Nom de l'IE
				ParamIeLog,					///< Indicateur de journalisation
				ParamIeIhdc,
				ParamIeDiscoWithDesc,		// AD utilise la description
				ParamTypeEquip,				//type équipement
				ParamSepar,					//car de séparation
				ParamFinTrame,
				ParamCheckSum,
				ParamTime,
				ParamConnect,
				ParamWit,
				ParamDirection,
				ParamSkipCommutation,
				ParamAckJ,
				ParamMaxR,
				ParamMaxT,
				ParamAlarmHistoryBool,
				ParamIeCallback,
				ParamEqNbrTraces,
				ParamIeEqKeepAlivePeriod,
				ParamIeEqKeepAliveMax,
				ParamIeSimulConnect,
				ParamLast					//doit être le dernier
			};

			class InitError : public ErrorMessage<InitError> {
			public:
				InitError( const char *m ) : ErrorMessage<InitError>( m ) {}
			};
			
			static PCSTR m_szVersion;		///< Version de l'IE
			DevIOParameters parameters;		///< Liste des paramètres formels
			volatile EventManager eventManager;
			Equipments equipments;

		private:
			VOID setup( DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest );
			void connectOrDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
			DWORD channelProcessing(LPVOID unused);
			
			std::string m_szServerName;
			std::string m_szInternalName;
			std::string m_dataBasePath;
			ULONG m_defaultTimeout;
			USHORT m_defaultMaxRetry;
			ULONG m_connectTimeout;
			USHORT m_directionNumber;
			std::string m_AckJ;
			bool m_Ihdc;
			bool m_useDesc;
			bool m_bLog;
			bool m_bWit;
			bool m_bAlarmHistoryBool;
			bool m_callback;
			bool m_simulConnect;
			USHORT m_keepAlivePeriod;
			USHORT m_keepAliveMax;

			volatile DevIO::kit::Thread m_channelProcessingThread;
			volatile bool m_stopChannelProcessing;

			static Interface * pInterface;		///< Objet statique principal

			static DevIOParameterDescription m_parametersDescription[];
						
			class Initializer
			{
				public:
					Initializer(const std::string & szInternalName, const std::string & szServerName, bool bWit);
					~Initializer();			
			};
	};

} }

#endif
