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
   #pragma warning( disable : 4275 4251 )
#endif

#include "ActionConnection.h"
#include "ActionModemReset.h"
#include "ActionModemExecCmd.h"
#include "EventModemCheckSms.h"
#include "interface.h"

namespace DevIO { namespace ICModem {


// class ActionConnection

ActionConnection::ActionConnection(DevIOAutoRequest<DEVIO_SRV_CNX> connectionRequest)
	: m_connectionRequest( connectionRequest )
{
}

void ActionConnection::clean()
{
	setStatus( DEVIO_DISCONNECTION );
}

ActionResult ActionConnection::start()
{
	Channel & channel = Interface::global().channel();

	if ( channel.state() < Channel::Closed )
	{
		// Non initialisé
		setStatus( DEVIO_DISCONNECTION );
		return ActionResult::Failed;
	}

	if ( channel.state() == Channel::Connected )
	{
		// Déjà connecté
		setStatus( DEVIO_NOT_AVAILABLE );
		return ActionResult::Completed;
	}

	if ( channel.state() > Channel::Closed && channel.currentChannelParameters() != m_connectionRequest->sChannelParameters )
	{
		// La connexion sortante utilise des paramètres de port COM différents de la connexion d'attente d'appels entrants.
		// Le canal doit être ré-ouvert et le modem initialisé
		channel.closeComPort();
	}

	if ( channel.state() < Channel::Opened )
	{
		channel.openComPort( m_connectionRequest->sChannelParameters );
	}

	if ( channel.state() < Channel::Disconnected )
	{
		return startSubAction(
			new ActionModemReset(),
			this, &ActionConnection::subActionModemResetCompleted
			);
	}

	return connect();
}

ActionResult ActionConnection::subActionModemResetCompleted(ActionResult subActionResult, ActionModemReset & subAction)
{
	Channel & channel = Interface::global().channel();

	if ( subActionResult == ActionResult::Failed )
	{
		return fail();
	}

	channel.setState( Channel::Disconnected );
	return connect();
}

ActionResult ActionConnection::connect()
{
	Channel & channel = Interface::global().channel();

	std::string prefix;
	Interface::global().parameters[ Interface::ParamChCallAddressPrefix ]
		.in( channel.privateParameters().c_str() )
		.getValue( prefix );

	std::string callAddress;
	if ( !Interface::global().parameters[ Interface::ParamEqCallAddress ]
		.in( (PCSTR) m_connectionRequest->aucEquipmentCallAddress )
		.getValue( callAddress ) )
	{
		return fail();
	}

	std::string dialNumber = prefix + callAddress;

	std::string toneOrPulseDialing;
	if ( !dialNumber.empty() )
	{
		if ( dialNumber[0] == 'T' )
		{
			toneOrPulseDialing = channel.modem.dialTone();
			dialNumber.erase(0, 1);
		}
		else if ( dialNumber[0] == 'P' )
		{
			toneOrPulseDialing = channel.modem.dialPulse();
			dialNumber.erase(0, 1);
		}
	}

	channel.setCurrentConnectionInfos( *m_connectionRequest.data(), dialNumber );

	std::string dialCommand
		= channel.modem.commandPrefix()
		+ channel.modem.dialPrefix()
		+ toneOrPulseDialing
		+ dialNumber
		+ channel.modem.commandTerminator();

	return startSubAction(
		new ActionModemExecCmd( "Dial", dialCommand, channel.modem.properties().callSetupFailTimeout * 1000, ActionModemExecCmd::HandleConnectErrorResponse ),
		this, &ActionConnection::subActionModemDialCompleted
		);
}

ActionResult ActionConnection::subActionModemDialCompleted(ActionResult subActionResult, ActionModemExecCmd & subAction)
{
	Channel & channel = Interface::global().channel();

	if ( subActionResult == ActionResult::Failed )
		return fail();

	if ( subAction.responseState() != Modem::Connect )
	{
		switch ( subAction.responseState() )
		{
			case Modem::NoCarrier:		channel.setStatus( DEVIO_NO_CARRIER ); break;
			case Modem::NoDialtone:		channel.setStatus( DEVIO_NO_DIAL_TONE ); break;
			case Modem::Busy:			channel.setStatus( DEVIO_LINE_BUSY ); break;
			case Modem::NoAnswer:		channel.setStatus( DEVIO_NO_ANSWER ); break;
			case Modem::Blocked:		channel.setStatus( DEVIO_TEMPORIZE ); break;
			case Modem::Delayed:		channel.setStatus( DEVIO_TEMPORIZE ); break;

			default: channel.setStatus( DEVIO_NO_OK );
		}

		return fail();
	}

	DevIOAnalyserClearError();
	channel.setStatus( DEVIO_OK );
	channel.setState( Channel::Connected );

	m_connectionRequest->sHeader.sStatus.usChannel = DEVIO_CONNECTION;

	return ActionResult::Completed;
}

ActionResult ActionConnection::fail()
{
	setStatus( DEVIO_DISCONNECTION );
	Interface::global().channel().doPostModemDisconnectionTask();
	return ActionResult::Failed;
}

void ActionConnection::setStatus(e_DEVIO_Status status)
{
	DontNotifyChannelStatus dontNotifyChannelStatus;
	m_connectionRequest->sHeader.sStatus.usChannel = Interface::global().channel().setStatus( status );
}


} }
