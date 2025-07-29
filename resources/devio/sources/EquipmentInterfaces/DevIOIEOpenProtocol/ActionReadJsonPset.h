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

#ifndef _IEOpPr_ActionReadJsonPset_h_
#define _IEOpPr_ActionReadJsonPset_h_

#include "ActionData.h"

#include <jsoncons\json.hpp>

namespace DevIO { namespace IEOpenProtocol
{
	class ActionReadOneData;
	class ActionReadJsonPset : public ActionData
	{
	public:
		ActionReadJsonPset(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, std::string const& id);
		USHORT failureReason() const { return m_failureReason; };

	protected:
		virtual std::string traceName() const;
		virtual Result start();
		Result subActionRead2501Completed(Result subActionResult, ActionReadOneData& subAction);

		DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;
		std::string m_response;

		jsoncons::json m_currentPset;
		std::string m_id;
		DEVIO_SRV_OBJECT m_object;
		std::string m_revision;
	};

} }

#endif
