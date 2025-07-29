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

#ifndef _icsocket_interface_h_
#define _icsocket_interface_h_

#include <windows.h>	      

#include "DevIO.h"
#include "DevIOKit.h"
#include "DevIOKitParameter.h"
#include "DevIOKitAutoRequest.h"

#include "SocketManager.h"
#include "EventManager.h"
#include "DNSManager.h"
#include "EventConnection.h"
#include "EventExtendSession.h"
#include "EventDisconnection.h"
#include "EventSend.h"
#include "Sockets.h"
#include "Error.h"

#include <string>

namespace DevIO { namespace ICSocket {

	/// @brief Représente l'interface Socket (UDP et TCP)
	class Interface
	{
		public:
			enum IncomingMode
			{
				IncomingModeIE = 0,					///< Notifier uniquement l'IE
				IncomingModeDevioAndIE = 1,			///< Notifier le serveur DevIO et l'IE
				IncomingModeDevio = 2,				///< Notifier uniquement le serveur DevIO
				IncomingModeDevioIfCallIdOrIE = 3	///< Notifier le serveur DevIO si la callAddress est connue, sinon notifier l'IE
			};

			Interface();

			/// @brief Fonction principale appelée par ::main
			VOID main(INT Argc, CHAR *Argv[]);

			static Interface & global()
				{ return *pInterface; }

			const std::string & serverName() const
				{ return m_szServerName; }

			_DEVIO_OBJECT_HANDLE handle() const
				{ return m_hHandle; }

			bool analyserInAscii() const
				{ return m_analyserInAscii; }

			const _DEVIO_CHANNEL_INTERFACE &channelInterface() const
				{ return m_channelInterface; }

			const _DEVIO_CHANNEL &channel() const
				{ return m_channel; }

			std::string channelInterfaceName() const
				{ return (PSZ) m_channelInterface.sHeader.aucName; }

			std::string channelAddress() const
				{ return (PCSTR) m_channel.aucAddress; }

			const _DEVIO_CHANNEL_PARAMETERS &defaultChannelParameters() const
				{ return m_defaultChannelParameters; }

			IncomingMode incomingMode() const
				{ return m_incomingMode; }

			std::string certChaine() const
				{ return m_certChaine; }

			std::string mode() const
				{ return m_mode; }

			bool overlapped() const
				{ return !m_noOverlap; }

			bool iocpLog() const
				{ return !m_noIOCPLog; }

			short acceptNumber() const
				{ return m_acceptNumber; }

			short nbWorkerThreads() const
				{ return m_nbWorkerThreads; }

			short maxSockets() const
				{ return m_maxSockets; }

	
			ULONG keepaliveTime() const { return m_keepaliveTime; }
			ULONG keepaliveInterval() const { return m_keepaliveInterval; }
			ULONG quiet() const { return m_quiet; }
			ULONG reallyQuiet() const { return m_reallyQuiet; }
			bool resolve() const { return m_resolve; }
			bool resolveLong() const { return m_resolveLong; }
			bool noCRL() const	{ return m_noCRL; }
			bool localMachine() const	{ return m_localMachine; }
			bool dynamicCRL() const	{ return m_dynamicCRL; }
			bool manualCredValidation() const	{ return m_manualCV; }
			void ignoredCallers(UINT32& address, UINT32& mask) const { address = m_ignoredCallerAddress; mask = m_ignoredCallerMask; }
			void ignoredCallers(std::string const& opt);
			bool mirror() const { return m_mirror; }

			volatile SocketManager& socketManager()
			{ return *m_pSocketManager; }


			enum Parameters
			{
				ParamIcServer,					///< Nom du serveur Devio
				ParamIcName,					///< Nom de l'IE
				ParamIcHandle,					///< Handle de l'interface
				ParamIcLog,						///< Indicateur de journalisation
				ParamIcAnalyserInAscii,			///< Indicateur de traces en ascii
				ParamIcIncomingMode,			///< Mode de notification des appels entrants
				ParamIcMaxSockets,				///< Nombre maximum de sockets
				ParamIcKeepAliveTime,			///< Valeur de keepalive time
				ParamIcKeepAliveInterval,		///< Valeur de keepalive interval
				ParamIcQuiet,					///< affichage socket
				ParamIcReallyQuiet,				///< affichage mini
				ParamIcResolve,					///< resolution des adresses sans domaine
				ParamIcResolveLong,				///< resolution des adresses avec domaine
				ParamIcCert,					///< Nom de certificat de sécurité
				ParamIcMode,
				ParamIcNoCRL,					///< ne pas supporter la liste de révocations des certificats
				ParamIcLocalMachine,			///< CERT_SYSTEM_STORE_LOCAL_MACHINE
				ParamIcManualCredValidation,	///< Validation manuelle des informations d'identification
				ParamIcDynamicCRL,
				ParamIcdTcp,					///< Destination d'appel entrant TCP
				ParamIcdUdp,					///< Destination d'appel entrant UDP
				ParamIcdTls,					///< Destination d'appel entrant TLS
				ParamIcNoOverlap,				///< Pas d'overlap, limité à 63 connexions
				ParamIcNoIOCPLog,				///< Pas de log des appels iocp
				ParamIcAcceptNum,				///< Nombre de requêtes accept concurrentes
				ParamIcWorkerThreads,			///< Nombre de worker threds
				ParamIcIgnoredCallers,			///< Masque d'adresses entrantes à ignorer
				ParamIcMirrorIgnoredCallers,	///< Renvoyer les données reçues aux clients ignorés
				ParamLast
			};

			DevIOParameters parameters;					///< Liste des paramètres formels

			volatile EventManager eventManager;
			volatile DNSManager dnsManager;
			Sockets sockets;

			static PCSTR m_szVersion;							///< Version de l'IE

			class InitError : public ErrorMessage<InitError> {
			public:
				InitError( const char *m ) : ErrorMessage<InitError>( m ) {}
			};

		private:
			void initInterface(DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_CHANNEL> initInterfaceRequest, std::auto_ptr<SocketManager> &pSocketManager);

			std::string m_szServerName;
			std::string m_szInternalName;
			BOOL m_bLog;
			bool m_analyserInAscii;
			IncomingMode m_incomingMode;
			std::string m_certChaine;
			std::string m_mode;
			_DEVIO_CHANNEL_INTERFACE m_channelInterface;
			_DEVIO_CHANNEL_PARAMETERS m_defaultChannelParameters;
			_DEVIO_CHANNEL m_channel;
			_DEVIO_OBJECT_HANDLE m_hHandle;				// handle du canal dans la base.
			ULONG m_keepaliveTime;
			ULONG m_keepaliveInterval;
			bool m_quiet;
			bool m_reallyQuiet;
			bool m_resolve;
			bool m_resolveLong;
			bool m_noCRL;
			bool m_localMachine;
			bool m_dynamicCRL;
			bool m_manualCV;
			bool m_noOverlap;
			bool m_noIOCPLog;
			short m_acceptNumber;
			short m_nbWorkerThreads;
			short m_maxSockets;
			UINT32 m_ignoredCallerAddress;
			UINT32 m_ignoredCallerMask;
			bool m_mirror;
			

			static DevIOParameterDescription m_parametersDescription[];

			static Interface * pInterface;		///< Objet statique principal
			SocketManager* m_pSocketManager;

			class Initializer
			{
				public:
					Initializer(const std::string & szInternalName, const std::string & szServerName);
					~Initializer();
			};
	};

} }

#endif
