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

#ifndef _triiie_actiontrsii_h_
#define _triiie_actiontrsii_h_

#include "Action.h"
#include "Equipment.h"
#include <boost/tokenizer.hpp>
#include <time.h>

namespace DevIO { namespace TrsIIIE
{
	class ActionTRSII: public Action
	{
		public:
			typedef DevIOSharedPtr<ActionTRSII> Ptr;
			ActionTRSII(Equipment & equipment);	

		protected:
			 Action::Result decodeStatutRead(std::vector<std::string> & output); //decoder les statut lors de la lecture
			 Action::Result decodeStatutWrite(std::vector<std::string> & output); //decoder les status lors de l'écriture/commande
			 void tokenize( std::vector<std::string> &output, std::string input, std::string & delim); // not keep empty char
			 void tokenize2( std::vector<std::string> &output, std::string input, std::string & delim );//keep empty char
			 time_t getUlTime(std::string horo);
			 time_t getUlTimeEress();
			 std::string formeHoro(std::string horoDate);
			 void extractVal( DOUBLE & Val, std::string champVal);
			 
			 virtual Result processEvent(const EventRetry & event);
			 virtual Result processEvent(const EventTimerEquipment & event);
			 virtual USHORT getNbrRtry() const {return m_retry;}

		private:
			 USHORT m_retry;
	};

	typedef std::auto_ptr<ActionTRSII> m_actionTRSII;

} }

#endif
