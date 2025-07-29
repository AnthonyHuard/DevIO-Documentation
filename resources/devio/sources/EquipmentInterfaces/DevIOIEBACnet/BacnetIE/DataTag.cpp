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
   #pragma warning( disable : 4786 4275 )
#endif

#include "BACnetIE/DataTag.h"
#include "BACnetIE/DataTypes.h"
#include <deque>
#include <math.h>

namespace DevIO { namespace BACnetIE {


//-----------------------------------------------------------------------------
// class Tag
Tag::Tag()
	: m_optionMode( Required )
	, m_context( NoContext )
{
}

Tag::Tag(const Tag & rhs)
	: m_optionMode( Required )
	, m_context( NoContext )
{
	// On ne copie pas m_optionMode et m_context
}

Tag::~Tag()
{
}

Tag & Tag::operator=(const Tag & rhs)
{
	// On ne copie pas m_optionMode et m_context
	return *this;
}

std::string Tag::encode() const
{
	std::ostringstream os;
	encode( os );
	return os.str();
}

bool Tag::encode(std::ostream & os) const
{
	if ( hasValue() )
	{
		doEncode( os );
		return true;
	}
	else
	{
		if ( m_optionMode == Optional ) return false;
		throw ErrorNoValue("Error: cannot encode required tag with no value");
	}
}

void Tag::decode(const std::string & pdu)
{
	decode( PduIterator( pdu ) );
}

void Tag::decode(PduIterator & pduIterator)
{
	clear();
	doDecode( pduIterator );

	if ( !pduIterator.endOfPdu() )
		throw ErrorBadPdu("Error: PDU too long");
}

void Tag::decodeFromAny(const AnyTag & rhs)
{
	if ( !rhs.hasValue() )
		throw ErrorNoValue("Error: cannot decode an any with no value");

	decode( rhs.subPdu() );
}

bool Tag::decodeTag(Tag * tag, PduIterator & pduIterator)
{
	return tag->doDecode( pduIterator );
}


std::ostream & operator<<(std::ostream & os, const Tag & rhs)
{
	rhs.traceTo(os, "", "   ");
	return os;
}


//-----------------------------------------------------------------------------
// class Tag::InitialOctet
void Tag::InitialOctet::encode(std::ostream & os)
{
	unsigned char octet;

	octet = lengthOrValueOrType & 0x07;
	octet |= (tagClass ? 0x08 : 0x00);

	if ( tagNumber < 0x0F )
	{
		octet |= tagNumber << 4;
		os << octet;
	}
	else
	{
		octet |= 0xF0;
		os << octet << tagNumber;
	}
}

void Tag::InitialOctet::decode(PduIterator & pduIterator)
{
	unsigned char octet = *pduIterator++;

	tagNumber = octet >> 4;
	tagClass = (octet & 0x08) == 0x08;
	lengthOrValueOrType = octet & 0x07;

	if ( tagNumber == 0x0F )
	{
		tagNumber = *pduIterator++;
	}
}


//-----------------------------------------------------------------------------
// class Tag::OptionModeCache
Tag::OptionModeCache::OptionModeCache(Tag * tag)
	: m_tag( tag )
	, m_optionMode( tag->m_optionMode )
{
}

Tag::OptionModeCache::~OptionModeCache()
{
	if ( m_tag->m_optionMode != m_optionMode ) m_tag->m_optionMode = m_optionMode;
}

const OptionMode & Tag::OptionModeCache::original() const
{
	return m_optionMode;
}

OptionMode & Tag::OptionModeCache::actual() const
{
	return m_tag->m_optionMode;
}


//-----------------------------------------------------------------------------
// class PrimitiveTag
PrimitiveTag::PrimitiveTag()
	: m_hasValue( false )
{
}

bool PrimitiveTag::hasValue() const
{
	return m_hasValue;
}

void PrimitiveTag::clear()
{
	m_hasValue = false;
}

void PrimitiveTag::encodeInitialOctets(std::ostream & os, unsigned char dataType, unsigned long lengthOrValueOrType) const
{
	InitialOctet initialOctet;

	if ( m_context == NoContext )
	{
		initialOctet.tagNumber = dataType;
		initialOctet.tagClass = false;
	}
	else
	{
		initialOctet.tagNumber = m_context;
		initialOctet.tagClass = true;
	}

	if ( lengthOrValueOrType >= 5 )
	{
		initialOctet.lengthOrValueOrType = 5;
	}
	else
	{
		initialOctet.lengthOrValueOrType = static_cast<unsigned char>(lengthOrValueOrType);
	}

	initialOctet.encode( os );

	if ( lengthOrValueOrType >= 65536 )
	{
		os	<< '\xFF'
			<< static_cast<unsigned char>( lengthOrValueOrType >> 24 )
			<< static_cast<unsigned char>( lengthOrValueOrType >> 16 & 0xFF )
			<< static_cast<unsigned char>( lengthOrValueOrType >> 8 & 0xFF )
			<< static_cast<unsigned char>( lengthOrValueOrType & 0xFF );
	}
	else if ( lengthOrValueOrType >= 254 )
	{
		os	<< '\xFE'
			<< static_cast<unsigned char>( lengthOrValueOrType >> 8 )
			<< static_cast<unsigned char>( lengthOrValueOrType & 0xFF );
	}
	else if ( lengthOrValueOrType >= 5 )
	{
		os << static_cast<unsigned char>( lengthOrValueOrType );
	}
}

bool PrimitiveTag::decodeInitialOctets(PduIterator & pduIterator, unsigned char dataType, unsigned long & lengthOrValueOrType) const
{
	if ( pduIterator.endOfPdu() && m_optionMode == Optional ) return false;

	InitialOctet initialOctet;
	initialOctet.decode( pduIterator );

	if ( m_context == NoContext )
	{
		if ( initialOctet.tagClass )
			return throwErrorBadPdu("Error: bad PDU tag class");

		if ( initialOctet.tagNumber != dataType )
			return throwErrorBadPdu("Error: bad PDU tag data type");
	}
	else
	{
		if ( !initialOctet.tagClass )
			return throwErrorBadPdu("Error: bad PDU tag class");

		if ( initialOctet.tagNumber != m_context )
			return throwErrorBadPdu("Error: bad PDU tag context");
	}

	if ( initialOctet.lengthOrValueOrType == OpeningType || initialOctet.lengthOrValueOrType == ClosingType )
	{
		return throwErrorBadPdu("Error: bad PDU tag length or value");
	}
	else if ( initialOctet.lengthOrValueOrType == 5 )
	{
		if ( *pduIterator == 255 )
		{
			++pduIterator;
			lengthOrValueOrType = static_cast<unsigned long>( *pduIterator++ ) << 24;
			lengthOrValueOrType |= static_cast<unsigned long>( *pduIterator++ ) << 16;
			lengthOrValueOrType |= static_cast<unsigned long>( *pduIterator++ ) << 8;
			lengthOrValueOrType |= static_cast<unsigned long>( *pduIterator++ );
		}
		else if ( *pduIterator == 254 )
		{
			++pduIterator;
			lengthOrValueOrType |= static_cast<unsigned long>( *pduIterator++ ) << 8;
			lengthOrValueOrType |= static_cast<unsigned long>( *pduIterator++ );
		}
		else
		{
			lengthOrValueOrType = *pduIterator++;
		}
	}
	else
	{
		lengthOrValueOrType = initialOctet.lengthOrValueOrType;
	}

	return true;
}

bool PrimitiveTag::throwErrorBadPdu(const char * message) const
{
	if ( m_optionMode == Optional ) return false;
	throw ErrorBadPdu(message);
}

void PrimitiveTag::decodeFromAnyPrimitive(const AnyPrimitiveTag & rhs)
{
	if ( !rhs.hasValue() )
		throw ErrorNoValue("Error: cannot decode an any primitive with no value");

	decode( rhs.subPdu() );
}


//-----------------------------------------------------------------------------
// class NullTag
unsigned char NullTag::dataType() const
{
	return NullType;
}

NullTag & NullTag::operator=(const NullValueType &)
{
	m_hasValue = true;
	return *this;
}

void NullTag::traceTo(std::ostream & os, std::string indent, std::string addIndent) const
{
	if ( m_hasValue )
	{
		os << "Null";
	}
	else
	{
		os << "Null with no value";
	}
}

void NullTag::doEncode(std::ostream & os) const
{
	encodeInitialOctets(os, NullType, 0);
}

bool NullTag::doDecode(PduIterator & pduIterator)
{
	unsigned long value;
	if ( !decodeInitialOctets(pduIterator, NullType, value) ) return false;
	if ( value != 0 ) throw ErrorBadPdu("Error: bad PDU tag value");
	m_hasValue = true;
	return true;
}


//-----------------------------------------------------------------------------
// class BooleanTag
unsigned char BooleanTag::dataType() const
{
	return BooleanType;
}

BooleanTag & BooleanTag::operator=(const bool & rhs)
{
	m_value = rhs;
	m_hasValue = true;
	return *this;
}

BooleanTag::operator const bool &() const
{
	return m_value;
}

void BooleanTag::traceTo(std::ostream & os, std::string indent, std::string addIndent) const
{
	if ( m_hasValue )
	{
		os << (m_value ? "True" : "False");
	}
	else
	{
		os << "Boolean with no value";
	}
}

void BooleanTag::doEncode(std::ostream & os) const
{
	if ( m_context == NoContext )
	{
		encodeInitialOctets(os, BooleanType, m_value);
	}
	else
	{
		encodeInitialOctets(os, BooleanType, 1);
		os << static_cast<unsigned char>( m_value );
	}
}

bool BooleanTag::doDecode(PduIterator & pduIterator)
{
	unsigned long value;

	if ( m_context == NoContext )
	{
		if ( !decodeInitialOctets(pduIterator, BooleanType, value) ) return false;
	}
	else
	{
		unsigned long length;
		if ( !decodeInitialOctets(pduIterator, BooleanType, length) ) return false;

		if ( length != 1 )
			throw ErrorBadPdu("Error: bad PDU tag length");

		value = *pduIterator++;
	}

	if ( value == 0 ) m_value = false;
	else if ( value == 1 ) m_value = true;
	else throw ErrorBadPdu("Error: bad PDU tag value");

	m_hasValue = true;
	return true;
}


//-----------------------------------------------------------------------------
// class UnsignedIntegerTagBase
bool UnsignedIntegerTagBase::operator==(const UnsignedIntegerTagBase & rhs) const
{
	if ( !m_hasValue )
	{
		return !rhs.m_hasValue;
	}
	else if ( !rhs.m_hasValue )
	{
		return false;
	}

	return m_value == rhs.m_value;
}

void UnsignedIntegerTagBase::doEncode(std::ostream & os) const
{
	std::deque<unsigned char> bytes;

	if ( m_value != 0 )
	{
		unsigned long value = m_value;

		while ( value != 0 )
		{
			bytes.push_front( value & 0xFF );
			value >>= 8;
		}
	}
	else
	{
		bytes.push_front(static_cast<unsigned char>(m_value) );
	}

	encodeInitialOctets( os, dataType(), bytes.size() );

	for ( size_t i = 0; i < bytes.size(); ++i )
		os << bytes[ i ];
}

bool UnsignedIntegerTagBase::doDecode(PduIterator & pduIterator)
{
	unsigned long length;
	if ( !decodeInitialOctets(pduIterator, dataType(), length) ) return false;

	if ( length < 1 )
		throw ErrorBadPdu("Error: bad PDU tag length");

	if ( length > 4 )
	{
		// Overflow
		m_value = 0xFFFFFFFFU;

		for (unsigned long i = 0; i < length; ++i)
			++pduIterator;
	}
	else
	{
		m_value = 0;

		if ( length == 4U )
			m_value |= static_cast<unsigned long>( *pduIterator++ ) << 24;

		if ( length >= 3U )
			m_value |= static_cast<unsigned long>( *pduIterator++ ) << 16;

		if ( length >= 2U )
			m_value |= static_cast<unsigned long>( *pduIterator++ ) << 8;

		m_value |= static_cast<unsigned long>( *pduIterator++ );
	}

	m_hasValue = true;
	return true;
}


//-----------------------------------------------------------------------------
// class UnsignedIntegerTag
unsigned char UnsignedIntegerTag::dataType() const
{
	return UnsignedIntegerType;
}

UnsignedIntegerTag & UnsignedIntegerTag::operator=(const unsigned long & rhs)
{
	m_value = rhs;
	m_hasValue = true;
	return *this;
}

UnsignedIntegerTag::operator const unsigned long &() const
{
	return m_value;
}

void UnsignedIntegerTag::traceTo(std::ostream & os, std::string indent, std::string addIndent) const
{
	if ( m_hasValue )
	{
		os	<< std::noshowbase << std::uppercase
			<< std::dec << m_value
			<< " = 0x"
			<< std::hex << m_value;
	}
	else
	{
		os << "UnsignedInteger with no value";
	}
}


//-----------------------------------------------------------------------------
// class SignedIntegerTag
unsigned char SignedIntegerTag::dataType() const
{
	return SignedIntegerType;
}

SignedIntegerTag & SignedIntegerTag::operator=(const long & rhs)
{
	m_value = rhs;
	m_hasValue = true;
	return *this;
}

SignedIntegerTag::operator const long &() const
{
	return m_value;
}

void SignedIntegerTag::traceTo(std::ostream & os, std::string indent, std::string addIndent) const
{
	if ( m_hasValue )
	{
		os << std::dec << m_value;
	}
	else
	{
		os << "SignedInteger with no value";
	}
}

void SignedIntegerTag::doEncode(std::ostream & os) const
{
	std::deque<unsigned char> bytes;
	long value = m_value;

	while ( value != 0 && value != -1 )
	{
		bytes.push_front( value & 0xFF );
		value >>= 8;
	}

	if ( bytes.empty() )
		bytes.push_front(static_cast<unsigned char>(m_value) );

	if ( m_value > 0 && (bytes[0] & 0x80) == 0x80 )
		bytes.push_front( 0 );
	else if ( m_value < 0 && (bytes[0] & 0x80) == 0 )
		bytes.push_front( 0xFF );

	encodeInitialOctets( os, SignedIntegerType, bytes.size() );

	for ( size_t i = 0; i < bytes.size(); ++i )
		os << bytes[ i ];
}

bool SignedIntegerTag::doDecode(PduIterator & pduIterator)
{
	unsigned long length;
	if ( !decodeInitialOctets(pduIterator, SignedIntegerType, length) ) return false;

	if ( length < 1 )
		throw ErrorBadPdu("Error: bad PDU tag length");

	if ( length > 4 )
	{
		// Overflow
		if ((*pduIterator & 0x80) == 0x80)
			m_value = 0x80000000;
		else
			m_value = 0x7FFFFFFF;

		for (unsigned long i = 0; i < length; ++i)
			++pduIterator;
	}
	else
	{
		if ( (*pduIterator & 0x80 ) == 0x80 )
		{
			switch ( length )
			{
			case 1: m_value = 0xFFFFFF00; break;
			case 2: m_value = 0xFFFF0000; break;
			case 3: m_value = 0xFF000000; break;
			case 4: m_value = 0x00000000; break;
			}
		}
		else
		{
			m_value = 0;
		}

		if ( length == 4U )
			m_value |= static_cast<long>( *pduIterator++ ) << 24;

		if ( length >= 3U )
			m_value |= static_cast<long>( *pduIterator++ ) << 16;

		if ( length >= 2U )
			m_value |= static_cast<long>( *pduIterator++ ) << 8;

		m_value |= static_cast<long>( *pduIterator++ );
	}

	m_hasValue = true;
	return true;
}


//-----------------------------------------------------------------------------
// class OctetStringTag
unsigned char OctetStringTag::dataType() const
{
	return OctetStringType;
}

OctetStringTag & OctetStringTag::operator=(const std::string & rhs)
{
	m_value = rhs;
	m_hasValue = true;
	return *this;
}

OctetStringTag::operator const std::string &() const
{
	return m_value;
}

void OctetStringTag::traceTo(std::ostream & os, std::string indent, std::string addIndent) const
{
	if ( m_hasValue )
	{
		size_t column = 0;
		os << std::setfill('0') << std::hex << std::noshowbase << std::uppercase;
		os << "[";

		for ( std::string::const_iterator it = m_value.begin(); it != m_value.end(); ++it )
		{
			if ( column == 5 )
			{
				os << " ";
			}

			if ( column == 10 )
			{
				os << " ]" << std::endl << indent << addIndent << "[";
				column = 0;
			}
			
			os	<< " "
				<< std::setw(2)
				<< static_cast<unsigned short>( static_cast<unsigned char>(*it) );
			++column;
		}

		os << " ]";
	}
	else
	{
		os << "OctetString with no value";
	}
}

void OctetStringTag::doEncode(std::ostream & os) const
{
	encodeInitialOctets( os, OctetStringType, m_value.size() );

	os.write( m_value.c_str(), m_value.size() );
}

bool OctetStringTag::doDecode(PduIterator & pduIterator)
{
	unsigned long length;
	if ( !decodeInitialOctets(pduIterator, OctetStringType, length) ) return false;

	m_value.erase();
	for ( unsigned long i = 0; i < length; ++i )
	{
		m_value += *pduIterator++;
	}

	m_hasValue = true;
	return true;
}


//-----------------------------------------------------------------------------
// class CharacterStringTag
unsigned char CharacterStringTag::dataType() const
{
	return CharacterStringType;
}

CharacterStringTag & CharacterStringTag::setAnsiX34(const std::string & rhs)
{
	m_characterSet = ANSI_X3_4;
	m_value = rhs;
	m_hasValue = true;
	return *this;
}

CharacterStringTag & CharacterStringTag::setIso88591(const std::string & rhs)
{
	m_characterSet = ISO_8859_1;
	m_value = rhs;
	m_hasValue = true;
	return *this;
}

const std::string & CharacterStringTag::asAnsiX34() const
{
	switch ( m_characterSet )
	{
		case ANSI_X3_4:		return m_value;
		default:
			throw ErrorUnsupportedCharacterSet("Error: unsupported character set");
	}
}

const std::string & CharacterStringTag::asIso88591() const
{
	switch ( m_characterSet )
	{
		case ANSI_X3_4:		return m_value;
		case ISO_8859_1:	return m_value;
		default:
			throw ErrorUnsupportedCharacterSet("Error: unsupported character set");
	}
}

void CharacterStringTag::traceTo(std::ostream & os, std::string indent, std::string addIndent) const
{
	if ( m_hasValue )
	{
		os << "CharacterString(" << characterSetAsText();
		if ( m_characterSet == IBM_MICROSOFT_DBCS )
		{
			os << ", " << std::dec << m_codePage;
		}
		os << "):";

		size_t column = 0;
		os	<< std::setfill('0') << std::hex << std::noshowbase << std::uppercase
			<< std::endl << indent << addIndent << "\"";

		for ( std::string::const_iterator it = m_value.begin(); it != m_value.end(); ++it )
		{
			if ( column >= 80 )
			{
				os << "\"" << std::endl << indent << addIndent << "\"";
				column = 0;
			}
			
			if (isprint(static_cast<unsigned char>(*it)))
			{
				os << *it;
				++column;
			}
			else
			{
				os	<< "\\x"
					<< std::setw(2)
					<< static_cast<unsigned short>( static_cast<unsigned char>(*it) );
				column += 4;
			}
		}

		os << "\"";
	}
	else
	{
		os << "CharacterString with no value";
	}
}

const char * CharacterStringTag::characterSetAsText() const
{
	#define RETURN_CHARACTER_SET_AS_TEXT( name, value ) case value: return #name;

	switch ( m_characterSet )
	{
		FOR_EACH_CHARACTER_SET( RETURN_CHARACTER_SET_AS_TEXT )
		default: return "Unknown characterSet";
	}

	#undef RETURN_CHARACTER_SET_AS_TEXT
}

void CharacterStringTag::doEncode(std::ostream & os) const
{
	encodeInitialOctets(
		os,
		CharacterStringType,
		1 + (m_characterSet == IBM_MICROSOFT_DBCS ? 2 : 0) + m_value.size()
		);

	os << static_cast<unsigned char>( m_characterSet );

	if ( m_characterSet == IBM_MICROSOFT_DBCS )
	{
		os	<< static_cast<unsigned char>( m_codePage >> 8 )
			<< static_cast<unsigned char>( m_codePage & 0xFF );
	}

	os.write( m_value.c_str(), m_value.size() );
}

bool CharacterStringTag::doDecode(PduIterator & pduIterator)
{
	unsigned long length;
	if ( !decodeInitialOctets(pduIterator, CharacterStringType, length) ) return false;

	if ( length < 1 )
		throw ErrorBadPdu("Error: bad PDU tag length");

	--length;

	switch ( *pduIterator++ )
	{
		case IBM_MICROSOFT_DBCS:
		{
			m_characterSet = IBM_MICROSOFT_DBCS;

			if ( length < 2 )
				throw ErrorBadPdu("Error: bad PDU tag length");

			length -= 2;

			m_codePage	= static_cast<unsigned short>( *pduIterator++ ) << 8
						| static_cast<unsigned short>( *pduIterator++ );

			break;
		}
		case ANSI_X3_4:		m_characterSet = ANSI_X3_4; break;
		case JIS_C_6226:	m_characterSet = JIS_C_6226; break;
		case UCS_4:			m_characterSet = UCS_4; break;
		case UCS_2:			m_characterSet = UCS_2; break;
		case ISO_8859_1:	m_characterSet = ISO_8859_1; break;
		default:
			throw ErrorBadPdu("Error: bad PDU tag character set");
	}

	m_value.erase();
	for ( unsigned long i = 0; i < length; ++i )
	{
		m_value += *pduIterator++;
	}

	m_hasValue = true;
	return true;
}


//-----------------------------------------------------------------------------
// class BitStringTagBase
BitStringTagBase::BitStringTagBase( std::vector<bool>::size_type size )
	: m_value( size, false )
{
}

unsigned char BitStringTagBase::dataType() const
{
	return BitStringType;
}

void BitStringTagBase::traceBitStringTo(std::ostream & os, const char * className, std::string indent, std::string addIndent) const
{
	if ( m_hasValue )
	{
		os	<< className
			<< std::endl << indent << addIndent << "[";

		size_t index = 0;

		for ( std::vector<bool>::const_iterator valueIt = m_value.begin(); valueIt != m_value.end(); ++valueIt, ++index )
		{
			os	<< std::endl << indent << addIndent << "<" << std::dec << index << "-" << indexTypeToText(index) << "> = "
				<< (*valueIt ? "True" : "False");
		}

		os << std::endl << indent << addIndent << "]";
	}
	else
	{
		os << className << " with no value";
	}
}

void BitStringTagBase::doEncode(std::ostream & os) const
{
	unsigned char unusedBits = (8 - m_value.size() % 8) % 8;

	encodeInitialOctets( os, BitStringType, static_cast<unsigned long>(1 + ceil( m_value.size() / 8.0 )) );

	os << unusedBits;

	unsigned char currentOctet = 0;
	unsigned char currentBit = 0;

	for ( std::vector<bool>::const_iterator valueIt = m_value.begin(); valueIt != m_value.end(); ++valueIt )
	{
		currentOctet <<= 1;
		currentOctet |= (*valueIt ? 1 : 0);

		if ( ++currentBit == 8 )
		{
			os << currentOctet;
			currentOctet = 0;
			currentBit = 0;
		}
	}

	if ( currentBit != 0 )
	{
		currentOctet <<= unusedBits;
		os << currentOctet;
	}
}

bool BitStringTagBase::doDecode(PduIterator & pduIterator)
{
	unsigned long length;
	if ( !decodeInitialOctets(pduIterator, BitStringType, length) ) return false;

	if ( length < 1 )
		throw ErrorBadPdu("Error: bad PDU tag length");

	--length;
	unsigned char unusedBits = *pduIterator++;

	if ( unusedBits > 7 || length == 0 && unusedBits != 0 || length * 8 - unusedBits < m_value.size() )
		throw ErrorBadPdu("Error: bad PDU tag number of unsused bits");

	unsigned char currentOctet;
	char currentBit = -1;

	for ( std::vector<bool>::iterator valueIt = m_value.begin(); valueIt != m_value.end(); ++valueIt )
	{
		if ( currentBit == -1 )
		{
			currentOctet = *pduIterator++;
			currentBit = 7;
		}

		*valueIt = currentOctet >> currentBit-- & 0x01;
	}

	m_hasValue = true;
	return true;
}


//-----------------------------------------------------------------------------
// class BitStringTagWithAccessor
BitStringTagWithAccessor::BitStringTagWithAccessor( std::vector<bool>::size_type size )
	: BitStringTagBase( size )
{
}

void BitStringTagWithAccessor::clear()
{
	PrimitiveTag::clear();

	for ( std::vector<bool>::iterator valueIt = m_value.begin(); valueIt != m_value.end(); ++valueIt )
	{
		*valueIt = false;
	}
}

void BitStringTagWithAccessor::setAllTo(bool value)
{
	for ( std::vector<bool>::iterator valueIt = m_value.begin(); valueIt != m_value.end(); ++valueIt )
	{
		*valueIt = value;
	}

	m_hasValue = true;
}

void BitStringTagWithAccessor::setHasValue()
{
	m_hasValue = true;
}


//-----------------------------------------------------------------------------
// class BitStringTagWithAccessor::Bit
BitStringTagWithAccessor::Bit::Bit(BitStringTagWithAccessor & bitStringTag, std::vector<bool>::reference value)
	: m_bitStringTag( bitStringTag )
	, m_value( value )
{
}

BitStringTagWithAccessor::Bit & BitStringTagWithAccessor::Bit::operator=(const bool & rhs)
{
	m_value = rhs;
	m_bitStringTag.setHasValue();
	return *this;
}

BitStringTagWithAccessor::Bit::operator bool() const
{
	return m_value;
}


//-----------------------------------------------------------------------------
// class BitStringTag
BitStringTag::BitStringTag()
	: BitStringTagBase( 0 )
{
}

const char * BitStringTag::indexTypeToText(const int & index) const
{
	return "?";
}

void BitStringTag::traceTo(std::ostream & os, std::string indent, std::string addIndent) const
{
	traceBitStringTo(os, "BitString", indent, addIndent);
}

bool BitStringTag::doDecode(PduIterator & pduIterator)
{
	unsigned long length;
	if ( !decodeInitialOctets(pduIterator, BitStringType, length) ) return false;

	if ( length < 1 )
		throw ErrorBadPdu("Error: bad PDU tag length");

	--length;
	unsigned char unusedBits = *pduIterator++;

	if ( unusedBits > 7 || length == 0 && unusedBits != 0 )
		throw ErrorBadPdu("Error: bad PDU tag number of unsused bits");

	m_value.resize( length * 8 - unusedBits );

	unsigned char currentOctet;
	char currentBit = -1;

	for ( std::vector<bool>::iterator valueIt = m_value.begin(); valueIt != m_value.end(); ++valueIt )
	{
		if ( currentBit == -1 )
		{
			currentOctet = *pduIterator++;
			currentBit = 7;
		}

		*valueIt = currentOctet >> currentBit-- & 0x01;
	}

	m_hasValue = true;
	return true;
}


//-----------------------------------------------------------------------------
// class EnumeratedTagBase
unsigned char EnumeratedTagBase::dataType() const
{
	return EnumeratedType;
}

void EnumeratedTagBase::traceEnumeratedTo(std::ostream & os, const char * className, std::string indent, std::string addIndent) const
{
	if ( m_hasValue )
	{
		os << std::dec << m_value << "-" << valueTypeToText(m_value);
	}
	else
	{
		os << className << " with no value";
	}
}

unsigned long EnumeratedTagBase::asNumeric() const
{
	return m_value;
}

const char * EnumeratedTagBase::asText() const
{
	return valueTypeToText(m_value);
}


//-----------------------------------------------------------------------------
// class EnumeratedTag
bool EnumeratedTag::setNumeric(unsigned long numericValue)
{
	m_value = numericValue;
	m_hasValue = true;
	return true;
}

bool EnumeratedTag::setText(const std::string & textValue)
{
	return false;
}

const char * EnumeratedTag::valueTypeToText(unsigned long numericValue) const
{
	return "?";
}

void EnumeratedTag::traceTo(std::ostream & os, std::string indent, std::string addIndent) const
{
	traceEnumeratedTo(os, "Enumerated", indent, addIndent);
}


//-----------------------------------------------------------------------------
// class DateTag
unsigned char DateTag::dataType() const
{
	return DateType;
}

void DateTag::setYear(unsigned char year)
{
	if ( !m_hasValue ) setUnspecified();
	m_value.year = year;
}

void DateTag::setMonth(unsigned char month)
{
	if ( !m_hasValue ) setUnspecified();
	m_value.month = month;
}

void DateTag::setMonthDay(unsigned char monthDay)
{
	if ( !m_hasValue ) setUnspecified();
	m_value.monthDay = monthDay;
}

void DateTag::setWeekDay(unsigned char weekDay)
{
	if ( !m_hasValue ) setUnspecified();
	m_value.weekDay = weekDay;
}

void DateTag::setUnspecified()
{
	m_value.year = Unspecified;
	m_value.month = Unspecified;
	m_value.monthDay = Unspecified;
	m_value.weekDay = Unspecified;
	m_hasValue = true;
}

unsigned char DateTag::getYear() const
{
	return m_value.year;
}

unsigned char DateTag::getMonth() const
{
	return m_value.month;
}

unsigned char DateTag::getMonthDay() const
{
	return m_value.monthDay;
}

unsigned char DateTag::getWeekDay() const
{
	return m_value.weekDay;
}

bool DateTag::isUnspecified() const
{
	return	m_value.year == Unspecified &&
			m_value.month == Unspecified &&
			m_value.monthDay == Unspecified &&
			m_value.weekDay == Unspecified;
}

bool DateTag::isValid() const
{
	return	m_value.year == Unspecified &&
			( m_value.month == Unspecified || m_value.month >= 1 && m_value.month <= EvenMonths ) &&
			( m_value.monthDay == Unspecified || m_value.monthDay >= 1 && m_value.monthDay <= LastDayOfMonth ) &&
			( m_value.weekDay == Unspecified || m_value.weekDay >= 1 && m_value.weekDay <= 7 );
}

void DateTag::traceTo(std::ostream & os, std::string indent, std::string addIndent) const
{
	if ( m_hasValue )
	{
		if (m_value.year == Unspecified &&
			m_value.month == Unspecified &&
			m_value.monthDay == Unspecified &&
			m_value.weekDay == Unspecified)
		{
			os << "Any date";
		}
		else
		{
			os	<< "Date" << std::dec
				<< std::endl << indent << addIndent << "{"
				<< std::endl << indent << addIndent << "year = ";

			if ( m_value.year == Unspecified )
			{
				os << "Unspecified";
			}
			else
			{
				os << m_value.year + 1900U;
			}

			os << std::endl << indent << addIndent << "month = ";

			if ( m_value.month == Unspecified )
			{
				os << "Unspecified";
			}
			else
			{
				os << static_cast<unsigned int>( m_value.month );
			}

			os << std::endl << indent << addIndent << "monthDay = ";

			if ( m_value.monthDay == Unspecified )
			{
				os << "Unspecified";
			}
			else
			{
				os << static_cast<unsigned int>( m_value.monthDay );
			}

			os << std::endl << indent << addIndent << "weekDay = ";

			if ( m_value.weekDay == Unspecified )
			{
				os << "Unspecified";
			}
			else
			{
				os << static_cast<unsigned int>( m_value.weekDay );
			}

			os << std::endl << indent << addIndent << "}";
		}
	}
	else
	{
		os << "Date with no value";
	}
}

void DateTag::doEncode(std::ostream & os) const
{
	encodeInitialOctets( os, DateType, 4 );

	os << m_value.year << m_value.month << m_value.monthDay << m_value.weekDay;
}

bool DateTag::doDecode(PduIterator & pduIterator)
{
	unsigned long length;
	if ( !decodeInitialOctets(pduIterator, DateType, length) ) return false;

	if ( length != 4 )
		throw ErrorBadPdu("Error: bad PDU tag length");

	m_value.year = *pduIterator++;
	m_value.month = *pduIterator++;
	m_value.monthDay = *pduIterator++;
	m_value.weekDay = *pduIterator++;

	m_hasValue = true;
	return true;
}


//-----------------------------------------------------------------------------
// class TimeTag
unsigned char TimeTag::dataType() const
{
	return TimeType;
}

void TimeTag::setHour(unsigned char hour)
{
	if ( !m_hasValue ) setUnspecified();
	m_value.hour = hour;
}

void TimeTag::setMinute(unsigned char minute)
{
	if ( !m_hasValue ) setUnspecified();
	m_value.minute = minute;
}

void TimeTag::setSecond(unsigned char second)
{
	if ( !m_hasValue ) setUnspecified();
	m_value.second = second;
}

void TimeTag::setHundredthsOfSecond(unsigned char hundredthsOfSecond)
{
	if ( !m_hasValue ) setUnspecified();
	m_value.hundredthsOfSecond = hundredthsOfSecond;
}

void TimeTag::setUnspecified()
{
	m_value.hour = Unspecified;
	m_value.minute = Unspecified;
	m_value.second = Unspecified;
	m_value.hundredthsOfSecond = Unspecified;
	m_hasValue = true;
}

unsigned char TimeTag::getHour() const
{
	return m_value.hour;
}

unsigned char TimeTag::getMinute() const
{
	return m_value.minute;
}

unsigned char TimeTag::getSecond() const
{
	return m_value.second;
}

unsigned char TimeTag::getHundredthsOfSecond() const
{
	return m_value.hundredthsOfSecond;
}

bool TimeTag::isUnspecified() const
{
	return	m_value.hour == Unspecified &&
			m_value.minute == Unspecified &&
			m_value.second == Unspecified &&
			m_value.hundredthsOfSecond == Unspecified;
}

bool TimeTag::isValid() const
{
	return	( m_value.hour == Unspecified || m_value.hour <= 23 ) &&
			( m_value.minute == Unspecified || m_value.minute <= 59 ) &&
			( m_value.second == Unspecified || m_value.second <= 59 ) &&
			( m_value.hundredthsOfSecond == Unspecified || m_value.hundredthsOfSecond <= 99 );
}

void TimeTag::traceTo(std::ostream & os, std::string indent, std::string addIndent) const
{
	if ( m_hasValue )
	{
		if (m_value.hour == Unspecified &&
			m_value.minute == Unspecified &&
			m_value.second == Unspecified &&
			m_value.hundredthsOfSecond == Unspecified)
		{
			os << "Any time";
		}
		else
		{
			os	<< "Time" << std::dec
				<< std::endl << indent << addIndent << "{"
				<< std::endl << indent << addIndent << "hour = ";

			if ( m_value.hour == Unspecified )
			{
				os << "Unspecified";
			}
			else
			{
				os << static_cast<unsigned int>( m_value.hour );
			}

			os << std::endl << indent << addIndent << "minute = ";

			if ( m_value.minute == Unspecified )
			{
				os << "Unspecified";
			}
			else
			{
				os << static_cast<unsigned int>( m_value.minute );
			}

			os << std::endl << indent << addIndent << "second = ";

			if ( m_value.second == Unspecified )
			{
				os << "Unspecified";
			}
			else
			{
				os << static_cast<unsigned int>( m_value.second );
			}

			os << std::endl << indent << addIndent << "hundredthsOfSecond = ";

			if ( m_value.hundredthsOfSecond == Unspecified )
			{
				os << "Unspecified";
			}
			else
			{
				os << static_cast<unsigned int>( m_value.hundredthsOfSecond );
			}

			os << std::endl << indent << addIndent << "}";
		}
	}
	else
	{
		os << "Time with no value";
	}
}

void TimeTag::doEncode(std::ostream & os) const
{
	encodeInitialOctets( os, TimeType, 4 );

	os << m_value.hour << m_value.minute << m_value.second << m_value.hundredthsOfSecond;
}

bool TimeTag::doDecode(PduIterator & pduIterator)
{
	unsigned long length;
	if ( !decodeInitialOctets(pduIterator, TimeType, length) ) return false;

	if ( length != 4 )
		throw ErrorBadPdu("Error: bad PDU tag length");

	m_value.hour = *pduIterator++;
	m_value.minute = *pduIterator++;
	m_value.second = *pduIterator++;
	m_value.hundredthsOfSecond = *pduIterator++;

	m_hasValue = true;
	return true;
}


//-----------------------------------------------------------------------------
// class BACnetObjectIdentifierTag
BACnetObjectIdentifierTag::BACnetObjectIdentifierTag()
{
}

BACnetObjectIdentifierTag::BACnetObjectIdentifierTag(unsigned long objectType, unsigned long instanceNumber)
{
	setValue(objectType, instanceNumber);
}

BACnetObjectIdentifierTag::BACnetObjectIdentifierTag(unsigned long compositeValue)
{
	setValue(compositeValue);
}

unsigned char BACnetObjectIdentifierTag::dataType() const
{
	return BACnetObjectIdentifierType;
}

void BACnetObjectIdentifierTag::setValue(unsigned long objectType, unsigned long instanceNumber)
{
	m_value.s.objectType = objectType;
	m_value.s.instanceNumber = instanceNumber;
	m_hasValue = true;
}

void BACnetObjectIdentifierTag::setValue(unsigned long compositeValue)
{
	m_value.ul = compositeValue;
	m_hasValue = true;
}

unsigned long BACnetObjectIdentifierTag::getObjectType() const
{
	return m_value.s.objectType;
}

unsigned long BACnetObjectIdentifierTag::getInstanceNumber() const
{
	return m_value.s.instanceNumber;
}

unsigned long BACnetObjectIdentifierTag::getCompositeValue() const
{
	return m_value.ul;
}

bool BACnetObjectIdentifierTag::operator<(const BACnetObjectIdentifierTag & rhs) const
{
	if ( !m_hasValue )
	{
		return rhs.m_hasValue;
	}
	else if ( !rhs.m_hasValue )
	{
		return false;
	}

	if ( m_value.s.objectType < rhs.m_value.s.objectType ) return true;
	if ( m_value.s.objectType > rhs.m_value.s.objectType ) return false;

	if ( m_value.s.instanceNumber < rhs.m_value.s.instanceNumber ) return true;
	return false;
}

bool BACnetObjectIdentifierTag::operator==(const BACnetObjectIdentifierTag & rhs) const
{
	if ( !m_hasValue )
	{
		return !rhs.m_hasValue;
	}
	else if ( !rhs.m_hasValue )
	{
		return false;
	}

	return m_value.ul == rhs.m_value.ul;
}

void BACnetObjectIdentifierTag::traceTo(std::ostream & os, std::string indent, std::string addIndent) const
{
	if ( m_hasValue )
	{
		ASN::BACnetObjectType objectType;

		os	<< "ObjectIdentifier = " << std::noshowbase << std::uppercase
			<< std::dec << m_value.ul
			<< " = 0x"
			<< std::hex << m_value.ul
			<< std::endl << indent << addIndent << "{"
			<< std::endl << indent << addIndent << "objectType = " << std::dec << m_value.s.objectType << "-" << objectType.valueTypeToText(m_value.s.objectType)
			<< std::endl << indent << addIndent << "instanceNumber = " << m_value.s.instanceNumber << " = 0x" << std::hex << m_value.s.instanceNumber
			<< std::endl << indent << addIndent << "}";
	}
	else
	{
		os << "ObjectIdentifier with no value";
	}
}

void BACnetObjectIdentifierTag::doEncode(std::ostream & os) const
{
	encodeInitialOctets( os, BACnetObjectIdentifierType, 4 );

	os	<< static_cast<unsigned char>( m_value.ul >> 24 )
		<< static_cast<unsigned char>( m_value.ul >> 16 & 0xFF )
		<< static_cast<unsigned char>( m_value.ul >> 8 & 0xFF )
		<< static_cast<unsigned char>( m_value.ul & 0xFF );
}

bool BACnetObjectIdentifierTag::doDecode(PduIterator & pduIterator)
{
	unsigned long length;
	if ( !decodeInitialOctets(pduIterator, BACnetObjectIdentifierType, length) ) return false;

	if ( length != 4 )
		throw ErrorBadPdu("Error: bad PDU tag length");

	m_value.ul	= static_cast<unsigned long>( *pduIterator++ ) << 24
				| static_cast<unsigned long>( *pduIterator++ ) << 16
				| static_cast<unsigned long>( *pduIterator++ ) << 8
				| static_cast<unsigned long>( *pduIterator++ );

	m_hasValue = true;
	return true;
}


//-----------------------------------------------------------------------------
// class ConstructedData
void ConstructedData::encodeConstructedTag(std::ostream & os, ConstructedType constructedType) const
{
	if ( m_context != NoContext )
	{
		InitialOctet openingTag;
		openingTag.tagNumber = m_context;
		openingTag.tagClass = true;
		openingTag.lengthOrValueOrType = constructedType;
		openingTag.encode( os );
	}
}

bool ConstructedData::decodeConstructedTag(PduIterator & pduIterator, ConstructedType constructedType)
{
	if ( m_context != NoContext )
	{
		if ( pduIterator.endOfPdu() && m_optionMode == Optional && constructedType == OpeningType )
			return false;

		InitialOctet openingTag;
		openingTag.decode( pduIterator );

		if ( !openingTag.tagClass )
			return throwErrorBadPdu(constructedType, "Error: bad PDU tag class");

		if ( openingTag.tagNumber != m_context )
		{
			return throwErrorBadPdu(constructedType, "Error: bad PDU tag context");
		}

		if ( openingTag.lengthOrValueOrType != constructedType )
			return throwErrorBadPdu(constructedType, "Error: bad PDU tag type");
	}

	return true;
}

void ConstructedData::setTagOption(Tag & tag, OptionMode optionMode)
{
	tag.m_optionMode = optionMode;
}

void ConstructedData::setTagOption(Tag & tag, OptionMode optionMode, unsigned char context)
{
	tag.m_optionMode = optionMode;
	tag.m_context = context;
}

bool ConstructedData::throwErrorBadPdu(ConstructedType constructedType, const char * message) const
{
	if ( m_optionMode == Optional && constructedType == OpeningType ) return false;
	throw ErrorBadPdu(message);
}


//-----------------------------------------------------------------------------
// class ConstructedFields
ConstructedFields::ConstructedFields(const ConstructedFields & rhs)
{
	// On ne copie pas m_fields et m_fieldNames
}

ConstructedFields & ConstructedFields::operator=(const ConstructedFields & rhs)
{
	// On ne copie pas m_fields et m_fieldNames
	ConstructedData::operator=( rhs );
	return *this;
}

bool ConstructedFields::hasValue() const
{
	for ( Fields::const_iterator it = m_fields.begin(); it != m_fields.end(); ++it )
	{
		if ( (*it)->hasValue() ) return true;
	}

	return false;
}

void ConstructedFields::clear()
{
	for ( Fields::const_iterator it = m_fields.begin(); it != m_fields.end(); ++it )
	{
		(*it)->clear();
	}
}


//-----------------------------------------------------------------------------
// class SequenceEmpty
SequenceEmpty::SequenceEmpty()
	: m_hasEmptyValue( false )
{
}

bool SequenceEmpty::hasValue() const
{
	return m_hasEmptyValue || ConstructedFields::hasValue();
}

void SequenceEmpty::clear()
{
	m_hasEmptyValue = false;
	ConstructedFields::clear();
}

void SequenceEmpty::setEmpty()
{
	m_hasEmptyValue = true;
}


//-----------------------------------------------------------------------------
// class Sequence
void Sequence::addApplicationTag(Tag & tag, const char * name, OptionMode optionMode)
{
	m_fields.push_back( &tag );
	m_fieldNames.push_back( name );
	setTagOption( tag, optionMode );
}

void Sequence::addContextTag(unsigned char context, Tag & tag, const char * name, OptionMode optionMode)
{
	m_fields.push_back( &tag );
	m_fieldNames.push_back( name );
	setTagOption( tag, optionMode, context );
}

void Sequence::traceConstructedFieldsTo(std::ostream & os, const char * className, std::string indent, std::string addIndent) const
{
	if ( hasValue() )
	{
		if ( !ConstructedFields::hasValue() )
		{
			os << "Empty " << className;
		}
		else
		{
			os	<< className
				<< std::endl << indent << addIndent << "{";

			FieldNames::const_iterator nameIt = m_fieldNames.begin();

			for ( Fields::const_iterator it = m_fields.begin(); it != m_fields.end(); ++it, ++nameIt )
			{
				os << std::endl << indent << addIndent << *nameIt << " = ";
				(*it)->traceTo(os, indent + addIndent, addIndent);
			}

			os << std::endl << indent << addIndent << "}";
		}
	}
	else
	{
		os << className << " with no value";
	}
}

void Sequence::doEncode(std::ostream & os) const
{
	encodeConstructedTag( os, OpeningType );

	for ( Fields::const_iterator it = m_fields.begin(); it != m_fields.end(); ++it )
	{
		(*it)->encode( os );
	}

	encodeConstructedTag( os, ClosingType );
}

bool Sequence::doDecode(PduIterator & pduIterator)
{
	if ( !decodeConstructedTag( pduIterator, OpeningType ) ) return false;

	for ( Fields::iterator it = m_fields.begin(); it != m_fields.end(); ++it )
	{
		OptionModeCache fieldOptionMode( *it );

		if ( m_optionMode == Optional && m_context == NoContext )
		{
			fieldOptionMode.actual() = Optional;
		}

		PduIterator beforeOptionalTagIterator = pduIterator;
		if ( !decodeTag(*it, pduIterator) )
		{
			if ( m_optionMode == Optional && m_context == NoContext )
			{
				if ( fieldOptionMode.original() == Required ) return false;
			}

			pduIterator = beforeOptionalTagIterator;
		}
	}

	if ( !hasValue() )
	{
		setEmpty();
	}

	decodeConstructedTag( pduIterator, ClosingType );

	return true;
}


//-----------------------------------------------------------------------------
// class Choice
void Choice::addApplicationTag(Tag & tag, const char * name)
{
	m_fields.push_back( &tag );
	m_fieldNames.push_back( name );
	setTagOption( tag, Optional );
}

void Choice::addContextTag(unsigned char context, Tag & tag, const char * name)
{
	m_fields.push_back( &tag );
	m_fieldNames.push_back( name );
	setTagOption( tag, Optional, context );
}

void Choice::traceConstructedFieldsTo(std::ostream & os, const char * className, std::string indent, std::string addIndent) const
{
	if ( hasValue() )
	{
		os	<< className
			<< std::endl << indent << addIndent << "{";

		FieldNames::const_iterator nameIt = m_fieldNames.begin();

		for ( Fields::const_iterator it = m_fields.begin(); it != m_fields.end(); ++it, ++nameIt )
		{
			if ( (*it)->hasValue() )
			{
				os << std::endl << indent << addIndent << *nameIt << " = ";
				(*it)->traceTo(os, indent + addIndent, addIndent);
			}
		}

		os << std::endl << indent << addIndent << "}";
	}
	else
	{
		os << className << " with no value";
	}
}

void Choice::doEncode(std::ostream & os) const
{
	encodeConstructedTag( os, OpeningType );

	bool chosenValueEncoded = false;

	for ( Fields::const_iterator it = m_fields.begin(); it != m_fields.end(); ++it )
	{
		if ( chosenValueEncoded )
		{
			if ( (*it)->hasValue() )
				throw ErrorTooManyValues("Error: cannot encode a choice with multiple values");
		}
		else
		{
			if ( (*it)->encode( os ) )
			{
				chosenValueEncoded = true;
			}
		}
	}

	encodeConstructedTag( os, ClosingType );
}

bool Choice::doDecode(PduIterator & pduIterator)
{
	if ( !decodeConstructedTag( pduIterator, OpeningType ) ) return false;

	bool hasValue = false;

	for ( Fields::iterator it = m_fields.begin(); it != m_fields.end(); ++it )
	{
		PduIterator chosenTagIterator = pduIterator;
		if ( decodeTag(*it, chosenTagIterator) )
		{
			hasValue = true;
			pduIterator = chosenTagIterator;
			break;
		}
	}

	if ( !hasValue )
	{
		if ( m_optionMode == Optional && m_context == NoContext ) return false;
		throw ErrorBadPdu("Error: cannot decode a choice with no value");
	}

	decodeConstructedTag( pduIterator, ClosingType );

	return true;
}


//-----------------------------------------------------------------------------
// class AnyTag
AnyTag::AnyTag()
	: m_hasValue( false )
{
}

bool AnyTag::hasValue() const
{
	return m_hasValue;
}

void AnyTag::clear()
{
	m_subPdu.erase();
	m_hasValue = false;
}

AnyTag & AnyTag::operator=(const Tag & rhs)
{
	m_subPdu = rhs.encode();
	m_hasValue = true;
	return *this;
}

const std::string & AnyTag::subPdu() const
{
	return m_subPdu;
}

void AnyTag::traceTo(std::ostream & os, std::string indent, std::string addIndent) const
{
	if ( m_hasValue )
	{
		os << "Any";
	}
	else
	{
		os << "Any with no value";
	}
}

void AnyTag::doEncode(std::ostream & os) const
{
	encodeConstructedTag( os, OpeningType );

	os.write( m_subPdu.c_str(), m_subPdu.size() );

	encodeConstructedTag( os, ClosingType );
}

bool AnyTag::doDecode(PduIterator & pduIterator)
{
	if ( !decodeConstructedTag( pduIterator, OpeningType ) ) return false;

	std::string::const_iterator first = pduIterator.first;
	unsigned long constructedTagDepth = 0;

	while ( !pduIterator.endOfPdu() )
	{
		PduIterator beforeClosingTypeIterator = pduIterator;

		InitialOctet tag;
		tag.decode( pduIterator );

		if ( tag.lengthOrValueOrType == OpeningType )
		{
			++constructedTagDepth;
		}
		else if ( tag.lengthOrValueOrType == ClosingType )
		{
			if ( constructedTagDepth == 0 )
			{
				pduIterator = beforeClosingTypeIterator;
				break;
			}
			else
			{
				--constructedTagDepth;
			}
		}
		else if ( tag.tagClass || tag.tagNumber != PrimitiveTag::BooleanType )
		{
			unsigned long length = tag.lengthOrValueOrType;

			if ( length == 5 )
			{
				if ( *pduIterator == 255 )
				{
					++pduIterator;
					length = static_cast<unsigned long>( *pduIterator++ ) << 24;
					length |= static_cast<unsigned long>( *pduIterator++ ) << 16;
					length |= static_cast<unsigned long>( *pduIterator++ ) << 8;
					length |= static_cast<unsigned long>( *pduIterator++ );
				}
				else if ( *pduIterator == 254 )
				{
					++pduIterator;
					length |= static_cast<unsigned long>( *pduIterator++ ) << 8;
					length |= static_cast<unsigned long>( *pduIterator++ );
				}
				else
				{
					length = *pduIterator++;
				}
			}

			while ( length-- )
			{
				pduIterator++;
			}
		}
	}

	m_subPdu.assign( first, pduIterator.first );

	decodeConstructedTag( pduIterator, ClosingType );

	m_hasValue = true;
	return true;
}


//-----------------------------------------------------------------------------
// class AnyPrimitiveTag
AnyPrimitiveTag::AnyPrimitiveTag()
	: m_hasValue( false )
{
}

bool AnyPrimitiveTag::hasValue() const
{
	return m_hasValue;
}

void AnyPrimitiveTag::clear()
{
	m_subPdu.erase();
	m_hasValue = false;
}

AnyPrimitiveTag & AnyPrimitiveTag::operator=(const PrimitiveTag & rhs)
{
	m_subPdu = rhs.encode();
	m_dataType = rhs.dataType();
	m_hasValue = true;
	return *this;
}

const std::string & AnyPrimitiveTag::subPdu() const
{
	return m_subPdu;
}

unsigned char AnyPrimitiveTag::dataType() const
{
	return m_dataType;
}

void AnyPrimitiveTag::traceTo(std::ostream & os, std::string indent, std::string addIndent) const
{
	if ( m_hasValue )
	{
		#define TRACE_ANY_PRIMITIVE_TAG(TagClass, dataType) \
			case dataType: \
			{ \
				TagClass tag; \
				tag = *this; \
				tag.traceTo(os, indent, addIndent); \
				break; \
			}

		switch ( m_dataType )
		{
			TRACE_ANY_PRIMITIVE_TAG(NullTag,					PrimitiveTag::NullType)
			TRACE_ANY_PRIMITIVE_TAG(BooleanTag,					PrimitiveTag::BooleanType)
			TRACE_ANY_PRIMITIVE_TAG(UnsignedIntegerTag,			PrimitiveTag::UnsignedIntegerType)
			TRACE_ANY_PRIMITIVE_TAG(SignedIntegerTag,			PrimitiveTag::SignedIntegerType)
			TRACE_ANY_PRIMITIVE_TAG(RealTag,					PrimitiveTag::RealType)
			TRACE_ANY_PRIMITIVE_TAG(DoubleTag,					PrimitiveTag::DoubleType)
			TRACE_ANY_PRIMITIVE_TAG(OctetStringTag,				PrimitiveTag::OctetStringType)
			TRACE_ANY_PRIMITIVE_TAG(CharacterStringTag,			PrimitiveTag::CharacterStringType)
			TRACE_ANY_PRIMITIVE_TAG(BitStringTag,				PrimitiveTag::BitStringType)
			TRACE_ANY_PRIMITIVE_TAG(EnumeratedTag,				PrimitiveTag::EnumeratedType)
			TRACE_ANY_PRIMITIVE_TAG(DateTag,					PrimitiveTag::DateType)
			TRACE_ANY_PRIMITIVE_TAG(TimeTag,					PrimitiveTag::TimeType)
			TRACE_ANY_PRIMITIVE_TAG(BACnetObjectIdentifierTag,	PrimitiveTag::BACnetObjectIdentifierType)

			default:
				os	<< "Any primitive (ApplicationType = "
					<< std::dec << static_cast<unsigned int>(m_dataType)
					<< ")";
		}

		#undef TRACE_ANY_PRIMITIVE_TAG
	}
	else
	{
		os << "Any primitive with no value";
	}
}

void AnyPrimitiveTag::doEncode(std::ostream & os) const
{
	os.write( m_subPdu.c_str(), m_subPdu.size() );
}

bool AnyPrimitiveTag::doDecode(PduIterator & pduIterator)
{
	if ( m_context != NoContext )
		throw ErrorBadPdu("BUG: Any primitive tag can't have a context");

	if ( pduIterator.endOfPdu() && m_optionMode == Optional ) return false;

	std::string::const_iterator first = pduIterator.first;

	InitialOctet tag;
	tag.decode( pduIterator );

	if ( tag.tagClass )
		return throwErrorBadPdu("Error: bad PDU tag class");

	if ( tag.lengthOrValueOrType == OpeningType || tag.lengthOrValueOrType == ClosingType )
	{
		return throwErrorBadPdu("Error: bad PDU tag length or value");
	}
	else if ( tag.tagNumber != PrimitiveTag::BooleanType )
	{
		unsigned long length = tag.lengthOrValueOrType;

		if ( length == 5 )
		{
			if ( *pduIterator == 255 )
			{
				++pduIterator;
				length = static_cast<unsigned long>( *pduIterator++ ) << 24;
				length |= static_cast<unsigned long>( *pduIterator++ ) << 16;
				length |= static_cast<unsigned long>( *pduIterator++ ) << 8;
				length |= static_cast<unsigned long>( *pduIterator++ );
			}
			else if ( *pduIterator == 254 )
			{
				++pduIterator;
				length |= static_cast<unsigned long>( *pduIterator++ ) << 8;
				length |= static_cast<unsigned long>( *pduIterator++ );
			}
			else
			{
				length = *pduIterator++;
			}
		}

		while ( length-- )
		{
			pduIterator++;
		}
	}

	m_subPdu.assign( first, pduIterator.first );
	m_dataType = tag.tagNumber;

	m_hasValue = true;
	return true;
}

bool AnyPrimitiveTag::throwErrorBadPdu(const char * message) const
{
	if ( m_optionMode == Optional ) return false;
	throw ErrorBadPdu(message);
}

} }
