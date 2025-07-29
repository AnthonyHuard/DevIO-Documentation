//----------------------------------------------------------------------------
//    NOM DU FICHIER :
//       ServOpc.cpp 
//
//    DESCRIPTION :
//			Fct du serveur OPC
//
//    FONCTIONS   :
//       
//    REFERENCES  :
//       Technilog Gif-sur-Yvette.
//          B.Greco - 23/05/2002 Création.
//----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Liste des includes
//----------------------------------------------------------------------------
#include "stdafx.h"

#define _INTERFSERVOPC_
#include <DevioOPCServer.h>
#include <DevIOCreateThread.h>
#include <string>
#include <locale>
#include <stack>
#include <memory>

class OPCMutex
{
	public:
		OPCMutex() {
			InitializeCriticalSection( &m_criticalSection );
		}

		~OPCMutex() {
			DeleteCriticalSection( &m_criticalSection );
		}

	private:
		void acquire() volatile {
			EnterCriticalSection( const_cast<CRITICAL_SECTION *>(&m_criticalSection) );
		}

		void release() volatile {
			LeaveCriticalSection( const_cast<CRITICAL_SECTION *>(&m_criticalSection) );
		}

		CRITICAL_SECTION m_criticalSection;

	friend class OPCScopedLock;
	friend class OPCScopedUnlock;
};

class OPCScopedLock {
	public:
		OPCScopedLock(volatile OPCMutex & mutex)
			: m_mutex( mutex ) {
			m_mutex.acquire();
		}

		~OPCScopedLock() {
			m_mutex.release();
		}

	private:
		volatile OPCMutex & m_mutex;

	friend class OPCScopedUnlock;
};

class OPCScopedUnlock {
	public:
		OPCScopedUnlock(volatile OPCScopedLock & sl)
			: m_sl( sl ) {
			m_sl.m_mutex.release();
		}

		~OPCScopedUnlock() {
			m_sl.m_mutex.acquire();
		}

	private:
		volatile OPCScopedLock & m_sl;
};


#include <olectl.h>

#include <map>
#include <list>

extern "C"
{
#include "servren.h"
#include "serv.h"
}

//ED-CT (suite Elyo et performance OPC)
typedef std::map<DWORD, ULONG> HANDLE_OPC_DEVIO_MAP ;
HANDLE_OPC_DEVIO_MAP aHandleOPCDevIOMap ;

class Tag;
typedef std::map<ULONG,SOCmnPointer<Tag> > DEVIO_TAG_MAP;
DEVIO_TAG_MAP aDevioTagMap;



typedef std::map<ULONG, ULONG> DEVIO_OPC_HANDLE_MAP;
DEVIO_OPC_HANDLE_MAP DevioOpcHandleList;



BOOL bStarted;

//----------------------------------------------------------------------------
typedef	 struct	  s_INFONOEUD{			
	CHAR	aucNomNoeud[OPCDEVIO_LEN_OBJECT_NAME+1]; // nom du noeud Max 50 caract
}INFONOEUD,	FAR *PINFONOEUD;

#define MAX_NOEUD 10
typedef	 struct	  s_NOEUD{			
	INFONOEUD stInfoNoeud[MAX_NOEUD+1]; 
	USHORT		usNbNiveauNoeud;
}NOEUD,	FAR *PNOEUD;

//-----------------------------------------------------------------------------
// Numero d'enreg
//----------------------------------------------------------------------------

#define MAX_CLSID 5
CLSID aCLSID_OPCServer[MAX_CLSID] = {
	{ 0x89e02a72, 0x282a, 0x11d9, { 0x9b, 0x7a, 0x0, 0x80, 0xc8, 0xc1, 0xa4, 0x6c } },
	{ 0x89e02a71, 0x282a, 0x11d9, { 0x9b, 0x7a, 0x0, 0x80, 0xc8, 0xc1, 0xa4, 0x6c } },
	{ 0x131d9c51, 0x298e, 0x11d9, { 0x9b, 0x7b, 0x0, 0x80, 0xc8, 0xc1, 0xa4, 0x6c } },
	{ 0x131d9c52, 0x298e, 0x11d9, { 0x9b, 0x7b, 0x0, 0x80, 0xc8, 0xc1, 0xa4, 0x6c } },
	{ 0x131d9c53, 0x298e, 0x11d9, { 0x9b, 0x7b, 0x0, 0x80, 0xc8, 0xc1, 0xa4, 0x6c } }
};

//----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Vars Globales
//----------------------------------------------------------------------------
// end event of the application
HANDLE g_endEvent = NULL;

// request queue
SOCmnList<SODaSRequest> g_requestQueue;	// request queue

// I/O work event
HANDLE g_workEvent = NULL;

HANDLE g_hsem = NULL;

BOOL g_Polling = FALSE;
USHORT g_Stop = 0;
BOOL g_QueuedHisto = FALSE;

SOCmnPointer<SODaSEntry> g_entry;	// entry point of SODaS toolkit
SOCmnTrace *g_traces = 0;


HANDLE g_events[2];
SOCmnPointer<SODaSNameSpaceRoot> g_nsRoot;

SOCmnPointer<SOCmnElement> Element[MAX_NOEUD];

OPCMutex psInfoVar_mutex;
POPCINFOVAR	psInfoVar;
ULONG		g_ulNbVar = 0;
ULONG		g_ulNbVarReal = 0;
ULONG		g_ulNbVarAlloc = 0;

#define INFOVAR_ALLOC_INCREMENT 200

std::stack<ULONG> stackIndexHoles;

HANDLE	hMutexProtection;

OPCINIT stInit;

ULONG g_ulNbLecture =0;

// valeur partagée pour tous les DLL OPC
OPCSTARTED	*pstOpcStarted = NULL;

VOID setCacheValue(int format, _OPCDEVIO_VALUE &Valeur, USHORT usEtat, FILETIME &fTime, SOCmnPointer<SODaSCache> cache);


//----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
// EventHandler                                                               |
//-----------------------------------------------------------------------------

class EventHandler : public SOSrvEventHandler
{
public:
	virtual void onReleasedLastOPCObject(void);
}; // EventHandler


//-----------------------------------------------------------------------------
// Classes                                                                    |
//-----------------------------------------------------------------------------

struct TimedValue {
	FILETIME timestamp;
	_OPCDEVIO_VALUE value;
	USHORT state;
};

class OPCTraceHandler : public SOCmnTraceHandler {
public:
	typedef USHORT (*LogMsg)(PSZ pszFunction,PSZ pszFormat,...);
	typedef PSZ (*Value2Text)(enum e_DEVIO_Objects usObjectType,_DEVIO_VALUE sValue);

	OPCTraceHandler( LogMsg lm, Value2Text v2t ) : logMsg( lm ), value2Text( v2t ) {}
	virtual void onTrace(IN LPCTSTR traceString, IN USHORT level, IN DWORD mask, IN LPCTSTR objId, IN LPCTSTR text);
	LogMsg logMsg;
	Value2Text value2Text;
};
OPCTraceHandler *trcHandler = 0;

class Tag;

static
USHORT stInit_pFctEcrOPC( POPCINFOVAR psDevioOPCServerData );

static
USHORT stInit_pFctSetPollingOpc( POPCINFOVAR psDevioOPCServerData, ULONG periodicity );

const char* DevIO2OpcQualityText(USHORT usEtat);

class Item : public SODaSItemDefault {
public:
	Item(IN SODaSGroup *parent, IN SODaSItemTag *t);
	~Item();
	
	class SPScopedLock {
	public:
		SPScopedLock(LONG& d) : destination(d)
		{
			int i;
			for (i = 0; i < 64 && InterlockedCompareExchangeAcquire(&destination, 1, 0) != 0; ++i)
				;
			while (i == 64 && InterlockedCompareExchangeAcquire(&destination, 1, 0) != 0)
				Sleep(0);
		}
		~SPScopedLock() { InterlockedCompareExchangeRelease(&destination, 0, 1); }
	private:
		LONG& destination;
	};

	void addHistoValue( TimedValue& v ) {
		size_t s;
		{
			SPScopedLock sl(m_softMutex);
			s = m_queue.size();
			m_queue.push_back(v);
		}
		_TRACE(SOCMNTRACE_L_WRN, SOCMNTRACE_G_USER1, (_T("addHistoValue qs(%lu) ts(%lu.%03lu) st(%s)"),
																s,
																(long)(((*(__int64*)&v.timestamp) - (__int64)116444736000000000) / 10000000),
																(long)(((__int64)((*(__int64*)&v.timestamp) - (__int64)116444736000000000) / (__int64)10000) % (__int64)1000),
																_T(DevIO2OpcQualityText(v.state))))
	}
	void setDefaultValue( TimedValue& v ) {
		m_lastValue = v;
	}
	bool getNextHistoValue( TimedValue& v ) {
		size_t s;
		{
			SPScopedLock sl(m_softMutex);
			if (m_queue.empty()) {
				v = m_lastValue;
				return true;
			}
			v = m_queue.front();
			m_queue.pop_front();
			s = m_queue.size();
		}
		_TRACE(SOCMNTRACE_L_WRN, SOCMNTRACE_G_USER1, (_T("getNextHistoValue qs(%lu) ts(%lu.%03lu) st(%s)"),
																s,
																(long)(((*(__int64*)&v.timestamp) - (__int64)116444736000000000) / 10000000),
																(long)(((__int64)((*(__int64*)&v.timestamp) - (__int64)116444736000000000) / (__int64)10000) % (__int64)1000),
																_T(DevIO2OpcQualityText(v.state))))
		m_lastValue = v;
		return true;
	}

	long m_id;
	std::list<TimedValue> m_queue;
	TimedValue m_lastValue;
	LONG m_softMutex;

	static long m_itemCount;
	static long m_nextId;

private:
	SOCmnPointer<Tag> m_tag;
};

class Tag : public SODaSTagDefault
{
public:
	Tag(bool isHisto, bool isState, ULONG p, PUCHAR a, DOUBLE l, DOUBLE u)
		: m_indice(-1), m_isHisto(isHisto), m_isStateItem(isState), m_periodicity(p), m_address((PCHAR)a), m_lowerBound(l), m_upperBound(u) {
	}

	// request handling
	virtual void handleRequest(IN SODaSRequest *req);
	SODaSProperty* getProperty(USHORT usProperty) {
		SOCmnList<SOCmnElement> *pList = getAdditionalList();
		if (pList == NULL)
			return NULL;	// no properties supported by this node

		SOCmnList<SODaSProperty> propList((SOCmnList<SODaSProperty> *)pList);
		return propList.findKey(usProperty);
	}
	void addHistoValue( TimedValue& v ) {
		for (std::map<long, SOCmnPointer<Item> >::iterator ii = m_subscribers.begin(); ii != m_subscribers.end(); ++ii)
			ii->second->addHistoValue( v );
		m_lastValue = v;
	}
	bool isHisto() const { return m_isHisto; }
	ULONG periodicity() const { return m_periodicity; }
	void periodicity(ULONG v) { m_periodicity = v; }
	double lowerBound() const { return m_lowerBound; }
	void lowerBound(double v) { m_lowerBound = v; }
	double upperBound() const { return m_upperBound; }
	void upperBound(double v) { m_upperBound = v; }
	std::string address() const { return m_address; }
	bool isStateItem() const { return m_isStateItem; }
	void setHisto() { m_isHisto = true; }
	void setIndex(ULONG indice) { m_indice = indice; }
	ULONG getIndex() { return m_indice; }
	void addSubscription(Item* item) {
		_TRACE(SOCMNTRACE_L_WRN, SOCMNTRACE_G_USER2, ( _T("Tag: addSubscription %s (%u)"), (LPSTR)item->getObjTraceId(), m_subscribers.size() ))

		m_subscribers.insert(std::make_pair(item->m_id, item) );
		item->addRef();
		item->setDefaultValue(m_lastValue);
	}
	void removeSubscription(Item* item) {
		m_subscribers.erase(item->m_id);
		_TRACE(SOCMNTRACE_L_WRN, SOCMNTRACE_G_USER2, ( _T("Tag: removeSubscription %s (%u)"), (LPSTR)item->getObjTraceId(), m_subscribers.size() ))
	}
	int subscriberCount() const { return m_subscribers.size(); }

private:
	ULONG m_indice;
	bool m_isHisto;
	bool m_isStateItem;
	ULONG m_periodicity;
	std::string m_address;
	double m_lowerBound;
	double m_upperBound;
	std::map<long, SOCmnPointer<Item> > m_subscribers;
	TimedValue m_lastValue;

}; // Tag

Item::Item(IN SODaSGroup *parent, IN SODaSItemTag *t)
	:	m_softMutex(0)
{
	m_id = m_nextId++;
	m_itemCount += 1;
	_TRACE(SOCMNTRACE_L_WRN, SOCMNTRACE_G_USER2, ( _T("OPCObjects: New Item  - total %lu"), m_itemCount ))

	if (t->is(SOCMNOBJECT_TYPE_TAG))
	{
		m_tag = (Tag*)t;
		m_tag->addRef();
		m_tag->addSubscription(this);
	}
}
Item::~Item() {
	if (!!m_tag)
		m_tag->removeSubscription(this);

	m_itemCount -= 1;
	_TRACE(SOCMNTRACE_L_WRN, SOCMNTRACE_G_USER2, ( _T("OPCObjects: Item destroyed  - total %lu"), m_itemCount ))

	if (m_itemCount == 0)
	{
		_TRACE(SOCMNTRACE_L_WRN, SOCMNTRACE_G_USER2, ( _T("OPCObjects: No items used any longer")))
	}
}

