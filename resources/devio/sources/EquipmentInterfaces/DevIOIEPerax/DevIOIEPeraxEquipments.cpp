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

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4251 4275)
#endif

#include "DevIOIEPeraxEquipments.h"
#include "DevIOIEPeraxInterface.h"
#include "DevIOIEPeraxEvents.h"
#include "DevIOIEPeraxAction.h"
#include "DevIOCreateThread.h"
#include <iostream>

#include "DevIOKitTrace.h"

extern "C"
{
#include "DevioIEModbusAddress.h"
}

#include <fstream>

//-----------------------------------------------------------------------------
// class DevIOIEPeraxEquipment
//-----------------------------------------------------------------------------

DevIOIEPeraxEquipment::DevIOIEPeraxEquipment(
	PUCHAR pszChannelInterface,
	PUCHAR pszChannelAddress,
	PUCHAR pszEquipmentAddress,
	PUCHAR pszEquipmentCallAddress
	)
	: m_szChannelInterface((PCSTR) pszChannelInterface)
	, m_szChannelAddress((PCSTR) pszChannelAddress)
	, m_szEquipmentAddress((PCSTR) pszEquipmentAddress)
	, m_szEquipmentCallAddress((PCSTR) pszEquipmentCallAddress)
	, m_modbusAddress(0)
	, m_incomingConnection(FALSE)
	, m_connected(FALSE)
	, m_stopping(FALSE)
	, m_handle(0)
	, m_timeout(~0)
	, m_peraxDeviceType(e_Unknown)
	, m_noSignal(FALSE)
	, m_yearOffset(0)
	, m_socket(0)
{
}

DevIOIEPeraxEquipment::~DevIOIEPeraxEquipment()
{
}

bool DevIOIEPeraxEquipment::operator<(const DevIOIEPeraxEquipment & rhs) const
{
	int compare = _stricmp( m_szChannelInterface.c_str(), rhs.m_szChannelInterface.c_str() );
	if ( compare < 0 ) return true;
	if ( compare > 0 ) return false;

	compare = _stricmp( m_szChannelAddress.c_str(), rhs.m_szChannelAddress.c_str() );
	if ( compare < 0 ) return true;
	if ( compare > 0 ) return false;

	compare = _stricmp( m_szEquipmentAddress.c_str(), rhs.m_szEquipmentAddress.c_str() );
/*	if ( compare < 0 ) return true;
	if ( compare > 0 ) return false;

	compare = _stricmp( m_szEquipmentCallAddress.c_str(), rhs.m_szEquipmentCallAddress.c_str() );
*/	if ( compare < 0 ) return true;
	return false;
}
VOID DevIOIEPeraxEquipment::startAction( DevIOIEPeraxAction * pAction)
{
	// Empiler l'action
	m_actionQueue.push(pAction);
	if ( m_actionQueue.size() == 1 )
	{
		// S'il n'y avait pas d'action en cours,
		// commencer l'action que l'on vient d'ajouter
		startNextAction();
	}
}

VOID DevIOIEPeraxEquipment::startNextAction()
{
	while ( !m_actionQueue.empty() )
	{
		DevIOIEPeraxAction * pAction = m_actionQueue.front();
		pAction->traceStart(*this);
		pAction->start(*this);

		if ( pAction->active() )
		{
			// L'action se poursuivra à la réception du prochain évenement
			return;
		}

		pAction->traceEnd(*this);

		// L'action est terminée. Dépiler l'action, et commencer l'action suivante
		m_actionQueue.pop();
		delete pAction;
	}
}

