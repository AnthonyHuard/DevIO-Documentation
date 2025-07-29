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

#ifndef _onetoo_ActionWriteOneData_h_
#define _onetoo_ActionWriteOneData_h_

#include "ActionData.h"

namespace DevIO { namespace OneTooIE
{
	class ActionRearmWrench;
	class ActionStartStreaming;
	class ActionResetZero;

	class ActionWriteOneData : public ActionData
	{
	public:
		ActionWriteOneData(Equipment & equipment, DEVIO_SRV_OBJECT & sObject);

	protected:
		virtual std::string traceName() const;
		virtual Result start();

		Result subActionRearmWrenchCompleted(Result subActionResult, ActionRearmWrench & subAction);
		Result subActionStartStreamingCompleted(Result subActionResult, ActionStartStreaming & subAction);
		Result subActionResetZeroCompleted(Result subActionResult, ActionResetZero & subAction);

		DEVIO_SRV_OBJECT & m_object;
		std::string m_response;
		size_t m_descNo;
	};

} }

#endif
