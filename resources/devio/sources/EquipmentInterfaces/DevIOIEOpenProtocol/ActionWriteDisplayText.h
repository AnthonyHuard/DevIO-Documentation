//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2024					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _IEOpPr_ActionWriteDisplayText_h_
#define _IEOpPr_ActionWriteDisplayText_h_

#include "ActionData.h"

#include <jsoncons\json.hpp>

namespace DevIO { namespace IEOpenProtocol {

	class ActionReadOneData;
	class ActionReadOneData;
	class ActionWriteDisplayText : public ActionData
	{
	public:
		ActionWriteDisplayText(Equipment& equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);
		USHORT failureReason() const { return m_failureReason; };

	protected:
		virtual std::string traceName() const;
		virtual Result start();
		Result subActionWrite0111Completed(Result subActionResult, ActionWriteOneData& subAction);

		DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;
		std::string m_response;

		DEVIO_SRV_OBJECT m_object;

		int m_revision;
		bool m_removalCondition;
		std::string m_textDuration;
		std::string m_line1;
		std::string m_line2;
		std::string m_line3;
		std::string m_line4;
	};

}}

#endif

