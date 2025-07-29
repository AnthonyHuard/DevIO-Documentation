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

#ifndef _dynasam_ActionWriteFileData_h_
#define _dynasam_ActionWriteFileData_h_

#include "ActionData.h"

namespace DevIO { namespace DynaSAMIE
{

	class ActionWriteFileData : public ActionData
	{
	public:
		ActionWriteFileData(Equipment & equipment, DEVIO_SRV_OBJECT & sObject, size_t descNo, const std::string& command);
		USHORT failureReason() const { return m_failureReason; };

	protected:
		virtual std::string traceName() const;
		virtual Result start();
		virtual Result processEvent(const EventChannel & evt);

		DEVIO_SRV_OBJECT & m_object;
		std::string m_response;
		size_t m_descNo;
		std::string m_command;
		std::string m_data;
		bool m_dataSent;
	};

} }

#endif
