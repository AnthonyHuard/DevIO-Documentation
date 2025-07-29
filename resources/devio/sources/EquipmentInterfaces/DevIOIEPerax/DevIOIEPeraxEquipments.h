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

#ifndef DevIOIEPeraxEquipments_h
#define DevIOIEPeraxEquipments_h

#define INCL_BASE
#include <windows.h>	      

extern "C"
{
#include "DevIO.h"
#include "DevIOKit.h"
#include "DevIOIEDLLModbus.h"
}

#include "DevIOKitAutoRequest.h"

#include <set>
#include <map>
#include <queue>
#include <stdlib.h>

class DevIOIEPeraxAction;
class DevIOIEPeraxEvent;

//-----------------------------------------------------------------------------
/// @brief Représente un équipement connecté
class DevIOIEPeraxEquipment
{
	public:	
		enum PeraxDeviceType {
			e_P400XI = 6,
			e_P200XM = 5,
			e_P200V4 = 4,
			e_P16XT = 1,
			e_Unknown = 0
		};

		DevIOIEPeraxEquipment(
			PUCHAR pszChannelInterface,
			PUCHAR pszChannelAddress,
			PUCHAR pszEquipmentAddress,
			PUCHAR pszEquipmentCallAddress
			);

		~DevIOIEPeraxEquipment();

		/// L'opérateur de comparaison strict permet de trier les équipements  = Operator strict comparison can sort equipment
		/// en fonction de leurs adresses. = Depending on their addresses.
		bool operator<(const DevIOIEPeraxEquipment & rhs) const;

		/// Commence une nouvelle action. Si une action est déja en cours,
		/// la nouvelle action est mise en attente.				
		VOID startAction(DevIOIEPeraxAction * pAction);	

		/// Continue l'action en cours. Si l'action en cours se termine,
		/// commence les actions en attente.
		VOID processEvent(PDEVIOIEDLLSENDRECEIVE pModbusEvent);	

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

		/// Positionne l'indicateur de demande d'arret du thread eventProcessing
		VOID quit();

		/// Retourne l'indicateur de demande d'arret du thread eventProcessing
		BOOL stopping() const;

		const std::string & channelInterface() const;
		const std::string & channelAddress() const;
		const std::string & equipmentAddress() const;
		const std::string & equipmentCallAddress() const;
		VOID updateEquipmentAddress(PUCHAR pszEquipmentAddress);
		VOID setHandle( _DEVIO_OBJECT_HANDLE h ) { m_handle = h; }
		VOID setTimeout( ULONG ulTimeOut ) { m_timeout = ulTimeOut; if ( m_timeout == 0 ) m_timeout = ~0; }
		ULONG timeout() const { return m_timeout; }
		BOOL noSignal() const { return m_noSignal; }

		BOOL equipmentParameters(PUCHAR pszEquipmentParameters);
		const std::string & equipmentParameters() const;
		const std::string & actualEquipmentParameters() const;

		PeraxDeviceType peraxDeviceType() const;
		VOID peraxDeviceType(PeraxDeviceType deviceType);

		//data get the state that Logbook is waiting close file or not
		BOOL waitingCloseLogData() const;
		//data set the state that Logbook is waiting close file or not
		VOID waitingCloseLogData(BOOL isWaiting);

		BYTE modbusAddress() const;
		VOID modbusAddress( BYTE modbusAddr );

		SHORT yearOffset() const { return m_yearOffset; }

		ULONG socket() const { return m_socket; }
		void socket(ULONG s) { m_socket = s; }

	private:
		VOID startNextAction();

		std::string m_szChannelInterface;
		std::string m_szChannelAddress;
		std::string m_szEquipmentAddress;
		std::string m_szEquipmentCallAddress;
		std::string m_szEquipmentParameters;
		PeraxDeviceType m_peraxDeviceType;  //store device type request from devio studio
		//data store the state that Logbook is waiting close file or not
		BOOL m_isWaitingCloseReadLogData;


		BYTE	m_modbusAddress;
		ULONG	m_timeout;
		_DEVIO_OBJECT_HANDLE m_handle;

		BOOL m_incomingConnection;	///< Indique si l'équipement est en cours de connection entrante
		BOOL m_connected;			///< Indique si l'équipement est connecté
		BOOL m_noSignal;			///< Indique qu'il ne faut pas demander l'adresse modbus
		BOOL m_stopping;			///< Indicateur de demande d'arret du thread eventProcessing.
									///< Indique que l'équipement ne doit plus être connecté
		SHORT m_yearOffset;

		ULONG m_socket;

		typedef std::queue<DevIOIEPeraxAction *> ActionQueue;
		ActionQueue m_actionQueue; ///< Liste des actions en cours
};

inline
const std::string & DevIOIEPeraxEquipment::equipmentParameters() const
{
	return m_szEquipmentParameters;
}

