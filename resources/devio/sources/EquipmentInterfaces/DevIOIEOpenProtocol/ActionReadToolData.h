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

#ifndef _IEOpPr_ActionReadToolData_h_
#define _IEOpPr_ActionReadToolData_h_

#include "ActionData.h"

#include <jsoncons\json.hpp>

namespace DevIO { namespace IEOpenProtocol
{
	class ActionReadOneData;
	class ActionReadToolData : public ActionData
	{
	public:
		ActionReadToolData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);
		USHORT failureReason() const { return m_failureReason; };

	protected:
		virtual std::string traceName() const;
		virtual Result start();
		Result subActionRead0704Completed(Result subActionResult, ActionReadOneData& subAction);

		DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;
		std::string m_response;
		DEVIO_SRV_OBJECT m_object;
	};

} }

#endif
