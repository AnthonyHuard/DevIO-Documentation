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

#ifndef DevIOIEPeraxActionReadFile_h
#define DevIOIEPeraxActionReadFile_h

#include "DevIoKitMemory.h"
#include "DevIOIEPeraxActionReadWriteFile.h"
#include <list>

class DevIOIEPeraxReadPlanningDays;
class DevIOIEPeraxReadPlanning;
class DevIOIEPeraxReadPlanningException;
typedef DevIOSharedPtr<DevIOIEPeraxReadPlanning> PDevIOIEPeraxReadPlanning;
typedef DevIOSharedPtr<DevIOIEPeraxReadPlanningException> PDevIOIEPeraxReadPlanningException;

//-----------------------------------------------------------------------------
/// @brief Représente une action de lecture de fichier
class DevIOIEPeraxActionReadFile : public DevIOIEPeraxActionReadWriteFile
{
	public:
		DevIOIEPeraxActionReadFile(DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest);
		virtual VOID start(DevIOIEPeraxEquipment & equipment);
		virtual VOID processEvent(DevIOIEPeraxEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent);

	private:
};

#endif // DevIOIEPeraxActionReadFile_h
