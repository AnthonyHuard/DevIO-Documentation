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

#ifndef DevIOIELISAHEvents_h
#define DevIOIELISAHEvents_h

//#include <windows.h>	      

extern "C"
{
#include "DevIOKit.h"
}

#include "DevIOKitNonCopiable.h"
#include "DevIOKitAutoRequest.h"

#include "DevIOIELISAHEquipments.h"


//-----------------------------------------------------------------------------
/// @brief Représente un évenement abstrait
class DevIOIELISAHEvent : private DevIONonCopiable
{
	public:
		virtual ~DevIOIELISAHEvent();
		virtual VOID clean()
			{}
		virtual VOID process( DevIOIELISAHEquipments & equipments )
			{}

	protected:
		DevIOIELISAHEvent();
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement d'arret de l'interface équipement
class DevIOIELISAHEventQuit : public DevIOIELISAHEvent
{
	public:
		DevIOIELISAHEventQuit();
		virtual VOID process( DevIOIELISAHEquipments & equipments );
};
//-----------------------------------------------------------------------------
/// @brief Représente un évenement de connection/déconnection
class DevIOIELISAHEventConnectDisconnect : public DevIOIELISAHEvent
{
	public:
		DevIOIELISAHEventConnectDisconnect(
			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest );

		virtual VOID clean();
		virtual VOID process( DevIOIELISAHEquipments & equipments );

	private:
		DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;
};
//-----------------------------------------------------------------------------
/// @brief Représente un évenement générique d'acces aux données
class DevIOIELISAHEventDataAccess : public DevIOIELISAHEvent
{
	public:
		virtual VOID process( DevIOIELISAHEquipments & equipments );

	protected:
		virtual DevIOIELISAHEquipments::EquipmentIterator findEquipment(
			DevIOIELISAHEquipments & equipments
			) = 0;

		virtual VOID startAction( DevIOIELISAHEquipment & equipment ) = 0;
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement de lecture d'historique
class DevIOIELISAHEventHistorical : public DevIOIELISAHEventDataAccess
{
	public:
		DevIOIELISAHEventHistorical(
			DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest );

		virtual VOID clean();
		virtual DevIOIELISAHEquipments::EquipmentIterator findEquipment(
			DevIOIELISAHEquipments & equipments );

		virtual VOID startAction( DevIOIELISAHEquipment & equipment );

	private:
		DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement générique d'évenement hwnd
class DevIOIELISAHEventHwnd : public DevIOIELISAHEvent
{
	public:
		DevIOIELISAHEventHwnd(HWND hwnd,UINT message,WPARAM wParam,LPARAM lParam);

		virtual VOID process( DevIOIELISAHEquipments & equipments );
		
		UINT getMessage(){ return m_message; }
		LPARAM getParam(){ return m_wParam; }
	private:
		HWND m_hwnd;
		UINT m_message;
		WPARAM m_wParam;
		LPARAM m_lParam;
};

#endif // DevIOIELISAHEvents_h