class Property : public SODaSProperty {
public:
	Property(IN DWORD propertyId) : SODaSProperty(propertyId) {}
	virtual void handleRequest(IN SODaSRequest *request);
}; // Property

void OPCTraceHandler::onTrace(IN LPCTSTR traceString, IN USHORT level, IN DWORD mask, IN LPCTSTR objId, IN LPCTSTR text) {
//return;
	std::string trc = traceString;
	std::string::size_type p = trc.length() - 1;
	while ( p > 0 && ( trc[ p ] == ' ' || trc[ p ] == '\r' || trc[p ] == '\n' ) )
		p -= 1;
	trc.erase( p + 1 );
	logMsg( "OPCTraceHandler", (char *)trc.c_str() );
}

class Server : public SODaSServer {
public:
	Server(IN BOOL publicGroups) : SODaSServer(publicGroups) {
		m_id = m_nextId++;
		m_serverCount += 1;
		_TRACE(SOCMNTRACE_L_WRN, SOCMNTRACE_G_USER2, ( _T("OPCObjects: New Client #%lu - total %lu"), m_id, m_serverCount))
	}
	~Server() {
		m_serverCount -= 1;
		_TRACE(SOCMNTRACE_L_WRN, SOCMNTRACE_G_USER2, ( _T("OPCObjects: Client #%lu closed - total %lu"), m_id, m_serverCount))

		if (m_serverCount == 1 && g_Stop == 1)
		{
			OPCINFOVAR sDevioOPCServerData;
			memset(&sDevioOPCServerData, 0, sizeof sDevioOPCServerData);
			sDevioOPCServerData.ulHandle = 1050004;
			sDevioOPCServerData.Valeur.l = -4;
			stInit_pFctEcrOPC( &sDevioOPCServerData );
		}
		else if (m_serverCount == 1 && g_Stop == 2)
		{
			OPCINFOVAR sDevioOPCServerData;
			memset(&sDevioOPCServerData, 0, sizeof sDevioOPCServerData);
			sDevioOPCServerData.ulHandle = 1050015;
			sDevioOPCServerData.Valeur.b = TRUE;
			stInit_pFctEcrOPC( &sDevioOPCServerData );

			OPCWriteVar(sDevioOPCServerData, 0 /* not used */);
		}
	}

	long m_id;

	static long m_serverCount;
	static long m_nextId;
};


long Server::m_serverCount = 0;
long Server::m_nextId = 0;
long Item::m_itemCount = 0;
long Item::m_nextId = 0;

class Creator : public SODaSCreator {
public:
	virtual SODaSServer *createServer(IN BOOL publicGroups) {
		return new Server(publicGroups);
	}
	virtual SODaSItem *createItem(IN SODaSGroup *parent, IN SODaSItemTag *tag) {
		return new Item(parent, tag);
	};
};



//-----------------------------------------------------------------------------
// Prototype Fonctions                                                                  |
//-----------------------------------------------------------------------------
// name space
void buildNameSpace(IN SODaSEntry *entry);

// request handling
void handleRequest(IN SODaSRequest *req);

BOOL RechercheIndiceVarNom(LPCTSTR NomVar, PULONG plIndice);
BOOL RechercheIndiceVarID(DWORD IDVar, PULONG plIndice);
BOOL ExtraitNoeudChemin(LPSTR szChemin,PNOEUD psNoeud);
BOOL AjouteTagArbre(SOCmnPointer<Tag> tag,PNOEUD psNoeud);
BOOL MajArbre(PINT piIndiceElt, PNOEUD psNoeud, BOOL find);
BOOL RemoveTreeElement( PNOEUD psNoeud, PSZ pszName, PSZ pszNameChange );


USHORT DevIO2OpcQuality(USHORT usEtat)
{
	USHORT usRetour;

	switch(usEtat)
	{
	case OPCDEVIO_QUALITY_BAD:
		usRetour = OPC_QUALITY_BAD;
		break;
	case OPCDEVIO_QUALITY_UNCERTAIN:
		usRetour = OPC_QUALITY_UNCERTAIN;
		break;
	case OPCDEVIO_QUALITY_GOOD:
		usRetour = OPC_QUALITY_GOOD;
		break;
	case OPCDEVIO_QUALITY_CONFIG_ERROR:
		usRetour = OPC_QUALITY_CONFIG_ERROR;
		break;
	case OPCDEVIO_QUALITY_NOT_CONNECTED:
		usRetour = OPC_QUALITY_NOT_CONNECTED;
		break;
	case OPCDEVIO_QUALITY_DEVICE_FAILURE:
		usRetour = OPC_QUALITY_DEVICE_FAILURE;
		break;
	case OPCDEVIO_QUALITY_SENSOR_FAILURE:
		usRetour = OPC_QUALITY_SENSOR_FAILURE;
		break;
	case OPCDEVIO_QUALITY_LAST_KNOWN:
		usRetour = OPC_QUALITY_LAST_KNOWN;
		break;
	case OPCDEVIO_QUALITY_COMM_FAILURE:
		usRetour = OPC_QUALITY_COMM_FAILURE;
		break;
	case OPCDEVIO_QUALITY_OUT_OF_SERVICE:
		usRetour = OPC_QUALITY_OUT_OF_SERVICE;
		break;
	case OPCDEVIO_QUALITY_LAST_USABLE:
		usRetour = OPC_QUALITY_LAST_USABLE;
		break;
	case OPCDEVIO_QUALITY_SENSOR_CAL:
		usRetour = OPC_QUALITY_SENSOR_CAL;
		break;
	case OPCDEVIO_QUALITY_EGU_EXCEEDED:
		usRetour = OPC_QUALITY_EGU_EXCEEDED;
		break;
	case OPCDEVIO_QUALITY_SUB_NORMAL:
		usRetour = OPC_QUALITY_SUB_NORMAL;
		break;
	case OPCDEVIO_QUALITY_LOCAL_OVERRIDE :
		usRetour = OPC_QUALITY_LOCAL_OVERRIDE ;
		break;
	default:
		usRetour = OPC_QUALITY_BAD;
		break;
	}

// _TRACEC(SOCMNTRACE_L_WRN, SOCMNTRACE_G_USER2, "", (_T("DevIO2OpcQuality %u => %u"), usEtat, usRetour))

	return usRetour;
}

const char* DevIO2OpcQualityText(USHORT usEtat)
{
	const char* retour;

	switch(usEtat)
	{
	case OPCDEVIO_QUALITY_BAD:
		retour = "BAD";
		break;
	case OPCDEVIO_QUALITY_UNCERTAIN:
		retour = "UNCERTAIN";
		break;
	case OPCDEVIO_QUALITY_GOOD:
		retour = "GOOD";
		break;
	case OPCDEVIO_QUALITY_CONFIG_ERROR:
		retour = "CONFIG_ERROR";
		break;
	case OPCDEVIO_QUALITY_NOT_CONNECTED:
		retour = "NOT_CONNECTED";
		break;
	case OPCDEVIO_QUALITY_DEVICE_FAILURE:
		retour = "DEVICE_FAILURE";
		break;
	case OPCDEVIO_QUALITY_SENSOR_FAILURE:
		retour = "SENSOR_FAILURE";
		break;
	case OPCDEVIO_QUALITY_LAST_KNOWN:
		retour = "LAST_KNOWN";
		break;
	case OPCDEVIO_QUALITY_COMM_FAILURE:
		retour = "COMM_FAILURE";
		break;
	case OPCDEVIO_QUALITY_OUT_OF_SERVICE:
		retour = "OUT_OF_SERVICE";
		break;
	case OPCDEVIO_QUALITY_LAST_USABLE:
		retour = "LAST_USABLE";
		break;
	case OPCDEVIO_QUALITY_SENSOR_CAL:
		retour = "SENSOR_CAL";
		break;
	case OPCDEVIO_QUALITY_EGU_EXCEEDED:
		retour = "EGU_EXCEEDED";
		break;
	case OPCDEVIO_QUALITY_SUB_NORMAL:
		retour = "SUB_NORMAL";
		break;
	case OPCDEVIO_QUALITY_LOCAL_OVERRIDE :
		retour = "GOOD_LOCAL_OVERRIDE" ;
		break;
	default:
		retour = "BAD";
		break;
	}

	return retour;
}

//----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Fonctions                                                                  |
//-----------------------------------------------------------------------------
INTERFSERVOPC int OPCInitServer(OPCINIT sInit)
{
int retour = OPC_OK;
HRESULT hResultat;
SOCmnString string;
SOCmnPointer<EventHandler> eventHandler;
BOOL bInitialise;

	if ((strcmp(sInit.achNomServeur, CHAINE_VIDE)==0) || (sInit.achNomServeur[0] == 0) ||
		(strlen(sInit.achNomServeur) > MAX_PATH))
	{
		retour = OPC_ERR_NOMSERVEUR;
	}
	else  if ((strcmp(sInit.achVersion, CHAINE_VIDE)==0) || (sInit.achVersion[0] == 0) ||
		(strlen(sInit.achVersion) > MAX_PATH))
	{
		retour = OPC_ERR_VERSION;
	}
	else if ((strcmp(sInit.achDescription , CHAINE_VIDE)==0) || (sInit.achDescription[0] == 0)||
		(strlen(sInit.achDescription) > MAX_PATH))
	{
		retour = OPC_ERR_VERSION;
	}											
	else
	{
		OPCTraceHandler::LogMsg lm = 0;
		OPCTraceHandler::Value2Text v2t = 0;
		USHORT usSpecLogging = sInit.usLogging / 10;
		sInit.usLogging = sInit.usLogging % 10;
		if ( (sInit.usLogging != 0 || usSpecLogging != 0)
					&& ( lm = (OPCTraceHandler::LogMsg)GetProcAddress( GetModuleHandle( "devioapi.dll" ), "DevIOLogMsg" ) ) != 0
					&& ( v2t = (OPCTraceHandler::Value2Text)GetProcAddress( GetModuleHandle( "devioapi.dll" ), "DevIOValue2Text" ) ) != 0 )
		{
			g_traces = ::getOPCTrace();
			g_traces->setTraceHandler( trcHandler = new OPCTraceHandler( lm, v2t ) );
			g_traces->setLevels( SOCMNTRACE_G_ALL,
								sInit.usLogging > 1 ? SOCMNTRACE_G_ALL :
											usSpecLogging > 1 ? SOCMNTRACE_G_USER1 | SOCMNTRACE_G_USER2 :
													usSpecLogging > 0 ? SOCMNTRACE_G_USER1 : SOCMNTRACE_G_NOTHING,
								sInit.usLogging > 2 ? SOCMNTRACE_G_ALL : SOCMNTRACE_G_NOTHING,
								sInit.usLogging > 3 ? (SOCMNTRACE_G_ALL & (~SOCMNTRACE_G_OBJ_REF)) : SOCMNTRACE_G_NOTHING );
		}

		// initialisation 
		g_entry = ::getSODaSEntry();

		SOCmnPointer<Creator> creator = new Creator;
		g_entry->setCreator(creator);

		g_QueuedHisto = sInit.bQueuedHisto;
		g_Polling = sInit.bPolling;
		g_Stop = sInit.usOPCStop;
		if ( !g_Polling )
			g_entry->setMinUpdateRate(0);
		else
			g_entry->setMinUpdateRate(100);
		g_entry->setCheckParameter( 2000 );

		g_entry->setRegisterCategories(SOSRVENTRY_CATEGORY_DA10 | SOSRVENTRY_CATEGORY_DA20);

		// Limitation à 5 serveurs lancés sur la même machine
		bInitialise = g_entry->initialize(SOSrvEntry::OutProc, aCLSID_OPCServer[sInit.usGUIDIndex],
 											GetModuleHandle(NULL), COINIT_APARTMENTTHREADED); /* COINIT_APARTMENTTHREADED ne marche pas en service */
		if(!bInitialise)
			bInitialise = g_entry->initialize(SOSrvEntry::OutProc, aCLSID_OPCServer[sInit.usGUIDIndex],
 												GetModuleHandle(NULL), COINIT_MULTITHREADED); /* COINIT_APARTMENTTHREADED ne marche pas en service */

		if(bInitialise)
		{
			if (g_entry->setRegisterInfo(_T(sInit.achNomServeur ), 
					_T(sInit.achVersion ),
					_T(sInit.achDescription ),
					_T(sInit.achOpcService)))
			{
				g_entry->setVendorInfo(_T("Copyright (C) Technilog, All Rights Reserved"));
//				g_entry->setVersionInfo(5, 0, 8);

				// enregistre le serveur OPC
				hResultat = g_entry->registerServer();
				hResultat = g_entry->registerCategories();

				// creation de l'evt de fin de l'application
				g_endEvent = CreateEvent(NULL, FALSE, FALSE, NULL);   

				// creation du systeme I/O event
				g_workEvent = CreateEvent(NULL, FALSE, FALSE, NULL);   

				// creation du systeme I/O queue
				g_requestQueue.create(SOCMNLIST_TYPE_ORG_LIST | SOCMNLIST_TYPE_KEY_NO | SOCMNLIST_TYPE_OBJ_OBJECT | SOCMNLIST_TYPE_SYNCED);

				// Creation du serveur
				buildNameSpace(g_entry);

				// Sauvegarde de la structure d'init
				memcpy(&stInit, &sInit, sizeof(stInit));

				// creation du semaphore
				g_hsem = CreateSemaphore(  NULL,       // Pas d'attributs de sécurité
										   0,          // sémaphore créé libre. 
										   1,          // 1 utilisateur max
										   SEM_DEVIO_OPC_SERVER);// Name of the semaphore.
			}
			else
			{
				retour = OPC_ERR_FCTREGISTER;
			}
			
		}
		else
		{
			retour = OPC_ERR_FCTINIT;
		}

	}
return retour;
}

