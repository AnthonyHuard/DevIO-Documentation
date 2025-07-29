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
#include "ActionSendMsgsFr1000.h"

#include <sstream>
#include "Vortex.h"
#include "Interface.h"

extern	DevIO::LacbusPCIE::ptrVortex GLswVortex;

namespace DevIO { namespace LacbusPCIE {

// class ActionSendMsgsFr1000
ActionSendMsgsFr1000::ActionSendMsgsFr1000(DevIOFR1000 & fr1000)
	: ActionFr1000( fr1000 )
{
}

std::string ActionSendMsgsFr1000::traceName() const
{
	return "Sending Message(s) for Fr1000";
}

void ActionSendMsgsFr1000::clean()
{
	ActionFr1000::clean();
}

ActionFr1000::Result ActionSendMsgsFr1000::start()
{
	m_fr1000.stopTimerLivePC2FR();
	m_fr1000.stopTimerReSend();
	if(!m_fr1000.HaveMsgsToSend())
		return Completed;
	if(!m_fr1000.connected())
		return Failed;
	if( !vortex_channel_is_opened(m_fr1000.m_channelPC2FR))
	{
		m_actionCreateChannelPC2FR.reset( new ActionCreateChannelPC2FR( m_fr1000 ) );
		return startSubAction( castDevIOSharedPtr(m_actionCreateChannelPC2FR) );
	}
	else 
	{
		m_actionSendaMsg.reset( new ActionSendaMsg( m_fr1000 ) );
		return startSubAction( castDevIOSharedPtr(m_actionSendaMsg) );
	}
}

ActionFr1000::Result ActionSendMsgsFr1000::processEvent(const EventEndSubAction & event)
{
	if ( m_actionCreateChannelPC2FR.get() )
	{
		ActionCreateChannelPC2FR::Ptr actionCreateChannelPC2FR = m_actionCreateChannelPC2FR;
		m_actionCreateChannelPC2FR.reset();
		if ( event.result == Failed )
		{
			
			m_fr1000.usCountErrorSend++;
			if(m_fr1000.usCountErrorSend >= Interface::global().defaultMaxError())
			{
				m_fr1000.DisConnect();
				return Failed;
			}
			vortex_channel_close(m_fr1000.m_channelPC2FR,NULL);
			m_fr1000.m_channelPC2FR = NULL;
			if(m_fr1000.HaveMsgsToSend())
				m_fr1000.startTimerReSend(10*m_fr1000.m_timeout);
			return Failed;
		}
		m_actionSendaMsg.reset( new ActionSendaMsg( m_fr1000  ) );
		return startSubAction( castDevIOSharedPtr(m_actionSendaMsg) );	
	}	
	if(m_actionSendaMsg.get())
	{
		ActionSendaMsg::Ptr actionSendaMsg = m_actionSendaMsg;
		m_actionSendaMsg.reset();
		if ( event.result == Failed )
		{
			if(actionSendaMsg.get()->icode != 432)
			{
				//Si pas Unable to Process
				vortex_channel_close(m_fr1000.m_channelPC2FR,NULL);
				m_fr1000.m_channelPC2FR = NULL;
				m_fr1000.usCountErrorSend++;
			}
			if(m_fr1000.usCountErrorSend >= Interface::global().defaultMaxError())
			{
				m_fr1000.DisConnect();
				return Failed;
			}
			if(m_fr1000.HaveMsgsToSend())
				m_fr1000.startTimerReSend(10*m_fr1000.m_timeout);
			else
			{
				vortex_channel_close(m_fr1000.m_channelPC2FR,NULL);
				m_fr1000.m_channelPC2FR = NULL;
			}
			return Failed;		
		}
		if(m_fr1000.HaveMsgsToSend())
		{
			m_actionSendaMsg.reset( new ActionSendaMsg( m_fr1000 ) );
			return startSubAction( castDevIOSharedPtr(m_actionSendaMsg) );	
		}
	}
	m_fr1000.startTimerLivePC2FR(10*m_fr1000.m_timeout);
	return Completed;
}

// class ActionCreateChannelIdentPC
ActionCreateChannelPC2FR::ActionCreateChannelPC2FR(DevIOFR1000 & fr1000)
	: ActionFr1000( fr1000 )
{
}
std::string ActionCreateChannelPC2FR::traceName() const
{
	return "Create Channel PC2FR for Fr1000";
}
ActionFr1000::Result ActionCreateChannelPC2FR::start()
{
	m_fr1000.CreateChannelPC2FR();
	return StillActive;
}
ActionFr1000::Result ActionCreateChannelPC2FR::processEvent(const EventOnChannelCreated & event)
{
	m_fr1000.m_channelPC2FR = event.channel;
	if (event.channel_num == -1) 
	{
		  DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n Fr1000(%d): Create Channel PC2FR have failed") 
                    % m_fr1000.m_numFR1000;
		  m_fr1000.setLastErrorMsg("Create Channel PC2FR have failed");
		  char          * msg;		
		  int             code;
		  while (vortex_connection_pop_channel_error (m_fr1000.connection, &code, &msg)) {
            // drop a error message
            DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n Fr1000(%d): Channel PC2FR  error was: code=%d, %s")% m_fr1000.m_numFR1000 % code % msg;
            // dealloc resources 
            axl_free (msg);
		  }
		  return Failed;
    }
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK,"\n Fr1000(%d): Create Channel PC2FR %d")% m_fr1000.m_numFR1000 % event.channel_num; 
	m_fr1000.startTimer(m_fr1000.m_timeout); 
	return StillActive;
}
ActionFr1000::Result ActionCreateChannelPC2FR::processEvent(const EventTimer & event)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK,"\n Fr1000(%d): create Channel PC2FR End TimeOut Receive") 
                    % m_fr1000.m_numFR1000;
	return Completed;
}
ActionFr1000::Result ActionCreateChannelPC2FR::processEvent(const EventReceived & event)
{
	ActionFr1000::Result ret;
	m_fr1000.stopTimer();
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK,"\n Fr1000(%d): create Channel PC2FR Receive %s")
                    % m_fr1000.m_numFR1000
					% (char *) vortex_frame_get_payload(event.frame);

	char * 	code=0;
	char * 	message=0;	 			
	if(vortex_frame_is_error_message(event.frame,&code,&message))
	{
		std::string error = std::string("create Channel PC2FR received error ");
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
// class ActionSendaMsg
ActionSendaMsg::ActionSendaMsg(DevIOFR1000 & fr1000)
	: ActionFr1000( fr1000 )
	, m_msg_no(0)
	, icode( 0 )
{

}
std::string ActionSendaMsg::traceName() const
{
	return "Sending Message for Fr1000";
}
ActionFr1000::Result ActionSendaMsg::start()
{
	if(m_fr1000.SendMsg(&m_msg_no))
	{
		m_fr1000.startTimer(m_fr1000.m_timeout);
		return StillActive;
	}
	else
	{
		m_fr1000.checkRetryLastMsg();
		return Failed;
	}
}
ActionFr1000::Result ActionSendaMsg::processEvent(const EventTimer & event)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW,"\n Fr1000(%d): PC2FR Message %d TimeOut Receive") 
                    % m_fr1000.m_numFR1000 % m_msg_no;

	std::ostringstream error;
	error << "Channel PC2FR TimeOut Receive for Message " << m_msg_no;
	m_fr1000.setLastErrorMsg((char * )error.str().c_str());
	vortex_connection_remove_channel(m_fr1000.connection,m_fr1000.m_channelPC2FR);
	vortex_channel_unref(m_fr1000.m_channelPC2FR);
	m_fr1000.m_channelPC2FR = NULL;
	m_fr1000.checkRetryLastMsg();
	return Failed;
}

