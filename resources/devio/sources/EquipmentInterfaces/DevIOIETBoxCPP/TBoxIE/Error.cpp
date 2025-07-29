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
   #pragma warning( disable : 4786 )
#endif

#include "TBoxIE/Error.h"
#include <windows.h>

namespace DevIO { namespace TBoxIE {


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

ErrorTComm::ErrorTComm(unsigned long aErrorCode, const char * functionCall)
	: BaseClass( functionCall )
	, errorCode( aErrorCode )
{
}

void ErrorTComm::writeTo(std::ostream & os) const
{
	os	<< std::showbase << std::uppercase
		<< "ErrorTComm " << std::dec << errorCode << "=" << std::hex << errorCode
		<< " in ";

	BaseClass::writeTo( os );

	os	<< std::endl << errorCodeToText( errorCode );
}

std::string ErrorTComm::errorCodeToText(unsigned long aErrorCode)
{
	const TCHAR * ptcErrorMsg = TCommGetErrorString(aErrorCode);
	if(ptcErrorMsg)
	{
		// Message d'erreur obtenu
		return ptcErrorMsg;
	}
	else
	{
			// Message d'erreur introuvable
		return "";
	}
}




} }
