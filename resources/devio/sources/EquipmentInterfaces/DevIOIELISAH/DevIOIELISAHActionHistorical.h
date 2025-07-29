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

#ifndef DevIOIELISAHActionHistorical_h
#define DevIOIELISAHActionHistorical_h

#include "DevIoKitAutoRequest.h"
#include "DevIOIELISAHAction.h"
#include "DevIOIELISAHEvents.h"

#include "vector"
#include "map"

//-----------------------------------------------------------------------------
/// @brief Représente une action de lecture d'historique
class DevIOIELISAHActionHistorical : public DevIOIELISAHAction
{
	public:
		DevIOIELISAHActionHistorical(
			DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest,
			BOOL getOnlyRecordStruct = FALSE );

		~DevIOIELISAHActionHistorical();

		virtual BOOL active();
		virtual VOID clean( DevIOIELISAHEquipment &, USHORT );
		virtual VOID start( DevIOIELISAHEquipment & equipment );
		virtual VOID processEvent( DevIOIELISAHEquipment & equipment );
		virtual VOID processEvent( DevIOIELISAHEquipment & equipment, DevIOIELISAHEventHwnd & event );

		VOID readFile( DevIOIELISAHEquipment & equipment );
	protected:
		DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;

	private:
		VOID setState( USHORT usState );
		BOOL m_active;			
		HANDLE m_historicalHandle;
				
		typedef std::map<std::string, int> MapAddressHisto;
		MapAddressHisto m_addressHisto;

};

#endif // DevIOIELISAHActionHistorical_h
