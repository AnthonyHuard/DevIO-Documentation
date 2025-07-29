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

#ifndef _triiie_actioncommuttrsii_h_
#define _triiie_actioncommuttrsii_h_

#include "Action.h"
#include "EventChannel.h"

namespace DevIO { namespace TrsIIIE
{
	class ActionCommutTrsII : public Action
	{
		public:
			typedef DevIOSharedPtr<ActionCommutTrsII> Ptr;

			ActionCommutTrsII(Equipment & equipment,bool incomingCall);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventTimerEquipment & event);
			virtual Result processEvent(const EventChannel & event);

		private:
			int m_state;
			bool m_incomingCall;
	};

} }

#endif // _triiie_actioncommuttrsii_h_
