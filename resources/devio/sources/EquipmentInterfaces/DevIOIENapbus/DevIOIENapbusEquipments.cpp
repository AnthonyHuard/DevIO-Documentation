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

#include "DevIOIENapbusEquipments.h"
#include "DevIOIENapbusInterface.h"
#include "DevIOIENapbusEvents.h"
#include "DevIOIENapbusAction.h"
#include "DevIOCreateThread.h"
#include "DevIOKitScrambleText.h"

#include <fstream>

//-----------------------------------------------------------------------------
// class DevIOIENapbusEquipment
//-----------------------------------------------------------------------------
const USHORT	DevIOIENapbusEquipment::modbusAdrFctAndBccSize	= 4;
PCSTR			DevIOIENapbusEquipment::m_confFileNamePrefix	= "DevIOIENapbusEquipment";
PCSTR			DevIOIENapbusEquipment::m_confFileNameExtension	= ".ini";

DevIOIENapbusEquipment::DevIOIENapbusEquipment(
	PUCHAR pszChannelInterface,
	PUCHAR pszChannelAddress,
	PUCHAR pszEquipmentAddress,
	PUCHAR pszEquipmentCallAddress
	)
	: m_id((PCSTR)pszChannelAddress, (PCSTR)pszEquipmentCallAddress, (PCSTR) pszChannelInterface, (PCSTR)pszEquipmentAddress)
	, m_ulResponseTimeout(NAPBUS_DEFAULT_TIME_OUT)
	, m_ulEndFrameTimeout( DevIOIENapbusInterface::global().endFrameTimeout() )
	, m_ulEndFrameRetry( DevIOIENapbusInterface::global().endFrameRetry() )
	, m_usMaxRetry(NAPBUS_DEFAULT_MAX_RETRY)
	, m_modbusAddress(0)
	, m_napbusFrameSize(NAPBUS_RTU_LEN_MAX_PDU)
	, m_extendedFrameSupported(FALSE)
	, m_extendedFrameIndex(1)
	, m_incomingConnection(FALSE)
	, m_connected(FALSE)
	, m_connectedToModbusLayer(FALSE)
	, m_skipAlarmAcknowledge(FALSE)
	, m_useDesc( DevIOIENapbusInterface::global().UseDesc() )
	, m_disconnectOnMaxEchanges(false)
{
}

DevIOIENapbusEquipment::DevIOIENapbusEquipment(const EquipmentId & id)
	: m_id(id)
	, m_ulResponseTimeout(NAPBUS_DEFAULT_TIME_OUT)
	, m_ulEndFrameTimeout(DevIOIENapbusInterface::global().endFrameTimeout())
	, m_ulEndFrameRetry(DevIOIENapbusInterface::global().endFrameRetry())
	, m_usMaxRetry(NAPBUS_DEFAULT_MAX_RETRY)
	, m_modbusAddress(0)
	, m_napbusFrameSize(NAPBUS_RTU_LEN_MAX_PDU)
	, m_extendedFrameSupported(FALSE)
	, m_extendedFrameIndex(1)
	, m_incomingConnection(FALSE)
	, m_connected(FALSE)
	, m_connectedToModbusLayer(FALSE)
	, m_skipAlarmAcknowledge(FALSE)
	, m_useDesc(DevIOIENapbusInterface::global().UseDesc())
{
}

DevIOIENapbusEquipment::~DevIOIENapbusEquipment()
{
	while ( !m_actionQueue.empty() )
	{
		m_actionQueue.front()->clean();
		delete m_actionQueue.front();
		m_actionQueue.pop();
	}

	disconnectFromModbusLayer();
}


VOID DevIOIENapbusEquipment::startAction(DevIOIENapbusAction * pAction)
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

