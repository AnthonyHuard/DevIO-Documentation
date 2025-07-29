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

#ifndef DevIOIEPeraxEvents_h
#define DevIOIEPeraxEvents_h

#define INCL_BASE
#include <windows.h>	      

extern "C"
{
#include "DevIO.h"
#include "DevIOKit.h"
#include "DevIOIEDLLModbus.h"
}

#include "DevIOKitNonCopiable.h"
#include "DevIOKitAutoRequest.h"
#include "DevIOIEPeraxEquipments.h"

//-----------------------------------------------------------------------------
/// @brief Représente un évenement abstrait
class DevIOIEPeraxEvent : private DevIONonCopiable
{
	public:
		virtual ~DevIOIEPeraxEvent();
		virtual VOID clean()
			{}
		virtual VOID process(DevIOIEPeraxEquipments & equipments)
			{}

	protected:
		DevIOIEPeraxEvent();
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement d'arret de l'interface équipement
class DevIOIEPeraxEventQuit : public DevIOIEPeraxEvent
{
	public:
		DevIOIEPeraxEventQuit();
		virtual VOID process(DevIOIEPeraxEquipments & equipments);
};
//-----------------------------------------------------------------------------

/// @brief Représente un évenement en provenance de la couche basse Modbus
class DevIOIEPeraxEventModbus : public DevIOIEPeraxEvent
{
	public:
		DevIOIEPeraxEventModbus(PDEVIOIEDLLSENDRECEIVE psReceive);
		~DevIOIEPeraxEventModbus();

		virtual VOID process(DevIOIEPeraxEquipments & equipments);

	private:
		VOID processIncomingCall(DevIOIEPeraxEquipments & equipments);
		VOID processDisconnection(DevIOIEPeraxEquipments & equipments);

		PDEVIOIEDLLSENDRECEIVE m_pModbusEvent;
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement de connection/déconnection
class DevIOIEPeraxEventConnectDisconnect : public DevIOIEPeraxEvent
{
	public:
		DevIOIEPeraxEventConnectDisconnect(
			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest
			);

		virtual VOID clean();
		virtual VOID process(DevIOIEPeraxEquipments & equipments);

	private:
		DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement générique d'acces aux données
class DevIOIEPeraxEventDataAccess : public DevIOIEPeraxEvent
{
	public:
		virtual VOID process(DevIOIEPeraxEquipments & equipments);

	protected:
		virtual DevIOIEPeraxEquipments::EquipmentIterator findEquipment(
			DevIOIEPeraxEquipments & equipments
			) = 0;

		virtual VOID startAction(DevIOIEPeraxEquipment & equipment) = 0;
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement de lecture/écriture de données
class DevIOIEPeraxEventReadWriteData : public DevIOIEPeraxEventDataAccess
{
	public:
		DevIOIEPeraxEventReadWriteData(
			DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest
			);

		virtual VOID clean();
		virtual DevIOIEPeraxEquipments::EquipmentIterator findEquipment(
			DevIOIEPeraxEquipments & equipments
			);
		virtual VOID startAction(DevIOIEPeraxEquipment & equipment);

	private:
		DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement de lecture/écriture de l'heure équipement
class DevIOIEPeraxEventReadWriteTime : public DevIOIEPeraxEventDataAccess
{
	public:
		DevIOIEPeraxEventReadWriteTime(
			DevIOAutoRequest<DEVIO_SRV_TIME> timeRequest
			);

		virtual VOID clean();
		virtual DevIOIEPeraxEquipments::EquipmentIterator findEquipment(
			DevIOIEPeraxEquipments & equipments
			);
		virtual VOID startAction(DevIOIEPeraxEquipment & equipment);

	private:
		DevIOAutoRequest<DEVIO_SRV_TIME> m_timeRequest;
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement de lecture d'historique
class DevIOIEPeraxEventHistorical : public DevIOIEPeraxEventDataAccess
{
	public:
		DevIOIEPeraxEventHistorical(
			DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest
			);

		virtual VOID clean();
		virtual DevIOIEPeraxEquipments::EquipmentIterator findEquipment(
			DevIOIEPeraxEquipments & equipments
			);
		virtual VOID startAction(DevIOIEPeraxEquipment & equipment);

	private:
		DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;
};


#endif // DevIOIEPeraxEvents_h
