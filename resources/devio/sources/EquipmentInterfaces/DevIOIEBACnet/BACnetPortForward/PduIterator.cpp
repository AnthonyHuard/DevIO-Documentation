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
   #pragma warning( disable : 4786 4275)
#endif

#include "BACnetPortForward/PduIterator.h"

namespace DevIO { namespace BACnetPortForward {


//-----------------------------------------------------------------------------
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
	return *this;
}

PduIterator PduIterator::operator++(int)
{
	if ( first == last ) throwErrorEndOfPdu();
	PduIterator before = *this;
	++first;
	return before;
}

unsigned char PduIterator::operator*() const
{
	if ( first == last ) throwErrorEndOfPdu();
	return *first;
}

bool PduIterator::endOfPdu() const
{
	return first == last;
}

void PduIterator::throwErrorEndOfPdu() const
{
	throw ErrorEndOfPdu::create("Error: end of PDU reached while decoding");
}


} }
