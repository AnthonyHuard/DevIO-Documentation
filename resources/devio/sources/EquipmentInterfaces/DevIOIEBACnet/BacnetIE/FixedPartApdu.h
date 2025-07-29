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

#ifndef _bacnetie_FixedPartApdu_h_
#define _bacnetie_FixedPartApdu_h_

#include "BACnetIE/PduIterator.h"
#include "BACnetIE/DataTypes.h"

namespace DevIO { namespace BACnetIE
{

	class BACnetSegmentedPdu
	{
		public:
			virtual ~BACnetSegmentedPdu() {}

			virtual std::string apdu() const = 0;
			bool segmentedMessage() const;
			std::string service() const;

			bool moreFollows;
			unsigned char sequenceNumber;
			unsigned char proposedWindowSize;
			PduIterator serviceIt;

		protected:
			BACnetSegmentedPdu();
			BACnetSegmentedPdu(const std::string & service);

			bool m_segmentedMessage;
	};

	class BACnetConfirmedRequestPdu : public BACnetSegmentedPdu
	{
		public:
			enum { PduType = 0 };

			enum
			{
				UnsegmentedHeaderSize	= 4,
				SegmentedHeaderSize		= 6
			};

			enum MaxSegmentsAccepted
			{
				NbSegmentsAcceptedUnspecified,
				NbSegmentsAccepted2,
				NbSegmentsAccepted4,
				NbSegmentsAccepted8,
				NbSegmentsAccepted16,
				NbSegmentsAccepted32,
				NbSegmentsAccepted64,
				NbSegmentsAcceptedGreaterThan64
			};

			enum MaxApduLengthAccepted
			{
				UpToMinimumMessageSize,
				UpTo128octets,
				UpToLonTalkFrame,
				UpToArcnetFrame,
				UpTo1024octets,
				UpToIso8802_3Frame
			};

			BACnetConfirmedRequestPdu(
				unsigned char invokeId,
				ASN::BACnetConfirmedServiceChoice::ValueType serviceChoice );

			BACnetConfirmedRequestPdu(
				unsigned char invokeId,
				ASN::BACnetConfirmedServiceChoice::ValueType serviceChoice,
				const std::string & serviceRequest );

			explicit BACnetConfirmedRequestPdu(PduIterator apduIt);

			virtual std::string apdu() const;
			ASN::BACnetConfirmedServiceChoice::ValueType serviceChoice() const;
			unsigned short maxTransmittableLength() const;

			static unsigned short maxTransmittableSegments(MaxSegmentsAccepted maxSegmentsAccepted);
			static unsigned short maxTransmittableLength(MaxApduLengthAccepted maxApduLengthAccepted);

			bool segmentedResponseAccepted;
			MaxSegmentsAccepted maxSegmentsAccepted;
			MaxApduLengthAccepted maxApduLengthAccepted;

		private:
			unsigned char m_invokeId;
			ASN::BACnetConfirmedServiceChoice::ValueType m_serviceChoice;
	};

	class BACnetUnconfirmedRequestPdu
	{
		public:
			enum { PduType = 1 };

			BACnetUnconfirmedRequestPdu(
				ASN::BACnetUnconfirmedServiceChoice::ValueType serviceChoice,
				const std::string & serviceRequest );

			explicit BACnetUnconfirmedRequestPdu(PduIterator apduIt);

			std::string apdu() const;
			ASN::BACnetUnconfirmedServiceChoice::ValueType serviceChoice() const;
			std::string serviceRequest() const;

		private:
			ASN::BACnetUnconfirmedServiceChoice::ValueType m_serviceChoice;
			PduIterator m_serviceRequestIt;
	};

	class BACnetSimpleAckPdu
	{
		public:
			enum { PduType = 2 };

			BACnetSimpleAckPdu(
				unsigned char originalInvokeId,
				ASN::BACnetConfirmedServiceChoice::ValueType serviceChoice );

			explicit BACnetSimpleAckPdu(PduIterator apduIt);

			virtual std::string apdu() const;
			unsigned char originalInvokeId() const;
			ASN::BACnetConfirmedServiceChoice::ValueType serviceChoice() const;

		private:
			unsigned char m_originalInvokeId;
			ASN::BACnetConfirmedServiceChoice::ValueType m_serviceChoice;
	};

	class BACnetComplexAckPdu : public BACnetSegmentedPdu
	{
		public:
			enum { PduType = 3 };

			enum
			{
				UnsegmentedHeaderSize	= 3,
				SegmentedHeaderSize		= 5
			};

			BACnetComplexAckPdu(
				unsigned char originalInvokeId,
				ASN::BACnetConfirmedServiceChoice::ValueType serviceChoice );

			BACnetComplexAckPdu(
				unsigned char originalInvokeId,
				ASN::BACnetConfirmedServiceChoice::ValueType serviceChoice,
				const std::string & serviceAck );

			explicit BACnetComplexAckPdu(PduIterator apduIt);

			virtual std::string apdu() const;
			unsigned char originalInvokeId() const;
			ASN::BACnetConfirmedServiceChoice::ValueType serviceChoice() const;

		private:
			unsigned char m_originalInvokeId;
			ASN::BACnetConfirmedServiceChoice::ValueType m_serviceChoice;
	};

	class BACnetSegmentAckPdu
	{
		public:
			enum { PduType = 4 };

			explicit BACnetSegmentAckPdu(unsigned char originalInvokeId);

			explicit BACnetSegmentAckPdu(PduIterator apduIt);

			std::string apdu() const;
			unsigned char originalInvokeId() const;

			bool negativeAck;
			bool server;
			unsigned char sequenceNumber;
			unsigned char actualWindowSize;

		private:
			unsigned char m_originalInvokeId;
	};

	class BACnetErrorPdu
	{
		public:
			enum { PduType = 5 };

			BACnetErrorPdu(
				unsigned char originalInvokeId,
				ASN::BACnetConfirmedServiceChoice::ValueType errorChoice,
				const std::string & error );

			explicit BACnetErrorPdu(PduIterator apduIt);

			virtual std::string apdu() const;
			std::string error() const;
			unsigned char originalInvokeId() const;
			ASN::BACnetConfirmedServiceChoice::ValueType serviceChoice() const;

			PduIterator errorIt;

		private:
			unsigned char m_originalInvokeId;
			ASN::BACnetConfirmedServiceChoice::ValueType m_errorChoice;
	};

	class BACnetRejectPdu
	{
		public:
			enum { PduType = 6 };

			explicit BACnetRejectPdu(unsigned char originalInvokeId);

			explicit BACnetRejectPdu(PduIterator apduIt);

			std::string apdu() const;
			unsigned char originalInvokeId() const;

			ASN::BACnetRejectReason::ValueType rejectReason;

		private:
			unsigned char m_originalInvokeId;
	};

	class BACnetAbortPdu
	{
		public:
			enum { PduType = 7 };

			explicit BACnetAbortPdu(unsigned char originalInvokeId);

			explicit BACnetAbortPdu(PduIterator apduIt);

			std::string apdu() const;
			unsigned char originalInvokeId() const;

			bool server;
			ASN::BACnetAbortReason::ValueType abortReason;

		private:
			unsigned char m_originalInvokeId;
	};

} }

#endif // _bacnetie_FixedPartApdu_h_
