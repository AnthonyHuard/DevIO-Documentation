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

#ifndef _bacnetie_ApplicationLayerTsm_h_
#define _bacnetie_ApplicationLayerTsm_h_

#include "BACnetIE/NetworkLayer.h"
#include "BACnetIE/FixedPartApdu.h"
#include "BACnetIE/Address.h"
#include "DevIoKitTime.h"
#include <string>

namespace DevIO { namespace BACnetIE
{

	class ApplicationLayer;
	class EventTimerApplicationLayer;
	class EventNetworkIndication;

	class ApplicationLayerTsm
	{
		public:
			enum Type { Client, Server };

			class Id
			{
				public:
					Id();

					Id( Type aType,
						const Address & aDestination,
						unsigned char aInvokeId );

					bool operator<(const Id & rhs) const;

					Type type;
					Address destination;
					unsigned char invokeId;

				friend std::ostream & operator<<(std::ostream & os, const Id & rhs);
			};

			ApplicationLayerTsm(ApplicationLayer & applicationLayer, const Id & aId);
			~ApplicationLayerTsm();

			const Id id;

		protected:
			void startTimer(unsigned long delay);
			void stopTimer();
			void timerTimeout(const DevIOTimerEvent & event);
			bool inWindow(unsigned char seqA, unsigned char seqB);
			void fillWindow(BACnetSegmentedPdu & segmentedPdu);

			template <class T>
			const T & clampTo(const T & t, const T & min, const T & max)
			{
				if ( t < min ) return min;
				if ( t > max ) return max;
				return t;
			}

			static const unsigned char WindowSizeMin;
			static const unsigned char WindowSizeMax;

			ApplicationLayer & m_applicationLayer;
			unsigned char m_retryCount;
			unsigned char m_segmentRetryCount;
			bool m_sentAllSegments;
			unsigned char m_lastSequenceNumber;
			unsigned char m_initialSequenceNumber;
			unsigned char m_actualWindowSize;
			unsigned char m_proposedWindowSize;
			DevIOTimer * m_timer;

			ASN::BACnetConfirmedServiceChoice::ValueType m_serviceChoice;
			std::string m_service;
			NetworkLayer::Priority m_priority;
			unsigned short m_segmentLength;
			unsigned char m_endSegment;
	};

	class ApplicationLayerTsmClient : public ApplicationLayerTsm
	{
		public:
			#define FOR_EACH_APPLAYER_TSM_CLIENT_STATE( doMacro ) \
				doMacro( Idle ) \
				doMacro( SegmentedRequest ) \
				doMacro( AwaitConfirmation ) \
				doMacro( SegmentedConf )

			#define DECLARE_STATE( state ) state,

			enum State
			{
				FOR_EACH_APPLAYER_TSM_CLIENT_STATE( DECLARE_STATE )
				StateLast
			};

			#undef DECLARE_STATE

			ApplicationLayerTsmClient(ApplicationLayer & applicationLayer, const Id & aId);

			State state() const;

			void sendConfirmedUnsegmented(	ASN::BACnetConfirmedServiceChoice::ValueType serviceChoice,
											const std::string & serviceRequest,
											NetworkLayer::Priority priority );

			void sendConfirmedSegmented(	ASN::BACnetConfirmedServiceChoice::ValueType serviceChoice,
											const std::string & serviceRequest,
											NetworkLayer::Priority priority,
											unsigned char proposedWindowSize,
											unsigned short segmentLength );

			bool sendAbort(ASN::BACnetAbortReason::ValueType abortReason);

			void processEvent(const EventTimerApplicationLayer & event);
			void processEvent(const EventNetworkIndication & event);

		private:
			void setState(State newState);
			static const char * stateToText(State state);
			void traceEvent(const char * eventName);

