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

#ifndef _TBoxie_EventConnect_h
#define _TBoxie_EventConnect_h

#include "TBoxIE/Event.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace TBoxIE
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement de connection/déconnection
	class EventConnectDisconnect : public Event
	{
		protected:
			EventConnectDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
			virtual void clean();

			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;
	};

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement de connection en mode esclave MODBUS
	class EventSlaveCnx : public EventConnectDisconnect
	{
		public:
			EventSlaveCnx(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
			
		protected:
			virtual void process();
	};
	class EventSlaveDcnx: public EventConnectDisconnect
	{
		public:
			EventSlaveDcnx(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
			
		protected:
			virtual void process();
	};
	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement de connection
	class EventConnect : public EventConnectDisconnect
	{
		public:
			EventConnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
			
		protected:
			virtual void process();
	};

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement de déconnection
	class EventDisconnect : public EventConnectDisconnect
	{
		public:
			EventDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
			
		protected:
			virtual void process();
	};

} }

#endif // _TBoxie_EventConnect_h
