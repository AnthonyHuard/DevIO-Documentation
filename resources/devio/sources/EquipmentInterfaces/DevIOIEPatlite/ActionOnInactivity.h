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

#ifndef _patlite_ActionOnInactivity_h_
#define _patlite_ActionOnInactivity_h_

#include "Action.h"

namespace DevIO { namespace PatliteIE
{
	class ActionReadStatus;

	class ActionOnInactivity : public Action
	{
	public:
		ActionOnInactivity(Equipment & equipment);

	protected:
		virtual std::string traceName() const;
		virtual Result start();
		Result subActionReadStatusCompleted(Result subActionResult, ActionReadStatus & subAction);

	private:
		int m_retryCount;
	};

} }

#endif
