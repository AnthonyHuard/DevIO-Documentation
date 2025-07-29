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
   #pragma warning( disable : 4786 4275 4251 )
#endif

#include "DevIOIEModbusEquipments.h"
#include "DevIOIEModbusInterface.h"
#include "DevIOIEModbusEvents.h"
#include "DevIOIEModbusAction.h"
#include "DevIOCreateThread.h"
#include "DevIOKitScrambleText.h"
#include "DevIOKitTrace.h"

extern "C"
{
#include "DevioIEModbusAddress.h"
}

#include <curl/curl.h>


#include <fstream>
#include <sstream>

//-----------------------------------------------------------------------------
// class DevIOIEModbusEquipment
//-----------------------------------------------------------------------------

DevIOIEModbusEquipment::DevIOIEModbusEquipment(
	PUCHAR pszChannelInterface,
	PUCHAR pszChannelAddress,
	PUCHAR pszEquipmentAddress,
	PUCHAR pszEquipmentCallAddress
	)
	: m_id((PCSTR)pszChannelAddress, (PCSTR)pszEquipmentCallAddress, (PCSTR)pszChannelInterface, (PCSTR)pszEquipmentAddress)
	, m_modbusAddress(0)
	, m_modbusFrameSize(MODBUS_RTU_LEN_MAX_PDU)
	, m_extendedFrameSupported(FALSE)
	, m_extendedFrameIndex(1)
	, m_incomingConnection(FALSE)
	, m_connected(FALSE)
	, m_stopping(FALSE)
	, m_currentRID(1)
	, m_handle(0)
	, m_timeout(~0)
	, m_FTPok(false)
	, m_actionList( DevIOIEModbusInterface::global().isMultiAction() )
	, m_nbHistoInSession(0)
	, m_wantToDisconnect(FALSE)
	, m_baseOne(FALSE)
	, m_noDisconnectOnError(FALSE)
	, m_socket(0)
{
	m_FTPAddressIpV4[0] = 0;
	m_FTPAddressIpV4[1] = 0;
	m_FTPAddressIpV4[2] = 0;
	m_FTPAddressIpV4[3] = 0;
	m_FTPNetMask = 32;
}

DevIOIEModbusEquipment::DevIOIEModbusEquipment(const EquipmentId & id)
	: m_id(id)
	, m_modbusAddress(0)
	, m_modbusFrameSize(MODBUS_RTU_LEN_MAX_PDU)
	, m_extendedFrameSupported(FALSE)
	, m_extendedFrameIndex(1)
	, m_incomingConnection(FALSE)
	, m_connected(FALSE)
	, m_stopping(FALSE)
	, m_currentRID(1)
	, m_handle(0)
	, m_timeout(~0)
	, m_FTPok(false)
	, m_actionList(DevIOIEModbusInterface::global().isMultiAction())
	, m_nbHistoInSession(0)
	, m_wantToDisconnect(FALSE)
	, m_baseOne(FALSE)
	, m_noDisconnectOnError(FALSE)
	, m_socket(0)
{
	m_FTPAddressIpV4[0] = 0;
	m_FTPAddressIpV4[1] = 0;
	m_FTPAddressIpV4[2] = 0;
	m_FTPAddressIpV4[3] = 0;
	m_FTPNetMask = 32;
}

DevIOIEModbusEquipment::~DevIOIEModbusEquipment()
{
}


