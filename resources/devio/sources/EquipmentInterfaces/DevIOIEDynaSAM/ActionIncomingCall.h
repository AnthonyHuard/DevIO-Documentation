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

#ifndef _dynasam_ActionIncomingCall_h_
#define _dynasam_ActionIncomingCall_h_

#include "Action.h"

#include <DevIoKitAutoRequest.h>

#include <boost/shared_array.hpp>

namespace DevIO { namespace DynaSAMIE
{
	class ActionReadOneData;

	class ActionIncomingCall : public Action
	{
		public:
			ActionIncomingCall(Equipment & equipment);

		protected:

			enum { SerialNumber, NumberOfObjects };

			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventTimerEquipment & evt);
			Result subActionReadObjectCompleted(Result subActionResult, ActionReadOneData & subAction);

			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;

			DEVIO_SRV_OBJECT m_objects[NumberOfObjects];
			boost::shared_array<char> m_serialNumberBuffer;
			size_t m_currentObject;
			int m_nbRetry;
	};

} }

#endif
