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

#ifndef DevIOIEPeraxActionReadData_h
#define DevIOIEPeraxActionReadData_h

#include "DevIOKitAutoRequest.h"
#include "DevIOIEPeraxActionReadWriteData.h"
#include "DevIOIEPeraxActionConnect.h"

//-----------------------------------------------------------------------------
/// @brief Représente une action de lecture de données
class DevIOIEPeraxActionReadData : public DevIOIEPeraxActionReadWriteData
{
	public:
		DevIOIEPeraxActionReadData(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);
		virtual VOID start(DevIOIEPeraxEquipment & equipment);
		virtual VOID processEvent(DevIOIEPeraxEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent);
		DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;

	private:
		std::string traceName() const;
};

#endif // DevIOIEPeraxActionReadData_h
