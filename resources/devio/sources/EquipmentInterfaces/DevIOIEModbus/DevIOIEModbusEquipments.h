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

#ifndef DevIOIEModbusEquipments_h
#define DevIOIEModbusEquipments_h

#define INCL_BASE
#include <windows.h>	      

extern "C"
{
#include "DevIO.h"
#include "DevIOKit.h"
#include "DevIOIEDLLModbus.h"
}

#include "DevIOKitAutoRequest.h"
#include "DevIOKitMutex.h"
#include "DevIOKitMemory.h"
#include "DevIOKitThreads.h"
#include "DevIOIEModbusEquipmentId.h"

#include <set>
#include <map>
#include <queue>

#include <curl/curl.h>

class DevIOIEModbusAction;
class DevIOIEModbusEvent;

class DevIOIEModbusActionList;
class DevIOIEModbusActionListIterator {
public:
	std::pair<ULONG,DevIOIEModbusAction *>* operator->();

	bool operator==(const DevIOIEModbusActionListIterator &right) const;
	bool operator!=(const DevIOIEModbusActionListIterator &right) const;

	DevIOIEModbusActionListIterator operator++();

private:
	typedef std::map<ULONG,DevIOIEModbusAction *> ActionMap;
	typedef std::vector<std::pair<ULONG,DevIOIEModbusAction *> > ActionList;

	DevIOIEModbusActionListIterator(ActionMap::iterator it);
	DevIOIEModbusActionListIterator(ActionList::iterator it);

	ActionMap::iterator m_actionMapIterator;
	ActionList::iterator m_actionListIterator;
	bool m_multi;

	friend class DevIOIEModbusActionList;
};

class DevIOIEModbusActionList {
public:
	DevIOIEModbusActionList(bool multi);
	~DevIOIEModbusActionList();

	typedef std::map<ULONG,DevIOIEModbusAction *> ActionMap;
	typedef std::vector<std::pair<ULONG,DevIOIEModbusAction *> > ActionList;

	std::pair<DevIOIEModbusActionListIterator,bool> insert(std::pair<ULONG,DevIOIEModbusAction *> &v);
	void erase(DevIOIEModbusActionListIterator it);
	DevIOIEModbusActionListIterator find(ULONG k) const;

	DevIOIEModbusActionListIterator begin();
	DevIOIEModbusActionListIterator end();

	bool empty() const;
	size_t size() const;

private:
	DevIOSharedPtr<ActionMap> m_actionMap;
	DevIOSharedPtr<ActionList> m_actionList;

	friend class DevIOIEModbusActionListIterator;
};

//-----------------------------------------------------------------------------
/// @brief Représente un équipement connecté
class DevIOIEModbusEquipment
{
	public:
		DevIOIEModbusEquipment(
			PUCHAR pszChannelInterface,
			PUCHAR pszChannelAddress,
			PUCHAR pszEquipmentAddress,
			PUCHAR pszEquipmentCallAddress
			);

		DevIOIEModbusEquipment(const EquipmentId & id);

		~DevIOIEModbusEquipment();

		EquipmentId id() const { return m_id; }

		/// Commence une nouvelle action. Si une action est déja en cours,
		/// la nouvelle action est mise en attente.
		VOID startAction(DevIOIEModbusAction * pAction, ULONG rid = 0);

		/// Continue l'action en cours. Si l'action en cours se termine,
		/// commence les actions en attente.
		VOID processEvent(PDEVIOIEDLLSENDRECEIVE pModbusEvent);
		VOID processEvent(PDEVIO_SRV_READWRITE pReadWriteRequest);
		VOID processConnectEvent();
		VOID processTimerEvent();
		VOID processFtpTransfer(CURLcode result);

		/// Indique que l'équipement a fini toutes ses actions en cours,
		/// et qu'il est déconnecté. Il doit donc être retiré de la liste
		/// des équipements connectés.
		BOOL mustBeDeleted() const;

		/// Positionne l'indicateur de connexion entrante
		VOID incomingConnection(BOOL isConnected);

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

		BOOL wantToDisconnect() const { return m_wantToDisconnect; }
		void wantToDisconnect(BOOL d) { m_wantToDisconnect = d; }

		const std::string & channelInterface() const;
		const std::string & channelAddress() const;
		const std::string & equipmentAddress() const;
		const std::string & equipmentCallAddress() const;
		VOID updateEquipmentAddress(PUCHAR pszEquipmentAddress);
		VOID setHandle( _DEVIO_OBJECT_HANDLE h ) { m_handle = h; }
		VOID setTimeout( ULONG ulTimeOut ) { m_timeout = ulTimeOut; if ( m_timeout == 0 ) m_timeout = ~0; }
		ULONG timeout() const { return m_timeout; }

		BOOL equipmentParameters(PDEVIO_SRV_IOCTRL_EQUIPMENT connectRequest);
		const std::string & equipmentParameters() const;

		BYTE modbusAddress() const;
		VOID setFtpAddressAndMask(UCHAR b1, UCHAR b2, UCHAR b3, UCHAR b4, USHORT mask);
		std::string ftpAddress() const;
		bool ftpOk() const { return m_FTPok; }
		std::string ftpUser() const { return m_ftpUser; }
		std::string ftpPassword() const { return m_ftpPassword; }
		void beginHisto() { m_nbHistoInSession += 1; }
		int nbHistoInSession() const { return m_nbHistoInSession; }
		bool baseOne() const { return m_baseOne != FALSE; }
		bool noDisconnectOnError() const { return m_noDisconnectOnError != FALSE; }

