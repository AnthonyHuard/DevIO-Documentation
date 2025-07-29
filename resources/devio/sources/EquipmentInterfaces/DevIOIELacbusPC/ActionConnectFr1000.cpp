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
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "ActionFr1000.h"
#include "ActionConnectFr1000.h"
#include "Vortex.h" 
#include "FR1000.h"
#include "Interface.h"



namespace DevIO { namespace LacbusPCIE
{

// class ActionConnectFr1000
ActionConnectFr1000::ActionConnectFr1000(DevIOFR1000 & fr1000)
	: ActionFr1000( fr1000 )
{
}

std::string ActionConnectFr1000::traceName() const
{
	return "connecting Fr1000";
}

void ActionConnectFr1000::clean()
{
	ActionFr1000::clean();
}

ActionFr1000::Result ActionConnectFr1000::start()
{
	if ( m_fr1000.connected() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Fr1000(%d): already connected") % m_fr1000.m_numFR1000;
		m_fr1000.setLastErrorMsg("Already connected");
		if(m_fr1000.HaveMsgsToSend())
		{
			Interface::global().GLswVortex.get()->eventManagerVortex.pushEvent(new EventSendMsgs(m_fr1000.m_numFR1000));
		}
		return Completed;
	}
	m_fr1000.setLastErrorMsg("Try to Connect");
	m_actionVortexConnection.reset( new ActionVortexConnection( m_fr1000 ) );
	return startSubAction( castDevIOSharedPtr(m_actionVortexConnection) );
}

ActionFr1000::Result ActionConnectFr1000::processEvent(const EventEndSubAction & event)
{
	if ( m_actionVortexConnection.get() )
	{
		ActionVortexConnection::Ptr actionVortexConnection = m_actionVortexConnection;
		m_actionVortexConnection.reset();
		if ( event.result == Failed )
		{
			m_fr1000.startTimerReConnect(10*m_fr1000.m_timeout);
			return Failed;
		}
		if( !m_fr1000.checkProfiles())
		{
			m_actionWaitProfiles.reset( new ActionWaitProfiles( m_fr1000 ) );
			return startSubAction( castDevIOSharedPtr(m_actionWaitProfiles) );
		}
		m_actionCreateChannelIdentPC.reset( new ActionCreateChannelIdentPC( m_fr1000 ) );
		return startSubAction( castDevIOSharedPtr(m_actionCreateChannelIdentPC) );	
	}
	if(	m_actionWaitProfiles.get() )
	{
		ActionWaitProfiles::Ptr actionWaitProfiles = m_actionWaitProfiles;
		m_actionWaitProfiles.reset();
		if ( event.result == Failed )
		{
			vortex_connection_close(m_fr1000.connection);
			m_fr1000.startTimerReConnect(10*m_fr1000.m_timeout);
			return Failed;
		}
		m_actionCreateChannelIdentPC.reset( new ActionCreateChannelIdentPC( m_fr1000 ) );
		return startSubAction( castDevIOSharedPtr(m_actionCreateChannelIdentPC) );	
	}
	if(	m_actionCreateChannelIdentPC.get() )
	{
		ActionCreateChannelIdentPC::Ptr actionCreateChannelIdentPC = m_actionCreateChannelIdentPC;
		m_actionCreateChannelIdentPC.reset();
		if ( event.result == Failed )
		{
			if(m_fr1000.m_channelIdentPC != NULL)
			{
				vortex_channel_close(m_fr1000.m_channelIdentPC,NULL);
				m_fr1000.m_channelIdentPC = NULL;
			}
			vortex_connection_close(m_fr1000.connection);
			m_fr1000.startTimerReConnect(10*m_fr1000.m_timeout);
			return Failed;
		}
	}
	m_fr1000.setConnected(true);
	m_fr1000.setLastErrorMsg("In communication with the FR1000");
	if(m_fr1000.HaveMsgsToSend())
	{
		Interface::global().GLswVortex.get()->eventManagerVortex.pushEvent(new EventSendMsgs(m_fr1000.m_numFR1000));
	}
	return Completed;
}
// class ActionVortexConnection
ActionVortexConnection::ActionVortexConnection(DevIOFR1000 & fr1000)
	: ActionFr1000( fr1000 )
{
}
std::string ActionVortexConnection::traceName() const
{
	return "VortexConnection Fr1000";
}
ActionFr1000::Result ActionVortexConnection::start()
{
	//m_fr1000.startTimer(5000); //EventOnConnected gère aussi le timeout de connection!
	m_fr1000.Connect();
	return StillActive;
}

ActionFr1000::Result ActionVortexConnection::processEvent(const EventTimer & event)
{ 
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Fr1000(%d): VortexConnection TimeOut") % m_fr1000.m_numFR1000;
	return Failed;
}

ActionFr1000::Result ActionVortexConnection::processEvent(const EventOnConnected & event)
{ 
	m_fr1000.stopTimer();
	m_fr1000.connection = event.connection;
	if (!vortex_connection_is_ok (m_fr1000.connection, axl_false)) 
	{
		  vortex_connection_get_message(m_fr1000.connection);
		  DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n Fr1000(%d): VortexConnection have failed: %s") 
                    % m_fr1000.m_numFR1000 % vortex_connection_get_message (m_fr1000.connection);
		  m_fr1000.setLastErrorMsg((char *) vortex_connection_get_message(m_fr1000.connection));
		  return Failed;
    }
	m_fr1000.KeepAliveFR1000();
	vortex_connection_set_on_close_full(m_fr1000.connection, m_fr1000.VortexConnectionOnCloseFull_BACK,&m_fr1000);
	return Completed;
}
// class ActionWaitProfiles
ActionWaitProfiles::ActionWaitProfiles(DevIOFR1000 & fr1000)
	: ActionFr1000( fr1000 )
	, m_numWait( 0 )
{
}
std::string ActionWaitProfiles::traceName() const
{
	return "WaitProfiles for Fr1000";
}
ActionFr1000::Result ActionWaitProfiles::start()
{
	m_fr1000.startTimer(m_fr1000.m_timeout); 
	return StillActive;
}

ActionFr1000::Result ActionWaitProfiles::processEvent(const EventTimer & event)
{ 
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Fr1000(%d): WaitProfiles TimeOut") % m_fr1000.m_numFR1000;
	if( m_fr1000.checkProfiles())
	{
		return Completed;
	}	
	if(m_numWait < 5)
	{
		m_numWait++;
		m_fr1000.startTimer(m_fr1000.m_timeout); 
		return StillActive;
	}
	m_fr1000.setLastErrorMsg("Missing the 2 Profiles IDENTPC and/or PC2FR");
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Fr1000(%d): Max WaitProfiles") % m_fr1000.m_numFR1000;
	return Failed;
}

// class ActionCreateChannelIdentPC
ActionCreateChannelIdentPC::ActionCreateChannelIdentPC(DevIOFR1000 & fr1000)
	: ActionFr1000( fr1000 )
{
}
std::string ActionCreateChannelIdentPC::traceName() const
{
	return "CreateChannelIdentPC for Fr1000";
}
ActionFr1000::Result ActionCreateChannelIdentPC::start()
{
	m_fr1000.CreateChannelIdentPC();
	return StillActive;
}
ActionFr1000::Result ActionCreateChannelIdentPC::processEvent(const EventOnChannelCreated & event)
{
	m_fr1000.m_channelIdentPC = event.channel;
	if (event.channel_num == -1) 
	{
		  DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n Fr1000(%d): Create ChannelIdentPC have failed") 
                    % m_fr1000.m_numFR1000;
		  m_fr1000.setLastErrorMsg("Create Channel IDENTPC have failed");
		  char          * msg;		
		  int             code;
		  while (vortex_connection_pop_channel_error (m_fr1000.connection, &code, &msg)) {
            // drop a error message
            DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n Fr1000(%d): ChannelIdentPC  error was: code=%d, %s")% m_fr1000.m_numFR1000 % code % msg;
            // dealloc resources 
            axl_free (msg);
		  }
		  return Failed;
    }
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK,"\n Fr1000(%d): Create ChannelIdentPC %d")% m_fr1000.m_numFR1000 % event.channel_num; 
	m_fr1000.startTimer(m_fr1000.m_timeout); 
	return StillActive;
}
ActionFr1000::Result ActionCreateChannelIdentPC::processEvent(const EventTimer & event)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK,"\n Fr1000(%d): ChannelIdentPC End TimeOut Receive") 
                    % m_fr1000.m_numFR1000;
	return Completed;
}
ActionFr1000::Result ActionCreateChannelIdentPC::processEvent(const EventReceived & event)
{
	ActionFr1000::Result ret;
	m_fr1000.stopTimer();
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK,"\n Fr1000(%d): ChannelIdentPC Receive %s")
                    % m_fr1000.m_numFR1000
					% (char *) vortex_frame_get_payload(event.frame);

	char * 	code=0;
	char * 	message=0;	 			
	if(vortex_frame_is_error_message(event.frame,&code,&message))
	{
		std::string error = std::string("Channel IDENTPC received error ");
		error += std::string(code);
		error += std::string(": ");
		error += std::string(message);
		m_fr1000.setLastErrorMsg((char *) error.c_str());
		ret = Failed;
	}
	else
		ret = Completed;

	if(code)
		axl_free(code);
	if(message)
		axl_free(message);
	vortex_frame_free(event.frame);
	return ret;	
	
	
}




} }
