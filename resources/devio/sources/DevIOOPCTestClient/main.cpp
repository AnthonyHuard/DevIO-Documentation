#define _WIN32_WINNT 0x0400

#include <windows.h>
#include <SODaC.h>
#include <DevIo.h>
#include <DevIoKitThreads.h>
#include <iostream>
#include <iomanip>
#include <string>
#include <map>

class Creator : public SODaCCreator
{
// The creator class is responsible for creating application specific objects
// derived from SODaC classes
public:
	virtual SODaCServer* createServer(IN SODaCEntry *parent);
	virtual SODaCGroup* createGroup(IN SODaCServer *parent);
	virtual SODaCItem* createItem(IN SODaCGroup *parent);
};

class Server : public SODaCServer
{
protected:
	virtual void onSetObjectState(void);
	virtual void onError(IN HRESULT res, IN DWORD errorcode);
}; 

class Group : public SODaCGroup
{
protected:
	virtual void onError(IN HRESULT res, IN DWORD errorcode);
}; 

class Item : public SODaCItemDefault
{
public:
	Item();
	int m_Index;
protected:
	virtual void onSetReadValue(void);
	virtual void onError(IN HRESULT res, IN DWORD errorcode);
};

SOCmnString g_szServerState, g_szMessage;
bool g_tabulate = false;
bool g_one = false;
int g_maxData = 0;

class OPCTraceHandler : public SOCmnTraceHandler {
public:
	virtual void onTrace(IN LPCTSTR traceString, IN USHORT level, IN DWORD mask, IN LPCTSTR objId, IN LPCTSTR text);
};

void OPCTraceHandler::onTrace(IN LPCTSTR traceString, IN USHORT level, IN DWORD mask, IN LPCTSTR objId, IN LPCTSTR text) {
	std::cout << (const char *)traceString << std::flush;
}

bool findOPCServer(CLSID &clsid, bool clsidParam, const std::string &host, std::string& m_progID)
{
	std::string acAdrServer;
	USHORT i = 0, usTestComp = 0;
	SOCmnList<CLSID> clsidList;
	SOCmnListPosition pos;
	SOCmnString descr;
	SOCmnString progID;
	SOCmnPointer<SOCltServerBrowser> psvrbrw = new SOCltServerBrowser();

	psvrbrw.addRef();
	psvrbrw->setNodeName(_T(host.c_str()));
	psvrbrw->browseServer( SOCLT_BROWSE_SERVER_DA20 | SOCLT_BROWSE_SERVER_DA10A, clsidList);
	pos = clsidList.getStartPosition();

	while(pos)
	{	
		CLSID Clsid = *(clsidList.getNext(pos));

		if( clsidParam)
		{
			if(Clsid.Data1 == clsid.Data1 && Clsid.Data2 == clsid.Data2 && Clsid.Data2 == clsid.Data2 )
			{
				if(	psvrbrw->getServerProgId(clsid, progID))
				{
					m_progID = progID;
					return true;
				}
			}
		}
		else
		{
			clsid = Clsid;

			if ( psvrbrw->getServerDescription(clsid, descr) && psvrbrw->getServerProgId(clsid, progID) )
			{
				if( (usTestComp = strcmp(m_progID.c_str(), (LPCTSTR)progID) == 0) || (usTestComp = strcmp(m_progID.c_str(), (LPCTSTR)descr) == 0) )
				{
				  return true;
				}
			}
		}
	}
	return false;
}

bool checkCLSID(const std::string& m_clsid, CLSID &CLSID_OPCServer)
{
	size_t p1, p2;
	p1 = m_clsid.find("{");
	p2 = m_clsid.find("}");

	if( p1 != std::string::npos && p2 != std::string::npos )
	{
		unsigned short len;
		unsigned short slength = m_clsid.length() + 1;
		len = MultiByteToWideChar(CP_ACP, 0, m_clsid.c_str(), slength, 0, 0); 
		wchar_t* buf = new wchar_t[len];
		MultiByteToWideChar(CP_ACP, 0, m_clsid.c_str(), slength, buf, len);

		if(FAILED(CLSIDFromString(buf, &CLSID_OPCServer)) ) // get CLSID from wide string
		{
				delete[] buf;
				return false;
		}
		
		delete[] buf;
		return true;
	}

	return false;
}

BOOL WINAPI interruptHandler( DWORD dwCtrlType );
bool g_running = true;

