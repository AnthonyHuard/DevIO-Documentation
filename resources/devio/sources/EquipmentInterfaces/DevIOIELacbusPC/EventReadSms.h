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

#ifndef _LacbusPCie_EventReadSms_h
#define _LacbusPCie_EventReadSms_h

#include "Event.h"
#include "FR1000.h"

namespace DevIO { namespace LacbusPCIE
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement de lecture/écriture de données
	class EventReadSms : public Event
	{
		public:
			EventReadSms(USHORT numRTU,std::string sms,DevIOTime &now);
		protected:
			virtual void clean();
			virtual void process();
			USHORT m_numRTU;
			std::string		m_sms;
			DevIOTime m_now;
			
	};

} }

#endif