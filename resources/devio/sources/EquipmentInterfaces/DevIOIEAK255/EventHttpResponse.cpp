//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2016					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251 4250 )
#endif

#include "stdafx.h"
#include "EventHttpResponse.h"
#include "Interface.h"

namespace DevIO { namespace AK255IE {


EventHttpResponse::EventHttpResponse(const EquipmentId &id, std::exception_ptr e)
	: m_id(id)
	, m_error(e)
	, m_httpStatus(0)
	, m_uploadSize(0)
	, m_downloadSize(0)
{
}

EventHttpResponse::EventHttpResponse(const EquipmentId &id, const long &httpStatus, const std::string& xmlResponse, long upl, long dnl)
	: m_id(id)
	, m_xmlResponse(xmlResponse)
	, m_httpStatus(httpStatus)
	, m_uploadSize(upl)
	, m_downloadSize(dnl)
{
}

std::string EventHttpResponse::errorMessage() const
{
	try 
	{
		std::rethrow_exception(m_error);
		return "";
    } 
	catch(const std::exception& e) 
	{
		return e.what();
    }	
}


void EventHttpResponse::clean()
{
}

void EventHttpResponse::process()
{
	DevIO::kit::ScreenMsg(hasError() ? DEVIO_SCR_RED : DEVIO_SCR_YELLOW, "\n Processing EventHttpResponse for Equipment(%s)")
		% m_id ;

	if( hasError() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, " %s") % errorMessage();
	}
	else if( m_httpStatus >= 400 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, " HttpStatus: %d Response:\n%s") % m_httpStatus % m_xmlResponse;
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, " HttpStatus: %d Response:\n%s") % m_httpStatus % m_xmlResponse;
	}

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( m_id );

	if ( !equipment )
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Equipment(%s) not connected" ) % m_id;
		clean();
		return;
	}
	m_xmlResponse = Latin2UTF8(m_xmlResponse);
	equipment->processEvent(*this);
}

std::string EventHttpResponse::Latin2UTF8(const std::string &str)
{
	std::string strOut;
	for (std::string::const_iterator it = str.begin(); it != str.end(); ++it)
	{
		uint8_t ch = *it;
		if (ch < 0x80) 
		{
			strOut.push_back(ch);
		}
		else 
		{
			strOut.push_back(0xc0 | ch >> 6);
			strOut.push_back(0x80 | (ch & 0x3f));
		}
	}
	return strOut;
}

} }
