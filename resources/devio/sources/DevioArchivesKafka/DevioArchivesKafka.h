/***E0***********************************************************************
*																			*
*	TECHNILOG																*
*																			*
****E1***********************************************************************
*																			*
*	Nom du Module					: XXXX									*
*	Nom du fichier					: X.c									*
*	Numero de version				: 0.00									*
*	Date de derniere modification	: XX/XX/20XX							*
*																			*
****E2***********************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*																			*
*																			*
****E3***********************************************************************
* | Date         | Ver.Rev | Auteur | Origine                             |	*
* |--------------|---------|--------|-------------------------------------|	*
* | XX/XX/20XX   |   0.00  |  CT    | Creation                            |	*
* |              |         |        |                                     |	*
****E4***********************************************************************
*																			*
*	Liste des fonctions du fichier :										*
*																			*
*																			*
*																			*
*																			*
*****E5*********************************************************************/


#ifndef _APIARCH_DLL
#define _APIARCH_DLL

#if !defined(_APIARCH_)
#ifdef APIARCH_DLL
#define APIARCH
#else
#define APIARCH __declspec(dllimport) // Fonctions importées
#endif
#else
#define 	APIARCH __declspec(dllexport) // Fonctions exportées
#endif

#define NAME_ARCHIVE					"DevioArchivesKafka"

#define NAME_SEP						":"
#define CSV_SEP							";"

#define DELTA							15*60
#define DEVIO_LEN_ARCHIVE_VALUE_ASCII	512


BOOL g_bclose = FALSE;
CRITICAL_SECTION g_criticalSection;

std::fstream g_logFile;
std::fstream g_XMLFile;

std::string g_PathBin;
std::string g_PathDbBin;
std::string g_PathLogFile;
std::string g_PathXMLFile;
std::string g_PathLogDirectory;
std::string g_PathAvro;

#define LEN_LOG_MSG 1023
CHAR achLogMsg[LEN_LOG_MSG + 1];

class KafkaMutex
{
public:
	KafkaMutex() {
		InitializeCriticalSection(&m_criticalSection);
	}

	~KafkaMutex() {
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

	friend class KafkaScopedLock;
	friend class KafkaScopedUnlock;
};

class KafkaScopedLock {
public:
	KafkaScopedLock(volatile KafkaMutex & mutex)
		: m_mutex(mutex) {
		m_mutex.acquire();
	}

	~KafkaScopedLock() {
		m_mutex.release();
	}

private:
	volatile KafkaMutex & m_mutex;

	friend class KafkaScopedUnlock;
};

class KafkaScopedUnlock {
public:
	KafkaScopedUnlock(volatile KafkaScopedLock & sl)
		: m_sl(sl) {
		m_sl.m_mutex.release();
	}

	~KafkaScopedUnlock() {
		m_sl.m_mutex.acquire();
	}

private:
	volatile KafkaScopedLock & m_sl;
};

template<class T> struct ExtractBaseType{};
template<class T> struct ExtractBaseType<T*>
{
public:
	typedef T BaseType;
};

class DeleteLocalRef {
public:
	DeleteLocalRef(JNIEnv* e, int c) : env(e), cnt(c) {}
	void operator()(jobject o) {
		// std::cout << "DeleteLocalRef #" << cnt << std::endl;
		env->DeleteLocalRef(o);
	}
private:
	JNIEnv* env;
	int cnt;
};

template< class T >
class JavaPtr : public boost::shared_ptr<typename ExtractBaseType<T>::BaseType>
{
public:
	explicit JavaPtr() : boost::shared_ptr<ExtractBaseType<T>::BaseType>() {}
	explicit JavaPtr(T o, JNIEnv* e, int c) : boost::shared_ptr<ExtractBaseType<T>::BaseType>(o, DeleteLocalRef(e, c)) {}
};

class JVMInitializer
{
public:
	JVMInitializer(std::list<std::string> &o);
	~JVMInitializer();

	template< class T>
	JavaPtr<T> makePtr(T o);

	JavaVM* jvm;
	JNIEnv* env;
	jint m_rc;
	int cnt;
};

struct Property {
	Property(const std::string& n, const std::string& v) : name(n), value(v) {}
	std::string name;
	std::string value;
};
typedef std::list<Property> PropertyList;

class Machine;
class KafkaManager;

class MachineGroup {
public:
	typedef std::map<std::string, int> Mappings;

	MachineGroup() : m_mappingHasTimestamp(false), m_useKey(true), m_gatePolarity(true) {}

	std::string name() const { return m_name; }
	void name(const std::string &n) { m_name = n; }

	std::string topicName() const { return m_topicName; }
	void topicName(const std::string &n) { m_topicName = n; }

	std::string avroFormat() const { return m_avroFormat; }
	void avroFormat(const std::string &f) { m_avroFormat = f; }

