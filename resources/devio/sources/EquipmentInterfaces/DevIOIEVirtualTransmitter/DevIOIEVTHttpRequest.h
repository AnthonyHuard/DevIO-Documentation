//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2023					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef  DevIOIEVTHttpRequest_h_
#define  DevIOIEVTHttpRequest_h_

#include <winsock2.h>
#include <windows.h>
#include <Http.h>

#include <DevIoKitTime.h>

#include <string>
#include <locale>
#include <codecvt>
#include <fstream>

#include <json_spirit_value.h>
#include <json_spirit_reader_template.h>
#include <json_spirit_writer_template.h>

namespace DevIO { namespace IEVT {

	class  DevIOIEVTHttpRequest
	{
		public:
			typedef std::shared_ptr<DevIOIEVTHttpRequest> Ptr;

			DevIOIEVTHttpRequest(size_t s = sizeof(HTTP_REQUEST) + 2048);

			void zero() noexcept { RtlZeroMemory(m_requestData.get(), m_requestDataSize); }
			void startTimer(unsigned long delay);
			void stopTimer() noexcept;
			void timerTimeout(const DevIOTimerEvent& event);
			void httpCpmmands(bool cmd);

			PHTTP_REQUEST operator->() noexcept { return reinterpret_cast<PHTTP_REQUEST>(m_requestData.get()); }

			std::string contentType();
			std::string getBody(HANDLE hReqQueue);
			ULONG receive(HANDLE hReqQueue, HTTP_REQUEST_ID requestId, ULONG flags = 0);
			DWORD sendResponse(HANDLE hReqQueue, USHORT StatusCode, PCSTR pReason, ULONG entitySize, PCSTR pEntityString, PCSTR pContentType);
			DWORD sendResponse(HANDLE hReqQueue, HTTP_RESPONSE& response, ULONG entitySize = 0, PCSTR pEntityString = nullptr);

			static void initializeHttpResponse(HTTP_RESPONSE& resp, USHORT status, const char* reason);
			static void initializeHttpJsonError(json_spirit::mObject& error, USHORT code, const char* name, const char* message);
			static void initializeHttpJsonResponse(std::string& reply, bool failed, USHORT code, const char* name, const char* message);
			static void initializeHttpJsonResponse(json_spirit::mObject& response, bool failed, USHORT code, const char* name, const char* message);
			static void initializeHttpJsonResponse(json_spirit::mValue& response, bool failed, USHORT code, const char* name, const char* message);
			static void addKnownHeader(HTTP_RESPONSE& response, HTTP_HEADER_ID headerId, const char* rawValue);

		private:
			std::unique_ptr<BYTE[]> m_requestData;
			size_t m_requestDataSize;
			std::unique_ptr<DevIOTimer> m_timer;
			bool m_cmd;
	};
}}
#endif