VOID DevIOIENapbusEquipment::processEvent(PDevIOIENapbusSendReceive pModbusEvent)
{
	if ( m_actionQueue.empty() )
	{
		// Reception d'un évenement inattendu
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Unexpected event for equipment");
		return;
	}

	DevIOIENapbusAction * pAction = m_actionQueue.front();
	pAction->processEvent(*this, pModbusEvent);

	if ( pAction->active() )
	{
		// L'action se poursuivra à la réception du prochain évenement
		return;
	}

	// L'action est terminée. Dépiler l'action
	m_actionQueue.pop();
	delete pAction;

	if (pModbusEvent->sStatus.usEquipment == DEVIO_MAX_ECHANGES)
	{
		m_disconnectOnMaxEchanges = true;

		// Avertir le serveur DevIO de la déconnexion non sollicité de l'équipement
		DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Sending DEVIO_RID_UNSOLLICITED_DISCONNECTION");

		USHORT usErreur = DevIOReqUnsollicitedCall(
			(PSZ) DevIOIENapbusInterface::global().serverName().c_str(),
			DEVIO_RID_UNSOLLICITED_DISCONNECTION, 
			(PSZ) channelInterface().c_str(),
			(PSZ) channelAddress().c_str(),
			(PSZ) equipmentAddress().c_str(),
			"" );
		if ( usErreur != DEVIO_OK )
		{
			DevIOScreenMsg(DEVIO_SCR_RED,
				"\n Error %s in DevIOReqUnsollicitedCall(DEVIO_RID_UNSOLLICITED_DISCONNECTION)",
				DevIOStatus2Text((e_DEVIO_Status) usErreur) );
		}
	}

	// Commencer l'action suivante
	startNextAction();
}

VOID DevIOIENapbusEquipment::startNextAction()
{
	while ( !m_actionQueue.empty() )
	{
		DevIOIENapbusAction * pAction = m_actionQueue.front();
		pAction->start(*this);

		if ( pAction->active() )
		{
			// L'action se poursuivra à la réception du prochain évenement
			return;
		}

		// L'action est terminée. Dépiler l'action, et commencer l'action suivante
		m_actionQueue.pop();
		delete pAction;
	}
}

BOOL DevIOIENapbusEquipment::mustBeDeleted() const
{
	return !m_connected && m_actionQueue.empty();
}

VOID DevIOIENapbusEquipment::incomingConnection(const std::string & equipmentAddress, BOOL isConnected)
{
	// Attention, on change l'identité de l'équipement.
	// L'équipement doit être réenregistrer sous sa nouvelle adresse dans
	// la liste des équipements.
	m_id.equipmentAddress = equipmentAddress;
	m_incomingConnectionConnected = isConnected;
	m_incomingConnection = TRUE;
}

BOOL DevIOIENapbusEquipment::incomingConnection() const
{
	return m_incomingConnection;
}

BOOL DevIOIENapbusEquipment::incomingConnectionConnected() const
{
	return m_incomingConnectionConnected;
}

VOID DevIOIENapbusEquipment::connected(BOOL isConnected)
{
	m_connected = isConnected;
	m_incomingConnection = FALSE;

	if ( isConnected )
	{
		m_skipAlarmAcknowledge = FALSE;
	}
	else
	{
		m_napbusFrameSize = NAPBUS_RTU_LEN_MAX_PDU;
		m_extendedFrameSupported = FALSE;
	}
}

BOOL DevIOIENapbusEquipment::connected() const
{
	return m_connected;
}

BOOL DevIOIENapbusEquipment::connectToModbusLayer()
{
	if ( m_connectedToModbusLayer ) return TRUE;

	DevIOIENapbusChannelId id(m_szChannelInterface, m_szChannelAddress, m_szEquipmentCallAddress);

	if ( DevIOIENapbusInterface::global().sendReceiveConnectDisconnect(DEVIO_CNX, id) == DEVIO_OK )
	{
		m_connectedToModbusLayer = TRUE;
	}

	return m_connectedToModbusLayer;
}

VOID DevIOIENapbusEquipment::disconnectFromModbusLayer()
{
	if ( !m_connectedToModbusLayer ) return;

	DevIOIENapbusChannelId id(m_szChannelInterface, m_szChannelAddress, m_szEquipmentCallAddress);

	DevIOIENapbusInterface::global().sendReceiveConnectDisconnect(DEVIO_DISCNX, id);

	m_connectedToModbusLayer = FALSE;
}

const std::string & DevIOIENapbusEquipment::channelInterface() const
{
	return m_id.channelInterface;
}

const std::string & DevIOIENapbusEquipment::channelAddress() const
{
	return m_id.channelAddress;
}

const std::string & DevIOIENapbusEquipment::equipmentAddress() const
{
	return m_id.equipmentAddress;
}

const std::string & DevIOIENapbusEquipment::equipmentCallAddress() const
{
	return m_id.equipmentCallAddress;
}

VOID DevIOIENapbusEquipment::updateEquipmentCallAddress(PUCHAR pszEquipmentCallAddress)
{
	m_id.equipmentCallAddress = (PCSTR) pszEquipmentCallAddress;
}

