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

#ifndef DevIOIEVTActionDisconnect_h
#define DevIOIEVTActionDisconnect_h

#include "DevIOIEVTAction.h"
#include "DevIOKitAutoRequest.h"

namespace DevIO { namespace IEVT {
//-----------------------------------------------------------------------------
/// @brief Représente une action de déconnexion
class DevIOIEVTActionDisconnect : public DevIOIEVTAction
{
	public:
		DevIOIEVTActionDisconnect(
			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest,
			USHORT usEquipmentIndex );

		~DevIOIEVTActionDisconnect();

		virtual BOOL active();
		virtual VOID start( DevIOIEVTEquipment & equipment );
		virtual VOID processEvent( DevIOIEVTEquipment & equipment );

	private:
		DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;
		USHORT m_usEquipmentIndex;
		BOOL m_active;

};
}}
#endif // DevIOIEVTActionDisconnect_h
