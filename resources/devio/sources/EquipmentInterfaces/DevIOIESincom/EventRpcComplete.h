//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2015					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _sincom_EventRpcComplete_h
#define _sincom_EventRpcComplete_h

#include <windows.h>

#include "Event.h"
#include "ActionRpc.h"

#include <string>

namespace DevIO { namespace Sincom
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement en provenance des RPC Asynchrones
	class EventRpcComplete : public Event
	{
		public:
			EventRpcComplete(const char *hostName, const char *machine, long orderNum, ActionRpc::SincomResult result);
			std::string m_hostname;
			std::string m_machine;
			long m_orderNum;
			ActionRpc::SincomResult m_result;

		protected:
			virtual void process();
	};

} }

#endif // _sincom_EventRpcComplete_h
