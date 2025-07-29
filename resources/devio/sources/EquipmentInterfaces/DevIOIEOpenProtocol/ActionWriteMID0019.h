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

#ifndef _IEOpPr_ActionWriteMID0019_h_
#define _IEOpPr_ActionWriteMID0019_h_

#include "ActionData.h"

namespace DevIO { namespace IEOpenProtocol {

		class ActionWriteMID0019 : public ActionData
		{
		public:
			ActionWriteMID0019(Equipment& equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, std::string const& id);
			USHORT failureReason() const { return m_failureReason; };

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			Result subActionWrite0019Completed(Result subActionResult, ActionWriteOneData& subAction);

			DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;
			std::string m_response;

			DEVIO_SRV_OBJECT m_object;
			int m_revision;
			std::string m_batchSize;
			std::string m_id;
		};

}}

#endif

