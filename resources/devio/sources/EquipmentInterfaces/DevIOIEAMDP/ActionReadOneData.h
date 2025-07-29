//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2019					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _amdp_ActionReadOneData_h_
#define _amdp_ActionReadOneData_h_

#include "ActionData.h"
#include "Equipment.h"
#include "EventChannel.h"

namespace DevIO { namespace AMDPIE
{
	class ActionReadOneData : public ActionData
	{
	public:
		ActionReadOneData(Equipment & equipment, DEVIO_SRV_OBJECT & sObject);
		USHORT failureReason() const { return m_failureReason; };

	protected:
		virtual std::string traceName() const;
		virtual Result start();
		virtual Result processEvent(const EventChannel & evt);
		
		DEVIO_SRV_OBJECT & m_object;
	};

} }

#endif