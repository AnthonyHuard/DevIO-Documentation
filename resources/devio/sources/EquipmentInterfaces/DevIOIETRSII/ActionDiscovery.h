//----------------------------------------------------------------------------+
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
//----------------------------------------------------------------------------+

#ifndef _triiie_actiondiscoverytrsii_h_
#define _triiie_actiondiscoverytrsii_h_

#include "Action.h"
#include "EventChannel.h"
#include "Data.h"
#include "EventRetry.h"
#include "Equipment.h"
#include "DevIOKitDiscovery.h"
#include "AdressTrsii.h"
#include "ActionRess.h"
#include "ActionEtat.h"
#include "ActionIdent.h"
#include "ActionRef.h"
#include "ActionTp.h"
#include "ActionTrace.h"

#include <list>
// Optimisuer
#define MODE		"Mode"
#define COEF		"Coef"
#define	NUMPHASE	"Num_Pha"
#define TEMPS		"Time"

#define MODE_ADR		"1"
#define COEF_ADR		"2"
#define NUMPHASE_ADR	"3"
#define TEMPS_ADR		"4"

//COURBE CHAUFFE
#define TD1		"Td1"
#define TD2		"Td2"
#define TD3		"Td3"
#define	TD_MAX	"TdMax"
#define	TE1		"Te1"
#define TE2		"Te2"
#define TE3		"Te3"
#define TD_MIN	"TdMin"
#define CASSURE	"Cass"

#define TD1_ADR		"1"
#define TD2_ADR		"2"
#define TD3_ADR		"3"
#define	TD_MAX_ADR	"4"
#define	TE1_ADR		"5"
#define TE2_ADR		"6"
#define TE3_ADR		"7"
#define TD_MIN_ADR	"8"
#define CASSURE_ADR	"9"

//PID
#define PROPO			"Kp"
#define INTERGRALE		"Ki"
#define DERIVEE			"Kd"	
#define CORP			"CorP"
#define CORI			"CorI"
#define CORD			"CorD"
#define LIMI			"Limi"
#define TEMPS_BOUCLE	"Tbou"
#define WXYZ			"wxyz"

#define PROPO_ADR		"1"
#define INTERGRALE_ADR	"2"
#define DERIVEE_ADR		"3"
#define CORP_ADR		"4"
#define CORI_ADR		"5"
#define CORD_ADR		"6"
#define LIMI_ADR		"7"
#define TEMPS_BOUCLE_ADR "8"
#define WXYZ_ADR		"9"


#define BLOC_PREFIX_OPTIMI "O_"
#define BLOC_PREFIX_COURBE "C_"
#define BLOC_PREFIX_PID		"P_"

#define NBR_DATA_BLOC_OPTIMI	 4
#define NBR_DATA_BLOC_CCHAUFFE	 9
#define NBR_DATA_BLOC_PID		 9



namespace DevIO { namespace TrsIIIE
{
	class ActionDiscovery : public Action
	{
		public:
			typedef DevIOSharedPtr<ActionDiscovery> Ptr;

			ActionDiscovery(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest);

		protected:
		
			ActionRess::Ptr m_actionRess;
			ActionEtatLecture::Ptr m_actionEtatLecture;
			ActionRef::Ptr m_actionRef;
			ActionTp::Ptr m_actionTp;
			DevIO::kit::DiscoveredHistoricalLink hLink(std::string blocAdr, std::string shortName, std::string dataAdr);
			
			
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);

			void addDataToBlockJ( DevIO::kit::DiscoveredBloc &devioBloc, Data& data, DevIO::kit::DiscoveredData &d, USHORT ioType ,ULONG ulPeriodicity, bool bIhdc, bool bAHB);
			void addDataToBlock( DevIO::kit::DiscoveredBloc &devioBloc, Data& data, DevIO::kit::DiscoveredData &d, USHORT ioType ,ULONG ulPeriodicity, bool bIhdc);
			void addDataToBlockM( DevIO::kit::DiscoveredBloc &devioBloc, std::string &mnemo, std::string &descrip, std::string &address,std::string &unit, e_DEVIO_Objects type, USHORT ioType, DevIO::kit::DiscoveredData &d ,ULONG ulPeriodicity );
			void addDataToBlockT( DevIO::kit::DiscoveredBloc &devioBloc, std::string &mnemo, std::string &descrip, std::string &address, e_DEVIO_Objects type, USHORT ioType, DevIO::kit::DiscoveredData &d ,ULONG ulPeriodicity );
			void addDataToBlockX( DevIO::kit::DiscoveredBloc &devioBloc,std::string &unit, const std::string &mnemo, const std::string &descrip, const std::string &address,e_DEVIO_Objects type, DevIO::kit::DiscoveredData &d , bool bIhdc, const std::string& Adr );
			void addDataToBlockPID(DevIO::kit::DiscoveredBloc &blockPid, const std::string &mnemo, const std::string& Adr);
			void addDataToBlockCourbe(DevIO::kit::DiscoveredBloc &blockCourbe, const std::string &mnemo, const std::string& Adr);
			void addDataToBlockOptimi(DevIO::kit::DiscoveredBloc &blockOptimi, const std::string &mnemo, const std::string& Adr);

			void makeBlocTraceForce(DevIO::kit::DiscoveredBloc &block_T);

			virtual Action::Result StartSubActionRess(Equipment & equipment, unsigned short numInfo, int nbr );
			virtual Action::Result StartSubActionEtatLecture(Equipment & equipment, unsigned short numInfo, int nbr);
			virtual Action::Result StartSubActionTp(Equipment & equipment, unsigned short numTrace, unsigned short nbrTrace );

			std::string convertDevioToType ( e_DEVIO_Objects type);
			e_DEVIO_Objects convertTypeToDevio ( std::string type);
			void rechercheDoublon(DataTpMap &data, std::map<std::string, std::string> &nn, std::string const&numTrace , std::string &mnemo);
			void traceRessource (std::string const& nomTrace, std::string const& numTrace,std::string const& typeTrace, std::map<std::string, std::string> const& nn);

			void saveDataRess(DataMap const&data);
			void saveDataEtat(DataMap const&data);
			void saveDataHist(DataTpMap const&data);
			void makeData();
			void DiscoveryFirmwareVersion();

		private:

			DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> m_discoveryRequest;
			DevIO::kit::DiscoveredEquipment m_discoveredEquipment;

			void discovery();

			int m_nbr;
			unsigned short m_numInfo;
			unsigned short m_numTrace;
			unsigned short m_nbrTrace;
			std::string m_traceRessource;
			std::string m_nomTrace;
			std::string m_blockAdress;
			std::string m_numT;
			bool m_autoDecouvre;
			bool m_check;
			bool m_doublon;
			e_DEVIO_Objects m_typeTrace;
			std::map<std::string, std::string> m_double;
			DataMap m_dataRess;
			DataMap m_dataEtat;
			DataMap m_data;
			DataTpMap m_dataT;
	};

} }

#endif
