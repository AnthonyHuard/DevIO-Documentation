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

#ifndef _cognex_ActionOnInactivity_h_
#define _cognex_ActionOnInactivity_h_

#include "Action.h"

namespace DevIO { namespace CognexIE
{
	class ActionReadOneData;

	class ActionOnInactivity : public Action
	{
	public:
		ActionOnInactivity(Equipment & equipment);

	protected:
		virtual std::string traceName() const;
		virtual Result start();

	private:
	};

} }

#endif
