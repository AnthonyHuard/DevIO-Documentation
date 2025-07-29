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

#ifndef _IEOpPr_ActionWriteData_h_
#define _IEOpPr_ActionWriteData_h_

#include "ActionReadWriteData.h"

namespace DevIO { namespace IEOpenProtocol
{
	class ActionWriteOneData;
	class ActionWriteMID7414;
	class ActionWriteJsonPset;
	class ActionWriteDisplayText;
	class ActionWriteMID0019;
	class ActionSubByBloc;

	class ActionWriteData : public ActionReadWriteData
	{
	public:
		ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

	protected:
		virtual std::string traceName() const;
		virtual Result start();
		Result subActionWriteOneDataCompleted(Result subActionResult, ActionWriteOneData & subAction);
		Result subActionWriteMID7414Completed(Result subActionResult, ActionWriteMID7414 & subAction);
		Result subActionSubscriptionsCompleted(Result subActionResult, ActionSubByBloc& subAction);
		Result subActionWriteJsonPsetCompleted(Result subActionResult, ActionWriteJsonPset& subAction);
		Result subActionWriteDisplayTextCompleted(Result subActionResult, ActionWriteDisplayText& subAction);
		Result subActionWriteMID0019Completed(Result subActionResult, ActionWriteMID0019& subAction);

	private:
		int m_currentData;
	};

} }

#endif
