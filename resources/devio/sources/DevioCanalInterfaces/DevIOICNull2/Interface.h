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
#include "EventManager.h"
#include "EventConnect.h"
#include "Error.h"
#include "SocketNulls.h"
#include "EventSend.h"
#include "KeyboardManager.h"

#include <string>

#define PRAM_TIME "-TIME"
namespace DevIO { namespace ICNull2{

	/// @brief Représente l'interface Socket (UDP et TCP)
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

			_DEVIO_OBJECT_HANDLE handle() const
				{ return m_hHandle; }

			std::string dataBasePath() const
			{return m_logPath;}

			bool analyserInAscii() const
				{ return m_analyserInAscii; }

			bool smsSmulation() const
				{ return m_smsSimulation; }

			USHORT getTimeToReceive() const
			{ return m_timeToReceiveCaract; }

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

			unsigned short fixedDelay() const { return m_fixedDelay; }
			unsigned short variableDelay() const { return m_variableDelay; }

			DevIOAutoRequest<DEVIO_SRV_HEADER> getRequest() const { return m_request;}
			void setRequest(DevIOAutoRequest<DEVIO_SRV_HEADER> request) { m_request=request;}


			enum Parameters
			{
				ParamIeServer,					///< Nom du serveur Devio
				ParamIeName,					///< Nom de l'IE
				ParamIeHandle,					///< Handle de l'interface
				ParamIeLog,						///< Indicateur de journalisation
				ParamIeAnalyserInAscii,			///< Indicateur de traces en ascii
				ParamIeSMS,						///< Paramètre pour la simulation de la réception des SMS
				ParamIeConnectDelayConstant,	///< Paramètre pour le délai de connexion fixe
				ParamIeConnectDelayRandom,		///< Paramètre pour le délai de connexion variable
				ParamLast
			};
			
			std::auto_ptr<DevIOTimer> m_timer;
			void timerTimeout(const DevIOTimerEvent & event);
			void startTimer(unsigned long delay);
			void stopTimer();

			DevIOParameters parameters;					///< Liste des paramètres formels
			DevIOAutoRequest<DEVIO_SRV_HEADER> m_request;

			volatile EventManager eventManager;
			volatile KeyboardManager keyboardManager;
			SocketNulls sockets;

			static PCSTR m_szVersion;							///< Version de l'IE

			class InitError : public ErrorMessage<InitError> {
			public:
				InitError( const char *m ) : ErrorMessage<InitError>( m ) {}
			};

			std::vector<std::string> getTrameToReceiveSms() const
			{ return m_trameToReceiveSms; }
			void setTrameToReceiveSms( std::vector<std::string> trames )
			{	m_trameToReceiveSms = trames; }

			std::string getTrameToReceive(std::string &trameSent);

		private:
			void initInterface(DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_CHANNEL> initInterfaceRequest);

			std::string m_szServerName;
			std::string m_szInternalName;
			std::string m_logPath;
			BOOL m_bLog;
			bool m_analyserInAscii;
			bool m_smsSimulation;
			USHORT m_timeToReceiveCaract;
			_DEVIO_CHANNEL_INTERFACE m_channelInterface;
			_DEVIO_CHANNEL_PARAMETERS m_defaultChannelParameters;
			_DEVIO_CHANNEL m_channel;
			_DEVIO_OBJECT_HANDLE m_hHandle;				// handle du canal dans la base.
			unsigned short m_fixedDelay;
			unsigned short m_variableDelay;

			std::vector<std::string> m_trameToReceiveSms;
			std::string m_trameSent;

			static DevIOParameterDescription m_parametersDescription[];

			static Interface * pInterface;		///< Objet statique principal

			class Initializer
			{
				public:
					Initializer(const std::string & szInternalName, const std::string & szServerName);
					~Initializer();
			};
	};

} }

#endif