//function to get access private member:  m_peraxDeviceType which is store device type like
//     => P400XI=6, P200XM=5, or P16XT=1 as UCHAR
inline
DevIOIEPeraxEquipment::PeraxDeviceType DevIOIEPeraxEquipment::peraxDeviceType() const
{
	return m_peraxDeviceType;
}

//Function to set the peraxDevice type if any change or missing from the server
inline
VOID DevIOIEPeraxEquipment::peraxDeviceType(PeraxDeviceType deviceType){
	m_peraxDeviceType = deviceType;
}

//data get the state that Logbook is waiting close file or not
inline
BOOL DevIOIEPeraxEquipment::waitingCloseLogData() const {
	return m_isWaitingCloseReadLogData;
}


//data set the state that Logbook is waiting close file or not
inline
VOID DevIOIEPeraxEquipment::waitingCloseLogData(BOOL isWaiting) {
	m_isWaitingCloseReadLogData = isWaiting;
}


inline
BYTE DevIOIEPeraxEquipment::modbusAddress() const
{
	return m_modbusAddress;
}

//Function to set the Modbus Address if any change or missing from the server
inline
VOID DevIOIEPeraxEquipment::modbusAddress(BYTE modbusAddr){
	m_modbusAddress = modbusAddr;
}


//-----------------------------------------------------------------------------
/// @brief Représente la liste des équipements connectés.
/// Gère la queue des évenements à destination des équipements.
class DevIOIEPeraxEquipments
{
	private:
		typedef std::set<DevIOIEPeraxEquipment> EquipmentList;

	public:	
		typedef EquipmentList::iterator EquipmentIterator;
		typedef std::pair<EquipmentIterator, bool> GetEquipmentResult;

		DevIOIEPeraxEquipments();
		~DevIOIEPeraxEquipments();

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
		VOID pushConnectDisconnectEvent(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest) volatile;

		// Empiler un évenement de lecture/écriture de données
		VOID pushReadWriteDataEvent(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest) volatile;

		// Empiler un évenement de lecture/écriture de l'heure équipement
		VOID pushReadWriteTimeEvent(DevIOAutoRequest<DEVIO_SRV_TIME> timeRequest) volatile;

		// Empiler un évenement de lecture d'historique
		VOID pushHistoricalEvent(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest) volatile;

		// Empiler un évenement modbus
		VOID pushModbusEvent(PDEVIOIEDLLSENDRECEIVE psReceive) volatile;

		// *** 
		// *** Fonctions non volatiles (non protégées) appelables depuis le thread eventProcessing ***
		// *** 

		/// Positionne l'indicateur de demande d'arret du thread eventProcessing
		VOID quit();

		/// Retourne un itérateur sur l'équipement connecté dont l'adresse
		/// complète est passée en paramètres.
		EquipmentIterator find(
			PUCHAR pszChannelInterface,
			PUCHAR pszChannelAddress,
			PUCHAR pszEquipmentAddress,
			PUCHAR pszEquipmentCallAddress
			);

		/// Retourne un itérateur sur l'équipement connecté dont l'adresse
		/// complète est passée en paramètres.
		/// Si l'équipement n'existe pas, il est créé.
		GetEquipmentResult get(
			PUCHAR pszChannelInterface,
			PUCHAR pszChannelAddress,
			PUCHAR pszEquipmentAddress,
			PUCHAR pszEquipmentCallAddress
			);

		GetEquipmentResult get(const DevIOIEPeraxEquipment & equipment);

		/// Supprime l'équipement référencé par equipmentIterator
		EquipmentIterator erase(EquipmentIterator equipmentIterator);

		/// Retourne un itérateur sur le debut de la liste des équipements
		EquipmentIterator begin();

		/// Retourne un itérateur sur la fin de la liste des équipements
		EquipmentIterator end();

		int incomingCallCounter();

	private:
		VOID pushEvent(DevIOIEPeraxEvent * pEvent) volatile;
		DevIOIEPeraxEvent * pullEvent() volatile;
		static DWORD WINAPI eventProcessing(LPVOID lpParameter);
		static void timerHandler( USHORT usTimerHandle, PVOID pvCtxtTimer );
		void timerHandler( USHORT usTimerHandle );

		typedef std::queue<DevIOIEPeraxEvent *> EventQueue;

		EquipmentList					m_equipments;

		volatile HANDLE					m_eventProcessingThread;
		volatile DevIOMutex		m_eventQueueMutex;
		volatile DevIOSemaphore 	m_eventQueueSemaphore;
		EventQueue						m_eventQueue;	
		BOOL m_stopping; ///< Indicateur de demande d'arret du thread eventProcessing
		int m_incomingCallCounter;
};


typedef DevIOScopedLockPtr<DevIOIEPeraxEquipments> DevIOIEPeraxEquipmentsLocked; // Step 8

#endif // DevIOIEPeraxEquipments_h