//----------------------------------------------------------------------------
//    FONCTION :
//       OPCCreateVar()
//
//    DESCRIPTION :
//		Creation d'une variable
//
//    PARAMETRES:
//		OPCINFOVAR  : sInfoVar
//
//    CODE DE RETOUR :
//       INT : Code retour
//
//  Technilog Gif-sur-Yvette : B.Greco.
//----------------------------------------------------------------------------
INTERFSERVOPC int OPCCreateVar(OPCINFOVAR sInfoVar, PULONG pulIndInfoVar)
{
	if (pulIndInfoVar == 0)
		return OPC_OK; // Signale la fin de la création des variables, soit en init, soit en autoconf. IGNORE en OPC DA

	int retour = OPC_OK;
	int acces;
	int type;
	int format;
	BOOL bErrLngString = FALSE;
	NOEUD	stNoeud;
	SOCmnPointer<Tag> tag;
	INT	IndiceElt;
	BOOL	bTypeArrayChar = FALSE;
	BOOL bFound = FALSE;

	// determine le type R,W ou RW
	switch (sInfoVar.iType)
	{
	case OPCDEVIO_INPUT:
		type = OPC_READABLE;
		break;
	case OPCDEVIO_OUTPUT:
		type = OPC_WRITEABLE;
		break;
	case OPCDEVIO_INPUT_OUTPUT:
		type = OPC_READABLE|OPC_WRITEABLE;
		break;
	default:
		retour = OPC_ERR_TYPE;
		break;
	}

	if(retour != OPC_OK)
		return retour;

	if(bStarted)
	{
		OPCScopedLock sl( psInfoVar_mutex );

		// ED le 31/12/2007 : attention suite à la reconfiguration dynamique, la donnée peut très bien déjà exister..
		for(ULONG  ulCmpElt = 0 ; ulCmpElt < g_ulNbVar ; ulCmpElt++)
		{
			if((_stricmp(psInfoVar[ulCmpElt].aucNomVar,sInfoVar.aucNomVar) == 0) &&
				(_stricmp(psInfoVar[ulCmpElt].aucChemin,sInfoVar.aucChemin) == 0) )
			{
				// c'est notre ancienne donnée qui vient d'être mise à jour..
				
				// ATTENTION !!!!!! : il faudrait la détruire du serveur OPC puis la redéclarer dans le cas ou elle
				// aurait changé de FORMAT !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!.... Faute de temps, seul le cas de rédéclaration 
				// supposée à l'identique est traité à ce jour...
				psInfoVar[ulCmpElt].fTime.dwHighDateTime = sInfoVar.fTime.dwHighDateTime ;
				psInfoVar[ulCmpElt].fTime.dwLowDateTime = sInfoVar.fTime.dwLowDateTime ;
				psInfoVar[ulCmpElt].ulHandle = sInfoVar.ulHandle;
				*pulIndInfoVar = ulCmpElt;
				DevioOpcHandleList[sInfoVar.ulHandle] = *pulIndInfoVar;

				if (psInfoVar[ulCmpElt].iType != sInfoVar.iType)
				{
					CHAR chemin[MAX_PATH+OPCDEVIO_LEN_OBJECT_NAME+1];
					strcpy( chemin, sInfoVar.aucChemin );
					strcat( chemin, CH_SEPARATEUR_NOEUD );
					strcat( chemin, sInfoVar.aucNomVar );
					if(ExtraitNoeudChemin(chemin, &stNoeud))
					{
						if(MajArbre(&IndiceElt,&stNoeud, TRUE))
						{
							if (Element[IndiceElt]->is(SOCMNOBJECT_TYPE_TAG))
							{
								SODaSTag *tag = (SODaSTag *)((SOCmnElement *)Element[IndiceElt]);
								tag->setAccessRights(type);
								psInfoVar[ulCmpElt].iType = sInfoVar.iType;
							}
						}
					}
				}

				bFound = TRUE ;
				break;
			}
		}
	}

	if(bFound)
		return retour;

	// determine l'acces direct ou ....
	if (sInfoVar.iAcces == OPCDEVIO_SYNCHRONE)
		acces =  0;

	// determine le format
	switch(sInfoVar.iFormat )
	{
	case OPCDEVIO_DATA_BOOL:
		format = VT_BOOL;
		break;
	case OPCDEVIO_DATA_CHAR:
		format = VT_I1;
		break;
	case OPCDEVIO_DATA_BYTE:
		format = VT_UI1;
		break;
	case OPCDEVIO_DATA_SHORT:
		format = VT_I2;
		break;
	case OPCDEVIO_DATA_USHORT:
		format = VT_UI2;
		break;
	case OPCDEVIO_DATA_INT:
		format = VT_INT;
		break;
	case OPCDEVIO_DATA_UINT:
		format = VT_UINT;
		break;
	case OPCDEVIO_DATA_LONG:
		format = VT_I4;
		break;
	case OPCDEVIO_DATA_ULONG:
		format = VT_UI4;
		break;
	case OPCDEVIO_DATA_FLOAT:
		format = VT_R4;
		break;
	case OPCDEVIO_DATA_DOUBLE:
		format = VT_R8;
		break;
	case OPCDEVIO_DATA_DAY_TIME:
		format = VT_DATE;
		break;
	case OPCDEVIO_DATA_ARRAY:
		// selon le type de tableau
		switch(sInfoVar.Valeur.sBuffer.usObjectType )
		{
			case OPCDEVIO_DATA_BOOL:
				format = VT_BOOL | VT_ARRAY;
				break;
			case OPCDEVIO_DATA_CHAR:
				bTypeArrayChar = TRUE;
				//format = VT_I1 | VT_ARRAY;
				format = VT_BSTR;
				break;
			case OPCDEVIO_DATA_BYTE:
				format = VT_UI1 | VT_ARRAY;
				break;
			case OPCDEVIO_DATA_SHORT:
				format = VT_I2 | VT_ARRAY;
				break;
			case OPCDEVIO_DATA_USHORT:
				format = VT_UI2 | VT_ARRAY;
				break;
			case OPCDEVIO_DATA_INT:
				format = VT_INT | VT_ARRAY;
				break;
			case OPCDEVIO_DATA_UINT:
				format = VT_UINT | VT_ARRAY;
				break;
			case OPCDEVIO_DATA_LONG:
				format = VT_I4 | VT_ARRAY;
				break;
			case OPCDEVIO_DATA_ULONG:
				format = VT_UI4 | VT_ARRAY;
				break;
			case OPCDEVIO_DATA_FLOAT:
				format = VT_R4 | VT_ARRAY;
				break;
			case OPCDEVIO_DATA_DOUBLE:
				format = VT_R8 | VT_ARRAY;
				break;
			default:
				retour = OPC_ERR_FORMAT;
				break;

		}
		break;

	case OPCDEVIO_DATA_STRING:
		// selon le type
		switch(sInfoVar.Valeur.sBuffer.usObjectType )
		{
			case OPCDEVIO_DATA_USHORT:
				format = VT_BSTR;
				break;
			default:
				retour = OPC_ERR_FORMAT;
				break;

		}
		break;

	default:
		retour = OPC_ERR_FORMAT;
		break;

	}

	if (retour != OPC_OK)
		return retour;

	bool isState = false;
	int len;
	if (g_QueuedHisto && (len = strlen(sInfoVar.aucNomVar)) >= 6)
	{
		isState = _stricmp(sInfoVar.aucNomVar + len - 6, "_state") == 0;
	}

	// si chemin renseigne 
	if(sInfoVar.aucChemin[0] != 0)
	{
		// rechercher tous les neoud dans le chemin
		if(ExtraitNoeudChemin(sInfoVar.aucChemin,&stNoeud))
		{
			if(MajArbre(&IndiceElt,&stNoeud, FALSE))
			{
				// creation du tag au sens OPC
				tag = new Tag(sInfoVar.bHisto != FALSE, isState, sInfoVar.ulPeriodicity, sInfoVar.aucAddress, sInfoVar.dAlarmLowerBound, sInfoVar.dAlarmUpperBound);
				tag->setName(_T(sInfoVar.aucNomVar));
				tag->setAccessRights(type);
				tag->setNativeDatatype(format);
				tag->setDeviceIOMode(SODaSItemTag::direct);

				// ajout du tag sous l'arbre
				if(Element[IndiceElt]->addLeaf(tag) == FALSE)
				{
					// erreur
					retour = OPC_ERR_VAREXISTE;
				}
			}
			else
			{
				// erreur
				retour = OPC_ERR_VAREXISTE;
			}
		}
		else
		{
			// erreur	
			retour = OPC_ERR_VAREXISTE;
		}
	}
	else
	{
		// creation du tag au sens OPC
		tag = new Tag(sInfoVar.bHisto != FALSE, isState, sInfoVar.ulPeriodicity, sInfoVar.aucAddress, sInfoVar.dAlarmLowerBound, sInfoVar.dAlarmUpperBound);		
		tag->setName(_T(sInfoVar.aucNomVar));
		tag->setAccessRights(type);
		tag->setNativeDatatype(format);
		tag->setDeviceIOMode(SODaSItemTag::direct);

		// ajoute la var directement sous le root
		if(g_nsRoot->addLeaf(tag) == FALSE)
		{
			// erreur
			retour = OPC_ERR_VAREXISTE;
		}
	}

	if(retour != OPC_OK)
		return retour;

	if (sInfoVar.aucAddress[0] != '\0')
	{
		Property* property = new Property(OPC_PROP_ADDRESS);
		property->setName("Address");
		property->setDescription("Address");
		property->setAccessRights(OPC_READABLE);
		property->setNativeDatatype(VT_BSTR);
		if ( !g_Polling )
			property->setUpdateMode( SODaSItemTag::report );

		_OPCDEVIO_VALUE Valeur;
		wchar_t* pwchar = new wchar_t[strlen((PSZ)sInfoVar.aucAddress) + 1];
		for (int i = 0; i < strlen((PSZ)sInfoVar.aucAddress) + 1; ++i)
			pwchar[i] = sInfoVar.aucAddress[i];
		Valeur.sBuffer.pvData = pwchar;
		Valeur.sBuffer.usLength = 2 * strlen((PSZ)sInfoVar.aucAddress);
		setCacheValue(VT_BSTR, Valeur, sInfoVar.usEtat, sInfoVar.fTime, property->getCache());

		tag->addProperty(property);

		delete[] pwchar;
	}

	{
		Property* property = new Property(OPC_PROP_IS_HISTORY);
		property->setName("IsHistory");
		property->setDescription("IsHistory");
		property->setAccessRights(OPC_READABLE);
		property->setNativeDatatype(VT_BOOL);
		if ( !g_Polling )
			property->setUpdateMode( SODaSItemTag::report );
		_OPCDEVIO_VALUE Valeur;
		Valeur.b = sInfoVar.bHisto;
		setCacheValue( VT_BOOL, Valeur, sInfoVar.usEtat, sInfoVar.fTime, property->getCache());
		tag->addProperty(property);
	}

	if (sInfoVar.ulPeriodicity != DEVIO_UNSIGNIFIANT)
	{
		Property* property = new Property(OPC_PROP_PERIODICITY);
		property->setName("Period");
		property->setDescription("Period");
		property->setAccessRights(OPC_READABLE|OPC_WRITEABLE);
		property->setNativeDatatype(VT_UI4);
		if ( !g_Polling )
			property->setUpdateMode( SODaSItemTag::report );
		_OPCDEVIO_VALUE Valeur;
		Valeur.ul = sInfoVar.ulPeriodicity;
		setCacheValue( VT_UI4, Valeur, sInfoVar.usEtat, sInfoVar.fTime, property->getCache());
		tag->addProperty(property);
	}

	if (sInfoVar.bAlarmLB)
	{
		Property* property = new Property(OPC_PROP_ALARM_LOWER_BOUND);
		property->setName("LowerBound");
		property->setDescription("LowerBound");
		property->setAccessRights(OPC_READABLE|OPC_WRITEABLE);
		property->setNativeDatatype(VT_R8);
		if ( !g_Polling )
			property->setUpdateMode( SODaSItemTag::report );
		_OPCDEVIO_VALUE Valeur;
		Valeur.d = sInfoVar.dAlarmLowerBound;
		setCacheValue( VT_R8, Valeur, sInfoVar.usEtat, sInfoVar.fTime, property->getCache());
		tag->addProperty(property);
	}

	if (sInfoVar.bAlarmUB)
	{
		Property* property = new Property(OPC_PROP_ALARM_UPPER_BOUND);
		property->setName("UpperBound");
		property->setDescription("UpperBound");
		property->setAccessRights(OPC_READABLE|OPC_WRITEABLE);
		property->setNativeDatatype(VT_R8);
		if ( !g_Polling )
			property->setUpdateMode( SODaSItemTag::report );
		_OPCDEVIO_VALUE Valeur;
		Valeur.d = sInfoVar.dAlarmUpperBound;
		setCacheValue( VT_R8, Valeur, sInfoVar.usEtat, sInfoVar.fTime, property->getCache());
		tag->addProperty(property);
	}


	ULONG	ulIndex;
	// alloc de pInfoVar
	if (g_ulNbVar > 0)
	{
		// si pas de trous
		if( stackIndexHoles.empty() )
		{
			OPCScopedLock sl( psInfoVar_mutex );

			// Réallouer de la memoire car pas de trous
			ulIndex = g_ulNbVar;

			// a t on besoin d'un paquet de mem supplementaire ?
			if( g_ulNbVar >= g_ulNbVarAlloc )
			{
				g_ulNbVarAlloc += INFOVAR_ALLOC_INCREMENT;
				psInfoVar = (POPCINFOVAR)realloc( psInfoVar, g_ulNbVarAlloc * sizeof( OPCINFOVAR ));
			}
			g_ulNbVar++;
			g_ulNbVarReal = g_ulNbVar;
		}
		else
		{
			g_ulNbVarReal++;

			//indice du dernier trou memorise
			ulIndex = stackIndexHoles.top();
			// suppression du dernier trou
			stackIndexHoles.pop();
		}
	}
	else
	{
		OPCScopedLock sl( psInfoVar_mutex );

		ulIndex = 0;
		g_ulNbVarAlloc = INFOVAR_ALLOC_INCREMENT;
		psInfoVar = (POPCINFOVAR)malloc( g_ulNbVarAlloc * sizeof( OPCINFOVAR ));
		g_ulNbVar = 1;
		g_ulNbVarReal = g_ulNbVar;
	}

	tag->setIndex(ulIndex);
	
	// si alloc OK
	if(( psInfoVar != NULL ) && ( ulIndex < g_ulNbVar ))
	{
		memset( &psInfoVar[ulIndex], 0, sizeof( OPCINFOVAR ));
		psInfoVar[ulIndex].Valeur.sBuffer = sInfoVar.Valeur.sBuffer; // Valeur est une union

		size_t arrayItemSize = 0;
		if (sInfoVar.iFormat == OPCDEVIO_DATA_ARRAY || sInfoVar.iFormat == OPCDEVIO_DATA_STRING)
		{
			psInfoVar[ulIndex].Valeur.sBuffer.pvData = malloc( sInfoVar.Valeur.sBuffer.usLengthMax );
			memset( psInfoVar[ulIndex].Valeur.sBuffer.pvData, 0, sInfoVar.Valeur.sBuffer.usLengthMax );
			if (sInfoVar.Valeur.sBuffer.pvData != 0)
				memcpy( psInfoVar[ulIndex].Valeur.sBuffer.pvData, sInfoVar.Valeur.sBuffer.pvData, sInfoVar.Valeur.sBuffer.usLength );

			switch(format)
			{
			case VT_I1 | VT_ARRAY:
			case VT_UI1 | VT_ARRAY:
				arrayItemSize = 1;
				break;

			case VT_I2 | VT_ARRAY:
			case VT_UI2 | VT_ARRAY:
				arrayItemSize = 2;
				break;

			case VT_BSTR:
				arrayItemSize = bTypeArrayChar ? 1 : 2;
				break;

			case VT_BOOL | VT_ARRAY: // Les BOOLs occupent 2 octets dans le SafeArray !!!!!!
			case VT_INT | VT_ARRAY:
			case VT_UINT | VT_ARRAY:
			case VT_I4 | VT_ARRAY:
			case VT_UI4 | VT_ARRAY:
			case VT_R4 | VT_ARRAY:
				arrayItemSize = 4;
				break;

			case VT_R8 | VT_ARRAY:
				arrayItemSize = 8;
				break;
			}
		}

		//si la lng du nom de la var est inf a DEVIO_LEN_OBJECT_NAME
		if (strlen(sInfoVar.aucNomVar ) < OPCDEVIO_LEN_OBJECT_NAME) 
		{
			{
			OPCScopedLock sl( psInfoVar_mutex );

			psInfoVar[ulIndex].iType = sInfoVar.iType ;
			psInfoVar[ulIndex].iAcces = 0; //@@ Toujours en direct
			psInfoVar[ulIndex].iFormat = format;
			strcpy(psInfoVar[ulIndex].aucNomVar,sInfoVar.aucNomVar);
			strcpy(psInfoVar[ulIndex].aucChemin,sInfoVar.aucChemin);
			psInfoVar[ulIndex].usEtat = sInfoVar.usEtat ;
			psInfoVar[ulIndex].fTime.dwHighDateTime = sInfoVar.fTime.dwHighDateTime ;
			psInfoVar[ulIndex].fTime.dwLowDateTime = sInfoVar.fTime.dwLowDateTime ;
			psInfoVar[ulIndex].bTypeArrayChar = bTypeArrayChar;
			psInfoVar[ulIndex].dwIntName= tag->getNameInt() ;

			// renseigne l'ind de la var pour le prog qui demande
			// la creation de la var
			*pulIndInfoVar = ulIndex;
			DevioOpcHandleList[sInfoVar.ulHandle] = *pulIndInfoVar;

			// sauvegarde de l'ID de la var du prog qui demande
			// la creation de la var
			psInfoVar[ulIndex].ulHandle = sInfoVar.ulHandle;

			// ED-CT suite Elyo OPC performance
			aHandleOPCDevIOMap[psInfoVar[ulIndex].dwIntName] = ulIndex ;
			}

			if ( !g_Polling )
			{
				aDevioTagMap[ ulIndex ] = tag;
				tag->setUpdateMode( ( tag->isHisto() || tag->isStateItem() ) && g_QueuedHisto ? SODaSItemTag::poll : SODaSItemTag::report );
			}

			if (g_QueuedHisto && tag->isStateItem())
			{
				TimedValue histoValue;
				histoValue.timestamp = sInfoVar.fTime;
				histoValue.value = sInfoVar.Valeur;
				histoValue.state = sInfoVar.usEtat;

				tag->addHistoValue(histoValue);
			}

			if(format & VT_ARRAY) 
			{
				// initialize the array values
				SOCmnPointer<SODaSCache> cache = tag->getCache();
				SOCmnVariant value;
				SAFEARRAYBOUND dim; 
				void *voidArray;

				dim.lLbound = 0; 
				dim.cElements = sInfoVar.Valeur.sBuffer.usLength / arrayItemSize; 
				value.vt = format;
				value.parray = ::SafeArrayCreate(value.vt & ~VT_ARRAY, 1, &dim);
				if (sInfoVar.Valeur.sBuffer.usLength != 0 && sInfoVar.Valeur.sBuffer.pvData != 0)
				{
					SafeArrayAccessData(value.parray, (void **)&voidArray);
					if (value.vt == (VT_BOOL | VT_ARRAY))
					{
						PBYTE data = (PBYTE) voidArray;
						PBOOL pvData = (PBOOL) sInfoVar.Valeur.sBuffer.pvData;
						memset(data, 0, dim.cElements * value.parray->cbElements);
						for (ULONG i = 0; i < dim.cElements; ++i)
						{
							data[0] = pvData[i];
							data += value.parray->cbElements;
						}
					}
					else
						memcpy(voidArray, sInfoVar.Valeur.sBuffer.pvData, sInfoVar.Valeur.sBuffer.usLength);

					SafeArrayUnaccessData(value.parray);
				}
				cache->setValue(value);
			}
		}
		else
		{
			retour = OPC_ERR_LNGNOMVAR;
		}
	}
	else
	{
		// erreur d'alloc
		retour = OPC_ERR_MEM;
	}

return retour;
}

