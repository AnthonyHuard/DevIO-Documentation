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

#ifndef DevIOIEVTActionIncomingCall_h
#define DevIOIEVTActionIncomingCall_h

#include "DevIOIEVTAction.h"

namespace DevIO { namespace IEVT {
//-----------------------------------------------------------------------------
/// @brief Représente une action d'appel entrant
class DevIOIEVTActionIncomingCall : public DevIOIEVTAction
{
	public:
		DevIOIEVTActionIncomingCall();
		virtual BOOL active();
		virtual VOID start( DevIOIEVTEquipment & equipment );
		virtual VOID processEvent( DevIOIEVTEquipment & equipment );

	private:
		BOOL		m_active;
		USHORT		m_tickCount;

};
}}
#endif // DevIOIEVTActionIncomingCall_h
