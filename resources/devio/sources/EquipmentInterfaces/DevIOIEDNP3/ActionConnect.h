//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2021					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _dnp3_ActionConnect_h
#define _dnp3_ActionConnect_h

#include "Interface.h"

namespace DevIO { namespace DNP3IE {

	class ActionConnect : public Action
	{
		public:
			ActionConnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventTimerEquipment& evt);

			Result processEvent(const EventCallbackConnect& event);

			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;

		private:
			bool openDNP3session();
			bool ioCnfg(TMWTARGIO_CONFIG& IOCnfg);
			void initTls(TMWTARGIO_CONFIG& IOCnfg);
	};
}}
#endif // _dnp3_ActionConnect_h
