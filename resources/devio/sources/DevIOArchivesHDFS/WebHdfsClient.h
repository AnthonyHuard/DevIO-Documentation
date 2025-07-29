
#include <windows.h>
#include <fstream>
#include <iomanip>
#include <stdexcept>
#include <io.h>
#include <objbase.h>
#include <time.h>
#include <sys/timeb.h>
#include <string>
#include <stdio.h>
#include <cstdio>
#include <mutex>
#include <memory>
#include <sstream>
#include <iostream>
#include <map>
#include <vector>
#include <queue>
#include <set>
#include <list>

#include <boost/property_tree/xml_parser.hpp>
#include <boost/property_tree/ptree.hpp>
#include <boost/foreach.hpp>

#include <curl/curl.h>

#pragma warning( disable:4996 4244 4800 )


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

#endif

#define NAME_ARCHIVE "DevioArchivesHDFS"
#define NAME_SEP ":"
#define LEN_LOG_MSG 1023
CHAR achLogMsg[LEN_LOG_MSG + 1];
CHAR LogHeader[LEN_LOG_MSG + 1];


struct cfgDevio
{
	BOOL g_bclose = FALSE;
	int g_loglength;		//nb lignes max des fichiers log
	int g_nbloglines = 0;	//nb lignes écrites dans le log en cours
	std::fstream g_logFile;
	std::fstream g_XMLFile;
	std::string g_PathBin;
	std::string g_PathDbBin;
	std::string g_PathLogFile; 

	std::string g_PathXMLFile;
	std::string g_PathLogDirectory;
	int g_nbfiles = 0;
	int g_TimeInterval;
};
cfgDevio Cfg;

/** Client operations exceptions type */
class Exception : public std::runtime_error
{
public:
	Exception(const std::string &e);
};

/** defgroup Options Client operations options */

namespace details
{

class OptionsBase
{
public:
	std::string toQueryString() const;

protected:
    ~OptionsBase() = default;
	std::map<std::string, std::string> m_options;
};

};

class WriteOptions : public details::OptionsBase
{
public:
	WriteOptions &setOverwrite(bool overwrite);
    WriteOptions &setBlockSize(size_t blockSize);
    WriteOptions &setReplication(int replication);
    WriteOptions &setPermission(int permission);
    WriteOptions &setBufferSize(size_t bufferSize);
};
WriteOptions writeOptions;

class AppendOptions : public details::OptionsBase
{
public:
    AppendOptions &setBufferSize(size_t bufferSize);
};

class ClientOptions
{
public:

    ClientOptions();

    /** Set connection timeout (default timeout is 300 seconds) **/
    ClientOptions &setConnectTimeout(int seconds);

    /** Set data transfer timeout (default timeout is infinite) **/
    ClientOptions &setDataTransferTimeout(int seconds);

    /** Set user name for authentication **/
	ClientOptions &setUserName(const std::string &username);

	/** Set user name for authentication **/
	ClientOptions &setPassword(const std::string &password);

	/** Set Path to SSL certificat **/
	ClientOptions &setSSL_CERT_PATH(const std::string &pathToCert);

	/** Set path to SSH public key file **/
	ClientOptions &setSSH_PUB_KEY(const std::string &pathToPubK);

	/** Set path to SSH private key file **/
	ClientOptions &setSSH_PRV_KEY(const std::string &pathToPrvK);

	/** Set SSL on/off **/
	ClientOptions &setSSLsecu(const int &status);

	/** Set SSH on/off **/
	ClientOptions &setSSHsecu(const int &status);

	/** Set Keyrberos Auth ON / OFF  **/
	ClientOptions &setKeyberos(const int &status);

	/** Set hadoop host_name  **/
	ClientOptions &setHostName(const std::string &HostName);

	/** Set Port http Number**/
	ClientOptions &setHttpPortNum(const int &PortNumber);

	/** Set Port https Number**/
	ClientOptions &setHttpsPortNum(const int &PortNumber);

