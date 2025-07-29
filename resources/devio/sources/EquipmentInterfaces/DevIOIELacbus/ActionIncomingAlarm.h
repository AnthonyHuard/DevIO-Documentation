//-----------------------------------------------------------------------------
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
//-----------------------------------------------------------------------------

#ifndef _lacbusie_ActionIncomingAlarm_h_
#define _lacbusie_ActionIncomingAlarm_h_

#include "Action.h"
#include "DevIoKitAutoRequest.h"

#include <boost/scoped_ptr.hpp>

namespace DevIO { namespace LacbusIE
{

	class ActionIncomingAlarm : public Action
	{
		public:
			ActionIncomingAlarm(Equipment & equipment, BYTE sourceAddress);

			static const char *UnknownAddress;

		protected:
			virtual std::string traceName() const;
			virtual Result start();

			boost::scoped_ptr<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;

			BYTE m_sourceAddress;
	};

} }

#endif // _lacbusie_ActionIncomingAlarm_h_
