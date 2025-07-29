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
#pragma warning(disable: 4275 4503 4251 26495)

#include "DevIOIEVTinterface.h"
#include <DevIOKitTrace.h>

#include <boost/numeric/conversion/cast.hpp>

namespace DevIO { namespace IEVT {

DevIOIEVTHttpRequest::DevIOIEVTHttpRequest(size_t s)
	: m_requestDataSize(s)
	, m_requestData(std::make_unique<BYTE[]>(s))
    , m_cmd(false)
{
}

void DevIOIEVTHttpRequest::startTimer(unsigned long delay)
{
	if (!m_timer)
		m_timer = std::make_unique<DevIOTimer>(this, &DevIOIEVTHttpRequest::timerTimeout);

	m_timer->start(delay * 1000UL);
}

void DevIOIEVTHttpRequest::stopTimer() noexcept
{
	m_timer.reset();
}

void DevIOIEVTHttpRequest::timerTimeout(const DevIOTimerEvent& event)
{
    DevIOIEVTHttpFileImportApi::fileImport().httpTimeoutResponse((*this)->RequestId, m_cmd);
}

void DevIOIEVTHttpRequest::httpCpmmands(bool cmd)
{
    m_cmd = true;
}

std::string DevIOIEVTHttpRequest::contentType()
{
    PHTTP_REQUEST const pRequest = (PHTTP_REQUEST)m_requestData.get();
    if (pRequest->Headers.KnownHeaders[HttpHeaderContentType].RawValueLength != 0)
    {
        auto p = pRequest->Headers.KnownHeaders[HttpHeaderContentType];
        return std::string(p.pRawValue);
    }

    return std::string();
}

ULONG DevIOIEVTHttpRequest::receive(HANDLE hReqQueue, HTTP_REQUEST_ID requestId, ULONG flags)
{
	DWORD bytesRead = 0;
	while (true)
	{
		ULONG const rc = HttpReceiveHttpRequest(hReqQueue, requestId, flags, (PHTTP_REQUEST)m_requestData.get(), m_requestDataSize, &bytesRead, nullptr);
        if (rc == ERROR_MORE_DATA)
		{
			m_requestDataSize = bytesRead;
			m_requestData = std::make_unique<BYTE[]>(bytesRead);
			zero();
		}
		else
			return rc;
	}
}

std::string DevIOIEVTHttpRequest::getBody(HANDLE hReqQueue)
{
    std::string data;
    PHTTP_REQUEST const pRequest = (PHTTP_REQUEST)m_requestData.get();
    if (pRequest->Flags & HTTP_REQUEST_FLAG_MORE_ENTITY_BODY_EXISTS)
    {
        ULONG bytesRead = 0;
        constexpr ULONG entityBufferLength = 2048;
        std::vector<char> pEntityBuffer(entityBufferLength);

        for (;;)
        {
            DWORD const result = HttpReceiveRequestEntityBody(hReqQueue, pRequest->RequestId, 0, pEntityBuffer.data(), entityBufferLength, &bytesRead, nullptr);
            if (result != NO_ERROR && result != ERROR_HANDLE_EOF)
                return std::string();

            data += std::string(pEntityBuffer.data(), bytesRead);
            if (result == ERROR_HANDLE_EOF)
                break;
        }
    }

    if (data.empty())
        return std::string();

    return data;
}

DWORD DevIOIEVTHttpRequest::sendResponse(HANDLE hReqQueue, USHORT StatusCode, PCSTR pReason, ULONG entitySize, PCSTR pEntityString, PCSTR pContentType)
{
    HTTP_RESPONSE   response;
    PHTTP_REQUEST const pRequest = (PHTTP_REQUEST)m_requestData.get();

    RtlZeroMemory(&response, sizeof response);
    response.StatusCode = StatusCode;
    response.pReason = pReason;
    response.ReasonLength = (USHORT)strlen(pReason);
    if (pContentType == nullptr)
    {
        std::string_view ct{ "application/json" };
        response.Headers.KnownHeaders[HttpHeaderContentType].pRawValue = ct.data();
        response.Headers.KnownHeaders[HttpHeaderContentType].RawValueLength = (USHORT)ct.length();
    }
    else
    {
        response.Headers.KnownHeaders[HttpHeaderContentType].pRawValue = pContentType;
        response.Headers.KnownHeaders[HttpHeaderContentType].RawValueLength = (USHORT)strlen(pContentType);
    }

    return sendResponse(hReqQueue, response, entitySize, pEntityString);
}

DWORD DevIOIEVTHttpRequest::sendResponse(HANDLE hReqQueue, HTTP_RESPONSE& response, ULONG entitySize, PCSTR pEntityString)
{
    HTTP_DATA_CHUNK dataChunk;
    PHTTP_REQUEST const pRequest = (PHTTP_REQUEST)m_requestData.get();

    if (pEntityString)
    {
        dataChunk.DataChunkType = HttpDataChunkFromMemory;
        dataChunk.FromMemory.pBuffer = (PSTR)pEntityString;
        dataChunk.FromMemory.BufferLength = entitySize == 0 ? (ULONG)strlen(pEntityString) : entitySize;

        response.EntityChunkCount = 1;
        response.pEntityChunks = &dataChunk;
    }

    DWORD bytesSent;
    return HttpSendHttpResponse(hReqQueue, pRequest->RequestId, 0, &response, nullptr, &bytesSent, nullptr, 0, nullptr, nullptr);
}

void DevIOIEVTHttpRequest::initializeHttpResponse(HTTP_RESPONSE& resp, USHORT status, const char* reason)
{
    RtlZeroMemory(&resp, sizeof(resp));
    resp.StatusCode = status;
    resp.pReason = reason;
    resp.ReasonLength = boost::numeric_cast<USHORT>(strlen(reason));
}

void DevIOIEVTHttpRequest::initializeHttpJsonError(json_spirit::mObject& error, USHORT code, const char* name, const char* message)
{
    error["code"] = code;
    error["reason"] = name;
    error["message"] = message;
}

void DevIOIEVTHttpRequest::initializeHttpJsonResponse(std::string& reply, bool failed, USHORT code, const char* name, const char* message)
{
    json_spirit::mObject response;
    initializeHttpJsonResponse(response, failed, code, name, message);
    reply = json_spirit::write_string((const json_spirit::mValue&)response);
}

void DevIOIEVTHttpRequest::initializeHttpJsonResponse(json_spirit::mValue& response, bool failed, USHORT code, const char* name, const char* message)
{
    json_spirit::mObject obj;
    initializeHttpJsonResponse(obj, failed, code, name, message);
    response = obj;
}

void DevIOIEVTHttpRequest::initializeHttpJsonResponse(json_spirit::mObject& response, bool failed, USHORT code, const char* name, const char* message)
{
    initializeHttpJsonError(response, code, name, message);
}

void DevIOIEVTHttpRequest::addKnownHeader(HTTP_RESPONSE& response, HTTP_HEADER_ID headerId, const char* rawValue)
{
    response.Headers.KnownHeaders[headerId].pRawValue = rawValue;
    response.Headers.KnownHeaders[headerId].RawValueLength = boost::numeric_cast<USHORT>(strlen(rawValue));
}

}}