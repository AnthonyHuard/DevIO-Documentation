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

#ifndef _onetoo_ActionOnInactivity_h_
#define _onetoo_ActionOnInactivity_h_

#include "ActionData.h"

namespace DevIO { namespace OneTooIE
{
	class ActionReadStatus;

	class ActionOnInactivity : public ActionData
	{
	public:
		ActionOnInactivity(Equipment & equipment);

	protected:
		virtual std::string traceName() const;
		virtual Result start();
		Result subActionDataCompleted(Result subActionResult, ActionData & subAction);

	private:
		int m_retryCount;
	};

} }

#endif
