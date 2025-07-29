//----------------------------------------------------------------------------+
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
//----------------------------------------------------------------------------+

#ifndef _trsiiie_ActionReadDataWit_h_
#define _trsiiie_ActionReadDataWit_h_


#include "Action.h"
#include "EventChannel.h"
#include "Data.h"
#include "ActionEtat.h"

#define CODE_ETAT				"CODE_ETAT/"
#define ETAT_RESSOURCE			"ETAT_RESSOURCE/"
#define ALARM_MIN				"ALARM_MIN_RESSOURCE/"
#define ALARM_MAX				"ALARM_MAX_RESSOURCE/"
#define ADR_VALEUR				"VALEUR/"
#define ADR_VALEUR_T_WIT		"VALEUR_T"
#define ADR_VALEUR_TRACE_WIT	"VALEUR_TRACE"
#define ADR_CODE				"STATUT_CODE/"
#define ADR_BLOC_J_WIT			"J"
#define NAME_BLOC_J_WIT			"HISTO_J"
#define ADR_BLOC_T_WIT			"T/"
#define ADR_BLOC_TRACE_WIT		"TRACE/"
#define NAME_BLOC_T_WIT			"HISTO_T"
#define NAME_BLOC_TRACE_WIT		"HISTO_TRACE"



	

namespace DevIO { namespace TrsIIIE
{
	class ActionReadDataWit : public Action
	{
		public:
			typedef DevIOSharedPtr<ActionReadDataWit> Ptr;

			ActionReadDataWit(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> &readWriteRequest);

		protected:
			ActionEtatLecture::Ptr m_actionEtatLecture;

			virtual Action::Result StartSubActionEtatLecture(Equipment & equipment, unsigned short numInfo, int nbr );
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);
			void saveData(DataMap const& data);

		private:
			DataMap m_data;
			int m_nbVal;
			int m_ilastVal;
			unsigned short m_ifirstval;
			bool m_bMin;
			bool m_bMax;
			DevIOAutoRequest<DEVIO_SRV_READWRITE> &m_readWriteRequest;
	};

} }

#endif //
