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

#ifndef IESintonyEvents_h
#define IESintonyEvents_h

#include "DevIoKitNonCopiable.h"
#include "DevIoKitAutoRequest.h"
#include "DevIoKitTime.h"
#include "IESintonyEquipmentId.h"

class IESintonyEquipments;
class IESintonyEquipment;

//-----------------------------------------------------------------------------
/// @brief Représente un évenement abstrait
class IESintonyEvent : private DevIONonCopiable
{
	public:
		virtual ~IESintonyEvent()
			{}
		virtual void clean()
			{}
		virtual void process(IESintonyEquipments & equipments)
			{}

	protected:
		IESintonyEvent()
			{}
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement d'arret de l'interface équipement
class IESintonyEventQuit : public IESintonyEvent
{
	private:
		virtual void process(IESintonyEquipments & equipments);
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement en provenance du canal
class IESintonyEventChannel : public IESintonyEvent
{
	public:
		IESintonyEventChannel(DevIOAutoRequest<DEVIO_SRV_SEND> channelData);
		
		bool isDisconnection() const;
		bool isError() const;
		bool isOk() const;
		
		DevIOAutoRequest<DEVIO_SRV_SEND> data;
	
	private:
		virtual void process(IESintonyEquipments & equipments);
		void trace();
		static const char * channelStatusToText(USHORT channelStatus);
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement en provenance d'un timer
class IESintonyEventTimer : public IESintonyEvent, public DevIOTimerEvent
{
	public:
		IESintonyEventTimer(IESintonyEquipmentId aEquipmentId, const DevIOTimerEvent & timerEvent);
		
		IESintonyEquipmentId equipmentId;
		
	private:
		virtual void process(IESintonyEquipments & equipments);
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement de connection/déconnection
class IESintonyEventConnectDisconnect : public IESintonyEvent
{
	public:
		virtual void clean();

	protected:
		IESintonyEventConnectDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
		
		DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement de connection
class IESintonyEventConnect : public IESintonyEventConnectDisconnect
{
	public:
		IESintonyEventConnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
		
	private:
		virtual void process(IESintonyEquipments & equipments);
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement de déconnection
class IESintonyEventDisconnect : public IESintonyEventConnectDisconnect
{
	public:
		IESintonyEventDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
		
	private:
		virtual void process(IESintonyEquipments & equipments);
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement de lecture/écriture de données
class IESintonyEventReadWriteData : public IESintonyEvent
{
	protected:
		IESintonyEventReadWriteData(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);
		
		DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;
	
	private:
		virtual void process(IESintonyEquipments & equipments);
		virtual void startAction(IESintonyEquipment & equipment) = 0;
		void clean();
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement de lecture de données
class IESintonyEventReadData : public IESintonyEventReadWriteData
{
	public:
		IESintonyEventReadData(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);
		
		virtual void startAction(IESintonyEquipment & equipment);
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement d'écriture de données
class IESintonyEventWriteData : public IESintonyEventReadWriteData
{
	public:
		IESintonyEventWriteData(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);
		
		virtual void startAction(IESintonyEquipment & equipment);
};

#endif // IESintonyEvents_h