//----------------------------------------------------------------------------
//    FONCTION :
//       OPCStartServer()
//
//    DESCRIPTION :
//		Demarrage du Serveur OPC
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//       INT : Code retour
//
//  Technilog Gif-sur-Yvette : B.Greco.
//----------------------------------------------------------------------------
INTERFSERVOPC int OPCStartServer()
{
	int retour = OPC_OK;

	// demarre toolkit
	// apres le start, les clients peuvent acceder au serveur OPC
	if (g_entry->start())
	{
		g_events[0] = g_endEvent;
		g_events[1] = g_workEvent;

		bStarted = TRUE;
	}
	else
	{
		retour = OPC_ERR_START;
	}

	return (retour);
}
//----------------------------------------------------------------------------
//    FONCTION :
//       OPCRemoveAllVar()
//
//    DESCRIPTION :
//		Detruit toutes les vars OPC configurees
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//       INT : Code retour
//
//  Technilog Gif-sur-Yvette : B.Greco.
//----------------------------------------------------------------------------
INTERFSERVOPC int OPCRemoveAllVar()
{
	int retour = OPC_OK;

	// supprimer toutes les var OPC
	g_nsRoot->removeAllAdditionalElements();	
	g_nsRoot->removeAllLeafs();		
	g_nsRoot->removeAllBranches();	

	OPCScopedLock sl( psInfoVar_mutex );

	// supprimer la struct infovar
	free(psInfoVar);
	psInfoVar = NULL;
	g_ulNbVar = 0;

	DevioOpcHandleList.clear();

	return (retour);

} // RemoveAllVarOPC

//----------------------------------------------------------------------------
//    FONCTION :
//       OPCRemoveVar()
//
//    DESCRIPTION :
//		Detruit 1 var OPC configuree
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//       INT : Code retour
//
//  Technilog Gif-sur-Yvette :
//----------------------------------------------------------------------------
INTERFSERVOPC int OPCRemoveVar (OPCINFOVAR sInfoVar)
{
/*OPCScopedLock sl( psInfoVar_mutex );

int retour = OPC_ERR_VAR_NON_CONFIG;
ULONG	ulIndex;
NOEUD	stNoeud;


	// recherche de l'element a supprimer
	for( ulIndex = 0; ulIndex < g_ulNbVar; ulIndex++ )
	{
		if( psInfoVar[ulIndex].ulHandle == sInfoVar.ulHandle )
		{
			// Trouve
			break;
		}
	}

	// si trouve
	if (ulIndex < g_ulNbVar)
	{
		if( strlen( sInfoVar.aucChemin ) )
		{
			// rechercher tous les neoud dans le chemin
			if( ExtraitNoeudChemin( sInfoVar.aucChemin, &stNoeud ))
			{
				if( RemoveTreeElement( &stNoeud, sInfoVar.aucNomVar, psInfoVar[ulIndex].aucNomVar ))
					retour = OPC_OK;
			}
		}
		else
		{
			SOCmnPointer<SOCmnElement> Elt = new SOCmnElement( SOCMNOBJECT_TYPE_LEAF );		
			Elt->setName( _T(psInfoVar[ulIndex].aucNomVar) );

			HANDLE_OPC_DEVIO_MAP::iterator ii = aHandleOPCDevIOMap.find( Elt->getNameInt() );

			if( ii != aHandleOPCDevIOMap.end() )
				aHandleOPCDevIOMap.erase( ii );

			if( g_nsRoot->removeLeaf( Elt ) )
				retour = OPC_OK;

		}

		if( psInfoVar[ulIndex].Valeur.sBuffer.pvData )
			free( psInfoVar[ulIndex].Valeur.sBuffer.pvData );

		// clear de l'element
		memset( &psInfoVar[ulIndex], 0, sizeof( OPCINFOVAR ));

		stackIndexHoles.push(ulIndex);

		// 1 element reel en moins
		g_ulNbVarReal--;
	}

return (retour);
*/
return( OPC_OK );
} // RemoveAllVarOPC

//----------------------------------------------------------------------------
//    FONCTION :
//       OPCStopServer()
//
//    DESCRIPTION :
//		Arret du serveur OPC
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//       INT : Code retour
//
//  Technilog Gif-sur-Yvette : B.Greco.
//----------------------------------------------------------------------------
INTERFSERVOPC int OPCStopServer()
{
	int retour ;
	g_entry = ::getSODaSEntry();
	// destroy the request queue
	g_requestQueue.destroy();
	
	//Libération de la mémoire partagée
	
	// ED le 31/12/2007 plus besoin... ne crée pas de PB mais c'est plus propre..
	// MemShrFreeMnemo(MEMSHAREOPC);

	if (g_entry->terminate())
	{
//		on ne peut unregister car un client OPC peur remlancer le serveur automatiquement
//		g_entry->unregisterServer())
//		g_entry->unregisterCategories();
		retour = OPC_OK;
	}
	else
	{
		retour = OPC_ERR_END; 
	}
	return (retour);

} // OPCStopServer

