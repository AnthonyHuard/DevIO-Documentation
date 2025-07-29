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

#ifndef _bacnetschub_Scpdu_h_
#define _bacnetschub_Scpdu_h_

#include "BACnetSCHub/ScPduIterator.h"

namespace DevIO { namespace BACnetSCHub {

	class ScPdu
	{
		public:

			enum FunctionType
			{
				BvlcResult,					// Respond with ACK or NAK with error details
				EncapsulatedNPDU,			// Convey an NPDU
				AddressResolution,			// Request for the WebSocket URIs accepting direct connections.
				AddressResolutionACK,		// Return WebSocket URIs accepting direct connections if any. 
				Advertisement,				// Inform about the sender node's current status
				AdvertisementSolicitation,	// Request for the current status of the destination node.
				ConnectRequest,				// Request to accepting peer to accept a WebSocket connection for BACnet/SC
				ConnectAccept,				// Response to initiating peer to accept a WebSocket connection for BACnet/SC
				DisconnectRequest,			// Request and last message sent to request disconnection of the connection. 
				DisconnectACK,				// Response and last message sent to confirm disconnection to the connection peer
				HeartbeatRequest,			// Request a heartbeat from the connection peer.
				HeartbeatACK,				// Heartbeat response to connection peer.
				ProprietaryMessage			// Proprietary extension messages
			};

			enum BVLCResult
			{
				ACK,
				NAK
			};

			enum HeaderType
			{
				SecurePath = 0x0001,
				ProprietaryHeaderOption = 0x001F
			};

			enum HubConnectionStatus
			{
				NohubConnection = 0x0000,
				ConnectedToPrimaryHub = 0x0001,
				ConnectedToFailoverHub = 0x0002
			};

			enum AcceptDirectConnections
			{
				NotAcceptingDirectConnections = 0x0000,
				AcceptingDirectConnections = 0x0001
			};

			explicit ScPdu(ScPduIterator scPduIt);
			~ScPdu();

			std::vector<unsigned char> pdu();
			std::string sPdu();

			unsigned char bvlcFunction;
			unsigned short messageId;
			std::string originatingVirtualAddress;
			std::string destinationVirtualAddress;
			unsigned short headerOptionType;
			unsigned short mustUnderstand;

			int decodeHeader(unsigned short& messageId, std::string& originatingVirtualAddress,
				std::string& destinationVirtualAddress,
				unsigned short& headerOptionType,
				unsigned short& mustUnderstand,
				std::vector<unsigned char> pdu);
			static std::string decodeResult(std::vector<unsigned char> payload, bool& ack);

		protected:

			ScPduIterator m_pduIt;
	};
}}
#endif // _bacnetschub_Scpdu_h_
