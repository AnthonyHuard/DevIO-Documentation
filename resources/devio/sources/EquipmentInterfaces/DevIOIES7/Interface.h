//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _S7_interface_h_
#define _S7_interface_h_


#include "EventManager.h"
#include "Equipments.h"

#define S7_MAX_BYTES_PDU	480	// varie de 240 à 960 octets
namespace DevIO { namespace S7IE {

/// @brief Représente l'interface S7

	class Interface
	{
		public:
			
			Interface();

			typedef DevIOSharedPtr<Interface> Ptr;

			/// @brief Fonction principale appelée par ::main
			VOID main(INT Argc, CHAR *Argv[]);

			static Interface & global()
				{ return *pInterface; }

			const std::string & serverName() const
				{ return m_szServerName; }

			USHORT defaultMaxRetry() const
				{ return m_defaultMaxRetry; }

			ULONG maxPdu() const
				{ return m_maxPdu; }

			std::string getModeCnx() const
				{ return m_modecnx; }

			ULONG defaultTimeout() const
			{ return m_defaultTimeout; }

			const std::string& hostAddress() const
			{ return m_address; }

			bool dumpData() const
			{ return m_dumpData; }

			bool traceFunction() const
			{ return m_traceFunction; }

			bool waitSet() const { return m_waitSet; }
			ULONG waitAmount() const { return m_waitAmount; }
			ULONG localPDU() const { return m_localPDU; }

			DevIOAutoRequest<DEVIO_SRV_HEADER> getRequest() const { return m_request;}
			void setRequest(DevIOAutoRequest<DEVIO_SRV_HEADER> request) { m_request=request;}

			enum Parameters
			{
				ParamIeServer,				///< Nom du serveur Devio
				ParamIeName,				///< Nom de l'IE
				ParamIeLog,					///< Indicateur de journalisation
				ParamIeIhdc,
				ParamIeModeCnx,
				ParamEqRack,
				ParamEqSlot,
				ParamEqTypeCnx,
				ParamEqLocTsap,				
				ParamEqRemTsap,
				ParamIePDU,
				ParamIeLocalPDU,
				ParamIeDumpData,
				ParamIeHideRead,
				ParamIeLogMask,
				ParamIeSimulWait,
				ParamIeTraceFunction,
				ParamLast
			};

			DevIOAutoRequest<DEVIO_SRV_HEADER> m_request;
			static PCSTR m_szVersion;		///< Version de l'IE
			DevIOParameters parameters;		///< Liste des paramètres formels
			volatile EventManager eventManager;
			Equipments equipments;

		private:
			VOID setup( DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest );
			void connectOrDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);

			std::string m_szServerName;
			std::string m_szInternalName;
            ULONG m_defaultTimeout;
			USHORT m_defaultMaxRetry;
			ULONG m_maxPdu;
			bool m_bLog;
			bool m_Ihdc;
			bool m_dumpData;
			bool m_hideRead;
			bool m_waitSet;
			bool m_traceFunction;
			ULONG m_waitAmount;
			ULONG m_localPDU;
			short m_logMask;
			std::string m_address;
			std::string m_modecnx;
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