//----------------------------------------------------------------------------
//    FONCTION :
//       SetStateOverride()
//
//    DESCRIPTION :
//		On force un changement de l'état de la donnée
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//       INT : Code retour
//
//  Technilog Gif-sur-Yvette : B.Greco.
//----------------------------------------------------------------------------
int SetStateOverride(OPCINFOVAR sInfoVar, ULONG ulIndice)
{
OPCScopedLock sl( psInfoVar_mutex );

	int retour = OPC_OK;
	BOOL   bChange = TRUE ;

	// suivant le type de var
	switch(psInfoVar[ulIndice].iFormat )
	{
	// char
 	case VT_I1:
		// la valeur a t elle changée
		if (psInfoVar[ulIndice].Valeur.c == sInfoVar.Valeur.c)
		{
			bChange = FALSE ; 

		}
		break;
	// byte
 	case VT_UI1:
		// la valeur a t elle changée
		if (psInfoVar[ulIndice].Valeur.by == sInfoVar.Valeur.by)
		{
			bChange = FALSE ; 
		}
		break;
	// short
 	case VT_I2:
		// la valeur a t elle changée
		if (psInfoVar[ulIndice].Valeur.s == sInfoVar.Valeur.s)
		{
			bChange = FALSE ; 
		}
		break;
	// ushort
 	case VT_UI2:
		// la valeur a t elle changée
		if (psInfoVar[ulIndice].Valeur.us == sInfoVar.Valeur.us)
		{
			bChange = FALSE ; 
		}
		break;
	// int
 	case VT_INT:
		// la valeur a t elle changée
		if (psInfoVar[ulIndice].Valeur.i == sInfoVar.Valeur.i)
		{
			bChange = FALSE ; 
		}
		break;
	// uint
 	case VT_UINT:
		// la valeur a t elle changée
		if (psInfoVar[ulIndice].Valeur.ui == sInfoVar.Valeur.ui)
		{
			bChange = FALSE ; 
		}
		break;
	// long
 	case VT_I4:
		// la valeur a t elle changée
		if (psInfoVar[ulIndice].Valeur.l == sInfoVar.Valeur.l)
		{
			bChange = FALSE ; 
		}
		break;
	// ulong
 	case VT_UI4:
		// la valeur a t elle changée
		if (psInfoVar[ulIndice].Valeur.ul == sInfoVar.Valeur.ul)
		{
			bChange = FALSE ; 
		}
		break;
	// float
 	case VT_R4:
		// la valeur a t elle changée
		if (psInfoVar[ulIndice].Valeur.f == sInfoVar.Valeur.f)
		{
			bChange = FALSE ; 
		}
		break;
	// double
 	case VT_R8:
		// la valeur a t elle changée
		if (psInfoVar[ulIndice].Valeur.d == sInfoVar.Valeur.d)
		{
			bChange = FALSE ; 
		}
		break;
	// bool
 	case VT_BOOL:
		// la valeur a t elle changée
		if (psInfoVar[ulIndice].Valeur.b == sInfoVar.Valeur.b)
		{
			bChange = FALSE ; 
		}
		break;

	// string 255 car
 	case VT_BSTR:
	// tableau de char
	case VT_I1 | VT_ARRAY:
	// tableau de byte
	case VT_UI1 | VT_ARRAY:
	// tableau de short
	case VT_I2 | VT_ARRAY:
	// tableau de ushort
	case VT_UI2 | VT_ARRAY:
	// tableau de int
	case VT_INT | VT_ARRAY:
	// tableau de uint
	case VT_UINT | VT_ARRAY:
	// tableau de long
	case VT_I4 | VT_ARRAY:
	// tableau de ulong
	case VT_UI4 | VT_ARRAY:
	// tableau de float
	case VT_R4 | VT_ARRAY:
	// tableau de double
	case VT_R8 | VT_ARRAY:
	// tableau de bool
	case VT_BOOL | VT_ARRAY:
		// la valeur a t elle changée
		if(psInfoVar[ulIndice].Valeur.sBuffer.usLength == sInfoVar.Valeur.sBuffer.usLength)
		{
			bChange = memcmp(psInfoVar[ulIndice].Valeur.sBuffer.pvData, sInfoVar.Valeur.sBuffer.pvData, sInfoVar.Valeur.sBuffer.usLength) != 0;
		}

		break;

	default:
		retour = OPC_ERR_FORMAT;
		break;
	}

	if ((!bChange) && (retour == OPC_OK))
	{
		psInfoVar[ulIndice].usEtat = OPCDEVIO_QUALITY_LOCAL_OVERRIDE;
	}

	return (retour);
}


VOID setCacheValue(int format, _OPCDEVIO_VALUE &Valeur, USHORT usEtat, FILETIME &fTime, SOCmnPointer<SODaSCache> cache)
{
	SOCmnVariant cacheValue;
	cache->getValue(cacheValue);

	BOOL bErreur = FALSE;
	USHORT usObjectSize = 0;
	switch( format )
	{
		case VT_BOOL:
			cacheValue.boolVal = (Valeur.b != 0 ? VARIANT_TRUE : VARIANT_FALSE);
		break;
		case VT_I1:
			cacheValue.cVal = Valeur.c ;
		break;
		case VT_UI1:
			cacheValue.bVal = Valeur.by ;
		break;
		case VT_I2:
			cacheValue.iVal = Valeur.s ;
		break;
		case VT_UI2:
			cacheValue.uiVal = Valeur.us ;
		break;
		case VT_I4:
			cacheValue.lVal = Valeur.l ;
		break;
		case VT_UI4:
			cacheValue.ulVal = Valeur.ul ;
		break;
		case VT_INT:
			cacheValue.intVal = Valeur.i ;
		break;
		case VT_UINT:
			cacheValue.uintVal = Valeur.ui ;
		break;
		case VT_R4:
			cacheValue.fltVal = Valeur.f ;
		break;
		case VT_R8:
			cacheValue.dblVal = Valeur.d ;
		break;
		case VT_BSTR:
		{
			std::wstring wstr( (wchar_t*)Valeur.sBuffer.pvData, Valeur.sBuffer.usLength / 2);
			std::string str;
			if ( wstr.size() > 0 )
			{
				str.resize( wstr.size() );
#if (_MSC_VER >= 1600)
				std::use_facet< std::ctype<wchar_t> >( std::locale() ).narrow( wstr.data(), wstr.data()+wstr.size(), '_', (char *)str.data() );
#else
				std::use_facet< std::ctype<wchar_t> >(std::locale(), 0, true).narrow(wstr.data(), wstr.data() + wstr.size(), '_', (char *)str.data());
#endif
			}

			cacheValue = str.c_str();
		}
		break;

		case (VT_R8 | VT_ARRAY):
			if (usObjectSize == 0) usObjectSize = 8;
		case (VT_I4 | VT_ARRAY):
		case (VT_UI4 | VT_ARRAY):
		case (VT_INT | VT_ARRAY):
		case (VT_UINT | VT_ARRAY):
		case (VT_R4 | VT_ARRAY):
		case (VT_BOOL | VT_ARRAY):
			if (usObjectSize == 0) usObjectSize = 4;
		case (VT_I2 | VT_ARRAY):
		case (VT_UI2 | VT_ARRAY):
			if (usObjectSize == 0) usObjectSize = 2;
		case (VT_I1 | VT_ARRAY):
		case (VT_UI1 | VT_ARRAY):
			if (usObjectSize == 0) usObjectSize = 1;
		{
			long lBound, uBound, lDim;
			lDim = Valeur.sBuffer.usLength / usObjectSize; 
			SafeArrayGetLBound(cacheValue.parray, 1, &lBound);
			SafeArrayGetUBound(cacheValue.parray, 1, &uBound);

			LONG usLength = (uBound - lBound + 1);

			if (usLength != lDim)
			{
				SAFEARRAYBOUND dim;
				dim.lLbound = 0; 
				dim.cElements = lDim; 
				SafeArrayRedim(cacheValue.parray, &dim);
			}

			if( format != (VT_BOOL | VT_ARRAY) )
			{
				void *data;
				SafeArrayAccessData(cacheValue.parray, &data);
				memcpy(data, Valeur.sBuffer.pvData, cacheValue.parray->cbElements * cacheValue.parray->rgsabound[0].cElements);
				SafeArrayUnaccessData(cacheValue.parray);
			}
			else
			{
				void *voidArray;
				SafeArrayAccessData(cacheValue.parray, &voidArray);

				PBYTE data = (PBYTE) voidArray;
				PBOOL pvData = (PBOOL) Valeur.sBuffer.pvData;
				memset(data, 0, cacheValue.parray->rgsabound[0].cElements * cacheValue.parray->cbElements);
				for (ULONG i = 0; i < cacheValue.parray->rgsabound[0].cElements; ++i)
				{
					data[0] = pvData[i];
					data += cacheValue.parray->cbElements;
				}

				SafeArrayUnaccessData(cacheValue.parray);
			}

		}
		break;

	case VT_DATE:
		{
		SYSTEMTIME st;
		FileTimeToSystemTime(&Valeur.fTime, &st);
		SystemTimeToVariantTime(&st, &cacheValue.dblVal);
		break;
		}

	default:
		bErreur = TRUE;
		break;
	}

	//@@@@@@@@ Modif B.GRECO 28 11 023 pour gagner en rapidite g_ulNbLecture++;

	if (bErreur == FALSE) 
	{
		usEtat = DevIO2OpcQuality(usEtat);

		if (usEtat != OPC_QUALITY_GOOD && usEtat != OPC_QUALITY_LOCAL_OVERRIDE)
			cache->setQuality(usEtat);
		else
			cache->setQuality(usEtat);

		cache->setValue(cacheValue);

		cache->setTimeStamp(&fTime);
	}
	else
	{
		cache->setQuality( OPC_QUALITY_CONFIG_ERROR );
		cache->setTimeStamp(&fTime);
	}
}

VOID setCacheValue(OPCINFOVAR &sInfoVar, SOCmnPointer<SODaSCache> cache)
{
	setCacheValue( sInfoVar.iFormat, sInfoVar.Valeur, sInfoVar.usEtat, sInfoVar.fTime, cache );
}



