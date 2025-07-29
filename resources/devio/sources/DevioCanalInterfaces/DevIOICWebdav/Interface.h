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

#ifndef _ICWebd_interface_h_
#define _ICWebd_interface_h_

#include <windows.h>	      

#include "DevIO.h"
#include "DevIOKit.h"
#include "DevIOKitParameter.h"
#include "DevIOKitAutoRequest.h"
#include "EventManager.h"
#include "EventConnect.h"
#include "Error.h"
#include "WebDrvs.h"
#include <string>
#include <vector>
#define PRAM_TIME "-TIME"
namespace DevIO { namespace ICWebd{


	class Interface
	{
		public:
			Interface();

			
			VOID main(INT Argc, CHAR *Argv[]);

			static Interface & global()
				{ return *pInterface; }

			const std::string & serverName() const
				{ return m_szServerName; }

			_DEVIO_OBJECT_HANDLE handle() const
				{ return m_hHandle; }

			std::string dataBasePath() const
			{return m_logPath;}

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

			DevIOAutoRequest<DEVIO_SRV_HEADER> getRequest() const { return m_request;}
			void setRequest(DevIOAutoRequest<DEVIO_SRV_HEADER> request) { m_request=request;}


			enum Parameters
			{
				ParamIeServer,					///< Nom du serveur Devio
				ParamIeName,					///< Nom de l'IE
				ParamIeHandle,					///< Handle de l'interface
				ParamIeLog,						///< Indicateur de journalisation
				ParamIeSPdir,					///< chemin spool directory
				ParamIeDel,						///< Efface les fichiers du webdrive
				ParamIeArch,					///< Nom du dossier pour archives
				ParamLast
			};
			
			std::auto_ptr<DevIOTimer> m_timer;
			void timerTimeout(const DevIOTimerEvent & event);
			void startTimer(unsigned long delay);
			void stopTimer();

			DevIOParameters parameters;					///< Liste des paramètres formels
			DevIOAutoRequest<DEVIO_SRV_HEADER> m_request;

			volatile EventManager eventManager;
			WebDrvs webdrvs;

			static PCSTR m_szVersion;							///< Version de l'IE

			class InitError : public ErrorMessage<InitError> {
			public:
				InitError( const char *m ) : ErrorMessage<InitError>( m ) {}
			};

			
			
			void StartPollWdrv(std::vector<std::string>&strparams);
			void StopPollWdrv(void);
			DWORD checkfiles( LPVOID lpParameter ) volatile;
			USHORT processWdFiles(std::vector<std::string> wdfiles,int nbFiles,int IdxStack);
			int connectDrv(int &DrvIdx);
			bool createBackupDir(std::string strFullPath, int &drvindex);
			int SwitchDrive(int &SwIdx) volatile;
			std::string findFreedrive();	
			struct SpollStack{
					std::vector<std::string> m_stvStackDrv;
					std::vector<std::string> m_stvStackUsr;
					std::vector<std::string> m_stvStackPwd;
					std::vector<std::string> m_stvStackCid;
					void AddWebDrvStack(std::vector<std::string>drvParams);
					void RemWebDrvStack(const int &indx);
					void ClearStack();
					int m_Stacksize;
					bool m_StopPolling;
					bool m_skip;
					bool m_already;
					
			};SpollStack spollStack;
			USHORT m_FirstFreeIndex;
			std::string m_shortArchdir;
		private:
			void initInterface(DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_CHANNEL> initInterfaceRequest);
			DevIO::kit::Thread	m_fileProcessingThread;
			std::vector<std::string> m_stvFileStack;
			std::string m_szServerName;
			std::string m_szInternalName;
			std::string m_logPath;
			BOOL m_bLog;
			std::string m_spooldir;
			std::string m_locdrv;
			std::string m_backdrv;
			bool m_DelFiles;
			std::string m_Archdir;
			
			DevIOAutoRequest<DEVIO_SRV_CNX> m_disconnectionRequest;
			
			USHORT m_timeToReceiveCaract;
			_DEVIO_CHANNEL_INTERFACE m_channelInterface;
			_DEVIO_CHANNEL_PARAMETERS m_defaultChannelParameters;
			_DEVIO_CHANNEL m_channel;
			_DEVIO_OBJECT_HANDLE m_hHandle;				// handle du canal dans la base.

			std::vector<std::string> m_trameToReceiveSms;
			std::string m_trameSent;

			static DevIOParameterDescription m_parametersDescription[];

			static Interface * pInterface;				///< Objet statique principal

			class Initializer
			{
				public:
					Initializer(const std::string & szInternalName, const std::string & szServerName);
					~Initializer();
			};
	};

} }

#endif _ICWebd_interface_h_
