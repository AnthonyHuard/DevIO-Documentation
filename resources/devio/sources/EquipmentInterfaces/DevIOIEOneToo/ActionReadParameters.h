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

#ifndef _onetoo_ActionReadParameters_h_
#define _onetoo_ActionReadParameters_h_

#include "ActionData.h"

namespace DevIO { namespace OneTooIE
{

	class ActionReadParameters : public ActionData
	{
	public:
		ActionReadParameters(Equipment & equipment);

	protected:
		virtual std::string traceName() const;
		virtual Result start();

	};

} }

#endif
