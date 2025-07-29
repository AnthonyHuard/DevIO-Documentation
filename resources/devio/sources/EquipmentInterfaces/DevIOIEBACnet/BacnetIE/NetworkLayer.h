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

#ifndef _bacnetie_NetworkLayer_h_
#define _bacnetie_NetworkLayer_h_

#include "BACnetIE/Address.h"
#include "DevIoKitTime.h"
#include <string>
#include <queue>
#include <map>

namespace DevIO { namespace BACnetIE
{

	class LayerStack;
	class EventTimerRemoteNetwork;
	class EventDataLinkIndication;
	class EventRequestRemoteNetwork;
	class Npdu;
	class NpduICouldBeRouterToNetwork;
	class NpduRejectMessageToNetwork;

	class NetworkLayer
	{
		public:
			enum Priority
			{
				Normal		= 0,
				Urgent		= 1,
				Critical	= 2,
				LifeSafety	= 3
			};

			class PendingRequest
			{
				public:
					PendingRequest(	const Address & aDestination,
									const std::string & aApdu,
									Priority aPriority,
									bool aExpectingReply );

				Address destination;
				std::string apdu;
				Priority priority;
				bool expectingReply;
			};

			class PendingRequests
			{
				public:
					bool empty() const;
					void push(const PendingRequest & pendingRequest);
					PendingRequest pull();
					void clear();

				private:
					typedef std::queue< PendingRequest > PendingRequestQueue;
					typedef std::map< Priority, PendingRequestQueue, std::greater<Priority> > PrioritizedPendingRequests;
					PrioritizedPendingRequests m_prioritizedPendingRequests;
			};

			class RemoteNetwork
			{
				public:
					#define FOR_EACH_REMOTE_NETWORK_STATE( doMacro ) \
						doMacro( Unknown ) \
						doMacro( Reachable ) \
						doMacro( Busy ) \
						doMacro( Unreachable )

					#define DECLARE_STATE( state ) state,

					enum State
					{
						FOR_EACH_REMOTE_NETWORK_STATE( DECLARE_STATE )
						StateLast
					};

					#undef DECLARE_STATE

					RemoteNetwork();
					~RemoteNetwork();
					void init(NetworkLayer * networkLayer, Address::Net net);

					const std::string & routerAddress() const;

					void tryToSendPendingRequest(const PendingRequest & pendingRequest);
					void processEvent(const EventTimerRemoteNetwork & event);
					void processEvent(const EventRequestRemoteNetwork & event);
					void processIAmRouterToNetwork(std::string routerAddress);
					void processICouldBeRouterToNetwork(	std::string routerAddress,
															const NpduICouldBeRouterToNetwork & iCouldBeRouterToNetwork );
					void processRejectMessageToNetwork(const NpduRejectMessageToNetwork & rejectMessageToNetwork);
					void processRouterBusyToNetwork();
					void processRouterAvailableToNetwork();

				protected:
					void timerTimeout(const DevIOTimerEvent & event);

				private:
					void sendPendingRequest();
					void startTimer(unsigned long delay);
					void stopTimer();
					void setState(State newState);
					static const char * stateToText(State state);
					void traceEvent(const char * eventName);

					NetworkLayer * m_networkLayer;
					Address::Net m_net;
					State m_state;
					std::string m_routerAddress;
					PendingRequests m_pendingRequests;
					DevIOTimer * m_timer;

				friend class RoutingTable;
			};

			class RoutingTable
			{
				private:
					typedef std::map< Address::Net, RemoteNetwork > RemoteNetworkMap;

				public:
					typedef RemoteNetworkMap::iterator iterator;

					void setNetworkLayer(NetworkLayer * networkLayer);

					RemoteNetwork & operator[](const Address::Net & net);
					iterator begin();
					iterator end();

				private:
					NetworkLayer * m_networkLayer;
					RemoteNetworkMap m_remoteNetworkMap;
			};


			NetworkLayer(LayerStack & aLayerStack);
			virtual ~NetworkLayer();

			void UNITDATA_request(	const Address & destination,
									const std::string & apdu,
									Priority priority,
									bool expectingReply );

			void UNITDATA_indication(	const Address & source,
										bool multicastOrBroadcast,
										const std::string & apdu,
										Priority priority,
										bool expectingReply );

			void processEvent(const EventTimerRemoteNetwork & event);
			void processEvent(const EventDataLinkIndication & event);
			void processEvent(const EventRequestRemoteNetwork & event);

			LayerStack & layerStack;

		protected:
			virtual void routeNpdu(	const EventDataLinkIndication & indicationEvent,
									const Npdu & npdu );
			virtual void interpretNetworkLayerMessage(	const EventDataLinkIndication & indicationEvent,
														const Npdu & npdu );

			RoutingTable m_routingTable;
	};

} }

#endif // _bacnetie_NetworkLayer_h_
