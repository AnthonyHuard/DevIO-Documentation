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

#ifndef _IEWdav_interface_h_
#define _IEWdav_interface_h_

#include <windows.h>	      

#include <DevIO.h>
#include <DevIOKit.h>
#include <DevIOKitParameter.h>
#include <DevIOKitAutoRequest.h>
#include <DevIOKitThreads.h>
#include "EventManager.h"
#include "Equipments.h"

namespace DevIO { namespace IEWdav {

	/// @brief Représente l'interface SigFox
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

			ULONG defaultTimeout() const
				{ return m_defaultTimeout; }

			USHORT defaultMaxRetry() const
			{ return m_defaultMaxRetry; }

			const std::string & internalName() const
				{ return m_szInternalName; }

			const std::string pathToPsetFiles() const
				{return m_pathXML;}
			
			unsigned long inactivityTimeout() const
				{ return m_inactivityTimeout; }


			enum Parameters
			{
				ParamIeServer,				///< Nom du serveur Devio
				ParamIeName,				///< Nom de l'IE
				ParamIeLog,					///< Indicateur de journalisation
				ParamIeDataMode,			//bool mode data read
				paramIeFileSend,			//bool transfert files
				ParamIePathToFiles,			//path to files
				ParamIeEqInactivityTimeout,	//interval clean du spool
				ParamLast
			};

			DevIOParameters parameters;		///< Liste des paramètres formels

			volatile EventManager eventManager;
		
			Equipments equipments;
			static PCSTR m_szVersion;		///< Version de l'IE

			typedef DevIOScopedLockPtr<Interface> Locked;
			volatile DevIOMutex & mutex() volatile;
			void SpoolerInit();
		
			typedef USHORT (__cdecl *ARCHDLLTRIGG)(PSZ,PSZ);//pointeur sur fonction trigger dll archives 
			
			ARCHDLLTRIGG archdlltrigg; 
					
			typedef USHORT (__cdecl *ARCHDLLINIT)(PSZ,PSZ,PSZ);//pointeur sur fonction init dll archives
			
			ARCHDLLINIT archdllinit;

			USHORT ARCHdllattach(bool &m_lock);//attache dll archives
			HINSTANCE DLLhdl; 
			USHORT SetDllTrigger(std::string ftsend,std::string equipName);
			
			void SendFile(std::string ftsend,std::string equipName);
		private:
			VOID setup( DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest );
			void connectOrDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
			bool m_lock;
			std::string m_szServerName;
			std::string m_szInternalName;
			std::string m_dataBasePath;
			std::string m_prgPath;
			unsigned long m_inactivityTimeout;
			ULONG m_defaultTimeout;
			USHORT m_defaultMaxRetry;
			bool m_bLog;
			std::string m_pathXML;
			bool m_FileSend;
			bool m_DataMode;//true Data false noData (lectures fichiers)
			volatile DevIO::kit::Thread m_channelProcessingThread;
			volatile bool m_stopChannelProcessing;

			static Interface * pInterface;		///< Objet statique principal
			
			static DevIOParameterDescription m_parametersDescription[];

			volatile DevIO::kit::Thread m_pollingDirThread;
			volatile DevIO::kit::Thread m_SendTWFile;
			std::string m_ftsend;
			std::string m_equipName;
			DWORD SetDllTrigger(LPVOID lpParameter ) volatile;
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
	};

} }

#endif
