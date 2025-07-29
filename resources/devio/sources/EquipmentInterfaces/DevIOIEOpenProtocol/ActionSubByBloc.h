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

#ifndef _IEOpPr_ActionSubByBloc_h_
#define _IEOpPr_ActionSubByBloc_h_

#include "ActionData.h"

#include <jsoncons\json.hpp>

namespace DevIO { namespace IEOpenProtocol
{
	class ActionReadOneData;
	class ActionSubByBloc : public ActionData
	{
	public:
		ActionSubByBloc(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, bool whole, bool read);
		USHORT failureReason() const { return m_failureReason; };

	protected:
		virtual std::string traceName() const;
		virtual Result start();
		Result subActionDataSubCompleted(Result subActionResult, ActionReadOneData& subAction);
		Result subActionBlocSubCompleted(Result subActionResult, ActionReadOneData& subAction);
		std::string buildParameters(int index, bool subscribe);


		DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;
		std::string m_response;
		int m_index;
		bool m_wholeBloc;
		bool m_read;
		bool m_subscribe;
		DEVIO_SRV_OBJECT m_object;
	};

} }

#endif
