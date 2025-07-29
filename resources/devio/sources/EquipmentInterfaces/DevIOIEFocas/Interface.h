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

#ifndef _focas_interface_h_
#define _focas_interface_h_

#include <windows.h>	      

#include <DevIO.h>
#include <DevIOKit.h>
#include <DevIOKitParameter.h>
#include <DevIOKitAutoRequest.h>
#include <DevIoKitError.h>
#include <DevIoKitThreads.h>

#include "EventManager.h"
#include "Equipments.h"

#include <string>

namespace DevIO { namespace Focas {

	/// @brief Représente l'interface Focas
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

			ULONG connectTimeout() const
				{ return m_connectTimeout; }

			const std::string& hostName() const
				{ return m_hostName; }

			const std::string& hostPort() const
				{ return m_hostPort; }

			bool unsolicited() const
				{ return m_unsolicited; }

			bool simulate() const
				{ return m_simulate; }

			HINSTANCE getInstance() const
				{ return m_hInstance; }

			HWND getHwnd() const
				{ return m_hwnd; }

			enum Parameters
			{
				ParamIeServer,					///< Nom du serveur Devio
				ParamIeName,					///< Nom de l'IE
				ParamIeLog,						///< Indicateur de journalisation
				ParamIeDLL,
				ParamIeConnectTO,
				ParamIePort,
				ParamIeUnsolicited,
				ParamIeThreadCount,
				ParamIeSimulate,
				ParamEsBinaryMacro,
				ParamLast
			};

			DevIOParameters parameters;					///< Liste des paramètres formels

			volatile EventManager eventManager;
			Equipments equipments;

			static PCSTR m_szVersion;							///< Version de l'IE

			class InitError : public ServNT::ErrorMessage<InitError> {};

		private:
			VOID setup( DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest );
			void connectOrDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
			bool registerWindowClass();

			std::string m_szServerName;
			std::string m_szInternalName;
			BOOL m_bLog;
			std::string m_dataBasePath;
			ULONG m_defaultTimeout;
			USHORT m_defaultMaxRetry;
			ULONG m_connectTimeout;
			std::string m_hostName;
			std::string m_hostPort;
			bool m_unsolicited;
			bool m_simulate;
			DevIO::kit::Thread m_windowMessageThread;
			DWORD windowMessageProcessing(LPVOID);

			HINSTANCE m_hInstance;
			HWND m_hwnd;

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
