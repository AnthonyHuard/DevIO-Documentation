//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef interface_h
#define interface_h

#include "DevIOKitParameter.h"
#include "DevIOKitAutoRequest.h"
#include "EventManager.h"
#include "OverlappedManager.h"
#include "Channel.h"

#include <string>

namespace DevIO { namespace ICModem {

	/// @brief Singleton principal de l'application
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
			void main(int argc, char *argv[]);

			void setAnalyserInCommandMode();
			void setAnalyserInDataMode();

			const std::string & serverName() const
				{ return m_serverName; }

			const _DEVIO_OBJECT_HANDLE & handle() const
				{ return m_handle; }

			unsigned long refreshUserInterfaceTimeout() const
				{ return m_refreshUserInterfaceTimeout; }

			IncomingMode incomingMode() const
				{ return m_incomingMode; }

			const std::string & binPath() const
				{ return m_binPath; }

			const std::string & dataBasePath() const
				{ return m_dataBasePath; }

			Channel & channel()
				{ return *m_channel; }

			static Interface & global()
				{ return *pInterface; }

			enum Parameters
			{
				ParamIeServer,					///< Nom du serveur Devio
				ParamIeName,					///< Nom de l'IE
				ParamIeHandle,					///< Handle de l'IE
				ParamIeLog,						///< Indicateur de journalisation
				ParamIeAnalyserInAscii,			///< Indicateur de traces en ascii
				ParamIeAnalyserMode,			///< Mode d'affichage de l'analyseur de ligne
				ParamIeRefreshUserInterface,	///< Temps entre deux rafraichissements de l'écran
				ParamIeIncomingMode,			///< Mode de notification des appels entrants
				ParamChCallAddressPrefix,		///< Préfixe de la call address
				ParamChNoModemDetection,		///< Indique que le front descendant du signal DSR ne doit pas être utilisé pour détecter une absence du modem
				ParamChDontUseDtrToHangUp,		///< Indique que le signal DTR ne doit pas être utilisé pour raccrocher
				ParamChHangUpTryNumber,			///< Indique le nombre de tentatives pour raccrocher
				ParamChComErrorTimeout,			///< Temps avant tentative de réouverture du port série
				ParamChModemResponseTimeout,	///< Temps max inter-caractère lors de la réception d'une réponse du modem
				ParamChFirstCheckSmsTimeout,	///< Temps avant la 1ere tentative de lecture des SMS (pour attendre que les IE soient prêtes)
				ParamChCheckModemTimeout,		///< Temps entre deux vérifications du modem
				ParamChModemEscapeCommand,		///< Commande d'échappement du modem
				ParamChModemEscapeGuardTimeout,	///< Temps avant et après l'envoi de la commande d'échappement du modem
				ParamChModemInterRingTimeout,	///< Temps max entre deux "Ring"
				ParamEqCallAddress,				///< Call address de l'équipement
				ParamLast
			};

			DevIOParameters parameters;						///< Liste des paramètres formels

			volatile EventManager eventManager;				///< Gestionnaire des évènements
			volatile OverlappedManager overlappedManager;	///< Gestionnaire des fonctions Windows overlapped

			static PCSTR m_szVersion;						///< Version de l'IE

		private:
			void setupBinPath();
			void initInterface(DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_CHANNEL> initInterfaceRequest);

			std::string m_serverName;
			std::string m_internalName;
			_DEVIO_OBJECT_HANDLE m_handle;
			bool m_bLog;
			bool m_analyserInAscii;
			std::string m_analyserMode;
			unsigned long m_refreshUserInterfaceTimeout;
			IncomingMode m_incomingMode;
			std::string m_binPath;
			std::string m_dataBasePath;

			Channel * m_channel;				///< Canal géré par l'interface

			static DevIOParameterDescription m_parametersDescription[];

			static Interface * pInterface;		///< Objet statique principal

			class DevIOInitializer
			{
				public:
					DevIOInitializer(const std::string & szInternalName, const std::string & szServerName);
					~DevIOInitializer();
			};

			class ChannelInitializer
			{
				public:
					ChannelInitializer(Channel * & channel);
					~ChannelInitializer();

				private:
					Channel * & m_channel;
			};
	};

} }

#endif // interface_h