VOID DevIOIEPeraxEquipment::processEvent(PDEVIOIEDLLSENDRECEIVE pModbusEvent)
{
	if ( m_actionQueue.empty() )
	{
		// Reception d'un évenement inattendu
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Unexpected event for equipment");
		return;
	}

	DevIOIEPeraxAction * pAction = m_actionQueue.front();
	pAction->processEvent(*this, pModbusEvent);

	if ( pAction->active() )
	{
		// L'action se poursuivra à la réception du prochain évenement
		return;
	}

	pAction->traceEnd(*this);

	// L'action est terminée. Dépiler l'action
	m_actionQueue.pop();
	delete pAction;

	// Commencer l'action suivante
	startNextAction();
}

BOOL DevIOIEPeraxEquipment::mustBeDeleted() const
{
	return !m_connected && m_actionQueue.empty();
}

VOID DevIOIEPeraxEquipment::incomingConnection(const std::string & equipmentAddress, BOOL isConnected)
{
	// Attention, on change l'identité de l'équipement.
	// L'équipement doit être réenregistrer sous sa nouvelle adresse dans
	// la liste des équipements.
	m_szEquipmentAddress = equipmentAddress;
	m_connected = isConnected;
	m_incomingConnection = TRUE;
}

BOOL DevIOIEPeraxEquipment::incomingConnection() const
{
	return m_incomingConnection;
}

VOID DevIOIEPeraxEquipment::connected(BOOL isConnected)
{
	m_connected = isConnected;

	if ( isConnected )
	{
		m_incomingConnection = FALSE;
	}
}

BOOL DevIOIEPeraxEquipment::connected() const
{
	return m_connected;
}

VOID DevIOIEPeraxEquipment::quit()
{
	m_stopping = TRUE;
}

BOOL DevIOIEPeraxEquipment::stopping() const
{
	return m_stopping;
}

const std::string & DevIOIEPeraxEquipment::channelInterface() const
{
	return m_szChannelInterface;
}

const std::string & DevIOIEPeraxEquipment::channelAddress() const
{
	return m_szChannelAddress;
}

const std::string & DevIOIEPeraxEquipment::equipmentAddress() const
{
	return m_szEquipmentAddress;
}

const std::string & DevIOIEPeraxEquipment::equipmentCallAddress() const
{
	return m_szEquipmentCallAddress;
}

VOID DevIOIEPeraxEquipment::updateEquipmentAddress(PUCHAR pszEquipmentAddress)
{
	m_szEquipmentAddress = (PCSTR) pszEquipmentAddress;
}

BOOL DevIOIEPeraxEquipment::equipmentParameters(PUCHAR pszEquipmentParameters)
{
	// Parameters of equipment 
	m_szEquipmentParameters = (PCSTR) pszEquipmentParameters;
	
	// Obtenir l'adresse modbus de l'équipement =>		Get the address of the equipment modbus

	//Declare temporary device name as string
	std::string strDeviceName;
	//declare object of DevIOParameter to store device type string of device type from devio exploitation
	DevIOParameter peraxDeviceTypeParam =
		DevIOIEPeraxInterface::global()
		.parameters[ DevIOIEPeraxInterface::ParamEquipmentDeviceType ]    //Enum of "-TYPE"
		.in( m_szEquipmentParameters.c_str() );

	//Declare temporary that device name have value or not after option  "-TYPE"
	BOOL bHasName = peraxDeviceTypeParam.getValue(DevIOParameter::vc8ToVc6(strDeviceName));
	// Verify that device type is corrected
	if(strDeviceName == "P400XI")		m_peraxDeviceType = e_P400XI;	//Set strDeviceName = 6  
	else if(strDeviceName == "P200XM")  m_peraxDeviceType = e_P200XM;	//Set strDeviceName = 5
	else if(strDeviceName == "P200V4")  m_peraxDeviceType = e_P200V4;	//Set strDeviceName = 4
	else if(strDeviceName == "P16XT")	m_peraxDeviceType = e_P16XT;	//Set strDeviceName = 1
	else{
		//Error occur , m_peraxDeviceType will be 0 value;
		m_peraxDeviceType = e_Unknown;		//Set strDeviceName = 0
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad Equipment type. No authorize for : %s", strDeviceName.c_str());
		return FALSE;
	}

	DevIOIEPeraxInterface::global()
		.parameters[ DevIOIEPeraxInterface::ParamEquipmentYearOffset ]
		.in( m_szEquipmentParameters.c_str() ).getValue(m_yearOffset);

	DevIOParameter noSigParam =
		DevIOIEPeraxInterface::global()
		.parameters[ DevIOIEPeraxInterface::ParamEquipmentNoSignal ]
		.in( m_szEquipmentParameters.c_str() );

	m_noSignal = noSigParam.isSet();

	DevIOParameter modbusAddressParam =
		DevIOIEPeraxInterface::global()
		.parameters[ DevIOIEPeraxInterface::ParamEquipmentModbusAddress ]
		.in( m_szEquipmentParameters.c_str() );

	if ( !modbusAddressParam.getValue(m_modbusAddress) || m_modbusAddress == MODBUS_ADR_LIAISON_DIFFUSION )
	{
		//DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad equipment modbus address: %u", m_modbusAddress);
		return FALSE;
	}

	return TRUE;
}


