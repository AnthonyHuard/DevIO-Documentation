//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 )
#endif

#include "stdafx.h"
#include <windows.h>

namespace DevIO { namespace LacbusPCIE {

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
		// Message d'Error introuvable
		return "";
	}
	else
	{
		// Message d'erreur obtenu
		std::wstring w;
		w = static_cast<LPTSTR>( buffer.get() );
		std::string s = std::string(w.begin(), w.end());	
		return s;
	}
}

}}