VOID DevIOIEModbusEquipment::startAction(DevIOIEModbusAction * pAction, ULONG rid )
{
	// Empiler l'action
	ULONG newRID;
	if ( rid == 0 )
	{
		newRID = ++m_currentRID;
		if ( newRID == 0 )
			newRID = ++m_currentRID;
	}
	else
	{
		newRID = rid;
	}
	DevIOScreenMsg(DEVIO_SCR_BLACK, "\nStart action %lu/%lu (%s)", m_handle, newRID, pAction->getName().c_str());

	ActionResult result = m_actionList.insert( std::make_pair( newRID, pAction ) );

	pAction->setRID(newRID);

	if (DevIOIEModbusInterface::global().isMultiAction())
	{
		pAction->start(*this);

		if ( pAction->active() )
		{
			// L'action se poursuivra à la réception du prochain évenement
			return;
		}

		DevIOScreenMsg(DEVIO_SCR_BLACK, "\nEnd action %lu/%lu", m_handle, result.first->first);
		// L'action est terminée. Dépiler l'action
		m_actionList.erase( result.first );
		delete pAction;
	}
	else if (m_actionList.size() == 1)
		startNextAction();
}

VOID DevIOIEModbusEquipment::processEvent(PDEVIOIEDLLSENDRECEIVE pModbusEvent)
{
	ActionIterator ait = m_actionList.find( (ULONG)pModbusEvent->pvApplicationId );
	if ( ait == m_actionList.end() )
	{
		// Reception d'un évenement inattendu
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Unexpected event for equipment");
		return;
	}

	DevIOIEModbusAction * pAction = ait->second;
	pAction->processEvent(*this, pModbusEvent);

	if ( pAction->active() )
	{
		// L'action se poursuivra à la réception du prochain évenement
		return;
	}


	DevIOScreenMsg(DEVIO_SCR_BLACK, "\nEnd action %lu/%lu", m_handle, ait->first);
	// L'action est terminée. Dépiler l'action
	m_actionList.erase( ait );
	delete pAction;

	// Commencer l'action suivante
	startNextAction();
}

VOID DevIOIEModbusEquipment::processEvent(PDEVIO_SRV_READWRITE pReadWriteRequest)
{
	bool ok = false;
	ActionIterator ait = m_actionList.begin();
	while ( ait != m_actionList.end() )
	{
		if ( ok = ait->second->incomingData( pReadWriteRequest, baseOne() || DevIOIEModbusInterface::global().baseOne(), m_socket ) )
		{
			break;
		}
		++ait;
	}

	if ( !ok )
	{
		// Reception d'un évenement inattendu
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Unexpected event for equipment");
		return;
	}

	DevIOIEModbusAction * pAction = ait->second;

	if ( pAction->active() )
	{
		// L'action se poursuivra à la réception du prochain évenement
		return;
	}


	DevIOScreenMsg(DEVIO_SCR_BLACK, "\nEnd action %lu/%lu", m_handle, ait->first);
	// L'action est terminée. Dépiler l'action
	m_actionList.erase( ait );
	delete pAction;

	// Commencer l'action suivante
	startNextAction();
}

VOID DevIOIEModbusEquipment::processConnectEvent()
{
	ActionIterator ait = m_actionList.begin();
	while ( ait != m_actionList.end() )
	{
		DevIOIEModbusAction * pAction = ait->second;
		pAction->processConnectEvent( *this );

		if ( pAction->active() )
		{
			// L'action se poursuivra à la réception du prochain évenement
			return;
		}


		DevIOScreenMsg(DEVIO_SCR_BLACK, "\nEnd action %lu/%lu", m_handle, ait->first);
		// L'action est terminée. Dépiler l'action
		ActionIterator ait2 = ait;
		++ait;
		m_actionList.erase( ait2 );
		delete pAction;
	}
}

VOID DevIOIEModbusEquipment::processTimerEvent()
{
	ActionIterator ait = m_actionList.begin();
	while ( ait != m_actionList.end() )
	{
		DevIOIEModbusAction * pAction = ait->second;
		pAction->processTimerEvent( *this );

		if ( pAction->active() )
		{
			// L'action se poursuivra à la réception du prochain évenement
			return;
		}


		DevIOScreenMsg(DEVIO_SCR_BLACK, "\nEnd action %lu/%lu", m_handle, ait->first);
		// L'action est terminée. Dépiler l'action
		ActionIterator ait2 = ait;
		++ait;
		m_actionList.erase( ait2 );
		delete pAction;

		if (!DevIOIEModbusInterface::global().isMultiAction())
			return;
	}
}

