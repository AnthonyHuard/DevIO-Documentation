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

#ifndef DevIOIEPeraxActionWriteTime_h
#define DevIOIEPeraxActionWriteTime_h

#include "DevIOIEPeraxActionReadWriteData.h"
#include "DevIoKitAutoRequest.h"
#include "DevIOIEPeraxAction.h"

//-----------------------------------------------------------------------------
/// @brief Représente une action d'écriture de l'heure équipement
class DevIOIEPeraxActionWriteTime : public DevIOIEPeraxAction
{
	public:
		DevIOIEPeraxActionWriteTime(DevIOAutoRequest<DEVIO_SRV_TIME> timeRequest);

		virtual BOOL active();
		virtual VOID clean();
		virtual VOID start(DevIOIEPeraxEquipment & equipment);
		virtual VOID processEvent(DevIOIEPeraxEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent);

		static USHORT sendUpdateTimeRequest(DevIOIEPeraxAction& action, DevIOIEPeraxEquipment& equipment, _DEVIO_DAY_TIME_VALUE& dt);

	private:
		VOID setState(USHORT usState);
		std::string traceName() const;

		DevIOAutoRequest<DEVIO_SRV_TIME> m_timeRequest;
		BOOL m_active;

};

#endif // DevIOIEPeraxActionWriteTime_h
