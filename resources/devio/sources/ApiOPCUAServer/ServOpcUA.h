#ifndef _ServOpcUA_h_
#define _ServOpcUA_h_

#include "DevIOKitMutex.h"


//-----------------------------------------------------------------------------
// Types definitions
//-----------------------------------------------------------------------------
#pragma pack(1)
typedef	 struct	  s_OPCUAInit{			
	CHAR		ServerName[MAX_PATH+1]; // nom du serveur
	CHAR		Version[MAX_PATH+1];	 // version
	CHAR		Description[MAX_PATH+1]; // description
	BYTE		WriteSameValue;
	BYTE		HistoricalSupported;
}OPCUAINIT,	FAR *POPCUAINIT;

typedef	 struct		s_OPCUAEvent{
	CHAR			Name[MAX_PATH+1]; // nom de la var sur laquelle l'événement est rattaché
	CHAR			Path[MAX_PATH+1]; // chemin complet de la var sur laquelle l'événement est rattaché(260)
	ULONG			DevIOHandle;	
	FILETIME		Time;
	LONG		    Severity;
	LONG			MessageLength;
	LONG			NbValeurs;				// Nombre de valeurs associées à l'événement
}OPCUAEVENT,	FAR *POPCUAEVENT;

typedef	 struct		s_OPCUAInfoVar{
	CHAR			Name[MAX_PATH+1]; // nom long de la var 
	CHAR			Path[MAX_PATH+1]; // chemin complet de la var (260)
	BYTE			Writable ;	     // type d'acces (R,W,RW)
	BYTE			Format;		     // type de var (bool, int .....;)
	BYTE			DevIOType;
	ULONG			DevIOHandle;	
    _OPCDEVIO_VALUE Value; // valeur de la var
	USHORT			State;		// Etat de la var
	FILETIME		Time;
	CHAR			Address[DEVIO_LEN_ADDRESS+1];
	CHAR			EquipmentParameters[DEVIO_LEN_PARAMETERS + 1];
	BYTE			IsHistory;
	BYTE			HasLowerBound;
	BYTE			HasUpperBound;
	ULONG			Periodicity;
	DOUBLE			LowerBound;
	DOUBLE			UpperBound;
	USHORT			TypeRecord;
	BYTE			HistoValue;
}OPCUAINFOVAR,	FAR *POPCUAINFOVAR;

typedef	 struct	  s_OPCUAHeaderPacket{
	USHORT Len;
	CHAR   Code;
}OPCUAHEADERPACKET,	FAR *POPCUAHEADERPACKET;

typedef	 struct	  s_OPCUAPacket{
	OPCUAHEADERPACKET Header;
	union {
		OPCUAINIT	 Init;
		OPCUAINFOVAR InfoVar;
		OPCUAEVENT	 Event;
	};
}OPCUAPACKET,	FAR *POPCUAPACKET;

typedef	 struct	  s_OPCUAPacketAndBuffer{
	OPCUAPACKET Packet;
	BYTE* Buffer;
	int   BufferLength;
}OPCUAPACKETANDBUFFER,	FAR *POPCUAPACKETANDBUFFER;

#pragma pack()

enum OPCUA_PACKET_CODE {
		PACKET_KEEPALIVE,
		PACKET_INIT,
		PACKET_CREATE_INFOVAR,
		PACKET_WRITE_INFOVAR,
		PACKET_WRITE_PERIODICITY,
		PACKET_WRITE_ALARM_LOWER_BOUND,
		PACKET_WRITE_ALARM_UPPER_BOUND,
		PACKET_EVENT,
		PACKET_STOP,
		PACKET_END_CREATE,
};


typedef std::map<ULONG, OPCINFOVAR>		MAP_OPCINFOVAR;
typedef std::map<std::string, ULONG>	MAP_OPCINDEX_PATHNAME;
typedef std::map<ULONG, ULONG>			MAP_OPCINDEX_DEVIOHANDLE;



//-----------------------------------------------------------------------------
// Constants
//-----------------------------------------------------------------------------
#define SIZE_OF_RECEIVE_BUFFER	5120 
#define MAX_SIZE_OF_PACKET		0xFFFF

//-----------------------------------------------------------------------------
// Globals 
//-----------------------------------------------------------------------------