VOID DevIOIEModbusEquipment::processFtpTransfer(CURLcode result)
{
	ActionIterator ait = m_actionList.begin();
	if ( ait != m_actionList.end() )
	{
		DevIOIEModbusAction * pAction = ait->second;
		pAction->processFtpTransfer( *this, result );

		if ( pAction->active() )
		{
			// L'action se poursuivra à la réception du prochain évenement
			return;
		}


		DevIOScreenMsg(DEVIO_SCR_BLACK, "\nEnd action %lu/%lu", m_handle, ait->first);
		// L'action est terminée. Dépiler l'action
		m_actionList.erase( ait );
		delete pAction;

		startNextAction();
	}
}

BOOL DevIOIEModbusEquipment::mustBeDeleted() const
{
	return !m_connected /* && m_actionList.empty() */;
}

VOID DevIOIEModbusEquipment::incomingConnection(BOOL isConnected)
{
	// Attention, on change l'identité de l'équipement.
	// L'équipement doit être réenregistrer sous sa nouvelle adresse dans
	// la liste des équipements.
	if (!m_connected && isConnected)
		m_nbHistoInSession = 0;
	m_connected = isConnected;
	m_incomingConnection = TRUE;
}

BOOL DevIOIEModbusEquipment::incomingConnection() const
{
	return m_incomingConnection;
}

VOID DevIOIEModbusEquipment::connected(BOOL isConnected)
{
	if (!m_connected && isConnected)
		m_nbHistoInSession = 0;

	m_connected = isConnected;

	if ( isConnected )
	{
		m_incomingConnection = FALSE;
	}
	else
	{
		m_modbusFrameSize = 0;
		m_extendedFrameSupported = FALSE;
	}
}

BOOL DevIOIEModbusEquipment::connected() const
{
	return m_connected;
}

VOID DevIOIEModbusEquipment::quit()
{
	m_stopping = TRUE;
}

BOOL DevIOIEModbusEquipment::stopping() const
{
	return m_stopping;
}

const std::string & DevIOIEModbusEquipment::channelInterface() const
{
	return m_id.channelInterface;
}

const std::string & DevIOIEModbusEquipment::channelAddress() const
{
	return m_id.channelAddress;
}

const std::string & DevIOIEModbusEquipment::equipmentAddress() const
{
	return m_id.equipmentAddress;
}

const std::string & DevIOIEModbusEquipment::equipmentCallAddress() const
{
	return m_id.equipmentCallAddress;
}

VOID DevIOIEModbusEquipment::updateEquipmentAddress(PUCHAR pszEquipmentCallAddress)
{
	m_id.equipmentCallAddress = (PCSTR)pszEquipmentCallAddress;
}

