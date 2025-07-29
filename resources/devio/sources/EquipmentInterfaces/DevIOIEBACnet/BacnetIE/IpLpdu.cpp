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

#include "BACnetIE/IpLpdu.h"


namespace DevIO { namespace BACnetIE {


//-----------------------------------------------------------------------------
// class BroadcastDistributionTableEntry

const std::string BroadcastDistributionTableEntry::twoHopMask = "\xFF\xFF\xFF\xFF";


//-----------------------------------------------------------------------------
// class ForeignDeviceTableEntry

DevIODuration ForeignDeviceTableEntry::gracePeriod(30);

void ForeignDeviceTableEntry::registerForeignDevice(std::string aAddress, unsigned short aTimeToLive)
{
	if ( address.empty() )
	{
		address = aAddress;
	}

	timeToLive = aTimeToLive;
	timeOfRegistration = DevIOTime::now();
}

bool ForeignDeviceTableEntry::expired()
{
	DevIODuration timeElapsed = DevIOTime::now() - timeOfRegistration;
	return timeElapsed > DevIODuration(timeToLive) + gracePeriod;
}

unsigned short ForeignDeviceTableEntry::timeRemaining() const
{
	DevIODuration timeElapsed = DevIOTime::now() - timeOfRegistration;
	DevIODuration remaining = DevIODuration(timeToLive) - timeElapsed;

	DevIODuration zero;
	if ( remaining > zero )
		return static_cast<unsigned short>(remaining.lTimeT);
	else
		return 0;
}

void ForeignDeviceTableEntry::timeRemaining(unsigned short aTimeRemaining)
{
	timeOfRegistration = DevIOTime::now() + DevIODuration(aTimeRemaining) - DevIODuration(timeToLive);
}


//-----------------------------------------------------------------------------
// class IpLpdu

IpLpdu::IpLpdu(FunctionType aFunctionType)
	: bvlcType( BvlcType )
	, bvlcFunction( aFunctionType )
{
}

IpLpdu::IpLpdu(FunctionType aFunctionType, const std::string & pdu)
	: bvlcType( BvlcType )
	, bvlcFunction( aFunctionType )
	, m_pduIt( pdu )
{
}

IpLpdu::IpLpdu(PduIterator lpduIt)
{
	bvlcType = *lpduIt;

	if ( bvlcType != BvlcType ) return;

	bvlcFunction = *++lpduIt;

	m_bvlcLength = *++lpduIt;
	m_bvlcLength <<= 8;
	m_bvlcLength += *++lpduIt;

	m_pduIt = ++lpduIt;
}

std::string IpLpdu::lpdu()
{
	std::string result;

	result += bvlcType;

	result += bvlcFunction;

	m_bvlcLength	= sizeof( bvlcType )
					+ sizeof( bvlcFunction )
					+ sizeof( m_bvlcLength )
					+ ( m_pduIt.last - m_pduIt.first );
	result += static_cast<unsigned char>( m_bvlcLength >> 8 );
	result += static_cast<unsigned char>( m_bvlcLength & 0xFF );

	result.append( m_pduIt.first, m_pduIt.last );

	return result;
}

bool IpLpdu::isBvlcType() const
{
	return bvlcType == BvlcType;
}

unsigned short IpLpdu::bvlcLength() const
{
	return m_bvlcLength;
}


//-----------------------------------------------------------------------------
// class IpLpduBvlcResult

IpLpduBvlcResult::IpLpduBvlcResult(ResultCode resultCode)
	: IpLpdu( BvlcResult )
	, m_resultCode( resultCode )
{
}

IpLpduBvlcResult::IpLpduBvlcResult(const IpLpdu & aIpLpdu)
	: IpLpdu( aIpLpdu )
{
	m_resultCode = *m_pduIt;
	m_resultCode <<= 8;
	m_resultCode += *++m_pduIt;
}

std::string IpLpduBvlcResult::lpdu()
{
	std::string pdu;

	pdu += static_cast<unsigned char>( m_resultCode >> 8 );
	pdu += static_cast<unsigned char>( m_resultCode & 0xFF );

	m_pduIt.first = pdu.begin();
	m_pduIt.last = pdu.end();

	return IpLpdu::lpdu();
}

IpLpduBvlcResult::ResultCode IpLpduBvlcResult::resultCode() const
{
	return static_cast<ResultCode>(m_resultCode);
}


//-----------------------------------------------------------------------------
// class IpLpduBroadcastDistributionTableBase

IpLpduBroadcastDistributionTableBase::IpLpduBroadcastDistributionTableBase(FunctionType aFunctionType)
	: IpLpdu( aFunctionType )
{
}

IpLpduBroadcastDistributionTableBase::IpLpduBroadcastDistributionTableBase(const IpLpdu & aIpLpdu)
	: IpLpdu( aIpLpdu )
{
	while ( !m_pduIt.endOfPdu() )
	{
		BroadcastDistributionTableEntry bdtEntry;

		bdtEntry.address  = *m_pduIt;
		bdtEntry.address += *++m_pduIt;
		bdtEntry.address += *++m_pduIt;
		bdtEntry.address += *++m_pduIt;
		bdtEntry.address += *++m_pduIt;
		bdtEntry.address += *++m_pduIt;

		bdtEntry.mask  = *++m_pduIt;
		bdtEntry.mask += *++m_pduIt;
		bdtEntry.mask += *++m_pduIt;
		bdtEntry.mask += *++m_pduIt;

		bdtEntries.push_back( bdtEntry );

		++m_pduIt;
	}
}

std::string IpLpduBroadcastDistributionTableBase::lpdu()
{
	std::string pdu;

	for ( BdtEntries::const_iterator bdtIt = bdtEntries.begin(); bdtIt != bdtEntries.end(); ++bdtIt )
	{
		const BroadcastDistributionTableEntry & bdtEntry = *bdtIt;

		pdu += bdtEntry.address;
		pdu += bdtEntry.mask;
	}

	m_pduIt.first = pdu.begin();
	m_pduIt.last = pdu.end();

	return IpLpdu::lpdu();
}


//-----------------------------------------------------------------------------
// class IpLpduWriteBroadcastDistributionTable

IpLpduWriteBroadcastDistributionTable::IpLpduWriteBroadcastDistributionTable()
	: IpLpduBroadcastDistributionTableBase( WriteBroadcastDistributionTable )
{
}

IpLpduWriteBroadcastDistributionTable::IpLpduWriteBroadcastDistributionTable(const IpLpdu & aIpLpdu)
	: IpLpduBroadcastDistributionTableBase( aIpLpdu )
{
}


//-----------------------------------------------------------------------------
// class IpLpduReadBroadcastDistributionTable

IpLpduReadBroadcastDistributionTable::IpLpduReadBroadcastDistributionTable()
	: IpLpdu( ReadBroadcastDistributionTable )
{
}

IpLpduReadBroadcastDistributionTable::IpLpduReadBroadcastDistributionTable(const IpLpdu & aIpLpdu)
	: IpLpdu( aIpLpdu )
{
}


//-----------------------------------------------------------------------------
// class IpLpduReadBroadcastDistributionTableAck

IpLpduReadBroadcastDistributionTableAck::IpLpduReadBroadcastDistributionTableAck()
	: IpLpduBroadcastDistributionTableBase( ReadBroadcastDistributionTableAck )
{
}

IpLpduReadBroadcastDistributionTableAck::IpLpduReadBroadcastDistributionTableAck(const IpLpdu & aIpLpdu)
	: IpLpduBroadcastDistributionTableBase( aIpLpdu )
{
}


//-----------------------------------------------------------------------------
// class IpLpduForwardedNpdu

IpLpduForwardedNpdu::IpLpduForwardedNpdu(const std::string & originatingAddress, const std::string & originatingNpdu)
	: IpLpdu( ForwardedNpdu )
	, m_originatingAddress( originatingAddress )
	, m_originatingNpdu( originatingNpdu )
{
}

IpLpduForwardedNpdu::IpLpduForwardedNpdu(const IpLpdu & aIpLpdu)
	: IpLpdu( aIpLpdu )
{
	m_originatingAddress  = *m_pduIt;
	m_originatingAddress += *++m_pduIt;
	m_originatingAddress += *++m_pduIt;
	m_originatingAddress += *++m_pduIt;
	m_originatingAddress += *++m_pduIt;
	m_originatingAddress += *++m_pduIt;

	++m_pduIt;
	m_originatingNpdu.assign( m_pduIt.first, m_pduIt.last );
}

std::string IpLpduForwardedNpdu::lpdu()
{
	std::string pdu;

	pdu += m_originatingAddress;
	pdu += m_originatingNpdu;

	m_pduIt.first = pdu.begin();
	m_pduIt.last = pdu.end();

	return IpLpdu::lpdu();
}

std::string IpLpduForwardedNpdu::originatingAddress() const
{
	return m_originatingAddress;
}

std::string IpLpduForwardedNpdu::originatingNpdu() const
{
	return m_originatingNpdu;
}


//-----------------------------------------------------------------------------
// class IpLpduRegisterForeignDevice

IpLpduRegisterForeignDevice::IpLpduRegisterForeignDevice(unsigned short timeToLive)
	: IpLpdu( RegisterForeignDevice )
	, m_timeToLive( timeToLive )
{
}

IpLpduRegisterForeignDevice::IpLpduRegisterForeignDevice(const IpLpdu & aIpLpdu)
	: IpLpdu( aIpLpdu )
{
	m_timeToLive = *m_pduIt;
	m_timeToLive <<= 8;
	m_timeToLive += *++m_pduIt;
}

std::string IpLpduRegisterForeignDevice::lpdu()
{
	std::string pdu;

	pdu += static_cast<unsigned char>( m_timeToLive >> 8 );
	pdu += static_cast<unsigned char>( m_timeToLive & 0xFF );

	m_pduIt.first = pdu.begin();
	m_pduIt.last = pdu.end();

	return IpLpdu::lpdu();
}

unsigned short IpLpduRegisterForeignDevice::timeToLive() const
{
	return m_timeToLive;
}


//-----------------------------------------------------------------------------
// class IpLpduReadForeignDeviceTable

IpLpduReadForeignDeviceTable::IpLpduReadForeignDeviceTable()
	: IpLpdu( ReadForeignDeviceTable )
{
}

IpLpduReadForeignDeviceTable::IpLpduReadForeignDeviceTable(const IpLpdu & aIpLpdu)
	: IpLpdu( aIpLpdu )
{
}


//-----------------------------------------------------------------------------
// class IpLpduReadForeignDeviceTableAck

IpLpduReadForeignDeviceTableAck::IpLpduReadForeignDeviceTableAck()
	: IpLpdu( ReadForeignDeviceTableAck )
{
}

IpLpduReadForeignDeviceTableAck::IpLpduReadForeignDeviceTableAck(const IpLpdu & aIpLpdu)
	: IpLpdu( aIpLpdu )
{
	while ( !m_pduIt.endOfPdu() )
	{
		ForeignDeviceTableEntry fdtEntry;

		fdtEntry.address  = *m_pduIt;
		fdtEntry.address += *++m_pduIt;
		fdtEntry.address += *++m_pduIt;
		fdtEntry.address += *++m_pduIt;
		fdtEntry.address += *++m_pduIt;
		fdtEntry.address += *++m_pduIt;

		fdtEntry.timeToLive = *++m_pduIt;
		fdtEntry.timeToLive <<= 8;
		fdtEntry.timeToLive += *++m_pduIt;

		unsigned short timeRemaining;
		timeRemaining = *++m_pduIt;
		timeRemaining <<= 8;
		timeRemaining += *++m_pduIt;
		fdtEntry.timeRemaining(timeRemaining);

		fdtEntries.push_back( fdtEntry );

		++m_pduIt;
	}
}

std::string IpLpduReadForeignDeviceTableAck::lpdu()
{
	std::string pdu;

	for ( FdtEntries::const_iterator fdtIt = fdtEntries.begin(); fdtIt != fdtEntries.end(); ++fdtIt )
	{
		const ForeignDeviceTableEntry & fdtEntry = *fdtIt;

		pdu += fdtEntry.address;

		pdu += static_cast<unsigned char>( fdtEntry.timeToLive >> 8 );
		pdu += static_cast<unsigned char>( fdtEntry.timeToLive & 0xFF );

		unsigned short timeRemaining = fdtEntry.timeRemaining();
		pdu += static_cast<unsigned char>( timeRemaining >> 8 );
		pdu += static_cast<unsigned char>( timeRemaining & 0xFF );
	}

	m_pduIt.first = pdu.begin();
	m_pduIt.last = pdu.end();

	return IpLpdu::lpdu();
}


//-----------------------------------------------------------------------------
// class IpLpduDeleteForeignDeviceTableEntry

IpLpduDeleteForeignDeviceTableEntry::IpLpduDeleteForeignDeviceTableEntry(const std::string & foreignDeviceAddress)
	: IpLpdu( DeleteForeignDeviceTableEntry )
	, m_foreignDeviceAddress( foreignDeviceAddress )
{
}

IpLpduDeleteForeignDeviceTableEntry::IpLpduDeleteForeignDeviceTableEntry(const IpLpdu & aIpLpdu)
	: IpLpdu( aIpLpdu )
{
	m_foreignDeviceAddress  = *m_pduIt;
	m_foreignDeviceAddress += *++m_pduIt;
	m_foreignDeviceAddress += *++m_pduIt;
	m_foreignDeviceAddress += *++m_pduIt;
	m_foreignDeviceAddress += *++m_pduIt;
	m_foreignDeviceAddress += *++m_pduIt;
}

std::string IpLpduDeleteForeignDeviceTableEntry::lpdu()
{
	m_pduIt.first = m_foreignDeviceAddress.begin();
	m_pduIt.last = m_foreignDeviceAddress.end();

	return IpLpdu::lpdu();
}

std::string IpLpduDeleteForeignDeviceTableEntry::foreignDeviceAddress() const
{
	return m_foreignDeviceAddress;
}


//-----------------------------------------------------------------------------
// class IpLpduDistributeBroadcastToNetwork

IpLpduDistributeBroadcastToNetwork::IpLpduDistributeBroadcastToNetwork(const std::string & npdu)
	: IpLpdu( DistributeBroadcastToNetwork, npdu )
{
}

IpLpduDistributeBroadcastToNetwork::IpLpduDistributeBroadcastToNetwork(const IpLpdu & aIpLpdu)
	: IpLpdu( aIpLpdu )
{
}

std::string IpLpduDistributeBroadcastToNetwork::npdu() const
{
	return std::string( m_pduIt.first, m_pduIt.last );
}


//-----------------------------------------------------------------------------
// class IpLpduOriginalUnicastNpdu

IpLpduOriginalUnicastNpdu::IpLpduOriginalUnicastNpdu(const std::string & npdu)
	: IpLpdu( OriginalUnicastNpdu, npdu )
{
}

IpLpduOriginalUnicastNpdu::IpLpduOriginalUnicastNpdu(const IpLpdu & aIpLpdu)
	: IpLpdu( aIpLpdu )
{
}

std::string IpLpduOriginalUnicastNpdu::npdu() const
{
	return std::string( m_pduIt.first, m_pduIt.last );
}


//-----------------------------------------------------------------------------
// class IpLpduOriginalBroadcastNpdu

IpLpduOriginalBroadcastNpdu::IpLpduOriginalBroadcastNpdu(const std::string & npdu)
	: IpLpdu( OriginalBroadcastNpdu, npdu )
{
}

IpLpduOriginalBroadcastNpdu::IpLpduOriginalBroadcastNpdu(const IpLpdu & aIpLpdu)
	: IpLpdu( aIpLpdu )
{
}

std::string IpLpduOriginalBroadcastNpdu::npdu() const
{
	return std::string( m_pduIt.first, m_pduIt.last );
}


} }
