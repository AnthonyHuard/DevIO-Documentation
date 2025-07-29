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

#ifndef _dynasam_ActionReadOneData_h_
#define _dynasam_ActionReadOneData_h_

#include "ActionData.h"

namespace DevIO { namespace DynaSAMIE
{
	class ActionReadFileData;

	class ActionReadOneData : public ActionData
	{
	public:
		ActionReadOneData(Equipment & equipment, DEVIO_SRV_OBJECT & sObject, bool top = false, bool nop = false);
		USHORT failureReason() const { return m_failureReason; };

	protected:
		virtual std::string traceName() const;
		virtual Result start();
		virtual Result processEvent(const EventChannel & evt);
		virtual Result processEvent(const EventTimerEquipment & evt);
		Result subActionReadFileDataCompleted(Result subActionResult, ActionReadFileData & subAction);

		DEVIO_SRV_OBJECT & m_object;
		std::string m_response;
		bool m_top;
		bool m_nop;
	};

} }

#endif
