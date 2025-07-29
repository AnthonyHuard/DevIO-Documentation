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

#ifndef _trsiiie_ActionConnect_h_
#define _trsiiie_ActionConnect_h_

#include "ActionTime.h"
#include "ActionDate.h"
#include "ActionCommutTrsII.h"
#include "ActionIdent.h"
#include "ActionAcces.h"
#include "ActionRef.h"
#include "DevIoKitAutoRequest.h"


namespace DevIO { namespace TrsIIIE
{
	class ActionConnect : public Action
	{
		public:
			typedef DevIOSharedPtr<ActionConnect> Ptr;
			ActionConnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
			ActionConnect(Equipment & equipment);
			
		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);

			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;

			ActionCommutTrsII::Ptr	m_actionCommutTrsII;
			ActionIdent::Ptr		m_actionIdent;
			ActionAcces::Ptr		m_actionAcces;
			ActionReadDateTime::Ptr	m_actionReadDateTime;
			ActionWriteDateTime::Ptr	m_actionWriteDateTime;
			ActionWriteDate::Ptr m_actionWriteDate;
			ActionWriteTime::Ptr m_actionWriteTime;

		private:
			std::string setDateTime();

			bool m_incomingCall;
		
	};

} }

#endif // _trsiiiE_ActionConnect_h_
