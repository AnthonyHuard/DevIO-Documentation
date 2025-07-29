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

#ifndef DevIOIELISAHActionConnect_h
#define DevIOIELISAHActionConnect_h

#include "DevIOIELISAHAction.h"
#include "DevIOKitAutoRequest.h"

//-----------------------------------------------------------------------------
/// @brief Représente une action de connexion
class DevIOIELISAHActionConnect : public DevIOIELISAHAction
{
	public:
		DevIOIELISAHActionConnect(
			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest,
			USHORT usEquipmentIndex );

		virtual BOOL active();
		virtual VOID clean( DevIOIELISAHEquipment &, USHORT state );
		virtual VOID start( DevIOIELISAHEquipment & equipment );
		virtual VOID processEvent( DevIOIELISAHEquipment & equipment );
		bool EquipementParameters( const std::string &, DevIOIELISAHEquipment & );
	private:
		DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;
		USHORT m_usEquipmentIndex;
		BOOL m_active;

};

#endif // DevIOIELISAHActionConnect_h
