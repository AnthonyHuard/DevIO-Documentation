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

#ifndef DevIOIEVTEquipments_h
#define DevIOIEVTEquipments_h

#include "DevIOIEVTEquipmentId.h"
#define INCL_BASE
#include <windows.h>	      

extern "C"
{
#include "DevIOKit.h"
}

#include "DevIOKitThreads.h"
#include "DevIOKitAutoRequest.h"
#include "DevIoKitTime.h"

#include <set>
#include <map>
#include <queue>

#define EQU_XILOG_1F	"XILOG+1F"
#define EQU_XILOG_1P	"XILOG+1P"
#define EQU_XILOG_2		"XILOG+2"
#define EQU_XILOG_2I	"XILOG+2I"
#define EQU_XILOG_3I	"XILOG+3I"
#define EQU_XILOG_9		"XILOG+9"

struct _xmlDoc;
struct _xmlNode;

namespace DevIO { namespace IEVT {

	static std::string UpperCase(std::string instring)
	{
		std::string::iterator it;
		std::string outstring;
		for ( it = instring.begin();it!=instring.end();it++)
		{
			outstring +=  toupper( *it );
		}
		return outstring;
	}



	class DevIOIEVTAction;
	class DevIOIEVTEvent;
//-----------------------------------------------------------------------------
/// @brief Représente un équipement connecté
class DevIOIEVTEquipment
{
	public:	
		DevIOIEVTEquipment(
			PUCHAR pszChannelInterface,
			PUCHAR pszChannelAddress,
			PUCHAR pszEquipmentAddress,
			PUCHAR pszEquipmentCallAddress );

		DevIOIEVTEquipment(const EquipmentId & id);

		~DevIOIEVTEquipment();

		EquipmentId id() const { return m_id; }

		/// Commence une nouvelle action. Si une action est déja en cours,
		/// la nouvelle action est mise en attente.				
		 VOID startAction( DevIOIEVTAction * pAction );	

		/// Continue l'action en cours. Si l'action en cours se termine,
		/// commence les actions en attente.
		VOID processEvent();	

		/// Indique que l'équipement a fini toutes ses actions en cours,
		/// et qu'il est déconnecté. Il doit donc être retiré de la liste
		/// des équipements connectés.
		BOOL mustBeDeleted() const;

		/// Positionne l'indicateur de connexion entrante
		VOID incomingConnection(const std::string & equipmentAddress, BOOL isConnected);

		/// Retourne l'indicateur de connexion entrante
		BOOL incomingConnection() const;

		/// Positionne l'indicateur de connexion
		VOID connected(BOOL isConnected);

		/// Retourne l'indicateur de connexion
		BOOL connected() const;

		void setEquipmentParameters(PDEVIO_SRV_IOCTRL_EQUIPMENT connectRequest);

		VOID timerIncomingCallAlloc( BOOL bAlloc );
		BOOL timerIncomingCallAlloc() const;
		VOID DevIOIEVTEquipment::timerIncomingCallHandle( USHORT usTimerIndex );
		USHORT DevIOIEVTEquipment::timerIncomingCallHandle() const;

		/// Positionne l'indicateur de demande d'arret du thread eventProcessing
		VOID quit();

		/// Retourne l'indicateur de demande d'arret du thread eventProcessing
		BOOL stopping() const;

		const std::string & channelInterface() const;
		const std::string & channelAddress() const;
		const std::string & equipmentAddress() const;
		const std::string & equipmentCallAddress() const;

		VOID fileName( const std::string & file );
		VOID fileXML( _xmlDoc* doc, const std::string & file );
		const std::string & fileName() const;

		VOID updateEquipmentAddress( PUCHAR pszEquipmentAddress );
		VOID setHandle( _DEVIO_OBJECT_HANDLE h ) { m_handle = h; }
		VOID setTimeout( ULONG ulTimeOut ) { m_timeout = ulTimeOut; if ( m_timeout == 0 ) m_timeout = ~0; }

		void timerIncomingCall();
		void timerIncomingCallStop();

		VOID initRequestId();
		VOID requestId(const std::string& requestId);
		const std::string & requestId() const;

		_xmlNode* getRootNode();
		void setNumFile(SHORT num) { m_numFile = num; }
		SHORT getNumFile() const { return m_numFile; }
		BOOL isGoodParameterXilog() const { return m_goodParameterXilog; }

		unsigned short	getNumberDigitalChannel()	const { return m_numberDigitalChannel;}
		unsigned short	getNumberAnalogChannel()	const { return m_numberAnalogChannel;}
		std::string		getTypeEquipXilog()			const { return m_typeEquipXilog ;}

	private:
		VOID startNextAction();

		EquipmentId m_id;
		std::string m_szFileName;
		std::string m_typeEquipXilog;
		std::string m_equipmentParameters;
		std::string m_requestId;
		SHORT m_numFile;
		unsigned short m_numberDigitalChannel;
		unsigned short m_numberAnalogChannel;


		_xmlDoc* m_pXmlDoc;

		ULONG	m_timeout;
		_DEVIO_OBJECT_HANDLE m_handle;

