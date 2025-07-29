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

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "BACnetIE/interface.h"
#include "BACnetIE/FixedPartApdu.h"

namespace DevIO { namespace BACnetIE {


//-----------------------------------------------------------------------------
// class BACnetSegmentedPdu
BACnetSegmentedPdu::BACnetSegmentedPdu()
	: m_segmentedMessage( true )
{
}

BACnetSegmentedPdu::BACnetSegmentedPdu(const std::string & service)
	: m_segmentedMessage( false )
	, moreFollows( false )
	, serviceIt( service )
{
}

bool BACnetSegmentedPdu::segmentedMessage() const
{
	return m_segmentedMessage;
}

std::string BACnetSegmentedPdu::service() const
{
	return std::string( serviceIt.first, serviceIt.last );
}


//-----------------------------------------------------------------------------
// class BACnetConfirmedRequestPdu
BACnetConfirmedRequestPdu::BACnetConfirmedRequestPdu(
	unsigned char invokeId,
	ASN::BACnetConfirmedServiceChoice::ValueType serviceChoice )
	: segmentedResponseAccepted( true )
	, maxSegmentsAccepted( Interface::global().serverDeviceObject.maxSegmentsAccepted )
	, maxApduLengthAccepted( Interface::global().serverDeviceObject.maxApduLengthAccepted )
	, m_invokeId( invokeId )
	, m_serviceChoice( serviceChoice )
{
}

BACnetConfirmedRequestPdu::BACnetConfirmedRequestPdu(
	unsigned char invokeId,
	ASN::BACnetConfirmedServiceChoice::ValueType serviceChoice,
	const std::string & serviceRequest )
	: BACnetSegmentedPdu( serviceRequest )
	, segmentedResponseAccepted( true )
	, maxSegmentsAccepted( Interface::global().serverDeviceObject.maxSegmentsAccepted )
	, maxApduLengthAccepted( Interface::global().serverDeviceObject.maxApduLengthAccepted )
	, m_invokeId( invokeId )
	, m_serviceChoice( serviceChoice )
{
}

BACnetConfirmedRequestPdu::BACnetConfirmedRequestPdu(PduIterator apduIt)
{
	m_segmentedMessage = *apduIt & 8 ? true : false;
	moreFollows = *apduIt & 4 ? true : false;
	segmentedResponseAccepted = *apduIt & 2 ? true : false;
	++apduIt;
	maxSegmentsAccepted = static_cast<MaxSegmentsAccepted>( *apduIt >> 4 & 0x07 );
	maxApduLengthAccepted = static_cast<MaxApduLengthAccepted>( *apduIt & 0x0F );
	m_invokeId = *++apduIt;

	if ( m_segmentedMessage )
	{
		sequenceNumber = *++apduIt;
		proposedWindowSize = *++apduIt;
	}

	m_serviceChoice = static_cast<ASN::BACnetConfirmedServiceChoice::ValueType>( *++apduIt );
	serviceIt = ++apduIt;
}

std::string BACnetConfirmedRequestPdu::apdu() const
{
	std::string result;
	result += (m_segmentedMessage ? 8 : 0) | (moreFollows ? 4 : 0) | (segmentedResponseAccepted ? 2 : 0);
	result += static_cast<unsigned char>( maxSegmentsAccepted ) << 4 & 0x70
			| static_cast<unsigned char>( maxApduLengthAccepted ) & 0x0F;
	result += m_invokeId;

	if ( m_segmentedMessage )
	{
		result += sequenceNumber;
		result += proposedWindowSize;
	}

	result += static_cast<unsigned char>( m_serviceChoice );
	result.append( serviceIt.first, serviceIt.last );
	return result;
}

ASN::BACnetConfirmedServiceChoice::ValueType BACnetConfirmedRequestPdu::serviceChoice() const
{
	return m_serviceChoice;
}

unsigned short BACnetConfirmedRequestPdu::maxTransmittableLength() const
{
	return maxTransmittableLength( maxApduLengthAccepted );
}

unsigned short BACnetConfirmedRequestPdu::maxTransmittableSegments(MaxSegmentsAccepted maxSegmentsAccepted)
{
	switch ( maxSegmentsAccepted )
	{
		case NbSegmentsAcceptedUnspecified: return 255;
		case NbSegmentsAccepted2: return 2;
		case NbSegmentsAccepted4: return 4;
		case NbSegmentsAccepted8: return 8;
		case NbSegmentsAccepted16: return 16;
		case NbSegmentsAccepted32: return 32;
		case NbSegmentsAccepted64: return 64;
		case NbSegmentsAcceptedGreaterThan64: return 255;
		default: return 1;
	}
}

unsigned short BACnetConfirmedRequestPdu::maxTransmittableLength(MaxApduLengthAccepted maxApduLengthAccepted)
{
	switch ( maxApduLengthAccepted )
	{
		case UpToMinimumMessageSize: return 50;
		case UpTo128octets: return 128;
		case UpToLonTalkFrame: return 206;
		case UpToArcnetFrame: return 480;
		case UpTo1024octets: return 1024;
		case UpToIso8802_3Frame: return 1476;
		default: return 50;
	}
}


//-----------------------------------------------------------------------------
// class BACnetUnconfirmedRequestPdu
BACnetUnconfirmedRequestPdu::BACnetUnconfirmedRequestPdu(
	ASN::BACnetUnconfirmedServiceChoice::ValueType serviceChoice,
	const std::string & serviceRequest )
	: m_serviceChoice( serviceChoice )
	, m_serviceRequestIt( serviceRequest )
{
}

BACnetUnconfirmedRequestPdu::BACnetUnconfirmedRequestPdu(PduIterator apduIt)
{
	m_serviceChoice = static_cast<ASN::BACnetUnconfirmedServiceChoice::ValueType>( *++apduIt );
	m_serviceRequestIt = ++apduIt;
}

std::string BACnetUnconfirmedRequestPdu::apdu() const
{
	std::string result;
	result += static_cast<unsigned char>( PduType ) << 4;
	result += static_cast<unsigned char>( m_serviceChoice );
	result.append( m_serviceRequestIt.first, m_serviceRequestIt.last );
	return result;
}

std::string BACnetUnconfirmedRequestPdu::serviceRequest() const
{
	return std::string( m_serviceRequestIt.first, m_serviceRequestIt.last );
}

ASN::BACnetUnconfirmedServiceChoice::ValueType BACnetUnconfirmedRequestPdu::serviceChoice() const
{
	return m_serviceChoice;
}


//-----------------------------------------------------------------------------
// class BACnetSimpleAckPdu
BACnetSimpleAckPdu::BACnetSimpleAckPdu(
	unsigned char originalInvokeId,
	ASN::BACnetConfirmedServiceChoice::ValueType serviceChoice )
	: m_originalInvokeId( originalInvokeId )
	, m_serviceChoice( serviceChoice )
{
}

BACnetSimpleAckPdu::BACnetSimpleAckPdu(PduIterator apduIt)
{
	m_originalInvokeId = *++apduIt;
	m_serviceChoice = static_cast<ASN::BACnetConfirmedServiceChoice::ValueType>( *++apduIt );
}

std::string BACnetSimpleAckPdu::apdu() const
{
	std::string result;
	result += static_cast<unsigned char>( PduType ) << 4;
	result += m_originalInvokeId;
	result += static_cast<unsigned char>( m_serviceChoice );
	return result;
}

unsigned char BACnetSimpleAckPdu::originalInvokeId() const
{
	return m_originalInvokeId;
}

ASN::BACnetConfirmedServiceChoice::ValueType BACnetSimpleAckPdu::serviceChoice() const
{
	return m_serviceChoice;
}


//-----------------------------------------------------------------------------
// class BACnetComplexAckPdu
BACnetComplexAckPdu::BACnetComplexAckPdu(
	unsigned char originalInvokeId,
	ASN::BACnetConfirmedServiceChoice::ValueType serviceChoice )
	: m_originalInvokeId( originalInvokeId )
	, m_serviceChoice( serviceChoice )
{
}

BACnetComplexAckPdu::BACnetComplexAckPdu(
	unsigned char originalInvokeId,
	ASN::BACnetConfirmedServiceChoice::ValueType serviceChoice,
	const std::string & serviceAck )
	: BACnetSegmentedPdu( serviceAck )
	, m_originalInvokeId( originalInvokeId )
	, m_serviceChoice( serviceChoice )
{
}

BACnetComplexAckPdu::BACnetComplexAckPdu(PduIterator apduIt)
{
	m_segmentedMessage = *apduIt & 8 ? true : false;
	moreFollows = *apduIt & 4 ? true : false;
	m_originalInvokeId = *++apduIt;

	if ( m_segmentedMessage )
	{
		sequenceNumber = *++apduIt;
		proposedWindowSize = *++apduIt;
	}

	m_serviceChoice = static_cast<ASN::BACnetConfirmedServiceChoice::ValueType>( *++apduIt );
	serviceIt = ++apduIt;
}

std::string BACnetComplexAckPdu::apdu() const
{
	std::string result;
	result += static_cast<unsigned char>( PduType ) << 4
			| (m_segmentedMessage ? 8 : 0) | (moreFollows ? 4 : 0);
	result += m_originalInvokeId;

	if ( m_segmentedMessage )
	{
		result += sequenceNumber;
		result += proposedWindowSize;
	}

	result += static_cast<unsigned char>( m_serviceChoice );
	result.append( serviceIt.first, serviceIt.last );
	return result;
}

unsigned char BACnetComplexAckPdu::originalInvokeId() const
{
	return m_originalInvokeId;
}

ASN::BACnetConfirmedServiceChoice::ValueType BACnetComplexAckPdu::serviceChoice() const
{
	return m_serviceChoice;
}


//-----------------------------------------------------------------------------
// class BACnetSegmentAckPdu
BACnetSegmentAckPdu::BACnetSegmentAckPdu(unsigned char originalInvokeId)
	: m_originalInvokeId( originalInvokeId )
{
}

BACnetSegmentAckPdu::BACnetSegmentAckPdu(PduIterator apduIt)
{
	negativeAck = *apduIt & 2 ? true : false;
	server = *apduIt & 1 ? true : false;
	m_originalInvokeId = *++apduIt;

	sequenceNumber = *++apduIt;
	actualWindowSize = *++apduIt;
}

std::string BACnetSegmentAckPdu::apdu() const
{
	std::string result;
	result += static_cast<unsigned char>( PduType ) << 4
			| (negativeAck ? 2 : 0) | (server ? 1 : 0);
	result += m_originalInvokeId;

	result += static_cast<unsigned char>( sequenceNumber );
	result += static_cast<unsigned char>( actualWindowSize );
	return result;
}

unsigned char BACnetSegmentAckPdu::originalInvokeId() const
{
	return m_originalInvokeId;
}


//-----------------------------------------------------------------------------
// class BACnetErrorPdu
BACnetErrorPdu::BACnetErrorPdu(
	unsigned char originalInvokeId,
	ASN::BACnetConfirmedServiceChoice::ValueType errorChoice,
	const std::string & error )
	: errorIt( error )
	, m_originalInvokeId( originalInvokeId )
	, m_errorChoice( errorChoice )
{
}

BACnetErrorPdu::BACnetErrorPdu(PduIterator apduIt)
{
	m_originalInvokeId = *++apduIt;
	m_errorChoice = static_cast<ASN::BACnetConfirmedServiceChoice::ValueType>( *++apduIt );
	errorIt = ++apduIt;
}

std::string BACnetErrorPdu::apdu() const
{
	std::string result;
	result += static_cast<unsigned char>( PduType ) << 4;
	result += m_originalInvokeId;
	result += static_cast<unsigned char>( m_errorChoice );
	result.append( errorIt.first, errorIt.last );
	return result;
}

std::string BACnetErrorPdu::error() const
{
	return std::string( errorIt.first, errorIt.last );
}

unsigned char BACnetErrorPdu::originalInvokeId() const
{
	return m_originalInvokeId;
}

ASN::BACnetConfirmedServiceChoice::ValueType BACnetErrorPdu::serviceChoice() const
{
	return m_errorChoice;
}


//-----------------------------------------------------------------------------
// class BACnetRejectPdu
BACnetRejectPdu::BACnetRejectPdu(unsigned char originalInvokeId)
	: m_originalInvokeId( originalInvokeId )
{
}

BACnetRejectPdu::BACnetRejectPdu(PduIterator apduIt)
{
	m_originalInvokeId = *++apduIt;
	rejectReason = static_cast<ASN::BACnetRejectReason::ValueType>( *++apduIt );
}

std::string BACnetRejectPdu::apdu() const
{
	std::string result;
	result += static_cast<unsigned char>( PduType ) << 4;
	result += m_originalInvokeId;
	result += static_cast<unsigned char>( rejectReason );
	return result;
}

unsigned char BACnetRejectPdu::originalInvokeId() const
{
	return m_originalInvokeId;
}


//-----------------------------------------------------------------------------
// class BACnetAbortPdu
BACnetAbortPdu::BACnetAbortPdu(unsigned char originalInvokeId)
	: m_originalInvokeId( originalInvokeId )
{
}

BACnetAbortPdu::BACnetAbortPdu(PduIterator apduIt)
{
	server = *apduIt & 1 ? true : false;
	m_originalInvokeId = *++apduIt;
	abortReason = static_cast<ASN::BACnetAbortReason::ValueType>( *++apduIt );
}

std::string BACnetAbortPdu::apdu() const
{
	std::string result;
	result += static_cast<unsigned char>( PduType ) << 4 | (server ? 1 : 0);
	result += m_originalInvokeId;
	result += static_cast<unsigned char>( abortReason );
	return result;
}

unsigned char BACnetAbortPdu::originalInvokeId() const
{
	return m_originalInvokeId;
}


} }
