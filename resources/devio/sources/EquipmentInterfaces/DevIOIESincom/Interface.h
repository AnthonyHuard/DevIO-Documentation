//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _sincom_interface_h_
#define _sincom_interface_h_

#include <windows.h>	      

#include "DevIO.h"
#include "DevIOKit.h"
#include "DevIOKitParameter.h"
#include "DevIOKitAutoRequest.h"
#include "DevIoKitError.h"
#include "ActionFtpProcess.h"
#include "EventManager.h"
#include "Equipments.h"

#include <string>

namespace DevIO { namespace Sincom {

	/// @brief Représente l'interface Sincom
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

			ULONG defaultTimeout() const
				{ return m_defaultTimeout; }

			USHORT defaultMaxRetry() const
				{ return m_defaultMaxRetry; }

			ULONG connectTimeout() const
				{ return m_connectTimeout; }

			const std::string& hostName() const
				{ return m_hostName; }

			const std::string& hostPort() const
				{ return m_hostPort; }

			bool mainServer() const
				{ return m_mainServer; }

			const std::string& putDirectory() const { return m_putDirectory; }
			const std::string& getDirectory() const { return m_getDirectory; }

			bool ftpOk() const { return m_ftpOk; }
		

			SHORT ftpMaxConnects() const { return m_ftpMaxConnects; }
			USHORT initFtp();

			const std::string& PRVKfile() const { return m_PrvKey; }
			const std::string& PUBKfile() const { return m_PubKey; }

		


			enum Parameters
			{
				ParamIeServer,					///< Nom du serveur Devio
				ParamIeName,					///< Nom de l'IE
				ParamIeLog,						///< Indicateur de journalisation
				ParamIeConnectTO,
				ParamIeEqHostName,
				ParamIePort,
				ParamIeFtpMaxConnects,
				ParamIeSSKPubKey,
				ParamIeSSKPrvKey,
				ParamEqVersion,
				ParamEqRequestPendingAlarms,
				ParamIeEqPutDirectory,
				ParamIeEqGetDirectory,
				ParamEqFailoverHost,
				ParamEqPathAlarms,
				ParamBlocMode,
				ParamBlocHost,
				ParamDataDescription,
				ParamLast
			};

			DevIOParameters parameters;					///< Liste des paramètres formels

			volatile EventManager eventManager;
			Equipments equipments;

			static PCSTR m_szVersion;							///< Version de l'IE

			class InitError : public ServNT::ErrorMessage<InitError> {};

			DevIOSharedPtr<SincomFtpTransfer> ftpTransfer() 
			{ return m_ftpTransfer; }
			
			VOID pushFtpTransferEnded(DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest, CURLcode result) volatile;
			
		private:
			VOID setupBinPath();
			DevIOSharedPtr<SincomFtpTransfer> m_ftpTransfer;
			VOID setup( DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest );
			void connectOrDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);

			std::string m_szServerName;
			std::string m_szInternalName;
			BOOL m_bLog;
			std::string m_binPath;
			std::string m_dataBasePath;
			ULONG m_defaultTimeout;
			USHORT m_defaultMaxRetry;
			ULONG m_connectTimeout;
			std::string m_hostName;
			std::string m_hostPort;
			bool m_hostInAddress;
			bool m_mainServer;
			bool m_ftpActif;

			std::string m_putDirectory;
			std::string m_getDirectory;
			std::string m_PubKey;
			std::string m_PrvKey;

			bool	m_ftpOk;
					
			SHORT	m_ftpMaxConnects;

			static DevIOParameterDescription m_parametersDescription[];
			volatile Equipments m_connectedEquipments;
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
