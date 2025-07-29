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
#include "EventVortex.h"
#include "Vortex.h" 
#include "FR1000.h"
#include "ActionConnectFr1000.h"
#include "ActionSendMsgsFr1000.h"
#include "Interface.h"



namespace DevIO { namespace LacbusPCIE
{
//-----------------------------------------------------------------------------
// class EventConnect
//-----------------------------------------------------------------------------
EventConnect::EventConnect(int aFR1000)
: EventConnectFull(aFR1000,"","","",0)
{
}

//-----------------------------------------------------------------------------
// class EventConnectFull
//-----------------------------------------------------------------------------
EventConnectFull::EventConnectFull(int aFR1000,std::string aIP,std::string aPort,std::string aPC, DWORD timeOut)
: m_FR1000(aFR1000)
, m_IP(aIP)
, m_Port(aPort)
, m_PC(aPC)
, m_timeout(timeOut)
{
}

void EventConnectFull::process()
{
	DevIOFR1000 * pFR1000 = 0;
	bool bAlreadyExist = false;
	if(m_IP == "")
	{
		pFR1000 = Interface::global().GLswVortex.get()->findFR1000(m_FR1000);
	}
	else
	{
		pFR1000 = Interface::global().GLswVortex.get()->findFR1000(m_FR1000);
		if(pFR1000)
			bAlreadyExist = true;
		Interface::global().GLswVortex.get()->eraseFR1000(m_FR1000); // for update if FR1000 exist
		pFR1000 = Interface::global().GLswVortex.get()->addFR1000(m_FR1000,m_IP,m_Port,m_PC,m_timeout);	
	}
	if(pFR1000)
	{
		if(bAlreadyExist)
		{
			DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n EventConnectFull UPDATE OF FR1000(num=%d @%s:%s PC=%s)") % m_FR1000 % m_IP.c_str() % m_Port.c_str() % m_PC.c_str();
			pFR1000->startTimerReConnect(5*pFR1000->m_timeout);
		}
		else
		{
			DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n EventConnectFull TRY TO CONNECT FR1000(num=%d)")% m_FR1000;
			pFR1000->startAction( new ActionConnectFr1000(*pFR1000) );
		}
	}
	else
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED,"\n EventConnectFull UNABLE TO FIND OR CREATE FR1000(num=%d) ")% m_FR1000;
}

//-----------------------------------------------------------------------------
// class EventConnectFull
//-----------------------------------------------------------------------------
EventSendMsgs::EventSendMsgs(int aFR1000)
: m_FR1000(aFR1000)
{

}

void EventSendMsgs::process()
{
	DevIOFR1000 * pFR1000 = Interface::global().GLswVortex.get()->findFR1000(m_FR1000);
	if(pFR1000)
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n EventSendMsgs for FR1000(num=%d)")% m_FR1000;
		pFR1000->startAction( new ActionSendMsgsFr1000(*pFR1000) );
	}
	else
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED,"\n EventSendMsgs UNABLE TO FIND FR1000(num=%d) ")% m_FR1000;

}

//-----------------------------------------------------------------------------
// class EventDisconnect
//-----------------------------------------------------------------------------
EventDisconnect::EventDisconnect(int aFR1000)
: m_FR1000(aFR1000)
{

}

void EventDisconnect::process()
{
	DevIOFR1000 * pFR1000 = Interface::global().GLswVortex.get()->findFR1000(m_FR1000);
	if(pFR1000)
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n EventDisconnect for FR1000(num=%d)")% m_FR1000;
		Interface::global().GLswVortex.get()->eraseFR1000(m_FR1000); 
	}
	else
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED,"\n EventDisconnect UNABLE TO FIND FR1000(num=%d) ")% m_FR1000;

}

EventTimer::EventTimer( const int numFR1000, const DevIOTimerEvent & timerEvent)
	: DevIOTimerEvent( timerEvent )
	, m_numFR1000( numFR1000 )
{
}

void EventTimer::process()
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_BLACK, "\n Processing EventTimer for Fr1000(%d)") % m_numFR1000;

	DevIOFR1000 * pFR1000 = Interface::global().GLswVortex.get()->findFR1000(m_numFR1000);
	if ( pFR1000 )
	{
		pFR1000->processEvent( *this );
	}
}

EventOnConnected::EventOnConnected( int FR1000,VortexConnection *aconnection)
	: m_FR1000( FR1000 )
	, connection( aconnection )
{
}

void EventOnConnected::process()
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_BLACK, "\n Processing EventOnConnected for Fr1000(%d)") % m_FR1000;

	DevIOFR1000 * pFR1000 = Interface::global().GLswVortex.get()->findFR1000(m_FR1000);
	if ( pFR1000 )
	{
		pFR1000->processEvent( *this );
	}
}

EventOnChannelCreated::EventOnChannelCreated(int FR1000,int achannel_num, VortexChannel *achannel)
	: m_FR1000( FR1000 )
	, channel_num( achannel_num )
	, channel( achannel )
{
}

void EventOnChannelCreated::process()
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_BLACK, "\n Processing EventOnChannelCreated for Fr1000(%d)") % m_FR1000;

	DevIOFR1000 * pFR1000 = Interface::global().GLswVortex.get()->findFR1000(m_FR1000);
	if ( pFR1000 )
	{
		pFR1000->processEvent( *this );
	}
}

EventReceived::EventReceived(int FR1000, VortexChannel *achannel, VortexConnection *aconnection, VortexFrame *aframe)
	: m_FR1000( FR1000 )
	, channel( achannel )
	, connection( aconnection )
{
	frame = vortex_frame_copy	(	aframe	 );
}
void EventReceived::clean()
{
	vortex_frame_free(	frame	 );
}

void EventReceived::process()
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_BLACK, "\n Processing EventReceived for Fr1000(%d)") % m_FR1000;
	DevIOFR1000 * pFR1000 = Interface::global().GLswVortex.get()->findFR1000(m_FR1000);
	if ( pFR1000 )
	{
		pFR1000->processEvent( *this );
	}
}

EventShutDown::EventShutDown(int aFR1000)
: m_FR1000( aFR1000 )
{
}
void EventShutDown::process()
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_BLACK, "\n Processing EventShutDown for Fr1000(%d)") % m_FR1000;
	
	DevIOFR1000 * pFR1000 = Interface::global().GLswVortex.get()->findFR1000(m_FR1000);
	if ( pFR1000 )
	{
		if(pFR1000->connected())
			pFR1000->setLastErrorMsg("Shutdown of communication with the FR1000");
		pFR1000->setConnected(false);
		pFR1000->startTimerReConnect(10*pFR1000->m_timeout);
		
	}
}

EventCloseChannelPC2FR::EventCloseChannelPC2FR(int aFR1000)
: m_FR1000( aFR1000 )
{
	
}
void EventCloseChannelPC2FR::process()
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_BLACK, "\n Processing EventCloseChannelPC2FR for Fr1000(%d)") % m_FR1000;
	
	DevIOFR1000 * pFR1000 = Interface::global().GLswVortex.get()->findFR1000(m_FR1000);
	if ( pFR1000 )
	{
		if(vortex_channel_is_opened(pFR1000->m_channelPC2FR))
		{
			vortex_channel_close(pFR1000->m_channelPC2FR,NULL);
			pFR1000->m_channelPC2FR = NULL;
		}
	}
}



}}