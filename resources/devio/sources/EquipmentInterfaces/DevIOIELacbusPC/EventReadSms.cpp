//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//						 Copyright (C) TECHNILOG 2015						  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
#include "stdafx.h"
#include "Interface.h"

namespace DevIO { namespace LacbusPCIE
{

EventReadSms::EventReadSms(USHORT numRTU,std::string sms,DevIOTime &now)
	:	m_numRTU( numRTU ),
		m_sms(sms),
		m_now(now)
{
}

void EventReadSms::clean()
{
}

void EventReadSms::process()
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n processing EventReadSms ");
	std::ostringstream ossRTU;
	ossRTU << m_numRTU;
	Interface::global().SendLastCommunicationTime(ossRTU.str(),m_now);
	try
	{
		BaseSmsPtr msgSms = BaseSmsPtr( new DevIO::LacbusPCIE::sms() );
		PduIterator pdu( m_sms );
		msgSms->decodePdu( pdu );
		msgSms->unsolicitedSend( );
	}
	catch( ErrorEndOfPdu &e )
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n processing EventReadSms %s") % e;
	}
	catch( ErrorType &e)
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n processing EventReadSms %s") % e;
	}
	catch( ErrorUnsupported &e )
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n processing EventReadSms%s") % e;
	}
	catch( ... )
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "processing EventReadSms SMS Error !!");
	}
}

}}