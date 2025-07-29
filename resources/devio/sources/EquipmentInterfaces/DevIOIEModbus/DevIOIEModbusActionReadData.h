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

#ifndef DevIOIEModbusActionReadData_h
#define DevIOIEModbusActionReadData_h

#include "DevIOIEModbusActionReadWriteData.h"
//#include "DevIOIEModbusPduValue.h"

//-----------------------------------------------------------------------------
/// @brief Représente une action de lecture de données
class DevIOIEModbusActionReadData : public DevIOIEModbusActionReadWriteData
{
	public:
		virtual std::string getName() const { return "DevIOIEModbusActionReadData"; }
		DevIOIEModbusActionReadData(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);
		virtual VOID start(DevIOIEModbusEquipment & equipment);
		virtual VOID processEvent(DevIOIEModbusEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent);
};

#endif // DevIOIEModbusActionReadData_h
