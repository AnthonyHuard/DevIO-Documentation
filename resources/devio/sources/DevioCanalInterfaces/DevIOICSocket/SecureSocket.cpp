//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include <Winsock2.h>
#include <Ws2tcpip.h>

#include "ActionSecureReceive.h"
#include "SecureSocket.h"
#include "Interface.h"
#include "DevIOKitTrace.h"

#include <boost/regex.hpp>

namespace DevIO { namespace ICSocket {

// class AutoSecureAddrInfo
class AutoSecureAddrInfo
{
	public:
		AutoSecureAddrInfo()
			: m_secureaddrinfo(0)
		{
		}

		~AutoSecureAddrInfo()
		{
			if ( m_secureaddrinfo )
				freeaddrinfo( m_secureaddrinfo );
		}

		const addrinfo * get() const
		{
			return m_secureaddrinfo;
		}

		addrinfo * * put()
		{
			if ( m_secureaddrinfo )
			{
				freeaddrinfo( m_secureaddrinfo );
				m_secureaddrinfo = 0;
			}

			return & m_secureaddrinfo;
		}

	private:
		addrinfo * m_secureaddrinfo;
};

// class SecureSocket
SecureSocket::SecureSocket(const SocketId & aId)
	: Socket(aId)
	, m_hCertStore(NULL)
	, m_pCertContext(NULL)
	, m_hSecurity(NULL)
	, m_cbIoBuffer(0)
	, m_dwBufDataLn(0)
	, m_dwDataLn(0)
	, m_dwReceiveBuffer(0)
	, m_ioBuffer("")
	, m_isServer(false)
	, m_initContext(false)
{
	boost::regex re("-TLS S ([^ ]+) ([0-9]+)");
	boost::smatch mr;
	if ( boost::regex_match( id.callAddress , mr, re ) )
	{
		m_serverName = std::string( mr[1].first, mr[1].second );
		m_kind = Stream;
		m_istls = true;
	}

	m_hCreds.dwLower = 0; m_hCreds.dwUpper = 0;
	m_hContext.dwLower = 0; m_hContext.dwUpper = 0;

}

SecureSocket::~SecureSocket()
{
	if ((m_hCreds.dwLower != 0) && (m_hCreds.dwUpper != 0)) 
		m_securityFunc.FreeCredentialsHandle(&m_hCreds);
	
	if ((m_hContext.dwLower != 0) && (m_hContext.dwUpper != 0))
		m_securityFunc.DeleteSecurityContext(&m_hContext);
	
	if (m_pCertContext) CertFreeCertificateContext(m_pCertContext);
	if (m_hCertStore) CertCloseStore(m_hCertStore, 0);
	if (m_hSecurity) FreeLibrary(m_hSecurity);
}

Action::Result SecureSocket::secureConnect()
{
	// Load Security Library
	if (!loadSecurityLibrary())
		return Action::Failed;

	if (Interface::global().certChaine().empty())
	{
		Socket::AnalyserError(boost::format("Socket(%s): secureConnect(Empty Certificate Name) :0x%x(%s)")
			% id
			% ERROR_NO_SUCH_USER
			% getErrorDescription(ERROR_NO_SUCH_USER));
		return Action::Failed;
	}

	return clientHandshake();
}

bool SecureSocket::loadSecurityLibrary(void)
{
	// Load Security DLL
	m_hSecurity = LoadLibrary("SCHANNEL.DLL");
	if (m_hSecurity == NULL) 
	{
		Socket::AnalyserError(boost::format("Socket(%s) : loadSecurityLibrary(LoadLibrary) :0x%x(%s)") 
			% id
			% ::GetLastError()
			% getErrorDescription(::GetLastError()));
		return false;
	}
	// Initialize Schannel
	INIT_SECURITY_INTERFACE pInitSecurityInterface = (INIT_SECURITY_INTERFACE)GetProcAddress(m_hSecurity,"InitSecurityInterfaceA");
	if (pInitSecurityInterface == NULL) 
	{
		Socket::AnalyserError(boost::format("Socket(%s) : loadSecurityLibrary(pInitSecurityInterface) :0x%x(%s)")
			% id
			% ::GetLastError()
			% getErrorDescription(::GetLastError()));
		return false;
	}

	PSecurityFunctionTable pSecurityFunc = pInitSecurityInterface();
	if (pSecurityFunc == NULL) 
	{
		Socket::AnalyserError(boost::format("Socket(%s) : loadSecurityLibrary(pSecurityFunc) :0x%x(%s)")
			% id
			% ::GetLastError()
			% getErrorDescription(::GetLastError()));
		return false;
	}

	CopyMemory(&m_securityFunc, pSecurityFunc, sizeof(m_securityFunc));
	return true;
}

bool SecureSocket::openCertificateStore()
{
	if (m_hCertStore != NULL)
		return true;

	if (!(m_hCertStore = CertOpenStore(CERT_STORE_PROV_SYSTEM,
		0,	//Only applicable when the CERT_STORE_PROV_MSG, CERT_STORE_PROV_PKCS7, or CERT_STORE_PROV_FILENAME provider type is specified.
		0,
		Interface::global().localMachine() != 0 ? CERT_SYSTEM_STORE_LOCAL_MACHINE : CERT_SYSTEM_STORE_CURRENT_USER,
		L"MY")))
	{
		Socket::AnalyserError(boost::format("Socket(%s): openCertificateStore(CertOpenStore) :0x%x(%s)")
			% id
			% ::GetLastError()
			% getErrorDescription(::GetLastError()));
		return false;
	}
	return true;
}

Action::Result SecureSocket::clientHandshake()
{
	if (findCertificate() == Action::Failed)
		return Action::Failed;

	DWORD dwSSPIFlags = ISC_REQ_SEQUENCE_DETECT |
		ISC_REQ_REPLAY_DETECT |
		ISC_REQ_CONFIDENTIALITY |
		ISC_RET_EXTENDED_ERROR |
		ISC_REQ_ALLOCATE_MEMORY |
		ISC_REQ_STREAM;

	// Client only.
	// Prevent Schannel from validating the received server certificate chain.
	if (Interface::global().manualCredValidation() || (_stricmp(Interface::global().mode().c_str(), "sofrel") == 0))
		dwSSPIFlags |= ISC_REQ_MANUAL_CRED_VALIDATION;

	SecBuffer outBuffers[1];
	outBuffers[0].pvBuffer = NULL;
	outBuffers[0].BufferType = SECBUFFER_TOKEN;
	outBuffers[0].cbBuffer = 0;

	SecBufferDesc outBuffer;
	outBuffer.cBuffers = 1;
	outBuffer.pBuffers = outBuffers;
	outBuffer.ulVersion = SECBUFFER_VERSION;

	DWORD dwSSPIOutFlags;
	TimeStamp tsExpiry;
	SECURITY_STATUS scRet = m_securityFunc.InitializeSecurityContext(
		&m_hCreds,
		NULL,		// NULL on the first call
		(TCHAR*)(m_serverName.c_str()),
		dwSSPIFlags,
		0,			// Reserved
		0,			// Not used with Schannel.
		NULL,		// NULL on the first call
		0,			// Reserved
		&m_hContext,	// Receives the new context handle
		&outBuffer,
		&dwSSPIOutFlags,
		&tsExpiry);

	if (scRet != SEC_I_CONTINUE_NEEDED)
	{
		Socket::AnalyserError(boost::format("Socket(%s) : clientHandshake(InitializeSecurityContext) :0x%x(%s)")
			% id
			% scRet
			% getErrorDescription(scRet));

		Socket::AnalyserError(boost::format("Socket(%s): clientHandshake(check if another valid certificate is present in the certificate store.)") % id);
		m_hCreds.dwLower = 0; m_hCreds.dwUpper = 0;
		m_hContext.dwLower = 0; m_hContext.dwUpper = 0;
		return clientHandshake();
	}

	// trace the certificate informations (local certificate)
	certificateDbgInformations(m_pCertContext);

	if (outBuffers[0].cbBuffer != 0 && outBuffers[0].pvBuffer != NULL) 	//send outBuffers
	{
		m_dataToSend += std::string((const char*)(outBuffers[0].pvBuffer), outBuffers[0].cbBuffer);
		Socket::doWrite();

		/*
		* Free output buffer.
		*/
		m_securityFunc.FreeContextBuffer(outBuffers[0].pvBuffer);
		outBuffers[0].pvBuffer = NULL;
	}

	return Action::StillActive;
}

std::string SecureSocket::getCertificateName(CERT_NAME_BLOB name, DWORD strType)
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

void SecureSocket::getCertificateInfo(PCCERT_CONTEXT pCertContext, CertificateInfo& certInfo)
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

std::string SecureSocket::getCertificateDate(FILETIME ftime)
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

void SecureSocket::certificateDbgInformations(PCCERT_CONTEXT pCertContext, bool remote)
{
	CertificateInfo certInfo;
	getCertificateInfo(pCertContext, certInfo);

	DevIOAnalyserLogWrite(DevIO::kit::FormatedString("DBG: Socket(%s): %s:") % id % (remote ? "Remote certificate" : "Local certificate"));
	DevIOAnalyserLogWrite(DevIO::kit::FormatedString("DBG: Socket(%s): Subject: %s") % id % getCertificateName(pCertContext->pCertInfo->Subject));
	DevIOAnalyserLogWrite(DevIO::kit::FormatedString("DBG: Socket(%s): Issuer: %s") % id % getCertificateName(pCertContext->pCertInfo->Issuer));
	DevIOAnalyserLogWrite(DevIO::kit::FormatedString("DBG: Socket(%s): Start date: %s UTC") % id % getCertificateDate(pCertContext->pCertInfo->NotBefore));
	DevIOAnalyserLogWrite(DevIO::kit::FormatedString("DBG: Socket(%s): Expire date: %s UTC") % id % getCertificateDate(pCertContext->pCertInfo->NotAfter));
	DevIOAnalyserLogWrite(DevIO::kit::FormatedString("DBG: Socket(%s): Public key: %s (%d Bits)") % id % certInfo.algorithm % certInfo.publicKeyLength);
}

Action::Result SecureSocket::findCertificate(const std::string& cert)
{
	if (!openCertificateStore())
		return Action::Failed;

	std::string certificateName;
	std::string certChaine = cert.empty() ? Interface::global().certChaine() : cert;
	do {
		// find certificate context in a certificate store
		m_pCertContext = CertFindCertificateInStore(m_hCertStore,
			X509_ASN_ENCODING | PKCS_7_ASN_ENCODING,
			0,
			CERT_FIND_SUBJECT_STR_A,
			LPCTSTR(certChaine.c_str()), // the subject name of the certificate
			m_pCertContext); // the last CERT_CONTEXT structure returned by this function
		if (m_pCertContext == NULL)
		{
			DevIOAnalyserError(DevIO::kit::FormatedString("Socket(%s): findCertificate(CertFindCertificateInStore) :0x%x(%s)")
				% id
				% ::GetLastError()
				% getErrorDescription(::GetLastError()));
			return Action::Failed;
		}
		else
			certificateName = getCertificateName(m_pCertContext->pCertInfo->Subject);

	} while (certificateName.find("CN=" + certChaine) == std::string::npos);
	DevIOAnalyserMsg(DevIO::kit::FormatedString("Socket(%s): findCertificate(CertFindCertificateInStore) : <%s>")
		% id
		% certificateName );

	SCHANNEL_CRED schannelCred;
	ZeroMemory(&schannelCred, sizeof(schannelCred));
	schannelCred.dwVersion = SCHANNEL_CRED_VERSION;
	if (m_pCertContext)
	{
		schannelCred.cCreds = 1;
		schannelCred.paCred = &m_pCertContext;
	}
	schannelCred.hRootStore = m_hCertStore;
	schannelCred.dwMinimumCipherStrength = 80;
	schannelCred.grbitEnabledProtocols = 0;
	schannelCred.dwFlags |= SCH_CRED_NO_DEFAULT_CREDS | SCH_CRED_NO_SYSTEM_MAPPER | SCH_CRED_REVOCATION_CHECK_CHAIN;

	//When Schannel checks the revocation status of a certificate chain, 
	//these flags instruct it to ignore any CRYPT_E_NO_REVOCATION_CHECK and CRYPT_E_REVOCATION_OFFLINE errors, respectively
	if (Interface::global().noCRL())
		schannelCred.dwFlags |= SCH_CRED_IGNORE_NO_REVOCATION_CHECK |
		SCH_CRED_IGNORE_REVOCATION_OFFLINE;

	// SECPKG_CRED_INBOUND : Validate an incoming server credential.
	// SECPKG_CRED_OUTBOUND : Allow a local client credential to prepare an outgoing token.
	TimeStamp tsExpiry;
	SECURITY_STATUS status = m_securityFunc.AcquireCredentialsHandle(
		NULL,
		UNISP_NAME,
		!m_isServer? SECPKG_CRED_OUTBOUND:SECPKG_CRED_INBOUND,
		NULL,
		&schannelCred,
		NULL,
		NULL,
		&m_hCreds,		// receives the credential handle
		&tsExpiry);		// receives the credential time limit
	if (status != SEC_E_OK)
	{
		DevIOAnalyserError(DevIO::kit::FormatedString("Socket(%s): findCertificate(AcquireCredentialsHandle) :0x%x(%s)")
			% id
			% ::GetLastError()
			% getErrorDescription(::GetLastError()));

		if (m_isServer)
			return Action::Failed;
		else
		{
			DevIOAnalyserError(DevIO::kit::FormatedString("Socket(%s): findCertificate(Check if another valid certificate is present in the certificate store.)") % id);
			m_hCreds.dwLower = 0; m_hCreds.dwUpper = 0;
			m_hContext.dwLower = 0; m_hContext.dwUpper = 0;
			return clientHandshake();
		}
	}
	return Action::Completed;
}

Action::Result SecureSocket::handshakeReadComplete(const std::string& receivedData) 
{
	DWORD dwSSPIFlags = ISC_REQ_SEQUENCE_DETECT	|
					ISC_REQ_REPLAY_DETECT	|
					ISC_REQ_CONFIDENTIALITY	|
					ISC_RET_EXTENDED_ERROR	|
					ISC_REQ_ALLOCATE_MEMORY	|
					ISC_REQ_STREAM;
							
	// Client only.
	// Prevent Schannel from validating the received server certificate chain.
	// so any certificate error returned by
	// InitializeSecurityContext must be referring to the bad or missing
	// client certificate.
	if (Interface::global().manualCredValidation() || (_stricmp(Interface::global().mode().c_str(),"sofrel") == 0)) 
		dwSSPIFlags |= ISC_REQ_MANUAL_CRED_VALIDATION;


	UCHAR ioBuffer[IO_BUFFER_SIZE];
	if (ioBuffer == NULL) 
	{
		Socket::AnalyserError(boost::format("Socket(%s) : clientHandshakeLoop(Empty Buffer) :0x%x(%s)") 
			% id
			% ERROR_OUTOFMEMORY
			% getErrorDescription(ERROR_OUTOFMEMORY));
		return Action::Failed;
	}

	m_ioBuffer += receivedData;
	memcpy(ioBuffer , m_ioBuffer.data(),m_ioBuffer.size());
	m_cbIoBuffer+=  (DWORD)receivedData.size();

	SECURITY_STATUS scRet = SEC_I_CONTINUE_NEEDED;
	while((scRet == SEC_I_CONTINUE_NEEDED		||
		scRet  == SEC_E_INCOMPLETE_MESSAGE		||
		scRet  == SEC_I_INCOMPLETE_CREDENTIALS)) 
	{

		if(m_cbIoBuffer == 0)
			return Action::StillActive;

		SecBuffer inBuffers[2];
		inBuffers[0].pvBuffer   = ioBuffer;
		inBuffers[0].cbBuffer   = m_cbIoBuffer;
		inBuffers[0].BufferType = SECBUFFER_TOKEN;
		inBuffers[1].pvBuffer   = NULL;
		inBuffers[1].cbBuffer   = 0;
		inBuffers[1].BufferType = SECBUFFER_EMPTY;

		SecBufferDesc InBuffer;
		InBuffer.cBuffers       = 2;
		InBuffer.pBuffers       = inBuffers;
		InBuffer.ulVersion      = SECBUFFER_VERSION;
	
		SecBuffer outBuffers[1];
		outBuffers[0].pvBuffer  = NULL;
		outBuffers[0].BufferType= SECBUFFER_TOKEN;
		outBuffers[0].cbBuffer  = 0;
	
		SecBufferDesc outBuffer;
		outBuffer.cBuffers      = 1;
		outBuffer.pBuffers      = outBuffers;
		outBuffer.ulVersion     = SECBUFFER_VERSION;
	
		TimeStamp expiry;
		DWORD dwSSPIOutFlags;
		SECURITY_STATUS scRet = m_securityFunc.InitializeSecurityContext(
											  &m_hCreds,
											  &m_hContext,
											  NULL,
											  dwSSPIFlags,
											  0,
											  0,
											  &InBuffer,
											  0,
											  NULL,
											  &outBuffer,
											  &dwSSPIOutFlags,
											  &expiry);


		 if (scRet == SEC_E_OK || scRet == SEC_I_CONTINUE_NEEDED	||
			   FAILED(scRet) && (dwSSPIOutFlags & ISC_RET_EXTENDED_ERROR)) 
		{
			if (outBuffers[0].cbBuffer != 0 && outBuffers[0].pvBuffer != NULL) 
			{
				m_dataToSend += std::string((const char *)(outBuffers[0].pvBuffer),outBuffers[0].cbBuffer);
				Socket::doWrite();
				/*
				* Free output buffer.
				*/
				m_securityFunc.FreeContextBuffer(outBuffers[0].pvBuffer);
				outBuffers[0].pvBuffer = NULL;
			}
		}

		if (scRet == SEC_E_INCOMPLETE_MESSAGE)  // we need to read more data from the server.
			return Action::StillActive;
		else
			m_ioBuffer ="";

		if (scRet == SEC_E_OK) 
		{
			if(m_renegotiate)
			{
				if (inBuffers[1].BufferType == SECBUFFER_EXTRA) 
				{

					m_extraBuffer.pvBuffer = new BYTE[inBuffers[1].cbBuffer];
					if (m_extraBuffer.pvBuffer == NULL) 
					{
						Socket::AnalyserError(boost::format("Socket(%s) : clientHandshakeLoop(Empty Buffer) :0x%x(%s)") 
							% id
							% ERROR_OUTOFMEMORY 
							% getErrorDescription(ERROR_OUTOFMEMORY));
						return Action::Failed;
					}

					MoveMemory(m_extraBuffer.pvBuffer,
							   ioBuffer + (m_cbIoBuffer - inBuffers[1].cbBuffer),
							   inBuffers[1].cbBuffer);

					m_extraBuffer.cbBuffer   = inBuffers[1].cbBuffer;
					m_extraBuffer.BufferType = SECBUFFER_TOKEN;
				}
				else 
				{
					m_extraBuffer.pvBuffer   = NULL;
					m_extraBuffer.cbBuffer   = 0;
					m_extraBuffer.BufferType = SECBUFFER_EMPTY;
				}
			}

			m_cbIoBuffer = 0;
			break;
		}

		if (FAILED(scRet)) 
		{
			// SEC_E_INTERNAL_ERROR : "The Local Security Authority cannot be contacted".  This happens
			// when the user denies access to the private key for SSL client auth.
			Socket::AnalyserError(boost::format("Socket(%s) : clienthandshakeReadComplete(FAILED) :0x%x(%s)") 
				% id
				% scRet 
				% getErrorDescription(scRet));
			return Action::Failed;
		}

		if (scRet == SEC_I_INCOMPLETE_CREDENTIALS) // Server requested credentials. 	
		{
			Socket::AnalyserError(boost::format("Socket(%s) : clienthandshakeReadComplete(SEC_I_INCOMPLETE_CREDENTIALS) :0x%x(%s)") 
								% id
								% scRet
								% getErrorDescription(scRet));
			return Action::Failed;
		}

		if (inBuffers[1].BufferType == SECBUFFER_EXTRA) 
		{
		  // Save this data for later.
			 MoveMemory(ioBuffer,
					   ioBuffer + (m_cbIoBuffer - inBuffers[1].cbBuffer),
					   inBuffers[1].cbBuffer);

			 m_cbIoBuffer = inBuffers[1].cbBuffer;
			 m_ioBuffer = std::string(reinterpret_cast<char*>(ioBuffer),m_cbIoBuffer);
		}
		else 
			m_cbIoBuffer = 0;
	}

	if (Interface::global().manualCredValidation() || (_stricmp(Interface::global().mode().c_str(),"sofrel") == 0))
		return completeHandshake();

	return Action::Completed;
}

Action::Result SecureSocket::completeHandshake()
{
	PCCERT_CONTEXT pRemoteCertContext = NULL;
	//Finds a certificate context that contains the end certificate supplied by the server
	SECURITY_STATUS status = m_securityFunc.QueryContextAttributes(&m_hContext,SECPKG_ATTR_REMOTE_CERT_CONTEXT,(PVOID)&pRemoteCertContext);
	if (status != SEC_E_OK) 
	{
		Socket::AnalyserError(boost::format("Socket(%s) : completeHandshake(QueryContextAttributes) :0x%x(%s)")
			% id
			% status
			% getErrorDescription(status));
		CertFreeCertificateContext(pRemoteCertContext);
		return Action::Failed;
	}

	status = clientVerifyCertificate(pRemoteCertContext,static_cast<const TCHAR *>(m_serverName.c_str()),0);
	if (status) 
	{
		Socket::AnalyserError(boost::format("Socket(%s) : completeHandshake(clientVerifyCertificate) :0x%x(%s)")
			% id
			% status
			% getErrorDescription(status));
		CertFreeCertificateContext(pRemoteCertContext);
		return Action::Failed;
	}

	CertFreeCertificateContext(pRemoteCertContext);	
	return Action::Completed;
}

DWORD SecureSocket::clientVerifyCertificate(PCCERT_CONTEXT pServerCert, const TCHAR *pszServerName, DWORD dwCertFlags)
{
	DWORD status = SEC_E_OK;
	if (pServerCert == NULL) 
	{
		status = SEC_E_WRONG_PRINCIPAL;
		Socket::AnalyserError(boost::format("Socket(%s) : clientVerifyCertificate(SEC_E_WRONG_PRINCIPAL) :0x%x(%s)") 
			% id
			% status
			% getErrorDescription(status ));
		return status;
	}

	// trace the certificate informations (remote certificate)
	certificateDbgInformations(pServerCert, true);

	int iRc = CertVerifyTimeValidity(NULL, pServerCert->pCertInfo);
	if (iRc != 0)
	{
		status = SEC_E_CERT_EXPIRED;
		Socket::AnalyserError(boost::format("Socket(%s) : clientVerifyCertificate(SEC_E_CERT_EXPIRED) :0x%x(%s)")
			% id
			% status
			% getErrorDescription(status ));
		return status;
	}

	if (pszServerName == NULL || strlen(pszServerName) == 0) 
	{
		return SEC_E_WRONG_PRINCIPAL;
	}

	DWORD cchServerName = MultiByteToWideChar(CP_ACP, 0, pszServerName, -1, NULL, 0);
	std::auto_ptr<WCHAR> pwszServerName( new WCHAR[cchServerName]);
	if (!pwszServerName.get()) 
	{
		return SEC_E_INSUFFICIENT_MEMORY;
	}
	cchServerName = MultiByteToWideChar(CP_ACP, 0, pszServerName, -1, pwszServerName.get(), cchServerName);
	if (cchServerName == 0) 
	{
		return SEC_E_WRONG_PRINCIPAL;
	}

	CERT_CHAIN_PARA chainPara;
	ZeroMemory(&chainPara, sizeof(chainPara));
	chainPara.cbSize = sizeof(chainPara);

	PCCERT_CHAIN_CONTEXT pChainContext = NULL;
	if (!CertGetCertificateChain(
							NULL,
							pServerCert,
							NULL,
							NULL,
							&chainPara,
							0,
							NULL,
							&pChainContext)) 
	{
		status = ::GetLastError();
		Socket::AnalyserError(boost::format("Socket(%s) : clientVerifyCertificate(CertGetCertificateChain) :0x%x(%s)") 
			% id
			% status
			% getErrorDescription(status ));
		return status;
	}

	HTTPSPolicyCallbackData polHttps;
	ZeroMemory(&polHttps, sizeof(HTTPSPolicyCallbackData));
	polHttps.cbStruct           = sizeof(HTTPSPolicyCallbackData);
	polHttps.dwAuthType         = AUTHTYPE_SERVER;
	polHttps.fdwChecks          = dwCertFlags;
	polHttps.pwszServerName     = pwszServerName.get();

	CERT_CHAIN_POLICY_PARA policyPara;
	memset(&policyPara, 0, sizeof(policyPara));
	policyPara.cbSize = sizeof(policyPara);
	policyPara.pvExtraPolicyPara = &polHttps;

	CERT_CHAIN_POLICY_STATUS policyStatus;
	memset(&policyStatus, 0, sizeof(policyStatus));
	policyStatus.cbSize = sizeof(policyStatus);

	//checks a certificate chain to verify its validity,
	if (!CertVerifyCertificateChainPolicy(
						CERT_CHAIN_POLICY_SSL,
						pChainContext,
						&policyPara,
						&policyStatus)) 
	{
		status = ::GetLastError();
		Socket::AnalyserError(boost::format("Socket(%s) : clientVerifyCertificate(CertVerifyCertificateChainPolicy) :0x%x(%s)")
			% id
			% status
			% getErrorDescription(status));
		return status;
	}

	if (policyStatus.dwError)
	{
		//The certificate's CN name does not match the passed value
		if (_stricmp(Interface::global().mode().c_str(),"sofrel") == 0 && policyStatus.dwError == CERT_E_CN_NO_MATCH) 
		{		
			std::string subject = getCertificateName(pServerCert->pCertInfo->Subject);
			size_t found = subject.find("product.");
			if (found == std::string::npos)
			{
				status = policyStatus.dwError;
				Socket::AnalyserError(boost::format("Socket(%s) : clientVerifyCertificate(PolicyStatus) :Le nom CN du certificat n’est pas valide.")
					% id
					);
				return status;
			}
		}
		else 
		{
			status = policyStatus.dwError;
					Socket::AnalyserError(boost::format("Socket(%s) : clientVerifyCertificate(PolicyStatus) :0x%x(%s)")  
						% id
						% status
						% getErrorDescription(status));
			return status;
		}
	}

	if (!Interface::global().noCRL())
	{
		if (Interface::global().dynamicCRL())
		{
			if (!dynamicCRLCertificateValidation(pChainContext, status))
				return status;
		}
		else if (!staticCRLCertificateValidation(pServerCert, status))
			return status;
	}
	
	if (pChainContext) CertFreeCertificateChain(pChainContext);
	return status;
}

Action::Result SecureSocket::doRead(const std::string &data, const std::string &)
{
	return m_isServer ?
		doReadServer(data) :
		doReadClient(data);
}

Action::Result SecureSocket::doReadClient(const std::string &data)
{
	if(m_connected)
	{
		if(m_renegotiate)
		{
			Action::Result result = handshakeReadComplete(data);
			if (result == Action::Completed)
			{
				setRenegotiate(false);
				renegotiateComplete();
				return Action::Completed;
			}
			else if(result == Action::Failed)
			{
				setDoReadFailed(true);
				return Action::Failed;
			}
		}
		else
			startAction( new ActionSecureReceive(*this, data) );
	}
	else if(!data.empty())
	{
		Action::Result result = handshakeReadComplete(data);
		if (result == Action::Completed)
		{
			setConnected(true);
			return Action::Completed;
		}
		else if(result == Action::Failed)
		{
			setDoReadFailed(true);
			return Action::Failed;
		}
	}

	return Action::StillActive;
}

Action::Result SecureSocket::doReadServer(const std::string &data)
{
	if(m_accept)
		startAction( new ActionSecureReceive(*this, data) );
	else if(!data.empty())
	{
		Action::Result result = serverHandshakeReadComplete(data);
		if (result == Action::Completed)
		{
			setAccept(true);
			DevIOAnalyserMsg(DevIO::kit::FormatedString("Socket(%s): end of TLS negociation")
						% id );
			notifyUnsolicitedConnection( id.callAddress, id.handle);

			return Action::Completed;
		}
		else if(result == Action::Failed)
		{
			setDoReadFailed(true);
			return Action::Failed;
		}
	}

	return Action::StillActive;
}

Action::Result SecureSocket::doWrite()
{
	if((m_isServer && !m_accept) || 
		(!m_connected) ||
		(m_connected && m_renegotiate))
	{
		return Socket::doWrite();
	}

 	return SecureSend();
}

Action::Result SecureSocket::SecureReceive(void* lpBuf, int nBufLen, int& bufferLen, const std::string& data)
{
	m_dwDataLn = 0;
	m_dwBufDataLn = 0;

	if (m_dwReceiveBuffer) 
	{
		if ((DWORD)nBufLen < m_dwReceiveBuffer) 
		{
			bufferLen = nBufLen;
			CopyMemory(lpBuf, m_pbReceiveBuffer.get(), bufferLen);
			MoveMemory(m_pbReceiveBuffer.get(), m_pbReceiveBuffer.get() +bufferLen, m_dwReceiveBuffer -bufferLen);
			m_dwReceiveBuffer -= bufferLen;
		} 
		else
		{
			bufferLen = m_dwReceiveBuffer;
			CopyMemory(lpBuf, m_pbReceiveBuffer.get(), bufferLen);
			m_dwReceiveBuffer = 0;
		}
	} 
	else 
	{
		SecPkgContext_StreamSizes sizes;
		SECURITY_STATUS scRet = m_securityFunc.QueryContextAttributes(&m_hContext,SECPKG_ATTR_STREAM_SIZES,&sizes);
		if (scRet != SEC_E_OK) 
		{
			Socket::AnalyserError(boost::format("Socket(%s) : SecureReceive(QueryContextAttributes) :0x%x(%s)") 
				% id
				% scRet
				% getErrorDescription(scRet));
			return Action::Failed;
		}

		DWORD cbIoBufferLength = sizes.cbHeader + sizes.cbMaximumMessage + sizes.cbTrailer;

		if (!m_pbIoBuffer) 
			m_pbIoBuffer.reset(new BYTE[cbIoBufferLength]);

		m_pDataBuffer.reset(new BYTE[cbIoBufferLength]);
		m_dwBufDataLn = cbIoBufferLength;
		if (!m_pbIoBuffer.get() || !m_pDataBuffer.get()) 
		{
			Socket::AnalyserError(boost::format("Socket(%s) : SecureReceive(Empty Buffer) :0x%x(%s)") 
				% id
				% ERROR_OUTOFMEMORY
				% getErrorDescription(ERROR_OUTOFMEMORY));
			return Action::Failed;
		}

		return decryptReceivedData(lpBuf, nBufLen, bufferLen, data);
	}

	if (bufferLen >0)
	{
		size_t p = id.callAddress.rfind(' ');
		std::string callAddress = (boost::format("%s %s") % id.callAddress.substr(0, p) % m_port).str();

		traceData(DEVIO_ANALYSER_RECEIVE, callAddress.c_str(), (const char*)lpBuf, bufferLen);
		DevIOAnalyserClearError();
	}

	Socket::doRead(	std::string(reinterpret_cast<char *>(lpBuf),bufferLen));

	return Action::Completed;
}

Action::Result SecureSocket::decryptReceivedData(void* lpBuf, int nBufLen, int& bufferLen, const std::string& data)
{
	m_ioBuffer += data;
	memcpy(m_pbIoBuffer.get(), m_ioBuffer.data(), m_ioBuffer.size());
	m_cbIoBuffer = (DWORD)data.size();

	do {
		SecBuffer Buffers[4];
		Buffers[0].pvBuffer = m_pbIoBuffer.get();
		Buffers[0].cbBuffer = m_cbIoBuffer;
		Buffers[0].BufferType = SECBUFFER_DATA;
		Buffers[1].BufferType = SECBUFFER_EMPTY;
		Buffers[2].BufferType = SECBUFFER_EMPTY;
		Buffers[3].BufferType = SECBUFFER_EMPTY;

		SecBufferDesc Message;
		Message.ulVersion = SECBUFFER_VERSION;
		Message.cBuffers = 4;
		Message.pBuffers = Buffers;

		SECURITY_STATUS scRet = m_securityFunc.DecryptMessage(&m_hContext, &Message, 0, NULL);
		if (scRet == SEC_E_INCOMPLETE_MESSAGE)
			return Action::StillActive;
		else
			m_ioBuffer = "";

		if (scRet == SEC_I_CONTEXT_EXPIRED)
		{
			Socket::AnalyserError(boost::format("Socket(%s): decryptReceivedData(DecryptMessage) :0x%x(%s)")
				% id
				% scRet
				% getErrorDescription(scRet));
			return Action::Failed;
		}

		if (scRet != SEC_E_OK && scRet != SEC_I_RENEGOTIATE && scRet != SEC_I_CONTEXT_EXPIRED)
		{
			Socket::AnalyserError(boost::format("Socket(%s): decryptReceivedData(DecryptMessage) :0x%x(%s)")
				% id
				% scRet
				% getErrorDescription(scRet));
			return Action::Failed;
		}

		SecBuffer* pDataBuffer = NULL;
		SecBuffer* pExtraBuffer = NULL;
		for (int i = 1; i < 4; i++)
		{
			if (pDataBuffer == NULL && Buffers[i].BufferType == SECBUFFER_DATA)
			{
				pDataBuffer = &Buffers[i];
			}
			if (pExtraBuffer == NULL && Buffers[i].BufferType == SECBUFFER_EXTRA)
			{
				pExtraBuffer = &Buffers[i];
			}
		}

		if (pDataBuffer)
		{
			if ((m_dwDataLn + (pDataBuffer->cbBuffer)) > m_dwBufDataLn)
			{
				std::auto_ptr<BYTE> newDataBuffer(new BYTE[m_dwBufDataLn + (pDataBuffer->cbBuffer)]);
				CopyMemory(newDataBuffer.get(), m_pDataBuffer.get(), m_dwDataLn);
				m_pDataBuffer.swap(boost::shared_array<BYTE>(newDataBuffer.get()));
				m_dwBufDataLn = m_dwBufDataLn + (pDataBuffer->cbBuffer);
			}

			CopyMemory(m_pDataBuffer.get() + m_dwDataLn, pDataBuffer->pvBuffer, pDataBuffer->cbBuffer);
			m_dwDataLn += pDataBuffer->cbBuffer;
		}

		// Move any "extra" data to the input buffer.
		if (pExtraBuffer)
		{
			MoveMemory(m_pbIoBuffer.get(),
				pExtraBuffer->pvBuffer,
				pExtraBuffer->cbBuffer);
			m_cbIoBuffer = pExtraBuffer->cbBuffer;
			continue;
		}
		else
			m_cbIoBuffer = 0;

		// The server wants to perform another handshake sequence.
		if (scRet == SEC_I_RENEGOTIATE)
		{
			setRenegotiate(true);
			return Action::StillActive;
		}

		break;

	} while (true);

	if (m_dwDataLn)
	{
		if (m_dwDataLn > (DWORD)nBufLen)
		{
			m_dwReceiveBuffer = m_dwDataLn - ((DWORD)(nBufLen));
			m_pbReceiveBuffer.reset(new BYTE[m_dwReceiveBuffer]);

			CopyMemory(lpBuf, m_pDataBuffer.get(), nBufLen);
			bufferLen = nBufLen;
			CopyMemory(m_pbReceiveBuffer.get(), m_pDataBuffer.get() + nBufLen, m_dwReceiveBuffer);
		}
		else
		{
			CopyMemory(lpBuf, m_pDataBuffer.get(), m_dwDataLn);
			bufferLen = m_dwDataLn;
		}
	}

	if (bufferLen > 0)
	{
		size_t p = id.callAddress.rfind(' ');
		std::string callAddress = (boost::format("%s %s") % id.callAddress.substr(0, p) % m_port).str();

		traceData(DEVIO_ANALYSER_RECEIVE, callAddress.c_str(), (const char*)lpBuf, bufferLen);
		DevIOAnalyserClearError();
	}

	Socket::doRead(std::string(reinterpret_cast<char*>(lpBuf), bufferLen));

	return Action::Completed;
}

void SecureSocket::renegotiateComplete()
{
	if (m_extraBuffer.pvBuffer)  // Move any "extra" data to the input buffer.
	{
		MoveMemory(m_pbIoBuffer.get(), m_extraBuffer.pvBuffer, m_extraBuffer.cbBuffer);
		m_cbIoBuffer = m_extraBuffer.cbBuffer;
		m_ioBuffer = std::string((char*)m_pbIoBuffer.get(),m_cbIoBuffer);
	}

	if (m_extraBuffer.pvBuffer) delete [] m_extraBuffer.pvBuffer;
}

Action::Result SecureSocket::SecureSend()
{
	if (m_dataToSend.empty()) 
		return Action::Completed;
	
	//check the maximum size that can be encrypted.
	SecPkgContext_StreamSizes sizes;
	SECURITY_STATUS scRet = m_securityFunc.QueryContextAttributes(&m_hContext, SECPKG_ATTR_STREAM_SIZES, &sizes);
	if (scRet != SEC_E_OK) 
	{
		Socket::AnalyserError(boost::format("Socket(%s) : SecureSend(QueryContextAttributes) :0x%x(%s)") 
			% id
			% scRet
			% getErrorDescription(scRet));
		return Action::Failed;
	}
	DWORD cbIoBufferLength = sizes.cbHeader + sizes.cbMaximumMessage + sizes.cbTrailer;

	std::auto_ptr<BYTE> pbIoBuffer( new BYTE[cbIoBufferLength] );
	if (!pbIoBuffer.get()) 
	{
		Socket::AnalyserError(boost::format("Socket(%s) : SecureSend(Empty Buffer) :0x%x(%s)") 
			% id
			% ERROR_OUTOFMEMORY
			% getErrorDescription(ERROR_OUTOFMEMORY));
		return Action::Failed;
	}

	PBYTE pbMessage = pbIoBuffer.get() + sizes.cbHeader;
	DWORD dwAvaLn = sizes.cbMaximumMessage;

	ZeroMemory(pbIoBuffer.get(), cbIoBufferLength);
	DWORD dwCurrLn = ((DWORD)m_dataToSend.size()) > dwAvaLn ? dwAvaLn : (((DWORD)m_dataToSend.size()));

	CopyMemory(pbMessage,((BYTE*)m_dataToSend.data()),dwCurrLn);

	m_dataToSend.erase(0, dwCurrLn);			
	DWORD cbMessage = dwCurrLn;

	SecBuffer Buffers[4];
	Buffers[0].pvBuffer     = pbIoBuffer.get();
	Buffers[0].cbBuffer     = sizes.cbHeader;			// length of header
	Buffers[0].BufferType   = SECBUFFER_STREAM_HEADER;
	Buffers[1].pvBuffer     = pbMessage;
	Buffers[1].cbBuffer     = cbMessage;				// length of the message
	Buffers[1].BufferType   = SECBUFFER_DATA;
	Buffers[2].pvBuffer     = pbMessage + cbMessage;
	Buffers[2].cbBuffer     = sizes.cbTrailer;			// length of the trailor
	Buffers[2].BufferType   = SECBUFFER_STREAM_TRAILER;
	Buffers[3].pvBuffer		= SECBUFFER_EMPTY;
	Buffers[3].cbBuffer     = SECBUFFER_EMPTY;          // length of buffer 4
	Buffers[3].BufferType   = SECBUFFER_EMPTY;  

	SecBufferDesc Message;
	Message.ulVersion       = SECBUFFER_VERSION;
	Message.cBuffers        = 4;
	Message.pBuffers        = Buffers;

	size_t p = id.callAddress.rfind(' ');
	std::string callAddress = (boost::format("%s %s")
		% id.callAddress.substr(0, p)
		% m_port).str();

	traceData(DEVIO_ANALYSER_SEND, callAddress.c_str(), (const char*)pbMessage, (USHORT)cbMessage);
	if ( m_currentConnectionInfos.sChannelParameters.ulInactivityDetectionDelay )
		m_timerActivity.restart();

	// Encrypt the plaintext message.
	scRet = m_securityFunc.EncryptMessage(&m_hContext, 0, &Message, 0);
	if (FAILED(scRet)) 
	{
		Socket::AnalyserError(boost::format("Socket(%s) : SecureSend(EncryptMessage) :0x%x(%s)") 
			% id
			% scRet
			% getErrorDescription(scRet));
		return Action::Failed;
	}

	//send encrypted data
	m_dataToSend += std::string((const char *)(pbIoBuffer.get()),Buffers[0].cbBuffer + Buffers[1].cbBuffer + Buffers[2].cbBuffer);
	return Socket::doWrite();
}

Action::Result SecureSocket::doPostAccept(SOCKET s, const std::string& hostname, short localport, sockaddr_in f)
{
	SocketId socketId("", ++m_nextHandle);
	if ( ( s = Interface::global().socketManager().registerSocket( s, hostname, m_port, socketId, m_istls) ) == INVALID_SOCKET )
		return Action::Failed;

	
	Socket::AnalyserMsg(boost::format( "Socket(%s) : Accepting new secure connection on %d => %d (remote port %u)") % socketId % m_realSocket % s % localport );
	SocketAutoErasePtr socket = Interface::global().sockets.findOrCreate( socketId );

	if (socket->connected())
	{
		Socket::AnalyserError(boost::format( "Socket(%s) : Another connection is already active on socket %s") 
			% socketId 
			% socket->realSocket() );
		Interface::global().socketManager().closeSocket(s, socketId);
		return Action::Failed;
	}

	socket->initialize( *this, m_port, s );

	UINT32 ignoredAddress, ignoredAddressMask;
	Interface::global().ignoredCallers(ignoredAddress, ignoredAddressMask);
	if (ignoredAddress != 0 && (f.sin_addr.S_un.S_addr & ignoredAddressMask) == ignoredAddress)
		socket->ignored(true);

	Action::Result result = socket.as(*this)->initAccept(m_cert);
	if (result == Action::Failed)
		return Action::Failed;

	if (Interface::global().overlapped())
		socket->doRead();

	if (socket->ignored())
	{
		Socket::AnalyserMsg(boost::format("Socket(%s): Unsolicited connection ignored for %s (%s)")
			% id % socketId.callAddress % socketId.handle);
		return Action::Completed;
	}
	return Action::Completed;
}

Action::Result SecureSocket::initAccept(const std::string& cert)
{
	m_initContext = true;
	m_isServer = true;
	m_cbIoBuffer = 0;
	m_ioBuffer = "";

	if (!loadSecurityLibrary())
		return Action::Failed;
	std::string certChaine = cert.empty() ? Interface::global().certChaine() : cert;
	if (certChaine.empty())
	{
		DevIOAnalyserError(DevIO::kit::FormatedString("Socket(%s): initAccept(Empty Certificate Name) :0x%x(%s)")
			% id
			% ERROR_NO_SUCH_USER
			% getErrorDescription(ERROR_NO_SUCH_USER));
		return Action::Failed;
	}

	return findCertificate(certChaine);
 }

Action::Result SecureSocket::serverHandshakeReadComplete(const std::string& receivedData)
{
   DWORD dwSSPIFlags = ISC_REQ_SEQUENCE_DETECT	|
						ISC_REQ_REPLAY_DETECT	|
						ISC_REQ_CONFIDENTIALITY	|
						ISC_RET_EXTENDED_ERROR	|
						ISC_REQ_ALLOCATE_MEMORY	|
						ISC_REQ_STREAM;

	// The client is required to supply a certificate to be used for client authentication.
	if (m_connected && (Interface::global().manualCredValidation() || (_stricmp(Interface::global().mode().c_str(),"sofrel") == 0)))
		dwSSPIFlags |= ASC_REQ_MUTUAL_AUTH;

	m_ioBuffer += receivedData;

	UCHAR ioBuffer[IO_BUFFER_SIZE];
	memcpy(ioBuffer , m_ioBuffer.data(),m_ioBuffer.size());
	m_cbIoBuffer+=  (DWORD)receivedData.size();

	SECURITY_STATUS scRet = SEC_I_CONTINUE_NEEDED;
	while((scRet == SEC_I_CONTINUE_NEEDED		||
		scRet  == SEC_E_INCOMPLETE_MESSAGE		||
		scRet  == SEC_I_INCOMPLETE_CREDENTIALS))
	{

		if(m_cbIoBuffer == 0)
			return Action::StillActive;

		 // Provide Schannel with the remote host's handshake data
		SecBuffer inBuffers[2];
		inBuffers[0].pvBuffer   = ioBuffer;
		inBuffers[0].cbBuffer   = m_cbIoBuffer;
		inBuffers[0].BufferType = SECBUFFER_TOKEN;
		inBuffers[1].pvBuffer   = NULL;
		inBuffers[1].cbBuffer   = 0;
		inBuffers[1].BufferType = SECBUFFER_EMPTY; //Undefined,

		SecBufferDesc inBuffer;
		inBuffer.cBuffers       = 2;
		inBuffer.pBuffers       = inBuffers;
		inBuffer.ulVersion      = SECBUFFER_VERSION;

		// We let Schannel allocate the output buffer for us
		SecBuffer outBuffers[1];
		outBuffers[0].pvBuffer  = NULL;
		outBuffers[0].BufferType= SECBUFFER_TOKEN; //Security token
		outBuffers[0].cbBuffer  = 0;

		SecBufferDesc outBuffer;
		outBuffer.cBuffers      = 1;
		outBuffer.pBuffers      = outBuffers;
		outBuffer.ulVersion     = SECBUFFER_VERSION;

		TimeStamp expiry;
		DWORD dwSSPIOutFlags;
		if(m_initContext)
		{
			 m_initContext = false;
			 scRet = m_securityFunc.AcceptSecurityContext(
												&m_hCreds,
												NULL,
												&inBuffer,
												dwSSPIFlags,
												SECURITY_NATIVE_DREP,
												&m_hContext,
												&outBuffer,
												&dwSSPIOutFlags,
												&expiry);
		}
		else
		{
			 scRet = m_securityFunc.AcceptSecurityContext(
												&m_hCreds,
												&m_hContext,
												&inBuffer,
												dwSSPIFlags,
												SECURITY_NATIVE_DREP,
												NULL,
												&outBuffer,
												&dwSSPIOutFlags,
												&expiry);
		
		}

		if (scRet == SEC_E_OK || scRet == SEC_I_CONTINUE_NEEDED	 ||
			   FAILED(scRet) && (dwSSPIOutFlags & ISC_RET_EXTENDED_ERROR)) 
		{
			if (outBuffers[0].cbBuffer != 0 && outBuffers[0].pvBuffer != NULL) 
			{
				m_dataToSend += std::string((const char *)(outBuffers[0].pvBuffer),outBuffers[0].cbBuffer);
				Socket::doWrite();
				/*
				* Free output buffer.
				*/
				m_securityFunc.FreeContextBuffer(outBuffers[0].pvBuffer);
				outBuffers[0].pvBuffer = NULL;
			}
		}

		if (scRet == SEC_E_INCOMPLETE_MESSAGE)  // we need to read more data from the server.
			return Action::StillActive;
		else
			m_ioBuffer ="";

		if (scRet == SEC_E_OK) 
		{
			if (inBuffers[1].BufferType == SECBUFFER_EXTRA) 
			{
			  // Save this data for later.
				 MoveMemory(ioBuffer,
						   ioBuffer + (m_cbIoBuffer - inBuffers[1].cbBuffer),
						   inBuffers[1].cbBuffer);

				 m_cbIoBuffer = inBuffers[1].cbBuffer;
				 m_ioBuffer = std::string(reinterpret_cast<char*>(ioBuffer),m_cbIoBuffer);
			} 
			else 
				m_cbIoBuffer = 0;

			break;
		}
		else if (FAILED(scRet) && (scRet != SEC_E_INCOMPLETE_MESSAGE)) 
		{
			Socket::AnalyserError(boost::format("Socket(%s) : ServerHandshakeLoop :0x%x(%s)") 
				% id
				% scRet
				% getErrorDescription(scRet));
			return Action::Failed;
		}

		if ( scRet != SEC_E_INCOMPLETE_MESSAGE && scRet != SEC_I_INCOMPLETE_CREDENTIALS) 
		{
			if ( inBuffers[1].BufferType == SECBUFFER_EXTRA ) 
			{
				memcpy(ioBuffer,
					   (LPBYTE) (ioBuffer + (m_cbIoBuffer - inBuffers[1].cbBuffer)),
						inBuffers[1].cbBuffer);
				m_cbIoBuffer = inBuffers[1].cbBuffer;
				m_ioBuffer = std::string(reinterpret_cast<char*>(ioBuffer),m_cbIoBuffer);
			} 
			else 
			{
				m_cbIoBuffer = 0;
			}
		}
	}

	if(Interface::global().manualCredValidation() || (_stricmp(Interface::global().mode().c_str(),"sofrel") == 0))
		return completeServerHandshake();

	return Action::Completed;
}

Action::Result SecureSocket::completeServerHandshake()
{
	if (!m_connected)
		return Action::Completed;

	PCCERT_CONTEXT pRemoteCertContext = NULL;
	SECURITY_STATUS scRet = m_securityFunc.QueryContextAttributes(&m_hContext, SECPKG_ATTR_REMOTE_CERT_CONTEXT,(PVOID)&pRemoteCertContext);
	if (scRet != SEC_E_OK) 
	{
		Socket::AnalyserError(boost::format("Socket(%s) : completeServerHandshake(QueryContextAttributes) :0x%x(%s)") 
			% id
			% scRet
			% getErrorDescription(scRet));
		return Action::Failed;
	} 
	else 
	{
		scRet = serverVerifyCertificate(pRemoteCertContext, 0);
		if (scRet) 
		{
			Socket::AnalyserError(boost::format("Socket(%s) : completeServerHandshake(ServerVerifyCertificate) :0x%x(%s)") 
				% id
				% scRet
				% getErrorDescription(scRet));

			CertFreeCertificateContext(pRemoteCertContext);
			return Action::Failed;
		}	
	}

	CertFreeCertificateContext(pRemoteCertContext);
	return Action::Completed;
}

DWORD SecureSocket::serverVerifyCertificate(PCCERT_CONTEXT pServerCert, DWORD dwCertFlags)
{
	DWORD status = SEC_E_OK;
	if (pServerCert == NULL) 
	{
		status = SEC_E_WRONG_PRINCIPAL;
		Socket::AnalyserError(boost::format("Socket(%s) : ServerVerifyCertificate(Empty Cert) :0x%x(%s)") 
			% id
			% status
			% getErrorDescription(status));
		return status;
	}

	// trace the certificate informations (remote certificate)
	certificateDbgInformations(pServerCert, true);

	int iRc = CertVerifyTimeValidity(NULL, pServerCert->pCertInfo);
	if(iRc != 0)
	{
		status = SEC_E_CERT_EXPIRED;
		Socket::AnalyserError(boost::format("Socket(%s) : ServerVerifyCertificate(CertVerifyTimeValidity) :0x%x(%s)") 
			% id
			% status
			% getErrorDescription(status));
		return status;
	}

	CERT_CHAIN_PARA chainPara;
	ZeroMemory(&chainPara, sizeof(chainPara));
	chainPara.cbSize = sizeof(chainPara);

	 PCCERT_CHAIN_CONTEXT pChainContext = NULL;
	if (!CertGetCertificateChain(
							NULL,
							pServerCert,
							NULL,
							NULL,
							&chainPara,
							0,
							NULL,
							&pChainContext)) 
	{
		status = ::GetLastError();
		Socket::AnalyserError(boost::format("Socket(%s) : ServerVerifyCertificate(CertGetCertificateChain) :0x%x(%s)") 
			% id
			% status
			% getErrorDescription(status));
		return status;
	}

	HTTPSPolicyCallbackData polHttps;
	ZeroMemory(&polHttps, sizeof(HTTPSPolicyCallbackData));
	polHttps.cbStruct           = sizeof(HTTPSPolicyCallbackData);
	polHttps.dwAuthType         = AUTHTYPE_CLIENT;
	polHttps.fdwChecks          = dwCertFlags;
	polHttps.pwszServerName     = NULL;

	CERT_CHAIN_POLICY_PARA policyPara;
	memset(&policyPara, 0, sizeof(policyPara));
	policyPara.cbSize            = sizeof(policyPara);
	policyPara.pvExtraPolicyPara = &polHttps;
	
	CERT_CHAIN_POLICY_STATUS policyStatus;
	memset(&policyStatus, 0, sizeof(policyStatus));
	policyStatus.cbSize = sizeof(policyStatus);

	//checks a certificate chain to verify its validity,
	if (!CertVerifyCertificateChainPolicy(
							CERT_CHAIN_POLICY_SSL,//Implements the SSL client/server chain policy verification checks
							pChainContext,
							&policyPara,
							&policyStatus)) 
	{
		status = ::GetLastError();
		Socket::AnalyserError(boost::format("Socket(%s) : ServerVerifyCertificate(CertVerifyCertificateChainPolicy) :0x%x(%s)") 
			% id
			% status
			% getErrorDescription(status));
		return status;
	}

	if (policyStatus.dwError) 
	{
		status = policyStatus.dwError;
		Socket::AnalyserError(boost::format("Socket(%s) : ServerVerifyCertificate(policyStatus) :0x%x(%s)")  
			% id
			% status
			% getErrorDescription(status));
		return status;
	}

	if (!Interface::global().noCRL())
	{
		if (Interface::global().dynamicCRL())
		{
			if (!dynamicCRLCertificateValidation (pChainContext,status))
				return status;
		}
		else if (!staticCRLCertificateValidation (pServerCert,status))
			return status;
	}

	if (pChainContext) 
	{
		CertFreeCertificateChain(pChainContext);
	}
	return status;
}

bool SecureSocket::staticCRLCertificateValidation(PCCERT_CONTEXT pServerCert, DWORD& status)
{
	HCERTSTORE hCertStore;
	if (!(hCertStore = CertOpenStore(CERT_STORE_PROV_SYSTEM,
		0, //Only applicable when the CERT_STORE_PROV_MSG, CERT_STORE_PROV_PKCS7, or CERT_STORE_PROV_FILENAME provider type is specified.
		NULL,
		Interface::global().localMachine() != 0 ? CERT_SYSTEM_STORE_LOCAL_MACHINE : CERT_SYSTEM_STORE_CURRENT_USER,
		L"ROOT")))
	{
		status = SEC_E_NO_CREDENTIALS;
		Socket::AnalyserError(boost::format("Socket(%s): staticCRLCertificateValidation(CertOpenStore) :0x%x(%s)")
			% id
			% status
			% getErrorDescription(status));
		return false;
	}

	DWORD dwFlags = CERT_STORE_REVOCATION_FLAG | CERT_STORE_SIGNATURE_FLAG | CERT_STORE_TIME_VALIDITY_FLAG;
	PCCERT_CONTEXT pIssuerContext = NULL;
	if (!(pIssuerContext = CertGetIssuerCertificateFromStore(hCertStore,
		pServerCert,
		0,
		&dwFlags)))
	{
		status = ::WSAGetLastError();
		Socket::AnalyserError(boost::format("Socket(%s): staticCRLCertificateValidation(CertGetIssuerCertificateFromStore) :0x%x(%s)")
			% id
			% status
			% getErrorDescription(status));
		CertFreeCertificateContext(pIssuerContext);
		return false;
	}

	PCCRL_CONTEXT crl;
	if (!(crl = CertFindCRLInStore(hCertStore,
		pIssuerContext->dwCertEncodingType,
		CRL_FIND_ISSUED_BY_SIGNATURE_FLAG,
		CRL_FIND_ISSUED_BY, //Searches for the next CRL in the store matching the issuer in the CERT_CONTEXT.
		pIssuerContext,
		NULL)))
	{
		status = ::WSAGetLastError();
		Socket::AnalyserError(boost::format("Socket(%s): staticCRLCertificateValidation(CertFindCRLInStore) :0x%x(%s)")
			% id
			% status
			% getErrorDescription(status));
		CertFreeCertificateContext(pIssuerContext);
		return false;
	}

	int iRc = CertVerifyCRLTimeValidity(NULL, crl->pCrlInfo); // sofrel mode use the revocation list despite its expiry.
	if ((iRc != 0) && _stricmp(Interface::global().mode().c_str(), "sofrel") != 0)
	{
		status = SEC_E_CERT_EXPIRED;
		Socket::AnalyserError(boost::format("Socket(%s): staticCRLCertificateValidation(CertVerifyCRLTimeValidity) :0x%x(%s)")
			% id
			% status
			% getErrorDescription(status));
		CertFreeCertificateContext(pIssuerContext);
		return false;
	}

	if (!CertVerifyCRLRevocation(X509_ASN_ENCODING | PKCS_7_ASN_ENCODING,
		pServerCert->pCertInfo,
		1,
		(PCRL_INFO*)&crl->pCrlInfo))
	{
		// Le certificat est dans CRL 
		status = CRYPT_E_REVOKED;
		Socket::AnalyserError(boost::format("Socket(%s): staticCRLCertificateValidation(CertVerifyCRLRevocation) :0x%x(%s)")
			% id
			% status
			% getErrorDescription(status));
		CertFreeCertificateContext(pIssuerContext);
		return false;
	}

	CertFreeCertificateContext(pIssuerContext);
	return true;
}

bool SecureSocket::dynamicCRLCertificateValidation (PCCERT_CHAIN_CONTEXT pChainContext,DWORD & status)
{
	PCERT_CONTEXT *pCerts = new PCERT_CONTEXT[pChainContext->cChain];

	for (DWORD i = 0; i < pChainContext->cChain; i++) 
	{
		pCerts[i] = (PCERT_CONTEXT)(pChainContext->rgpChain[i]->rgpElement[0]->pCertContext);
	}

	CERT_REVOCATION_STATUS revStat;
	revStat.cbSize = sizeof(CERT_REVOCATION_STATUS);

	BOOL bRc = CertVerifyRevocation(X509_ASN_ENCODING | PKCS_7_ASN_ENCODING,
									CERT_CONTEXT_REVOCATION_TYPE,
									pChainContext->cChain,
									(void **)pCerts,
									CERT_VERIFY_REV_CHAIN_FLAG,
									NULL,
									&revStat);
	if (!bRc) 
	{
		status = revStat.dwError;
		Socket::AnalyserError(boost::format("Socket(%s) : dynamicCRLCertificateValidation(CertVerifyRevocation) :0x%x(%s)") 
			% id
			% revStat.dwError
			% getErrorDescription(revStat.dwError));
		return false;
	}

	delete [] pCerts;
	return true;
}

Action::Result SecureSocket::secureDisconnection()
{
	// Notify schannel that we are about to close the connection.
	DWORD dwType = SCHANNEL_SHUTDOWN;

	SecBuffer outBuffers[1];
	outBuffers[0].pvBuffer = &dwType;
	outBuffers[0].BufferType = SECBUFFER_TOKEN;
	outBuffers[0].cbBuffer = sizeof(dwType);

	SecBufferDesc outBuffer;
	outBuffer.cBuffers = 1;
	outBuffer.pBuffers = outBuffers;
	outBuffer.ulVersion = SECBUFFER_VERSION;


	DWORD status = m_securityFunc.ApplyControlToken(&m_hContext, &outBuffer);

	if (FAILED(status))
	{
		Socket::AnalyserError(boost::format("Socket(%s) : secureDisconnection(FAILED) :0x%x(%s)")
			% id
			% status
			% getErrorDescription(status));
		return Action::Failed;
	}

	DWORD dwSSPIFlags = ISC_REQ_SEQUENCE_DETECT |
				ISC_REQ_REPLAY_DETECT	|
				ISC_REQ_CONFIDENTIALITY	|
				ISC_RET_EXTENDED_ERROR	|
				ISC_REQ_ALLOCATE_MEMORY	|
				ISC_REQ_STREAM;

	// Client only.
	// Prevent Schannel from validating the received server certificate chain.
	if (!m_isServer && (Interface::global().manualCredValidation() || (_stricmp(Interface::global().mode().c_str(),"sofrel") == 0)))
		dwSSPIFlags |= ISC_REQ_MANUAL_CRED_VALIDATION;

	outBuffers[0].pvBuffer = NULL;
	outBuffers[0].BufferType = SECBUFFER_TOKEN;
	outBuffers[0].cbBuffer = 0;

	outBuffer.cBuffers = 1;
	outBuffer.pBuffers = outBuffers;
	outBuffer.ulVersion = SECBUFFER_VERSION;


	DWORD dwSSPIOutFlags;
	TimeStamp tsExpiry;
	if (!m_isServer)
	{
		status = m_securityFunc.InitializeSecurityContext(&m_hCreds,
					&m_hContext,
					NULL,
					dwSSPIFlags,
					0,
					SECURITY_NATIVE_DREP,
					NULL,
					0,
					&m_hContext,
					&outBuffer,
					&dwSSPIOutFlags,
					&tsExpiry);

		if (FAILED(status)) 
		{
			Socket::AnalyserError(boost::format("Socket(%s) : secureDisconnection(InitializeSecurityContext) :0x%x(%s)")
				% id
				% status
				% getErrorDescription(status));
			return Action::Failed;
		}
	}
	else
	{
		status = m_securityFunc.AcceptSecurityContext(&m_hCreds,
					&m_hContext,
					NULL,
					dwSSPIFlags,
					SECURITY_NATIVE_DREP,
					NULL,
					&outBuffer,
					&dwSSPIOutFlags,
					&tsExpiry);

		if (FAILED(status)) 
		{
			Socket::AnalyserError(boost::format("Socket(%s) : secureDisconnection(AcceptSecurityContext) :0x%x(%s)")
				% id
				% status
				% getErrorDescription(status));
			return Action::Failed;
		}
	}

	PBYTE pbMessage = (BYTE *)(outBuffers[0].pvBuffer);
	DWORD cbMessage = outBuffers[0].cbBuffer;
	if (pbMessage != NULL && cbMessage != 0) 
	{
		// Send the close notify message to the server/client
		Socket::AnalyserMsg(boost::format("Socket(%s) : secureDisconnection(Send the close notify message)") % id);
		m_dataToSend += std::string(reinterpret_cast<char *>(pbMessage),cbMessage);
		Socket::doWrite();
		m_securityFunc.FreeContextBuffer(pbMessage);
		return Action::StillActive;
	}

	return Action::Completed;
}

bool SecureSocket::close()
{
	if (Socket::close())
	{
		Socket::AnalyserMsg(boost::format("Socket(%s) : close(Delete security context)") % id);
		 // Free the security context
		m_securityFunc.DeleteSecurityContext(&m_hContext);

		return true;
	}

	return false;
}

std::string SecureSocket::getErrorDescription( DWORD error_code)
{
	LPVOID message_buffer = NULL;

	::FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM,
					NULL,
					error_code,
					MAKELANGID( LANG_NEUTRAL, SUBLANG_SYS_DEFAULT ),
					(LPTSTR) &message_buffer,
					0,
					NULL );

	std::string error_string = (LPCTSTR) message_buffer;

	::LocalFree( message_buffer );
	message_buffer = NULL;

	if (error_string.length() == 0 ) 
		error_string = "Unknown error.";

	error_string.erase(error_string.find_last_not_of("\r\n")+1);

	return error_string;
}
} }