void 
main(int argc, char *argv[])
{
	bool trace = false;
	std::string host, clsid, progid;
	unsigned long updateRate = 200;
	int i;
	for (i = 1; i < argc; ++i ) {
		std::string arg( argv[i] );
		if ( arg == "-trace" ) {
			SOCmnTrace *g_traces = 0;
			g_traces = ::getOPCTrace();
			g_traces->setTraceHandler( new OPCTraceHandler() );
			g_traces->setLevels( SOCMNTRACE_G_ALL,
								SOCMNTRACE_G_ALL,
								SOCMNTRACE_G_ALL,
								SOCMNTRACE_G_ALL & (~SOCMNTRACE_G_OBJ_REF) );
		} else if ( arg == "-host" && argc - i >= 2 ) {
			host = argv[++i];
		} else if ( arg == "-clsid" && argc - i >= 2 ) {
			clsid = argv[++i]; // {89E02A72-282A-11D9-9B7A-0080C8C1A46C} par defaut
		} else if ( arg == "-progid" && argc - i >= 2 ) {
			progid = argv[++i];
		} else if ( arg == "-tab" ) {
			g_tabulate = true;
		} else if ( arg == "-one" ) {
			g_one = true;
		} else if ( arg == "-ur" && argc - i >= 2 ) {
			char *pt;
			updateRate = strtoul(argv[++i], &pt, 0);
		} else {
			break;
		}
	}

	if (clsid.empty() && progid.empty())
		clsid = "{89E02A72-282A-11D9-9B7A-0080C8C1A46C}";

	SOCmnPointer<SODaCEntry> entry = ::getSODaCEntry();
	{
	SOCmnPointer<Creator> creator = new Creator;
	CLSID CLSID_OPCServer;

	SOCmnPointer<SODaCServer> server;
	SOCmnPointer<SODaCGroup> group;
	SOCmnPointer<Item> item;

	CoInitializeEx(NULL, COINIT_MULTITHREADED);
	CoInitializeSecurity(NULL, -1, NULL, NULL, RPC_C_AUTHN_LEVEL_NONE, RPC_C_IMP_LEVEL_IMPERSONATE, NULL, EOAC_NONE, NULL);

	// Intialize SODAC library
	entry->initialize(COINIT_MULTITHREADED);

	// Set the customized creator object
	entry->setCreator(creator);

	// Add OPC Server 
	if (clsid.length() == 38 && checkCLSID(clsid, CLSID_OPCServer) && findOPCServer(CLSID_OPCServer, true, host, progid)) {
		;
	} else if (clsid.empty() && findOPCServer(CLSID_OPCServer, false, host, progid) ) {
		;
	} else {
		return;
	}

	server = entry->addServer(_T(progid.c_str()), _T(host.c_str()), CLSID_OPCServer);

	// Add group with one second update rate to the server object
	group = server->addGroup(_T("Simple"), updateRate);

	// Add items to the group
	for (int j = i; j < argc; ++j)
	{
		SOCmnPointer<Item> item = (Item *)group->addItem(_T(argv[j]));
		item->m_Index = j - i;
		g_maxData += 1;
	}
	}

	SetConsoleCtrlHandler(&interruptHandler, TRUE);

	// Start the communication
	entry->start();

	while (g_running)
		Sleep(1000);
}

SODaCServer* Creator::createServer(IN SODaCEntry *parent)
{ return new Server(); }

SODaCGroup* Creator::createGroup(IN SODaCServer *parent)
{ return new Group(); }

SODaCItem* Creator::createItem(IN SODaCGroup *parent)
{ return new Item(); }

void Server::onError(IN HRESULT res, IN DWORD errorcode)
{
	SOCmnString et;
	getErrorDescription(errorcode, et, 0x0800);
	g_szMessage.format(_T("ERROR Server: [0x%8.8X , 0x%8.8X]\n %s"), res, errorcode, et);	
	std::cout << (const char *)g_szMessage << std::endl;
}

void Server::onSetObjectState(void)
{
	BYTE state = getObjectState();
	switch (state)
	{
		case SOCltElement::disconnected:
			g_szServerState = _T("disconnected");	
		break;
		case SOCltElement::connected:
			g_szServerState = _T("connected");	
		break;
		case SOCltElement::started:
			g_szServerState = _T("active");	
		break;
	}
	std::cout << (const char *)g_szServerState << std::endl;
}