//----------------------------------------------------------------------------
//    FONCTION :
//       OPCWriteVar()
//
//    DESCRIPTION :
//		Ecriture d'une valeur d'une var OPC
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//       INT : Code retour
//
//  Technilog Gif-sur-Yvette : B.Greco.
//----------------------------------------------------------------------------
INTERFSERVOPC int OPCWriteVar(OPCINFOVAR sInfoVar, ULONG ulIndice)
{
	int retour = OPC_OK;
	USHORT usErreur, usEtatsave;
	DWORD	 dwEvent;
	BOOL	bSucces ;
	PCHAR	pchTmp2;
	INT		y;

    dwEvent = WaitForSingleObject(g_hsem,0);

    switch(dwEvent)
	{
    case    WAIT_FAILED:
        usErreur = (USHORT)GetLastError();
        break;
    case    WAIT_OBJECT_0:
        usErreur = NO_ERROR;
        break;
    case    WAIT_TIMEOUT:
        usErreur = NO_ERROR;
        break;
    default:
        usErreur = (USHORT)GetLastError();
        break;    
    }

	bool notify = false;
	DEVIO_TAG_MAP::iterator ii = aDevioTagMap.end();

	if (usErreur == NO_ERROR)
	{
		if (DevioOpcHandleList.count(sInfoVar.ulHandle) == 0)
		{
			ReleaseSemaphore(g_hsem,1,NULL);
			return OPC_ERR_VAR_NON_CONFIG;
		}

		ulIndice = DevioOpcHandleList[sInfoVar.ulHandle];

		// si L'iD ServOPC fourni par le prog appelant n'est pas sup 
		// au nombre max de var OPC 
		if (ulIndice < g_ulNbVar)
		{
			OPCINFOVAR tmp;
			std::auto_ptr<unsigned short> arrayOfCharToBSTR;

			{
			OPCScopedLock sl( psInfoVar_mutex );

			// Ajout CF 30/05/07  sauvegarde de l'ancien etat
			usEtatsave = psInfoVar[ulIndice].usEtat;

			psInfoVar[ulIndice].usEtat = sInfoVar.usEtat;
			
			psInfoVar[ulIndice].bHisto = sInfoVar.bHisto;
			
			if (retour == OPC_OK)
			{
				// Ajout CF 30/05/07  pour forcer l'écriture OPC des valeurs identiques d'une donnée
				if (stInit.bWriteSameValue && usEtatsave == OPCDEVIO_QUALITY_GOOD)
				{
					SetStateOverride(sInfoVar, ulIndice);
				}

				// affecte l'horodate
				psInfoVar[ulIndice].fTime  = sInfoVar.fTime;

				if ((psInfoVar[ulIndice].iFormat & VT_ARRAY) != 0 && psInfoVar[ulIndice].Valeur.sBuffer.pvData == 0)
				{
					psInfoVar[ulIndice].Valeur.sBuffer.pvData = malloc(psInfoVar[ulIndice].Valeur.sBuffer.usLengthMax);
				}

				// suivant le type de var
				switch(psInfoVar[ulIndice].iFormat )
				{
 				case VT_I1:
 				case VT_UI1:
 				case VT_I2:
 				case VT_UI2:
 				case VT_INT:
 				case VT_UINT:
 				case VT_I4:
 				case VT_UI4:
 				case VT_R4:
 				case VT_R8:
 				case VT_BOOL:
					psInfoVar[ulIndice].Valeur = sInfoVar.Valeur;
					break;

 				case VT_BSTR:
					if (sInfoVar.Valeur.sBuffer.usLength <= psInfoVar[ulIndice].Valeur.sBuffer.usLengthMax)
					{
						// remet a zero la valeur du tableau
						//memset(psInfoVar[ulIndice].Valeur.sBuffer.pvData, 0,((psInfoVar[ulIndice].Valeur.sBuffer.usLengthMax+1)*sizeof(USHORT)) );

						// @@ BG voir si tableau de char ou String au sens Devio
						if(psInfoVar[ulIndice].bTypeArrayChar == TRUE)
						{
							// recupere le tableau de char sous forme de BSTR
							pchTmp2 = (PCHAR)sInfoVar.Valeur.sBuffer.pvData;
							arrayOfCharToBSTR = std::auto_ptr<unsigned short>(new unsigned short[sInfoVar.Valeur.sBuffer.usLength + 1]);

							for(y = 0; y < sInfoVar.Valeur.sBuffer.usLength; ++y)
							{
								arrayOfCharToBSTR.get()[y] = pchTmp2[y];
							}
							arrayOfCharToBSTR.get()[y] = 0;
						}
						else
						{
							memcpy(psInfoVar[ulIndice].Valeur.sBuffer.pvData,  sInfoVar.Valeur.sBuffer.pvData,
								sInfoVar.Valeur.sBuffer.usLength);

							psInfoVar[ulIndice].Valeur.sBuffer.usLength = sInfoVar.Valeur.sBuffer.usLength;
						}
					}
					else
					{
						retour = OPC_ERR_LNGSTRING;
					}
					break;

				case VT_I1 | VT_ARRAY:
				case VT_UI1 | VT_ARRAY:
				case VT_I2 | VT_ARRAY:
				case VT_UI2 | VT_ARRAY:
				case VT_INT | VT_ARRAY:
				case VT_UINT | VT_ARRAY:
				case VT_I4 | VT_ARRAY:
				case VT_UI4 | VT_ARRAY:
				case VT_R4 | VT_ARRAY:
				case VT_R8 | VT_ARRAY:
				case VT_BOOL | VT_ARRAY:
					memcpy(psInfoVar[ulIndice].Valeur.sBuffer.pvData, sInfoVar.Valeur.sBuffer.pvData, sInfoVar.Valeur.sBuffer.usLength);
					psInfoVar[ulIndice].Valeur.sBuffer.usLength = sInfoVar.Valeur.sBuffer.usLength;
					break;

				case VT_DATE:
					psInfoVar[ulIndice].Valeur = sInfoVar.Valeur;
					break;

				default:
					retour = OPC_ERR_FORMAT;
					break;
				}
			}

			tmp = psInfoVar[ulIndice];
			} // Unlock

			if ( !g_Polling )
			{
				if ( retour == OPC_OK && ( ii = aDevioTagMap.find( ulIndice ) ) != aDevioTagMap.end() )
				{
					_TRACEC(SOCMNTRACE_L_WRN, SOCMNTRACE_G_USER2, ii->second->getObjTraceId(), (_T("OPCWriteVar %s"), tmp.aucNomVar))
					if (g_QueuedHisto && sInfoVar.bHisto && !ii->second->isHisto())
					{
						ii->second->setHisto();
						if (ii->second->getUpdateMode() == SODaSItemTag::report)
							ii->second->setUpdateMode(SODaSItemTag::poll);
					}

					if (g_QueuedHisto && ( ii->second->isHisto() || ii->second->isStateItem() ) )
					{
						TimedValue histoValue;
						histoValue.timestamp = tmp.fTime;
						histoValue.value = tmp.Valeur;
						histoValue.state = tmp.usEtat;

						ii->second->addHistoValue(histoValue);
					}
					else
					{
						if(tmp.bTypeArrayChar == TRUE)
						{
							_OPCDEVIO_VALUE Valeur;
							wchar_t* pwchar = new wchar_t[sInfoVar.Valeur.sBuffer.usLength + 1];
							for (int i = 0; i < sInfoVar.Valeur.sBuffer.usLength + 1; ++i)
								pwchar[i] = arrayOfCharToBSTR.get()[i];
							Valeur.sBuffer.pvData = pwchar;
							Valeur.sBuffer.usLength = 2 * sInfoVar.Valeur.sBuffer.usLength;
							setCacheValue(VT_BSTR, Valeur, sInfoVar.usEtat, sInfoVar.fTime, ii->second->getCache());
							delete[] pwchar;
						}
						else
							setCacheValue( tmp, ii->second->getCache() );

						if (ii->second->getUpdateMode() == SODaSItemTag::report)
							notify = true;
					}

					SOCmnPointer<SODaSProperty> property = ii->second->getProperty(OPC_PROP_ADDRESS);
					if (!!property)
					{
						_OPCDEVIO_VALUE Valeur;
						wchar_t* pwchar = new wchar_t[strlen((PSZ)sInfoVar.aucAddress) + 1];
						for (int i = 0; i < strlen((PSZ)sInfoVar.aucAddress) + 1; ++i)
							pwchar[i] = sInfoVar.aucAddress[i];
						Valeur.sBuffer.pvData = pwchar;
						Valeur.sBuffer.usLength = 2 * strlen((PSZ)sInfoVar.aucAddress);
						setCacheValue(VT_BSTR, Valeur, sInfoVar.usEtat, sInfoVar.fTime, property->getCache());
						delete[] pwchar;
						if (property->getUpdateMode() == SODaSItemTag::report)
							property->notifyAllConnectedObjects();
					}
					property = ii->second->getProperty(OPC_PROP_IS_HISTORY);
					if (!!property)
					{
						_OPCDEVIO_VALUE Valeur;
						Valeur.b = ii->second->isHisto();
						setCacheValue( VT_BOOL, Valeur, sInfoVar.usEtat, sInfoVar.fTime, property->getCache());
						if (property->getUpdateMode() == SODaSItemTag::report)
							property->notifyAllConnectedObjects();
					}
					property = ii->second->getProperty(OPC_PROP_PERIODICITY);
					if (!!property)
					{
						_OPCDEVIO_VALUE Valeur;
						Valeur.ul = sInfoVar.ulPeriodicity;
						setCacheValue( VT_UI4, Valeur, sInfoVar.usEtat, sInfoVar.fTime, property->getCache());
						if (property->getUpdateMode() == SODaSItemTag::report)
							property->notifyAllConnectedObjects();
					}
					property = ii->second->getProperty(OPC_PROP_ALARM_LOWER_BOUND);
					if (!!property)
					{
						_OPCDEVIO_VALUE Valeur;
						Valeur.d = sInfoVar.dAlarmLowerBound;
						setCacheValue( VT_R8, Valeur, sInfoVar.usEtat, sInfoVar.fTime, property->getCache());
						if (property->getUpdateMode() == SODaSItemTag::report)
							property->notifyAllConnectedObjects();
					}
					property = ii->second->getProperty(OPC_PROP_ALARM_UPPER_BOUND);
					if (!!property)
					{
						_OPCDEVIO_VALUE Valeur;
						Valeur.d = sInfoVar.dAlarmUpperBound;
						setCacheValue( VT_R8, Valeur, sInfoVar.usEtat, sInfoVar.fTime, property->getCache());
						if (property->getUpdateMode() == SODaSItemTag::report)
							property->notifyAllConnectedObjects();
					}
				}
			}
		}
		else
		{
			retour = OPC_ERR_VAR_NON_CONFIG;
		}

		//libère le sémaphore
		bSucces = ReleaseSemaphore(g_hsem,1,NULL);
	}

	if (notify)
		ii->second->notifyAllConnectedObjects();

	return retour;
}


INTERFSERVOPC int OPCSendEvent(OPCEVENT sEvent, ULONG ulIndice)
{
	return OPC_ERR_SYSTEM; // Non supporté
}

//----------------------------------------------------------------------------
//    FONCTION :
//       buildNameSpace()
//
//    DESCRIPTION :
//		Construction de l'arbre OPC
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		TRUE si OK sinon FALSE
//
//  Technilog Gif-sur-Yvette : B.Greco.
//----------------------------------------------------------------------------
void buildNameSpace(
	IN SODaSEntry *entry)	// entry object
{

	SOCmnPointer<Tag> tag;
	SOCmnPointer<SODaSProperty> prop;

	g_nsRoot = entry->getNameSpaceRoot();


} // buildNameSpace

//----------------------------------------------------------------------------
//    FONCTION :
//       RechercheIndiceVarNom()
//
//    DESCRIPTION :
//		Recherche la var dans le tableau psInfoVar par rapport au nom
//
//    PARAMETRES:
//		LPCTSTR : Nom de la var
//		PLONG	: indice de la var
//
//    CODE DE RETOUR :
//		TRUE si OK sinon FALSE
//
//  Technilog Gif-sur-Yvette : B.Greco.
//----------------------------------------------------------------------------
BOOL RechercheIndiceVarNom(LPCTSTR NomVar, PULONG plIndice)
{
OPCScopedLock sl( psInfoVar_mutex );

	BOOL bRetour = FALSE;
	ULONG	i;

	for (i=0; i < g_ulNbVar; i++)
	{
		if(strcmp(NomVar, psInfoVar[i].aucNomVar)==0)
		{
			// var trouve
			bRetour = TRUE;
			*plIndice = i;
			break;
		}
	}
	return bRetour;
}
//----------------------------------------------------------------------------
//    FONCTION :
//       RechercheIndiceVarID()
//
//    DESCRIPTION :
//		Recherche la var dans le tableau psInfoVar par rapport à l'ID
//
//    PARAMETRES:
//		DWORD : ID var
//		PLONG	: indice de la var
//
//    CODE DE RETOUR :
//		TRUE si OK sinon FALSE
//
//  Technilog Gif-sur-Yvette : B.Greco.
//----------------------------------------------------------------------------
BOOL RechercheIndiceVarID(DWORD IDVar, PULONG plIndice)
{
BOOL bRetour = FALSE;

	// On attend le MUTEX de protection
	WaitForSingleObject(hMutexProtection,INFINITE);
	
	HANDLE_OPC_DEVIO_MAP::iterator ii = aHandleOPCDevIOMap.find(IDVar);

	if( ii != aHandleOPCDevIOMap.end() )
	{
		// ED-CT suite Elyo OPC performance
		*plIndice	= ii->second;
		bRetour		= TRUE;
	}

	// On rend le MUTEX
	ReleaseMutex(hMutexProtection);	

	return bRetour;
}
//----------------------------------------------------------------------------
//    FONCTION :
//       ExtraitNoeudChemin()
//
//    DESCRIPTION :
//		Extrait les noeud du chemin
//
//    PARAMETRES:
//		LPCTSTR : Chemin
//		PNOEUD	: struct noeud
//
//    CODE DE RETOUR :
//		TRUE si OK sinon FALSE
//
//  Technilog Gif-sur-Yvette : B.Greco.
//----------------------------------------------------------------------------
BOOL ExtraitNoeudChemin(LPSTR szChemin,PNOEUD psNoeud)
{
BOOL	bRetour = TRUE;
BOOL	bFin = FALSE;
PCHAR	pszTok =NULL;
INT		i;

	// recuperer le premier noeud
	pszTok = strtok(szChemin, CH_SEPARATEUR_NOEUD);
	psNoeud->usNbNiveauNoeud = 0;

	if (pszTok != NULL)
	{
		// securite
		if(strlen(pszTok) < OPCDEVIO_LEN_OBJECT_NAME) 
		{
			// sauvegarde du 1 noeud
			strcpy(psNoeud->stInfoNoeud[0].aucNomNoeud ,  pszTok);
			psNoeud->usNbNiveauNoeud++;
		}
		else
		{
			bRetour = FALSE;
		}
		// si pas d'erreur
		if(bRetour)
		{
			// pour tous les autre noeuds
			for(i=1;(i<MAX_NOEUD) && (bRetour) && (bFin == FALSE);i++)
			{
				pszTok = strtok (NULL, CH_SEPARATEUR_NOEUD);
				if (pszTok != NULL)
				{
					// securite
					if(strlen(pszTok) < OPCDEVIO_LEN_OBJECT_NAME) 
					{
						// sauvegarde du noeud
						strcpy(psNoeud->stInfoNoeud[i].aucNomNoeud ,  pszTok);
						psNoeud->usNbNiveauNoeud++;
					}
					else
					{
						bRetour = FALSE;
					}
				}
				else
				{
					bFin=TRUE;
				}
			}
		}
	}
	else
	{
		// un seul noeud !!!!
		// securite
		if(strlen(szChemin) < OPCDEVIO_LEN_OBJECT_NAME) 
		{
			// sauvegarde du 1 noeud
			strcpy(psNoeud->stInfoNoeud[0].aucNomNoeud ,  szChemin);
			psNoeud->usNbNiveauNoeud++;
		}
		else
		{
			bRetour = FALSE;
		}
	}

return(bRetour);
}

