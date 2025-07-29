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

#ifndef IESintonyActionDisconnect_h
#define IESintonyActionDisconnect_h

#include "IESintonyAction.h"
#include "DevIoKitAutoRequest.h"

//-----------------------------------------------------------------------------
/// @brief Représente une action de déconnection
class IESintonyActionDisconnect : public IESintonyAction
{
	public:
		IESintonyActionDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
		
	private:
		virtual bool active();
		virtual void clean();
		virtual void start(IESintonyEquipment & equipment);
		virtual void process(IESintonyEquipment & equipment, e_DEVIO_Status status);

		bool m_active;
		DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;
};

#endif // IESintonyActionDisconnect_h
