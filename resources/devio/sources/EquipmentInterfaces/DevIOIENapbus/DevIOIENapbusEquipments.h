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

#ifndef DevIOIENapbusEquipments_h
#define DevIOIENapbusEquipments_h

#define INCL_BASE
#include <windows.h>	      

#include "DevIO.h"
#include "DevIOKit.h"
#include "DevIoKitAutoRequest.h"
#include "DevIOIENapbusSendReceive.h"
#include "DevIOKitThreads.h"
#include "DevIOIENapbusEquipmentId.h"

#include <map>
#include <queue>

class DevIOIENapbusAction;
class DevIOIENapbusEvent;
class DevIOIENapbusChannelId;
class DevIOTimerEvent;

//-----------------------------------------------------------------------------
/// @brief Représente un équipement connecté
class DevIOIENapbusEquipment
{
	public:
		DevIOIENapbusEquipment(
			PUCHAR pszChannelInterface,
			PUCHAR pszChannelAddress,
			PUCHAR pszEquipmentAddress,
			PUCHAR pszEquipmentCallAddress
			);

		DevIOIENapbusEquipment(const EquipmentId & id);

		~DevIOIENapbusEquipment();

		EquipmentId id() const { return m_id; }
		/// Commence une nouvelle action. Si une action est déja en cours,
		/// la nouvelle action est mise en attente.
		VOID startAction(DevIOIENapbusAction * pAction);

		/// Continue l'action en cours. Si l'action en cours se termine,
		/// commence les actions en attente.
		VOID processEvent(PDevIOIENapbusSendReceive pModbusEvent);

		/// Indique que l'équipement a fini toutes ses actions en cours,
		/// et qu'il est déconnecté. Il doit donc être retiré de la liste
		/// des équipements connectés.
		BOOL mustBeDeleted() const;

		/// Positionne l'indicateur de connexion entrante
		VOID incomingConnection(const std::string & equipmentAddress, BOOL isConnected);

		/// Retourne l'indicateur de connexion entrante
		BOOL incomingConnection() const;
		BOOL incomingConnectionConnected() const;

		/// Positionne l'indicateur de connexion
		VOID connected(BOOL isConnected);

		/// Retourne l'indicateur de connexion
		BOOL connected() const;

		BOOL connectToModbusLayer();
		VOID disconnectFromModbusLayer();

		const std::string & channelInterface() const;
		const std::string & channelAddress() const;
		const std::string & equipmentAddress() const;
		const std::string & equipmentCallAddress() const;
		VOID updateEquipmentCallAddress(PUCHAR pszEquipmentCallAddress);

		BOOL equipmentParameters(PUCHAR pszEquipmentParameters, ULONG ulResponseTimeout, USHORT usMaxRetry, PUCHAR pszUser, PUCHAR pszPassword64);
		const std::string & equipmentParameters() const;
		const std::string & actualEquipmentParameters() const;
		const std::string & user() const;
		std::string password() const;

		ULONG responseTimeout() const;
		ULONG endFrameTimeout() const;
		ULONG endFrameRetry() const;
		USHORT maxRetry() const;

		BYTE modbusAddress() const;
		bool typeIs(const std::string & testedType) const;

		VOID napbusFrameSize(USHORT aNapbusFrameSize);
		USHORT napbusFrameSize() const;
		BOOL extendedFrameSupported() const;
		USHORT getNewExtendedFrameIndex();

		BOOL skipAlarmAcknowledge() const;
		VOID setSkipAlarmAcknowledge();
		bool useDesc() const { return m_useDesc; }
		bool recordOp() const { return m_recordOp; }
		bool disconnectOnMaxEchanges() const { return m_disconnectOnMaxEchanges; }

		static const USHORT modbusAdrFctAndBccSize;

	private:
		VOID startNextAction();
		VOID addActualEquipmentParameters();

		EquipmentId m_id;
		std::string m_szChannelInterface;
		std::string m_szChannelAddress;
		std::string m_szEquipmentAddress;
		std::string m_szEquipmentCallAddress;
		std::string m_szEquipmentParameters;
		std::string m_szActualEquipmentParameters;
		std::string m_szUser;
		std::string m_szPassword64;

