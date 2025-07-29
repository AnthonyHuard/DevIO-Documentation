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

#ifndef DevIOIEVTAction_h
#define DevIOIEVTAction_h

#define INCL_BASE
#include <windows.h>	      

extern "C"
{
#include "DevIOKit.h"
}

#include "DevIOKitNonCopiable.h"

namespace DevIO { namespace IEVT {
class DevIOIEVTEquipment;

//-----------------------------------------------------------------------------
/// @brief Représente une action abstraite
class DevIOIEVTAction : private DevIONonCopiable
{
	public:
		virtual ~DevIOIEVTAction();
		virtual BOOL active() = 0;
		virtual VOID start( DevIOIEVTEquipment & equipment ) = 0;
		virtual VOID processEvent( DevIOIEVTEquipment & equipment ) = 0;

	protected:
		DevIOIEVTAction();

		ULONG m_RID;
};
}}

#endif // DevIOIEVTAction_h
