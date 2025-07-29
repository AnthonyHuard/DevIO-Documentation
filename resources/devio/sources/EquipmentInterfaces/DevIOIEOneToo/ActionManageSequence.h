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

#ifndef _onetoo_ActionManageSequence_h_
#define _onetoo_ActionManageSequence_h_

#include "ActionData.h"

namespace DevIO { namespace OneTooIE
{

	class ActionManageSequence : public ActionData
	{
	public:
		ActionManageSequence(Equipment & equipment, BYTE a);

	protected:
		virtual std::string traceName() const;
		virtual Result start();

		BYTE m_action;
	};

} }

#endif
