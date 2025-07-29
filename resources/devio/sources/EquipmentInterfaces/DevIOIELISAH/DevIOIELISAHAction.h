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

#ifndef DevIOIELISAHAction_h
#define DevIOIELISAHAction_h

//#include <windows.h>	      

extern "C"
{
#include "DevIOKit.h"
}

#include "DevIOKitNonCopiable.h"

class DevIOIELISAHEquipment;
class DevIOIELISAHEventHwnd;

//-----------------------------------------------------------------------------
/// @brief Représente une action abstraite
class DevIOIELISAHAction : private DevIONonCopiable
{
	public:
		virtual ~DevIOIELISAHAction();
		virtual BOOL active() = 0;
		virtual VOID clean( DevIOIELISAHEquipment &, USHORT ) = 0;
		virtual VOID start( DevIOIELISAHEquipment & equipment ) = 0;
		virtual VOID processEvent( DevIOIELISAHEquipment & equipment, DevIOIELISAHEventHwnd & event ) {};
		virtual VOID processEvent( DevIOIELISAHEquipment & equipment ) = 0;

	protected:
		DevIOIELISAHAction();

		ULONG m_RID;
};


#endif // DevIOIELISAHAction_h