//-----------------------------------------------------------------------------
// class DevIOIEPeraxEquipments
//-----------------------------------------------------------------------------
DevIOIEPeraxEquipments::DevIOIEPeraxEquipments()
	: m_stopping(FALSE), m_incomingCallCounter(0)

{
}

DevIOIEPeraxEquipments::~DevIOIEPeraxEquipments()
{
}

volatile DevIOMutex & DevIOIEPeraxEquipments::mutex() volatile
{
	return m_eventQueueMutex;
}

VOID DevIOIEPeraxEquipments::startEventProcessing() volatile
{
	DevIOIEPeraxEquipmentsLocked selfLocked(this);
	m_eventProcessingThread = DevIOCreateThread(0, 0, eventProcessing, selfLocked.get(), 0, 0);
}

VOID DevIOIEPeraxEquipments::stopEventProcessing() volatile
{
	// Envoyer l'évenement d'arret
	pushEvent( new DevIOIEPeraxEventQuit() );

	// Attendre la fin du traitement
	WaitForSingleObject(m_eventProcessingThread, INFINITE);

	CloseHandle(m_eventProcessingThread);

	// Vider la queue des évenements non traités
	DevIOIEPeraxEquipmentsLocked selfLocked(this);
	while ( !selfLocked->m_eventQueue.empty() )
	{
		DevIOIEPeraxEvent * pEvent = selfLocked->m_eventQueue.front();
		selfLocked->m_eventQueue.pop();
		pEvent->clean();
		delete pEvent;
	}
}

VOID DevIOIEPeraxEquipments::pushConnectDisconnectEvent(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest) volatile
{ // Step 4
	if ( connectRequest->usNumberOfEquipment == 0 ) // Not in this condition
	{
		connectRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_CONFIG;
		DevIOScreenMsg(DEVIO_SCR_RED, "\n No equipment to connect or disconnect");
		return;
	}

	pushEvent( new DevIOIEPeraxEventConnectDisconnect(connectRequest) ); // Step 5
}

VOID DevIOIEPeraxEquipments::pushReadWriteDataEvent(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest) volatile
{
	if ( readWriteRequest->usNumberOfData == 0 )
	{
		readWriteRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_CONFIG;
		DevIOScreenMsg(DEVIO_SCR_RED, "\n No data to read or write");
		return;
	}

	pushEvent( new DevIOIEPeraxEventReadWriteData(readWriteRequest) );
}

VOID DevIOIEPeraxEquipments::pushReadWriteTimeEvent(DevIOAutoRequest<DEVIO_SRV_TIME> timeRequest) volatile
{
	pushEvent( new DevIOIEPeraxEventReadWriteTime(timeRequest) );
}

VOID DevIOIEPeraxEquipments::pushHistoricalEvent(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest) volatile
{
	pushEvent( new DevIOIEPeraxEventHistorical(historicalRequest) );
}

