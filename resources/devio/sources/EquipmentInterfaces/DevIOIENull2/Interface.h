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

#ifndef _null_interface_h_
#define _null_interface_h_


#include <windows.h>	      
#include "EventTimerInterface.h"
#include "DevIO.h"
#include "DevIOKit.h"
#include "DevIOKitParameter.h"
#include "DevIOKitAutoRequest.h"
#include "Error.h"
#include "EventManager.h"
#include "Equipments.h"
#include "EventChannel.h"
#include "Action.h"

#include <string>
#include <queue>
#include <memory>

#define CALL_ADR_INCOMING_CALL	"<INCOMINGCALL>"
#define EQU_ADR_INCOMING_CALL	"<EQU_ADR_INCOMINGCALL>"

namespace DevIO { namespace IENull {


	/// @brief Représente l'interface BACnet
	class Interface
	{
		public:
			
			Interface();

			typedef DevIOSharedPtr<Interface> Ptr;
			typedef queue<Action::Ptr> ActionQueue;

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

			bool iCall() const
				{ return m_iCall; }

			time_t getTimeStrart() const
			{ return m_timeStart;}
			

			ULONG defaultTimeout() const
				{ return m_defaultTimeout; }

			USHORT defaultMaxRetry() const
			{ return m_defaultMaxRetry; }

			ULONG getSpeedFactor1() const
			{ return m_speedFactor1; }

			ULONG getSpeedFactor2() const
			{ return m_speedFactor2; }

			ULONG getSamplingPeriod() const
			{ return m_samplingPeriod; }

			ULONG getSpeedConnection() const
			{ return m_speedConnection; }

			ULONG getMaxSamples() const
			{ return m_maxSamples; }

			long changeProbability() const {
				return m_changeProbability;
			}
			bool sendBlocs() const { return m_sendBlocs; }

			time_t getStartRecordTime() const
			{ return m_startRecordTime; }

			time_t getTimeToWait() const  // Pour les appels entrants
			{ return m_timeToWait; }

			void setTimeToWait(time_t time) // Pour les appels entrants
			{ m_timeToWait = time;} 

			std::multimap<time_t, class InfoIncomingCall> getInfosICall() const // Pour les appels entrants
			{ return m_mapIncomingcall;}

			void setInfosICall(std::multimap<time_t, class InfoIncomingCall> mapIncomingcall) 
			{
				m_mapIncomingcall.clear();
				m_mapIncomingcall = mapIncomingcall;
			}
			void timerTimeout(const DevIOTimerEvent & event);
			void startTimer(unsigned long delay);
			void stopTimer();

			DevIOAutoRequest<DEVIO_SRV_HEADER> getRequest() const { return m_request;}
			void setRequest(DevIOAutoRequest<DEVIO_SRV_HEADER> request) { m_request=request;}

			enum Parameters
			{
				ParamIeServer,				///< Nom du serveur Devio
				ParamIeName,				///< Nom de l'IE
				ParamIeLog,					///< Indicateur de journalisation
				ParamIeIhdc,
				ParamIeSamplingPeriod,
				ParamIeSpeedFactor1,
				ParamIeSpeedFactor2,
				ParamIeSpeedConnection,
				ParamIeMaxSamples,
				ParamIeIncomingCall,
				ParamBlocUpdateRate,
				ParamIeOpcChangeProb,
				ParamIeSendBlocs,
				ParamDtMinimum,
				ParamDtMaximum,
				ParamLast
			};

			class InitError : public ErrorMessage<InitError> {
			public:
				InitError( const char *m ) : ErrorMessage<InitError>( m ) {}
			};
			
			std::auto_ptr<DevIOTimer> m_timer;
			DevIOAutoRequest<DEVIO_SRV_HEADER> m_request;
			static PCSTR m_szVersion;		///< Version de l'IE
			DevIOParameters parameters;		///< Liste des paramètres formels
			volatile EventManager eventManager;
			Equipments equipments;
			void startNextAction();
			void readFileIncomingCall(); // Lire fichier des appels entrants

		private:
			VOID setup( DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest );
			void connectOrDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
			DWORD channelProcessing(LPVOID unused);
			
			std::string m_szServerName;
			std::string m_szInternalName;
			std::string m_dataBasePath;
			ULONG m_samplingPeriod;
			ULONG m_speedConnection;
			ULONG m_speedFactor1;
			ULONG m_speedFactor2;
			ULONG m_maxSamples;
			time_t m_startRecordTime;
			ULONG m_defaultTimeout;
			USHORT m_defaultMaxRetry;
			ULONG m_connectTimeout;
			long m_changeProbability;
			bool m_Ihdc;
			bool m_bLog;
			bool m_iCall;
			time_t m_timeStart;
			time_t m_timeToWait;
			bool m_sendBlocs;
			ActionQueue m_actions;
		
			std::multimap<time_t, class InfoIncomingCall> m_mapIncomingcall;

			volatile DevIO::kit::Thread m_channelProcessingThread;
			volatile bool m_stopChannelProcessing;

			static Interface * pInterface;		///< Objet statique principal

			static DevIOParameterDescription m_parametersDescription[];
						
			class Initializer
			{
				public:
					Initializer(const std::string & szInternalName, const std::string & szServerName);
					~Initializer();			
			};
	};

} }

#endif
