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

#ifndef DevIOIEVTActionReadData_h
#define DevIOIEVTActionReadData_h

#include "DevIOKitAutoRequest.h"

#include "DevIOIEVTAction.h"

//#include "DevIOIEPeraxActionReadWriteData.h"
//#include "DevIOIEPeraxActionConnect.h"

namespace DevIO { namespace IEVT {
//-----------------------------------------------------------------------------
/// @brief Représente une action de lecture de données
class DevIOIEVTActionReadData : public DevIOIEVTAction
{
	public:
		DevIOIEVTActionReadData( DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest );
		virtual BOOL active();
		virtual VOID clean();
		virtual VOID start( DevIOIEVTEquipment & equipment );
		virtual VOID processEvent( DevIOIEVTEquipment & equipment );
		void setAllDataState(USHORT usState);

	protected:
		DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;

	private:
		BOOL m_active;
};
}}

#endif
