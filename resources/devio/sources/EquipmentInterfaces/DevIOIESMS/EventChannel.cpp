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
   #pragma warning( disable : 4275 4786 4251 )
#endif

#include "EventChannel.h"
#include "ActionSendSms.h"
#include "DevIOKitTime.h"
#include "DevIOKitTrace.h"
#include "Interface.h"
#include "smsIjinus.h"

namespace DevIO { namespace IESMS {

EventChannel::EventChannel(DevIOAutoRequest<DEVIO_SRV_SEND> channelData)
	: data( channelData )
{
}

//************************************************************************************
void EventChannel::process()
{
	try
	{
		m_sms.assign( reinterpret_cast<const char *>(data->abyFrame), data->ulNumberOfByte );
		std::string callAdr( reinterpret_cast<const char *>(data->aucEquipmentCallAddress) );

		if( m_sms.substr(0,1) == "B" ) /* "B" */ // sms binaire pdu
		{	
			m_sms.erase(0,1); // virer l'entete
			trace();
			PduIterator pdu( m_sms );
			getConstructeur( m_sms );

			if ( !Interface::global().isSetTimeToWait())
			{
				decodeSms(m_constructeur, pdu, callAdr);
			}
			else
			{
				Interface::global().stopTimer();
				std::ostringstream oss;
				oss << m_numSite;

				EquipmentId equipmentId(
				reinterpret_cast<const unsigned char *>(data->aucChannelAddress),
				reinterpret_cast<const unsigned char *>(callAdr.c_str()),
				reinterpret_cast<const unsigned char *>(data.source()),
 				reinterpret_cast<const unsigned char *>(oss.str().c_str()));

				EquipmentAutoErasePtr equipment = Interface::global().equipments.find( reinterpret_cast<const unsigned char *>(oss.str().c_str()));

				if ( !equipment )
				{
					EquipmentAutoErasePtr equipment = Interface::global().equipments.findOrCreate( equipmentId );

					if ( !equipment )
					{
						DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Equipment (%s) doesn't exist" ) % equipmentId;
						clean();
						return;
					}
					else
					{
						equipment->startAction(new ActionSendSms(*equipment, m_sms) );
						return;
					}
				}
				else
				{
					equipment->processEvent( *this );
					return;
				}

			}
		}
		else
		{
			trace();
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
//*******************************************************************************************************
void EventChannel::decodeSms( unsigned short const constructeur, PduIterator &pdu, std::string &callAdr )
{
	BaseSmsPtr msgSms;
	if (constructeur == IJINUS)
	{
		msgSms = BaseSmsPtr( new smsIjinus() );
	}
	else
	{
		msgSms = BaseSmsPtr( new sms() );
	}
	msgSms->decodePdu( pdu );
	msgSms->unsolicitedSend( callAdr );
}

//*******************************************************************
void EventChannel::getConstructeur(const std::string &strPdu)
{
	try
	{
		PduIterator pduTmp( strPdu );
		int version;
		pduTmp.get(version, 4);

		switch (version)
		{
		case 0:
			break;
		case 1:
		case 2:
		case 3:
			pduTmp.decal(6);
			break;
		default:
			throw ErrorType("EventChannel::getConstructeur. Erreur de version %i ") %version; 
			break;
		}

		pduTmp.get(m_constructeur, 4);
		pduTmp.get(m_numSms, 8);

		switch (version)
		{
		case 0:
			pduTmp.get(m_numSite,12);
			break;
		case 1:
		case 2:
		case 3:
			pduTmp.get(m_numSite,16);
			break;
		default:
			throw ErrorType("EventChannel::getConstructeur. Erreur de version %i ") %version; 
			break;
		}
	}

	catch( ... )
	{
		throw;
	}
}
//********************************************************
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
//***********************************************************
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
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Channel Status: %s") % channelStatusToText(data->sStatus.usChannel);
		}
	}
}
//*******************************************************************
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