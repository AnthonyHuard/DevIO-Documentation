//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4251)
#endif

#include "stdafx.h"
#include "ErrorCurl.h"

namespace DevIO { namespace GeneriqueIE {

ErrorCurlEasy ErrorCurlEasy::create(CURLcode aCurlCode,	const char * functionCall)
{
	ErrorCurlEasy errorCurlEasy;
	errorCurlEasy.init( aCurlCode, functionCall );
	return errorCurlEasy;
}

void ErrorCurlEasy::writeTo(std::ostream & os) const
{
	os	<< std::noshowbase << std::uppercase
		<< "ErrorCurl " << std::dec << curlCode << "=0x" << std::hex << curlCode
		<< " in ";

	ErrorMessage<ErrorCurlEasy, ErrorCurl>::writeTo( os );

	os	<< std::endl << curl_easy_strerror( curlCode );
}

void ErrorCurlEasy::init(CURLcode aCurlCode, const char * functionCall)
{
	ServNT::ErrorMessage<ErrorCurlEasy, ErrorCurl>::init( functionCall );
	curlCode = aCurlCode;
}

ErrorCurlMulti ErrorCurlMulti::create(CURLMcode aCurlMultiCode,	const char * functionCall)
{
	ErrorCurlMulti errorCurlMulti;
	errorCurlMulti.init( aCurlMultiCode, functionCall );
	return errorCurlMulti;
}

void ErrorCurlMulti::writeTo(std::ostream & os) const
{
	os	<< std::noshowbase << std::uppercase
		<< "ErrorCurlMulti " << std::dec << curlMultiCode << "=0x" << std::hex << curlMultiCode
		<< " in ";

	ErrorMessage<ErrorCurlMulti, ErrorCurl>::writeTo( os );

	os	<< std::endl << curl_multi_strerror( curlMultiCode );
}

void ErrorCurlMulti::init(CURLMcode aCurlMultiCode, const char * functionCall)
{
	ServNT::ErrorMessage<ErrorCurlMulti, ErrorCurl>::init( functionCall );
	curlMultiCode = aCurlMultiCode;
}


}}
