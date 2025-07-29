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

#ifndef _LacbusPC_interface_h_
#define _LacbusPC_interface_h_

#include "EventManager.h"
#include "Vortex.h"

namespace DevIO { namespace LacbusPCIE {


	/// @brief Représente l'interface FR1000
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

			typedef std::pair<int,int> RtusCnxCmdTime_Pair;
			typedef std::map<int,int>::iterator iRtusCnxCmdTime;
			void SetRtuCnxCmdTime(int rtu,USHORT time);
			USHORT GetRtuCnxTime(int rtu);
			void ResetCnxTimeData(std::string rtu);
			void SendLastCommunicationTime(std::string rtu,DevIOTime now);

			void Stop(){ m_stopped = true;}
			bool Stopped(){ return m_stopped;} 

			ULONG defaultTimeout() const
				{ return m_defaultTimeout; }

			USHORT defaultMaxRetry() const
			{ return m_defaultMaxRetry; }

			USHORT defaultMaxTentatives() const
			{ return ((m_defaultMaxRetry + 1)*2); }

			USHORT defaultMaxError() const
			{ return (m_defaultMaxRetry + 1); }

			std::string adFr1000() const
			{ return m_adFr1000; }

			std::string portFr1000() const
			{ return m_portFr1000; }

			std::string numPCFr1000() const
			{ return m_numPCFr1000; }

			bool bNoUnsollCnx()	const
			{ return m_NoUnsollCnx; }

			USHORT getCnxCmdTime() const
			{ return m_CnxCmdTime; }

			const std::string & internalName() const
				{ return m_szInternalName; }

			time_t filetime_to_timet(const FILETIME& ft);


			enum Parameters
			{
				ParamIeServer,				///< Nom du serveur Devio
				ParamIeName,				///< Nom de l'IE
				ParamIeLog,					///< Indicateur de journalisation
				ParamIeIhdc,
				ParamIeAdFr1000,
				ParamIeAdFr4000,
				ParamIePCFr1000,
				ParamIeNoUnsollCnx,
				ParamIeCnxTime,
				ParamLast
			};

			DevIOParameters parameters;		///< Liste des paramètres formels

			volatile EventManager eventManager;

			static PCSTR m_szVersion;		///< Version de l'IE
			DevIO::LacbusPCIE::ptrVortex GLswVortex;

			void EncodeCnxCmd(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);

		private:
			VOID setup( DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest );
			void connectOrDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
			std::string m_adFr1000;
			std::string m_portFr1000;
			std::string m_numPCFr1000;
			std::string m_szServerName;
			std::string m_szInternalName;
			std::string m_dataBasePath;
			ULONG m_defaultTimeout;
			USHORT m_defaultMaxRetry;
			bool m_bLog;
			bool m_Ihdc;
			bool m_stopped;
			bool m_NoUnsollCnx;
			USHORT m_CnxCmdTime;

			std::map<int,int> rtusCnxCmdTime;

			static Interface * pInterface;		///< Objet statique principal

			static DevIOParameterDescription m_parametersDescription[];
			
			// class Initializer
			class Initializer
			{
				public:
					Initializer(const std::string & szInternalName, const std::string & szServerName);
					~Initializer();			
			};


			
	};

} }

#endif
