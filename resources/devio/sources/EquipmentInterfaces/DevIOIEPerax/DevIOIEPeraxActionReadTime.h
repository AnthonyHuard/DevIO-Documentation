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

#ifndef DevIOIEPeraxActionReadTime_h
#define DevIOIEPeraxActionReadTime_h

#include "DevIOIEPeraxActionReadWriteData.h"
#include "DevIoKitAutoRequest.h"
#include "DevIOIEPeraxAction.h"

//-----------------------------------------------------------------------------
/// @brief Représente une action de lecture de l'heure équipement
class DevIOIEPeraxActionReadTime : public DevIOIEPeraxAction
{
	public:
		DevIOIEPeraxActionReadTime(DevIOAutoRequest<DEVIO_SRV_TIME> timeRequest);

		virtual BOOL active();
		virtual VOID clean();
		virtual VOID start(DevIOIEPeraxEquipment & equipment);
		virtual VOID processEvent(DevIOIEPeraxEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent);

	private:
		VOID setState(USHORT usState);
		std::string traceName() const;

		DevIOAutoRequest<DEVIO_SRV_TIME> m_timeRequest;
		BOOL m_active;

		enum
		{
			m_modbusFctReadDate		= 0x00,
			m_napbusAnsReadDateSize	= 7
		};
};

#endif // DevIOIEPeraxActionReadTime_h
