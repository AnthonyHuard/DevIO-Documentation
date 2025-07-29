//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2021					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _dnp3_EventConnect_h
#define _dnp3_EventConnect_h

#include "Event.h"
#include "Interface.h"

namespace DevIO { namespace DNP3IE {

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

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement de callback de connection
	class EventCallbackConnect : public Event
	{
		public:
			EventCallbackConnect(EquipmentId& equipmentId);

		protected:
			virtual void process();

		private:
			EquipmentId m_equipmentId;
	};
}}
#endif