BOOL DevIOIEModbusEquipment::equipmentParameters(PDEVIO_SRV_IOCTRL_EQUIPMENT connectRequest)
{
	m_szEquipmentParameters = (PCSTR) connectRequest->sEquipment[0].aucParameters;

	// Obtenir l'adresse modbus de l'équipement
	DevIOParameter modbusAddressParam =
		DevIOIEModbusInterface::global()
		.parameters[ DevIOIEModbusInterface::ParamEquipmentModbusAddress ]
		.in( m_szEquipmentParameters.c_str() );

	if ( !modbusAddressParam.getValue(m_modbusAddress) || m_modbusAddress == MODBUS_ADR_LIAISON_DIFFUSION )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad equipment modbus address: %u", m_modbusAddress);
		return FALSE;
	}

	m_baseOne = DevIOIEModbusInterface::global()
		.parameters[ DevIOIEModbusInterface::ParamEquipmentBaseOne ]
		.in( m_szEquipmentParameters.c_str() )
		.isSet();

	m_noDisconnectOnError = DevIOIEModbusInterface::global()
		.parameters[ DevIOIEModbusInterface::ParamEquipmentNoDisconnectOnError ]
		.in( m_szEquipmentParameters.c_str() )
		.isSet();

	DevIOParameter ftpAddressParam =
		DevIOIEModbusInterface::global()
		.parameters[ DevIOIEModbusInterface::ParamEquipmentFTPAddress ]
		.in( m_szEquipmentParameters.c_str() );

	DevIOParameter ftpMaskParam =
		DevIOIEModbusInterface::global()
		.parameters[ DevIOIEModbusInterface::ParamEquipmentFTPNetwork ]
		.in( m_szEquipmentParameters.c_str() );

	if (ftpAddressParam.isSet() && ftpMaskParam.isSet() && DevIOIEModbusInterface::global().hasFTP())
	{
		std::string address;
		ftpAddressParam.getValue(address);
		std::istringstream iss( address );

		int v[4];
		char c[3];
		iss >> v[0] >> c[0] >> v[1] >> c[1] >> v[2] >> c[2] >> v[3];

		USHORT mask;
		if (c[0] == '.' && c[1] == '.' && c[2] == '.' &&
			v[0] >= 0 && v[0] <= 255 &&
			v[1] >= 0 && v[1] <= 255 &&
			v[2] >= 0 && v[2] <= 255 &&
			v[3] >= 0 && v[3] <= 255 &&
			ftpMaskParam.getValue(mask) && mask <= 32)
		{
			setFtpAddressAndMask(v[0], v[1], v[2], v[3], mask);
		}

		m_ftpUser = (PCSTR) connectRequest->sEquipment[0].aucUser;

		char pwd[256];
		if (DevIOKitUnscrambleText64((PSZ)connectRequest->sEquipment[0].aucPassword, pwd, 256) == DEVIO_OK)
			m_ftpPassword = pwd;
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n password Error");
		}

	}

	return TRUE;
}

const std::string & DevIOIEModbusEquipment::equipmentParameters() const
{
	return m_szEquipmentParameters;
}

BYTE DevIOIEModbusEquipment::modbusAddress() const
{
	return m_modbusAddress;
}

VOID DevIOIEModbusEquipment::setFtpAddressAndMask(UCHAR b1, UCHAR b2, UCHAR b3, UCHAR b4, USHORT mask)
{
	m_FTPAddressIpV4[3] = b1;
	m_FTPAddressIpV4[2] = b2;
	m_FTPAddressIpV4[1] = b3;
	m_FTPAddressIpV4[0] = b4;
	m_FTPNetMask = mask;
	m_FTPok = true;
}

std::string DevIOIEModbusEquipment::ftpAddress() const
{
	if (m_szEquipmentCallAddress.find("-TCP S ") != 0 && m_szEquipmentCallAddress.find("-TCP C ") != 0)
		return "";

	std::string address;

	std::istringstream iss( m_szEquipmentCallAddress.substr(7) );

	int v[4];
	char c[3];
	iss >> v[3] >> c[0] >> v[2] >> c[1] >> v[1] >> c[2] >> v[0];

	if (c[0] == '.' && c[1] == '.' && c[2] == '.' &&
		v[0] >= 0 && v[0] <= 255 &&
		v[1] >= 0 && v[1] <= 255 &&
		v[2] >= 0 && v[2] <= 255 &&
		v[3] >= 0 && v[3] <= 255)
	{
		union {
			UCHAR b[4];
			ULONG ul;
		} in, out;
		in.b[0] = v[0];
		in.b[1] = v[1];
		in.b[2] = v[2];
		in.b[3] = v[3];

		ULONG mask = (1 << (32 - m_FTPNetMask)) - 1;
		out.ul = (in.ul & ~mask) | (m_FTPAddressIpV4_L & mask);

		std::ostringstream oss;

		if (!m_ftpUser.empty() && !m_ftpPassword.empty())
		{
			oss << m_ftpUser << ":" << m_ftpPassword << "@";
		}


		oss << (unsigned int)out.b[3] << '.'
			<< (unsigned int)out.b[2] << '.'
			<< (unsigned int)out.b[1] << '.'
			<< (unsigned int)out.b[0];
		address = oss.str();
	}

	return address;
}

