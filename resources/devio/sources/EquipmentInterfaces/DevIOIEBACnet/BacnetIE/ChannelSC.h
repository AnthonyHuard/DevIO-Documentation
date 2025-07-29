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

#ifndef _bacnetie_ChannelSC_h_
#define _bacnetie_ChannelSC_h_

#include "BACnetIE/Error.h"
#include "BACnetIE/Address.h"
#include "BACnetIE/LayerStackId.h"
#include "BACnetIE/Lock.h"

#include "DevIoKitAutoRequest.h"
#include "DevIoKitTime.h"
#include "DevIOKitThreads.h"
#include <WinHttp.h>
#include <map>
#include <set>
#include <unordered_map>
#include <unordered_set>

namespace DevIO { namespace BACnetIE {

	class EventTimerChannelSC;

	class ChannelSC
	{
		public:
			typedef DevIOSharedPtr<ChannelSC> Ptr;
			typedef std::map<std::string, std::string> RequesterMap;

			struct CertificateInfo {
				CertificateInfo() {}
				PCCRYPT_OID_INFO pOidInfo;
				std::string algorithm;
				unsigned long publicKeyLength;
			};

			struct BACSCNode
			{
				BACSCNode() { messageId = 0; };
				BACSCNode(unsigned short b, unsigned short n, const std::string& u, const std::string& v, bool h) : maxBvlc(b), maxNpdu(n), isHub(h), uuid(u), vmac(v)
				{ messageId = 0;};
				BACSCNode(std::string v, std::string u, unsigned short b, unsigned short n, unsigned short i, bool h) : vmac(v), uuid(u), maxBvlc(b), maxNpdu(n), messageId(i) , isHub(h) {}

				std::string vmac;	///< The VMAC address of the requesting node
				std::string uuid;	///< The device UUID of the requesting node
				///< The VMAC address of the accepting node
				std::string acceptingNodeVmac;
				///< The device UUID of the node in the network port that contains the hub function
				std::string acceptingNodeUUID;
				unsigned short maxBvlc;	///< The maximum BVLC message size 
				unsigned short maxNpdu;	///< The maximum NPDU message size
				/// To allow for matching the BVLC messages sent with response BVLC messages received, the message ID may be 
				/// selected to be unique among all pending initiated BVLC messages
				unsigned short messageId;	///<The message identifier of the message for which this
											///< message is the result
				bool isHub;
			};

			ChannelSC(Address urlAddressP, Address urlAddressF);
			~ChannelSC();

			HINTERNET webSocketHandle()
				{ return m_hWebSocketHandle; }

			bool connected() const { return m_connected; }
			Address urlAddressP() const { return m_urlAddressP; }
			Address urlAddressF() const { return m_urlAddressF; }
			BACSCNode node() const { return m_bsc; }

			bool bacnetSCAddressResolution(const std::string& requester, const std::string& destVMAC);
			void webSocketConnect(const std::string& requester, bool hub = true);
			void websocketClose();

			void sendTo(const LayerStackId& layerStackId, const std::string& destination, const std::string& data);

			typedef std::set<std::string> BacnetSecureEquipments;
			BacnetSecureEquipments bacnetSecureEquipments;

		private:
			DWORD receiveProcessing(LPVOID unused);

			void startTimer(unsigned long delay);
			void stopTimer();
			void timerTimeout(const DevIOTimerEvent& event);
			void resultAckPdu(unsigned short ack, unsigned short bvlcFonctionResult);
			void decodeConnectionAcceptPdu(std::vector<unsigned char> payload, const std::string& originatingVirtualAddress,
				unsigned short messageId, unsigned short headerOptionType, unsigned short mustUnderstand);
			void replaceAll(std::string& str, const std::string& from, const std::string& to);
			void certificateDbgInformations(PCCERT_CONTEXT pCertContext, bool remote= false);
			void getCertificateInfo(PCCERT_CONTEXT pCertContext, CertificateInfo& certInfo);
			static void WinHttpStatusCB(HINTERNET hInternet, DWORD_PTR dwContext, DWORD dwInternetStatus,
				LPVOID lpvStatusInformation, DWORD dwStatusInformationLength);

			bool WebSocketHandshake(Address urlAddress);
			bool bacnetSCconnect();
			std::string connectionRequestPdu();
			std::string disconnectRequestPdu();
			std::string advertisementsolicitationPdu(const std::string& destVMAC);
			std::string addressResolutionPdu(const std::string& destVMAC);
			std::string addressResolutionAckPdu();
			std::string heartbeatRequestPdu();
			std::string encodeOriginalNpdu(const std::string& data, const std::string& destination);
			std::string getLastErrorAsString(DWORD error);
			std::string findRequester(const std::string& adr);

			std::string getCertificateDate(FILETIME ftime);
			std::string getCertificateName(CERT_NAME_BLOB name, DWORD strType = CERT_X500_NAME_STR);
			
			
			void packetCounter(bool noBacnet);
			Mutex m_packetCounterMutex;
			Mutex m_retryCounterMutex;

			RequesterMap m_requesterMap;
			Mutex m_requesterMutex;

			Address m_urlAddressP;
			Address m_urlAddressF;
			BACSCNode m_bsc;
			std::string m_urlEndpoint;
			unsigned long m_reconnexionRetryCount;
			unsigned long m_bacnetPacketCount;
			volatile bool m_stopping;
			bool m_connected;

			DevIO::kit::Thread m_receiveThread;
			DevIOTimer* m_timer;
			HINTERNET m_hWebSocketHandle;
	};
}}
#endif // _bacnetie_ChannelSC_h_

