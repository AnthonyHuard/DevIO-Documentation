//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2020					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _IEOpPr_ActionWriteMID7414_h_
#define _IEOpPr_ActionWriteMID7414_h_

#include "ActionData.h"

namespace DevIO { namespace IEOpenProtocol
{

	class ActionWriteMID7414 : public ActionData
	{
	public:
		ActionWriteMID7414(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);
		USHORT failureReason() const { return m_failureReason; };

	protected:
		virtual std::string traceName() const;
		virtual Result start();
		virtual Result processEvent(const EventChannel & evt);

		DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;
		std::string m_response;
	};

} }

#endif