BOOL DevIOIEModbusEquipment::startNextAction()
{
	if (DevIOIEModbusInterface::global().isMultiAction())
		return FALSE;

	BOOL started = FALSE;
	while ( !m_actionList.empty() )
	{
		started = TRUE;
		DevIOIEModbusActionListIterator ii = m_actionList.begin();
		DevIOIEModbusAction* pAction = ii->second;
		if (pAction->active())
			DevIOScreenMsg(DEVIO_SCR_RED, "\n ACTION ALREADY ACTIVE");
		pAction->start(*this);

		if ( pAction->active() )
		{
			// L'action se poursuivra à la réception du prochain évenement
			return started;
		}

		DevIOScreenMsg(DEVIO_SCR_BLACK, "\nEnd action %lu/%lu", m_handle, ii->first);
		// L'action est terminée. Dépiler l'action, et commencer l'action suivante
		m_actionList.erase(ii);
		delete pAction;
	}
	return started;
}

//-----------------------------------------------------------------------------
// class DevIOIEModbusEquipments
//-----------------------------------------------------------------------------
DevIOIEModbusEquipments::DevIOIEModbusEquipments()
	: m_stopping(FALSE)
{
	DevIOTimerAlloc( timerHandler, &m_timerId, 10, this );
	DevIOTimerStart( m_timerId, TRUE, 1000 );
}

DevIOIEModbusEquipments::~DevIOIEModbusEquipments()
{
	DevIOTimerDesalloc( m_timerId );
}

volatile DevIOMutex & DevIOIEModbusEquipments::mutex() volatile
{
	return m_eventQueueMutex;
}

VOID DevIOIEModbusEquipments::startEventProcessing() volatile
{
	DevIOIEModbusEquipmentsLocked selfLocked(this);
	m_eventProcessingThread.start(this, &DevIOIEModbusEquipments::eventProcessing, selfLocked.get());
}

VOID DevIOIEModbusEquipments::stopEventProcessing() volatile
{
	// Envoyer l'évenement d'arret
	pushEvent( new DevIOIEModbusEventQuit() );

	// Attendre la fin du traitement
	m_eventProcessingThread.wait();

	// Vider la queue des évenements non traités
	DevIOIEModbusEquipmentsLocked selfLocked(this);
	while ( !selfLocked->m_eventQueue.empty() )
	{
		DevIOIEModbusEvent * pEvent = selfLocked->m_eventQueue.front();
		selfLocked->m_eventQueue.pop();
		pEvent->clean();
		delete pEvent;
	}
}

VOID DevIOIEModbusEquipments::pushConnectDisconnectEvent(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest) volatile
{
	if ( connectRequest->usNumberOfEquipment == 0 )
	{
		connectRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_CONFIG;
		DevIOScreenMsg(DEVIO_SCR_RED, "\n No equipment to connect or disconnect");
		return;
	}

	pushEvent( new DevIOIEModbusEventConnectDisconnect(connectRequest) );
}

VOID DevIOIEModbusEquipments::pushReadWriteDataEvent(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest) volatile
{
	if ( readWriteRequest->usNumberOfData == 0 )
	{
		readWriteRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_CONFIG;
		DevIOScreenMsg(DEVIO_SCR_RED, "\n No data to read or write");
		return;
	}

	pushEvent( new DevIOIEModbusEventReadWriteData(readWriteRequest) );
}

VOID DevIOIEModbusEquipments::pushHistoricalEvent(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest) volatile
{
	if ( historicalRequest->usNumberOfData == 0 )
	{
		historicalRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_CONFIG;
		DevIOScreenMsg(DEVIO_SCR_RED, "\n No data to read or write");
		return;
	}

	pushEvent( new DevIOIEModbusEventHistorical(historicalRequest) );
}

