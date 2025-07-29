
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
#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4259)
#endif
#include "ActionRpc.h"
#include "ActionFtpProcess.h"
#include "Equipments.h"
#include "Interface.h"
#include "EventRpc.h"

#include <DevIOCreateThread.h>
#include <DevIoKitTime.h>
#include <DevIOKitScrambleText.h>

#include <curl/curl.h>

#include <sstream>
#include <iomanip>
#include <boost/shared_ptr.hpp>

namespace DevIO { namespace Sincom {


ActionSincomFtp::ActionSincomFtp(Equipment &equipment, long orderNum, const std::string &source, const std::string &destination, const std::string& tmpFile)
	: m_ceh(0)
	, m_ftpPostCommandList(0)
	, m_equipment(equipment)
	, m_orderNum( orderNum )
	, m_source( source )
	, m_destination( destination )
	, m_tmpFile(tmpFile)
{
}

ActionSincomFtp::~ActionSincomFtp()
{
	if (m_ceh != 0)
		Interface::global().ftpTransfer()->removeFtpTransfer(m_ceh);

	if (m_ceh != 0)
	{
		curl_easy_cleanup(m_ceh);
		m_ceh = 0;
	}
}

std::string ActionSincomFtp::fillWildcards(std::string path)
{
	std::string::size_type p;
	if ((p = path.find("{m}")) != std::string::npos)
		path.replace(p, 3, m_equipment.machineHostname());
	if ((p = path.find("{u}")) != std::string::npos)
		path.replace(p, 3, m_equipment.logInfo().userName);
	if ((p = path.find("{p}")) != std::string::npos)
		path.replace(p, 3, m_password);
	
	return path;
}

USHORT ActionSincomFtp::startProcessFTP(USHORT reqType, bool put)
{
	m_reqType = reqType;

	char pwd[256];
	if (DevIOKitUnscrambleText64(m_equipment.logInfo().passwordBase64.c_str(), pwd, 256) == DEVIO_OK)
		m_password = pwd;
	else
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n  FTP Password error");
		return 1;
	}