class OPCUaMutex : private DevIONonCopiable
{
	public:
		OPCUaMutex()
		{
			InitializeCriticalSection( &m_criticalSection );
		}

		~OPCUaMutex()
		{
			DeleteCriticalSection( &m_criticalSection );
		}

	private:
		void acquire() volatile
		{
			EnterCriticalSection( const_cast<CRITICAL_SECTION *>(&m_criticalSection) );
		}

		bool tryAcquire() volatile
		{
			return TryEnterCriticalSection( const_cast<CRITICAL_SECTION *>(&m_criticalSection) ) != FALSE;
		}

		void release() volatile
		{
			LeaveCriticalSection( const_cast<CRITICAL_SECTION *>(&m_criticalSection) );
		}

		CRITICAL_SECTION m_criticalSection;

	friend class OPCUaScopedLock;
	friend class OPCUaScopedUnlock;
};

class OPCUaScopedLock : private DevIONonCopiable
{
	public:
		OPCUaScopedLock(volatile OPCUaMutex & mutex)
			: m_mutex( mutex )
		{
			m_mutex.acquire();
			m_locked = true;
		}

		OPCUaScopedLock(volatile OPCUaMutex & mutex, bool)
			: m_mutex( mutex )
		{
			m_locked = m_mutex.tryAcquire();
		}

		~OPCUaScopedLock()
		{
			if (m_locked)
				m_mutex.release();
		}

		bool locked() const
		{
			return m_locked;
		}

	private:
		volatile OPCUaMutex & m_mutex;
		bool m_locked;
};

class OPCUaScopedUnlock : private DevIONonCopiable
{
	public:
		OPCUaScopedUnlock(volatile OPCUaMutex & mutex)
			: m_mutex( mutex )
		{
			m_mutex.release();
		}

		~OPCUaScopedUnlock()
		{
			m_mutex.acquire();
		}

	private:
		volatile OPCUaMutex & m_mutex;
};

SOCKET  ServerSocket = INVALID_SOCKET;
HANDLE  ServerModuleProcessMonitoringThreadHandle = NULL;
HANDLE  ServerModuleActivityMonitoringThreadHandle = NULL;
HANDLE  ServerModuleReceiveThreadHandle = NULL;
HANDLE  ServerModuleMonitoringSemaphore = NULL;
HANDLE  ServerModuleActivityMonitoringSemaphore = NULL;
HANDLE  ClientRequestsProcessingThreadHandle = NULL;
OPCINIT InitStructure;
MAP_OPCINFOVAR		         VarList;
MAP_OPCINDEX_PATHNAME		 OpcIndexListByPathName;
MAP_OPCINDEX_DEVIOHANDLE	 OpcIndexListByDevioHandle;
BOOL	OPCUAIsInitialized = false;
std::queue<OPCUAPACKETANDBUFFER>   RequestsQueue;
OPCUaMutex VarListMutex;
OPCUaMutex RequestsQueueMutex;
DevIOSemaphore EventClientRequestSemaphore;
HANDLE	ServerModuleHandle = NULL;


//-----------------------------------------------------------------------------
// Internal Functions
//-----------------------------------------------------------------------------
int OPCUAResetServerModule();
int OPCUALoadAndConnectServerModule();
int OPCUAConnectServerModule();
int OPCUAServerModuleMonitoring();
DWORD WINAPI OPCUAServerModuleProcessMonitoringThread (void *arg);
DWORD WINAPI OPCUAServerModuleActivityMonitoringThread (void *arg);
DWORD WINAPI OPCUAServerModuleReceiveThread (void *arg);
DWORD WINAPI OPCUAClientRequestsProcessingThread (void *arg);
bool OPCUAClientRequestProcessing (OPCUAPACKET packet);
void OPCUAOpcToOpcUA(OPCUAINFOVAR& opcUAInfoVar, const OPCINFOVAR& opcInfoVar);
void OPCUAOpcToOpcUA (OPCUAEVENT& opcUAEvent, const OPCEVENT& opcEvent);
HANDLE OPCUALoadServerModule(CHAR *serverModulePathName);
bool OPCUASendInitRequest();
bool OPCUASendKeepAlive ();
bool OPCUASendStopRequest();



#endif