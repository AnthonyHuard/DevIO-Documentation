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

#include "SmsPdu.h"
#include "PduIterator.h"

namespace DevIO { namespace ICModem {


// class SemiOctetPair

void SemiOctetPair::decode(PduIterator & pduIterator)
{
	unsigned char octet = *pduIterator++;

	mostSignificantDigit = binToAscii( octet & 0x0F );
	lessSignificantDigit = binToAscii( octet >> 4 );
}

std::string SemiOctetPair::decodeString(PduIterator & pduIterator, size_t nbDigit)
{
	std::string digitString;
	SemiOctetPair semiOctetPair;

	while ( nbDigit != 0 )
	{
		semiOctetPair.decode( pduIterator );

		if ( semiOctetPair.mostSignificantDigit != Padding )
		{
			digitString += semiOctetPair.mostSignificantDigit;
			--nbDigit;
			if ( nbDigit == 0 )
				break;
		}

		if ( semiOctetPair.lessSignificantDigit != Padding )
		{
			digitString += semiOctetPair.lessSignificantDigit;
			--nbDigit;
		}
	}

	return digitString;
}

char SemiOctetPair::binToAscii(unsigned char binDigit)
{
	if ( binDigit <= 9 )
		return '0' + binDigit;

	switch ( binDigit )
	{
		case 10: return '*';
		case 11: return '#';
		case 12: return 'a';
		case 13: return 'b';
		case 14: return 'c';
	}

	return Padding;
}


// class TypeOfAddress

void TypeOfAddress::decode(PduIterator & pduIterator)
{
	union
	{
		unsigned char octet;
		struct
		{
			unsigned char numberingPlanIdentification : 4;
			unsigned char typeOfNumber : 3;
			unsigned char : 1;
		} fields;
	} value;

	value.octet = *pduIterator++;

	typeOfNumber = static_cast<TypeOfNumber>( value.fields.typeOfNumber );
	numberingPlanIdentification = static_cast<NumberingPlanIdentification>( value.fields.numberingPlanIdentification );
}


// class SmsRLAddress

void SmsRLAddress::decode(PduIterator & pduIterator)
{
	unsigned char nbOctets = *pduIterator++;

	for ( size_t i = 0; i != nbOctets; ++i )
	{
		pduIterator++; // Ignorer les octets
	}
}


// class SmsTLAddress

unsigned short SmsTLAddress::maxLength = 20;

void SmsTLAddress::decode(PduIterator & pduIterator)
{
	unsigned char length = *pduIterator++;

	typeOfAddress.decode( pduIterator );

	if ( typeOfAddress.typeOfNumber == TypeOfAddress::Alphanumeric )
		throw UnsupportedTypeOfNumberError::create("Error: Unsupported SMS type of number: %d") % typeOfAddress.typeOfNumber;

	if ( length > maxLength )
		throw BadLengthError::create("Error: Sms address length %d is greater than %d") % length % maxLength;

	value = SemiOctetPair::decodeString( pduIterator, length );
}


// class TpDataCodingScheme

void TpDataCodingScheme::decode(PduIterator & pduIterator)
{
	value = *pduIterator++;
}

bool TpDataCodingScheme::isGeneralDataCodingIndication() const
{
	return (value & 0xC0) == 0;
}

TpDataCodingScheme::Alphabet TpDataCodingScheme::alphabet() const
{
	switch ( value >> 2 & 0x03 )
	{
		case 0: return DefaultAlphabet;
		case 1: return EightBitData;
		case 2: return UCS2;
	}

	return ReservedAlphabet;
}


// class TpServiceCentreTimeStamp

void TpServiceCentreTimeStamp::decode(PduIterator & pduIterator)
{
	year.decode( pduIterator );
	month.decode( pduIterator );
	day.decode( pduIterator );
	hour.decode( pduIterator );
	minute.decode( pduIterator );
	second.decode( pduIterator );
	timeZone.decode( pduIterator );
}


// class SmsDeliverPdu

void SmsDeliverPdu::decode(const std::string & pdu)
{
	
	PduIterator pduIterator( pdu );

	rpOriginatingAddress.decode( pduIterator );

	union
	{
		unsigned char octet;
		Flags flags;
	} firstOctet;

	firstOctet.octet = *pduIterator++;
	flags = firstOctet.flags;

	tpOriginatingAddress.decode( pduIterator );
	tpProtocolIdentifier = *pduIterator++;
	tpDataCodingScheme.decode( pduIterator );
	tpServiceCentreTimeStamp.decode( pduIterator );
	tpUserDataLength = *pduIterator++;
	padding = 0;

	if( (unsigned short)flags.tpUserDataHeaderIndicator ) //Header User Data present
	{
		tpUserHeaderLength = *pduIterator++; // Taille de du header
		tpUserData.erase();

		while ( !pduIterator.endOfPdu() )
		{
			tpUserData += *pduIterator++; // Sauvegarder en tant que string Header+UserData
		}

		tpUserData.substr((unsigned short)tpUserHeaderLength); // Supprimer le Header

		if( tpDataCodingScheme.alphabet() == TpDataCodingScheme::DefaultAlphabet ) //BitFill
		{
			padding = (((unsigned short)tpUserHeaderLength+1)*8) % 7;
		}
	}
	else //Sinon
	{
		tpUserData.erase();
		while ( !pduIterator.endOfPdu() )
		{
			tpUserData += *pduIterator++;
		}
	}

	userDataDecode(); //Ajout entete
}

void SmsDeliverPdu::userDataDecode()
{

	if( tpDataCodingScheme.isGeneralDataCodingIndication() && tpDataCodingScheme.alphabet() == TpDataCodingScheme::DefaultAlphabet )
	{
		tpUserData = userDataDecodeAscii7();
		tpUserData.insert(0,"A");// // Ajouter un entete (caractére <A> en ASCII) ----> SMS ASCII
	}
	else
	{
		tpUserData.insert(0,"B");// Ajouter un entete (caractére <B> en ASCII) ----> SMS PDU
	}
}


std::string SmsDeliverPdu::userDataDecodeAscii7() const
{
	std::string buffer;
	unsigned short shift = 0;
	unsigned char* pUserdata = reinterpret_cast<unsigned char*>(const_cast<char*>(tpUserData.c_str()));
	unsigned short i = 0;
	
	while( pUserdata[i] != '\0' )
	{
		unsigned short val = 0;

		shift = (i+padding)%7+1;

		val = (val | pUserdata[i] );
		val = val << 8;

		if( pUserdata[i+1] != '\0' )
		{
			val = (val | pUserdata[i+1] );
			val = (val << shift) | (val >> (16-shift)) ;
		}
		else if( pUserdata[i+1] == '\0')
		{
			val = (val << shift) | (val >> (16-shift)) ;
		}

		if( shift == 1 && pUserdata[i+1] != '\0')
		{
			buffer += (unsigned char)(val >> (8+shift));
			buffer += (unsigned char)(val & 0x007F);
		}
		else if (pUserdata[i+1] != '\0')
		{
			buffer += (unsigned char)(val & 0x007F);
		}
		i++;
	}
	return buffer;
}

	



} }
