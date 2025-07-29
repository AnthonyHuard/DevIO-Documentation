
#ifndef _APIARCH_DLL
#define _APIARCH_DLL

#if !defined(_APIARCH_)
#ifdef APIARCH_DLL
#define APIARCH
#else
#define APIARCH __declspec(dllimport) // Fonctions importées
#endif
#else
#define APIARCH __declspec(dllexport) // Fonctions exportées
#endif

#include <boost/shared_ptr.hpp>

#define NAME_ARCHIVE "DevioArchivesIoTHub"

#define TAG_HOSTNAME "HOSTNAME:"
#define TAG_DEVICEID "DEVICEID:"
#define TAG_ACCESSKEY "ACCESSKEY:"
#define TAG_TRANSPORTTYPE "TRANSPORTTYPE:"

#define NAME_SEP	":"



class IoTHubMutex
{
public:
	IoTHubMutex() {
		InitializeCriticalSection(&m_criticalSection);
	}

	~IoTHubMutex() {
		DeleteCriticalSection(&m_criticalSection);
	}

private:
	void acquire() volatile {
		EnterCriticalSection(const_cast<CRITICAL_SECTION *>(&m_criticalSection));
	}

	void release() volatile {
		LeaveCriticalSection(const_cast<CRITICAL_SECTION *>(&m_criticalSection));
	}

	CRITICAL_SECTION m_criticalSection;

	friend class IoTHubScopedLock;
	friend class IoTHubScopedUnlock;
};

class IoTHubScopedLock {
public:
	IoTHubScopedLock(volatile IoTHubMutex & mutex)
		: m_mutex(mutex) {
		m_mutex.acquire();
	}

	~IoTHubScopedLock() {
		m_mutex.release();
	}

private:
	volatile IoTHubMutex & m_mutex;

	friend class IoTHubScopedUnlock;
};

class IoTHubScopedUnlock {
public:
	IoTHubScopedUnlock(volatile IoTHubScopedLock & sl)
		: m_sl(sl) {
		m_sl.m_mutex.release();
	}

	~IoTHubScopedUnlock() {
		m_sl.m_mutex.acquire();
	}

private:
	volatile IoTHubScopedLock & m_sl;
};

bool AddLineToLogFile(char* cat, int len);

class Machine;
class IoTHubManager;
class MachineGroup {
public:
	typedef std::map<std::string, int> Mappings;
	boost::shared_ptr<avro::OutputStream> encode(Machine& m);
	void send(IoTHubManager& im, const std::string& n, boost::shared_ptr<avro::OutputStream>& os);

	std::string name() const { return m_name; }
	void name(const std::string &n) { m_name = n; }

	avro::ValidSchema getSchema() { return m_schema; }

	void mappingHasTimestamp(bool t) { m_mappingHasTimestamp = t; }
	void mappingHasPartitionKey(bool t) { m_mappingHasPartitionKey = t; }
	void mappingHasRowKey(bool t) { m_mappingHasRowKey = t; }
	void mappingHasEquipmentName(bool t) { m_mappingHasEquipmentName = t; }
	void mappingHasSourceName(bool t) { m_mappingHasSourceName = t; }

	std::string avroFormat() const { return m_avroFormat; }
	void avroFormat(const std::string &f) { m_avroFormat = f; }

	std::string avroSchemaText() const { return m_avroSchemaText; }
	void avroSchemaText(const std::string &n) {
		m_avroSchemaText = n;
		std::istringstream iss(m_avroSchemaText);
		avro::compileJsonSchema(iss, m_schema);
	}

	Mappings::iterator findMapping(const std::string& d) { return m_mappings.find(d); }
	Mappings::iterator mappingEnd() { return m_mappings.end(); }


	void lastParameter(const std::string d) { m_lastParameter = d; }
	std::string lastParameter() { return m_lastParameter; }