    m_ceh = curl_easy_init();
    if (m_ceh)
	{
		std::string ftpUrl;
		FILE* stream = 0;
		if (m_reqType == DEVIO_LOAD)
		{
			ftpUrl = fillWildcards( m_equipment.getDirectory() + "/" + m_tmpFile );
			struct stat file_info;
			curl_off_t fsize;
			if (stat(m_source.c_str(), &file_info)) {
				DevIOScreenMsg(DEVIO_SCR_RED, "\n  Couldnt open local file <%s>)", m_source.c_str());
			    return DEVIO_NO_OK;
			}
			fsize = (curl_off_t) file_info.st_size;
			printf("Local file size: %" CURL_FORMAT_CURL_OFF_T " bytes.n", fsize);
			stream = fopen(m_source.c_str(), "rb");
		
			curl_easy_setopt(m_ceh, CURLOPT_READFUNCTION, &read_callback);
			curl_easy_setopt(m_ceh, CURLOPT_UPLOAD, 1L);
			curl_easy_setopt(m_ceh, CURLOPT_READDATA, stream);
			curl_easy_setopt(m_ceh, CURLOPT_INFILESIZE_LARGE, (curl_off_t) fsize);
		}
		
		if (m_reqType == DEVIO_UNLOAD)
		{
			ftpUrl = fillWildcards( m_equipment.putDirectory() + "/" + m_tmpFile );
			stream = fopen(m_destination.c_str(), "wb");
		    //curl_easy_setopt(m_ceh, CURLOPT_WILDCARDMATCH, 1L);
			//curl_easy_setopt(m_ceh, CURLOPT_CHUNK_BGN_FUNCTION, &curlBeginChunk_cb);
			//curl_easy_setopt(m_ceh, CURLOPT_CHUNK_END_FUNCTION, &curlEndChunk_cb);
			//curl_easy_setopt(m_ceh, CURLOPT_CHUNK_DATA, this );
			curl_easy_setopt(m_ceh, CURLOPT_WRITEDATA,  stream);
			curl_easy_setopt(m_ceh, CURLOPT_WRITEFUNCTION, &write_callback);
		}
		
		if (m_reqType == DEVIO_DEL)
		{
			ftpUrl = fillWildcards( (put ? m_equipment.putDirectory() : m_equipment.getDirectory()) + "/");
			struct curl_slist *headerlist = NULL;
			std::string strcmd = "DELE " + m_tmpFile;
			if (ftpUrl.find("sftp://") == 0)
			{
				strcmd = ftpUrl;
				strcmd.erase(0, 7);
				size_t p = strcmd.find("/");
				if (p != std::string::npos)
					strcmd.erase(0, p);

				strcmd = "rm " + strcmd + m_tmpFile;
			}
			headerlist = curl_slist_append(headerlist, strcmd.c_str());
			curl_easy_setopt(m_ceh, CURLOPT_POSTQUOTE,headerlist);	
		}

		curl_easy_setopt(m_ceh, CURLOPT_URL, ftpUrl.c_str());
		curl_easy_setopt(m_ceh, CURLOPT_FORBID_REUSE, 1 );
		curl_easy_setopt(m_ceh, CURLOPT_FRESH_CONNECT, 1 );
		curl_easy_setopt(m_ceh, CURLOPT_DEBUGFUNCTION, &ActionSincomFtp::curlDebug_cb );
		curl_easy_setopt(m_ceh, CURLOPT_DEBUGDATA, this );

		if (ftpUrl.find("ftps://") == 0)
		{
			curl_easy_setopt(m_ceh, CURLOPT_USE_SSL, CURLUSESSL_ALL);
			curl_easy_setopt(m_ceh, CURLOPT_SSL_VERIFYHOST, 0); 
			curl_easy_setopt(m_ceh, CURLOPT_SSL_VERIFYPEER, 0); 
		}
		
		if (ftpUrl.find("sftp://") == 0)
		{
			curl_easy_setopt(m_ceh, CURLOPT_PROTOCOLS, CURLPROTO_SFTP);
			curl_easy_setopt(m_ceh, CURLOPT_SSH_AUTH_TYPES,  CURLSSH_AUTH_PUBLICKEY | CURLSSH_AUTH_PASSWORD);
			curl_easy_setopt(m_ceh, CURLOPT_SSH_PUBLIC_KEYFILE, m_equipment.PubKeyFile().c_str());
			curl_easy_setopt(m_ceh, CURLOPT_SSH_PRIVATE_KEYFILE,m_equipment.PrvKeyFile().c_str());
		}

		curl_easy_setopt(m_ceh, CURLOPT_VERBOSE, 1L);

		if ( Interface::global().ftpTransfer()->addNewFtpTransfer(m_ceh, m_equipment.id, m_equipment.hostname(), m_orderNum, reqType, stream) )
		{
			DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Add new ftp transfer to multiCurl ");
			return DEVIO_OK;
		}
		else
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n curl_multi_perform returned %s", Interface::global().ftpTransfer()->getLastError());
			return DEVIO_NO_OK;
		}
	}
	return DEVIO_NO_OK;
}

size_t ActionSincomFtp::write_callback(void *buffer, size_t size, size_t nmemb, void *stream)
{
	return fwrite(buffer, size, nmemb, (FILE *) stream);
}
 
size_t ActionSincomFtp::read_callback(void *ptr, size_t size, size_t nmemb, void *stream)
{
    curl_off_t nread;
    size_t retcode = fread(ptr, size, nmemb, (FILE *) stream);
    nread = (curl_off_t) retcode;
    return retcode;
}

int ActionSincomFtp::curlDebug_cb(CURL *ceh, curl_infotype itype, char *msg, size_t len, void *ptr)
{
	return static_cast<ActionSincomFtp*>(ptr)->curlDebugCallback(ceh, itype, msg, len);
}

