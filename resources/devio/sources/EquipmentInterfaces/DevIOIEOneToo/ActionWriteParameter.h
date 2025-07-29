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

#ifndef _onetoo_ActionWriteParameter_h_
#define _onetoo_ActionWriteParameter_h_

#include "Action.h"

namespace DevIO { namespace OneTooIE
{

	class ActionWriteParameter : public Action
	{
	public:
		ActionWriteParameter(Equipment & equipment);

	protected:
		virtual std::string traceName() const;
		virtual Result start();
	};

} }

#endif
