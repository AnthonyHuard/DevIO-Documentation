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

#ifndef _IEOpPr_ActionReadData_h_
#define _IEOpPr_ActionReadData_h_

#include "ActionReadWriteData.h"

namespace DevIO { namespace IEOpenProtocol
{
	class ActionReadOneData;
	class ActionReadOneBloc;
	class ActionReadJsonPset;
	class ActionReadToolData;
	class ActionSubByBloc;
	class ActionReadOldTightening;

	class ActionReadData : public ActionReadWriteData
	{
	public:
		ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);
		
	protected:
		virtual std::string traceName() const;
		virtual Result start();
		Result subActionReadOneDataCompleted(Result subActionResult, ActionReadOneData & subAction);
		Result subActionReadOneBlocCompleted(Result subActionResult, ActionReadOneBloc & subAction);
		Result subActionReadJsonPsetCompleted(Result subActionResult, ActionReadJsonPset & subAction);
		Result subActionReadToolDataCompleted(Result subActionResult, ActionReadToolData & subAction);
		Result subActionSubscriptionsCompleted(Result subActionResult, ActionSubByBloc & subAction);
		Result subActionReadOldTighteningCompleted(Result subActionResult, ActionReadOldTightening& subAction);

	private:
		int m_currentData;

	};

} }

#endif
