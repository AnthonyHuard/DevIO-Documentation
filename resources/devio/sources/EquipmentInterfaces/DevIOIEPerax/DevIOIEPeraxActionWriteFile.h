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

#ifndef DevIOIEPeraxActionWriteFile_h
#define DevIOIEPeraxActionWriteFile_h

#include "DevIOIEPeraxActionReadWriteFile.h"

//-----------------------------------------------------------------------------
/// @brief Représente une action d'écriture de fichier
class DevIOIEPeraxActionWriteFile : public DevIOIEPeraxActionReadWriteFile
{
	public:
		DevIOIEPeraxActionWriteFile(DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest);
		virtual VOID start(DevIOIEPeraxEquipment & equipment);
		virtual VOID processEvent(DevIOIEPeraxEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent);

	private:
};

#endif // DevIOIEPeraxActionWriteFile_h
