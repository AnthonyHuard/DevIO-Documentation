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

#include "BACnetIE/Npdu.h"
#include "DevIOKitFormat.h"


namespace DevIO { namespace BACnetIE {


//-----------------------------------------------------------------------------
// class Npdu

Npdu::Npdu(MessageType aMessageType)
	: version( 1 )
	, networkLayerMessage( true )
	, destinationPresent( false )
	, sourcePresent( false )
	, expectingReply( false )
	, hopCount( 0xFF )
	, messageType( aMessageType )
{
}

Npdu::Npdu(const std::string & apdu)
	: version( 1 )
	, networkLayerMessage( false )
	, destinationPresent( false )
	, sourcePresent( false )
	, hopCount( 0xFF )
	, apduIt( apdu )
{
}

Npdu::Npdu(PduIterator npduIt)
{
	version = *npduIt;

	if ( version != 1 )
		throw ErrorBadNpduVersion("Error: bad NPDU version (=%d)") % version;

	unsigned char lControl = *++npduIt;
	networkLayerMessage = lControl & 0x80 ? true : false;
	destinationPresent = lControl & 0x20 ? true : false;
	sourcePresent = lControl & 0x08 ? true : false;
	expectingReply = lControl & 0x04 ? true : false;
	priority = static_cast<NetworkLayer::Priority>( lControl & 0x03 );

	if ( destinationPresent )
	{
		Address::Net dnet = *++npduIt;
		dnet <<= 8;
		dnet += *++npduIt;
		destination.setNet( dnet );

		unsigned char dlen = *++npduIt;
		while ( dlen != 0 )
		{
			destination.adr += *++npduIt;
			--dlen;
		}
	}

	if ( sourcePresent )
	{
		Address::Net snet = *++npduIt;
		snet <<= 8;
		snet += *++npduIt;
		source.setNet( snet );

		unsigned char slen = *++npduIt;
		while ( slen != 0 )
		{
			source.adr += *++npduIt;
			--slen;
		}
	}

	if ( destinationPresent )
	{
		hopCount = *++npduIt;
	}

	if ( networkLayerMessage )
	{
		messageType = *++npduIt;

		if ( messageType >= 0x80 )
		{
			// VendorId
			vendorId[0] = *++npduIt;
			vendorId[1] = *++npduIt;
		}
	}

	apduIt = ++npduIt;
}

std::string Npdu::npdu() const
{
	std::string result;
	result += version;

	result += (networkLayerMessage ? 0x80 : 0)
			| (destinationPresent ? 0x20 : 0)
			| (sourcePresent ? 0x08 : 0)
			| (expectingReply ? 0x04 : 0)
			| static_cast<unsigned char>( priority ) & 0x03;

	if ( destinationPresent )
	{
		Address::Net dnet = destination.net();
		result += static_cast<unsigned char>( dnet >> 8 );
		result += static_cast<unsigned char>( dnet & 0xFF );

		result += static_cast<unsigned char>( destination.adr.size() );

		result.append( destination.adr.begin(), destination.adr.end() );
	}

	if ( sourcePresent )
	{
		Address::Net snet = source.net();
		result += static_cast<unsigned char>( snet >> 8 );
		result += static_cast<unsigned char>( snet & 0xFF );

		result += static_cast<unsigned char>( source.adr.size() );

		result.append( source.adr.begin(), source.adr.end() );
	}

	if ( destinationPresent )
	{
		result += hopCount;
	}

	if ( networkLayerMessage )
	{
		result += messageType;

		if ( messageType >= 0x80 )
		{
			result += vendorId[0];
			result += vendorId[1];
		}
	}

	result.append( apduIt.first, apduIt.last );

	return result;
}

std::string Npdu::apdu() const
{
	return std::string( apduIt.first, apduIt.last );
}


//-----------------------------------------------------------------------------
// class NpduWhoIsRouterToNetwork

NpduWhoIsRouterToNetwork::NpduWhoIsRouterToNetwork()
	: Npdu( WhoIsRouterToNetwork )
	, allNetwork( false )
{
}

NpduWhoIsRouterToNetwork::NpduWhoIsRouterToNetwork(const Npdu & aNpdu)
	: Npdu( aNpdu )
{
	if ( apduIt.endOfPdu() )
	{
		allNetwork = true;
	}
	else
	{
		allNetwork = false;

		net = *apduIt;
		net <<= 8;
		net += *++apduIt;
	}
}

std::string NpduWhoIsRouterToNetwork::npdu()
{
	std::string apdu;

	if ( !allNetwork )
	{
		apdu += static_cast<unsigned char>( net >> 8 );
		apdu += static_cast<unsigned char>( net & 0xFF );
	}

	apduIt.first = apdu.begin();
	apduIt.last = apdu.end();

	return Npdu::npdu();
}


//-----------------------------------------------------------------------------
// class NpduNetworkList

NpduNetworkList::NpduNetworkList(MessageType aMessageType)
	: Npdu( aMessageType )
{
}

NpduNetworkList::NpduNetworkList(const Npdu & aNpdu)
	: Npdu( aNpdu )
{
	do
	{
		Address::Net net;
		net = *apduIt++;
		net <<= 8;
		net += *apduIt++;

		nets.push_back( net );
	}
	while ( !apduIt.endOfPdu() );
}

std::string NpduNetworkList::npdu()
{
	std::string apdu;

	for ( Nets::const_iterator netIt = nets.begin(); netIt != nets.end(); ++netIt )
	{
		apdu += static_cast<unsigned char>( *netIt >> 8 );
		apdu += static_cast<unsigned char>( *netIt & 0xFF );
	}

	apduIt.first = apdu.begin();
	apduIt.last = apdu.end();

	return Npdu::npdu();
}


//-----------------------------------------------------------------------------
// class NpduIAmRouterToNetwork

NpduIAmRouterToNetwork::NpduIAmRouterToNetwork()
	: NpduNetworkList( IAmRouterToNetwork )
{
}

NpduIAmRouterToNetwork::NpduIAmRouterToNetwork(const Npdu & aNpdu)
	: NpduNetworkList( aNpdu )
{
}


//-----------------------------------------------------------------------------
// class NpduICouldBeRouterToNetwork

NpduICouldBeRouterToNetwork::NpduICouldBeRouterToNetwork()
	: Npdu( ICouldBeRouterToNetwork )
{
}

NpduICouldBeRouterToNetwork::NpduICouldBeRouterToNetwork(const Npdu & aNpdu)
	: Npdu( aNpdu )
{
	net = *apduIt;
	net <<= 8;
	net += *++apduIt;

	performanceIndex = *apduIt;
}

std::string NpduICouldBeRouterToNetwork::npdu()
{
	std::string apdu;

	apdu += static_cast<unsigned char>( net >> 8 );
	apdu += static_cast<unsigned char>( net & 0xFF );

	apdu += performanceIndex;

	apduIt.first = apdu.begin();
	apduIt.last = apdu.end();

	return Npdu::npdu();
}


//-----------------------------------------------------------------------------
// class NpduRejectMessageToNetwork

NpduRejectMessageToNetwork::NpduRejectMessageToNetwork()
	: Npdu( RejectMessageToNetwork )
{
}

NpduRejectMessageToNetwork::NpduRejectMessageToNetwork(const Npdu & aNpdu)
	: Npdu( aNpdu )
{
	rejectionReason = *apduIt;

	net = *++apduIt;
	net <<= 8;
	net += *++apduIt;
}

std::string NpduRejectMessageToNetwork::npdu()
{
	std::string apdu;

	apdu += rejectionReason;

	apdu += static_cast<unsigned char>( net >> 8 );
	apdu += static_cast<unsigned char>( net & 0xFF );

	apduIt.first = apdu.begin();
	apduIt.last = apdu.end();

	return Npdu::npdu();
}


//-----------------------------------------------------------------------------
// class NpduRouterBusyToNetwork

NpduRouterBusyToNetwork::NpduRouterBusyToNetwork()
	: NpduNetworkList( RouterBusyToNetwork )
{
}

NpduRouterBusyToNetwork::NpduRouterBusyToNetwork(const Npdu & aNpdu)
	: NpduNetworkList( aNpdu )
{
}


//-----------------------------------------------------------------------------
// class NpduRouterAvailableToNetwork

NpduRouterAvailableToNetwork::NpduRouterAvailableToNetwork()
	: NpduNetworkList( RouterAvailableToNetwork )
{
}

NpduRouterAvailableToNetwork::NpduRouterAvailableToNetwork(const Npdu & aNpdu)
	: NpduNetworkList( aNpdu )
{
}


} }
