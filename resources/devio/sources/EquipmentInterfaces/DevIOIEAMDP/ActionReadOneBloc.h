//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2018					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _amdp_ActionReadOneBloc_h_
#define _amdp_ActionReadOneBloc_h_

#include "ActionData.h"
#include "Equipment.h"
#include "EventChannel.h"

namespace DevIO { namespace AMDPIE
{
	class ActionReadOneBloc : public ActionData
	{
		public:

			ActionReadOneBloc(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);
			USHORT failureReason() const { return m_failureReason; };

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventChannel & evt);

			DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;
			Action::Result sendACK(const std::string& topicName, const std::string& qos, const std::string& msgid, const std::string& reqid, Action::Result res);
	};

} }

#endif