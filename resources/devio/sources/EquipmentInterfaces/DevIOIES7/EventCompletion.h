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
#ifndef _S7_EventCompletion_h
#define _S7_EventCompletion_h

#include "Event.h"
#include "Equipment.h"

namespace DevIO { namespace S7IE
{
	class EventCompletion : public Event 
	{
		public:
			EventCompletion(Equipment & equipment, int opCode, int opResult, S7Object client);
			~EventCompletion();

			int m_opCode;
			int m_opResult;
			S7Object m_client;

		protected:
			virtual void process();

			Equipment & m_equipment;
			bool m_completed;
	};

} }

#endif // _S7_EventCompletion_h