		ULONG	m_ulResponseTimeout;
		ULONG	m_ulEndFrameTimeout;
		ULONG	m_ulEndFrameRetry;
		USHORT	m_usMaxRetry;

		BYTE	m_modbusAddress;
		USHORT	m_napbusFrameSize;
		BOOL	m_extendedFrameSupported;
		USHORT	m_extendedFrameIndex;

		BOOL m_incomingConnection;			///< Indique si l'équipement est en cours de connection entrante
		BOOL m_incomingConnectionConnected;	///< Indique si l'équipement est connecté en fin de connection entrante
		BOOL m_connected;					///< Indique si l'équipement est connecté
		BOOL m_connectedToModbusLayer;		///< Indique si l'équipement est connecté à la couche modbus
		BOOL m_skipAlarmAcknowledge;		///< Indique qu'il y a eu une erreur de lecture des alarmes
											///< depuis la dernière ouverture de session.
		bool m_useDesc;						///< Utilisation de la description des donnée pour l'AD
		bool m_recordOp;					///< Utilise l'opération pour les liens d'historiques
		bool m_disconnectOnMaxEchanges;

		typedef std::queue<DevIOIENapbusAction *> ActionQueue;
		ActionQueue m_actionQueue; ///< Liste des actions en cours

		static PCSTR m_confFileNamePrefix;
		static PCSTR m_confFileNameExtension;
};

//-----------------------------------------------------------------------------
/// @brief Représente la liste des équipements connectés.
/// Gère la queue des évenements à destination des équipements.
class DevIOIENapbusEquipments
{
	private:
		typedef std::map<EquipmentId, DevIOIENapbusEquipment> EquipmentList;

	public:
		typedef EquipmentList::iterator EquipmentIterator;
		typedef std::pair<EquipmentIterator, bool> GetEquipmentResult;

		DevIOIENapbusEquipments();
		~DevIOIENapbusEquipments();

		// *** 
		// *** Fonctions volatiles (protégées) appelables depuis tous les threads ***
		// *** 

		/// @brief Usage réservé à DevIOIENapbusEquipmentsLocked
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

		// Empiler un évenement de lecture/écriture de fichier
		VOID pushReadWriteFileEvent(DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest) volatile;

		// Empiler un évenement d'auto-découverte
		VOID pushDiscoveryEvent(DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest) volatile;

		// Empiler un évenement modbus
		VOID pushModbusEvent(PDevIOIENapbusSendReceive psReceive) volatile;

		// Empiler un évenement de canal
		VOID pushChannelEvent(DevIOAutoRequest<DEVIO_SRV_SEND> channelData) volatile;

		// Empiler un évenement de timer
		VOID pushTimerEvent(const DevIOIENapbusChannelId & channelId, const DevIOTimerEvent & timerEvent) volatile;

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

		GetEquipmentResult get(const DevIOIENapbusEquipment & equipment);

		/// Supprime l'équipement référencé par equipmentIterator
		EquipmentIterator erase(EquipmentIterator equipmentIterator);

		/// Retourne un itérateur sur le debut de la liste des équipements
		EquipmentIterator begin();

		/// Retourne un itérateur sur la fin de la liste des équipements
		EquipmentIterator end();

	private:
		void clean() volatile;
		VOID pushEvent(DevIOIENapbusEvent * pEvent) volatile;
		DevIOIENapbusEvent * pullEvent() volatile;
		DWORD eventProcessing(LPVOID lpParameter) volatile;

		typedef std::queue<DevIOIENapbusEvent *> EventQueue;

		EquipmentList			m_equipments;

		volatile DevIO::kit::Thread		m_eventProcessingThread;
		volatile DevIOMutex				m_eventQueueMutex;
		volatile DevIOSemaphore			m_eventQueueSemaphore;
		EventQueue						m_eventQueue;

		BOOL m_stopping; ///< Indicateur de demande d'arret du thread eventProcessing
};

typedef DevIOScopedLockPtr<DevIOIENapbusEquipments> DevIOIENapbusEquipmentsLocked;

#endif // DevIOIENapbusEquipments_h
