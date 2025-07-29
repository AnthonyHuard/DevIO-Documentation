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

#ifndef _onetoo_ActionRearmWrench_h_
#define _onetoo_ActionRearmWrench_h_

#include "ActionData.h"

namespace DevIO { namespace OneTooIE
{
	class ActionDeleteSequence;
	class ActionAddSequence;
	class ActionStartSequence;
	class ActionManageSequence;

	class ActionRearmWrench : public ActionData
	{
	public:
		ActionRearmWrench(Equipment & equipment, bool s);

	protected:
		virtual std::string traceName() const;
		virtual Result start();
		Result subActionDeleteSequenceStartCompleted(Result subActionResult, ActionDeleteSequence & subAction);
		Result subActionDeleteSequenceStopCompleted(Result subActionResult, ActionDeleteSequence & subAction);
		Result subActionAddSequenceCompleted(Result subActionResult, ActionAddSequence & subAction);
		Result subActionStartSequenceCompleted(Result subActionResult, ActionStartSequence & subAction);
		Result subActionManageSequenceCompleted(Result subActionResult, ActionManageSequence & subAction);

		bool m_start;

	};

} }

#endif