BOOL DevIOIENapbusEquipment::equipmentParameters(PUCHAR pszEquipmentParameters, ULONG ulResponseTimeout, USHORT usMaxRetry, PUCHAR pszUser, PUCHAR pszPassword64)
{
	m_szEquipmentParameters = (PCSTR) pszEquipmentParameters;
	m_ulResponseTimeout		= ulResponseTimeout ? ulResponseTimeout : NAPBUS_DEFAULT_TIME_OUT;
	m_usMaxRetry			= usMaxRetry;
	m_szUser				= (PCSTR) pszUser;
	m_szPassword64			= (PCSTR) pszPassword64;

	addActualEquipmentParameters();

	// Obtenir le timeout de fin de trame
	DevIOParameter endFrameTimeoutParam =
		DevIOIENapbusInterface::global()
		.parameters[ DevIOIENapbusInterface::ParamIeEndFrameTimeout ]
		.in( m_szEquipmentParameters.c_str() );

	if ( endFrameTimeoutParam.isSet() )
	{
		if ( !endFrameTimeoutParam.getValue(m_ulEndFrameTimeout) )
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad parameter");
			return FALSE;
		}
	}

	m_recordOp = DevIOIENapbusInterface::global().parameters[ DevIOIENapbusInterface::ParamEquipmentXflowRecordOp ]
		.in( m_szEquipmentParameters.c_str() )
		.isSet();

	// Obtenir le nombre de tentatives de fin de trame
	DevIOParameter endFrameRetryParam =
		DevIOIENapbusInterface::global()
		.parameters[ DevIOIENapbusInterface::ParamIeEndFrameRetry ]
		.in( m_szEquipmentParameters.c_str() );

	if ( endFrameRetryParam.isSet() )
	{
		if ( !endFrameRetryParam.getValue(m_ulEndFrameRetry) )
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad parameter");
			return FALSE;
		}
	}

	// Obtenir l'adresse modbus de l'équipement
	DevIOParameter modbusAddressParam =
		DevIOIENapbusInterface::global()
		.parameters[ DevIOIENapbusInterface::ParamEquipmentModbusAddress ]
		.in( m_szEquipmentParameters.c_str() );

	if ( !modbusAddressParam.getValue(m_modbusAddress) || m_modbusAddress == NAPBUS_ADR_LIAISON_DIFFUSION )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad equipment modbus address: %u", m_modbusAddress);
		return FALSE;
	}

	if (DevIOIENapbusInterface::global()
		.parameters[ DevIOIENapbusInterface::ParamIeDiscoWithDesc ]
		.in( m_szEquipmentParameters.c_str() )
		.isSet())
	{
		m_useDesc = true;
	}

	

	return TRUE;
}

VOID DevIOIENapbusEquipment::addActualEquipmentParameters()
{
	// Ajouter les paramètres contenus dans le fichier de configuration de l'équipement.
	m_szActualEquipmentParameters = m_szEquipmentParameters;

	// Obtenir le nom du fichier
	DevIOParameter confFileParam =
		DevIOIENapbusInterface::global()
		.parameters[ DevIOIENapbusInterface::ParamEquipmentConfFile ]
		.in( m_szEquipmentParameters.c_str() );

	std::string confFileNameSuffix;
	if ( !confFileParam.getValue(confFileNameSuffix) ) return; // Pas de fichier de configuration

	// Ouvrir le fichier
	std::string confFileName = DevIOIENapbusInterface::global().binPath()
								+ m_confFileNamePrefix
								+ confFileNameSuffix
								+ m_confFileNameExtension;
	std::ifstream confFile( confFileName.c_str() );

	if ( !confFile )
	{
		DevIOScreenMsg(DEVIO_SCR_RED,
			"\n Error: can't open file %s",
			confFileName.c_str() );
		return;
	}

	// Lire la 1ère ligne du fichier
	std::string line;
	std::getline(confFile, line);

	if ( confFile.fail() && !confFile.eof() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED,
			"\n Error: can't read file %s",
			confFileName.c_str() );
		return;
	}

	// Ajouter la ligne aux paramètres de l'équipement
	if ( line.empty() ) return;

	m_szActualEquipmentParameters += " ";
	m_szActualEquipmentParameters += line;

	DevIOScreenMsg(DEVIO_SCR_BLACK,
		"\n Actual equipment parameters:\n\"%s\"",
		m_szActualEquipmentParameters.c_str() );
}

const std::string & DevIOIENapbusEquipment::equipmentParameters() const
{
	return m_szEquipmentParameters;
}

