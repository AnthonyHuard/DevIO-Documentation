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

#ifndef _focas_ActionConnect_h_
#define _focas_ActionConnect_h_

#include "ActionFocas.h"
#include <DevIoKitAutoRequest.h>


namespace DevIO { namespace Focas
{
	class ActionConnect : public ActionFocas
	{
		public:
			ActionConnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventTimerEquipment & event);
			virtual Result processEvent(const EventFocas & event);

			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;

			class ConnectJob : public ActionFocas::Job {
			public:
				ConnectJob(const std::string &m, const std::string &a, unsigned short p, long t, bool u, HWND hw, short n);
				void process(ActionFocas::Job::Ptr self);

				std::string address;
				unsigned short port;
				long timeout;
				bool unsolicited;
				short number;
				HWND hwnd;
				short bill;
				short macro_type;
				unsigned short cnc_type;
				short axis_count;
				short controlled_axis_count;
				short max_spindles;
				short controlled_spindles;
				bool iseries;
                char model;
 				unsigned short handle;
			};
	};

} }

#endif // _focas_ActionConnect_h_
