//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2012					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef DevIOIEModbusActionHistorical_h
#define DevIOIEModbusActionHistorical_h

#include "DevIOIEModbusAction.h"
#include "DevIOKitAutoRequest.h"
#include "DevIOKitNonCopiable.h"
#include "DevIOKitMemory.h"
#include "DevIOKitTime.h"

#include <map>
#include <vector>
#include <boost/shared_array.hpp>
#include <curl/multi.h>

class DevIOIEModbusFtpTransfer /* : public DevIONonCopiable */
{
	public:
		DevIOIEModbusFtpTransfer();
		~DevIOIEModbusFtpTransfer();

		volatile DevIOMutex & mutex() volatile
		{ return m_ftpTransferMutex; }

		VOID startFtpTransferProcessing();
		VOID stopFtpTransferProcessing();
		bool addNewFtpTransfer(void* ceh, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest);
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

		typedef std::map<void*, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> > RequestMap;
		RequestMap					m_requests;
};

typedef DevIOScopedLockPtr<DevIOIEModbusFtpTransfer> DevIOIEModbusFtpTransferLocked;

//-----------------------------------------------------------------------------
/// @brief Représente une action de lecture ou d'écriture de données
class DevIOIEModbusActionHistorical : public DevIOIEModbusAction
{
	public:
		DevIOIEModbusActionHistorical(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, DevIOSharedPtr<DevIOIEModbusFtpTransfer> ft);
		~DevIOIEModbusActionHistorical();
		virtual BOOL active();
		virtual std::string getName() const { return "DevIOIEModbusActionHistorical"; }
		virtual VOID start(DevIOIEModbusEquipment & equipment);
		virtual VOID processEvent(DevIOIEModbusEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent) {}
		virtual VOID processTimerEvent( DevIOIEModbusEquipment & equipment );
		virtual VOID processFtpTransfer( DevIOIEModbusEquipment & equipment, CURLcode result );

	protected:
		VOID setAllDataState(USHORT usState);

		_DEVIO_VALUE parseValue( const std::string &val );
		bool parseDatetime( const std::string &val, DevIOTime& date );

		static size_t curlWrite_cb( char *ptr, size_t size, size_t nmemb, void *userdata);
		size_t curlWriteCallback( char *ptr, size_t size, size_t nmemb);

		static long curlBeginChunk_cb(const curl_fileinfo *finfo, void *ptr, int remains);
		long curlBeginChunkCallback(const curl_fileinfo *finfo, int remains);

		static long curlEndChunk_cb(void *ptr);
		long curlEndChunkCallback();

		static int curlDebug_cb(CURL *, curl_infotype, char *, size_t, void *);
		int curlDebugCallback(CURL *, curl_infotype, char *, size_t);

		void sendModbusKeepAlive();

		DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;
		BOOL									m_active;
		HANDLE									m_historicalHandle;

		void* m_ceh;
		struct LinkData {
			DEVIO_OBJECT_NUMBER index;
			std::string block;
		};
		typedef std::map<std::string, LinkData> LinkMap;
		LinkMap									m_linkMap;

		std::string								m_ftpAddress;
		DevIOTime								m_context;
		std::string								m_ftpData;
		std::string								m_currentFtpTransfer;
		std::string								m_currentDir;
		typedef std::map<std::string, std::string> FtpDataMap;
		FtpDataMap								m_ftpDataMap;
		bool									m_ftpPostInProgress;
		curl_slist*								m_ftpPostCommandList;
		std::vector<std::string>				m_ftpPostCommands;

		DevIOSharedPtr<DevIOIEModbusFtpTransfer> m_ftpTransfer;

		// Options
		bool									m_hasHeader;
		std::string								m_separator;
		std::string								m_decimal;
		bool									m_doPostDele;
		bool									m_doPostRename;
		std::string								m_renamePath;
		DevIOIEModbusEquipment*					m_equipment;
		clock_t									m_lastModbus;

		bool									m_alarms;
};

#endif // DevIOIEModbusActionHistorical_h