			void unexpectedSegmentInfoReceived(NetworkLayer::Priority priority);
			void idle_unexpectedPduReceived();
			void duplicateAckReceived();
			void newAckReceived(const BACnetSegmentAckPdu & segmentAckPdu);
			void finalAckReceived();
			void timeout();
			void finalTimeout();
			void abortPduReceived(const BACnetAbortPdu & abortPdu);
			void simpleAckReceived();
			void unsegmentedComplexAckReceived(const BACnetComplexAckPdu & complexAckPdu);
			void segmentedComplexAckReceived(	const BACnetComplexAckPdu & complexAckPdu,
												NetworkLayer::Priority priority );
			void unexpectedPduReceived(NetworkLayer::Priority priority);
			void errorPduReceived(const BACnetErrorPdu & errorPdu);
			void rejectPduReceived(const BACnetRejectPdu & rejectPdu);
			void timeoutUnsegmented();
			void timeoutSegmented();
			void newSegmentReceived(const BACnetComplexAckPdu & complexAckPdu);
			void lastSegmentOfGroupReceived(	const BACnetComplexAckPdu & complexAckPdu,
												NetworkLayer::Priority priority );
			void lastSegmentOfComplexAckReceived(	const BACnetComplexAckPdu & complexAckPdu,
													NetworkLayer::Priority priority );
			void segmentReceivedOutOfOrder(NetworkLayer::Priority priority);

			State m_state;
	};

	class ApplicationLayerTsmServer : public ApplicationLayerTsm
	{
		public:
			#define FOR_EACH_APPLAYER_TSM_SERVER_STATE( doMacro ) \
				doMacro( Idle ) \
				doMacro( SegmentedRequest ) \
				doMacro( AwaitResponse ) \
				doMacro( SegmentedResponse )

			#define DECLARE_STATE( state ) state,

			enum State
			{
				FOR_EACH_APPLAYER_TSM_SERVER_STATE( DECLARE_STATE )
				StateLast
			};

			#undef DECLARE_STATE

			ApplicationLayerTsmServer(ApplicationLayer & applicationLayer, const Id & aId);

			State state() const;

			bool sendSimpleAck(ASN::BACnetConfirmedServiceChoice::ValueType serviceChoice);

			bool sendUnsegmentedComplexAck(	ASN::BACnetConfirmedServiceChoice::ValueType serviceChoice,
											const std::string & serviceAck );

			bool cannotSendSegmentedComplexAck(	ASN::BACnetAbortReason::ValueType abortReason );

			bool sendSegmentedComplexAck(	ASN::BACnetConfirmedServiceChoice::ValueType serviceChoice,
											const std::string & serviceAck,
											unsigned char proposedWindowSize,
											unsigned short segmentLength );

			bool sendErrorPdu(	ASN::BACnetConfirmedServiceChoice::ValueType errorChoice,
								const std::string & error );

			bool sendAbort(ASN::BACnetAbortReason::ValueType abortReason);

			bool sendReject(ASN::BACnetRejectReason::ValueType rejectReason);

			void processEvent(const EventTimerApplicationLayer & event);
			void processEvent(const EventNetworkIndication & event);

		private:
			void setState(State newState);
			static const char * stateToText(State state);
			void traceEvent(const char * eventName);

			void confirmedUnsegmentedReceived(	const BACnetConfirmedRequestPdu & confirmedRequestPdu,
												NetworkLayer::Priority priority );
			void confirmedSegmentedReceived(	const BACnetConfirmedRequestPdu & confirmedRequestPdu,
												NetworkLayer::Priority priority );
			void unexpectedPduReceived(NetworkLayer::Priority priority);
			void abortPduReceived();
			void newSegmentReceived(const BACnetConfirmedRequestPdu & confirmedRequestPdu);
			void lastSegmentOfGroupReceived(	const BACnetConfirmedRequestPdu & confirmedRequestPdu,
												NetworkLayer::Priority priority );
			void lastSegmentOfMessageReceived(	const BACnetConfirmedRequestPdu & confirmedRequestPdu,
												NetworkLayer::Priority priority );
			void segmentReceivedOutOfOrder(NetworkLayer::Priority priority);
			void segmentedRequest_timeout();
			void response_abortPduReceived(const BACnetAbortPdu & abortPdu);
			void duplicateSegmentReceived(NetworkLayer::Priority priority);
			void duplicateRequestReceived();
			void awaitResponse_unexpectedPduReceived(NetworkLayer::Priority priority);
			void awaitResponse_timeout();
			void duplicateAckReceived();
			void newAckReceived(const BACnetSegmentAckPdu & segmentAckPdu);
			void finalAckReceived();
			void timeout();
			void finalTimeout();

			State m_state;
	};

} }

#endif // _bacnetie_ApplicationLayerTsm_h_
