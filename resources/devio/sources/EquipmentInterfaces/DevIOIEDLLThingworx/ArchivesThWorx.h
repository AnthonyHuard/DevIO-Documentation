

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


#include <winsock2.h>
#include <mutex>
#include <sstream>
#include <iostream>
#include <queue>
#include <vector>
#include <memory>
#include <queue>
#include <tchar.h>
#include <strsafe.h>
#include <thread>
#include <boost/format.hpp>
#include <boost/property_tree/xml_parser.hpp>
#include <boost/property_tree/ptree.hpp>
#include <boost/foreach.hpp>
#include <boost/shared_ptr.hpp>
#include <boost/shared_array.hpp>

#include <curl\multi.h>

#include <json_spirit.h>
#include <json_spirit_value.h>
#include <json_spirit_reader.h>
#include <json_spirit_stream_reader.h>
#include <json_spirit_writer.h>
#include <json_spirit_writer_template.h>

#define _DEVIO_ARCHIVES_DB_
#define LOG_ERROR	"ERROR"
#define LOG_INFO	"INFO "
#define NAME_ARCHIVE "DevIOIEDLLThingworx"
#define NAME_SEP ":"
#define LEN_LOG_MSG 1023
#define MAX_QUEUE 9999

#define DATA_MODE 0
#define NODATA_MODE 1


CHAR achLogMsg[LEN_LOG_MSG + 1];
CHAR LogHeader[LEN_LOG_MSG + 1];


static const std::string b64table =    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
static const std::string b64urltable = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";

using namespace std;


class Exception : public runtime_error
{
public:
	Exception(const string &e);
};

	struct CfgDevio
	{
		BOOL g_bclose = FALSE;
		int g_loglenght;	
		int g_nbloglines;	
		fstream g_logFile;
		fstream g_XMLFile; 
		string g_PathBin; 
		string g_PathDbBin; 
		string g_PathLogFile; 
		string g_PathXMLFile; 
		string g_PathLogDirectory;
		int g_nbfiles = 0; 
		int g_TimeInterval; 
		bool blnSpoolDirty = false;
	}; CfgDevio cfgDevio;

	struct PrmFiles	{
		bool m_blnkeepSentFiles;
		bool m_blnSpoolDirty;
		string m_sFileSpoolDirectory; 
		string m_sFileSentDirectory;
		string m_sFailDirectory;
		string m_encodingType;
	}; PrmFiles  paramFiles;

	struct UrlParam	{
		string strURL;
		string strLogin;
		string strPath;
		string appLogin;
	}; UrlParam  urlParam;

	//struct ParamPoll{
		//CURLSH *share;
	//	CURLM *cmulti; 
	//	CURLMsg *msg;
	//	long L;	
	//	unsigned int Count = 0;
	//	int M, Q, U = -1;
	//	struct timeval T;
	//	int msgs_left;
	//	CURL *handles[6];
	//}; ParamPoll pPoll;

	class Base64
	{
	private:
		
		static const char fillchar = '=';

		static const uint32_t mask1 = 0xFC000000;
		static const uint32_t mask2 = 0x03F00000;
		static const uint32_t mask3 = 0x000FC000;
		static const uint32_t mask4 = 0x00003F00;

		typedef union {	uint32_t l;	char c[4];}un32;

	public:
		static std::string encodeData(const std::string & data);
	}; Base64 B64FileEncode;

	struct PrmsP { string filename;string datas;};
	struct PrmsP2 { string filename; string equipName;};
	void fcScanForFailed();
	USHORT PostJSON();
	string fcUtimeStamp();
	
	CRITICAL_SECTION CriticalSection;
	void initcritsec(void){ InitializeCriticalSectionAndSpinCount(&CriticalSection, 0x00000400); };
	void StartProcessDLL(const string Sfilename, const string EquipName);
	bool scanstop = false;
	bool sendstop = false;
	void fcinitThread();
	HANDLE m_threadHndsd[2];
	DWORD m_threadIdsd;
	DWORD m_threadIdsc;
	class Gmanager
	{
		public:
		
			USHORT Gmanager::startProcessingFiles(const string csFileName, const string EquipName);
				
			typedef struct{ string fname; string b64data;}datatosend;
			
			void Gmanager::fcInitScan();
			void Gmanager::ResEventScan(){ SetEvent(m_eventScan); }
			void Gmanager::StartRunningScan(){ m_runningScan = true; }
			void Gmanager::StopRunningScan(){ m_runningScan = false; }
			void Gmanager::ResEventSend(){ SetEvent(m_eventSend); }
			void Gmanager::StartRunningSend(){ m_runningSend = true; }
			void Gmanager::StopRunningSend(){ m_runningSend = false; }
			
			
			void Gmanager::fcInitCurl();
			

			USHORT Gmanager::GetqryCount(){ return m_qryCount; }
			
			void Gmanager::IncqryCount(){ if (m_qryCount < MAX_QUEUE)m_qryCount++; }
			void Gmanager::DecqryCount(){ if (m_qryCount > 0)m_qryCount--; }

			bool Gmanager::GetRunning(){ return m_runningSend; }

			void Gmanager::AddToQueue(datatosend &stvData){ m_sqDataQueue.push(stvData); }
			datatosend Gmanager::readFromQueue(){ return m_sqDataQueue.front(); }
			void Gmanager::remFromQueue(){ m_sqDataQueue.pop(); }
						
		private:
			queue <datatosend> m_sqDataQueue;

			HANDLE m_eventScan;
			HANDLE m_threadHndsc;
			HANDLE m_eventSend;
			//HANDLE m_threadHndsd;

			HANDLE m_threadMaster;
			HANDLE m_eventMast;

			bool m_runningSend;
			bool m_runningScan;
			

			USHORT m_qryCount = 0;
			USHORT m_usMax=0;
			USHORT m_initCode;

			DWORD dwEvent;
		
			DWORD m_threadMast;
			
	}; Gmanager g_manager;





