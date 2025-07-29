//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2008					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------


#ifndef DevIOKitFormat_h
#define DevIOKitFormat_h

#include "DevIoKitNonCopiable.h"
#include <list>
#include <sstream>
#include <iomanip>
#include "boost\format.hpp"

namespace DevIO { namespace kit
{
	/// @brief Permet de formater une chaine comme sprintf.
	///
	/// Exemple d'utilisation: \n
	/// @code
	/// #include "DevIOKitFormat.h"
	/// #include <iostream>
	/// 
	/// int main(int argc, char *argv[])
	///    {
	///    std::cout << DevIO::kit::Format( "%s: %d" ) % "Ma variable" % 42 << std::endl;
	///    // Affiche "Ma variable: 42"
	///    
	///    std::cout << DevIO::kit::Format( "%1$s: %2$d = %2$x" ) % "Ma variable" % 42 << std::endl;
	///    // Affiche "Ma variable: 42 = 2a"
	///    return 0;
	///    }
	/// @endcode
	/// 
	/// Remarque:
	/// Cette classe est un template pour permettre l'export des fonctions membres template sous VC6,
	/// et pour éviter le pb. du passage de std::string entre VC6 et VC8.
	///
	class Format : public boost::format 
	{
		private:
			typedef boost::format BaseClass;
		public:
			Format( const char * fmt ) 
			{
				exceptions( boost::io::no_error_bits );
				parse( fmt );
			}

	};
	/// @brief Permet de construire une chaine paramétrée
	///
	/// Exemple d'utilisation: \n
	/// @code
	/// #include "DevIOKitFormat.h"
	/// #include <iostream>
	/// 
	/// void f(char * text)
	///    {
	///    std::cout << text;
	///    }
	/// 
	/// int main(int argc, char *argv[])
	///    {
	///    f( DevIO::kit::FormatedString("%s: %d") % "Ma variable" % 42 );
	///    // Affiche "Ma variable: 42"
	///    return 0;
	///    }
	/// @endcode
	///*/
	class FormatedString : public Format
	{
		public:
			FormatedString(const char * format) : Format( format ), m_built( false ) {}

			template <class T>
			FormatedString & operator%(const T & rhs)
			{
				Format::operator%(rhs);
				return *this;
			}

			operator const std::string &()
			{
				build();
				return m_formatedString;
			}

			operator char*()
			{
				build();
				return const_cast<char*>( m_formatedString.c_str() );
			}

		private:
			void build()
			{
				if ( m_built ) return;
				std::ostringstream oss;
				oss << *this;
				m_formatedString = oss.str();
				m_built = true;
			}

			bool m_built;
			std::string m_formatedString;
	};


	/// @brief Permet de formater un dump d'une suite d'octets
	template <class Iterator>
	class Dumper
	{
		public:
			Dumper(Iterator first, Iterator last, const char * indent)
				: m_first( first ), m_last( last ), m_indent( indent ) {}

		private:
			Iterator m_first;
			Iterator m_last;
			const char * m_indent;

		friend std::ostream & operator<<(std::ostream & os, const Dumper & rhs)
		{
			std::ostringstream result;
			size_t column = 0;
			
			result << std::setfill('0') << std::hex << rhs.m_indent;
			
			for ( Iterator it = rhs.m_first; it != rhs.m_last; ++it )
			{
				if ( column == 5 )
				{
					result << " ";
				}

				if ( column == 10 )
				{
					result << std::endl << rhs.m_indent;
					column = 0;
				}
				
				result	<< std::setw(2)
						<< static_cast<unsigned short>( static_cast<unsigned char>(*it) )
						<< " ";
				++column;
			}

			os << result.str();
			return os;
		}
	};

	template <class Iterator>
	Dumper<Iterator> dump(Iterator first, Iterator last, const char * indent)
	{
		return Dumper<Iterator>(first, last, indent);
	}

	template <class Iterator>
	Dumper<Iterator> dump(Iterator first, size_t length, const char * indent)
	{
		return Dumper<Iterator>(first, first + length, indent);
	}

	template <class Container>
	Dumper<typename Container::const_iterator> dump(const Container & container, const char * indent)
	{
		return Dumper<Container::const_iterator>(container.begin(), container.end(), indent);
	}

} }

#endif // DevIOKitFormat_h