//----------------------------------------------------------------------------
//    FONCTION :
//       MajArbre()
//
//    DESCRIPTION :
//		Maj de  l'arbre C;A.d creation si noeud inexistant
//
//    PARAMETRES:
//		PINT : Indice de l'element noeud ou le tag doit etre ajoute
//		PNOEUD	: struct noeud
//      BOOL : find si recherche seulement
//
//    CODE DE RETOUR :
//		TRUE si OK sinon FALSE
//
//  Technilog Gif-sur-Yvette : B.Greco.
//----------------------------------------------------------------------------
BOOL MajArbre(PINT piIndiceElt,PNOEUD psNoeud,BOOL find)
{
BOOL	bRetour = TRUE;
SOCmnPointer<SODaSNode> nodestLevel;
INT i;
BOOL	bNoeudExiste = TRUE;

	// pour tous les niveaux
	for(i=0;i<psNoeud->usNbNiveauNoeud; i++)
	{
		if (i == 0)
		{
 			// on cherche le noeud 1 sous le root
			Element[i] = g_nsRoot->getElement(_T(psNoeud->stInfoNoeud[i].aucNomNoeud));
			// si trouve
			if((SOCmnElement*)Element[i] ) 
			{
				// noeud existant
				bNoeudExiste = TRUE;
			}
			else if (!find)
			{
				// sinon 
				// creation du noeud sous le root
				bNoeudExiste = FALSE;
				nodestLevel = new SODaSNodeDefault(_T(psNoeud->stInfoNoeud[i].aucNomNoeud)); 
				g_nsRoot->addBranch(nodestLevel);
				// on init 
				Element[i] = g_nsRoot->getElement(_T(psNoeud->stInfoNoeud[i].aucNomNoeud));
			}
			else
			{
				bRetour = FALSE;
				break;
			}
		}
		else
		{
			// si noeud precedent existant
			if(bNoeudExiste)
			{
				// cherche le sous noeud suivant
				Element[i] = Element[i-1]->findBranch(_T(psNoeud->stInfoNoeud[i].aucNomNoeud));

				// si non trouve
				if((SOCmnElement*)Element[i] == 0 )
				{
					// cherche le sous noeud suivant
					Element[i] = Element[i-1]->findLeaf(_T(psNoeud->stInfoNoeud[i].aucNomNoeud));

					// si non trouve
					if((SOCmnElement*)Element[i] == 0 && !find )
					{
						// creation du noeud sous le noeud precedent
						bNoeudExiste = FALSE;
						nodestLevel = new SODaSNodeDefault(_T(psNoeud->stInfoNoeud[i].aucNomNoeud)); 
						if(Element[i-1]->addBranch(nodestLevel))
						{
							// on se positionne dessus pour ajouter les noeud suivant
							Element[i] = Element[i-1]->findBranch(_T(psNoeud->stInfoNoeud[i].aucNomNoeud));
						}
						else
						{
							// erreur
							bRetour = FALSE;
							break;
						}
					}
					else if ((SOCmnElement*)Element[i] == 0)
					{
						bRetour = FALSE;
						break;
					}
				}
			}
			else if (!find)
			{
				// creation du noeud suivant
				nodestLevel = new SODaSNodeDefault(_T(psNoeud->stInfoNoeud[i].aucNomNoeud)); 
				if(Element[i-1]->addBranch(nodestLevel))
				{
					// on se positionne dessus pour ajouter les noeud suivant
					Element[i] = Element[i-1]->findBranch(_T(psNoeud->stInfoNoeud[i].aucNomNoeud));
				}
				else
				{
					// erreur
					bRetour = FALSE;
					break;
				}
			}
			else
			{
				// erreur
				bRetour = FALSE;
				break;
			}
		}
	}
	// si pas d'erreur 
	if(bRetour)
	{
		//DernierElement = Element[i-1]->findBranch(_T(psNoeud->stInfoNoeud[i-1].aucNomNoeud));
		*piIndiceElt = i-1;
	}

return(bRetour);
}


//----------------------------------------------------------------------------
//    FONCTION :
//       RemoveTreeElement()
//
//    DESCRIPTION :
//		Maj de  l'arbre C;A.d suppression Branch (et eventuellement Leaf)
//
//    PARAMETRES:
//		PSZ : nom du noeud (peut etre different du nom de la variable dans le cas d'une Leaf
//		PNOEUD	: struct noeud
//
//    CODE DE RETOUR :
//		TRUE si OK sinon FALSE
//
//  Technilog Gif-sur-Yvette : 
//----------------------------------------------------------------------------
BOOL RemoveTreeElement( PNOEUD psNoeud, PSZ pszName, PSZ pszNameChange )
{
BOOL	bRetour = FALSE;
SOCmnPointer<SODaSNode> nodestLevel;
INT i;
BOOL	bNoeudExiste = FALSE;
SOCmnPointer<SOCmnElement> Elt;

	// pour tous les niveaux
	for( i = 0; i < psNoeud->usNbNiveauNoeud; i++ )
	{
		if ( i == 0 )
		{
 			// on cherche le noeud 1 sous le root
			Element[i] = g_nsRoot->getElement( _T(psNoeud->stInfoNoeud[i].aucNomNoeud) );

			// si trouve
			if( (SOCmnElement*)Element[i] ) 
				bNoeudExiste = TRUE;

		}
		else
		{
			// si noeud precedent existant
			if( bNoeudExiste )
			{
				// cherche le sous noeud suivant
				Element[i] = Element[i - 1]->findBranch( _T(psNoeud->stInfoNoeud[i].aucNomNoeud) );

				// si trouve
				if( (SOCmnElement*)Element[i] ) 
					bNoeudExiste = TRUE;
				else
					bNoeudExiste = FALSE;
			}
		}
	}

	if( bNoeudExiste )
	{
		// cherche le sous noeud suivant
		Element[i] = Element[i - 1]->findLeaf( _T(pszNameChange) );

		// si trouve
		if( (SOCmnElement*)Element[i] ) 
		{
			// noeud existant
			bNoeudExiste = TRUE;
		}
		else
			bNoeudExiste = FALSE;
		
		if( bNoeudExiste )
		{
			HANDLE_OPC_DEVIO_MAP::iterator ii = aHandleOPCDevIOMap.find( Element[i]->getNameInt() );

			if( ii != aHandleOPCDevIOMap.end() )
			{
				if ( !g_Polling )
				{
					DEVIO_TAG_MAP::iterator i2 = aDevioTagMap.find( ii->second );
					if ( i2 != aDevioTagMap.end() )
						aDevioTagMap.erase( i2 );
				}

				aHandleOPCDevIOMap.erase( ii );
			}

			if( Element[i - 1]->removeLeaf( Element[i] ))
				bRetour = TRUE;
		}

		// supprimer la branche eventuelle
		if( bRetour )
		{
			if( strcmp( pszName, pszNameChange ))
			{
				switch( i )
				{
				case 0:
					bRetour = FALSE;
					break;

				case 1:
					if( g_nsRoot->removeBranch( Element[0] ))
						bRetour = TRUE;
					break;
				
				default:
					if( Element[i - 2]->removeBranch( Element[i - 1] ))
						bRetour = TRUE;
					break;
				}
			}
		}
	}

return( bRetour );
}

static
USHORT stInit_pFctEcrOPC( POPCINFOVAR psDevioOPCServerData )
{
	__try
	{
		return stInit.pFctEcrOPC( psDevioOPCServerData, FALSE );
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ), EXCEPTION_EXECUTE_HANDLER )
	{
		abort();
		return 0;
	}
}

static
USHORT stInit_pFctSetPollingOpc( POPCINFOVAR psDevioOPCServerData, ULONG periodicity )
{
	__try
	{
		return stInit.pFctSetPollingOpc( psDevioOPCServerData, periodicity );
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ), EXCEPTION_EXECUTE_HANDLER )
	{
		abort();
		return 0;
	}
}

static
USHORT stInit_pFctSetBoundOpc( POPCINFOVAR psDevioOPCServerData, BOOL bLowerBound, DOUBLE dValue )
{
	__try
	{
		return stInit.pFctSetBoundOpc( psDevioOPCServerData, bLowerBound, dValue );
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ), EXCEPTION_EXECUTE_HANDLER )
	{
		abort();
		return 0;
	}
}

bool processArray(const SOCmnVariant& writeValue, POPCINFOVAR psInfoVarTmp)
{
	USHORT usObjectSize = 0;

	switch(psInfoVarTmp->iFormat & ~VT_ARRAY)
	{
		case VT_UI1:
		case VT_I1:
			usObjectSize = 1;
			break;
		case VT_UI2:
		case VT_I2:
			usObjectSize = 2;
			break;
		case VT_UINT:
		case VT_INT:
		case VT_UI4:
		case VT_I4:
		case VT_R4:
		case VT_BOOL:
			usObjectSize = 4;
			break;
		case VT_R8:
			usObjectSize = 8;
			break;
		default:
			return false; // Provisoire
	}

	long lBound, uBound, lDim;
	SafeArrayGetLBound(writeValue.parray, 1, &lBound);
	SafeArrayGetUBound(writeValue.parray, 1, &uBound);

	lDim = (uBound-lBound+1);
	LONG usLength = lDim * usObjectSize;
	if (usLength > psInfoVarTmp->Valeur.sBuffer.usLengthMax || lBound != 0)
		return false;
	void * voidArray;
	if (psInfoVarTmp->Valeur.sBuffer.pvData == 0)
		psInfoVarTmp->Valeur.sBuffer.pvData = malloc(psInfoVarTmp->Valeur.sBuffer.usLengthMax);

	SafeArrayAccessData(writeValue.parray, &voidArray);

	if( (psInfoVarTmp->iFormat & ~VT_ARRAY) != VT_BOOL )
	{
		memcpy(psInfoVarTmp->Valeur.sBuffer.pvData, voidArray, usLength);
	}
	else
	{
		PBYTE data = (PBYTE) voidArray;
		PBOOL pvData = (PBOOL) psInfoVarTmp->Valeur.sBuffer.pvData;
		for (ULONG i = 0; i < writeValue.parray->rgsabound[0].cElements; ++i)
		{
			pvData[i] = data[0];
			data += writeValue.parray->cbElements;
		}
	}

	SafeArrayUnaccessData(writeValue.parray);

	psInfoVarTmp->Valeur.sBuffer.usLength = (USHORT)(usLength);

	return true;
}