void Group::onError(IN HRESULT res, IN DWORD errorcode)
{
	SOCmnString et;
	getErrorDescription(errorcode, et, 0x0800);
	g_szMessage.format(_T("ERROR Group: [0x%8.8X , 0x%8.8X]\n %s"), res, errorcode, et);	
	std::cout << (const char *)g_szMessage << std::endl;
}

Item::Item()
{
	m_Index = 0;
}

void Item::onError(IN HRESULT res, IN DWORD errorcode)
{
	SOCmnString et;
	getErrorDescription(errorcode, et, 0x0800);
	g_szMessage.format(_T("ERROR Item(%s): [0x%8.8X , 0x%8.8X]\n %s"), getItemID(), res, errorcode, et);	
	std::cout << (const char *)g_szMessage << std::endl;
}

struct OPCData {
	int m_index;
	SOCmnVariant m_value;
	FILETIME m_timeStamp;
	WORD m_quality;
	OPCData(int i, SOCmnVariant const& v, FILETIME const& t, WORD q) : m_index(i), m_value(v), m_timeStamp(t), m_quality(q) {}
};
typedef std::map<int,OPCData> CurrentDataMap;
CurrentDataMap g_currentData;
FILETIME g_currentTimestamp = {0,0};

void display() {
	if (g_currentData.empty())
		return;

	int index = 0;
	SOCmnString outputTimestamp;
	filetime2string(&outputTimestamp, &g_currentTimestamp);
	std::cout << (const char *)outputTimestamp << "|";
	for (CurrentDataMap::iterator ii = g_currentData.begin(); ii != g_currentData.end(); ++ii) {
		for (int i = index; i < ii->second.m_index; ++i) {
			std::cout << "                     |";
		}
		SOCmnString outputValue;
		variant2string(&outputValue, ii->second.m_value);
		std::string val = (const char *)outputValue;
		if (val.length() > 15)
			val.erase(15);
		std::cout << std::setw(15) << std::setfill(' ');
		std::cout << val << " (" << ii->second.m_quality << ")|";

		index = ii->second.m_index + 1;
	}
	for (int i = index + 1; i < g_maxData; ++i) {
		std::cout << "                     |";
	}
	std::cout << std::endl;
	g_currentData.clear();
}

void Item::onSetReadValue(void)
{
	SOCmnVariant value;
	getReadValue(value);
	FILETIME timeStamp;
	getReadTimeStamp(&timeStamp);
	WORD quality = this->getReadQuality();

	if (g_tabulate) {
		bool insert = true;
		bool display = false;
		if (((timeStamp.dwLowDateTime != g_currentTimestamp.dwLowDateTime || timeStamp.dwHighDateTime != g_currentTimestamp.dwHighDateTime) && !g_currentData.empty()) ||
			g_currentData.find(m_Index) != g_currentData.end()) {
			display = true;
		}
		else if (g_currentData.size() == g_maxData - 1 && g_currentData.find(m_Index) == g_currentData.end()) {
			g_currentTimestamp = timeStamp;
			g_currentData.insert(std::make_pair(m_Index, OPCData(m_Index, value, timeStamp, quality)));
			display = true;
			insert = false;
		}

		if (display)
			::display();

		if (insert) {
			g_currentTimestamp = timeStamp;
			g_currentData.insert(std::make_pair(m_Index, OPCData(m_Index, value, timeStamp, quality)));
		}

	return;
	}

	SOCmnString outputTimestamp;
	filetime2string(&outputTimestamp, &timeStamp);
	SOCmnString outputValue;
	variant2string(&outputValue, value);
	std::string val = (const char *)outputValue;
	std::cout << m_Index << " " << (const char *)outputTimestamp << "|";
	if (!g_one) {
		for (int i = 0; i < m_Index; ++i) {
			std::cout << "                     |";
		}
		if (val.length() > 15)
			val.erase(15);
		std::cout << std::setw(15) << std::setfill(' ');
	}
	std::cout << val << " (" << this->getReadQuality() << ")";
	if (!g_one) {
		for (int i = m_Index + 1; i < g_maxData; ++i) {
			std::cout << "|                     ";
		}
	}
	std::cout << std::endl;
}

BOOL WINAPI interruptHandler( DWORD dwCtrlType ) {
	if (!g_running)
		return FALSE;

	display();
	g_running = false;
	return TRUE;
}
