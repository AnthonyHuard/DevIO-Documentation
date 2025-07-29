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

#ifndef IESintonyData_h
#define IESintonyData_h

#include <sstream>

//-----------------------------------------------------------------------------
/// @brief Représente un nombre basé sur le type standard Number du C, qui est
/// sérialisé selon la convention big endian
template<class Number>
class IESintonyBigEndian
{
	public:
		IESintonyBigEndian() {};
		
		IESintonyBigEndian(const Number & aNumber)
			: number(aNumber) {}
		
		operator Number &()
			{ return number; }
		
		operator const Number &() const
			{ return number; }
		
		Number number;
};

template<class Number>
std::ostream & operator<<(std::ostream & os, const IESintonyBigEndian<Number> & aBigEndian)
{
	const char * pNumber = reinterpret_cast<const char *>(&aBigEndian.number);
	
	for ( size_t i = sizeof(Number); i > 0; --i )
	{
		os << pNumber[i - 1];
	}
	
	return os;
}

template<class Number>
std::istream & operator>>(std::istream & is, IESintonyBigEndian<Number> & aBigEndian)
{
	char * pNumber = reinterpret_cast<char *>(&aBigEndian.number);
	
	for ( size_t i = sizeof(Number); i > 0; --i )
	{
		is >> pNumber[i - 1];
	}
	
	return is;
}

typedef IESintonyBigEndian<unsigned long> IESintonyDWORD;	///< Nombre big endian de 4 octets
typedef IESintonyBigEndian<unsigned short> IESintonyWORD;	///< Nombre big endian de 2 octets


//-----------------------------------------------------------------------------
/// @brief Représente un nombre basé sur le type standard Number du C, qui est
/// sérialisé selon la convention BCD sur nbFigurePair paires d'octets.
/// Attention, Number ne doit pas être de type char.
template<class Number, unsigned char nbFigurePair>
class IESintonyBCD
{
	public:
		IESintonyBCD() {};
		
		IESintonyBCD(const Number & aNumber)
			: number(aNumber) {}
		
		operator Number &()
			{ return number; }
		
		operator const Number &() const
			{ return number; }
		
		Number number;
};

template<class Number, unsigned char nbFigurePair>
std::istream & operator>>(std::istream & is, IESintonyBCD<Number, nbFigurePair> & aBCD)
{
	std::stringstream ss;
	
	for ( unsigned char i = 0; i < nbFigurePair; ++i )
	{
		unsigned char figurePair;
		is >> figurePair;
		if ( !is ) return is;
		
		ss << static_cast<unsigned int>( figurePair >> 4 );
		ss << static_cast<unsigned int>( figurePair & 0x0F );
	}
	
	ss >> aBCD.number;
	if ( !ss )
	{
		is.clear( ss.rdstate() );
	}
	
	if ( !ss.eof() )
	{
		is.clear( std::ios_base::failbit );
	}
	
	return is;
}

#endif // IESintonyData_h