	/** Set Port Number**/
	ClientOptions &setPortNum(const int &PortNumber);
	
	/** Set default Http prefix**/
	ClientOptions &setHttpPref(const std::string &HttpPrefix);

	/** Set culster hdfs root dir for files**/
	ClientOptions &setHdfsroot(const std::string &Hdfsrootdir);
	
	/** Set hdfs files directory 'nodename'**/
	ClientOptions &setNodeName(const std::string &NodeName);


	std::string m_sHostname = ""; std::string m_sNodename = "";
	std::string m_capath = "";//chemin certificat SSL
	std::string m_PubKpath;
	std::string m_PrvKpath;
	int m_nPort = 0;
	int m_nSPort = 0;
	int m_SSlStatus;
	int m_SSHStatus;
	std::string m_sHttpPrefix = "";
private:	
	std::string m_userName;
	std::string m_kpassword;
	int m_sPort ;	
	std::string m_sHdfsRootDir = "";
	int m_KeyrberosStatus;
	int m_connectionTimeout;
    int m_dataTransferTimeout;

    friend class Client;

};
ClientOptions clientOptions;


class Client
{
public:
	
	Client(const std::string &host, int port, const ClientOptions &opts = ClientOptions());
	~Client();
	explicit Client(const std::string &host, const ClientOptions &opts = ClientOptions());
	void writeFile(std::istream &dataSource, const std::string &remoteFilePath, const WriteOptions &opts = WriteOptions());
	
	
private:
    class UrlBuilder;
	std::unique_ptr<UrlBuilder> m_urlBuilder;
    class HttpClient;
	std::unique_ptr<HttpClient> m_httpClient;
};

int SendToHdfsSY(const std::string& fileName, const std::string& fullname);
bool AddLineToLogFile(char* cat, int len);
static int curlDebug_cb(CURL *ceh, curl_infotype itype, char *msg, size_t len, void *ptr);
static int curlDebugCallback(CURL *ceh, curl_infotype itype, char *msg, size_t len);

struct data {
	char trace_ascii;
};
data debugdata;

class HdfsMutex
{
public:
	HdfsMutex() {
		InitializeCriticalSection(&m_criticalSection);
	}

	~HdfsMutex() {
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

	friend class HdfsScopedLock;
	friend class HdfsScopedUnlock;
};

class HdfsScopedLock {
public:
	HdfsScopedLock(volatile HdfsMutex & mutex)
		: m_mutex(mutex) {
		m_mutex.acquire();
	}

	~HdfsScopedLock() {
		m_mutex.release();
	}

private:
	volatile HdfsMutex & m_mutex;

	friend class HdfsScopedUnlock;
};

class HdfsScopedUnlock {
public:
	HdfsScopedUnlock(volatile HdfsScopedLock & sl)
		: m_sl(sl) {
		m_sl.m_mutex.release();
	}

	~HdfsScopedUnlock() {
		m_sl.m_mutex.acquire();
	}

private:
	volatile HdfsScopedLock & m_sl;
};


class HdfsManager
{
public:
	typedef std::pair<std::string, std::string> EventType;
	struct OpenFileDesc {
		size_t nbLines = 0;
		std::ofstream file;
		std::string fileName;
		FILETIME lastAccess;
	};
	typedef boost::shared_ptr<OpenFileDesc> OpenFileDescPtr;

	HdfsManager() : m_running(false), m_stopping(false), m_threadHnd(0) { m_eventSemaphore = CreateSemaphore(0, 0, std::numeric_limits<LONG>::max(), 0); }
	~HdfsManager() { CloseHandle(m_eventSemaphore); }

	USHORT startExecutionThread();
	void stopExecutionThread();
	static DWORD executionThread(PVOID p);
	DWORD executionThread();
	void sendEvent(const EventType& e);