//----------------------------------------------------------------------------
//    FONCTION :
//       handleRequest()
//
//    DESCRIPTION :
//		Rechercher dans le tableau psInfoVar l'indice de la var suivant le nom
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//  Technilog Gif-sur-Yvette : B.Greco.
//----------------------------------------------------------------------------
void Tag::handleRequest(
	IN SODaSRequest *req)	// request
{
	SOCmnPointer<SODaSCache> cache = req->getCache();
	SOCmnPointer<Item> item = (Item *)req->getItem();
	SOCmnPointer<SODaSItemTag> tagMe = req->getItemTag();
	SOCmnString cacheStr;
	BOOL bErreur = FALSE;
	USHORT usRetour;
	USHORT usErreur = NO_ERROR;
	DWORD	 dwEvent;
	BOOL	bSucces ;
	PUSHORT pusTmp = NULL;

    dwEvent = WaitForSingleObject(g_hsem,0);

    switch(dwEvent)
        {
    case    WAIT_FAILED:
        usErreur = (USHORT)GetLastError();
        break;
    case    WAIT_OBJECT_0:
        usErreur = NO_ERROR;
        break;
    case    WAIT_TIMEOUT:
        usErreur = NO_ERROR;
        break;
    default:
        usErreur = (USHORT)GetLastError();
        break;    
        }

	if (usErreur == NO_ERROR)
	{
		if( psInfoVar[m_indice].aucNomVar[0] != '\0' )
		{
			if (req->getOperation() == SODaSRequest::read)
			{
				OPCINFOVAR tmp;
				{
				// handleRequest n'est appelé que pour l'abonnement initial
				OPCScopedLock sl( psInfoVar_mutex );

				TimedValue value;
				if (g_QueuedHisto && ( isHisto() || isStateItem() ) && item->getNextHistoValue(value))
				{
					psInfoVar[m_indice].fTime = value.timestamp;
					psInfoVar[m_indice].Valeur = value.value;
					psInfoVar[m_indice].usEtat = value.state;
				}
				tmp = psInfoVar[m_indice];
				}

				setCacheValue( tmp, cache );
				if ( getUpdateMode() == SODaSItemTag::report )
				{
					_TRACE(SOCMNTRACE_L_WRN, SOCMNTRACE_G_USER2, (_T("Tag::handleRequest %s"), tmp.aucNomVar))
					notifyAllConnectedObjects();
				}
			}
			else
			{
				SOCmnVariant writeValue;
				req->getWriteValue(writeValue);
				{
				OPCScopedLock sl( psInfoVar_mutex );
				POPCINFOVAR psInfoVarTmp = &psInfoVar[m_indice];

				int LngVal = 0;
				int Ind = 0;
				BOOL UnSurDeux = TRUE;
				BOOL FinChaine = FALSE;

				if ((psInfoVarTmp->iFormat & VT_ARRAY) == 0)
				{
					switch(psInfoVarTmp->iFormat)
					{
					case VT_I1:
						psInfoVarTmp->Valeur.c  = writeValue.cVal;
						break;
					case VT_UI1:
						psInfoVarTmp->Valeur.by  = writeValue.bVal;
						break;
					case VT_I2:
						psInfoVarTmp->Valeur.s  = writeValue.iVal;
						break;
					case VT_UI2:
						psInfoVarTmp->Valeur.us  = writeValue.uiVal;
						break;
					case VT_INT:
						psInfoVarTmp->Valeur.i   = writeValue.intVal;
						break;
					case VT_UINT:
						psInfoVarTmp->Valeur.ui  = writeValue.uintVal;
						break;
					case VT_I4:
						psInfoVarTmp->Valeur.l =  writeValue.lVal;
						break;
					case VT_UI4:
						psInfoVarTmp->Valeur.ul = writeValue.ulVal;
						break;
					case VT_R4:
						psInfoVarTmp->Valeur.f = writeValue.fltVal;
						break;
					case VT_R8:
						psInfoVarTmp->Valeur.d = writeValue.dblVal;
						break;
					case VT_BSTR:
						pusTmp = reinterpret_cast<PUSHORT>(writeValue.bstrVal);
						Ind = 0;
						FinChaine = FALSE;
						if (psInfoVarTmp->bTypeArrayChar)
						{
							memset(psInfoVarTmp->Valeur.sBuffer.pvData, 0, psInfoVarTmp->Valeur.sBuffer.usLengthMax );
							while (Ind < psInfoVarTmp->Valeur.sBuffer.usLengthMax && !FinChaine)
							{
								if (*pusTmp == 0)
									FinChaine = TRUE;
								else
								{
									((CHAR*)(psInfoVarTmp->Valeur.sBuffer.pvData))[Ind] = (CHAR)(*pusTmp);
									++Ind;
									++pusTmp;
								}
							}
							psInfoVarTmp->Valeur.sBuffer.usLength = Ind;
						}
						else
						{
							while ((Ind < psInfoVarTmp->Valeur.sBuffer.usLengthMax / 2 ) && (FinChaine == FALSE))
							{
								if (*pusTmp > 0)
								{
									Ind++;
									pusTmp ++;
								}
								else
								{
									FinChaine = TRUE;
								}
							}
							psInfoVarTmp->Valeur.sBuffer.usLength = Ind * 2;

							// remet a zero la valeur du tableau
							memset(psInfoVarTmp->Valeur.sBuffer.pvData, 0, psInfoVarTmp->Valeur.sBuffer.usLengthMax );
							memcpy(psInfoVarTmp->Valeur.sBuffer.pvData, writeValue.bstrVal, psInfoVarTmp->Valeur.sBuffer.usLength );
						}
						break;

					case VT_BOOL:
						psInfoVarTmp->Valeur.b = writeValue.boolVal;
						break;

					case VT_DATE:
						{
						SYSTEMTIME st;
						VariantTimeToSystemTime(writeValue.date, &st);
						SystemTimeToFileTime(&st, &psInfoVarTmp->Valeur.fTime);
						break;
						}
					default:
						bErreur = TRUE;
						break;
					}
				}
				// Array
				else if (SafeArrayGetDim(writeValue.parray) != 1)
				{
					bErreur = TRUE;
				}
				// Array à une dimension
				else
				{
					bErreur = !processArray(writeValue, psInfoVarTmp);
				}

				//////////////////////////////////////////////////////////////////////////
				// @@ Le cas des ecritures des tableaux depuis le client n'est pas traité
				//////////////////////////////////////////////////////////////////////////

				// on avertie le thread principale qu'une ecriture 
				// du client est arrive
				if (bErreur == FALSE && stInit.pFctEcrOPC != NULL)
				{
					{
					OPCINFOVAR sInfoVarTmp = *psInfoVarTmp; // A faire avant le unlock

					OPCScopedUnlock unlock( sl );

					usRetour = stInit_pFctEcrOPC( &sInfoVarTmp );
					} // unlock disparait : on se relocke

					// recalculer le pointeur qui a pu changer pendant le unlock
					psInfoVarTmp = &psInfoVar[m_indice];

					psInfoVarTmp->usEtat = usRetour;

				}
				} // Unlock
				if (bErreur == FALSE && stInit.pFctEcrOPC != NULL)
				{
					cache->setQuality(DevIO2OpcQuality(usRetour));
					cache->setValue(writeValue);
				}
			}

			req->complete();
		}
			//libère le sémaphore
		bSucces = ReleaseSemaphore(g_hsem,1,NULL);
	}


} // handleRequest

void Property::handleRequest(IN SODaSRequest *request) {
	if (getPropertyId() >= OPC_PROP_FIRST_PROPERTY || getPropertyId() < OPC_PROP_LAST_PROPERTY)
	{
		SOCmnPointer<SODaSCache> cache = request->getCache();
		cache->setQuality(OPC_QUALITY_GOOD);
		SOCmnPointer<Tag> tag = (Tag*)getParentBranch();

		if (request->getOperation() == SODaSRequest::read)
		{
			OPCINFOVAR tmp;
			{
			// handleRequest n'est appelé que pour l'abonnement initial
			OPCScopedLock sl( psInfoVar_mutex );
			tmp = psInfoVar[tag->getIndex()];
			} // Unlock

			_OPCDEVIO_VALUE Valeur;
			switch (getPropertyId())
			{
				case OPC_PROP_ADDRESS:
				{
					std::string address = tag->address();
					wchar_t* pwchar = new wchar_t[address.length() + 1];
					for (int i = 0; i < address.length() + 1; ++i)
						pwchar[i] = address[i];
					Valeur.sBuffer.pvData = pwchar;
					Valeur.sBuffer.usLength = 2 * address.length();
					setCacheValue(VT_BSTR, Valeur, tmp.usEtat, tmp.fTime, cache);
					delete[] pwchar;
					break;
					}
				case OPC_PROP_IS_HISTORY:
					Valeur.b = tag->isHisto();
					setCacheValue( VT_BOOL, Valeur, tmp.usEtat, tmp.fTime, cache);
					break;
				case OPC_PROP_PERIODICITY:
					Valeur.ul = tag->periodicity();
					setCacheValue( VT_UI4, Valeur, tmp.usEtat, tmp.fTime, cache);
					break;
				case OPC_PROP_ALARM_LOWER_BOUND:
					Valeur.d = tag->lowerBound();
					setCacheValue( VT_R8, Valeur, tmp.usEtat, tmp.fTime, cache);
					break;
				case OPC_PROP_ALARM_UPPER_BOUND:
					Valeur.d = tag->upperBound();
					setCacheValue( VT_R8, Valeur, tmp.usEtat, tmp.fTime, cache);
					break;
			}

			if ( getUpdateMode() == SODaSItemTag::report )
			{
				_TRACE(SOCMNTRACE_L_WRN, SOCMNTRACE_G_USER2, (_T("Property::handleRequest %s"), tmp.aucNomVar))
				notifyAllConnectedObjects();
			}
		}
		else if (getPropertyId() == OPC_PROP_PERIODICITY && request->getOperation() == SODaSRequest::write)
		{
			OPCScopedLock sl( psInfoVar_mutex );
			POPCINFOVAR psInfoVarTmp = &psInfoVar[tag->getIndex()];

			SOCmnVariant writeValue;
			request->getWriteValue(writeValue);

			if (stInit.pFctSetPollingOpc != NULL)
			{
				USHORT usRetour;
				{
				OPCINFOVAR sInfoVarTmp = *psInfoVarTmp; // A faire avant le unlock

				OPCScopedUnlock unlock( sl );

				usRetour = stInit_pFctSetPollingOpc( &sInfoVarTmp, writeValue.ulVal );

				if (usRetour == OPCDEVIO_QUALITY_LOCAL_OVERRIDE || usRetour == OPCDEVIO_QUALITY_GOOD)
				{
					tag->periodicity(writeValue.ulVal);
					psInfoVarTmp->ulPeriodicity = writeValue.ulVal;
				}

				// unlock disparait : on se relocke
				}
				// recalculer le pointeur qui a pu changer pendant le unlock
				psInfoVarTmp = &psInfoVar[tag->getIndex()];

				psInfoVarTmp->usEtat = usRetour;
				cache->setQuality(DevIO2OpcQuality(usRetour));
				if (usRetour == OPCDEVIO_QUALITY_LOCAL_OVERRIDE || usRetour == OPCDEVIO_QUALITY_GOOD)
					cache->setValue(writeValue);
			}
		}
		else if ((getPropertyId() == OPC_PROP_ALARM_LOWER_BOUND || getPropertyId() == OPC_PROP_ALARM_UPPER_BOUND) && request->getOperation() == SODaSRequest::write)
		{
			OPCScopedLock sl( psInfoVar_mutex );
			POPCINFOVAR psInfoVarTmp = &psInfoVar[tag->getIndex()];

			SOCmnVariant writeValue;
			request->getWriteValue(writeValue);

			if (stInit.pFctSetPollingOpc != NULL)
			{
				USHORT usRetour;
				{
				OPCINFOVAR sInfoVarTmp = *psInfoVarTmp; // A faire avant le unlock

				OPCScopedUnlock unlock( sl );

				usRetour = stInit_pFctSetBoundOpc( &sInfoVarTmp, getPropertyId() == OPC_PROP_ALARM_LOWER_BOUND, writeValue.dblVal );
				if (usRetour == OPCDEVIO_QUALITY_LOCAL_OVERRIDE || usRetour == OPCDEVIO_QUALITY_GOOD)
				{
					if (getPropertyId() == OPC_PROP_ALARM_LOWER_BOUND)
					{
						tag->lowerBound(writeValue.dblVal);
						psInfoVarTmp->dAlarmLowerBound = writeValue.dblVal;
					}
					else
					{
						tag->upperBound(writeValue.dblVal);
						psInfoVarTmp->dAlarmUpperBound = writeValue.dblVal;
					}
				}

				// unlock disparait : on se relocke
				}
				// recalculer le pointeur qui a pu changer pendant le unlock
				psInfoVarTmp = &psInfoVar[tag->getIndex()];

				psInfoVarTmp->usEtat = usRetour;
				if (usRetour == OPCDEVIO_QUALITY_LOCAL_OVERRIDE || usRetour == OPCDEVIO_QUALITY_GOOD)
					cache->setValue(writeValue);
				cache->setQuality(DevIO2OpcQuality(usRetour));
			}
		}
	}
	request->complete();
}

//-----------------------------------------------------------------------------
// EventHandler                                                               |
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// onReleasedLastOPCObject
//
// - terminate the threads of the DLL
//
void EventHandler::onReleasedLastOPCObject(void)
{
	SOCmnPointer<SODaSEntry> entry = ::getSODaSEntry();
	entry->stop();		// stop the toolkit 
} // onReleasedLastOPCObject

//--<< SODaSTutorial


//-----------------------------------------------------------------------------
// DllGetClassObject
//
// - create class object for a COM class id
//
// returns:
//		S_OK                      - class factory created
//      CLASS_E_CLASSNOTAVAILABLE - class not supptored
//
STDAPI DllGetClassObject(
	IN REFCLSID rclsid,	// class id
	IN REFIID riid,		// interface id of the class factory interface
	OUT LPVOID *ppvObj)	// interface pointer of the class factory
{
	SOCmnPointer<SODaSEntry> entry = ::getSODaSEntry();
	HRESULT res = entry->getClassObject(rclsid, riid, ppvObj);

	if (SUCCEEDED(res))
	{
		entry->start();		// start the entry -> OPC objects can be 
							// created from the client
	}

	return res;
} // DllGetClassObject



//-----------------------------------------------------------------------------
// DllCanUnloadNow
//
// - check if DLL can be unloaded, no objects are currently created
//
// returns:
//		S_OK    - DLL can be unloaded
//      S_FALSE - DLL cannot be unloaded
//
STDAPI DllCanUnloadNow(void)
{
	SOCmnPointer<SODaSEntry> entry = ::getSODaSEntry();
	return entry->canUnloadNow();
} // DllCanUnloadNow


//-----------------------------------------------------------------------------
// DllRegisterServer
//
// - register InProc server in registry
//
// returns:
//		S_OK            - registered class 
//      SELFREG_E_CLASS - cannot register class
//

STDAPI DllRegisterServer(void)
{
HRESULT hResultat;
    	g_entry = ::getSODaSEntry(); 

		// enregistre le serveur OPC
		hResultat = g_entry->registerServer();
		if(hResultat == S_OK)
		{
			hResultat=g_entry->registerCategories();
			
		}
		return hResultat ;

}
//-----------------------------------------------------------------------------
// DllUnregisterServer
//
// - unregister InProc server in registry
//
// returns:
//		S_OK            - unregistered class 
//      SELFREG_E_CLASS - cannot unregister class
//
STDAPI DllUnregisterServer(void)
{
	SOCmnPointer<SODaSEntry> entry = ::getSODaSEntry();
	return entry->unregisterServer();
} // DllUnregisterServer


//-----------------------------------------------------------------------------
// DllMain
//
// - Main routine of the toolkit
//
BOOL APIENTRY DllMain( HANDLE hModule, 
                       DWORD  ul_reason_for_call, 
                       LPVOID lpReserved
					 )
{
    return TRUE;

}

