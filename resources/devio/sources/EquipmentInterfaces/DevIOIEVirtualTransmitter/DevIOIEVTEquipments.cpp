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
   #pragma warning( disable : 4786 4275 4251)
#endif

#include "DevIOIEVTInterface.h"
#include "DevIOIEVTEquipments.h"
#include "DevIOIEVTEvents.h"
#include "DevIOIEVTAction.h"
#include "DevIOCreateThread.h"
#include "DevioIEVTError.h"
#include "DevIOIEVT.h"
#include "time.h"


#define TIMER_INCOMING_CALL 3000


namespace DevIO { namespace IEVT {
//-----------------------------------------------------------------------------
// class DevIOIEVTEquipment
//-----------------------------------------------------------------------------

DevIOIEVTEquipment::DevIOIEVTEquipment(
	PUCHAR pszChannelInterface,
	PUCHAR pszChannelAddress,
	PUCHAR pszEquipmentAddress,
	PUCHAR pszEquipmentCallAddress
	)
	: m_id((PCSTR)pszChannelAddress, (PCSTR)pszEquipmentCallAddress, (PCSTR)pszChannelInterface, (PCSTR)pszEquipmentAddress)
	, m_incomingConnection(FALSE)
	, m_connected(FALSE)
	, m_stopping(FALSE)
	, m_handle(0)
	, m_timeout(~0)
	, m_bAllocTimerIngomingCall( FALSE )
	, m_pXmlDoc(0)
	, m_numFile(-1)
{
}

DevIOIEVTEquipment::DevIOIEVTEquipment(const EquipmentId & id)
	: m_id(id)
	, m_incomingConnection(FALSE)
	, m_connected(FALSE)
	, m_stopping(FALSE)
	, m_handle(0)
	, m_timeout(~0)
	, m_bAllocTimerIngomingCall(FALSE)
	, m_pXmlDoc(0)
	, m_numFile(-1)
{
}
DevIOIEVTEquipment::~DevIOIEVTEquipment()
{
	if (m_pXmlDoc != 0)
		xmlFreeDoc(m_pXmlDoc);
}

VOID DevIOIEVTEquipment::startAction( DevIOIEVTAction * pAction)
{
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nDevIOIEVTEquipment::startAction" );
	// Empiler l'action
	m_actionQueue.push(pAction);
	if ( m_actionQueue.size() == 1 )
	{
		// S'il n'y avait pas d'action en cours,
		// commencer l'action que l'on vient d'ajouter
		startNextAction();
	}
}

VOID DevIOIEVTEquipment::startNextAction()
{
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nDevIOIEVTEquipment::startNextAction" );
	while ( !m_actionQueue.empty() )
	{
		DevIOIEVTAction * pAction = m_actionQueue.front();
		pAction->start( *this );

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

VOID DevIOIEVTEquipment::processEvent()
{
	if( m_actionQueue.empty() )
	{
		// Reception d'un évenement inattendu
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Unexpected event for equipment");
		return;
	}

	DevIOIEVTAction * pAction = m_actionQueue.front();
	pAction->processEvent( *this );

	if( pAction->active() )
	{
		// L'action se poursuivra à la réception du prochain évenement
		return;
	}

	// L'action est terminée. Dépiler l'action
	m_actionQueue.pop();
	delete pAction;

	// Commencer l'action suivante
	startNextAction();
}

VOID DevIOIEVTEquipment::connected(BOOL isConnected)
{
	m_connected = isConnected;

	if ( isConnected )
	{
		m_incomingConnection = FALSE;
	}
}

BOOL DevIOIEVTEquipment::connected() const
{
	return m_connected;
}

BOOL DevIOIEVTEquipment::stopping() const
{
	return m_stopping;
}

VOID DevIOIEVTEquipment::quit()
{
	m_stopping = TRUE;
}

const std::string & DevIOIEVTEquipment::channelInterface() const
{
	return m_id.channelInterface;
}

const std::string & DevIOIEVTEquipment::channelAddress() const
{
	return m_id.channelAddress;
}

const std::string & DevIOIEVTEquipment::equipmentAddress() const
{
	return m_id.equipmentAddress;
}

const std::string & DevIOIEVTEquipment::equipmentCallAddress() const
{
	return m_id.equipmentCallAddress;
}

VOID DevIOIEVTEquipment::fileXML( xmlDocPtr doc, const std::string & file )
{
	m_szFileName = file;
	if (m_pXmlDoc != 0)
		xmlFreeDoc(m_pXmlDoc);
	m_pXmlDoc = doc;
}

VOID DevIOIEVTEquipment::fileName( const std::string & file )
{
	m_szFileName = file;
	if (m_szFileName == "")
	{
		xmlFreeDoc(m_pXmlDoc);
		m_pXmlDoc = 0;
	}
}

const std::string & DevIOIEVTEquipment::fileName() const
{
	return m_szFileName;
}

VOID DevIOIEVTEquipment::updateEquipmentAddress( PUCHAR pszEquipmentAddress )
{
	m_id.equipmentCallAddress = (PCSTR) pszEquipmentAddress;
}

BOOL DevIOIEVTEquipment::incomingConnection() const
{
	return m_incomingConnection;
}

VOID DevIOIEVTEquipment::timerIncomingCallAlloc( BOOL bAlloc )
{
	m_bAllocTimerIngomingCall = bAlloc;
}

BOOL DevIOIEVTEquipment::timerIncomingCallAlloc() const
{
	return m_bAllocTimerIngomingCall;
}

VOID DevIOIEVTEquipment::timerIncomingCallHandle( USHORT usTimerIndex )
{
	m_timerId = usTimerIndex;
}

USHORT DevIOIEVTEquipment::timerIncomingCallHandle() const
{
	return m_timerId;
}

void DevIOIEVTEquipment::timerHandlerIncomingCall( USHORT usTimerIndex )
{
	//libere la memo du fichier busy en cours
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nTimeout for file %s", fileName().c_str() );

	std::string renameFile = fileName();

	renameFile.erase( renameFile.length() - strlen( EXT_BUSY ));
	renameFile += EXT_TIMEOUT;

	if( rename( fileName().c_str(), renameFile.c_str() ))
		DevIOScreenMsg( DEVIO_SCR_RED, "\nError rename file: %s", renameFile.c_str() );
	else
		DevIOScreenMsg( DEVIO_SCR_BLACK, "\nRename file: %s", renameFile.c_str() );

	fileName( "" );
}

void DevIOIEVTEquipment::setEquipmentParameters(PDEVIO_SRV_IOCTRL_EQUIPMENT connectRequest)
{
	m_equipmentParameters = (PCSTR) connectRequest->sEquipment[0].aucParameters;

	DevIOIEVTInterface::global().parameters[ DevIOIEVTInterface::ParamEqType ].in( m_equipmentParameters.c_str() ).getValue( m_typeEquipXilog );

	std::string typeEquip = UpperCase(m_typeEquipXilog);

	if( typeEquip == EQU_XILOG_1F )
	{
		m_numberDigitalChannel = 2;
		m_numberAnalogChannel = 0;
		m_goodParameterXilog = true;
	}
	else if(typeEquip == EQU_XILOG_1P)
	{
		m_numberDigitalChannel = 0;
		m_numberAnalogChannel = 1;
		m_goodParameterXilog = true;
	}
	else if(typeEquip == EQU_XILOG_2)
	{
		m_numberDigitalChannel = 2;
		m_numberAnalogChannel = 1;
		m_goodParameterXilog = true;
	}
	else if(typeEquip == EQU_XILOG_2I)
	{
		m_numberDigitalChannel = 2;
		m_numberAnalogChannel = 1;
		m_goodParameterXilog = true;
	}
	else if(typeEquip == EQU_XILOG_3I)
	{
		m_numberDigitalChannel = 2;
		m_numberAnalogChannel = 2;
		m_goodParameterXilog = true;
	}
	else if(typeEquip == EQU_XILOG_9)
	{
		m_numberDigitalChannel = 4;
		m_numberAnalogChannel = 7;
		m_goodParameterXilog=  true;
	}
	else
		m_goodParameterXilog = false;
}
void DevIOIEVTEquipment::timerHandlerIncomingCall( USHORT usTimerIndex, PVOID pvCtxtTimer )
{
	static_cast<DevIOIEVTEquipment *>( pvCtxtTimer )->timerHandlerIncomingCall( usTimerIndex );
}

void DevIOIEVTEquipment::timerIncomingCall()
{
	if( !timerIncomingCallAlloc() )
	{
		USHORT usErr = DevIOTimerAlloc( &DevIOIEVTEquipment::timerHandlerIncomingCall, &m_timerId,0, this );
		DevIOScreenMsg( DEVIO_SCR_BLACK, "\nAlloc timer %u for file %s", m_timerId, fileName().c_str() );
		timerIncomingCallAlloc( TRUE );
	}
	USHORT usTimeout = DevIOIEVTInterface::global().getTimeOut();
	USHORT usErr = DevIOTimerStart( m_timerId, FALSE, usTimeout );
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nStart timer %u error %u for file %s", m_timerId, usErr, fileName().c_str() );
}

void DevIOIEVTEquipment::timerIncomingCallStop()
{
	USHORT usErr = DevIOTimerStop( m_timerId );
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nStop timer %u for file %s", usErr, fileName().c_str() );
}

xmlNodePtr DevIOIEVTEquipment::getRootNode()
{
	if (m_pXmlDoc == 0)
	{
		DevIOScreenMsg( DEVIO_SCR_RED, "\n No XML document recorded" );
		return 0;
	}
	return xmlDocGetRootElement( m_pXmlDoc );
}

//-----------------------------------------------------------------------------
// class DevIOIEVTEquipments
//-----------------------------------------------------------------------------

DevIOIEVTEquipments::DevIOIEVTEquipments()
	: m_stopping( FALSE ), m_incomingCallCounter( 0 )
{
}

DevIOIEVTEquipments::~DevIOIEVTEquipments()
{
}

volatile DevIOMutex & DevIOIEVTEquipments::mutex() volatile
{
	return m_eventQueueMutex;
}

BOOL DevIOIEVTEquipment::mustBeDeleted() const
{
	return !m_connected && m_actionQueue.empty();
}

VOID DevIOIEVTEquipment::initRequestId()
{
	m_requestId = std::string();
}

VOID DevIOIEVTEquipment::requestId(const std::string & requestId)
{
	m_requestId = requestId;
}

const std::string & DevIOIEVTEquipment::requestId() const
{
	return m_requestId;
}

DevIOIEVTEquipments::EquipmentIterator DevIOIEVTEquipments::erase(EquipmentIterator equipmentIterator)
{
	return m_equipments.erase(equipmentIterator);
}

VOID DevIOIEVTEquipments::startEventProcessing() volatile
{
	DevIOIEVTEquipmentsLocked selfLocked(this);
	m_eventProcessingThread.start(this, &DevIOIEVTEquipments::eventProcessing, selfLocked.get());
}

VOID DevIOIEVTEquipments::stopEventProcessing() volatile
{
	// Envoyer l'évenement d'arret
	pushEvent( new DevIOIEVTEventQuit() );

	m_eventProcessingThread.wait();

	// Vider la queue des évenements non traités
	DevIOIEVTEquipmentsLocked selfLocked( this );
	while( !selfLocked->m_eventQueue.empty() )
	{
		DevIOIEVTEvent * pEvent = selfLocked->m_eventQueue.front();
		selfLocked->m_eventQueue.pop();
		pEvent->clean();
		delete pEvent;
	}
}


VOID DevIOIEVTEquipments::pushConnectDisconnectEvent( DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest ) volatile
{ // Step 4
	if( connectRequest->usNumberOfEquipment == 0 ) // Not in this condition
	{
		connectRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_CONFIG;
		DevIOScreenMsg( DEVIO_SCR_RED, "\n No equipment to connect or disconnect" );
		return;
	}

	pushEvent( new DevIOIEVTEventConnectDisconnect( connectRequest )); // Step 5
}
/// Discovery
VOID DevIOIEVTEquipments::pushDiscovery( DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest ) volatile
{
	pushEvent( new DevIOIEVTEventDiscovery( discoveryRequest ));
}

VOID DevIOIEVTEquipments::pushReadWriteDataEvent( DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest ) volatile
{
	pushEvent( new DevIOIEVTEventReadWriteData( readWriteRequest ));
}

VOID DevIOIEVTEquipments::pushHistoricalEvent( DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest ) volatile
{
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nDevIOIEVTEquipments::pushHistoricalEvent" );
	pushEvent( new DevIOIEVTEventHistorical( historicalRequest ));
}
std::string fcErrtimeStamp(){
	std::ostringstream ostr;
	time_t errTs = time(NULL);
	ostr << errTs; 
    std::string Tstamp = ostr.str(); 
	return Tstamp;
}
//************************ Http commands ************************************
VOID DevIOIEVTEquipments::pushHttpCmmandsEvent(const std::string& equipmentAdress, const std::string& requestId) volatile
{
	pushEvent(new DevIOIEVTEventHttpCommands(equipmentAdress, requestId));
}

//************************ IncomingCall ************************************
VOID DevIOIEVTEquipments::pushIncomingCallEvent( const char* xmlFile ) volatile
{
	// noter que le fichier est pris en compte en le renommant
	// pour qu'il ne soit pas repris (pour l'instant) par le thread
	std::string renameFile = xmlFile;
	size_t pos = renameFile.rfind( '.', renameFile.length());
	std::string ErrFileName;
	renameFile.erase( pos );
	ErrFileName = renameFile;
	renameFile += EXT_BUSY;

	if( rename( xmlFile, renameFile.c_str() ))
	{
		DevIOScreenMsg( DEVIO_SCR_RED, "\nError rename file 4: %s -> %s", xmlFile, renameFile.c_str() );
/*		if(DevIOIEVTInterface::global().vtType() == VTTYPE_TAIGA)
		{
			ErrFileName += "-";
			ErrFileName += fcErrtimeStamp();
			ErrFileName += ".csv";
			rename( xmlFile, ErrFileName.c_str() );
		//	pushEvent( new DevIOIEVTEventIncomingCall( ErrFileName ));
		}*/
	}
	else
	{
		DevIOScreenMsg( DEVIO_SCR_BLACK, "\nRename file 4: %s -> %s", xmlFile, renameFile.c_str() );
		pushEvent( new DevIOIEVTEventIncomingCall( renameFile ));
	}
}
//*********************** PCVue ********************************************
VOID DevIOIEVTEquipments::pushPcVueEvent( const char* xmlFile ) volatile
{
	// noter que le fichier est pris en compte en le renommant
	// pour qu'il ne soit pas repris (pour l'instant) par le thread
	std::string renameFile = xmlFile;
	size_t pos = renameFile.rfind( '.', renameFile.length());

	renameFile.erase( pos );
	renameFile += EXT_BUSY;

	if( rename( xmlFile, renameFile.c_str() ))
		DevIOScreenMsg( DEVIO_SCR_RED, "\nError rename file 4: %s -> %s", xmlFile, renameFile.c_str() );
	else
	{
		DevIOScreenMsg( DEVIO_SCR_BLACK, "\nRename file 4: %s -> %s", xmlFile, renameFile.c_str() );
		pushEvent( new DevIOIEVTEventPcVue( renameFile ));
	}
}
//*********************** Lerne *************************************************
VOID DevIOIEVTEquipments::pushLerneEvent( const char* LerneFile ) volatile
{
	// noter que le fichier est pris en compte en le renommant
	// pour qu'il ne soit pas repris (pour l'instant) par le thread
	std::string renameFile = LerneFile;
	size_t pos = renameFile.rfind( '.', renameFile.length());

	renameFile.erase( pos );
	renameFile += EXT_BUSY;

	if( rename( LerneFile, renameFile.c_str() ))
		DevIOScreenMsg( DEVIO_SCR_RED, "\nError rename file 4: %s -> %s", LerneFile, renameFile.c_str() );
	else
	{
		DevIOScreenMsg( DEVIO_SCR_BLACK, "\nRename file 4: %s -> %s", LerneFile, renameFile.c_str() );
		pushEvent( new DevIOIEVTEventLerne( renameFile ));
	}
}
//******************************** IJINUS ************************************************************
VOID DevIOIEVTEquipments::pushHttpIjinusEvent(std::map<std::string, std::string> query) volatile
{
	pushEvent(new DevIOIEVTEventIjinus(query));
}

VOID DevIOIEVTEquipments::pushIjinusEvent( const char* ijinusFile, const char* equipmentAdress ) volatile
{
	// noter que le fichier est pris en compte en le renommant
	// pour qu'il ne soit pas repris (pour l'instant) par le thread
	std::string renameFile = ijinusFile;
	size_t pos = renameFile.rfind( '.', renameFile.length());

	renameFile.erase( pos );
	renameFile += EXT_BUSY;

	if(!MoveFileEx(ijinusFile, renameFile.c_str(), MOVEFILE_REPLACE_EXISTING))
	{
		DevIOScreenMsg( DEVIO_SCR_RED, "\nError rename file 4: %s -> %s", ijinusFile, renameFile.c_str() );
	}
	else
	{
		pushEvent( new DevIOIEVTEventIjinus( renameFile, equipmentAdress ));
	}
}
//******************************** NITROLOG ************************************************************
VOID DevIOIEVTEquipments::pushHttpNitrologEvent(std::map<std::string, std::string> query) volatile
{
	pushEvent(new DevIOIEVTEventNitrolog(query));
}

VOID DevIOIEVTEquipments::pushNitrologEvent(const char* nitrologFile, const char* equipmentAdress) volatile
{
	// noter que le fichier est pris en compte en le renommant
	// pour qu'il ne soit pas repris (pour l'instant) par le thread
	std::string renameFile = nitrologFile;
	size_t pos = renameFile.rfind('.', renameFile.length());

	renameFile.erase(pos);
	renameFile += EXT_BUSY;

	if (!MoveFileEx(nitrologFile, renameFile.c_str(), MOVEFILE_REPLACE_EXISTING))
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\nError rename file 4: %s -> %s", nitrologFile, renameFile.c_str());
	}
	else
	{
		pushEvent(new DevIOIEVTEventNitrolog(renameFile, equipmentAdress));
	}
}
//******************************** XILOG ************************************************************
VOID DevIOIEVTEquipments::pushXilogEvent( const char* xilogFile, const char* equipmentAdress ) volatile
{
	// noter que le fichier est pris en compte en le renommant
	// pour qu'il ne soit pas repris (pour l'instant) par le thread
	std::string renameFile = xilogFile;
	size_t pos = renameFile.rfind( '.', renameFile.length());

	renameFile.erase( pos );
	renameFile += EXT_BUSY;

	if(!MoveFileEx(xilogFile, renameFile.c_str(), MOVEFILE_REPLACE_EXISTING))
	{
		DevIOScreenMsg( DEVIO_SCR_RED, "\nError rename file 4: %s -> %s", xilogFile, renameFile.c_str() );
	}
	else
	{
		pushEvent( new DevIOIEVTEventXilog( renameFile, equipmentAdress ));
	}
}
//******************************** CASIP ************************************************************
VOID DevIOIEVTEquipments::pushHttpCasipEvent(std::map<std::string, std::string> query) volatile
{
	pushEvent(new DevIOIEVTEventCasip(query));
}

VOID DevIOIEVTEquipments::pushCasipEvent(const char* casipFile) volatile
{
	// noter que le fichier est pris en compte en le renommant
	// pour qu'il ne soit pas repris (pour l'instant) par le thread
	std::string renameFile = casipFile;
	size_t pos = renameFile.rfind('.', renameFile.length());

	renameFile.erase(pos);
	renameFile += EXT_BUSY;

	if (!MoveFileEx(casipFile, renameFile.c_str(), MOVEFILE_REPLACE_EXISTING))
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\nError rename file 4: %s -> %s", casipFile, renameFile.c_str());
	}
	else
	{
		pushEvent(new DevIOIEVTEventCasip(renameFile));
	}
}


//******************************** SCHNEIDER ************************************************************
VOID DevIOIEVTEquipments::pushSchneiderEvent( const char* zipFile) volatile
{
	// noter que le fichier est pris en compte en le renommant
	// pour qu'il ne soit pas repris (pour l'instant) par le thread
	std::string renameFile = zipFile;
	unsigned short pos = renameFile.rfind( '.', renameFile.length());

	renameFile.erase( pos );
	renameFile += EXT_BUSY;

	if(!MoveFileEx(zipFile, renameFile.c_str(), MOVEFILE_REPLACE_EXISTING))
	{
		DevIOScreenMsg( DEVIO_SCR_RED, "\nError rename file 4: %s -> %s", zipFile, renameFile.c_str() );
	}
	else
	{
		pushEvent( new DevIOIEVTEventSchneider( renameFile ));
	}
}
//******************************** Protight ************************************************************
VOID DevIOIEVTEquipments::pushProtightEvent( const char* file ) volatile
{
	// noter que le fichier est pris en compte en le renommant
	// pour qu'il ne soit pas repris (pour l'instant) par le thread
	std::string renameFile = file;
	unsigned short pos = renameFile.rfind( '.', renameFile.length());

	renameFile.erase( pos );
	renameFile += EXT_BUSY;

	if(!MoveFileEx(file, renameFile.c_str(), MOVEFILE_REPLACE_EXISTING))
	{
		DevIOScreenMsg( DEVIO_SCR_RED, "\nError rename file 4: %s -> %s", file, renameFile.c_str() );
	}
	else
	{
		pushEvent( new EventProtight( renameFile ));
	}
}

//******************************** TIMER INTERFACE ************************************************************
VOID DevIOIEVTEquipments::pushTimerInterfaceEvent( const DevIOTimerEvent & event ) volatile
{
	pushEvent( new DevIOIEVTEventTimerInterface(event));
}


//*****************************************************************************************************
VOID DevIOIEVTEquipments::pushEvent( DevIOIEVTEvent * pEvent ) volatile // Step 6
{
	DevIOIEVTEquipmentsLocked selfLocked( this ); // Step 7 ...... Object DevIOScopedLockPtr

	// Empiler l'évenement
	selfLocked->m_eventQueue.push( pEvent );   // m_eventQueue member of class DevIOIEVTEquipment

	// Signaler l'évenement
	m_eventQueueSemaphore.signal(); // Step 9

}

DevIOIEVTEvent * DevIOIEVTEquipments::pullEvent() volatile
{
	// Attendre qu'un evenement soit signalé
	m_eventQueueSemaphore.wait();

	DevIOIEVTEquipmentsLocked selfLocked(this);

	// Dépiler l'évenement
	DevIOIEVTEvent * pEvent = selfLocked->m_eventQueue.front();
	selfLocked->m_eventQueue.pop();

	return pEvent;
}


VOID DevIOIEVTEquipments::quit()
{
	m_stopping = TRUE;
}

DevIOIEVTEquipments::EquipmentIterator DevIOIEVTEquipments::find(const EquipmentId& id)
{
	return m_equipments.find(id);
}

DevIOIEVTEquipments::GetEquipmentResult DevIOIEVTEquipments::get(const EquipmentId& id)
{
	return m_equipments.insert(std::pair<EquipmentId, DevIOIEVTEquipment>(id, DevIOIEVTEquipment(id)));
}

DevIOIEVTEquipments::GetEquipmentResult DevIOIEVTEquipments::get(
	const DevIOIEVTEquipment & equipment
	)
{
	return m_equipments.insert(std::pair<EquipmentId, DevIOIEVTEquipment>(equipment.id(), equipment));
}

DevIOIEVTEquipments::EquipmentIterator DevIOIEVTEquipments::begin()
{
	return m_equipments.begin();
}

DevIOIEVTEquipments::EquipmentIterator DevIOIEVTEquipments::end()
{
	return m_equipments.end();
}

DWORD WINAPI DevIOIEVTEquipments::eventProcessing( LPVOID lpParameter ) volatile
{
	DevIOIEVTEquipments & equipments = *reinterpret_cast<DevIOIEVTEquipments *>(lpParameter);

	do
	{
		// Dépiler l'évenement
		DevIOIEVTEvent * pEvent = equipments.pullEvent();

		try
		{
			// Traiter l'événement
			pEvent->process( equipments );
			delete pEvent;
		}
		catch ( Error & e )
		{
			DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\nDevIOIEVTEquipments::eventProcessing : exception: %s" ) % e;
			pEvent->clean();
			delete pEvent;
		}
	}
	while ( !equipments.m_stopping || !equipments.m_equipments.empty() );

	return 0;
}
}}