const std::string & DevIOIENapbusEquipment::actualEquipmentParameters() const
{
	return m_szActualEquipmentParameters;
}

const std::string & DevIOIENapbusEquipment::user() const
{
	return m_szUser;
}

std::string DevIOIENapbusEquipment::password() const
{
	char password[256];
	if (DevIOKitUnscrambleText64(m_szPassword64.c_str(), password, sizeof password) == DEVIO_OK)
		return std::string(password);
	else
		return "";
}

ULONG DevIOIENapbusEquipment::responseTimeout() const
{
	return m_ulResponseTimeout;
}

ULONG DevIOIENapbusEquipment::endFrameTimeout() const
{
	return m_ulEndFrameTimeout;
}

ULONG DevIOIENapbusEquipment::endFrameRetry() const
{
	return m_ulEndFrameRetry;
}

USHORT DevIOIENapbusEquipment::maxRetry() const
{
	return m_usMaxRetry;
}

BYTE DevIOIENapbusEquipment::modbusAddress() const
{
	return m_modbusAddress;
}

bool DevIOIENapbusEquipment::typeIs(const std::string & testedType) const
{
	DevIOParameter confFileParam =
		DevIOIENapbusInterface::global()
		.parameters[ DevIOIENapbusInterface::ParamEquipmentConfFile ]
		.in( m_szEquipmentParameters.c_str() );

	std::string type;
	if ( !confFileParam.getValue(type) )
	{
		DevIOScreenMsg(DEVIO_SCR_RED,
			"\n Warning: the %s parameter is not specified",
			confFileParam.formal().key);
		return false;
	}

	return type == testedType;
}

VOID DevIOIENapbusEquipment::napbusFrameSize(USHORT aNapbusFrameSize)
{
	m_napbusFrameSize = aNapbusFrameSize;
	m_extendedFrameSupported = TRUE;
}

USHORT DevIOIENapbusEquipment::napbusFrameSize() const
{
	return m_napbusFrameSize;
}

BOOL DevIOIENapbusEquipment::extendedFrameSupported() const
{
	return m_extendedFrameSupported;
}

USHORT DevIOIENapbusEquipment::getNewExtendedFrameIndex()
{
	return m_extendedFrameIndex++;
}

BOOL DevIOIENapbusEquipment::skipAlarmAcknowledge() const
{
	return m_skipAlarmAcknowledge;
}

VOID DevIOIENapbusEquipment::setSkipAlarmAcknowledge()
{
	m_skipAlarmAcknowledge = TRUE;
}

//-----------------------------------------------------------------------------
// class DevIOIENapbusEquipments
//-----------------------------------------------------------------------------
DevIOIENapbusEquipments::DevIOIENapbusEquipments()
	: m_stopping(FALSE)
{
}

DevIOIENapbusEquipments::~DevIOIENapbusEquipments()
{
	// Vider la queue des évenements non traités
	clean();
}

volatile DevIOMutex & DevIOIENapbusEquipments::mutex() volatile
{
	return m_eventQueueMutex;
}

VOID DevIOIENapbusEquipments::startEventProcessing() volatile
{
	m_eventProcessingThread.start(this, &DevIOIENapbusEquipments::eventProcessing);
}

VOID DevIOIENapbusEquipments::stopEventProcessing() volatile
{
	// Envoyer l'évenement d'arret
	pushEvent( new DevIOIENapbusEventQuit() );

	// Attendre la fin du traitement
	m_eventProcessingThread.wait();

	// Vider la queue des évenements non traités (pour acquiter les requêtes DevIO)
	clean();
}

VOID DevIOIENapbusEquipments::pushConnectDisconnectEvent(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest) volatile
{
	if ( connectRequest->usNumberOfEquipment == 0 )
	{
		connectRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_CONFIG;
		DevIOScreenMsg(DEVIO_SCR_RED, "\n No equipment to connect or disconnect");
		return;
	}

	pushEvent( new DevIOIENapbusEventConnectDisconnect(connectRequest) );
}

VOID DevIOIENapbusEquipments::pushReadWriteDataEvent(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest) volatile
{
	if ( readWriteRequest->usNumberOfData == 0 )
	{
		readWriteRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_CONFIG;
		DevIOScreenMsg(DEVIO_SCR_RED, "\n No data to read or write");
		return;
	}

	pushEvent( new DevIOIENapbusEventReadWriteData(readWriteRequest) );
}

