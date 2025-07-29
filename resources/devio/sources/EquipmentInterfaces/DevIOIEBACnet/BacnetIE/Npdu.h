//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _bacnetie_Npdu_h_
#define _bacnetie_Npdu_h_

#include "BACnetIE/NetworkLayer.h"
#include "BACnetIE/PduIterator.h"
#include "BACnetIE/Address.h"
#include <list>

namespace DevIO { namespace BACnetIE
{

	DEFINE_ERROR_MESSAGE_EXCEPTION( ErrorBadNpduVersion )

	class Npdu
	{
		public:
			enum MessageType
			{
				WhoIsRouterToNetwork,
				IAmRouterToNetwork,
				ICouldBeRouterToNetwork,
				RejectMessageToNetwork,
				RouterBusyToNetwork,
				RouterAvailableToNetwork,
				InitializeRoutingTable,
				InitializeRoutingTableAck,
				EstablishConnectionToNetwork,
				DisconnectConnectionToNetwork
			};

			explicit Npdu(const std::string & apdu);
			explicit Npdu(PduIterator npduIt);

			std::string npdu() const;
			std::string apdu() const;

			unsigned char version;
			bool networkLayerMessage;
			bool destinationPresent;
			bool sourcePresent;
			bool expectingReply;
			NetworkLayer::Priority priority;
			Address destination;
			Address source;
			unsigned char hopCount;
			unsigned char messageType;
			unsigned char vendorId[2];
			PduIterator apduIt;

		protected:
			Npdu(MessageType aMessageType);
	};

	class NpduWhoIsRouterToNetwork : public Npdu
	{
		public:
			NpduWhoIsRouterToNetwork();
			explicit NpduWhoIsRouterToNetwork(const Npdu & aNpdu);

			std::string npdu();

			bool allNetwork;
			Address::Net net;
	};

	class NpduNetworkList : public Npdu
	{
		public:
			explicit NpduNetworkList(const Npdu & aNpdu);

			std::string npdu();

			typedef std::list< Address::Net > Nets;
			Nets nets;

		protected:
			NpduNetworkList(MessageType aMessageType);
	};

	class NpduIAmRouterToNetwork : public NpduNetworkList
	{
		public:
			NpduIAmRouterToNetwork();
			explicit NpduIAmRouterToNetwork(const Npdu & aNpdu);
	};

	class NpduICouldBeRouterToNetwork : public Npdu
	{
		public:
			NpduICouldBeRouterToNetwork();
			explicit NpduICouldBeRouterToNetwork(const Npdu & aNpdu);

			std::string npdu();

			Address::Net net;
			unsigned char performanceIndex;
	};

	class NpduRejectMessageToNetwork : public Npdu
	{
		public:
			enum RejectionReason
			{
				OtherError = 0,
				NetworkNotFound = 1,
				RouterBusy = 2,
				UnknownNetworkLayerMessageType = 3,
				MessageTooLong = 4
			};

			NpduRejectMessageToNetwork();
			explicit NpduRejectMessageToNetwork(const Npdu & aNpdu);

			std::string npdu();

			unsigned char rejectionReason;
			Address::Net net;
	};

	class NpduRouterBusyToNetwork : public NpduNetworkList
	{
		public:
			NpduRouterBusyToNetwork();
			explicit NpduRouterBusyToNetwork(const Npdu & aNpdu);
	};

	class NpduRouterAvailableToNetwork : public NpduNetworkList
	{
		public:
			NpduRouterAvailableToNetwork();
			explicit NpduRouterAvailableToNetwork(const Npdu & aNpdu);
	};

} }

#endif // _bacnetie_Npdu_h_
