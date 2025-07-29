//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _focas_ActionDisconnect_h_
#define _focas_ActionDisconnect_h_

#include "ActionFocas.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace Focas
{

	class ActionDisconnect : public ActionFocas
	{
		public:
			ActionDisconnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
			ActionDisconnect(Equipment & equipment);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventTimerEquipment & event);
			virtual Result processEvent(const EventFocas & event);

			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;

			class DisconnectJob : public ActionFocas::Job {
			public:
				DisconnectJob(const std::string &m, unsigned short h, DWORD ta, bool u);
				void process(ActionFocas::Job::Ptr self);

				unsigned short handle;
				bool unsolicited;
			};
	};

} }

#endif // _focas_ActionDisconnect_h_
