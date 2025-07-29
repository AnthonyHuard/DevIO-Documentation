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
#pragma warning( disable : 4275 )
#endif

#include "PduIterator.h"

namespace DevIO { namespace ICModem {


// class PduIterator

PduIterator::PduIterator()
{
}

PduIterator::PduIterator(const std::string & pdu)
	: first( pdu.begin() )
	, last( pdu.end() )
{
}

PduIterator::PduIterator(const std::string::const_iterator & first, const std::string::const_iterator & last)
	: first( first )
	, last( last )
{
}

PduIterator & PduIterator::operator++()
{
	if ( first == last ) throwErrorEndOfPdu();
	++first;
	if ( first == last ) throwErrorEndOfPdu();
	++first;
	return *this;
}

PduIterator PduIterator::operator++(int)
{
	if ( first == last ) throwErrorEndOfPdu();
	PduIterator before = *this;
	++first;
	if ( first == last ) throwErrorEndOfPdu();
	++first;
	return before;
}

unsigned char PduIterator::operator*() const
{
	if ( first == last ) throwErrorEndOfPdu();
	std::string::const_iterator current = first;
	unsigned char value = hexToBin( *current ) << 4;
	++current;
	if ( current == last ) throwErrorEndOfPdu();
	value |= hexToBin( *current );
	return value;
}

bool PduIterator::endOfPdu() const
{
	return first == last;
}

void PduIterator::throwErrorEndOfPdu() const
{
	throw EndOfPduError::create("Error: end of PDU reached while decoding");
}

char PduIterator::hexToBin(char hexOctet)
{
	if ( hexOctet >= '0' && hexOctet <= '9' )
		return hexOctet - '0';

	if ( hexOctet >= 'A' && hexOctet <= 'F' )
		return 10 + hexOctet - 'A';

	if ( hexOctet >= 'a' && hexOctet <= 'f' )
		return 10 + hexOctet - 'a';

	throw BadHexDigitError::create("Error: bad hex digit: %s (0x%X)") % hexOctet % static_cast<unsigned short>(hexOctet);
}


} }
