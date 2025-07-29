//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2023					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
#pragma warning( disable : 4275 4786 4503 6387)
#endif

#include "BACnetIE/interface.h"
#include "BACnetIE/Socket.h"
#include "BACnetIE/Error.h"
#include "BACnetIE/Logger.h"
#include "BACnetIE/EventChannelSC.h"
#include "BACnetIE/EventTimerChannelSC.h"
#include "BACnetIE/EventRequestChannelSC.h"
#include "BACnetIE/ScPdu.h"
#include <intsafe.h>

namespace DevIO { namespace BACnetIE {

//-----------------------------------------------------------------------------
// class ChannelSC

ChannelSC::ChannelSC(Address urlAddressP, Address urlAddressF)
	: m_urlAddressP(urlAddressP)
	, m_urlAddressF(urlAddressF)
	, m_stopping(false)
	, m_hWebSocketHandle(NULL)
	, m_connected(false)
	, m_timer(0)
	, m_reconnexionRetryCount(0)
	, m_bacnetPacketCount(0)
{
}

ChannelSC::~ChannelSC()
{
	stopTimer();
}

void ChannelSC::getCertificateInfo(PCCERT_CONTEXT pCertContext, CertificateInfo& certInfo)
{
	certInfo.pOidInfo = CryptFindOIDInfo(
		CRYPT_OID_INFO_OID_KEY,
		(void*)pCertContext->pCertInfo->SubjectPublicKeyInfo.Algorithm.pszObjId,
		CRYPT_PUBKEY_ALG_OID_GROUP_ID);
	if (certInfo.pOidInfo != NULL)
	{
		std::wstring ws(certInfo.pOidInfo->pwszName);
		certInfo.algorithm = std::string(ws.begin(), ws.end());
	}

	certInfo.publicKeyLength = CertGetPublicKeyLength(X509_ASN_ENCODING | PKCS_7_ASN_ENCODING, &pCertContext->pCertInfo->SubjectPublicKeyInfo);
}

std::string ChannelSC::getCertificateName(CERT_NAME_BLOB name, DWORD strType)
{
	DWORD len = CertNameToStr(X509_ASN_ENCODING,
		&name,
		strType,
		NULL,
		0);
	if (len <= 1)
		return "";

	std::auto_ptr<CHAR> pszSubject(new CHAR[len]);
	len = CertNameToStr(X509_ASN_ENCODING,
		&name,
		strType,
		pszSubject.get(),
		len);
	if (len <= 1)
		return "";

	return std::string(pszSubject.get());
}

std::string ChannelSC::getCertificateDate(FILETIME ftime)
{
	SYSTEMTIME st;
	::FileTimeToSystemTime(&ftime, &st);

	std::ostringstream iso;
	//const auto w2 = std::setw(2);
	iso << std::setfill('0') << std::setw(4) << st.wYear
		<< '-' << std::setw(2) << st.wMonth
		<< '-' << std::setw(2) << st.wDay
		<< 'T' << std::setw(2) << st.wHour
		<< ':' << std::setw(2) << st.wMinute
		<< ':' << std::setw(2) << st.wSecond
		<< '.' << std::setw(3) << st.wMilliseconds << 'Z';
	return iso.str();
}

void ChannelSC::certificateDbgInformations(PCCERT_CONTEXT pCertContext, bool remote)
{
	CertificateInfo certInfo;
	getCertificateInfo(pCertContext, certInfo);

	LoggerDataLinkLayer(DEVIO_SCR_BLACK, "\n ChannelSC(%s, wss://%s): %s:") % (m_bsc.isHub ? "HUB" : "DIRECT") % m_urlEndpoint % (remote ? "Remote certificate" : "Local certificate");
	LoggerDataLinkLayer(DEVIO_SCR_GREEN, "\n ChannelSC(%s, wss://%s): Subject: %s") % (m_bsc.isHub ? "HUB" : "DIRECT") % m_urlEndpoint % getCertificateName(pCertContext->pCertInfo->Subject);
	LoggerDataLinkLayer(DEVIO_SCR_GREEN, "\n ChannelSC(%s, wss://%s): Issuer: %s") % (m_bsc.isHub ? "HUB" : "DIRECT") % m_urlEndpoint % getCertificateName(pCertContext->pCertInfo->Issuer);
	LoggerDataLinkLayer(DEVIO_SCR_GREEN, "\n ChannelSC(%s, wss://%s): Start date: %s UTC") % (m_bsc.isHub ? "HUB" : "DIRECT") % m_urlEndpoint % getCertificateDate(pCertContext->pCertInfo->NotBefore);
	LoggerDataLinkLayer(DEVIO_SCR_GREEN, "\n ChannelSC(%s, wss://%s): Expire date: %s UTC") % (m_bsc.isHub ? "HUB" : "DIRECT") % m_urlEndpoint % getCertificateDate(pCertContext->pCertInfo->NotAfter);
	LoggerDataLinkLayer(DEVIO_SCR_GREEN, "\n ChannelSC(%s, wss://%s): Public key: %s (%d Bits)\n") % (m_bsc.isHub ? "HUB" : "DIRECT") % m_urlEndpoint % certInfo.algorithm% certInfo.publicKeyLength;
}

void ChannelSC::replaceAll(std::string& str, const std::string& from, const std::string& to)
{
	if (from.empty())
		return;
	size_t start_pos = 0;
	while ((start_pos = str.find(from, start_pos)) != std::string::npos)
	{
		str.replace(start_pos, from.length(), to);
		start_pos += to.length();
	}
}

void ChannelSC::webSocketConnect(const std::string& requester, bool hub)
{
	m_bsc = BACSCNode(
		Interface::global().maxBvlcLength(),
		Interface::global().maxNpduLength(),
		Interface::global().uuid(),
		Interface::global().vmac(),
		hub);

	m_urlEndpoint = m_urlAddressP.urlEndpoint;
	LoggerDataLinkLayer(DEVIO_SCR_BLACK, "\n ChannelSC(%s, wss://%s): %s")
		% (m_bsc.isHub ? "HUB" : "DIRECT")
		% m_urlAddressP.urlEndpoint
		% (m_bsc.isHub ? "Attempting to connect to primary hub" : "Attempting to connect to direct connection endpoint");

	if (!WebSocketHandshake(m_urlAddressP))
	{
		LoggerDataLinkLayer(DEVIO_SCR_RED, "\n ChannelSC(%s, wss://%s): %s")
			% (m_bsc.isHub ? "HUB" : "DIRECT")
			% m_urlAddressP.urlEndpoint
			% (m_bsc.isHub ? "Failed to connect to primary hub" : "Failed to connect to direct connection endpoint");

		if (m_urlAddressF.urlEndpoint.empty())
		{
			if (requester.empty() && m_bsc.isHub) startTimer(Interface::global().reconnexionDelay());
			return;
		}

		m_urlEndpoint = m_urlAddressF.urlEndpoint;
		LoggerDataLinkLayer(DEVIO_SCR_BLACK, "\n ChannelSC(%s, wss://%s): Attempting to connect to failover hub")
			% (m_bsc.isHub ? "HUB" : "DIRECT")
			% m_urlAddressP.urlEndpoint;
		   
		if (!WebSocketHandshake(m_urlAddressF))
		{
			LoggerDataLinkLayer(DEVIO_SCR_RED, "\n ChannelSC(%s, wss://%s): Failed to connect to failover hub")
				% (m_bsc.isHub ? "HUB" : "DIRECT")
				% m_urlAddressP.urlEndpoint;
			if(requester.empty() && m_bsc.isHub) startTimer(Interface::global().reconnexionDelay());
			return;
		}
	}

	stopTimer();
	// In addition to the hub connections, BACnet/SC node implementations can optionally
	// support initiating direct connections, or accepting direct connections, or both (between BACnet/SC nodes).
	// BACnet/SC nodes supporting direct connections are required to implement the BACnet/SC node switch function.
	if(!requester.empty())
	{
		ScopedLock sl(m_requesterMutex);

		m_requesterMap.insert(std::make_pair(m_urlEndpoint, requester));
	}

	if (!bacnetSCconnect()) return;
	m_receiveThread.start(this, &ChannelSC::receiveProcessing);
}

bool ChannelSC::bacnetSCconnect()
{ 
	//
	// Send a BACnet/SC connection request
	//
	unsigned short messageId = m_bsc.messageId;
	std::string connectionPdu = connectionRequestPdu();
	LoggerDataLinkLayer(DEVIO_SCR_BLACK, "\n ChannelSC(%s, wss://%s): Sending connection request originating VMAC %s\n Message ID %d\n MAX BVLC %d MAX NPDU %d\n%s")
		% (m_bsc.isHub ? "HUB" : "DIRECT")
		% m_urlEndpoint
		% Address::adrToText(m_bsc.vmac)
		% messageId // The message identifier
		% m_bsc.maxBvlc
		% m_bsc.maxNpdu
		% DevIO::kit::dump(connectionPdu, "   ");

   DWORD fStatus = WinHttpWebSocketSend(m_hWebSocketHandle,
		WINHTTP_WEB_SOCKET_BINARY_MESSAGE_BUFFER_TYPE,
		(PVOID)connectionPdu.c_str(),
		(DWORD)connectionPdu.length());

	if (fStatus != ERROR_SUCCESS)
	{
		DWORD dwError = GetLastError();
		LoggerDataLinkLayer(DEVIO_SCR_RED, "\n ChannelSC(%s, wss://%s): BACnet/SC connection request failed - 0x%x %s\n")
			% (m_bsc.isHub ? "HUB" : "DIRECT")
			% m_urlEndpoint
			% dwError % getLastErrorAsString(dwError);
		return false;
	}

	return true;
}

bool ChannelSC::bacnetSCAddressResolution(const std::string& requester, const std::string& destVMAC)
{
	//
	// Send a BACnet/SC address resolution
	//
	unsigned short messageId = m_bsc.messageId;
	std::string connectionPdu = addressResolutionPdu(destVMAC);
	LoggerDataLinkLayer(DEVIO_SCR_BLACK, "\n ChannelSC(%s, wss://%s): Sending address resolution request Destination VMAC %s\n Message ID %d\n %s")
		% (m_bsc.isHub ? "HUB" : "DIRECT")
		% m_urlEndpoint
		% Address::adrToText(destVMAC)
		% messageId // The message identifier
		% DevIO::kit::dump(connectionPdu, "   ");

	DWORD fStatus = WinHttpWebSocketSend(m_hWebSocketHandle,
		WINHTTP_WEB_SOCKET_BINARY_MESSAGE_BUFFER_TYPE,
		(PVOID)connectionPdu.c_str(),
		(DWORD)connectionPdu.length());

	if (fStatus != ERROR_SUCCESS)
	{
		DWORD dwError = GetLastError();
		LoggerDataLinkLayer(DEVIO_SCR_RED, "\n ChannelSC(%s, wss://%s): BACnet/SC address resolution failed - 0x%x %s\n")
			% (m_bsc.isHub ? "HUB" : "DIRECT")
			% m_urlEndpoint
			% dwError% getLastErrorAsString(dwError);
		return false;
	}

	ScopedLock sl(m_requesterMutex);

	m_requesterMap.insert(std::make_pair(destVMAC, requester));
	return true;
}

void ChannelSC::websocketClose()
{
	m_stopping = true;
	stopTimer();
	LoggerDataLinkLayer(DEVIO_SCR_BLACK, "\n ChannelSC(%s, wss://%s): Start WEB SOCKET CLOSE")
		% (m_bsc.isHub ? "HUB" : "DIRECT")
		% m_urlEndpoint;

	DWORD dwError = ERROR_SUCCESS;
	//
	// Send a BACnet/SC disconnect request
	//
	unsigned short messageId = m_bsc.messageId;
	std::string disconnectPdu = disconnectRequestPdu();
	LoggerDataLinkLayer(DEVIO_SCR_BLACK, "\n ChannelSC(%s, wss://%s): Sending disconnect request originating VMAC %s\n Message ID %d\n%s")
		% (m_bsc.isHub ? "HUB" : "DIRECT")
		% m_urlEndpoint
		% Address::adrToText(m_bsc.vmac)
		% messageId // The message identifier
		% DevIO::kit::dump(disconnectPdu, "   ");

	dwError = WinHttpWebSocketSend(m_hWebSocketHandle,
		WINHTTP_WEB_SOCKET_BINARY_MESSAGE_BUFFER_TYPE,
		(PVOID)std::wstring(disconnectPdu.begin(), disconnectPdu.end()).c_str(),
		(DWORD)disconnectPdu.length());

	if (dwError != ERROR_SUCCESS)
	{
		DWORD dwError = GetLastError();
		LoggerDataLinkLayer(DEVIO_SCR_RED, "\n ChannelSC(%s, wss://%s): Disconnect request failed - 0x%x %s\n")
			% (m_bsc.isHub ? "HUB" : "DIRECT")
			% m_urlEndpoint
			% dwError % getLastErrorAsString(dwError);
	}

	dwError = WinHttpWebSocketClose(m_hWebSocketHandle,
		WINHTTP_WEB_SOCKET_SUCCESS_CLOSE_STATUS,
		NULL,
		0);
	if (dwError != ERROR_SUCCESS)
	{
		dwError = GetLastError();
		LoggerDataLinkLayer(DEVIO_SCR_RED, "\n ChannelSC(%s, wss://%s): WinHttpWebSocketClose failed - 0x%x %s\n")
			% (m_bsc.isHub ? "HUB" : "DIRECT")
			% m_urlEndpoint
			% dwError% getLastErrorAsString(dwError);
	}

	if (dwError == ERROR_SUCCESS)
	{
		// Check close status returned by the HUB (NormalClosure	1000)
		USHORT usStatus = 0;
		DWORD dwCloseReasonLength = 0;
		BYTE rgbCloseReasonBuffer[123];
		dwError = WinHttpWebSocketQueryCloseStatus(m_hWebSocketHandle,
			&usStatus,
			rgbCloseReasonBuffer,
			ARRAYSIZE(rgbCloseReasonBuffer),
			&dwCloseReasonLength);
		if (dwError == ERROR_SUCCESS)
		{
			std::string status(reinterpret_cast<const char*>(rgbCloseReasonBuffer), dwCloseReasonLength);
			LoggerDataLinkLayer(DEVIO_SCR_BLACK, "\n ChannelSC(%s, wss://%s): WinHttpWebSocketQueryCloseStatus %d\n%s")
				% (m_bsc.isHub ? "HUB" : "DIRECT")
				% m_urlEndpoint
				% (int)usStatus
				% status;
		}
	}

	if (m_hWebSocketHandle != NULL)
	{
		WinHttpCloseHandle(m_hWebSocketHandle);
		m_hWebSocketHandle = NULL;
	}

	m_receiveThread.wait();
	m_stopping = false;
	m_connected = false;

	LoggerDataLinkLayer(DEVIO_SCR_BLACK, "\n ChannelSC(%s, wss://%s): End WEB SOCKET CLOSE")
		% (m_bsc.isHub ? "HUB" : "DIRECT")
		% m_urlEndpoint;
}

void CALLBACK ChannelSC::WinHttpStatusCB(HINTERNET hInternet, DWORD_PTR dwContext, DWORD dwInternetStatus,
	LPVOID lpvStatusInformation, DWORD dwStatusInformationLength)
{
	switch (dwInternetStatus)
	{
	case WINHTTP_CALLBACK_STATUS_SECURE_FAILURE:
		if (lpvStatusInformation && dwStatusInformationLength == sizeof(ULONG))
		{
			std::string statusDescription;
			switch (*(PULONG)lpvStatusInformation) 
			{
			case WINHTTP_CALLBACK_STATUS_FLAG_CERT_REV_FAILED:
				statusDescription = "CERT_REV_FAILED";
				break;
			case WINHTTP_CALLBACK_STATUS_FLAG_INVALID_CERT:
				statusDescription = "INVALID_CERT";
				break;
			case WINHTTP_CALLBACK_STATUS_FLAG_CERT_REVOKED:
				statusDescription = "CERT_REVOKED";
				break;
			case WINHTTP_CALLBACK_STATUS_FLAG_INVALID_CA:
				statusDescription = "INVALID_CA";
				break;
			case WINHTTP_CALLBACK_STATUS_FLAG_CERT_CN_INVALID:
				statusDescription = "CERT_CN_INVALID";
				break;
			case WINHTTP_CALLBACK_STATUS_FLAG_CERT_DATE_INVALID:
				statusDescription = "CERT_DATE_INVALID";
				break;
			case WINHTTP_CALLBACK_STATUS_FLAG_SECURITY_CHANNEL_ERROR:
				statusDescription = "SECURITY_CHANNEL_ERROR";
				break;
			default:
				break;
			}
			LoggerDataLinkLayer(DEVIO_SCR_RED, "\n SECURE FAILURE(%s)\n")
				% statusDescription;
		}
		break;
	case WINHTTP_CALLBACK_STATUS_CONNECTED_TO_SERVER:
		break;
	case WINHTTP_CALLBACK_STATUS_CONNECTION_CLOSED:
		break;
	case WINHTTP_CALLBACK_STATUS_HANDLE_CLOSING:
		break;
	default:
		break;
	}
}

std::vector<BYTE> to_bytes(std::string const& s)
{
	std::vector<BYTE> bytes;
	bytes.reserve(std::size(s));

	std::transform(std::begin(s), std::end(s), std::back_inserter(bytes), [](char c) {
		return BYTE(c);
		});

	return bytes;
}

bool ChannelSC::WebSocketHandshake(Address urlAddress)
{
	DWORD dwError = ERROR_SUCCESS;
	HINTERNET hConnectionHandle = NULL;
	HINTERNET hRequestHandle = NULL;

	HINTERNET hSessionHandle = WinHttpOpen(std::wstring(m_urlEndpoint.begin(), m_urlEndpoint.end()).c_str(),
			WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
			WINHTTP_NO_PROXY_NAME,
			WINHTTP_NO_PROXY_BYPASS,
			0);
	if (hSessionHandle == NULL)
	{
		dwError = GetLastError();
		LoggerDataLinkLayer(DEVIO_SCR_RED, "\n ChannelSC(%s, wss://%s): WinHttpOpen failed - 0x%x %s\n")
			% (m_bsc.isHub ? "HUB" : "DIRECT")
			% m_urlEndpoint
			% dwError % getLastErrorAsString(dwError);
		goto quit;
	}

	if (!Interface::global().defaultSecureProtocols())
	{
		DWORD secureProtocols = WINHTTP_FLAG_SECURE_PROTOCOL_TLS1_3;
		BOOL fStatus = WinHttpSetOption(hSessionHandle,
			WINHTTP_OPTION_SECURE_PROTOCOLS,
			&secureProtocols,
			sizeof(secureProtocols));
		if (!fStatus)
		{
			dwError = GetLastError();
			LoggerDataLinkLayer(DEVIO_SCR_RED, "\n ChannelSC(%s, wss://%s): WinHttpSetOption WINHTTP_OPTION_SECURE_PROTOCOLS failed - 0x%x %s\n")
				% (m_bsc.isHub ? "HUB" : "DIRECT")
				% m_urlEndpoint
				% dwError% getLastErrorAsString(dwError);
			goto quit;
		}
	}

	WinHttpSetStatusCallback(hSessionHandle, WinHttpStatusCB, WINHTTP_CALLBACK_FLAG_ALL_NOTIFICATIONS, 0);
	hConnectionHandle = WinHttpConnect(hSessionHandle,
		std::wstring(urlAddress.bscIP.begin(), urlAddress.bscIP.end()).c_str(),
		urlAddress.bscPort,
		0);
	if (hConnectionHandle == NULL)
	{
		dwError = GetLastError();
		LoggerDataLinkLayer(DEVIO_SCR_RED, "\n ChannelSC(%s, wss://%s): WinHttpConnect failed - 0x%x %s\n")
			% (m_bsc.isHub ? "HUB" : "DIRECT")
			% m_urlEndpoint
			% dwError % getLastErrorAsString(dwError);
		goto quit;
	}

	hRequestHandle = WinHttpOpenRequest(hConnectionHandle,
		L"GET",
		std::wstring(urlAddress.bscPath.begin(), urlAddress.bscPath.end()).c_str(),
		NULL,
		WINHTTP_NO_REFERER,
		WINHTTP_DEFAULT_ACCEPT_TYPES,
		WINHTTP_FLAG_SECURE);
	if (hRequestHandle == NULL)
	{
		dwError = GetLastError();
		LoggerDataLinkLayer(DEVIO_SCR_RED, "\n ChannelSC(%s, wss://%s): WinHttpOpenRequest failed - 0x%x %s\n")
			% (m_bsc.isHub ? "HUB" : "DIRECT")
			% m_urlEndpoint
			% dwError % getLastErrorAsString(dwError);
		goto quit;
	}

	DWORD dwFlags = 0;
	if (urlAddress.acceptUntrusted)
	{
		// Allows an invalid certificate authority
		dwFlags = SECURITY_FLAG_IGNORE_UNKNOWN_CA;
		// Allows an invalid common name in a certificate
		dwFlags |= SECURITY_FLAG_IGNORE_CERT_CN_INVALID;
	}

	BOOL fStatus = WinHttpSetOption(hRequestHandle,
		WINHTTP_OPTION_SECURITY_FLAGS,
		&dwFlags,
		sizeof(dwFlags));
	if (!fStatus)
	{
		dwError = GetLastError();
		LoggerDataLinkLayer(DEVIO_SCR_RED, "\n ChannelSC(%s, wss://%s): WinHttpSetOption WINHTTP_OPTION_SECURITY_FLAGS failed - 0x%x %s\n")
			% (m_bsc.isHub ? "HUB" : "DIRECT")
			% m_urlEndpoint
			% dwError % getLastErrorAsString(dwError);
		goto quit;
	}

	//
	// Request protocol upgrade from http to websocket.
	//

	fStatus = WinHttpSetOption(hRequestHandle,
		WINHTTP_OPTION_UPGRADE_TO_WEB_SOCKET,
		NULL,
		0);
	if (!fStatus)
	{
		dwError = GetLastError();
		LoggerDataLinkLayer(DEVIO_SCR_RED, "\n ChannelSC(%s, wss://%s): WinHttpSetOption WINHTTP_OPTION_UPGRADE_TO_WEB_SOCKET failed - 0x%x %s\n")
			% (m_bsc.isHub ? "HUB" : "DIRECT")
			% m_urlEndpoint
			% dwError % getLastErrorAsString(dwError);
		goto quit;
	}

	// WebSockets secured by TLS with mutual authentication.
	HCERTSTORE hCertStore = CertOpenStore(CERT_STORE_PROV_SYSTEM,
		0,	//Only applicable when the CERT_STORE_PROV_MSG, CERT_STORE_PROV_PKCS7, or CERT_STORE_PROV_FILENAME provider type is specified.
		0,
		urlAddress.currentUser ? CERT_SYSTEM_STORE_CURRENT_USER : CERT_SYSTEM_STORE_LOCAL_MACHINE,
		L"MY");
	if (!hCertStore)
	{
		dwError = GetLastError();
		LoggerDataLinkLayer(DEVIO_SCR_RED, "\n ChannelSC(%s, wss://%s): OpenCertificateStore(CertOpenStore) failed - 0x%x %s\n")
			% (m_bsc.isHub ? "HUB" : "DIRECT")
			% m_urlEndpoint
			% dwError % getLastErrorAsString(dwError);
		goto quit;
	}

	// find certificate context in a certificate store
	PCCERT_CONTEXT pCertContext = NULL;
	pCertContext = CertFindCertificateInStore(hCertStore,
		X509_ASN_ENCODING | PKCS_7_ASN_ENCODING,
		0,
		CERT_FIND_SUBJECT_STR_A,
		(PVOID)urlAddress.certName.c_str(),
		NULL); // the last CERT_CONTEXT structure returned by this function
	if (pCertContext == NULL)
	{
		dwError = GetLastError();
		LoggerDataLinkLayer(DEVIO_SCR_RED, "\n ChannelSC(%s, wss://%s): findCertificate(CertFindCertificateInStore) failed - 0x%x %s\n")
			% (m_bsc.isHub ? "HUB" : "DIRECT")
			% m_urlEndpoint
			% dwError % getLastErrorAsString(dwError);
		CertFreeCertificateContext(pCertContext);
		goto quit;
	}

	// ERROR_WINHTTP_CLIENT_AUTH_CERT_NEEDED - 12044
	// when the server requests client authentication.
	fStatus = WinHttpSetOption(hRequestHandle,
		WINHTTP_OPTION_CLIENT_CERT_CONTEXT,
		(LPVOID)pCertContext,
		sizeof(CERT_CONTEXT));
	if (!fStatus)
	{
		dwError = GetLastError();
		LoggerDataLinkLayer(DEVIO_SCR_RED, "\n ChannelSC(%s, wss://%s): WinHttpSetOption WINHTTP_OPTION_CLIENT_CERT_CONTEXT failed - 0x%x %s\n")
			% (m_bsc.isHub ? "HUB" : "DIRECT")
			% m_urlEndpoint
			% dwError % getLastErrorAsString(dwError);
		CertFreeCertificateContext(pCertContext);
		goto quit;
	}

	//
	// trace the certificate informations (Local certificate)
	//
	certificateDbgInformations(pCertContext);
	CertFreeCertificateContext(pCertContext);

	//
	// Perform websocket handshake by sending a request and receiving server's response.
	//
	fStatus = WinHttpSendRequest(hRequestHandle,
		WINHTTP_NO_ADDITIONAL_HEADERS,
		0,
		WINHTTP_NO_REQUEST_DATA,
		0,
		WINHTTP_IGNORE_REQUEST_TOTAL_LENGTH,
		0);
	if (!fStatus)
	{
		dwError = GetLastError();
		LoggerDataLinkLayer(DEVIO_SCR_RED, "\n ChannelSC(%s, wss://%s): WinHttpSendRequest failed - 0x%x %s\n")
			% (m_bsc.isHub ? "HUB" : "DIRECT")
			% m_urlEndpoint
			% dwError % getLastErrorAsString(dwError);
		goto quit;
	}

	fStatus = WinHttpReceiveResponse(hRequestHandle, 0);
	if (!fStatus)
	{
		dwError = GetLastError();
		LoggerDataLinkLayer(DEVIO_SCR_RED, "\n ChannelSC(%s, wss://%s): WinHttpReceiveResponse failed - 0x%x %s\n")
			% (m_bsc.isHub ? "HUB" : "DIRECT")
			% m_urlEndpoint
			% dwError % getLastErrorAsString(dwError);
		goto quit;
	}

	// Use WinHttpQueryOption to retrieve server cert context.
	PCCERT_CONTEXT pRemoteCertContext = NULL;
	DWORD dwBufferLength = sizeof(pRemoteCertContext);
	if (!WinHttpQueryOption(hRequestHandle,
		WINHTTP_OPTION_SERVER_CERT_CONTEXT,
		(PVOID)&pRemoteCertContext,
		&dwBufferLength))
	{
		dwError = GetLastError();
		LoggerDataLinkLayer(DEVIO_SCR_RED, "\n ChannelSC(%s, wss://%s): WinHttpQueryOption WINHTTP_OPTION_SERVER_CERT_CONTEXT failed - 0x%x %s\n")
			% (m_bsc.isHub ? "HUB" : "DIRECT")
			% m_urlEndpoint
			% dwError% getLastErrorAsString(dwError);
		CertFreeCertificateContext(pRemoteCertContext);
		goto quit;
	}

	//
	// trace the certificate informations (remote Certificate)
	//
	certificateDbgInformations(pRemoteCertContext, true);
	CertFreeCertificateContext(pRemoteCertContext);

	//
	// Check the status code.
	//
	DWORD dwStatusCode = 0;
	DWORD dwSize = sizeof(DWORD);
	fStatus = WinHttpQueryHeaders(hRequestHandle,
			WINHTTP_QUERY_STATUS_CODE |
			WINHTTP_QUERY_FLAG_NUMBER,
			NULL,
			&dwStatusCode,
			&dwSize,
			NULL);
	if (!fStatus)
	{
		dwError = GetLastError();
		LoggerDataLinkLayer(DEVIO_SCR_RED, "\n ChannelSC(%s, wss://%s): WinHttpQueryHeaders failed - 0x%x %s\n")
			% (m_bsc.isHub ? "HUB" : "DIRECT")
			% m_urlEndpoint
			% dwError % getLastErrorAsString(dwError);
		goto quit;
	}

	//
	// Switching Protocols -101.
	//
	if (dwStatusCode != 101)
	{
		dwError = ERROR_INVALID_FUNCTION;
		LoggerDataLinkLayer(DEVIO_SCR_RED, "\n ChannelSC(%s, wss://%s): Switching Protocols failed Http Status <%lu>\n")
			% (m_bsc.isHub ? "HUB" : "DIRECT")
			% m_urlEndpoint
			% dwStatusCode;
		goto quit;
	}

	//
	// WinHttpWebSocketCompleteUpgrade will fail if the HTTP status code is different than 101.
	//
	m_hWebSocketHandle = WinHttpWebSocketCompleteUpgrade(hRequestHandle, NULL);
	if (m_hWebSocketHandle == NULL)
	{
		dwError = GetLastError();
		LoggerDataLinkLayer(DEVIO_SCR_RED, "\n ChannelSC(%s, wss://%s): WinHttpWebSocketCompleteUpgrade failed - 0x%x %s\n")
			% (m_bsc.isHub ? "HUB" : "DIRECT")
			% m_urlEndpoint
			% dwError % getLastErrorAsString(dwError);
		goto quit;
	}

quit:
	//
	// Close any open handles.
	//

	if (hConnectionHandle != NULL)
	{
		WinHttpCloseHandle(hConnectionHandle);
		hConnectionHandle = NULL;
	}

	if (hRequestHandle != NULL)
	{
		WinHttpCloseHandle(hRequestHandle);
		hRequestHandle = NULL;
	}

	if (hSessionHandle != NULL)
	{
		WinHttpCloseHandle(hSessionHandle);
		hSessionHandle = NULL;
	}

	return (dwError != ERROR_SUCCESS) ? false : true;
}

//
// Encode an Encapsulated-NPDU packet
// Send directed NPDUs to another BACnet/SC node, or broadcast NPDUs to all nodes.
//

std::string ChannelSC::encodeOriginalNpdu(const std::string& data, const std::string& destination)
{
	std::string pdu;
	// BVLC Function
	pdu = static_cast<unsigned char>(ScPdu::EncapsulatedNPDU & 0xFF);
	// Bit 1: Destination Options
	// The header options in this list are addressed,
	// to the destination node or nodes addressed by the 'Destination VMAC Address' parameter.
	if (m_bsc.isHub)
		pdu += static_cast<unsigned char>(0x06 & 0xFF);
	else
	{
		// destination field must be absent in Direct Connection
		pdu += static_cast<unsigned char>(0x02 & 0xFF);
	}

	if (m_bsc.messageId >= USHORT_MAX)
		m_bsc.messageId = 0;

	pdu += (m_bsc.messageId >> 8) & 0xFF;
	pdu += (m_bsc.messageId++) & 0xFF;
	// Originating Virtual Address (If absent, message is from connection peer node)
	// Destination Virtual Address (If absent, message is for connection peer node)
	if (m_bsc.isHub)
	{
		if (destination.empty())
		{
			for (auto i = 0; i < 6; ++i)
				pdu += static_cast<unsigned char>(0xFF);
		}
		else
			pdu += destination;
	}

	// Destination Options : Header Marker 1-octet 'Last Option' = 0 (Bit 7), 'Must Understand' = 0 (Bit 6), 
	//'Header Data Flag' = 0 (Bit 5), 'Header Option Type' = 1 (Secure Path - Bits 4..0)
	pdu += static_cast<unsigned char>(0x01 & 0xFF);
	// Data Options : shall only be present in BVLC messages that convey an NPDU

	// BACnet NPDU
	pdu += data;
	return pdu;
}

//
// Heartbeat Request
// Sent to the connection peer node to probe that the connection and connection peer node is still alive
// 
std::string ChannelSC::heartbeatRequestPdu()
{
	std::string pdu;
	unsigned short messageId = m_bsc.messageId;

	unsigned short function = ScPdu::HeartbeatRequest;
	pdu = static_cast<unsigned char>(function & 0xFF);
	// Bit 1: Destination Options
	// The header options in this list are addressed,
	// to the destination node or nodes addressed by the 'Destination VMAC Address' parameter.
	pdu += static_cast<unsigned char>(0x02 & 0xFF);

	if (m_bsc.messageId >= USHORT_MAX)
		m_bsc.messageId = 0;

	pdu += (m_bsc.messageId >> 8) & 0xFF;
	pdu += (m_bsc.messageId++) & 0xFF;

	// Originating Virtual Address (is always from connection peer node)
	// Destination Virtual Address (is always for connection peer node)
	
	// Header Marker 1-octet 'Last Option' = 0 or 1 (Bit 7), 'Must Understand' = 0 (Bit 6), 
	//'Header Data Flag' = 0 (Bit 5), 'Header Option Type' = 1 (Secure Path - Bits 4..0)
	pdu += static_cast<unsigned char>(0x01 & 0xFF);
	return pdu;
}

//
// BVLC Result ACK
//

void ChannelSC::resultAckPdu(unsigned short ack, unsigned short bvlcFonctionResult)
{
	std::string pdu;
	unsigned short messageId = m_bsc.messageId;

	unsigned short function = ScPdu::BvlcResult;
	pdu = static_cast<unsigned char>(function & 0xFF);
	// Bit 1: Destination Options
	// The header options in this list are addressed,
	// to the destination node or nodes addressed by the 'Destination VMAC Address' parameter.
	pdu += static_cast<unsigned char>(0x06 & 0xFF);

	if (m_bsc.messageId >= USHORT_MAX)
		m_bsc.messageId = 0;

	pdu += (m_bsc.messageId >> 8) & 0xFF;
	pdu += (m_bsc.messageId++) & 0xFF;
	// Originating Virtual Address (If absent, message is from connection peer node)
	// Destination Virtual Address (If absent, message is for connection peer node)
	pdu += m_bsc.acceptingNodeVmac;

	// Header Marker 1-octet 'Last Option' = 0 or 1 (Bit 7), 'Must Understand' = 0 (Bit 6), 
	//'Header Data Flag' = 0 (Bit 5), 'Header Option Type' = 1 (Secure Path - Bits 4..0)
	pdu += static_cast<unsigned char>(0x01 & 0xFF);
	// Payload 
	// Result For BVLC Function
	pdu += static_cast<unsigned char>(bvlcFonctionResult & 0xFF);
	// Result Code - 00 (ACK: Successful completion)
	// Result Code - 01 (NAK: The BVLC function failed)
	pdu += static_cast<unsigned char>(ack & 0xFF);
	
	LoggerDataLinkLayer(DEVIO_SCR_BLACK, "\n ChannelSC(%s, wss://%s): Sending BVLC Result originating VMAC %s\n Message ID %d\n%s")
		% (m_bsc.isHub ? "HUB" : "DIRECT")
		% m_urlEndpoint
		% Address::adrToText(m_bsc.vmac)
		% messageId // The message identifier
		% DevIO::kit::dump(pdu, "   ");

	DWORD fStatus = WinHttpWebSocketSend(m_hWebSocketHandle,
		WINHTTP_WEB_SOCKET_BINARY_MESSAGE_BUFFER_TYPE,
		(PVOID)pdu.c_str(),
		(DWORD)pdu.length());

	if (fStatus != ERROR_SUCCESS)
	{
		DWORD dwError = GetLastError();
		LoggerDataLinkLayer(DEVIO_SCR_RED, "\n ChannelSC(%s, wss://%s): Sending BVLC Result failed - 0x%x %s\n")
			% (m_bsc.isHub ? "HUB" : "DIRECT")
			% m_urlEndpoint
			% dwError % getLastErrorAsString(dwError);
		return;
	}

	{
		ScopedLock sl(m_retryCounterMutex);
		m_reconnexionRetryCount = 0;
	}

	m_connected = true;
}

//
// Disconnect request
// Sent to the connection peer node to request disconnection of the connection
//

std::string ChannelSC::disconnectRequestPdu()
{
	std::string pdu;
	pdu = static_cast<unsigned char>(ScPdu::DisconnectRequest & 0xFF);
	// Bit 1: Destination Options
	 // The header options in this list are addressed,
	 // to the destination node or nodes addressed by the 'Destination VMAC Address' parameter.
	pdu += static_cast<unsigned char>(0x02 & 0xFF);

	if (m_bsc.messageId >= USHORT_MAX)
		m_bsc.messageId = 0;

	pdu += (m_bsc.messageId >> 8) & 0xFF;
	pdu += (m_bsc.messageId++) & 0xFF;

	// Originating Virtual Address (is always from connection peer node)
	// Destination Virtual Address (is always for connection peer node)
	
	// Header Marker 1-octet 'Last Option' = 0 or 1 (Bit 7), 'Must Understand' = 0 (Bit 6), 
	//'Header Data Flag' = 0 (Bit 5), 'Header Option Type' = 1 (Secure Path - Bits 4..0)
	pdu += static_cast<unsigned char>(0x01 & 0xFF);  
	return pdu;
}

//
// Advertisement solicitation
// Sent to a node to solicit that node to send an Advertisement message
//

std::string ChannelSC::advertisementsolicitationPdu(const std::string& destVMAC)
{
	std::string pdu;
	pdu = static_cast<unsigned char>(ScPdu::AdvertisementSolicitation & 0xFF);
	// Bit 1: Destination Options
	// The header options in this list are addressed,
	// to the destination node or nodes addressed by the 'Destination VMAC Address' parameter.
	pdu += static_cast<unsigned char>(0x06 & 0xFF);

	if (m_bsc.messageId >= USHORT_MAX)
		m_bsc.messageId = 0;

	pdu += (m_bsc.messageId >> 8) & 0xFF;
	pdu += (m_bsc.messageId++) & 0xFF;
	// Originating Virtual Address (If absent, message is from connection peer node)
	// Destination Virtual Address (If absent, message is for connection peer node)
	pdu += destVMAC;
	// Header Marker 1-octet 'Last Option' = 0 or 1 (Bit 7), 'Must Understand' = 0 (Bit 6), 
	//'Header Data Flag' = 0 (Bit 5), 'Header Option Type' = 1 (Secure Path - Bits 4..0)
	pdu += static_cast<unsigned char>(0x01 & 0xFF);
	return pdu;
}

//
// Address resolution
// Sent by BACnet/SC nodes to request the list of possible WebSocket URIs at which the destination node accepts direct connections
//

std::string ChannelSC::addressResolutionPdu(const std::string& destVMAC)
{
	std::string pdu;
	pdu = static_cast<unsigned char>(ScPdu::AddressResolution & 0xFF);
	// Bit 1: Destination Options
	// The header options in this list are addressed,
	// to the destination node or nodes addressed by the 'Destination VMAC Address' parameter.
	pdu += static_cast<unsigned char>(0x06 & 0xFF);

	if (m_bsc.messageId >= USHORT_MAX)
		m_bsc.messageId = 0;

	pdu += (m_bsc.messageId >> 8) & 0xFF;
	pdu += (m_bsc.messageId++) & 0xFF;
	// Originating Virtual Address (If absent, message is from connection peer node)
	// Destination Virtual Address (If absent, message is for connection peer node)
	pdu += destVMAC;
	// Header Marker 1-octet 'Last Option' = 0 or 1 (Bit 7), 'Must Understand' = 0 (Bit 6), 
	//'Header Data Flag' = 0 (Bit 5), 'Header Option Type' = 1 (Secure Path - Bits 4..0)
	pdu += static_cast<unsigned char>(0x01 & 0xFF);
	return pdu;
}

std::string ChannelSC::addressResolutionAckPdu()
{
	std::string pdu;
	pdu = static_cast<unsigned char>(ScPdu::AddressResolutionACK & 0xFF);
	// Bit 1: Destination Options
	// The header options in this list are addressed,
	// to the destination node or nodes addressed by the 'Destination VMAC Address' parameter.
	pdu += static_cast<unsigned char>(0x06 & 0xFF);

	if (m_bsc.messageId >= USHORT_MAX)
		m_bsc.messageId = 0;

	pdu += (m_bsc.messageId >> 8) & 0xFF;
	pdu += (m_bsc.messageId++) & 0xFF;
	// Originating Virtual Address (If absent, message is from connection peer node)
	// Destination Virtual Address (If absent, message is for connection peer node)
	pdu += m_bsc.vmac;
	// Header Marker 1-octet 'Last Option' = 0 or 1 (Bit 7), 'Must Understand' = 0 (Bit 6), 
	//'Header Data Flag' = 0 (Bit 5), 'Header Option Type' = 1 (Secure Path - Bits 4..0)
	pdu += static_cast<unsigned char>(0x01 & 0xFF);
	// UTF-8 string containing a list of WebSocket URIs
	pdu += Interface::global().directConnectBindURI();
	return pdu;
}

//
// Connection request
// Sent to the connection accepting peer node to request acceptance of the connection established
//

std::string ChannelSC::connectionRequestPdu()
{  
	std::string pdu;
	pdu = static_cast<unsigned char>(ScPdu::ConnectRequest & 0xFF);
	// Bit 1: Destination Options
	// The header options in this list are addressed,
	// to the destination node or nodes addressed by the 'Destination VMAC Address' parameter.
	pdu += static_cast<unsigned char>(0x02 & 0xFF);

	if (m_bsc.messageId >= USHORT_MAX)
		m_bsc.messageId = 0;

	pdu += (m_bsc.messageId >> 8) & 0xFF;
	pdu += (m_bsc.messageId++) & 0xFF;

	// Originating Virtual Address (is always from connection peer node)
	// Destination Virtual Address (is always for connection peer node)

	// Header Marker 1-octet 'Last Option' = 0 or 1 (Bit 7), 'Must Understand' = 0 (Bit 6), 
	//'Header Data Flag' = 0 (Bit 5), 'Header Option Type' = 1 (Secure Path - Bits 4..0)
	pdu += static_cast<unsigned char>(0x01 & 0xFF);
	// The VMAC address of the requesting node
	pdu += m_bsc.vmac;
	// The device UUID of the requesting node
	pdu += m_bsc.uuid;
	// The maximum BVLC message size
	pdu += static_cast<unsigned char>((m_bsc.maxBvlc >> 8) & 0xFF);
	pdu += static_cast<unsigned char>((m_bsc.maxBvlc) & 0xFF);
	// The maximum NPDU message size
	pdu += static_cast<unsigned char>((m_bsc.maxNpdu >> 8) & 0xFF);
	pdu += static_cast<unsigned char>((m_bsc.maxNpdu) & 0xFF);
   
	return pdu;
}

//
// Connection accept
//

void ChannelSC::decodeConnectionAcceptPdu(std::vector<unsigned char> payload, const std::string& originatingVirtualAddress,
	unsigned short messageId, unsigned short headerOptionType, unsigned short mustUnderstand)
{
	int offset = 0;
	// For direct connections : the VMAC of the accepting node.
	// For hub connections : the VMAC of the node in the network port that contains the hub function.
	std::string vmac(payload.begin(), payload.begin() +6);
	m_bsc.acceptingNodeVmac = vmac;
	offset += 6;
	
	// For direct connections : the device UUID of the accepting node.
	// For hub connections : the UUID of the  device that contains the network port that contains the hub function.
	std::string uuid(payload.begin() +offset, payload.begin() +22);
	m_bsc.acceptingNodeUUID = uuid; offset += 16;

   unsigned short maxBvlc = payload[offset] << 8 | payload[offset +1]; offset += 2;
   unsigned short maxNpdu = payload[offset] << 8 | payload[offset +1]; offset += 2;

	LoggerDataLinkLayer(DEVIO_SCR_GREEN, "\n ChannelSC(%s, wss://%s): receiveProcessing ConnectAccept \n Accepting node VMAC %s\n Message ID %d\n Header Option Type %d\n Header Must Understand %d\n MAX BVLC %d MAX NPDU %d\n%s")
		% (m_bsc.isHub ? "HUB" : "DIRECT")
		% m_urlEndpoint
		% Address::adrToText(m_bsc.acceptingNodeVmac)
		% messageId // The message identifier
		% headerOptionType // Header Option Type
		% mustUnderstand // mus tUnderstand
		% maxBvlc
		% maxNpdu
		% DevIO::kit::dump(payload, "   ");
}

std::string ChannelSC::findRequester(const std::string& adr)
{
	ScopedLock sl(m_requesterMutex);

	auto it = m_requesterMap.find(adr);
	if (it == m_requesterMap.end())
		return std::string();

	std::string requester = it->second;
	m_requesterMap.erase(adr);
	return requester;
}

void ChannelSC::sendTo(const LayerStackId& layerStackId, const std::string& destination, const std::string& data)
{
	if(!m_connected)
	{
		LoggerDataLinkLayer(DEVIO_SCR_RED, "\n ChannelSC(%s, wss://%s): connection closed\n")
			% (m_bsc.isHub ? "HUB" : "DIRECT")
			% m_urlEndpoint;
		return;
	}

	if (!destination.empty() && destination.size() != 6)
	{
		LoggerDataLinkLayer(DEVIO_SCR_RED, "\n DataLinkLayerSC(%s, %s, wss://%s): sendTo Destination is invalid\n%s")
			% layerStackId
			% (m_bsc.isHub ? "HUB" : "DIRECT")
			% m_urlEndpoint
			% Address::adrToText(destination)
			% DevIO::kit::dump(data, "   ");
		return;
	}

	unsigned short messageId = m_bsc.messageId;
	std::string encodedData = encodeOriginalNpdu(data, destination);
	LoggerDataLinkLayer(DEVIO_SCR_BLACK, "\n DataLinkLayerSC(%s, %s, wss://%s): sendTo Destination VMAC %s\n Message ID %d\n%s")
		% layerStackId
		% (m_bsc.isHub ? "HUB" : "DIRECT")
		% m_urlEndpoint
		% (!m_bsc.isHub ? Address::adrToText(m_bsc.acceptingNodeVmac) : Address::adrToText(destination))
		% messageId // The message identifier
		% DevIO::kit::dump(encodedData, "   ");

	bool fStatus = WinHttpWebSocketSend(m_hWebSocketHandle,
		WINHTTP_WEB_SOCKET_BINARY_MESSAGE_BUFFER_TYPE,
		(PVOID)encodedData.c_str(),
		(DWORD)encodedData.length());
	if (fStatus != ERROR_SUCCESS)
	{
		DWORD dwError = GetLastError();
		LoggerDataLinkLayer(DEVIO_SCR_RED, "\n DataLinkLayerSC(%s, %s, wss://%s): sendTo WinHttpWebSocketSend failed - 0x%x %s\n")
			% layerStackId
			% (m_bsc.isHub ? "HUB" : "DIRECT")
			% m_urlEndpoint
			% dwError 
			% getLastErrorAsString(dwError);
	}
}

DWORD ChannelSC::receiveProcessing(LPVOID unused)
{
	while(!m_stopping)
	{
		try
		{
			BYTE rgbBuffer[2000];
			BYTE* pbCurrentBufferPointer = rgbBuffer;
			DWORD dwBufferLength = ARRAYSIZE(rgbBuffer);
			DWORD dwBytesTransferred = 0;
			DWORD dwBufferSize = 0;
			WINHTTP_WEB_SOCKET_BUFFER_TYPE bufferType;

			do
			{
				// Only directed BVLC messages addressed to the connection peer node shall be sent through direct connections. All 
				// other BVLC messages are required to be sent through the hub connection to the hub function.
				DWORD dwError = WinHttpWebSocketReceive(m_hWebSocketHandle,
					pbCurrentBufferPointer,
					dwBufferLength,
					&dwBytesTransferred,
					&bufferType);

				if (dwError != ERROR_SUCCESS)
					dwError = GetLastError();
				//
				// If we receive just part of the message restart the receive operation.
				//

				pbCurrentBufferPointer += dwBytesTransferred;
				dwBufferLength -= dwBytesTransferred;
				dwBufferSize += dwBytesTransferred;
			} while (bufferType == WINHTTP_WEB_SOCKET_BINARY_FRAGMENT_BUFFER_TYPE);

			// The HUB sent a close frame.
		   if (bufferType == -1 ||
			   bufferType == WINHTTP_WEB_SOCKET_CLOSE_BUFFER_TYPE ||
			   (bufferType == WINHTTP_WEB_SOCKET_BINARY_MESSAGE_BUFFER_TYPE && dwBufferSize == 0 && m_bacnetPacketCount >= Interface::global().bacnetPacketCount()) )
			{
				LoggerDataLinkLayer(DEVIO_SCR_RED, "\n ChannelSC(%s, wss://%s): receiveProcessing WEB SOCKET CLOSE BUFFER(%d)\n")
					% (m_bsc.isHub ? "HUB" : "DIRECT")
					% m_urlEndpoint
					% bufferType;

				// Déconnexion non sollicitée
				std::set<std::string>::iterator it;
				for (it = bacnetSecureEquipments.begin(); it != bacnetSecureEquipments.end(); ++it)
				{
					EquipmentId equipmentId(*it);
					EquipmentAutoErasePtr equipment = Interface::global().equipments.find(equipmentId);
					if (!equipment)
						continue;
					
					// Envoyer la demande de déconnexion non sollicitée à DevIO
					equipment->unsollDisconnection();
				}
				
				m_connected = false;
				if (m_hWebSocketHandle != NULL)
				{
					WinHttpCloseHandle(m_hWebSocketHandle);
					m_hWebSocketHandle = NULL;
				}

				if(m_bsc.isHub) startTimer(Interface::global().reconnexionDelay());
				return 0;
			}

		   // Binary messages are not supported
			if (bufferType != WINHTTP_WEB_SOCKET_BINARY_MESSAGE_BUFFER_TYPE)
				continue;
	  
			std::string data(reinterpret_cast<const char*>(rgbBuffer), dwBufferSize);
			if (dwBufferSize < 4) // 4-octets in Header of BVLC Message
			{
				packetCounter(true);
				// Ignorer les packets non BACnet/SC.
				LoggerDataLinkLayer(DEVIO_SCR_RED, "\n ChannelSC(%s, wss://%s): receiveProcessing non BACnet packet ignored\n%s")
					% (m_bsc.isHub ? "HUB" : "DIRECT")
					% m_urlEndpoint
					% DevIO::kit::dump(data, "   ");
				continue;
			}

			ScPduIterator pduIt(data);
			ScPdu scPdu(pduIt);
			
			std::string pdu = scPdu.sPdu();
			// Heartbeat-ACK (is sent to the connection peer node to indicate that the sending node and the connection is alive)
			packetCounter(false);
			if (scPdu.bvlcFunction == ScPdu::HeartbeatACK)
			{
				// Originating Virtual Address (Absent, is always from connection peer node)
				// Destination Virtual Address (Absent, is always for connection peer node)
				LoggerDataLinkLayer(DEVIO_SCR_GREEN, "\n ChannelSC(%s, wss://%s): receiveProcessing HeartbeatACK\n Message ID %d\n Header Option Type %d\n Header Must Understand %d\n%s")
					% (m_bsc.isHub ? "HUB" : "DIRECT")
					% m_urlEndpoint
					% scPdu.messageId // The message identifier
					% scPdu.headerOptionType // Header Option Type
					% scPdu.mustUnderstand // mus tUnderstand
					% DevIO::kit::dump(pdu, "   ");
				continue;
			}
			// Disconnect-Request
			if (scPdu.bvlcFunction == ScPdu::DisconnectRequest)
			{
				// Originating Virtual Address (Absent, is always from connection peer node)
				// Destination Virtual Address (Absent, is always for connection peer node)
				LoggerDataLinkLayer(DEVIO_SCR_GREEN, "\n ChannelSC(%s, wss://%s): receiveProcessing DisconnectRequest\n Message ID %d\n Header Option Type %d\n Header Must Understand %d\n%s")
					% (m_bsc.isHub ? "HUB" : "DIRECT")
					% m_urlEndpoint
					% scPdu.messageId // The message identifier
					% scPdu.headerOptionType // Header Option Type
					% scPdu.mustUnderstand // mus tUnderstand
					% DevIO::kit::dump(pdu, "   ");
				continue;
			}
			// Disconnect-ACK  ( is sent to the connection peer node to confirm the disconnection)
			if (scPdu.bvlcFunction == ScPdu::DisconnectACK)
			{
				// Originating Virtual Address (Absent, is always from connection peer node)
				// Destination Virtual Address (Absent, is always for connection peer node)
				LoggerDataLinkLayer(DEVIO_SCR_GREEN, "\n ChannelSC(%s, wss://%s): receiveProcessing DisconnectACK\n Message ID %d\n Header Option Type %d\n Header Must Understand %d\n%s")
					% (m_bsc.isHub ? "HUB" : "DIRECT")
					% m_urlEndpoint
					% scPdu.messageId // The message identifier
					% scPdu.headerOptionType // Header Option Type
					% scPdu.mustUnderstand // mus tUnderstand
					% DevIO::kit::dump(pdu, "   ");
				continue;
			}
		   
			LayerStackId layerStackId("", m_urlAddressP.urlEndpoint);
			if (scPdu.bvlcFunction == ScPdu::ConnectAccept)
			{
				// Originating Virtual Address (Absent, is always from connection peer node)
				// Destination Virtual Address (Absent, is always for connection peer node)
				decodeConnectionAcceptPdu(scPdu.pdu(), scPdu.originatingVirtualAddress, 
					scPdu.messageId, scPdu.headerOptionType, scPdu.mustUnderstand);

				// BVLC - Result
				resultAckPdu(ScPdu::ACK, ScPdu::ConnectAccept);

				std::string requester = findRequester(m_urlEndpoint);
				Interface::global().eventManager.pushEvent(
					new EventRequestChannelSC(
						requester,
						m_bsc.isHub ? "HUB":"DIRECT",
						Address::adrToText(m_bsc.acceptingNodeVmac)));
				continue;
			}

			// Originating Virtual Address (If absent, message is from connection peer node).
			// Destination Virtual Address (If absent, message is for connection peer node).
			std::string source = m_bsc.isHub ? scPdu.originatingVirtualAddress : m_bsc.acceptingNodeVmac;
			if (scPdu.bvlcFunction == ScPdu::AddressResolutionACK)
			{
				LoggerDataLinkLayer(DEVIO_SCR_BLACK, "\n ChannelSC(%s, wss://%s): receiveProcessing AddressResolutionACK Originating VMAC %s\n Message ID %d\n Header Option Type %d\n Header Must Understand %d\n%s")
					% (m_bsc.isHub? "HUB":"DIRECT")
					% m_urlEndpoint
					% (source.empty() ? std::string("") : Address::adrToText(source))
					% scPdu.messageId // The message identifier
					% scPdu.headerOptionType // Header Option Type
					% scPdu.mustUnderstand // mus tUnderstand
					% DevIO::kit::dump(pdu, "   ");
			
				// UTF-8 string containing a list of WebSocket URIs as of RFC 3986, separated by a single space character
				// (X'20'), where the source BACnet / SC node accepts direct connections. 
				std::string requester = findRequester(source);
				Interface::global().eventManager.pushEvent(
					new EventRequestChannelSC(
						requester,
						pdu,
						source));

				continue;
			}
			if (scPdu.bvlcFunction == ScPdu::Advertisement)
			{
				// Hub Connection Status
				std::string connectionStatus;
				if (scPdu.pdu()[0] == ScPdu::NohubConnection)
					connectionStatus = "No hub connection.";
				else if (scPdu.pdu()[0] == ScPdu::ConnectedToPrimaryHub)
					connectionStatus = "Connected to primary hub.";
				else if (scPdu.pdu()[0] == ScPdu::ConnectedToFailoverHub)
					connectionStatus = "Connected to failover hub.";

				std::string directConnections;
				if (scPdu.pdu()[0] == ScPdu::NotAcceptingDirectConnections)
					directConnections = "The node does not support accepting direct connections.";
				else if (scPdu.pdu()[0] == ScPdu::AcceptingDirectConnections)
					directConnections = "The node supports accepting direct connections.";

				// Advertisement message is not considered a "response message" to an Advertisement-Solicitation message and does 
				// not copy the message ID of the solicitation.
				LoggerDataLinkLayer(DEVIO_SCR_BLACK, "\n ChannelSC(%s, wss://%s): receiveProcessing Advertisement Originating VMAC %s\n Message ID %d\n Header Option Type %d\n Header Must Understand %d\n %s\n%s\n%s")
					% (m_bsc.isHub ? "HUB" : "DIRECT")
					% m_urlEndpoint
					% (source.empty() ? std::string("") : Address::adrToText(source))
					% scPdu.messageId // The message identifier
					% scPdu.headerOptionType // Header Option Type
					% scPdu.mustUnderstand // mus tUnderstand
					% connectionStatus
					% directConnections
					% DevIO::kit::dump(pdu, "   ");
				continue;
			}
			// BVLC-Result NAK/ ACK
			if (scPdu.bvlcFunction == ScPdu::BvlcResult)
			{
				// The BVLC function failed
				// ERR_CODE_MESSAGE_INCOMPLETE - 147
				// ERR_CODE_HEADER_ENCODING_ERROR - 145
				// ERR_CODE_BVLC_FUNCTION_UNKNOWN - 143
				bool ack = false;
				std::string result = ScPdu::decodeResult(scPdu.pdu(), ack);
				LoggerDataLinkLayer(ack ? DEVIO_SCR_BLACK : DEVIO_SCR_RED, "\n ChannelSC(%s, wss://%s): receiveProcessing BvlcResult Originating VMAC %s\n Message ID %d\n Header Option Type %d\n Header Must Understand %d\n %s\n%s")
					% (m_bsc.isHub ? "HUB" : "DIRECT")
					% m_urlEndpoint
					% (source.empty() ? std::string("") : Address::adrToText(source))
					% scPdu.messageId // The message identifier of the message for which this message is the result.
					% scPdu.headerOptionType // Header Option Type
					% scPdu.mustUnderstand // mus tUnderstand
					% result
					% DevIO::kit::dump(pdu, "   ");
				continue;
			}
			if (scPdu.bvlcFunction == ScPdu::EncapsulatedNPDU)
			{
				LoggerDataLinkLayer(DEVIO_SCR_BLACK, "\n ChannelSC(%s, wss://%s): receiveProcessing EncapsulatedNPDU Originating VMAC %s\n Destination VMAC %s\n Message ID %d\n Header Option Type %d\n Header Must Understand %d\n%s")
					% (m_bsc.isHub ? "HUB" : "DIRECT")
					% m_urlEndpoint
					% (source.empty() ? std::string("") : Address::adrToText(source))
					% (scPdu.destinationVirtualAddress.empty() ? std::string("") : Address::adrToText(scPdu.destinationVirtualAddress))
					% scPdu.messageId // The message identifier
					% scPdu.headerOptionType // Header Option Type
					% scPdu.mustUnderstand // mus tUnderstand
					% DevIO::kit::dump(pdu, "   ");

				bool multicastOrBroadcast = false;
				Interface::global().eventManager.pushEvent(
					new EventChannelSC(
						layerStackId,
						scPdu.destinationVirtualAddress.empty() ? source : scPdu.destinationVirtualAddress,
						pdu,
						multicastOrBroadcast));
			}
		}
		catch (ErrorSystem& errorSystem)
		{
			if (errorSystem.errorCode != WSAEINTR && errorSystem.errorCode != WSAENOTSOCK)
			{
				LoggerDataLinkLayer(DEVIO_SCR_RED, "\n ChannelSC(%s, wss://%s): receiveProcessing %s")
					% (m_bsc.isHub ? "HUB" : "DIRECT")
					% m_urlEndpoint
					% errorSystem;
			}
		}
		catch (Error& e)
		{
			LoggerDataLinkLayer(DEVIO_SCR_RED, "\n ChannelSC(%s, wss://%s): receiveProcessing %s")
				% (m_bsc.isHub ? "HUB" : "DIRECT")
				% m_urlEndpoint
				% e;
		}
	}

	return 0;
}

void ChannelSC::startTimer(unsigned long delay)
{
	if (delay == 0) return;

	{
		ScopedLock sl(m_retryCounterMutex);
		if (Interface::global().reconnexionRetry() && m_reconnexionRetryCount >= Interface::global().reconnexionRetryCount()) return;

		if (m_reconnexionRetryCount >= ULONG_MAX)
			m_reconnexionRetryCount = 0;
		InterlockedIncrement(&m_reconnexionRetryCount);

		LoggerDataLinkLayer(DEVIO_SCR_BLACK, "\n ChannelSC(%s, wss://%s): Waiting %d ms, retry %d")
			% (m_bsc.isHub ? "HUB" : "DIRECT")
			% m_urlAddressP.urlEndpoint
			% delay
			% m_reconnexionRetryCount;
	}

	if (!m_timer)
		m_timer = new DevIOTimer(this, &ChannelSC::timerTimeout);

	m_timer->start(delay);
}

void ChannelSC::stopTimer()
{
	if (m_timer)
	{
		delete m_timer;
		m_timer = 0;
	}
}

void ChannelSC::timerTimeout(const DevIOTimerEvent& event)
{
	if (!m_timer || !event.isGeneratedBy(*m_timer)) return;

	webSocketConnect("", m_bsc.isHub);
}

std::string ChannelSC::getLastErrorAsString(DWORD error)
{
	if (error == 0) return std::string();

	LPVOID lpMsgBuf;
	DWORD bufLen = FormatMessage(
		FORMAT_MESSAGE_ALLOCATE_BUFFER |
		FORMAT_MESSAGE_FROM_HMODULE |
		FORMAT_MESSAGE_IGNORE_INSERTS,
		GetModuleHandle(TEXT("winhttp.dll")),
		error,
		MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
		reinterpret_cast<LPTSTR>(&lpMsgBuf),
		0, NULL);

	if (bufLen == 0) return std::string();

	LPCSTR lpMsgStr = (LPCSTR)lpMsgBuf;
	std::string message(lpMsgStr, lpMsgStr + bufLen);
	LocalFree(lpMsgBuf);
	return message;
}

void ChannelSC::packetCounter(bool noBacnet)
{
	ScopedLock sl(m_packetCounterMutex);
	if (noBacnet)
		InterlockedIncrement(&m_bacnetPacketCount);
	else if (m_bacnetPacketCount > 0)
		m_bacnetPacketCount == 0;
}
}}