int ActionSincomFtp::curlDebugCallback(CURL *ceh, curl_infotype itype, char *msg, size_t len)
{
	if (itype >= 3)
		return 0;

	std::string t(msg, len);
	while (t.size() > 0 && std::string("\n\r").find( t[t.size() - 1] ) != std::string::npos)
		t.erase(t.size()-1);

	if (itype == 2 && t.find("PASS") != std::string::npos)
		t = "PASS *******************";

	DevIOScreenMsg(DEVIO_SCR_YELLOW, "\n Ftp debug %d: %s", itype, t.c_str());

	return 0;
}

long ActionSincomFtp::curlBeginChunk_cb(const curl_fileinfo *finfo, void *ptr, int remains)
{
	return static_cast<ActionSincomFtp*>(ptr)->curlBeginChunkCallback(finfo, remains);
}

long ActionSincomFtp::curlBeginChunkCallback(const curl_fileinfo *finfo, int remains)
{
	m_ftpData = "";
	
	if (finfo->filetype != CURLFILETYPE_FILE)
		return CURL_CHUNK_BGN_FUNC_OK;

	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Start reading file ");

	m_currentFtpTransfer = finfo->filename;
	return CURL_CHUNK_BGN_FUNC_OK;
}

long ActionSincomFtp::curlEndChunk_cb(void *ptr)
{
	return static_cast<ActionSincomFtp*>(ptr)->curlEndChunkCallback();
}

long ActionSincomFtp::curlEndChunkCallback()
{
	if (m_ftpData.size() == 0)
		return CURL_CHUNK_END_FUNC_OK;

	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Stop reading file ");

	m_ftpDataMap.insert( std::make_pair( m_currentFtpTransfer, m_ftpData ) );
	return CURL_CHUNK_END_FUNC_OK;
}


SincomFtpTransfer::SincomFtpTransfer()
	: m_err(CURLM_OK)
	, m_stopping(false)
{
	m_cmh = curl_multi_init();

	if (m_cmh != 0 && Interface::global().ftpMaxConnects()!= -1 )
	{
		DevIOScreenMsg(DEVIO_SCR_BLACK, "\n  curl_multi_setopt( m_cmh, CURLMOPT_MAXCONNECTS, %d )", Interface::global().ftpMaxConnects());
		curl_multi_setopt( m_cmh, CURLMOPT_MAXCONNECTS, Interface::global().ftpMaxConnects() );
	}
}

SincomFtpTransfer::~SincomFtpTransfer()
{
	if (m_cmh != 0)
	{
		curl_multi_cleanup(m_cmh);
		m_cmh = 0;
	}
}

VOID SincomFtpTransfer::startFtpTransferProcessing()
{
	SincomFtpTransfer::Locked selfLocked(this);
	m_ftpTransferProcessingThread = DevIOCreateThread(0, 0, &SincomFtpTransfer::ftpTransferProcessing, selfLocked.get(), 0, 0);
}

VOID SincomFtpTransfer::stopFtpTransferProcessing()
{
	// Envoyer l'évenement d'arret
	m_stopping = true;
	m_ftpTransferSemaphore.signal();

	// Attendre la fin du traitement
	WaitForSingleObject(m_ftpTransferProcessingThread, INFINITE);

	CloseHandle(m_ftpTransferProcessingThread);
}

