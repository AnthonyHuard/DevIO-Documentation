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

#ifndef IESintonyActionWriteData_h
#define IESintonyActionWriteData_h

#include "IESintonyActionReadWriteData.h"

//-----------------------------------------------------------------------------
/// @brief Représente une action d'écriture de données
class IESintonyActionWriteData : public IESintonyActionReadWriteData
{
	public:
		IESintonyActionWriteData(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);
		
	private:
		virtual void start(IESintonyEquipment & equipment);
		virtual void process(IESintonyEquipment & equipment, e_DEVIO_Status status);
};

#endif // IESintonyActionWriteData_h
