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

#ifndef _triiie_actionetat_h_
#define _triiie_actionetat_h_

#include "EventChannel.h"
#include "AdressTrsii.h"
#include "Send.h"
#include "ActionTRSII.h"
#include "Data.h"
#include <windows.h>
#include "PlanningData.h"
#include <boost/tokenizer.hpp>

namespace DevIO { namespace TrsIIIE
{
	//******************** ReadData *************************************************************
	class ActionEtatLecture :  public ActionTRSII
	{
		public :
			typedef DevIOSharedPtr<ActionEtatLecture> Ptr;

			ActionEtatLecture(Equipment & equipment, unsigned short numInfo, int nbr);
			DataMap const& getDataEtat() const {return m_data;}

			unsigned short numInfo() const { return m_numInfo; }

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventChannel & event);
			virtual Result decodeTrame(std::string &trame);

		private:
			unsigned short m_numInfo;
			size_t m_nombre;
			DataMap m_data;
	};
	//************************* WriteData **********************************************************
	template <class Type> 
	class ActionEtatEcriture : public ActionTRSII
	{
		public :
			typedef DevIOSharedPtr<ActionEtatEcriture> Ptr;

			template <class Type> 
				ActionEtatEcriture(Equipment & equipment, unsigned short numInfo, Type type, const char* trame)
				: ActionTRSII( equipment ),
					m_numInfo(numInfo),
					m_val(type),
					m_trame(trame)
			{
			}

		protected:
			virtual std::string traceName() const{ return "Sending Command Write Etat"; }

			virtual Result start()
			{
				std::ostringstream oss;
				if(m_trame == "")
				{
					oss << ADR_ETAT << "!" << m_equipment.getSeparateur() << m_numInfo << m_equipment.getSeparateur() 
						<< m_val << m_equipment.getSeparateur();
				}
				else
				{
					oss << ADR_ETAT << "!" << m_equipment.getSeparateur() << m_numInfo << m_equipment.getSeparateur() << m_trame ;
				}

				Send send(m_equipment);	
				
				if( send.sendTrame(oss.str()) != DEVIO_OK )
					return Failed;

				m_equipment.setRequeteEnAttente(ADR_STATUT);

				return StillActive; 
			}

			virtual Result processEvent(const EventChannel & event)
			{
				std::string trame = m_equipment.m_createTrame.getTrame();
				m_equipment.m_createTrame.clear();

				std::vector<std::string> output;
				tokenize2( output, trame, m_equipment.getSeparateur() );
				return decodeStatutWrite(output);
				
			}

					
		private:
			unsigned short m_numInfo;
			Type m_val;
			std::string m_trame;

	};

	typedef std::map<std::string, Data> DataMap;
	//********************** Write PGMH *****************************************************
	class ActionEtatEcriturePGMH : public ActionTRSII, public PlanningData
	{
		public :
			typedef DevIOSharedPtr<ActionEtatEcriturePGMH> Ptr;

			ActionEtatEcriturePGMH(Equipment & equipment, DataPGMH data, std::string adr);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventChannel & event);

		private:
			DataPGMH m_data;
			std::string m_adr;
	};
//********************** Write PGMA *****************************************************
	class ActionEtatEcriturePGMA : public ActionTRSII
	{
		public :
			typedef DevIOSharedPtr<ActionEtatEcriturePGMA> Ptr;

			ActionEtatEcriturePGMA(Equipment & equipment, DataPGMA data, std::string adr);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventChannel & event);

		private:
			DataPGMA m_data;
			std::string m_adr;
	};
//********************** Write OPTIMISEUR *****************************************************
	class ActionEtatEcritureOPTIMI : public ActionTRSII, public PlanningData
	{
		public :
			typedef DevIOSharedPtr<ActionEtatEcritureOPTIMI> Ptr;

			ActionEtatEcritureOPTIMI(Equipment & equipment, const std::string& trame, const std::string& adr);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventChannel & event);

		private:
			std::string m_trame;
			std::string m_adr;
	};
} }


#endif
