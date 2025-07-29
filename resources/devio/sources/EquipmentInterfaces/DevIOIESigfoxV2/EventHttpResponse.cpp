//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251 4250 )
#endif

#include "stdafx.h"
#include "EventHttpResponse.h"
#include "Interface.h"

namespace DevIO { namespace SigFoxIE {


EventHttpResponse::EventHttpResponse(const EquipmentId &id, std::exception_ptr e)
	: m_id(id)
	, m_error(e)
	, m_httpStatus(0)
{
}

EventHttpResponse::EventHttpResponse(const EquipmentId &id, const long &httpStatus)
	: m_id(id)
	, m_httpStatus(httpStatus)
{
}

EventHttpResponse::EventHttpResponse(const EquipmentId &id, const long &httpStatus, const std::string& value)
	: m_id(id)
	, m_httpStatus(httpStatus)
	, m_stringValue(value)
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

std::string EventHttpResponse::jsonText() const
{
	return HttpClient::jsonText(m_value);
}

void EventHttpResponse::clean()
{
}

void EventHttpResponse::process()
{
	DevIO::kit::ScreenMsg(hasError() ? DEVIO_SCR_RED : DEVIO_SCR_YELLOW, "\n Processing EventHttpResponse for Equipment(%s)")
		% m_id ;
	if(m_stringValue.length())
	{
		try{
			try{
				json_spirit::read_string_or_throw(m_stringValue, m_value);
			}
			catch(const json_spirit::Error_position e)
			{
				std::ostringstream errorMessage;
				errorMessage << "Error read_string_or_throw: line=" << e.line_;
				errorMessage << ", column=" << e.column_;
				errorMessage << ", reason="  << e.reason_;
				throw std::runtime_error(errorMessage.str());
			}
		}
		catch(const std::exception&)
		{
			m_error = std::current_exception();
		}
	}

	if( hasError() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, " HttpStatus: %d Value:\n%s") % m_httpStatus % m_stringValue;
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, " %s") % errorMessage();
	}
	else if( m_httpStatus >= 400 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, " HttpStatus: %d JSONValue:\n%s") % m_httpStatus % jsonText();
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, " HttpStatus: %d JSONValue:\n%s") % m_httpStatus % jsonText();
	}

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( m_id );

	if ( !equipment )
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Equipment(%s) not connected" ) % m_id;
		clean();
		return;
	}

	equipment->processEvent(*this);
}

} }
