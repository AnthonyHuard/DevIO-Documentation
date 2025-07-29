#ifdef _MSC_VER
   #pragma warning( disable : 4786 4251 )
#endif

#include "pduiterator.h"
#include <bitset>

namespace DevIO { namespace IESMS {

// class PduBitIterator
PduBitIterator::PduBitIterator()
{
}

PduBitIterator::PduBitIterator(const std::string & pdu)
	: m_first( pdu.begin() )
	, m_last( pdu.end() )
	, m_nbBitsLu( 0 )
	, m_pduSize( pdu.size() )
{
}

PduBitIterator::PduBitIterator(const std::string::const_iterator & first, const std::string::const_iterator & last)
	: m_first( first )
	, m_last( last )
	, m_nbBitsLu( 0 )
	, m_pduSize( last - first )
{
}

PduBitIterator & PduBitIterator::operator++()
{
	if ( m_first == m_last )
		throwErrorEndOfPdu();
		
	++m_nbBitsLu;

	if ( m_nbBitsLu == 8 )
	{
		m_nbBitsLu = 0;
		++m_first;
	}
	return *this;
}

bool PduBitIterator::operator*() const
{
	if ( m_first == m_last ) 
		throwErrorEndOfPdu();

	return ((*m_first << m_nbBitsLu) & 0x80) ? 1 : 0;
}

bool PduBitIterator::endOfPdu() const
{
	return m_first == m_last;
}

size_t PduBitIterator::remainingSize() const
{
	return m_last - m_first;
}

void PduBitIterator::throwErrorEndOfPdu() const
{
	throw ErrorEndOfPdu("Error: end of PDU reached while decoding");
}

// class PduIterator
PduIterator::PduIterator()
{
}

PduIterator::PduIterator(const std::string & pdu)
	: m_pduBitIterator( pdu )
{
}

PduIterator::PduIterator(const std::string::const_iterator & first, const std::string::const_iterator & last)
	: m_pduBitIterator( first, last )
{
}

unsigned long PduIterator::getImpl( size_t nbBits )
{
	unsigned long value = 0;

	for ( size_t iBit = 0; iBit != nbBits; ++iBit )
	{
		value <<= 1;
		value |= static_cast<unsigned long>(*m_pduBitIterator);
		++m_pduBitIterator;
	}
	return value;
}

long PduIterator::getImpl2( size_t nbBits )
{
	unsigned long value = 0;
	unsigned long test =0;
	bool firstBit = true, valueNegative = false;

	for ( size_t iBit = 0; iBit != nbBits; ++iBit )
	{
		test <<=1;
		test |= 1; // mettre (nbBits) fois de 1 a droite
		value <<= 1;

		if(firstBit)
		{
			if(*m_pduBitIterator) //Premier Bit =1 =====> Valeur négative
			{
				valueNegative = true;
			}
			firstBit = false;
		}

		value |= static_cast<long>(*m_pduBitIterator);
		++m_pduBitIterator;
	}

	if(valueNegative)
	{
		value = ~value; // Complément à 2
		value = value & test;
		value += 1;
		return( value*(-1) );
	}

	return value;
}
void PduIterator::decal( size_t nbBits )
{
	for ( size_t iBit = 0; iBit != nbBits; ++iBit )
	{
		++m_pduBitIterator;
	}
}

size_t PduIterator::getRemainingSize()
{
	return m_pduBitIterator.remainingSize();
}

bool PduIterator::endOfPdu()
{
	return m_pduBitIterator.endOfPdu();
}

}}