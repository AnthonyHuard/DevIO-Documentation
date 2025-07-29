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

#ifndef DevIOIEVTHttpFileImportApi_h_
#define DevIOIEVTHttpFileImportApi_h_

#include "DevIOIEVTHttpRequest.h"
#include "Lock.h"

#include "DevIOKit.h"
#include "DevIOKitThreads.h"
#include "DevIOKitTrace.h"

#include <vector>
#include <map>
#include <unordered_map>
#include <unordered_set>

#include <boost/property_tree/ptree.hpp>
#include <boost/property_tree/xml_parser.hpp>
#include <boost/format.hpp>
#include <boost/regex.hpp>
#include <boost/archive/iterators/binary_from_base64.hpp>
#include <boost/archive/iterators/base64_from_binary.hpp>
#include <boost/archive/iterators/transform_width.hpp>
#include <boost/algorithm/string.hpp>

namespace DevIO { namespace IEVT {

		class DevIOIEVTHttpFileImportApi
		{
			public:
				template<typename T>
				static bool stringToValue(const char* string, T& value)
				{
					std::istringstream ss(string);
					ss.imbue(std::locale::classic());
					if (ss >> value)
						return true;
					return false;
				}

				template<>
				static bool stringToValue(const char* string, bool& value)
				{
					std::istringstream ss(string);
					ss.imbue(std::locale::classic());
					if (ss >> std::boolalpha >> value)
						return true;
					int v;
					if (!stringToValue(string, v))
						return false;
					value = v != 0;
					return true;
				}

				typedef std::shared_ptr<DevIOIEVTHttpFileImportApi> Ptr;

				DevIOIEVTHttpFileImportApi();

				void httpTimeoutResponse(HTTP_REQUEST_ID id, bool cmd);
				bool startHttpServer();
				DWORD processHttpServer(LPVOID unused);

				void httpResponse(HTTP_REQUEST_ID id, int code, const std::string& reason, const std::string& reply);
				void httpGetResponse(HTTP_REQUEST_ID id, int code, const std::string& reason, const std::string& response);

				std::string reason(ULONG httpStatus);

				typedef std::vector<std::shared_ptr<DevIO::kit::Thread> > ThreadPool;
				typedef std::map<HTTP_REQUEST_ID, DevIOIEVTHttpRequest::Ptr> HttpRequestsMap;
				HttpRequestsMap m_httpRequestMap;

				static DevIOIEVTHttpFileImportApi& fileImport()
				{
					return *pFileImportApi;
				}

			private:

				typedef DWORD(DevIOIEVTHttpFileImportApi::* ServiceFct)(std::string requestPath, DevIOIEVTHttpRequest::Ptr pRequest, int limit, int offset, int& code, std::string& reason, json_spirit::mValue& reply);
				struct ServiceSubHandler {
					std::string name;
					ServiceFct fct;
				};
				struct ServiceHandler {
					ServiceFct svcFct;
					bool hasParameter;
					bool parameterOptional;
					std::list<ServiceSubHandler> subtypes;
				};
				typedef std::map<std::string, std::map<HTTP_VERB, ServiceHandler> > ServiceHandlers;

				static std::string decode64(const std::string& val);
				static std::string encode64(const std::string& val);

				DWORD processRequest(ServiceHandlers const& handlers, std::string requestPath, std::vector<std::string>& queryStrings, DevIOIEVTHttpRequest::Ptr pRequest, int& code, std::string& reason, json_spirit::mValue& reply);
				DWORD processSwagger(std::string requestPath, DevIOIEVTHttpRequest::Ptr pRequest, int limit, int offset, int& code, std::string& reason, json_spirit::mValue& response);
				DWORD processV1Get(std::string requestPath, DevIOIEVTHttpRequest::Ptr pRequest, int limit, int offset, int& code, std::string& reason, json_spirit::mValue& response);
				DWORD processV1Post(std::string requestPath, DevIOIEVTHttpRequest::Ptr pRequest, int limit, int offset, int& code, std::string& reason, json_spirit::mValue& reply);
			
				Mutex m_requestMutex;
				HANDLE m_hReqQueue;
				static ServiceHandlers v1Handlers;
				static ServiceHandlers v1HandlersImport;
				static DevIOIEVTHttpFileImportApi* pFileImportApi;
				unsigned long m_requestTimeout;

				ThreadPool m_threadPool;
		};
}}
#endif