	bool addMachine(const std::string &m) { return m_machines.insert(m).second; }
	bool addMapping(const std::string &d, int a) { lastParameter(d) ; return m_mappings.insert(std::make_pair(d, a)).second; }
	bool emptyMapping() { return ( m_mappings.empty() ? true : false); }

	Mappings::size_type mappingCount() { return m_mappings.size()
												- (m_mappingHasTimestamp ? 1 : 0)
												- (m_mappingHasPartitionKey ? 1 : 0)
												- (m_mappingHasRowKey ? 1 : 0)
												- (m_mappingHasEquipmentName ? 1 : 0)
												- (m_mappingHasSourceName ? 1 : 0); }

	std::list<std::string> parameters()
	{ 
		std::list<std::string> parameters;
		BOOST_FOREACH(auto e, m_mappings)
		{
			if (e.first != "timestamp" && e.first != "RowKey" && e.first != "PartitionKey" && e.first != "Equipment" && e.first != "Source")
				parameters.push_back(e.first.c_str());
		} 
		return parameters;
	}


private:
	std::string m_name;
	std::string m_lastParameter;
	std::string m_avroFormat;
	std::string m_avroSchemaText;
	std::set<std::string> m_machines;
	avro::ValidSchema m_schema;
	Mappings m_mappings;
	bool m_useKey;
	bool m_mappingHasTimestamp;
	bool m_mappingHasPartitionKey;
	bool m_mappingHasRowKey;
	bool m_mappingHasEquipmentName;
	bool m_mappingHasSourceName;
};

class IoTHubManager {
public:	
	

	USHORT startPollThread();
	void stopPollThread();
	static DWORD pollThread(PVOID p); //DWORD = unsigned long
	DWORD pollThread();

	IoTHubManager() : m_running(false), m_stopping(false), m_threadHnd(0), m_doLog(false){ m_eventSemaphore = CreateSemaphore(0, 0, LONG_MAX, 0); }
	~IoTHubManager() { CloseHandle(m_eventSemaphore); }

	typedef std::pair<std::string, boost::shared_ptr<avro::OutputStream>> EventType;
	typedef std::map<std::string, MachineGroup> MachineGroups;

	MachineGroups& machineGroups() { return m_machineGroups; }

	bool doLog() const { return m_doLog; }
	void doLog(bool l) { m_doLog = l; }

	void sendEvent(const EventType& ev);

private:
	MachineGroups m_machineGroups;
	USHORT m_initCode;
	HANDLE m_eventInit;
	bool m_stopping;
	bool m_doLog;
	typedef std::queue<EventType> EventQueue;
	EventQueue m_eventQueue;
	IoTHubMutex m_eventMutex;
	HANDLE m_eventSemaphore;
	bool m_running;
	HANDLE m_threadHnd;
	DWORD m_threadId;
};


struct Value {
	Value() : devioType(DEVIO_MAX_OBJECTS) {}
	Value(const Value &r);
	Value(USHORT usType, const _DEVIO_VALUE& v, const _DEVIO_TIME& t);

	_DEVIO_TIME devioTime;
	USHORT devioType;
	_DEVIO_VALUE devioValue;
	boost::shared_array<BYTE> arrayMemory;
};

class Machine {
public:
	typedef std::map<std::string, Value> ValueMap;

	explicit Machine(const std::string& m, const std::string& g) : m_name(m), m_group(g), m_sendEnabled(true), m_oneToSend(false) {}

	std::string name() const { return m_name; }
	void name(const std::string &n) { m_name = n; }

	std::string group() const { return m_group; }
	void group(const std::string &n) { m_group = n; }

	Value& getValue(const std::string& n) { return m_values[n]; }
	void setValue(const std::string& n, const Value& v);
	void setValue(std::pair<ULONG,std::map<std::string,Value>> );

private:
	ValueMap m_values;
	std::set<std::string> m_newValues;
	std::string m_name;
	std::string m_group;
	bool m_sendEnabled;
	bool m_oneToSend;
};

typedef std::map<std::string, Machine> Machines;
Machines g_Machines;


IoTHubManager g_IoTHubManager;


#endif