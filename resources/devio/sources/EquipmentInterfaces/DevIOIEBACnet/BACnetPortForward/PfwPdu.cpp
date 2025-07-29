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

#include "BACnetPortForward/PfwPdu.h"


namespace DevIO { namespace BACnetPortForward {


//-----------------------------------------------------------------------------
// class PfwPdu

PfwPdu::PfwPdu(FunctionType aFunctionType)
	: bvlcType( BvlcType )
	, bvlcFunction( aFunctionType )
{
}

PfwPdu::PfwPdu(FunctionType aFunctionType, const std::string & pdu)
	: bvlcType( BvlcType )
	, bvlcFunction( aFunctionType )
	, m_pduIt( pdu )
{
}

PfwPdu::PfwPdu(PduIterator pfwPduIt)
{
	bvlcType = *pfwPduIt;

	if ( bvlcType != BvlcType ) return;

	bvlcFunction = *++pfwPduIt;

	m_pduIt = ++pfwPduIt;
}

std::string PfwPdu::pfwPdu()
{
	std::string result;

	result += bvlcType;
	result += bvlcFunction;
	result.append( m_pduIt.first, m_pduIt.last );

	return result;
}

bool PfwPdu::isBvlcType() const
{
	return bvlcType == BvlcType;
}


//-----------------------------------------------------------------------------
// class PfwPduRegisterServer

PfwPduRegisterServer::PfwPduRegisterServer(unsigned short timeToLive)
	: PfwPdu( RegisterServer )
	, m_timeToLive( timeToLive )
{
}

PfwPduRegisterServer::PfwPduRegisterServer(const PfwPdu & aPfwPdu)
	: PfwPdu( aPfwPdu )
{
	m_timeToLive = *m_pduIt;
	m_timeToLive <<= 8;
	m_timeToLive += *++m_pduIt;
}

std::string PfwPduRegisterServer::pfwPdu()
{
	std::string pdu;

	pdu += static_cast<unsigned char>( m_timeToLive >> 8 );
	pdu += static_cast<unsigned char>( m_timeToLive & 0xFF );

	m_pduIt.first = pdu.begin();
	m_pduIt.last = pdu.end();

	return PfwPdu::pfwPdu();
}

unsigned short PfwPduRegisterServer::timeToLive() const
{
	return m_timeToLive;
}


//-----------------------------------------------------------------------------
// class PfwPduRegisterServerAckBase

PfwPduRegisterServerAckBase::PfwPduRegisterServerAckBase(FunctionType aFunctionType, const std::string & serverAddress)
	: PfwPdu( aFunctionType )
	, m_serverAddress( serverAddress )
{
}

PfwPduRegisterServerAckBase::PfwPduRegisterServerAckBase(const PfwPdu & aPfwPdu)
	: PfwPdu( aPfwPdu )
{
	m_serverAddress  = *m_pduIt;
	m_serverAddress += *++m_pduIt;
	m_serverAddress += *++m_pduIt;
	m_serverAddress += *++m_pduIt;
	m_serverAddress += *++m_pduIt;
	m_serverAddress += *++m_pduIt;
}

std::string PfwPduRegisterServerAckBase::pfwPdu()
{
	m_pduIt.first = m_serverAddress.begin();
	m_pduIt.last = m_serverAddress.end();

	return PfwPdu::pfwPdu();
}

std::string PfwPduRegisterServerAckBase::serverAddress() const
{
	return m_serverAddress;
}


//-----------------------------------------------------------------------------
// class PfwPduRegisterServerAck

PfwPduRegisterServerAck::PfwPduRegisterServerAck(const std::string & serverAddress)
	: PfwPduRegisterServerAckBase( RegisterServerAck, serverAddress )
{
}

PfwPduRegisterServerAck::PfwPduRegisterServerAck(const PfwPdu & aPfwPdu)
	: PfwPduRegisterServerAckBase( aPfwPdu )
{
}


//-----------------------------------------------------------------------------
// class PfwPduRegisterServerNack

PfwPduRegisterServerNack::PfwPduRegisterServerNack(const std::string & serverAddress)
	: PfwPduRegisterServerAckBase( RegisterServerNack, serverAddress )
{
}

PfwPduRegisterServerNack::PfwPduRegisterServerNack(const PfwPdu & aPfwPdu)
	: PfwPduRegisterServerAckBase( aPfwPdu )
{
}


//-----------------------------------------------------------------------------
// class PfwPduForwardedLpdu

PfwPduForwardedLpdu::PfwPduForwardedLpdu(const std::string & remoteAddress, const std::string & lpdu)
	: PfwPdu( ForwardedLpdu )
	, m_remoteAddress( remoteAddress )
	, m_lpdu( lpdu )
{
}

PfwPduForwardedLpdu::PfwPduForwardedLpdu(const PfwPdu & aPfwPdu)
	: PfwPdu( aPfwPdu )
{
	m_remoteAddress  = *m_pduIt;
	m_remoteAddress += *++m_pduIt;
	m_remoteAddress += *++m_pduIt;
	m_remoteAddress += *++m_pduIt;
	m_remoteAddress += *++m_pduIt;
	m_remoteAddress += *++m_pduIt;

	++m_pduIt;
	m_lpdu.assign( m_pduIt.first, m_pduIt.last );
}

std::string PfwPduForwardedLpdu::pfwPdu()
{
	std::string pdu;

	pdu += m_remoteAddress;
	pdu += m_lpdu;

	m_pduIt.first = pdu.begin();
	m_pduIt.last = pdu.end();

	return PfwPdu::pfwPdu();
}

std::string PfwPduForwardedLpdu::remoteAddress() const
{
	return m_remoteAddress;
}

std::string PfwPduForwardedLpdu::lpdu() const
{
	return m_lpdu;
}


//-----------------------------------------------------------------------------
// class PfwPduForwardedBroadcastLpdu

PfwPduForwardedBroadcastLpdu::PfwPduForwardedBroadcastLpdu(const std::string & lpdu)
	: PfwPdu( ForwardedBroadcastLpdu )
	, m_lpdu( lpdu )
{
}

PfwPduForwardedBroadcastLpdu::PfwPduForwardedBroadcastLpdu(const PfwPdu & aPfwPdu)
	: PfwPdu( aPfwPdu )
{
	m_lpdu.assign( m_pduIt.first, m_pduIt.last );
}

std::string PfwPduForwardedBroadcastLpdu::pfwPdu()
{
	m_pduIt.first = m_lpdu.begin();
	m_pduIt.last = m_lpdu.end();

	return PfwPdu::pfwPdu();
}

std::string PfwPduForwardedBroadcastLpdu::lpdu() const
{
	return m_lpdu;
}


} }
