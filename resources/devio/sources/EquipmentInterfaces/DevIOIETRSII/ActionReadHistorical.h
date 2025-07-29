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

#ifndef _trsiiie_ActionReadHistorical_h_
#define _trsiiie_ActionReadHistorical_h_

#include "DevIoKitAutoRequest.h"
#include "ActionTRSII.h"
#include "EventChannel.h"
#include "EventRetry.h"
#include "ActionEven.h"
#include "ActionJ.h"
#include "ActionT.h"
#include "ActionTrace.h"
#include "ActionAcquis.h"
#include "DevIoKit.h"
#include "Equipment.h"
#include "Data.h"
#include "ActionReadDataWit.h"

#define ADR_MESURE_H	"Mesure"
#define ADR_JOURNAL_H	"Journal"
#define ADR_TRACE_H		"Trace_"


namespace DevIO { namespace TrsIIIE
{
	class ActionReadHistorical : public ActionTRSII
	{
		public:

			typedef DevIOSharedPtr<ActionReadHistorical> Ptr;
			ActionReadHistorical(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest);

		protected:
			//**************************************************     Sous-Actions      **********************************************************************
			ActionJ::Ptr m_actionJ;																														//***
			ActionT::Ptr m_actionT;																														//***
			ActionTrace::Ptr m_actionTrace;																												//***
			ActionEven::Ptr m_actionEven;																												//***
			ActionEvenAcq::Ptr m_actionEvenAcq;																											//***
			ActionAcquis::Ptr m_actionAcquis;																											//***
			ActionAcquisAcq::Ptr m_actionAcquisAcq;																										//***
			ActionAckJ::Ptr m_actionAckJ;																														//***
		
			virtual Action::Result StartSubActionJ(Equipment & equipment, std::string index , bool bindex);												//***
			virtual Action::Result StartSubActionT(Equipment & equipment, unsigned short numTrace );																//***
			virtual Action::Result StartSubActionTrace(Equipment & equipment, unsigned short numTrace, bool autoDecouvre);											//***
			virtual Action::Result StartSubActionEven(Equipment & equipment, unsigned short numTel);																//***
			virtual Action::Result StartSubActionEvenAcq(Equipment & equipment, unsigned short numTel);//*
			virtual Action::Result StartSubActionAcquis(Equipment & equipment);																			//***
			virtual Action::Result StartSubActionAcquisAcq(Equipment & equipment);																		//***
			virtual Action::Result StartSubActionAckJ(Equipment & equipment, std::string index);
			//***********************************************************************************************************************************************
			
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);

			bool getParameters();
			bool getItemParameters(const DEVIO_SRV_OBJECT & historicalItem);
			void setState(USHORT usState);
			bool decodeHistoAddress( std::string address);
			bool decodeHistoAddressWit( std::string address);
			bool rechercheData(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> &historicalRequest, std::string  Adress2);
			bool rechercheDataTrace(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> &historicalRequest, std::string  Adress2);
			bool adressFound(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> &historicalRequest, std::string  Adress2);
			
			std::string loadRecentDate();
			std::string loadRecentDate2();
			void saveRecentDate(std::string date);
			bool Jsupported () ;
			//*******************************************************
			DEVIO_SRV_HISTORICAL pReqHisto;
			DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;
			HANDLE m_historicalHandle;	

		private:

			Action::Result setHistorique(DataMap &dataEven);
			Action::Result setHistoriqueJ(std::list<DataJ> & data);
			Action::Result setHistoriqueTrace(DataTp &data);
			Action::Result setHistoriqueMesure(std::map<std::string,Data> &data);

			std::map<unsigned long, std::string> m_linkDateTrace;
			std::map<unsigned long, std::string> m_linkDateT;

			unsigned short m_numTrace;
			DEVIO_OBJECT_NUMBER m_indice;
			bool m_secondPass;
			bool m_firstPass;
			bool m_bindex;
			std::string m_adresse;
			std::string m_adressWitTrace;
			std::string m_block;
			std::string m_adress;
			std::string m_recentDateJ;
			std::string m_recentIndexJ;
	};

} }

#endif
