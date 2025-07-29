#ifdef _MSC_VER
   #pragma warning( disable : 4786 4251)
#endif

#include "Pdu.h"
#include <bitset>
#include "DevIOKit.h"

namespace DevIO { namespace IEVT {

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
	throw ErrorEndOfPdu("\nError: end of PDU reached while decoding");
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

std::string PduIterator::getImpl( size_t nbOctet )
{
	unsigned short value = 0;
	unsigned short nbrBit = 1;
	unsigned char ch;
	std::ostringstream oss;

	for ( size_t iBit = 0; iBit != nbOctet*8; ++iBit )
	{
		value <<= 1;
		value |= static_cast<unsigned short>(*m_pduBitIterator);

		if(nbrBit == 8)
		{
			nbrBit =0;
			ch = static_cast<unsigned char>(value) ;
			if ( isprint(ch) )
			{
				oss << ch;
			}
			else
			{
				oss << std::setfill('0') << std::setw(2) << value;
			}
			value =0;// mettre (nbBits) fois de 1 a droite
		}
		++m_pduBitIterator;
		++nbrBit;
	}
	return oss.str();
}

long PduIterator::getImplIjinusFile( size_t nbOctet )
{
	unsigned long value = 0;
	unsigned long valueIjinus = 0;
	unsigned long test =0;
	unsigned short nbrBit = 1;
	bool valueNegative = false;

	for ( size_t iBit = 1; iBit <= nbOctet*8; ++iBit )
	{
		test <<=1;
		test |= 1; // mettre (nbBits) fois de 1 a droite
		value <<= 1;
		value |= static_cast<long>(*m_pduBitIterator);

		if(nbrBit == 8)
		{
			nbrBit =0;
			valueIjinus |= value << (iBit -8)  ;
			value =0;// mettre (nbBits) fois de 1 a droite
		}
		++m_pduBitIterator;
		++nbrBit;
	}

	unsigned long MSB = valueIjinus >> (nbOctet*8 - 1);

	if (MSB == 1)
	{
		valueNegative = true;
	}

	if(valueNegative)
	{
		valueIjinus = ~valueIjinus; // Complément à 2
		valueIjinus = valueIjinus & test;
		valueIjinus += 1;
		return( valueIjinus*(-1) );
	}

	return valueIjinus;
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

//************************* DecodeTools  ***********************************
int decodeTools::getAddress(int idAdr)
{
	int adr;
	if(idAdr >= 0 && idAdr <= 40)
	{
		switch(idAdr)
		{		
		case 5:
		case 6:
		case 7:
			adr=5;
			break;
		case 8:
		case 9:
		case 10:
			adr=8;
			break;
		case 12:
		case 13:
			adr=12;
			break;
		case 14:
		case 15:
			adr=15;
			break;
		default:
			adr=idAdr;
			break;
		}
	}
	else
		adr =-1;
	return adr;
}
//*************************************
void decodeTools::setValueBrut( PduIterator &pdu, USHORT &idVal, USHORT &sizeData, 
						   std::vector<USHORT> &devioTypeBrutVector , std::vector<_DEVIO_VALUE> &valueBrutVector)
{
	_DEVIO_VALUE valueBrut;
	USHORT devioTypeBrut;
	memset(&valueBrut,0,sizeof(_DEVIO_VALUE));

	switch( idVal)
	{
	case 0:
	case 20:
		{
			unsigned long val=0;
			pdu.get(val, sizeData);
			devioTypeBrut = DEVIO_DATA_BOOL;
			valueBrut.b=*reinterpret_cast<bool *>( &val );
		}
		break;
	case 1:
		{
			unsigned long val=0;
			pdu.get(val, sizeData);
			devioTypeBrut = DEVIO_DATA_CHAR;
			valueBrut.c=*reinterpret_cast<char *>( &val );
		}
		break;
	case 2:
	case 5:
	case 6:
	case 7:
	case 8:
	case 9:
	case 10:
	case 14:
	case 16:
	case 17:
	case 18:
	case 21:
	case 22:
	case 23:
	case 25:
	case 26:
	case 27:
	case 28:
	case 29:
	case 30:
	case 32:
	case 33:
	case 35:
	case 36:
	case 38:
	case 40:
		{
			unsigned long val=0;
			pdu.get(val, sizeData);
			if(sizeData<=16)
			{	
				devioTypeBrut = DEVIO_DATA_USHORT;
				valueBrut.us=*reinterpret_cast<USHORT *>( &val );
			}
			else if(sizeData<=4)
			{
				devioTypeBrut = DEVIO_DATA_ULONG;
				valueBrut.ul=*reinterpret_cast<ULONG *>( &val );
			}
		}
		break;
	case 3:
	case 11:
	case 12:
	case 13:
	case 15:
	case 24:
	case 31:
	case 34:
	case 37:
	case 39:
		{
			long val=0;
			pdu.get(val, sizeData);
			if(sizeData<=2)
			{
				devioTypeBrut = DEVIO_DATA_SHORT;
				valueBrut.s=*reinterpret_cast<SHORT *>( &val );
			}
			else if(sizeData<=4)
			{
				devioTypeBrut = DEVIO_DATA_LONG;
				valueBrut.l=*reinterpret_cast<LONG *>( &val );
			}
		}
		break;
	case 4:
		{
			float val=0;
			pdu.get(val, sizeData);
			devioTypeBrut = DEVIO_DATA_FLOAT;
			valueBrut.f=*reinterpret_cast<float *>( &val );
		}
		break;
	case 19:
		{
			unsigned long val=0;
			pdu.get(val, sizeData);
			devioTypeBrut = DEVIO_DATA_DAY_TIME;
			valueBrut.sTime.ulTimeT=*reinterpret_cast<ULONG *>( &val );
		}
		break;

	default:
		DevIOScreenMsg(DEVIO_SCR_RED, "\n BlocVal:: Id-Val Inconnu : %i", idVal);
		break;
	}

	devioTypeBrutVector.push_back(devioTypeBrut);
	valueBrutVector.push_back(valueBrut);
}
//*******************************************
void decodeTools::setValueCalcule(std::vector<USHORT> &devioTypeBrutVector , std::vector<_DEVIO_VALUE> &valueBrutVector, 
								  std::vector<USHORT> &tailleValId, std::vector<USHORT> &idVal,
								  std::vector<USHORT> &devioTypeVector , std::vector<_DEVIO_VALUE> &valueVector)
{
	if( devioTypeBrutVector.size() == valueBrutVector.size() )
	{
		for (size_t i=0; i<devioTypeBrutVector.size(); i++ )
		{
			_DEVIO_VALUE valueCalcul;
			USHORT devioType;
			memset(&valueCalcul,0,sizeof(_DEVIO_VALUE));

			valueCalcul = valueBrutVector[i];
			devioType = devioTypeBrutVector[i];

			if( tailleValId[i] <= 2 )
			{
				switch( idVal[i])
				{
				case 5:
				case 8:
				case 32:
				case 33:
				case 35:
					valueCalcul.d = 0.1*valueBrutVector[i].us;
					devioType = DEVIO_DATA_DOUBLE;
					break;
				case 6:
				case 9:
					valueCalcul.d = valueBrutVector[i].us*0.05;
					devioType = DEVIO_DATA_DOUBLE;
					break;
				case 7:
				case 10:
				case 26:
				case 27:
				case 28:
				case 29:
				case 30:
				case 37:
					valueCalcul.d = valueBrutVector[i].us*0.01;
					devioType = DEVIO_DATA_DOUBLE;
					break;
				case 39:
					valueCalcul.d = valueBrutVector[i].s*0.001;
					devioType = DEVIO_DATA_DOUBLE;
					break;
				case 12:
					valueCalcul.d = valueBrutVector[i].s*0.1;
					devioType = DEVIO_DATA_DOUBLE;
					break;
				case 13:
					valueCalcul.d = valueBrutVector[i].s*0.0625;
					devioType = DEVIO_DATA_DOUBLE;
					break;
				case 17:
					devioType = DEVIO_DATA_SHORT;
					valueCalcul.s = valueBrutVector[i].us-120;
					break;
				case 18:
					devioType = DEVIO_DATA_DOUBLE;
					valueCalcul.d = valueBrutVector[i].us*0.5-140;
					break;
				case 34:
					devioType = DEVIO_DATA_DOUBLE;
					valueCalcul.d = valueBrutVector[i].s*0.000001;
					break;
				default:
					break;
				}
			}
			else if( tailleValId[i] <= 4 )
			{
				switch( idVal[i])
				{
				case 5:
				case 8:
				case 32:
				case 33:
				case 35:
					valueCalcul.d = valueBrutVector[i].ul*0.1;
					devioType = DEVIO_DATA_DOUBLE;
					break;
				case 6:
				case 9:
					valueCalcul.d = valueBrutVector[i].ul*0.05;
					devioType = DEVIO_DATA_DOUBLE;
					break;
				case 7:
				case 10:
				case 26:
				case 27:
				case 28:
				case 29:
				case 30:
				case 37:
					valueCalcul.d = valueBrutVector[i].ul*0.01;
					devioType = DEVIO_DATA_DOUBLE;
					break;
				case 39:
					valueCalcul.d = valueBrutVector[i].l*0.001;
					devioType = DEVIO_DATA_DOUBLE;
					break;
				case 12:
					valueCalcul.d = valueBrutVector[i].l*0.1;
					devioType = DEVIO_DATA_DOUBLE;
					break;
				case 13:
					valueCalcul.d = valueBrutVector[i].l*0.0625;
					devioType = DEVIO_DATA_DOUBLE;
					break;
				case 17:
					valueCalcul.l = valueBrutVector[i].ul - 120;
					break;
				case 18:
					valueCalcul.l = valueBrutVector[i].ul - 140;
					break;
				case 34:
					devioType = DEVIO_DATA_DOUBLE;
					valueCalcul.d = valueBrutVector[i].l*0.000001;
					break;
				default:
					break;
				}
			}
			devioTypeVector.push_back(devioType);
			valueVector.push_back(valueCalcul);
		}
	}
}

DataPcVue::DataPcVue(std::string &dataAdress)
		:m_dataAdress(dataAdress)
{
}

void DataPcVue::pushDate( std::string &date )
{
	unsigned long time;

	if( date.length() == 19 )
	{
		struct tm sTime;
		memset( &sTime, 0, sizeof( sTime ));
		sTime.tm_mday = atoi( date.substr( 8, 2 ).c_str());
		sTime.tm_mon  = atoi( date.substr( 6, 2 ).c_str()) - 1;
		sTime.tm_year = atoi( date.substr( 0, 4 ).c_str()) - 1900;
		sTime.tm_hour = atoi( date.substr( 11, 2 ).c_str());
		sTime.tm_min  = atoi( date.substr( 14, 2 ).c_str());
		sTime.tm_sec  = atoi( date.substr( 17, 2 ).c_str());
		sTime.tm_isdst = -1;
		time = static_cast<unsigned long>(mktime( &sTime ));
		m_dateVector.push_back(time);
	}
}

void DataPcVue::pushVal( std::string &valeur )
{
	double Val = (double)atof(valeur.c_str());
	m_valVector.push_back(Val); 
}


}}