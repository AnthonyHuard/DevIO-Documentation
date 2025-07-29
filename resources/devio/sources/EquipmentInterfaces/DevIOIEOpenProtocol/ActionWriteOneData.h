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

#ifndef _IEOpPr_ActionWriteOneData_h_
#define _IEOpPr_ActionWriteOneData_h_

#include "ActionData.h"

namespace DevIO { namespace IEOpenProtocol
{
	class ActionWriteData;
	class ActionWriteOneData : public ActionData
	{
	public:
		ActionWriteOneData(Equipment & equipment, DEVIO_SRV_OBJECT & sObject, std::string const& parameters = std::string());
		USHORT failureReason() const { return m_failureReason; }
		std::string m_response;

	protected:
		virtual std::string traceName() const;
		virtual Result start();
		virtual Result processEvent(const EventChannel & evt);

		DEVIO_SRV_OBJECT & m_object;
		std::string m_midCodeResponse;
		USHORT m_MsgPart;
		std::string m_midCode;
		std::string m_parameters;
	};

} }

#endif