VOID DevIOIEModbusEquipments::pushModbusEvent(PDEVIOIEDLLSENDRECEIVE psReceive) volatile
{
	pushEvent( new DevIOIEModbusEventModbus(psReceive) );
}

VOID DevIOIEModbusEquipments::pushTimerEvent() volatile
{
	pushEvent( new DevIOIEModbusEventTimer );
}

VOID DevIOIEModbusEquipments::pushFtpTransferEnded(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, CURLcode result) volatile
{
	pushEvent( new DevIOIEModbusEventFtpTransfer(historicalRequest, result) );
}

VOID DevIOIEModbusEquipments::quit()
{
	m_stopping = TRUE;
}

DevIOIEModbusEquipments::EquipmentIterator DevIOIEModbusEquipments::find(const EquipmentId& id)
{
	return m_equipments.find(id);
}

DevIOIEModbusEquipments::GetEquipmentResult DevIOIEModbusEquipments::get(const EquipmentId& id)
{
	return m_equipments.insert(std::pair<EquipmentId, DevIOIEModbusEquipment>(id, DevIOIEModbusEquipment(id)));
}

DevIOIEModbusEquipments::GetEquipmentResult DevIOIEModbusEquipments::get(
	const DevIOIEModbusEquipment & equipment
	)
{
	return m_equipments.insert(std::pair<EquipmentId, DevIOIEModbusEquipment>(equipment.id(), equipment));
}

DevIOIEModbusEquipments::EquipmentIterator DevIOIEModbusEquipments::erase(EquipmentIterator equipmentIterator)
{
	return m_equipments.erase(equipmentIterator);
}

DevIOIEModbusEquipments::EquipmentIterator DevIOIEModbusEquipments::begin()
{
	return m_equipments.begin();
}

DevIOIEModbusEquipments::EquipmentIterator DevIOIEModbusEquipments::end()
{
	return m_equipments.end();
}

VOID DevIOIEModbusEquipments::pushEvent(DevIOIEModbusEvent * pEvent) volatile
{
	DevIOIEModbusEquipmentsLocked selfLocked(this);

	// Empiler l'évenement
	selfLocked->m_eventQueue.push(pEvent);

	// Signaler l'évenement
	m_eventQueueSemaphore.signal();
}

DevIOIEModbusEvent * DevIOIEModbusEquipments::pullEvent() volatile
{
	// Attendre qu'un evenement soit signalé
	m_eventQueueSemaphore.wait();

	DevIOIEModbusEquipmentsLocked selfLocked(this);

	// Dépiler l'évenement
	DevIOIEModbusEvent * pEvent = selfLocked->m_eventQueue.front();
	selfLocked->m_eventQueue.pop();

	return pEvent;
}

DWORD WINAPI DevIOIEModbusEquipments::eventProcessing(LPVOID lpParameter) volatile
{
	DevIOIEModbusEquipments & equipments = *reinterpret_cast<DevIOIEModbusEquipments *>(lpParameter);

	do
	{
		// Dépiler l'évenement
		DevIOIEModbusEvent * pEvent = equipments.pullEvent();

		if (pEvent == 0)
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\nNull event received");
			continue;
		}

		// Traiter l'évenement
		pEvent->process(equipments);

		delete pEvent;
	}
	while ( !equipments.m_stopping || !equipments.m_equipments.empty() );

	return 0;
}

void DevIOIEModbusEquipments::timerHandler( USHORT usTimerHandle )
{
	pushTimerEvent();
}

void DevIOIEModbusEquipments::timerHandler( USHORT usTimerHandle, PVOID pvCtxtTimer )
{
	static_cast<DevIOIEModbusEquipments *>( pvCtxtTimer )->timerHandler( usTimerHandle );
}

DevIOIEModbusActionListIterator::DevIOIEModbusActionListIterator(ActionMap::iterator it)
: m_actionMapIterator(it)
, m_multi(true)
{
}

DevIOIEModbusActionListIterator::DevIOIEModbusActionListIterator(ActionList::iterator it)
: m_actionListIterator(it)
, m_multi(false)
{
}