DWORD WINAPI SincomFtpTransfer::ftpTransferProcessing(LPVOID lpParameter)
{
	SincomFtpTransfer & ftpTransfer = *reinterpret_cast<SincomFtpTransfer *>(lpParameter);

	ftpTransfer.m_cmh = curl_multi_init();
	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n  transferStarted \n");
	if (ftpTransfer.m_cmh == 0)
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Unable to initialize curl multi interface");
		return 0;
	}

	int currentTransfer = 0;
	do
	{
		ftpTransfer.m_ftpTransferSemaphore.wait();
		DevIOScopedLock lock(ftpTransfer.m_ftpTransferMutex);

		do {
			fd_set fdread;
			fd_set fdwrite;
			fd_set fdexcep;
			int maxfd = -1;

			FD_ZERO(&fdread);
			FD_ZERO(&fdwrite);
			FD_ZERO(&fdexcep);

			/* set a suitable timeout to play around with */ 
			struct timeval timeout;
			timeout.tv_sec = 1;
			timeout.tv_usec = 0;

			long curl_timeo = -1;

			curl_multi_timeout(ftpTransfer.m_cmh, &curl_timeo);
			if(curl_timeo >= 0)
			{
				timeout.tv_sec = curl_timeo / 1000;
				if(timeout.tv_sec > 1)
					timeout.tv_sec = 1;
				else
					timeout.tv_usec = (curl_timeo % 1000) * 1000;
			}

			
			CURLMcode mc;
			mc = curl_multi_fdset(ftpTransfer.m_cmh, &fdread, &fdwrite, &fdexcep, &maxfd);
 
			 if(mc != CURLM_OK) {
			  	 DevIOScreenMsg(DEVIO_SCR_BLACK, "\n curl_multi_fdset() failed, code <%d>.\n", mc);
				 break;
			}
			int rc;
			if(maxfd == -1) {

					Sleep(100);
					rc = 0;

			 }else {
					 DevIOScopedUnLock unlock( ftpTransfer.m_ftpTransferMutex );
					 rc = select(maxfd + 1, &fdread, &fdwrite, &fdexcep, &timeout);
			}

			switch(rc)
			{
			case -1:
					DevIOScreenMsg(DEVIO_SCR_BLACK, "\n  transferError \n");
				break;
			case 0:
			default:
				/* timeout or readable/writable sockets */
				curl_multi_perform(ftpTransfer.m_cmh, &currentTransfer);
				CURLMsg* msg;
				int nbmsg;
				while (msg = curl_multi_info_read(ftpTransfer.m_cmh, &nbmsg))
				{
					if (msg->msg == CURLMSG_DONE)
					{
						ftpTransfer.transferEnded(msg->easy_handle, msg->data.result);
					}else{
					
						DevIOScreenMsg(DEVIO_SCR_RED, "\n  transferEnded with error<%d>\n",msg);
					}
				}

				break;
			}
		} while (currentTransfer != 0);
	}
	while ( !ftpTransfer.m_stopping );

	curl_multi_cleanup(ftpTransfer.m_cmh);

	return 0;
}

bool SincomFtpTransfer::addNewFtpTransfer(void* ceh, const EquipmentId& id, const std::string& hostname, long orderNum, USHORT reqType, FILE* stream)
{
	DevIOScopedLock lock(m_ftpTransferMutex);

	curl_multi_add_handle(m_cmh, ceh);

	int nbh = 0;

	CURLMcode err = curl_multi_perform(m_cmh, &nbh);

	if (err == CURLM_OK)
	{
		RequestData rd(id);
		rd.hostname = hostname;
		rd.orderNum = orderNum;
		rd.reqType = reqType;
		rd.stream = stream;
		m_requests.insert( std::make_pair(ceh, rd) );
		m_ftpTransferSemaphore.signal();
	}

	return err == CURLM_OK;
}

void SincomFtpTransfer::removeFtpTransfer(void* ceh)
{
	DevIOScopedLock lock(m_ftpTransferMutex);
	RequestMap::iterator ii = m_requests.find(ceh);
	if (ii != m_requests.end())
		m_requests.erase(ii);
	curl_multi_remove_handle( m_cmh, ceh );
}

const char *SincomFtpTransfer::getLastError()
{
	return curl_multi_strerror(m_err);
}

VOID SincomFtpTransfer::transferEnded(void* ceh, CURLcode result)
{
	curl_multi_remove_handle(m_cmh, ceh);
	RequestMap::iterator ii = m_requests.find(ceh);
	if (ii != m_requests.end())
	{
		RequestData& rd = ii->second;
		if (rd.stream != 0)
			fclose(rd.stream);

		if (rd.reqType == DEVIO_DEL)
			Interface::global().eventManager.pushEvent(new EventRpc(rd.hostname, rd.equipmentId.equipmentAddress.c_str()));
		else
			Interface::global().eventManager.pushEvent(new EventRpc(rd.hostname, rd.equipmentId.equipmentAddress.c_str(), rd.orderNum, result != 0));

		m_requests.erase(ii);
	}
}




}}