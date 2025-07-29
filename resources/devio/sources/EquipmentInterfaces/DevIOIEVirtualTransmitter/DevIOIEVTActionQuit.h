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

#ifndef DevIOIEVTActionQuit_h
#define DevIOIEVTActionQuit_h

#include "DevIOIEVTAction.h"

#include <memory>

namespace DevIO { namespace IEVT {
//-----------------------------------------------------------------------------
/// @brief Représente une action d'arret de l'interface équipement
class DevIOIEVTActionQuit : public DevIOIEVTAction
{
	public:
		DevIOIEVTActionQuit();
		virtual BOOL active();
		virtual VOID start( DevIOIEVTEquipment & equipment );
		virtual VOID processEvent( DevIOIEVTEquipment & equipment );

	private:
		BOOL m_active;
		
		typedef std::auto_ptr<DevIOIEVTAction> PAction;
		PAction m_disconnectAction;
};
}}

#endif // DevIOIEVTActionQuit_h
