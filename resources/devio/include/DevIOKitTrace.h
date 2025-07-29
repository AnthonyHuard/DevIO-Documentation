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


#ifndef DevIOKitTrace_h
#define DevIOKitTrace_h

#include "DevIOKitFormat.h"
#include "DevIOKit.h"

namespace DevIO { namespace kit
{

	/// @brief Appelle DevIOScreenMsg avec des arguements C++.
	///
	/// Exemple d'utilisation: \n
	/// @code
	/// #include "DevIOKitTrace.h"
	/// 
	/// int main(int argc, char *argv[])
	///    {
	///    DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "Version = %d" ) % 42;
	///    // Affiche en rouge "Version = 42"
	///    
	///    return 0;
	///    }
	/// @endcode
	/// 
	/// Remarque:
	/// Cette classe est un template pour permettre l'export des fonctions membres template sous VC6,
	/// et pour éviter le pb. du passage de std::string entre VC6 et VC8.
	///
	template <class Unused>
	class ScreenMsgVC6Hack
	{
		public:
			ScreenMsgVC6Hack(USHORT usAttributes, const char * format)
				: m_usAttributes( usAttributes )
				, m_format( format )
			{
			}

			~ScreenMsgVC6Hack()
			{
				std::ostringstream oss;
				oss << m_format;
				DevIOScreenMsg( m_usAttributes,"%s", const_cast<char *>( oss.str().c_str() ) );
			}

			template <class T>
			ScreenMsgVC6Hack & operator%(const T & rhs)
			{
				m_format % rhs;
				return *this;
			}

		private:
			USHORT m_usAttributes;
			DevIO::kit::Format m_format;
	};

	typedef ScreenMsgVC6Hack<int> ScreenMsg;

} }

#endif // DevIOKitTrace_h