VOID DevIOIENapbusEquipments::pushReadWriteTimeEvent(DevIOAutoRequest<DEVIO_SRV_TIME> timeRequest) volatile
{
	pushEvent( new DevIOIENapbusEventReadWriteTime(timeRequest) );
}

VOID DevIOIENapbusEquipments::pushHistoricalEvent(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest) volatile
{
	pushEvent( new DevIOIENapbusEventHistorical(historicalRequest) );
}

VOID DevIOIENapbusEquipments::pushReadWriteFileEvent(DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest) volatile
{
	pushEvent( new DevIOIENapbusEventReadWriteFile(fileRequest) );
}

VOID DevIOIENapbusEquipments::pushDiscoveryEvent(DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest) volatile
{
	pushEvent( new DevIOIENapbusEventDiscovery(discoveryRequest) );
}

VOID DevIOIENapbusEquipments::pushModbusEvent(PDevIOIENapbusSendReceive psReceive) volatile
{
	pushEvent( new DevIOIENapbusEventModbus(psReceive) );
}

VOID DevIOIENapbusEquipments::pushChannelEvent(DevIOAutoRequest<DEVIO_SRV_SEND> channelData) volatile
{
	pushEvent( new DevIOIENapbusEventChannel(channelData) );
}

VOID DevIOIENapbusEquipments::pushTimerEvent(const DevIOIENapbusChannelId & channelId, const DevIOTimerEvent & timerEvent) volatile
{
	pushEvent( new DevIOIENapbusEventTimer(channelId, timerEvent) );
}

VOID DevIOIENapbusEquipments::quit()
{
	m_stopping = TRUE;
}

DevIOIENapbusEquipments::EquipmentIterator DevIOIENapbusEquipments::find(const EquipmentId& id)
{
	return m_equipments.find(id);
}

DevIOIENapbusEquipments::GetEquipmentResult DevIOIENapbusEquipments::get(const EquipmentId& id)
{
	return m_equipments.insert( std::pair<EquipmentId, DevIOIENapbusEquipment>( id, DevIOIENapbusEquipment(id)) );
}

DevIOIENapbusEquipments::GetEquipmentResult DevIOIENapbusEquipments::get(
	const DevIOIENapbusEquipment & equipment
	)
{
	return m_equipments.insert(std::pair<EquipmentId, DevIOIENapbusEquipment>(equipment.id(), equipment));
}

DevIOIENapbusEquipments::EquipmentIterator DevIOIENapbusEquipments::erase(EquipmentIterator equipmentIterator)
{
	return m_equipments.erase(equipmentIterator);
}

DevIOIENapbusEquipments::EquipmentIterator DevIOIENapbusEquipments::begin()
{
	return m_equipments.begin();
}

DevIOIENapbusEquipments::EquipmentIterator DevIOIENapbusEquipments::end()
{
	return m_equipments.end();
}

void DevIOIENapbusEquipments::clean() volatile
{
	DevIOIENapbusEquipmentsLocked selfLocked(this);

	while ( !selfLocked->m_eventQueue.empty() )
	{
		DevIOIENapbusEvent * pEvent = selfLocked->m_eventQueue.front();
		selfLocked->m_eventQueue.pop();
		pEvent->clean();
		delete pEvent;
	}
}

VOID DevIOIENapbusEquipments::pushEvent(DevIOIENapbusEvent * pEvent) volatile
{
	DevIOIENapbusEquipmentsLocked selfLocked(this);

	// Empiler l'évenement
	selfLocked->m_eventQueue.push(pEvent);

	// Signaler l'évenement
	m_eventQueueSemaphore.signal();
}

DevIOIENapbusEvent * DevIOIENapbusEquipments::pullEvent() volatile
{
	// Attendre qu'un evenement soit signalé
	m_eventQueueSemaphore.wait();

	DevIOIENapbusEquipmentsLocked selfLocked(this);

	// Dépiler l'évenement
	DevIOIENapbusEvent * pEvent = selfLocked->m_eventQueue.front();
	selfLocked->m_eventQueue.pop();

	return pEvent;
}

DWORD DevIOIENapbusEquipments::eventProcessing(LPVOID lpParameter) volatile
{
	DevIOIENapbusEquipments & equipments = *reinterpret_cast<DevIOIENapbusEquipments *>(lpParameter);

	do
	{
		// Dépiler l'évenement
		DevIOIENapbusEvent * pEvent = pullEvent();

		// Traiter l'évenement
		pEvent->process(equipments);

		delete pEvent;
	}
	while ( !m_stopping || !equipments.m_equipments.empty() );

	return 0;
}
