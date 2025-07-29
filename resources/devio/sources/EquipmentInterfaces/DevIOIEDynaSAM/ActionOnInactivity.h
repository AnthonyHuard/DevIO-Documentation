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

#ifndef _dynasam_ActionOnInactivity_h_
#define _dynasam_ActionOnInactivity_h_

#include "ActionData.h"

namespace DevIO { namespace DynaSAMIE
{
	class ActionReadOneData;

	class ActionOnInactivity : public ActionData
	{
	public:
		ActionOnInactivity(Equipment & equipment);

	protected:
		virtual std::string traceName() const;
		virtual Result start();
		Result subActionReadOneDataCompleted(Result subActionResult, ActionReadOneData & subAction);

	private:
		DEVIO_SRV_OBJECT m_taskFlagsObject;
	};

} }

#endif
