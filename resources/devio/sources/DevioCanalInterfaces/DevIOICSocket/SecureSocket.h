//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icsocket_SecureSocket_h_
#define _icsocket_SecureSocket_h_

#include "Socket.h"

#include <wincrypt.h>
#include <schannel.h>

// boost
#include <boost/shared_array.hpp>

#define IO_BUFFER_SIZE  0x10000

namespace DevIO { namespace ICSocket
{
	class AutoSecureAddrInfo;
	class SecureSocket :public Socket
	{
		public:
			struct CertificateInfo {
				CertificateInfo() {}
				PCCRYPT_OID_INFO pOidInfo;
				std::string algorithm;
				unsigned long publicKeyLength;
			};

			SecureSocket(const SocketId& aId);
			~SecureSocket();

			virtual Action::Result doRead(const std::string& d, const std::string&);
			virtual Action::Result doWrite();
			virtual Action::Result doPostAccept(SOCKET s, const std::string& hostname, short localport, sockaddr_in f);

			virtual Action::Result secureDisconnection();
			virtual Action::Result secureConnect();

			virtual bool close();

		private:
			virtual Action::Result decryptReceivedData(void* lpBuf, int nBufLen, int& bufferLen, const std::string& data);
			virtual Action::Result SecureReceive(void* lpBuf, int nBufLen, int& bufferLen, const std::string& data);
			Action::Result SecureSend();
			Action::Result findCertificate(const std::string& cert = "");

			bool staticCRLCertificateValidation(PCCERT_CONTEXT pServerCert, DWORD& Status);
			bool dynamicCRLCertificateValidation(PCCERT_CHAIN_CONTEXT pChainContext, DWORD& Status);
			bool loadSecurityLibrary();
			bool openCertificateStore();
			std::string getErrorDescription(DWORD error_code);
			std::string getCertificateName(CERT_NAME_BLOB name, DWORD strType = CERT_X500_NAME_STR);
			std::string getCertificateDate(FILETIME ftime);
			void getCertificateInfo(PCCERT_CONTEXT pCertContext, CertificateInfo& certInfo);

			DWORD clientVerifyCertificate(PCCERT_CONTEXT pServerCert, const TCHAR* pszServerName, DWORD dwCertFlags);
			DWORD serverVerifyCertificate(PCCERT_CONTEXT pServerCert, DWORD dwCertFlags);
			Action::Result clientHandshake();
			Action::Result handshakeReadComplete(const std::string& receivedData);
			Action::Result completeHandshake();
			Action::Result serverHandshakeReadComplete(const std::string& receivedData);
			Action::Result completeServerHandshake();
			Action::Result initAccept(const std::string& cert);
			Action::Result doReadClient(const std::string& data);
			Action::Result doReadServer(const std::string& data);
			void renegotiateComplete();
			void certificateDbgInformations(PCCERT_CONTEXT pCertContext, bool remote = false);

			HMODULE m_hSecurity;
			SecurityFunctionTable m_securityFunc;
			HCERTSTORE m_hCertStore;
			PCCERT_CONTEXT m_pCertContext;
			CredHandle	m_hCreds;
			CtxtHandle	m_hContext;

			boost::shared_array<BYTE> m_pbIoBuffer;
			boost::shared_array<BYTE> m_pDataBuffer;
			boost::shared_array<BYTE> m_pbReceiveBuffer;
			DWORD m_dwDataLn;
			DWORD m_dwBufDataLn;
			DWORD m_cbIoBuffer;
			DWORD m_dwReceiveBuffer;
			SecBuffer m_extraBuffer;

			std::string m_serverName;
			std::string	m_ioBuffer;
			bool m_isServer;
			bool m_initContext;
	};
}}
#endif // _icsocket_SecureSocket_h_