std::pair<ULONG,DevIOIEModbusAction *>* DevIOIEModbusActionListIterator::operator->()
{
	if (m_multi)
		return (std::pair<ULONG,DevIOIEModbusAction *>*)m_actionMapIterator.operator->();
	else
		return &(*m_actionListIterator);
}

bool DevIOIEModbusActionListIterator::operator==(const DevIOIEModbusActionListIterator &right) const
{
	if (m_multi && !right.m_multi)
		return false;
	else if (!m_multi && right.m_multi)
		return false;
	else if (m_multi)
		return m_actionMapIterator == right.m_actionMapIterator;
	else
		return m_actionListIterator == right.m_actionListIterator;
}

bool DevIOIEModbusActionListIterator::operator!=(const DevIOIEModbusActionListIterator &right) const
{
	if (m_multi && !right.m_multi)
		return true;
	else if (!m_multi && right.m_multi)
		return true;
	else if (m_multi)
		return m_actionMapIterator != right.m_actionMapIterator;
	else
		return m_actionListIterator != right.m_actionListIterator;
}

DevIOIEModbusActionListIterator DevIOIEModbusActionListIterator::operator++()
{
	if (m_multi)
		return m_actionMapIterator.operator++();
	else
		return ++m_actionListIterator;
}



DevIOIEModbusActionList::DevIOIEModbusActionList(bool multi)
{
	if (multi)
		m_actionMap.reset( new ActionMap );
	else
		m_actionList.reset( new ActionList );
}

DevIOIEModbusActionList::~DevIOIEModbusActionList()
{
}

std::pair<DevIOIEModbusActionListIterator,bool> DevIOIEModbusActionList::insert(std::pair<ULONG,DevIOIEModbusAction *> &v)
{
	if (m_actionMap.get() != 0)
	{
		std::pair<ActionMap::iterator,bool> result = m_actionMap->insert(v);
		return std::make_pair(DevIOIEModbusActionListIterator(result.first), result.second);
	}
	else
	{
		m_actionList->push_back(v);
		ActionList::iterator ii = m_actionList->begin() + m_actionList->size() - 1;
		return std::make_pair(DevIOIEModbusActionListIterator(ii), true);
	}
}

void DevIOIEModbusActionList::erase(DevIOIEModbusActionListIterator it)
{
	if (it.m_multi)
		m_actionMap->erase(it.m_actionMapIterator);
	else
		m_actionList->erase(it.m_actionListIterator);
}

DevIOIEModbusActionListIterator DevIOIEModbusActionList::find(ULONG k) const
{
	if (m_actionMap.get() != 0)
	{
		return DevIOIEModbusActionListIterator( m_actionMap->find(k) );
	}
	else
	{
		for (ActionList::iterator ii = m_actionList->begin(); ii != m_actionList->end(); ++ii)
		{
			if (ii->first == k)
				return DevIOIEModbusActionListIterator( ii );
		}
		return DevIOIEModbusActionListIterator( m_actionList->end() );
	}
}

DevIOIEModbusActionListIterator DevIOIEModbusActionList::begin()
{
	if (m_actionMap.get() != 0)
		return DevIOIEModbusActionListIterator(m_actionMap->begin());
	else
		return DevIOIEModbusActionListIterator(m_actionList->begin());
}

DevIOIEModbusActionListIterator DevIOIEModbusActionList::end()
{
	if (m_actionMap.get() != 0)
		return DevIOIEModbusActionListIterator(m_actionMap->end());
	else
		return DevIOIEModbusActionListIterator(m_actionList->end());
}

bool DevIOIEModbusActionList::empty() const
{
	if (m_actionMap.get() != 0)
		return m_actionMap->empty();
	else
		return m_actionList->empty();
}

size_t DevIOIEModbusActionList::size() const
{
	if (m_actionMap.get() != 0)
		return m_actionMap->size();
	else
		return m_actionList->size();
}
