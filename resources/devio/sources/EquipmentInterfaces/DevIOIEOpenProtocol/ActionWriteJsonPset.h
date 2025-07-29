//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2023					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _IEOpPr_ActionWriteJsonPset_h_
#define _IEOpPr_ActionWriteJsonPset_h_

#include "ActionData.h"

#include <jsoncons\json.hpp>

namespace DevIO { namespace IEOpenProtocol
{
	class ActionReadOneData;
	class ActionReadOneData;
	class ActionWriteJsonPset : public ActionData
	{
	public:
		ActionWriteJsonPset(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, std::string const& id);
		USHORT failureReason() const { return m_failureReason; };

	protected:
		virtual std::string traceName() const;
		virtual Result start();
		Result subActionRead2501Completed(Result subActionResult, ActionReadOneData& subAction);
		Result subActionWrite2500Completed(Result subActionResult, ActionWriteOneData& subAction);

		std::string computeFrameHeader(std::string const& id);

		DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;
		std::string m_response;

		jsoncons::json m_currentPset;
		std::string m_id;
		DEVIO_SRV_OBJECT m_object;
		int m_revision;
		std::string m_programName;
		time_t m_validity;
		int m_validityUnit;
	};

} }

#endif
