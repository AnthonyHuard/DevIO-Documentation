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


#ifndef _IEOpPr_ActionSubscriptions_h_
#define _IEOpPr_ActionSubscriptions_h_

#include "Action.h"
#include <DevIoKitAutoRequest.h>
#include <boost/shared_array.hpp>

#include <list>

namespace DevIO { namespace IEOpenProtocol
{
	class ActionReadOneData;
	class ActionSubscription : public Action
	{
		public:
			struct Data {
				std::string mid;
				std::string rev;
				std::list<std::string> options;
			};

			ActionSubscription(Equipment& equipment, Data const& mid, bool connecting = false);
			void ParseParameters();
		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			Result subActionReadObjectCompleted(Result subActionResult, ActionReadOneData & subAction);
			std::string m_midToSubscribe;
			std::string m_requestedRevision;
			std::string m_parameters;
			DEVIO_SRV_OBJECT m_object;
			bool m_connecting;
	};
}}
#endif