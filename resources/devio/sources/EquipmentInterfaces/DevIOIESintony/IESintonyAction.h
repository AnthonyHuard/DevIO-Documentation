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

#ifndef IESintonyAction_h
#define IESintonyAction_h

#include "DevIoKitNonCopiable.h"
#include "devio.h"

class IESintonyEquipment;

//-----------------------------------------------------------------------------
/// @brief Représente une action abstraite
class IESintonyAction : private DevIONonCopiable
{
	public:
		virtual ~IESintonyAction();
		
		virtual bool active() = 0;
		virtual void clean() = 0;
		virtual void start(IESintonyEquipment & equipment) = 0;
		virtual void process(IESintonyEquipment & equipment, e_DEVIO_Status status) = 0;

	protected:
		IESintonyAction();
};

#endif // IESintonyAction_h
