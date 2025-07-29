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
   #pragma warning( disable : 4275 4786 4251 )
#endif

#include "SmsXilog.h"
#include "EventChannel.h"
#include "DevIOKitTrace.h"



namespace DevIO { namespace IESMS {

EventChannel::EventChannel(DevIOAutoRequest<DEVIO_SRV_SEND> channelData)
	: data( channelData )
{
}

void EventChannel::process()
{
	try
	{
		m_sms.assign( reinterpret_cast<const char *>(data->abyFrame), data->ulNumberOfByte );
		std::string callAdr( reinterpret_cast<const char *>(data->aucEquipmentCallAddress) );

		if( m_sms.substr(0,1) == "B" ) // sms binaire
		{
			m_sms.erase(0,1); // virer l'entete
			trace();
			PduIterator pdu( m_sms );
			smsXilog sms(callAdr, callAdr.substr(6,callAdr.size()-6));
			sms.decodePdu( pdu );
			sms.unsolicitedSend();
		}
		else if( m_sms.substr(0,1) == "A" ) //sms Ascii
		{
			m_sms = m_sms.substr(1); // virer l'entete
			trace();
			smsXilogAscii sms(callAdr, callAdr.substr(6,callAdr.size()-6));
			sms.decodeSms(m_sms);
			sms.trace();
			sms.unsolicitedSend();
		}
		else
		{
			throw ErrorUnsupported("Unknown SMS header !!");
		}

	}
	catch( ErrorEndOfPdu &e )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n %s") % e;
	}
	catch( ErrorType &e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n %s") % e;
	}
	catch( ErrorUnsupported &e )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n %s") % e;
	}
	catch( ... )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "EventChannel::process: Erreur !!");
	}
}

bool EventChannel::isOk() const
{
	return data->sStatus.usChannel == DEVIO_OK;
}

bool EventChannel::isIncomingCall() const
{
	return data->sStatus.usChannel == DEVIO_INCOMING_CALL;
}

bool EventChannel::isDisconnection() const
{
	switch ( data->sStatus.usChannel )
	{
		case DEVIO_DISCONNECTION:
		case DEVIO_ACCES_DENIED:
		case DEVIO_NO_CARRIER:
		case DEVIO_LINE_BUSY:
		case DEVIO_NOT_READY:
		case DEVIO_HARDWARE_FAILURE:
			return true;
	}
	
	return false;
}

bool EventChannel::isError() const
{
	switch ( data->sStatus.usChannel )
	{
		case DEVIO_OVERRUN_ERROR:
		case DEVIO_PARITY_ERROR:
		case DEVIO_FRAMING_ERROR:
			return true;
	}
	
	return false;
}

void EventChannel::trace()
{
	switch ( data->sStatus.usChannel )
	{
		case DEVIO_OK:
		{
			std::ostringstream oss;
			oss << std::hex << std::setw( 2 ) << std::setfill( '0' ) << m_sms.length();
			for ( ULONG i = 0; i < m_sms.length(); i++ )
			{
				oss << std::hex << std::setw( 2 ) << std::setfill( '0' ) << USHORT( static_cast<unsigned char>(m_sms[i]) );
			}
			oss << std::ends;
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Channel Data: %s\n") % oss.str().c_str();
			break;
		}
		
		default:
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Channel Status: %s")
				% channelStatusToText(data->sStatus.usChannel);
		}
	}
}

const char * EventChannel::channelStatusToText(USHORT channelStatus)
{
	switch ( channelStatus )
	{
		case DEVIO_OVERRUN_ERROR:		return "OVERRUN_ERROR";
		case DEVIO_PARITY_ERROR:		return "PARITY_ERROR";
		case DEVIO_FRAMING_ERROR:		return "FRAMING_ERROR";
		case DEVIO_INCOMING_CALL:		return "INCOMING_CALL";
		case DEVIO_CONNECTION:			return "CONNECTION";
		case DEVIO_DISCONNECTION:		return "DISCONNECTION";
		case DEVIO_ACCES_DENIED:		return "ACCES_DENIED";
		case DEVIO_NO_CARRIER:			return "NO_CARRIER";
		case DEVIO_LINE_BUSY:			return "LINE_BUSY";
		case DEVIO_NOT_READY:			return "NOT_READY";
		case DEVIO_HARDWARE_FAILURE:	return "HARDWARE_FAILURE";
		default:						return "Unknown";
	}
}

}}