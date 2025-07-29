
//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------


#ifndef _sincom_ActionFtpProcess_h_
#define _sincom_ActionFtpProcess_h_



#include <stdio.h>
#include <string.h>
#include <curl/curl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>


#include "DevIOKitAutoRequest.h"
#include "DevIOKitNonCopiable.h"
#include "DevIOKitMemory.h"


#include "Equipment.h"
#include "EventTimerEquipment.h"
#include "Login.h"
#include <map>
#include <vector>
#include <boost/shared_array.hpp>
#include <curl/multi.h>

#ifdef WIN32
#include <io.h>
#else
#include <unistd.h>
#endif

#define LOCAL_FILE      "C:/myfile.txt"
#define UPLOAD_FILE_AS  "file.txt"
#define REMOTE_URL      "ftp://regis:rgsolv66@regis-PC/" UPLOAD_FILE_AS 
#define RENAME_FILE_TO  "file.txt"



namespace DevIO { namespace Sincom
{
	class SincomFtpTransfer 
	{
		public:
			typedef DevIOScopedLockPtr<SincomFtpTransfer> Locked;

			SincomFtpTransfer();
			~SincomFtpTransfer();

			volatile DevIOMutex & mutex() volatile
			{ return m_ftpTransferMutex; }

			VOID startFtpTransferProcessing();
			VOID stopFtpTransferProcessing();
			bool addNewFtpTransfer(void* ceh, const EquipmentId& id, const std::string& hostname, long orderNum, USHORT reqType, FILE* stream);
			void removeFtpTransfer(void* ceh);
			const char *getLastError();

		protected:
			static DWORD WINAPI ftpTransferProcessing(LPVOID lpParameter);
			VOID transferEnded(void* ceh, CURLcode result);

			HANDLE						m_ftpTransferProcessingThread;
			void*						m_cmh;
			CURLMcode					m_err;
			DevIOMutex					m_ftpTransferMutex;
			DevIOSemaphore				m_ftpTransferSemaphore;
			bool						m_stopping;

			struct RequestData {
				RequestData(const EquipmentId& id) : equipmentId(id) {}
				EquipmentId equipmentId;
				std::string hostname;
				USHORT reqType;
				long orderNum;
				FILE* stream;
			};
			typedef std::map<void*, RequestData > RequestMap;
			RequestMap					m_requests;
	};

	class ActionSincomFtp
	{
		public:

			ActionSincomFtp(Equipment &equipment, long orderNum, const std::string &source, const std::string &destination, const std::string& tmpFile);
			~ActionSincomFtp();
			virtual USHORT startProcessFTP(USHORT reqType, bool put = true);
		
		protected:
			std::string fillWildcards(std::string path);
		
			static size_t write_callback(void *buffer, size_t size, size_t nmemb, void *stream);
			static size_t read_callback(void *ptr, size_t size, size_t nmemb, void *stream);
			
			static long curlBeginChunk_cb(const curl_fileinfo *finfo, void *ptr, int remains);
			long curlBeginChunkCallback(const curl_fileinfo *finfo, int remains);

			static long curlEndChunk_cb(void *ptr);
			long curlEndChunkCallback();

			static int curlDebug_cb(CURL *, curl_infotype, char *, size_t, void *);
			int curlDebugCallback(CURL *, curl_infotype, char *, size_t);

			void* m_ceh;
							
			Equipment&								m_equipment;

			std::string								m_ftpData;
			std::string								m_currentFtpTransfer;

			std::string								m_source;
			std::string								m_destination;
			std::string								m_tmpFile;
			long									m_orderNum;
			std::string								m_password;
			USHORT									m_reqType;
			
			typedef std::map<std::string, std::string> FtpDataMap;
			
			FtpDataMap								m_ftpDataMap;
			curl_slist*								m_ftpPostCommandList;
			std::vector<std::string>				m_ftpPostCommands;
	};

}}
#endif // _sincom_ActionFtpProcess_h_