ActionFr1000::Result ActionSendaMsg::processEvent(const EventReceived & event)
{
	ActionFr1000::Result ret;
	m_fr1000.stopTimer();
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK,"\n Fr1000(%d): Response Message %d PC2FR Receive %s")
                    % m_fr1000.m_numFR1000
					% vortex_frame_get_msgno(event.frame)
					% (char *) vortex_frame_get_payload(event.frame);

	if(m_msg_no != vortex_frame_get_msgno(event.frame))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW,"\n Fr1000(%d): Response Message %d expected %d")% m_fr1000.m_numFR1000
					% vortex_frame_get_msgno(event.frame)
					% m_msg_no;
		return StillActive;
	}
	char * 	code=0;
	char * 	message=0;	 			
	if(vortex_frame_is_error_message(event.frame,&code,&message))
	{
		ret = Completed;
		std::ostringstream error;
		error << "Channel PC2FR received for Message " << m_msg_no <<  " error " << code << ": " << message;
		m_fr1000.setLastErrorMsg((char *) error.str().c_str());
		icode = atoi(code);
		ret = Completed;
		switch(icode)
		{
			case 432:
				ret = Failed;
				m_fr1000.checkRetryLastMsg();
			break;
			case 501:
				m_fr1000.ackLastMsg(DEVIO_NO_OK); 
			break;
			case 531: 
				m_fr1000.ackLastMsg(DEVIO_NO_OK); 
			break;
			case 533:
				m_fr1000.ackLastMsg(DEVIO_NO_OK);
			break;
			case 541:
				m_fr1000.ackLastMsg(DEVIO_NO_OK); 
			break;
			default:
				m_fr1000.ackLastMsg(DEVIO_NO_OK);
			break;
		}	
	}
	else
	{
		m_fr1000.ackLastMsg(DEVIO_OK);
		ret = Completed;
	}

	if(code)
		axl_free(code);
	if(message)
		axl_free(message);
	vortex_frame_free(event.frame);
	return ret;	
}





}}