VOID DevIOIEPeraxEquipments::pushModbusEvent(PDEVIOIEDLLSENDRECEIVE psReceive) volatile
{
	pushEvent( new DevIOIEPeraxEventModbus(psReceive) );
}

VOID DevIOIEPeraxEquipments::quit()
{
	m_stopping = TRUE;
}

DevIOIEPeraxEquipments::EquipmentIterator DevIOIEPeraxEquipments::find(
	PUCHAR pszChannelInterface,
	PUCHAR pszChannelAddress,
	PUCHAR pszEquipmentAddress,
	PUCHAR pszEquipmentCallAddress
	)
{
	return m_equipments.find( DevIOIEPeraxEquipment(
		pszChannelInterface,
		pszChannelAddress,
		pszEquipmentAddress,
		pszEquipmentCallAddress
		) );
}

DevIOIEPeraxEquipments::GetEquipmentResult DevIOIEPeraxEquipments::get(
	PUCHAR pszChannelInterface,
	PUCHAR pszChannelAddress,
	PUCHAR pszEquipmentAddress,
	PUCHAR pszEquipmentCallAddress
	)
{
	return m_equipments.insert( DevIOIEPeraxEquipment(
		pszChannelInterface,
		pszChannelAddress,
		pszEquipmentAddress,
		pszEquipmentCallAddress
		) );
}

DevIOIEPeraxEquipments::GetEquipmentResult DevIOIEPeraxEquipments::get(
	const DevIOIEPeraxEquipment & equipment
	)
{
	return m_equipments.insert(equipment);
}

DevIOIEPeraxEquipments::EquipmentIterator DevIOIEPeraxEquipments::erase(EquipmentIterator equipmentIterator)
{
	return m_equipments.erase(equipmentIterator);
}

DevIOIEPeraxEquipments::EquipmentIterator DevIOIEPeraxEquipments::begin()
{
	return m_equipments.begin();
}

DevIOIEPeraxEquipments::EquipmentIterator DevIOIEPeraxEquipments::end()
{
	return m_equipments.end();
}

int DevIOIEPeraxEquipments::incomingCallCounter()
{
	return ++m_incomingCallCounter;
}

VOID DevIOIEPeraxEquipments::pushEvent(DevIOIEPeraxEvent * pEvent) volatile // Step 6
{
	DevIOIEPeraxEquipmentsLocked selfLocked(this); // Step 7 ...... Object DevIOScopedLockPtr

	// Empiler l'évenement
	selfLocked->m_eventQueue.push(pEvent);   // m_eventQueue member of class DevIOIEPeraxEquipment

	// Signaler l'évenement
	m_eventQueueSemaphore.signal(); // Step 9

}

DevIOIEPeraxEvent * DevIOIEPeraxEquipments::pullEvent() volatile
{
	// Attendre qu'un evenement soit signalé
	m_eventQueueSemaphore.wait();

	DevIOIEPeraxEquipmentsLocked selfLocked(this);

	// Dépiler l'évenement
	DevIOIEPeraxEvent * pEvent = selfLocked->m_eventQueue.front();
	selfLocked->m_eventQueue.pop();

	return pEvent;
}

DWORD WINAPI DevIOIEPeraxEquipments::eventProcessing(LPVOID lpParameter)
{
	DevIOIEPeraxEquipments & equipments = *reinterpret_cast<DevIOIEPeraxEquipments *>(lpParameter);

	do
	{
		// Dépiler l'évenement
		DevIOIEPeraxEvent * pEvent = equipments.pullEvent();

		// Traiter l'évenemen
		try
		{
			pEvent->process(equipments);
		}
		catch ( Error & e )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n %s") % e;
			pEvent->clean();
		}

		delete pEvent;
	}
	while ( !equipments.m_stopping || !equipments.m_equipments.empty() );

	return 0;
}
