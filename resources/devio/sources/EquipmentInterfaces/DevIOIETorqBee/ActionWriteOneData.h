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

#ifndef _hs_technik_ActionWriteOneData_h_
#define _hs_technik_ActionWriteOneData_h_

#include "ActionHSTechnik.h"

namespace DevIO { namespace HSTechnikIE
{
	class ActionWriteOneData : public ActionHSTechnik
	{
		public:
			ActionWriteOneData(Equipment & equipment, DEVIO_SRV_OBJECT & sObject);
			USHORT failureReason() const { return m_failureReason; };

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventChannel & evt);
			virtual Result processEvent(const EventTimerEquipment& evt);

			DEVIO_SRV_OBJECT & m_object;
			std::string m_response;
			std::string m_telegramId;
			USHORT m_telegramNumber;
	};

}}

#endif
