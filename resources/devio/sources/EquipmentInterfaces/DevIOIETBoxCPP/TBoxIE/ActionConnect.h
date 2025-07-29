//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _TBoxie_ActionConnect_h_
#define _TBoxie_ActionConnect_h_

#include "TBoxIE/Action.h"
#include "DevIoKitAutoRequest.h"
#include "DevIOKitThreads.h"

namespace DevIO { namespace TBoxIE
{


	class ActionConnect : public Action
	{
		public:
		//Enumeration of station Identitication
			enum ConnectState {
				e_WaitingGetInfo,
				e_WaitingLogon
			};
		
			ActionConnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);
			virtual Result processEvent(const EventEndFunction & event);

			DWORD processingTCommLogon2(LPVOID unused);
			volatile DevIO::kit::Thread m_TCommLogon2Thread;
			HANDLE hFileInUse;
			
			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;
			ConnectState m_state; // Current state of connection
	
	};
	class ActionSlaveCnx : public Action
	{
		public:
			ActionSlaveCnx(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);
			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;
	};
	class ActionSlaveIncomingCall : public Action
	{
		public:
			ActionSlaveIncomingCall(Equipment & equipment,std::string achannelInterface);
		protected:
			virtual std::string traceName() const;
			virtual Result start();
			std::string m_channelInterface;
	};

} }

#endif // _TBoxie_ActionConnect_h_