	OpenFileDescPtr getBuffer(const std::string& fileName);
	OpenFileDescPtr getRealFileBuffer(const std::string& fileName);
	void clean(const std::string& fileName);
	void flushFiles() { m_fileMap.clear(); }
	void setRealFileName(const std::string& fileName, const std::string& realFileName);
	size_t eventQueueSize() const { return m_eventQueue.size(); }

private:
	bool m_running;
	bool m_stopping;
	HANDLE m_threadHnd;
	DWORD m_threadId;

	typedef std::queue<EventType> EventQueue;

	EventQueue m_eventQueue;
	HdfsMutex m_eventMutex;
	HANDLE m_eventSemaphore;

	typedef std::map<std::string, OpenFileDescPtr> FileMap;
	FileMap m_fileMap;
	typedef std::map<std::string, std::string> RealFileMap;
	RealFileMap m_realFileMap;
};
HdfsManager g_HdfsManager;

struct HDFS_ARCHIVE_RECORD;
class PrmOutputFile
{
public:
	enum Field {
		TableName = 1 << (1 - 1),
		FormattedDate = 1 << (2 - 1),
		Type = 1 << (3 - 1),
		EquipmentName = 1 << (4 - 1),
		NameSeparator = 1 << (5 - 1),
		VariableName = 1 << (6 - 1),
		Handle = 1 << (7 - 1),
		StatusText = 1 << (8 - 1),
		StatusNumber = 1 << (9 - 1),
		Value = 1 << (10 - 1),
		RecordType = 1 << (11 - 1),
		Year = 1 << (12 - 1),
		Month = 1 << (13 - 1),
		Day = 1 << (14 - 1),
		Hours = 1 << (15 - 1),
		Minutes = 1 << (16 - 1),
		Seconds = 1 << (17 - 1),
		Millisecs = 1 << (18 - 1),
		Argument = 1 << (19 - 1),
		ServerName = 1 << (20 - 1),
		ComputerName = 1 << (21 - 1),
		OriginalTypeName = 1 << (22 - 1),
		FinalTypeName = 1 << (23 - 1),
		RecordTypeName = 1 << (24 - 1),
		RecordFamilyName = 1 << (25 - 1),
		Timestamp = 1 << (26 - 1),
	};
	typedef std::set<std::string> EquipmentList;
	int appendToDataBuff(std::string pLineData, const std::string& fileName, HdfsManager::OpenFileDescPtr buffer);
	int flush(HdfsManager::OpenFileDescPtr buffer);
	void procDevioLine(const std::string& rawLineData, const std::string& fileName);
	bool prepareDateFormat();
	bool prepareDataFormat();
	bool prepareNameFormat();
	bool equipmentList(std::string values, bool allowed);
	bool allowed(const std::string& eqName) const;
	std::string FormatName(HDFS_ARCHIVE_RECORD* psRecord, struct tm* psTime, time_t timestamp, const char * pszTable);
	std::string FormatData(HDFS_ARCHIVE_RECORD* psRecord, struct tm* psTime, time_t timestamp, const char * pszTable);

	int m_nCSVnbLines;
	bool m_blnAsyncTransMode;
	bool m_blnkeepSentFiles;
	int m_nFtimeOut;
	int m_nFlush = 0;
	bool m_blnDoLog;
	std::string m_sNewSep;
	std::string m_sMilliSecSep;
	std::string m_sFolderSep;
	std::string m_sFormatTimeStamp;
	std::string m_sDevioHeader;
	std::string m_sDevioData;
	std::string m_sFileSpoolDirectory;
	std::string m_sFileOutputFormat;
	std::string m_sFileSentDirectory;
	std::string m_sCsvBaseFileName;
	std::stringstream datasrc;
	std::string m_sCSVFullName;
	std::string m_argument;
	std::string m_serverName;
	std::string m_computerName;