	bool mappingHasTimestamp() const { return m_mappingHasTimestamp; }
	void mappingHasTimestamp(bool t) { m_mappingHasTimestamp = t; }

	bool useKey() const { return m_useKey; }
	void useKey(bool t) { m_useKey = t; }

	std::string gateName() const { return m_gateName; }
	void gateName(std::string n) { m_gateName = n; }

	bool gatePolarity() const { return m_gatePolarity; }
	void gatePolarity(bool p) { m_gatePolarity = p; }

	std::string avroSchemaText() const { return m_avroSchemaText; }
	void avroSchemaText(const std::string &n) {
		m_avroSchemaText = n;
		std::istringstream iss(m_avroSchemaText);
		avro::compileJsonSchema(iss, m_schema);
	}

	avro::ValidSchema getSchema() { return m_schema; }

	PropertyList& topicProperties() { return m_topicProps; }

	bool addMachine(const std::string &m) { return m_machines.insert(m).second; }
	bool addMapping(const std::string &d, int a) { return m_mappings.insert(std::make_pair(d, a)).second; }

	Mappings::iterator findMapping(const std::string& d) { return m_mappings.find(d); }
	Mappings::size_type mappingCount() { return m_mappings.size() - (m_mappingHasTimestamp ? 1 : 0); }
	Mappings::iterator mappingEnd() { return m_mappings.end(); }

//	bool init(KafkaManager& km, JVMInitializer& jvm, jclass kafkaClass);
//	bool close(KafkaManager& km, JVMInitializer& jvm, jclass kafkaClass);
	boost::shared_ptr<avro::OutputStream> encode(Machine& m);

//	int poll(int d) { if (!m_producer) return -1; return m_producer->poll(d); }
	void send(KafkaManager& km, JVMInitializer& jvm, const std::string& n, boost::shared_ptr<avro::OutputStream>& os);

private:
	std::string m_name;
	std::string m_topicName;
	std::string m_avroSchemaText;
	std::string m_avroFormat;
	std::set<std::string> m_machines;
	Mappings m_mappings;
	avro::ValidSchema m_schema;
	PropertyList m_topicProps;
	bool m_mappingHasTimestamp;
	bool m_useKey;
	std::string m_gateName;
	bool m_gatePolarity;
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

class KafkaManager {
public:
	typedef std::list<std::string> OptionList;
	typedef std::set<std::string> BrokerList;
	typedef std::map<std::string, MachineGroup> MachineGroups;
	typedef std::pair<std::string, boost::shared_ptr<avro::OutputStream>> EventType;

	KafkaManager() : m_running(false), m_stopping(false), m_threadHnd(0), m_doLog(false), m_kafkaClass(0) { m_eventSemaphore = CreateSemaphore(0, 0, std::numeric_limits<LONG>::max(), 0); }
	~KafkaManager() { CloseHandle(m_eventSemaphore); }

	bool init(JVMInitializer& jvm);
	bool init(JVMInitializer& jvm, JavaPtr<jobject> &producer, const std::string& mName);
	void send(JVMInitializer& jvm, const std::string& mName, const std::string& topic, const std::vector<uint8_t> &bytes);
	void send(JVMInitializer& jvm, const std::string& mName, const std::string& topic, const std::string& key, const std::vector<uint8_t> &bytes);
	bool close(JVMInitializer& jvm);
	bool close(JVMInitializer& jvm, JavaPtr<jobject> &producer);


	bool addBroker(const std::string& b) { return m_brokerList.insert(b).second; }
	bool addJavaOption(const std::string& b) { return m_javaOptions.push_back(b), true; }

	MachineGroups& machineGroups() { return m_machineGroups; }
	PropertyList& globalProperties() { return m_globalProps; }

	bool doLog() const { return m_doLog; }
	void doLog(bool l) { m_doLog = l; }

	std::string kafkaLog() const { return m_kafkaLog; }
	void kafkaLog(const std::string& l) { m_kafkaLog = l; }

	USHORT startPollThread();
	void stopPollThread();
	static DWORD WINAPI pollThread(PVOID p);
	DWORD pollThread();

	void sendEvent(const EventType& ev);

private:
	MachineGroups m_machineGroups;
	void* m_globalConf;
	PropertyList m_globalProps;
	BrokerList m_brokerList;
	OptionList m_javaOptions;
	bool m_running;
	bool m_stopping;
	bool m_doLog;
	HANDLE m_threadHnd;
	DWORD m_threadId;
	jclass m_kafkaClass;
	JavaPtr<jobject> m_producer;

	typedef std::queue<EventType> EventQueue;

	EventQueue m_eventQueue;
	KafkaMutex m_eventMutex;
	HANDLE m_eventSemaphore;
	HANDLE m_eventInit;
	USHORT m_initCode;
	std::string m_kafkaLog;
};

KafkaManager g_KafkaManager;

#endif
