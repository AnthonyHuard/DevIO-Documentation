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

#ifndef DevIOIEModbusEvents_h
#define DevIOIEModbusEvents_h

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
#include "DevIOIEModbusEquipments.h"

//-----------------------------------------------------------------------------
/// @brief Représente un évenement abstrait
class DevIOIEModbusEvent : private DevIONonCopiable
{
	public:
		virtual ~DevIOIEModbusEvent();
		virtual VOID clean()
			{}
		virtual VOID process(DevIOIEModbusEquipments & equipments)
			{}

	protected:
		DevIOIEModbusEvent();
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement d'arret de l'interface équipement
class DevIOIEModbusEventQuit : public DevIOIEModbusEvent
{
	public:
		DevIOIEModbusEventQuit();
		virtual VOID process(DevIOIEModbusEquipments & equipments);
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement en provenance du timer equipements
class DevIOIEModbusEventTimer : public DevIOIEModbusEvent
{
	public:
		virtual VOID process(DevIOIEModbusEquipments & equipments);

	private:
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement en provenance de la couche basse Modbus
class DevIOIEModbusEventModbus : public DevIOIEModbusEvent
{
	public:
		DevIOIEModbusEventModbus(PDEVIOIEDLLSENDRECEIVE psReceive);
		~DevIOIEModbusEventModbus();

		virtual VOID process(DevIOIEModbusEquipments & equipments);

	private:
		VOID processIncomingCall(DevIOIEModbusEquipments & equipments);
		VOID processDisconnection(DevIOIEModbusEquipments & equipments);

		PDEVIOIEDLLSENDRECEIVE m_pModbusEvent;
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement de connection/déconnection
class DevIOIEModbusEventConnectDisconnect : public DevIOIEModbusEvent
{
	public:
		DevIOIEModbusEventConnectDisconnect(
			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest
			);

		virtual VOID clean();
		virtual VOID process(DevIOIEModbusEquipments & equipments);

	private:
		DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement générique d'acces aux données
class DevIOIEModbusEventDataAccess : public DevIOIEModbusEvent
{
	public:
		virtual VOID process(DevIOIEModbusEquipments & equipments);

	protected:
		virtual DevIOIEModbusEquipments::EquipmentIterator findEquipment(
			DevIOIEModbusEquipments & equipments
			) = 0;

		virtual VOID startAction(DevIOIEModbusEquipment & equipment) = 0;
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement de lecture/écriture de données
class DevIOIEModbusEventReadWriteData : public DevIOIEModbusEventDataAccess
{
	public:
		DevIOIEModbusEventReadWriteData(
			DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest
			);

		virtual VOID clean();
		virtual DevIOIEModbusEquipments::EquipmentIterator findEquipment(
			DevIOIEModbusEquipments & equipments
			);
		virtual VOID startAction(DevIOIEModbusEquipment & equipment);

	private:
		DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement de lecture d'historiques
class DevIOIEModbusEventHistorical : public DevIOIEModbusEvent
{
	public:
		DevIOIEModbusEventHistorical(
			DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest
			);

		virtual VOID clean();
		virtual VOID process(DevIOIEModbusEquipments & equipments);
		virtual DevIOIEModbusEquipments::EquipmentIterator findEquipment(
			DevIOIEModbusEquipments & equipments
			);
		virtual VOID startAction(DevIOIEModbusEquipment & equipment);

	private:
		DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement de transfert ftp
class DevIOIEModbusEventFtpTransfer : public DevIOIEModbusEvent
{
	public:
		DevIOIEModbusEventFtpTransfer(
			DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest,
			CURLcode result
			);

		virtual VOID clean();
		virtual VOID process(DevIOIEModbusEquipments & equipments);
		virtual DevIOIEModbusEquipments::EquipmentIterator findEquipment(
			DevIOIEModbusEquipments & equipments
			);
		virtual VOID startAction(DevIOIEModbusEquipment & equipment);

	private:
		DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;
		CURLcode m_result;
};

#endif // DevIOIEModbusEvents_h
