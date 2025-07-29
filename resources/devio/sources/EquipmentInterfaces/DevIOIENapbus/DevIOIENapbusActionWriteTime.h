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

#ifndef DevIOIENapbusActionWriteTime_h
#define DevIOIENapbusActionWriteTime_h

#include "DevIoKitAutoRequest.h"
#include "DevIOIENapbusAction.h"

//-----------------------------------------------------------------------------
/// @brief Représente une action d'écriture de l'heure équipement
class DevIOIENapbusActionWriteTime : public DevIOIENapbusAction
{
	public:
		DevIOIENapbusActionWriteTime(DevIOAutoRequest<DEVIO_SRV_TIME> timeRequest);

		virtual BOOL active();
		virtual VOID clean();
		virtual VOID start(DevIOIENapbusEquipment & equipment);
		virtual VOID processEvent(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

	private:
		VOID setState(USHORT usState);

		DevIOAutoRequest<DEVIO_SRV_TIME> m_timeRequest;
		BOOL m_active;

		enum
		{
			m_modbusFctWriteDate		= 0x01,
			m_napbusReqWriteDateSize	= 6
		};
};

#endif // DevIOIENapbusActionWriteTime_h
