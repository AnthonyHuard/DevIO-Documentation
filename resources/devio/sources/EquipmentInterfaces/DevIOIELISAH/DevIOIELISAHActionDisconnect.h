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

#ifndef DevIOIELISAHActionDisconnect_h
#define DevIOIELISAHActionDisconnect_h

#include "DevIOIELISAHAction.h"
#include "DevIOKitAutoRequest.h"

//-----------------------------------------------------------------------------
/// @brief Représente une action de déconnexion
class DevIOIELISAHActionDisconnect : public DevIOIELISAHAction
{
	public:
		DevIOIELISAHActionDisconnect(
			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest,
			USHORT usEquipmentIndex );

		virtual BOOL active();
		virtual VOID clean( DevIOIELISAHEquipment &, USHORT );
		virtual VOID start(DevIOIELISAHEquipment & equipment);
		virtual VOID processEvent( DevIOIELISAHEquipment & equipment );

	private:
		DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;
		USHORT m_usEquipmentIndex;
		BOOL m_active;

};

#endif // DevIOIELISAHActionDisconnect_h
