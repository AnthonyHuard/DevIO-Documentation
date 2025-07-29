//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2018					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _amdp_ActionWriteOneData_h_
#define _amdp_ActionWriteOneData_h_

#include "ActionData.h"
#include "EventChannel.h"

namespace DevIO { namespace AMDPIE
{
	class ActionWriteOneData : public ActionData
	{
		public:
			ActionWriteOneData(Equipment & equipment, const std::string& blocAddress, DEVIO_SRV_OBJECT & sObject, bool isOk = false);
			USHORT failureReason() const { return m_failureReason; };
			
		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventChannel & evt);

		private:
			Action::Result sendMessage(size_t amdpNO);
			Action::Result sendACK(const std::string& topicName, const std::string& qos, const std::string& msgid, const std::string& reqid, Action::Result res);

			void setDataState(USHORT usState);
			
			DEVIO_SRV_OBJECT & m_object;
			std::string m_blocAddress;
			bool m_isOk;
			
	};
} }

#endif