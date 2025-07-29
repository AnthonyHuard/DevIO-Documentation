//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2015					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 )
#endif

#include "Error.h"
#include <windows.h>

namespace DevIO { namespace IESQL {

//-----------------------------------------------------------------------------
// class FormatMessageBuffer

class FormatMessageBuffer
{
	public:
		FormatMessageBuffer()
			: buffer( 0 )
		{
		}

		~FormatMessageBuffer()
		{
			if ( buffer ) LocalFree( buffer );
		}

		LPVOID & get()
		{
			return buffer;
		}

	private:
		LPVOID buffer;
};


//-----------------------------------------------------------------------------
// class ErrorSystem

ErrorSystem::ErrorSystem(unsigned long aErrorCode, const char * functionCall)
	: BaseClass( functionCall )
	, errorCode( aErrorCode )
{
}

void ErrorSystem::writeTo(std::ostream & os) const
{
	os	<< std::showbase << std::uppercase
		<< "ErrorSystem " << std::dec << errorCode << "=" << std::hex << errorCode
		<< " in ";

	BaseClass::writeTo( os );

	os	<< std::endl << errorCodeToText( errorCode );
}

std::string ErrorSystem::errorCodeToText(unsigned long aErrorCode)
{
	FormatMessageBuffer buffer;

	if ( FormatMessage(	FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_IGNORE_INSERTS | FORMAT_MESSAGE_FROM_SYSTEM,
						0,
						aErrorCode,
						0,
						reinterpret_cast<LPTSTR>( &buffer.get() ),
						0,
						0 ) == 0 )
	{
		// Message d'erreur introuvable
		return "";
	}
	else
	{
		// Message d'erreur obtenu
		return static_cast<LPTSTR>( buffer.get() );
	}
}

}}