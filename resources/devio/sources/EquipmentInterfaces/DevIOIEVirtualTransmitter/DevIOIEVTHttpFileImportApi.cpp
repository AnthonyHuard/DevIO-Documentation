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
#pragma warning(disable: 4101 4275 4251 4503 26495 26438 26446)


#include "DevIOIEVTinterface.h"

#include <DevIOKitScrambleText.h>

extern "C" {
#define HSYSSEM HANDLE

#include "servren.h"
#include "serv.h"

#include <devio_srv.h>
}

#include <iostream>
#include <direct.h>

#include <codecvt>
#include <locale>

#include <boost/filesystem/path.hpp>
#include <boost/filesystem/operations.hpp>
#include <boost/numeric/conversion/cast.hpp>

extern std::wstring_convert<std::codecvt_utf8<wchar_t>, wchar_t> strconverter;

namespace DevIO { namespace IEVT {

 DevIOIEVTHttpFileImportApi* DevIOIEVTHttpFileImportApi::pFileImportApi = 0;

 DevIOIEVTHttpFileImportApi::DevIOIEVTHttpFileImportApi()
    : m_requestTimeout(DevIOIEVTInterface::global().requestTimeout())
    , m_hReqQueue(NULL)
{
}

std::string DevIOIEVTHttpFileImportApi::decode64(const std::string& val) 
{
    using namespace boost::archive::iterators;
    using It = transform_width<binary_from_base64<std::string::const_iterator>, 8, 6>;
    return boost::algorithm::trim_right_copy_if(std::string(It(std::begin(val)), It(std::end(val))), [](char c) {
        return c == '\0';
        });
}

std::string DevIOIEVTHttpFileImportApi::encode64(const std::string& val) 
{
    using namespace boost::archive::iterators;
    using It = base64_from_binary<transform_width<std::string::const_iterator, 6, 8>>;
    auto tmp = std::string(It(std::begin(val)), It(std::end(val)));
    return tmp.append((3 - val.size() % 3) % 3, '=');
}

DWORD DevIOIEVTHttpFileImportApi::processSwagger(std::string requestPath, DevIOIEVTHttpRequest::Ptr pRequest, int limit, int offset, int& code, std::string& reason, json_spirit::mValue& response)
{
    static const std::map<std::string, std::string> extToMime = {
        {".yaml", "text/yaml"},
        {".html", "text/html"},
        {".css", "text/css"},
        {".js", "application/javascript"},
        {".png", "image/png"},
    };
    std::string fullpath = DevIOIEVTInterface::global().binPath();
    if (requestPath == "/")
    {
        if (DevIOIEVTInterface::global().apiCommand())
            requestPath = "/index.html";
        else
            requestPath = "/index-import.html";
    }
 
    std::string path = fullpath + "/fileImportSwagger" + requestPath;
    std::ifstream file(path.c_str(), std::ios::in | std::ios::binary);
    if (file)
    {
        std::vector<uint8_t> contents((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
        json_spirit::mObject object;
        object["file_request"] = true;
        auto p = requestPath.rfind('.');
        auto ti = extToMime.end();
        if (p != std::string::npos && (ti = extToMime.find(requestPath.substr(p))) != extToMime.end())
            object["mime_type"] = ti->second;
        else
            object["mime_type"] = "text/plain";

        std::string tmp;
        object["data"] = tmp = encode64(std::string(reinterpret_cast<char*>(contents.data()), contents.size()));
        code = 200;
        reason = "OK";
        response = object;
    }
    else
    {
        code = 400;
        reason = "Bad Request";
    }

    return 0;
}

DWORD DevIOIEVTHttpFileImportApi::processV1Post(std::string requestPath, DevIOIEVTHttpRequest::Ptr pRequest, int limit, int offset, int& code, std::string& reason, json_spirit::mValue& reply)
{
    try
    {
        std::map<std::string, std::string> query;
        std::string contentType = pRequest->contentType();
        std::string data = pRequest->getBody(m_hReqQueue);
        if (data.empty())
        {
            code = 400;
            reason = "Bad Request";
            json_spirit::mObject response;
            DevIOIEVTHttpRequest::initializeHttpJsonResponse(response, false, 400, "Bad Request", "Error while getting request body");
            reply = response;
            return 0;
        }

        if (contentType == "application/json")
        {
            // requestBody
            // {
            //"name": "20210726133325_02000948_HydTechni",
            //"type" : "DTU2",
            //"content" : "W3BhcmFtXQozLDIwMjEwNzI2MTMyNTQ4LDQsNjgzMiwxMjAsMjQuOQpEVFUyYSxnZW5lcmljLDExLjIxMDcuMSwwMjAwMDk0OCwzLjQwLjAyMDMsSHlkVGVjaG5pLAoKW21haW5dCjQsNjVkMWE4MWFlO
            // Tc2NDNjYjk3M2QxYjRjMTQ5NDBkODksMwoKW2Z1bmN0XQpBTjAxLHNsdnJhdGlvLDEsMSwzNTAsICwgLDUwMDAwfCAsMTAsNTAwMDAsMCwgLCAKU1AwMSxzZHZwLDEsNSwxLDE5MjAwLEUsNDg1LDEsMiwxfCAsNzQxND
            // gsNjQzMjIsMDgxMDcwNkM2IEF1ZyAxOSAyMDIwIDA5OjA4LDEwLDQsMCwwLDAsMApDQTAxLGN0aHEsMSwwLDEsdGVzdC5oc3UsMgoKW2NoYW5uZWxzXQpDSDAxLEFOMDEsMSwwLExWfE5pdmVhdSwxM3xtbSwxLApDSDA
            // yLFNQMDEsMSwwLFZFTHxWaXRlc3NlLDd8bS9zLDMsCkNIMDMsU1AwMSwxLDAsU1F8UXVhbGl0w6kgc2lnbmFsfCwxOXwlLDIsCkNIMDQsQ0EwMSwxLDAsUXxEw6liaXQsMDR8bTMvcywzLAoKW2RhdGFdCkRhdGUvdGlt
            // ZSxDSDAxX05pdmVhdSBbbW1dLENIMDJfVml0ZXNzZSBbbS9zXSxDSDAzX1F1YWxpdMOpIHNpZ25hbCBbJV0sQ0gwNF9Ew6liaXQgW20zL3NdCjIwMjEwNzI2MTMyODAzLC0yMi4yLDAsMCwwCjIwMjEwNzI2MTMzMDAzL
            // C0yMi40LDAsMCwwCjIwMjEwNzI2MTMzMjAzLC0yMi4xLDAsMCwwCgoxZjpiMzplYTo0MTpiMzo5NDoxMzo4MzoxYjoyYzo1YzpkNTpjOTo0YTplYToyZg=="
            //}

            json_spirit::mValue indata;
            try
            {
                json_spirit::read_string_or_throw(data, indata);
            }
            catch (const json_spirit::Error_position e)
            {
                code = 400;
                reason = "Bad Request";
                json_spirit::mObject response;
                DevIOIEVTHttpRequest::initializeHttpJsonResponse(response, false, 400, "Bad Request", "Error while getting request body");
                reply = response;
                return 0;
            }

            if (indata.type() != json_spirit::obj_type)
            {
                code = 400;
                reason = "Bad Request";

                json_spirit::mObject response;
                DevIOIEVTHttpRequest::initializeHttpJsonResponse(response, false, 400, "Bad Request", "Incorrect request body JSON format");
                reply = response;
                return 0;
            }

            json_spirit::mObject requestBody = indata.get_obj();
            if (requestBody.size() == 0)
            {
                code = 400;
                reason = "Bad Request";

                json_spirit::mObject response;
                DevIOIEVTHttpRequest::initializeHttpJsonResponse(response, false, 400, "Bad Request", "Incorrect request body JSON format");
                reply = response;
                return 0;
            }

            auto it = requestBody.find(DevIOIEVTInterface::global().fileType());
            if (it != requestBody.end() && it->second.type() == json_spirit::str_type && !it->second.is_null())
                query["type"] = it->second.get_str();

            it = requestBody.find(DevIOIEVTInterface::global().fileName());
            if (it != requestBody.end() && it->second.type() == json_spirit::str_type && !it->second.is_null())
                query["name"] = it->second.get_str();

            it = requestBody.find(DevIOIEVTInterface::global().fileContent());
            if (it != requestBody.end() && it->second.type() == json_spirit::str_type && !it->second.is_null())
                query["content"] = decode64(it->second.get_str());
        }
        else if (contentType._Starts_with("multipart/form-data"))
        {
           // ------WebKitFormBoundaryACcgNgBrfNCRUwBd
           // Content-Disposition: form-data; name = "name"

           // parameter_22450202_20230716T234000
           // ------WebKitFormBoundaryACcgNgBrfNCRUwBd
           // Content-Disposition: form-data; name = "type"

           // NITROLOG
           // ------WebKitFormBoundaryACcgNgBrfNCRUwBd
           // Content-Disposition: form-data; name = "content"; filename = "parameter_22450202_20230716T234000.xml"
           // Content-Type: text/xml

           // Timestamp, NO3 - Neq, Flags, TSeq, Flags, Supply Current, Flags, Temperature, Flags
           // 2023 - 07 - 16T23 : 40 : 00 + 0000, 0.465, , 0.412, , 744, , 16.2,
           // 2023 - 07 - 17T11 : 44 : 00 + 0000, 0.485, , 0.432, , 829, , 16.075,

      
            size_t pBoundary = contentType.find("boundary=");
            if (pBoundary == std::string::npos)
            {
                code = 400;
                reason = "Bad Request";

                json_spirit::mObject response;
                DevIOIEVTHttpRequest::initializeHttpJsonResponse(response, false, 400, "Bad Request", "Missing boundary in multipart/form-data");
                reply = response;
                return 0;
            }

            std::string boundary = contentType.substr(pBoundary + 9);
            size_t pos = data.find("--" + boundary), prefix = 2;
            while (pos != std::string::npos)
            {
                data.erase(0, pos + boundary.length() + prefix);
                if (data.substr(0, 2) == "--")
                    break;

                if (data.substr(0, 2) == "\r\n")
                    data.erase(0, 2);

                std::string paramName;
                size_t p = data.find("\r\n");
                std::string contentDisposition = data.substr(0, p);
                p = contentDisposition.find("name=\"");
                if (p != std::string::npos)
                {
                    paramName = contentDisposition.substr(p + 6);
                    p = paramName.find("\"");
                    paramName.erase(p);
                    data.erase(0, contentDisposition.length() + 2);
                }
               
                if (strcmp(paramName.c_str(), DevIOIEVTInterface::global().fileContent().c_str()) == 0)
                {
                    p = data.find("Content-Type: ");
                    if (p != std::string::npos)
                    {
                        size_t p1 = data.find("\r\n");
                        std::string paramContentType = data.substr(0, p1);
                        data.erase(0, paramContentType.length() + 2);
                        paramName = "content";
                    }
                }
                else if (strcmp(paramName.c_str(), DevIOIEVTInterface::global().fileType().c_str()) == 0)
                    paramName = "type";
                else if (strcmp(paramName.c_str(), DevIOIEVTInterface::global().fileName().c_str()) == 0)
                    paramName = "name";
                else
                    paramName = "";

                if (data.substr(0, 2) == "\r\n")
                    data.erase(0, 2);

                std::string paramValue;
                prefix = 4;
                if ((pos = data.find("\r\n--" + boundary)) != std::string::npos)
                    paramValue = data.substr(0, pos); 
                else
                    break;

                if(!paramName.empty() && !paramValue.empty())
                    query[paramName] = paramValue;
            }
        }
        else
        {
            code = 400;
            reason = "Bad Request";

            json_spirit::mObject response;
            DevIOIEVTHttpRequest::initializeHttpJsonResponse(response, false, 400, "Bad Request", "Content type not supported");
            reply = response;
            return 0;
        }


        {
            ScopedLock sl(m_requestMutex);

            pRequest->startTimer(m_requestTimeout);
            m_httpRequestMap.insert(std::make_pair((*pRequest)->RequestId, pRequest));
        }

        query["requestId"] = std::to_string((*pRequest)->RequestId);
        DevIOIEVTInterface::global().httpFileProcessing(query);
    }
    catch (std::bad_alloc const& exc)
    {
        DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n processV1Post : bad_alloc exception %s")
            % (char*)exc.what();

        code = 500;
        reason = "Internal Server Error";

        json_spirit::mObject response;
        DevIOIEVTHttpRequest::initializeHttpJsonResponse(response, false, 500, "Internal Server Error", "");
        reply = response;
        throw;
    }
    catch (std::exception const& exc)
    {
        DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n processV1Post : exception %s")
            % (char*)exc.what();

        code = 500;
        reason = "Internal Server Error";

        json_spirit::mObject response;
        DevIOIEVTHttpRequest::initializeHttpJsonResponse(response, false, 500, "Internal Server Error", "");
        reply = response;
        return 1;
    }
    catch (...)
    {
        DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n processV1Post : exception ...");

        code = 500;
        reason = "Internal Server Error";

        json_spirit::mObject response;
        DevIOIEVTHttpRequest::initializeHttpJsonResponse(response, false, 500, "Internal Server Error", "");
        reply = response;
        return 1;
    }

    return 0;
}

DWORD DevIOIEVTHttpFileImportApi::processV1Get(std::string requestPath, DevIOIEVTHttpRequest::Ptr pRequest, int limit, int offset, int& code, std::string& reason, json_spirit::mValue& reply)
{
    try
    {
        if (requestPath.empty())
        {
            code = 400;
            reason = "Bad request";
            DevIOIEVTHttpRequest::initializeHttpJsonResponse(reply, false, 400, "Bad request", "Device not found in request Path");
            return 0;
        }

        if (requestPath.length() > 1 && requestPath[0] == '/')
        {
            std::string equipmentAdress;
            size_t p = requestPath.find('/', 1);
            if (p == std::string::npos)
            {
                equipmentAdress = requestPath.substr(1);
                requestPath = "";
            }
            else
            {
                equipmentAdress = requestPath.substr(1, p - 1);
                requestPath.erase(0, p + 1);
            }

            {
                ScopedLock sl(m_requestMutex);

                pRequest->httpCpmmands(true);
                pRequest->startTimer(m_requestTimeout);
                m_httpRequestMap.insert(std::make_pair((*pRequest)->RequestId, pRequest));
            }

            DevIOIEVTInterface::global().httpCommandsProcessing(equipmentAdress, std::to_string((*pRequest)->RequestId));
        }
    }
    catch (std::bad_alloc const& exc)
    {
        DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n processV1Get : bad_alloc exception %s")
            % (char*)exc.what();
        code = 500;
        reason = "Internal Server Error";

        json_spirit::mObject response;
        DevIOIEVTHttpRequest::initializeHttpJsonResponse(response, false, 500, "Internal Server Error", "");
        reply = response;
        throw;
    }
    catch (std::exception const& exc)
    {
        DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n processV1Get : exception %s")
            % (char*)exc.what();
        code = 500;
        reason = "Internal Server Error";

        json_spirit::mObject response;
        DevIOIEVTHttpRequest::initializeHttpJsonResponse(response, false, 500, "Internal Server Error", "");
        reply = response;
        return 1;
    }
    catch (...)
    {
        DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n processV1Get : exception ...");
        code = 500;
        reason = "Internal Server Error";

        json_spirit::mObject response;
        DevIOIEVTHttpRequest::initializeHttpJsonResponse(response, false, 500, "Internal Server Error", "");
        reply = response;
        return 1;
    }

    return 0;
}

DevIOIEVTHttpFileImportApi::ServiceHandlers DevIOIEVTHttpFileImportApi::v1Handlers = {
    {"swagger", {{HttpVerbGET, {&DevIOIEVTHttpFileImportApi::processSwagger, true, true, {}}}}},
    {"commands",{{HttpVerbGET, {&DevIOIEVTHttpFileImportApi::processV1Get, true, true, {}}}}},
    {"import",{{HttpVerbPOST, {&DevIOIEVTHttpFileImportApi::processV1Post, false, false, {}}}}},
};

DevIOIEVTHttpFileImportApi::ServiceHandlers DevIOIEVTHttpFileImportApi::v1HandlersImport = {
    {"swagger", {{HttpVerbGET, {&DevIOIEVTHttpFileImportApi::processSwagger, true, true, {}}}}},
    {"import",{{HttpVerbPOST, {&DevIOIEVTHttpFileImportApi::processV1Post, false, false, {}}}}},
};

DWORD DevIOIEVTHttpFileImportApi::processRequest(ServiceHandlers const& handlers, std::string requestPath, std::vector<std::string>& queryStrings, DevIOIEVTHttpRequest::Ptr pRequest, int& code, std::string& reason, json_spirit::mValue& reply)
{
    std::string::size_type p = std::string::npos;
    ServiceHandlers::const_iterator hi;
    ServiceHandlers::mapped_type::const_iterator hvi;
    if (requestPath.length() <= 1
        || requestPath[0] != '/'
        || ((p = requestPath.find("/", 1)) != std::string::npos && (hi = handlers.find(requestPath.substr(1, p - 1))) == handlers.end())
        || (p == std::string::npos && (hi = handlers.find(requestPath.substr(1))) == handlers.end())
        || (hvi = hi->second.find((*pRequest)->Verb)) == hi->second.end()
        || hvi->second.svcFct == nullptr
        )
    {
        code = 400;
        reason = "Bad request";
        json_spirit::mObject response;
        DevIOIEVTHttpRequest::initializeHttpJsonResponse(response, false, 400, "Bad request", "Unknown data collection");
        reply = response;
        return 0;
    }

    if (p != std::string::npos && !hvi->second.hasParameter && hvi->second.subtypes.empty())
    {
        code = 400;
        reason = "Bad request";
        json_spirit::mObject response;
        DevIOIEVTHttpRequest::initializeHttpJsonResponse(response, false, 400, "Bad request", "Unknown data collection");
        reply = response;
        return 0;
    }
    else if (p == std::string::npos && hvi->second.hasParameter && !hvi->second.parameterOptional)
    {
        code = 400;
        reason = "Bad request";
        json_spirit::mObject response;
        DevIOIEVTHttpRequest::initializeHttpJsonResponse(response, false, 400, "Bad request", "Missing object reference");
        reply = response;
        return 0;
    }

    if (p != std::string::npos)
        requestPath.erase(0, p);
    else
        requestPath = "";

    int limit = 0, offset = 0;
    for (auto& qs : queryStrings)
    {
        if (qs.find("limit=") == 0)
            limit = atoi(qs.substr(6).c_str());
        else if (qs.find("offset=") == 0)
            offset = atoi(qs.substr(7).c_str());
    }

    ServiceFct const svcFct = hvi->second.svcFct;
    return (DevIOIEVTHttpFileImportApi::fileImport().*svcFct)(requestPath, pRequest, limit, offset, code, reason, reply);
}

DWORD DevIOIEVTHttpFileImportApi::processHttpServer(LPVOID unused)
{
    using convert_type = std::codecvt_utf8<wchar_t>;
    std::wstring_convert<convert_type, wchar_t> converter;

    HTTP_REQUEST_ID requestId;
    HTTP_SET_NULL_ID(&requestId);

    do
    {
        DevIOIEVTHttpRequest::Ptr pRequest = std::make_shared<DevIOIEVTHttpRequest>();
        pRequest->zero();

        ULONG result = pRequest->receive(m_hReqQueue, requestId);
        if (result == NO_ERROR)
        {
            bool apikeyOk = false;
            bool apikeyPresent = false;
            for (int i = 0; i < (*pRequest)->Headers.UnknownHeaderCount; ++i)
            {
#pragma warning(push)
#pragma warning(disable: 26481)
                auto const& hdr = (*pRequest)->Headers.pUnknownHeaders[i];
                if (_strnicmp(hdr.pName, "X-DevIO-ApiKey", hdr.NameLength) == 0)
                {
                    apikeyPresent = true;
                    std::string apiKey(hdr.pRawValue, hdr.RawValueLength);

                    char key[256];
                    if (DevIOKitUnscrambleText64(DevIOIEVTInterface::global().apiKey().c_str(), key, 256) == DEVIO_OK)
                    {
                        if (strcmp(key, apiKey.c_str()) == 0)
                            apikeyOk = true;
                    }   
                    break;
                }
#pragma warning(pop)
            }

            std::string requestPath = converter.to_bytes((*pRequest)->CookedUrl.pAbsPath);

            std::vector<std::string> queryStrings;
            if (auto const p1 = requestPath.find('?'); p1 != std::string::npos)
            {
                std::string queryString = requestPath.substr(p1 + 1);
                while (!queryString.empty())
                {
                    std::string option;
                    if (auto const p2 = queryString.find('&'); p2 == std::string::npos)
                    {
                        option = queryString;
                        queryString = "";
                    }
                    else
                    {
                        option = queryString.substr(0, p2);
                        queryString.erase(0, p2 + 1);
                    }
                    queryStrings.push_back(option);
                }
                requestPath.erase(p1);
            }

            ServiceHandlers const* handlers = 0;
            bool error = false;
            bool swagger = false;
            std::string reply = "\r\n";
            std::string contentType;
            std::string reason;
            json_spirit::mValue response;
            if (requestPath == "/devio/fileimport/api/" || requestPath == "/devio/fileimport/api/v1/")
            {
                HTTP_RESPONSE resp;
                DevIOIEVTHttpRequest::initializeHttpResponse(resp, 301, "Moved permanently");
                DevIOIEVTHttpRequest::addKnownHeader(resp, HttpHeaderLocation, "/devio/fileimport/api/v1/swagger/");

                result = pRequest->sendResponse(m_hReqQueue, resp);
                goto error;
            }

            requestPath.erase(0, 21);
            if (requestPath.find("/v1/") == 0)
            {
                requestPath.erase(0, 3);
                if(DevIOIEVTInterface::global().apiCommand())
                    handlers = &v1Handlers;
                else
                    handlers = &v1HandlersImport;
            }
            else
                error = true;

            if (error)
            {
                json_spirit::mObject resp;
                DevIOIEVTHttpRequest::initializeHttpJsonResponse(resp, false, 400, "Bad request", "Unsupported API version");
                reply = json_spirit::write_string((const json_spirit::mValue&)resp);
                result = pRequest->sendResponse(m_hReqQueue, 400, "Bad request", 0, reply.c_str(), nullptr);
                goto error;
            }

            if (requestPath.find("/swagger/") == 0)
            {
                swagger = true;
                apikeyOk = true;
            }

            if (!apikeyOk && !apikeyPresent)
            {
                json_spirit::mObject resp;
                DevIOIEVTHttpRequest::initializeHttpJsonResponse(resp, false, 401, "Unauthorized", "API Key not provided");
                reply = json_spirit::write_string((const json_spirit::mValue&)resp);
                result = pRequest->sendResponse(m_hReqQueue, 401, "Unauthorized", 0, reply.c_str(), nullptr);
                goto error;
            }
            else if (!apikeyOk)
            {
                json_spirit::mObject resp;
                DevIOIEVTHttpRequest::initializeHttpJsonResponse(resp, false, 401, "Unauthorized", "API Key incorrect");
                reply = json_spirit::write_string((const json_spirit::mValue&)resp);
                result = pRequest->sendResponse(m_hReqQueue, 401, "Unauthorized", 0, reply.c_str(), nullptr);
                goto error;
            }

            int code;
            result = processRequest(*handlers, requestPath, queryStrings, pRequest, code, reason, response);

            if (response.type() == json_spirit::obj_type && response.get_obj().find("file_request") != response.get_obj().end())
            {
                auto& reponse_obj = response.get_obj();
                contentType = reponse_obj["mime_type"].get_str();
                reply = decode64(reponse_obj["data"].get_str());
                result = pRequest->sendResponse(m_hReqQueue, boost::numeric_cast<USHORT>(code),
                    reason.c_str(),
                    boost::numeric_cast<ULONG>(reply.length()),
                    reply.empty() ? nullptr : reply.c_str(),
                    contentType.empty() ? nullptr : contentType.c_str());
            }
            else if (!response.is_null())
            {
                reply = json_spirit::write_string((const json_spirit::mValue&)response);
                result = pRequest->sendResponse(m_hReqQueue, boost::numeric_cast<USHORT>(code),
                    reason.c_str(),
                    boost::numeric_cast<ULONG>(reply.length()),
                    reply.empty() ? nullptr : reply.c_str(),
                    contentType.empty() ? nullptr : contentType.c_str());
            }
            HTTP_SET_NULL_ID(&requestId);
        error:
            //
            // Reset the Request ID so that we pick up the next request.
            //
            HTTP_SET_NULL_ID(&requestId);
        }
        else if (ERROR_CONNECTION_INVALID == result &&
            !HTTP_IS_NULL_ID(&requestId))
        {
            // The TCP connection got torn down by the peer when we were
            // trying to pick up a request with more buffer. We'll just move
            // onto the next request.

            HTTP_SET_NULL_ID(&requestId);
        }
        else
        {
            break;
        }
    } while (!DevIOIEVTInterface::global().stopping());

    return 0;
}

bool DevIOIEVTHttpFileImportApi::startHttpServer()
{
    pFileImportApi = this;
  
    HTTPAPI_VERSION HttpApiVersion = HTTPAPI_VERSION_2;

    // Initialize HTTP Server APIs
    ULONG retCode = HttpInitialize(HttpApiVersion,
        HTTP_INITIALIZE_SERVER,
        nullptr);
    if (retCode != NO_ERROR)
        return false;

    // Create a server session
    HTTP_SERVER_SESSION_ID ssID = HTTP_NULL_ID;
    retCode = HttpCreateServerSession(HttpApiVersion,
        &ssID,
        0);
    if (retCode != NO_ERROR)
        return false;

    // Create a URL Group under the server session
    HTTP_URL_GROUP_ID urlGroupId = HTTP_NULL_ID;
    retCode = HttpCreateUrlGroup(ssID,
        &urlGroupId,
        0);
    if (retCode != NO_ERROR)
        return false;

    // Create/Open a request queue
    retCode = HttpCreateRequestQueue(HttpApiVersion,
        L"HttpFileImportApi",
        NULL,
        0,
        &m_hReqQueue);
    if (retCode != NO_ERROR)
        return false;

    HTTP_BINDING_INFO bindingProperty;
    bindingProperty.Flags.Present = 1;
    bindingProperty.RequestQueueHandle = m_hReqQueue;

    // Set/Modifie property on the URL Group.
    retCode = HttpSetUrlGroupProperty(urlGroupId,
        HttpServerBindingProperty,
        &bindingProperty,
        sizeof(bindingProperty));
    if (retCode != NO_ERROR)
        return false;

    HTTP_TIMEOUT_LIMIT_INFO CGTimeout;
    ZeroMemory(&CGTimeout, sizeof(HTTP_TIMEOUT_LIMIT_INFO));

    CGTimeout.Flags.Present = 1;
    CGTimeout.EntityBody = 50;

    retCode = HttpSetUrlGroupProperty(urlGroupId,
        HttpServerTimeoutsProperty,
        &CGTimeout,
        sizeof(HTTP_TIMEOUT_LIMIT_INFO));
    if (retCode != NO_ERROR)
        return false;

    std::stringstream port;
    if (DevIOIEVTInterface::global().port() == 0 && DevIOIEVTInterface::global().http())
        port << 80;
    else if (DevIOIEVTInterface::global().port() == 0 && DevIOIEVTInterface::global().https())
        port << 443;
    else
        port << DevIOIEVTInterface::global().port();

    std::string listenerUrl = DevIOIEVTInterface::global().listenUrl();
    if (listenerUrl.empty())
    {
        listenerUrl = DevIOIEVTInterface::global().http() ? "http://+:" : "https://+:";
        listenerUrl += port.str().c_str();
    }

    listenerUrl += "/devio/fileimport/api/v1";
    std::wstring wsUrl = std::wstring(listenerUrl.begin(), listenerUrl.end());
    retCode = HttpAddUrlToUrlGroup(urlGroupId,
        wsUrl.c_str(),
        0,
        0);
    if (retCode != NO_ERROR)
    {
        DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Monitoring folder failed %s -> %ul %s")
            % listenerUrl.c_str() % retCode % reason(retCode);
        return false;
    }

    DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Monitoring folder %s")
        % listenerUrl.c_str();

    std::shared_ptr<DevIO::kit::Thread> thread = std::make_shared<DevIO::kit::Thread>();
    thread->start(this, &DevIOIEVTHttpFileImportApi::processHttpServer);
    m_threadPool.push_back(thread);
    return true;
}

void DevIOIEVTHttpFileImportApi::httpTimeoutResponse(HTTP_REQUEST_ID id, bool cmd)
{
   ScopedLock sl(m_requestMutex);

    auto i = m_httpRequestMap.find(id);
    if (i == m_httpRequestMap.end())
        return;

    std::string reply;
    int code = 400;
    std::string reason = "Bad request";
    if (cmd)
    {
        code = 404;
        reason = "No new commands";
    }

    DevIOIEVTHttpRequest::initializeHttpJsonResponse(reply, false, code, reason.c_str(), "Request timeout");
    i->second->sendResponse(m_hReqQueue, code,
        reason.c_str(),
        boost::numeric_cast<ULONG>(reply.length()),
        reply.empty() ? nullptr : reply.c_str(),
        nullptr);

    m_httpRequestMap.erase(id);
}

void DevIOIEVTHttpFileImportApi::httpResponse(HTTP_REQUEST_ID id, int code, const std::string& reason, const std::string& reply)
{
    try
    {
        DevIOIEVTHttpRequest::Ptr pRequest;
        {
            ScopedLock sl(m_requestMutex);

            auto i = m_httpRequestMap.find(id);
            if (i == m_httpRequestMap.end())
                return;

            pRequest = i->second;
            pRequest->stopTimer();
            m_httpRequestMap.erase(id);
        }

        json_spirit::mObject resp;
        DevIOIEVTHttpRequest::initializeHttpJsonResponse(resp, false, code, reason.c_str(), reply.c_str());
        std::string response = json_spirit::write_string((const json_spirit::mValue&)resp);
    
        pRequest->sendResponse(m_hReqQueue, boost::numeric_cast<USHORT>(code),
            reason.c_str(),
            boost::numeric_cast<ULONG>(response.length()),
            response.empty() ? nullptr : response.c_str(),
            nullptr);
    }
    catch (std::bad_alloc const& exc)
    {
        DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n httpResponse : bad_alloc exception %s")
            % (char*)exc.what();
        throw;
    }
    catch (std::exception const& exc)
    {
        DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n httpResponse : exception %s")
            % (char*)exc.what();
        return;
    }
}

void DevIOIEVTHttpFileImportApi::httpGetResponse(HTTP_REQUEST_ID id, int code, const std::string& reason, const std::string& response)
{
    try
    {
        DevIOIEVTHttpRequest::Ptr pRequest;
        {
            ScopedLock sl(m_requestMutex);

            auto i = m_httpRequestMap.find(id);
            if (i == m_httpRequestMap.end())
                return;

            pRequest = i->second;
            pRequest->stopTimer();
            m_httpRequestMap.erase(id);
        }

        pRequest->sendResponse(m_hReqQueue, boost::numeric_cast<USHORT>(code),
            reason.c_str(),
            boost::numeric_cast<ULONG>(response.length()),
            response.empty() ? nullptr : response.c_str(),
            nullptr);
    }
    catch (std::bad_alloc const& exc)
    {
        DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n httpResponse : bad_alloc exception %s")
            % (char*)exc.what();
        throw;
    }
    catch (std::exception const& exc)
    {
        DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n httpResponse : exception %s")
            % (char*)exc.what();
        return;
    }
}

std::string DevIOIEVTHttpFileImportApi::reason(ULONG code)
{
    std::string error;
    if (code == ERROR_INVALID_PARAMETER)
        error = "The application does not have permission to add URL(ERROR_INVALID_PARAMETER).";
    else if (code == ERROR_ACCESS_DENIED)
        error = "The calling process does not have permission to register the URL(ERROR_ACCESS_DENIED).";
    else if (code == ERROR_ALREADY_EXISTS)
        error = "The specified URL conflicts with an existing registration(ERROR_ALREADY_EXISTS).";
    else if(code == ERROR_INVALID_NETNAME)
        error = "The format of the specified network name is invalid(ERROR_INVALID_NETNAME).";

    return error;
}
}}