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

#ifndef DevIOIENapbusEvents_h
#define DevIOIENapbusEvents_h

#define INCL_BASE
#include <windows.h>	      

#include "DevIO.h"
#include "DevIOKit.h"
#include "DevIoKitParameter.h"
#include "DevIoKitAutoRequest.h"
#include "DevIoKitTime.h"
#include "DevIOIENapbusSendReceive.h"
#include "DevIOIENapbusEquipments.h"
#include "DevIOIENapbusChannelId.h"

//-----------------------------------------------------------------------------
/// @brief Représente un évenement abstrait
class DevIOIENapbusEvent : private DevIONonCopiable
{
	public:
		virtual ~DevIOIENapbusEvent();
		virtual VOID clean()
			{}
		virtual VOID process(DevIOIENapbusEquipments & equipments)
			{}

	protected:
		DevIOIENapbusEvent();
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement d'arret de l'interface équipement
class DevIOIENapbusEventQuit : public DevIOIENapbusEvent
{
	public:
		DevIOIENapbusEventQuit();
		virtual VOID process(DevIOIENapbusEquipments & equipments);
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement en provenance de la couche basse Modbus
class DevIOIENapbusEventModbus : public DevIOIENapbusEvent
{
	public:
		DevIOIENapbusEventModbus(PDevIOIENapbusSendReceive psReceive);
		~DevIOIENapbusEventModbus();

		virtual VOID process(DevIOIENapbusEquipments & equipments);

	private:
		VOID processIncomingCall(DevIOIENapbusEquipments & equipments);

		PDevIOIENapbusSendReceive m_pModbusEvent;
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement en provenance du canal
class DevIOIENapbusEventChannel : public DevIOIENapbusEvent
{
	public:
		DevIOIENapbusEventChannel(DevIOAutoRequest<DEVIO_SRV_SEND> channelData);

		bool isOk() const;
		bool isIncomingCall() const;
		bool isDisconnection() const;
		bool isError() const;

		static const char * statusToText(USHORT status);
		
		const DevIOAutoRequest<DEVIO_SRV_SEND> data;

	private:
		virtual VOID process(DevIOIENapbusEquipments & equipments);

		void trace();
		bool closeChannel();
		void disconnectAllChannelEquipments(DevIOIENapbusEquipments & equipments);
		void createIncomingCallEquipment(DevIOIENapbusEquipments & equipments);
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement en provenance d'un timer
class DevIOIENapbusEventTimer : public DevIOIENapbusEvent, public DevIOTimerEvent
{
	public:
		DevIOIENapbusEventTimer(const DevIOIENapbusChannelId & aChannelId, const DevIOTimerEvent & timerEvent);

		const DevIOIENapbusChannelId channelId;

	private:
		virtual VOID process(DevIOIENapbusEquipments & equipments);
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement de connection/déconnection
class DevIOIENapbusEventConnectDisconnect : public DevIOIENapbusEvent
{
	public:
		DevIOIENapbusEventConnectDisconnect(
			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest
			);

		virtual VOID clean();
		virtual VOID process(DevIOIENapbusEquipments & equipments);

	private:
		DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement générique d'acces aux données
class DevIOIENapbusEventDataAccess : public DevIOIENapbusEvent
{
	public:
		virtual VOID process(DevIOIENapbusEquipments & equipments);

	protected:
		virtual DevIOIENapbusEquipments::EquipmentIterator findEquipment(
			DevIOIENapbusEquipments & equipments
			) = 0;

		virtual VOID startAction(DevIOIENapbusEquipment & equipment) = 0;
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement de lecture/écriture de données
class DevIOIENapbusEventReadWriteData : public DevIOIENapbusEventDataAccess
{
	public:
		DevIOIENapbusEventReadWriteData(
			DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest
			);

		virtual VOID clean();
		virtual DevIOIENapbusEquipments::EquipmentIterator findEquipment(
			DevIOIENapbusEquipments & equipments
			);
		virtual VOID startAction(DevIOIENapbusEquipment & equipment);

	private:
		VOID setState(USHORT usState);

		DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement de lecture/écriture de l'heure équipement
class DevIOIENapbusEventReadWriteTime : public DevIOIENapbusEventDataAccess
{
	public:
		DevIOIENapbusEventReadWriteTime(
			DevIOAutoRequest<DEVIO_SRV_TIME> timeRequest
			);

		virtual VOID clean();
		virtual DevIOIENapbusEquipments::EquipmentIterator findEquipment(
			DevIOIENapbusEquipments & equipments
			);
		virtual VOID startAction(DevIOIENapbusEquipment & equipment);

	private:
		DevIOAutoRequest<DEVIO_SRV_TIME> m_timeRequest;
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement de lecture d'historique
class DevIOIENapbusEventHistorical : public DevIOIENapbusEventDataAccess
{
	public:
		DevIOIENapbusEventHistorical(
			DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest
			);

		virtual VOID clean();
		virtual DevIOIENapbusEquipments::EquipmentIterator findEquipment(
			DevIOIENapbusEquipments & equipments
			);
		virtual VOID startAction(DevIOIENapbusEquipment & equipment);

	private:
		DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement de lecture/écriture de fichier
class DevIOIENapbusEventReadWriteFile : public DevIOIENapbusEventDataAccess
{
	public:
		DevIOIENapbusEventReadWriteFile(
			DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest
			);

		virtual VOID clean();
		virtual DevIOIENapbusEquipments::EquipmentIterator findEquipment(
			DevIOIENapbusEquipments & equipments
			);
		virtual VOID startAction(DevIOIENapbusEquipment & equipment);

	private:
		DevIOAutoRequest<DEVIO_SRV_FILE> m_fileRequest;
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement d'auto-découverte
class DevIOIENapbusEventDiscovery : public DevIOIENapbusEventDataAccess
{
	public:
		DevIOIENapbusEventDiscovery(
			DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest
			);

		virtual VOID clean();
		virtual DevIOIENapbusEquipments::EquipmentIterator findEquipment(
			DevIOIENapbusEquipments & equipments
			);
		virtual VOID startAction(DevIOIENapbusEquipment & equipment);

	private:
		DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> m_discoveryRequest;
};

#endif // DevIOIENapbusEvents_h
