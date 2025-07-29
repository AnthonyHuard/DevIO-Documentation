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

#ifndef _IEOpPr_ActionReadOldTightening_h_
#define _IEOpPr_ActionReadOldTightening_h_

#include "ActionData.h"

namespace DevIO { namespace IEOpenProtocol
{
	class ActionReadOneData;
	class ActionReadOldTightening : public ActionData
	{
	public:
		ActionReadOldTightening(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, bool last);
		USHORT failureReason() const { return m_failureReason; };

	protected:
		virtual std::string traceName() const;
		virtual Result start();
		Result subActionReadOneDataCompleted(Result subActionResult, ActionReadOneData& subAction);

		DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;
		std::string m_response;
		DEVIO_SRV_OBJECT m_object;
		int m_tighteningId;
		bool m_last;
	};

} }

#endif