		BOOL m_incomingConnection;	///< Indique si l'équipement est en cours de connection entrante
		BOOL m_connected;			///< Indique si l'équipement est connecté
		BOOL m_stopping;			///< Indicateur de demande d'arret du thread eventProcessing.
									///< Indique que l'équipement ne doit plus être connecté
		BOOL m_goodParameterXilog;
	
		typedef std::queue<DevIOIEVTAction *> ActionQueue;
		ActionQueue m_actionQueue; ///< Liste des actions en cours

		USHORT m_timerId;

		static void timerHandlerIncomingCall( USHORT usTimerIndex, PVOID pvCtxtTimer );
		void timerHandlerIncomingCall( USHORT usTimerIndex );
		BOOL m_bAllocTimerIngomingCall;
};

//-----------------------------------------------------------------------------
/// @brief Représente la liste des équipements connectés.
/// Gère la queue des évenements à destination des équipements.
class DevIOIEVTEquipments
{
	private:
		typedef std::map<EquipmentId, DevIOIEVTEquipment> EquipmentList;

	public:	
		typedef EquipmentList::iterator EquipmentIterator;
		typedef std::pair<EquipmentIterator, bool> GetEquipmentResult;

		DevIOIEVTEquipments();
		~DevIOIEVTEquipments();

		// *** 
		// *** Fonctions volatiles (protégées) appelables depuis tous les threads ***
		// *** 

		/// @brief Usage réservé à DevIOScopedLockPtr
		volatile DevIOMutex & mutex() volatile;

		/// Démarrer le thread eventProcessing
		VOID startEventProcessing() volatile;

		/// Arrête et attend la fin du thread eventProcessing
		VOID stopEventProcessing() volatile;

		// Empiler un évenement de connection/déconnection
		VOID pushConnectDisconnectEvent( DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest ) volatile;

		// Empiler un évenement de d'auto-découverte
		VOID DevIOIEVTEquipments::pushDiscovery( DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest ) volatile;

		// Empiler un évenement de lecture/écriture de données
		VOID pushReadWriteDataEvent( DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest ) volatile;

		// Empiler un évenement de lecture d'historique
		VOID pushHistoricalEvent( DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest ) volatile;

		// Empiler un évenement d'appel entrant
		VOID pushIncomingCallEvent( const char* xmlFile ) volatile;
		VOID pushLerneEvent( const char* xmlFile ) volatile;
		VOID pushIjinusEvent( const char* ijinusFile, const char* equipmentAdress ) volatile;
		VOID pushNitrologEvent(const char* nitrologFile, const char* equipmentAdress) volatile;
		VOID pushProtightEvent( const char* file ) volatile;
		VOID pushXilogEvent( const char* xilogFile, const char* equipmentAdress ) volatile;
		VOID pushCasipEvent(const char* casipFile) volatile;
		VOID pushPcVueEvent( const char* xmlFile ) volatile;
		VOID pushTimerInterfaceEvent( const DevIOTimerEvent & event ) volatile;
		VOID pushSchneiderEvent( const char* zipFile) volatile;

		VOID pushHttpCmmandsEvent(const std::string& equipmentAdress, const std::string& requestId) volatile;
		VOID pushHttpNitrologEvent(std::map<std::string, std::string> query) volatile;
		VOID pushHttpIjinusEvent(std::map<std::string, std::string> query) volatile;
		VOID pushHttpCasipEvent(std::map<std::string, std::string> query) volatile;

		// *** 
		// *** Fonctions non volatiles (non protégées) appelables depuis le thread eventProcessing ***
		// *** 

		/// Positionne l'indicateur de demande d'arret du thread eventProcessing
		VOID quit();

		/// Retourne un itérateur sur l'équipement connecté dont l'adresse
		/// complète est passée en paramètres.
		EquipmentIterator find(const EquipmentId& id);

		/// Retourne un itérateur sur l'équipement connecté dont l'adresse
		/// complète est passée en paramètres.
		/// Si l'équipement n'existe pas, il est créé.
		GetEquipmentResult get(const EquipmentId& id);

		GetEquipmentResult get( const DevIOIEVTEquipment & equipment );

		/// Supprime l'équipement référencé par equipmentIterator
		EquipmentIterator erase( EquipmentIterator equipmentIterator );

		/// Retourne un itérateur sur le debut de la liste des équipements
		EquipmentIterator begin();

		/// Retourne un itérateur sur la fin de la liste des équipements
		EquipmentIterator end();

	private:
		VOID pushEvent( DevIOIEVTEvent * pEvent ) volatile;
		DevIOIEVTEvent * pullEvent() volatile;
		DWORD WINAPI eventProcessing(LPVOID lpParameter) volatile;

		typedef std::queue<DevIOIEVTEvent *> EventQueue;

		EquipmentList					m_equipments;

		volatile DevIO::kit::Thread		m_eventProcessingThread;
		volatile DevIOMutex				m_eventQueueMutex;
		volatile DevIOSemaphore			m_eventQueueSemaphore;
		EventQueue						m_eventQueue;	
		BOOL m_stopping; ///< Indicateur de demande d'arret du thread eventProcessing
		int m_incomingCallCounter;

};


typedef DevIOScopedLockPtr<DevIOIEVTEquipments> DevIOIEVTEquipmentsLocked; // Step 8
}}
#endif // DevIOIEVTEquipments_h
