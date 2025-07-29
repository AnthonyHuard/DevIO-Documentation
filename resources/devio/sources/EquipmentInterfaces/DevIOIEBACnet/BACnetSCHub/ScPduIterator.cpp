//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2023					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
#pragma warning( disable : 4786 4275)
#endif

#include "BACnetSCHub/ScPduIterator.h"
#include <string>

namespace DevIO { namespace BACnetSCHub {

//-----------------------------------------------------------------------------
// class PduIterator
ScPduIterator::ScPduIterator()
{
}

ScPduIterator::ScPduIterator(const std::string& pdu)
	: first(pdu.begin())
	, last(pdu.end())
{
}

ScPduIterator::ScPduIterator(const std::string::const_iterator& first, const std::string::const_iterator& last)
	: first(first)
	, last(last)
{
}

ScPduIterator ScPduIterator::advance(int o)
{
	if (first == last) throwErrorEndOfPdu();
	first += o;
	return *this;
}

ScPduIterator& ScPduIterator::operator++()
{
	if (first == last) throwErrorEndOfPdu();
	++first;
	return *this;
}

ScPduIterator ScPduIterator::operator++(int)
{
	if (first == last) throwErrorEndOfPdu();
	ScPduIterator before = *this;
	++first;
	return before;
}

unsigned char ScPduIterator::operator*() const
{
	if (first == last) throwErrorEndOfPdu();
	return *first;
}

bool ScPduIterator::endOfPdu() const
{
	return first == last;
}

void ScPduIterator::throwErrorEndOfPdu() const
{
	throw ErrorEndOfScPdu::create("Error: end of PDU reached while decoding");
}
}}