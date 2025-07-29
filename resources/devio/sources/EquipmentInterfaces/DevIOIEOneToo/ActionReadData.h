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

#ifndef _onetoo_ActionReadData_h_
#define _onetoo_ActionReadData_h_

#include "ActionReadWriteData.h"

#include <set>

namespace DevIO { namespace OneTooIE
{
	class ActionReadStatus;
	class ActionReadResult;
	class ActionStartStreaming;
	class ActionReadParameters;

	class ActionReadData : public ActionReadWriteData
	{
	public:
		ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

	protected:
		virtual std::string traceName() const;
		virtual Result start();
		Result subActionDataCompleted(Result subActionResult, ActionData & subAction);
		Result subActionStartStreamingCompleted(Result subActionResult, ActionStartStreaming & subAction);
		Result startNextSubaction();

	private:
		int m_currentData;
		typedef std::set<ValuedRequest> RequestList;
		RequestList m_requestList;
	};

} }

#endif