	std::string m_dateFormat;
	std::string m_dataFormat;
	std::string m_nameFormat;
	unsigned long m_dataFieldUsage;
	unsigned long m_nameFieldUsage;
	unsigned long m_dateFieldUsage;
	std::list<std::pair<Field, std::string>> m_dataElements;
	std::list<Field> m_nameElements;
	EquipmentList m_equipmentsAllowed;
	bool m_allowedSet;
	EquipmentList m_equipmentsDenied;
};
PrmOutputFile prmOutputFile;


WriteOptions &WriteOptions::setOverwrite(bool overwrite)
{
	m_options["&overwrite="] = (overwrite ? "true" : "false");
	return *this;
}

WriteOptions &WriteOptions::setBlockSize(size_t blockSize)
{
	m_options["&blocksize="] = std::to_string(blockSize);
	return *this;
}

WriteOptions &WriteOptions::setReplication(int replication)
{
	m_options["&replication="] = std::to_string(replication);
	return *this;
}

WriteOptions &WriteOptions::setPermission(int permission)
{
	m_options["&permission="] = std::to_string(permission);
	return *this;
}

WriteOptions &WriteOptions::setBufferSize(size_t bufferSize)
{
	m_options["&buffersize="] = std::to_string(bufferSize);
	return *this;
}

AppendOptions &AppendOptions::setBufferSize(size_t bufferSize)
{
	m_options["&buffersize="] = std::to_string(bufferSize);
	return *this;
}

ClientOptions::ClientOptions()
: m_connectionTimeout(0)
, m_dataTransferTimeout(0)
{
}

ClientOptions &ClientOptions::setConnectTimeout(int seconds)
{
	m_connectionTimeout = seconds;
	return *this;
}

ClientOptions &ClientOptions::setDataTransferTimeout(int seconds)
{
	m_dataTransferTimeout = seconds;
	return *this;
}

ClientOptions &ClientOptions::setUserName(const std::string &username)
{
	m_userName = username;
	return *this;
}

ClientOptions &ClientOptions::setPassword(const std::string &password)
{
	m_kpassword = password;
	return *this;
}

ClientOptions &ClientOptions::setSSH_PUB_KEY(const std::string &pathToPubK)
{
	m_PubKpath = pathToPubK;
	return *this;

}

ClientOptions &ClientOptions::setSSH_PRV_KEY(const std::string &pathToPrvK)
{
	m_PrvKpath = pathToPrvK;
	return *this;

}

ClientOptions &ClientOptions::setSSL_CERT_PATH(const std::string &pathToCert)
{
	m_capath = pathToCert;
	return *this;

}

ClientOptions &ClientOptions::setSSLsecu(const int &status)
{
	m_SSlStatus = status;
	return *this;
}

ClientOptions &ClientOptions::setSSHsecu(const int &status)
{
	m_SSHStatus = status;
	return *this;
}

ClientOptions &ClientOptions::setKeyberos(const int &status)
{
	m_KeyrberosStatus = status;
	return *this;
}

ClientOptions  &ClientOptions::setHostName(const std::string &HostName)//   string g_sHostname = "";
{
	m_sHostname = HostName;
	return *this;
}

ClientOptions  &ClientOptions::setPortNum(const int &PortNumber)//	string g_sPort = "";
{
	m_sPort = PortNumber;
	return *this;
}

ClientOptions  &ClientOptions::setHttpPortNum(const int &PortNumber)//	string g_sPort = "";
{
	m_nPort = PortNumber;
	return *this;
}

ClientOptions  &ClientOptions::setHttpsPortNum(const int &PortNumber)//	string g_sPort = "";
{
	m_nSPort = PortNumber;
	return *this;
}

ClientOptions &ClientOptions::setHttpPref(const std::string &HttpPrefix)//string g_sHttpPrefix = "http://";
{
	m_sHttpPrefix = HttpPrefix;
	return *this;
}

ClientOptions &ClientOptions::setHdfsroot(const std::string &Hdfsrootdir)//string g_sHdfsRootDir = "/webhdfs/v1";
{
	m_sHdfsRootDir = Hdfsrootdir;
	return *this;
}

ClientOptions &ClientOptions::setNodeName(const std::string &NodeName)//string g_sNodename = "";
{
	m_sNodename = NodeName;
	return *this;
}


