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

#ifndef DevIOIELISAHActionQuit_h
#define DevIOIELISAHActionQuit_h

#include "DevIOIELISAHAction.h"

#include <memory>


//-----------------------------------------------------------------------------
/// @brief Représente une action d'arret de l'interface équipement
class DevIOIELISAHActionQuit : public DevIOIELISAHAction
{
	public:
		DevIOIELISAHActionQuit();
		virtual BOOL active();
		virtual VOID clean( DevIOIELISAHEquipment &, USHORT );
		virtual VOID start( DevIOIELISAHEquipment & equipment );
		virtual VOID processEvent( DevIOIELISAHEquipment & equipment );

	private:
		BOOL m_active;
		
		typedef std::auto_ptr<DevIOIELISAHAction> PAction;
		PAction m_disconnectAction;
};

#endif // DevIOIELISAHActionQuit_h