		ULONG socket() const { return m_socket; }
		void socket(ULONG s) { m_socket = s; }

	private:
		BOOL startNextAction();

		EquipmentId m_id;

		std::string m_szChannelInterface;
		std::string m_szChannelAddress;
		std::string m_szEquipmentAddress;
		std::string m_szEquipmentCallAddress;
		std::string m_szEquipmentParameters;

		BYTE	m_modbusAddress;
		USHORT	m_modbusFrameSize;
		BOOL	m_extendedFrameSupported;
		USHORT	m_extendedFrameIndex;
		ULONG	m_timeout;
		_DEVIO_OBJECT_HANDLE m_handle;

		BOOL m_wantToDisconnect;
		BOOL m_incomingConnection;	///< Indique si l'équipement est en cours de connection entrante
		BOOL m_connected;			///< Indique si l'équipement est connecté
		BOOL m_stopping;			///< Indicateur de demande d'arret du thread eventProcessing.
									///< Indique que l'équipement ne doit plus être connecté
		BOOL m_baseOne;
		BOOL m_noDisconnectOnError;

		//typedef std::map<ULONG,DevIOIEModbusAction *> ActionMap;
		//typedef ActionMap::iterator ActionIterator;
		//typedef std::pair<ActionIterator, bool> ActionResult;
		typedef DevIOIEModbusActionListIterator ActionIterator;
		typedef std::pair<DevIOIEModbusActionListIterator, bool> ActionResult;

		// ActionMap	m_actionMap; ///< Liste des actions en cours
		DevIOIEModbusActionList	m_actionList; ///< Liste des actions en cours
		ULONG		m_currentRID;

		union {
		UCHAR		m_FTPAddressIpV4[4];
		ULONG		m_FTPAddressIpV4_L;
		};
		USHORT		m_FTPNetMask;
		bool		m_FTPok;
		std::string m_ftpUser;
		std::string m_ftpPassword;
		int			m_nbHistoInSession;

		ULONG m_socket;
};

//-----------------------------------------------------------------------------
/// @brief Représente la liste des équipements connectés.
/// Gère la queue des évenements à destination des équipements.
class DevIOIEModbusEquipments
{
	private:
		typedef std::map<EquipmentId, DevIOIEModbusEquipment> EquipmentList;

	public:
		typedef EquipmentList::iterator EquipmentIterator;
		typedef std::pair<EquipmentIterator, bool> GetEquipmentResult;

		DevIOIEModbusEquipments();
		~DevIOIEModbusEquipments();

		// *** 
		// *** Fonctions volatiles (protégées) appelables depuis tous les threads ***
		// *** 

		/// @brief Usage réservé à DevIOIEModbusScopedLockPtr
		volatile DevIOMutex & mutex() volatile;

		/// Démarrer le thread eventProcessing
		VOID startEventProcessing() volatile;

		/// Arrête et attend la fin du thread eventProcessing
		VOID stopEventProcessing() volatile;

		// Empiler un évenement de connection/déconnection
		VOID pushConnectDisconnectEvent(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest) volatile;

		// Empiler un évenement de lecture/écriture de données
		VOID pushReadWriteDataEvent(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest) volatile;

		// Empiler un évenement d'historiques
		VOID pushHistoricalEvent(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest) volatile;

		// Empiler un évenement modbus
		VOID pushModbusEvent(PDEVIOIEDLLSENDRECEIVE psReceive) volatile;

		// Empiler un évenement timer
		VOID pushTimerEvent() volatile;

		// Empiler un évenement de fin de transfer
		VOID pushFtpTransferEnded(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, CURLcode result) volatile;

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

		GetEquipmentResult get(const DevIOIEModbusEquipment & equipment);

		/// Supprime l'équipement référencé par equipmentIterator
		EquipmentIterator erase(EquipmentIterator equipmentIterator);

		/// Retourne un itérateur sur le debut de la liste des équipements
		EquipmentIterator begin();

		/// Retourne un itérateur sur la fin de la liste des équipements
		EquipmentIterator end();

	private:
		VOID pushEvent(DevIOIEModbusEvent * pEvent) volatile;
		DevIOIEModbusEvent * pullEvent() volatile;
		DWORD WINAPI eventProcessing(LPVOID lpParameter) volatile;
		static void timerHandler( USHORT usTimerHandle, PVOID pvCtxtTimer );
		void timerHandler( USHORT usTimerHandle );

		typedef std::queue<DevIOIEModbusEvent *> EventQueue;

		EquipmentList					m_equipments;

		volatile DevIO::kit::Thread		m_eventProcessingThread;
		volatile DevIOMutex				m_eventQueueMutex;
		volatile DevIOSemaphore			m_eventQueueSemaphore;
		EventQueue						m_eventQueue;

		USHORT m_timerId;

		BOOL m_stopping; ///< Indicateur de demande d'arret du thread eventProcessing
};

typedef DevIOScopedLockPtr<DevIOIEModbusEquipments> DevIOIEModbusEquipmentsLocked;

#endif // DevIOIEModbusEquipments_h
