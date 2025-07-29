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
#include <Mstcpip.h> // for KEEP ALIVE SETUP
#include "Vortex.h" 
#include "FR1000.h" 
#include "Interface.h"



namespace DevIO { namespace LacbusPCIE {



typedef void (DevIOFR1000::*StartNextAction)();

template<class Event>
void processEventForFr1000(const Event & event, DevIOFR1000 & fr1000, DevIOFR1000::ActionQueue & m_actions, StartNextAction startNextAction)
{
	// Remarque: m_actions et startNextAction sont transmis en arguments pour passer outre leur déclaration private dans Equipment.

	if ( m_actions.empty() )
	{
		// Reception d'un évenement inattendu
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Unexpected event for Fr1000(%d)") % fr1000.m_numFR1000;
		return;
	}

	try
	{
		// Poursuivre la 1ere action de la file
		ActionFr1000::Result result = m_actions.front()->processEventBySubAction( event );
		if ( result == ActionFr1000::StillActive )
		{
			// L'action se poursuivra à la réception du prochain évenement
			return;
		}

		m_actions.front()->traceEnd( result );
	}
	catch ( Error & e )
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Error while processing event for Fr1000(%d)\n %s")
			% fr1000.m_numFR1000
			% e;

		// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
		m_actions.front()->cleanSubAction();
	}

	// L'action est terminée. Dépiler l'action.
	m_actions.pop();

	// Commencer l'action suivante
	(fr1000.*startNextAction)();
}

DevIOFR1000::DevIOFR1000(DevIOVortex * lswVortex,int num,std::string ip,std::string port,std::string PC,DWORD timeout)
	: m_vortex( lswVortex )
	, m_numFR1000( num )
	, m_ip( ip )
	, m_port( port )
	, m_PC(PC)
	, m_channelIdentPC(NULL)
	, m_channelPC2FR(NULL)
	, connection(NULL)
	, usCountErrorSend(0)
	, m_connect(false)
	, m_usCountTimeout(0)
	, m_timeout(timeout)
{	
	m_timer.setCallBack(this, &DevIOFR1000::timerTimeout);
	m_timerReconnect.setCallBack(this, &DevIOFR1000::timerReConnect);
	m_timerReSend.setCallBack(this, &DevIOFR1000::timerReSend);
	m_timerLivePC2FR.setCallBack(this, &DevIOFR1000::timerLivePC2FR);
}

DevIOFR1000::~DevIOFR1000()
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n ~FR1000(num=%d @%s:%s PC=%s)") % m_numFR1000 % m_ip.c_str() % m_port.c_str() % m_PC.c_str();
	stopTimerReConnect();
	vortex_connection_remove_on_close_full(connection,this->VortexConnectionOnCloseFull_BACK,this);

	DisConnect();
	/*while(connected())
	{
		Sleep(100);
	}*/
	while ( !m_actions.empty() )
	{
		m_actions.front()->cleanSubAction();
		m_actions.pop();
	}
	while(lacbusPCMsgs.size())
	{
		Msg msg = lacbusPCMsgs.front();
		if(!msg.bCnxRequest)
			m_vortex->ackRequest(msg.pReadWriteRequest,DEVIO_NO_OK); 
		else
			m_vortex->ackRequestEq(msg.pConnectRequest, DEVIO_EQUIPMENT_DISCONNECTION);
		lacbusPCMsgs.pop_front();
	}
}

void DevIOFR1000::startTimer(unsigned long delay)
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_BLACK, "\n Waiting %d ms in Fr1000(%s)")
		% delay
		% m_numFR1000;

	m_timer.start(delay);
}

void DevIOFR1000::stopTimer()
{
	m_timer.stop();
}

void DevIOFR1000::startTimerReConnect(unsigned long delay)
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_BLACK, "\n Waiting %d ms for Reconnect Fr1000(%s)")
		% delay
		% m_numFR1000;

	m_timerReconnect.start(delay);
}

void DevIOFR1000::stopTimerReConnect()
{
	m_timerReconnect.stop();
}

void DevIOFR1000::startTimerReSend(unsigned long delay)
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_BLACK, "\n Waiting %d ms for Retry Sending for Fr1000(%s)")
		% delay
		% m_numFR1000;

	m_timerReSend.start(delay);
}

void DevIOFR1000::stopTimerReSend()
{
	m_timerReSend.stop();
}

void DevIOFR1000::startTimerLivePC2FR(unsigned long delay)
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_BLACK, "\n Waiting %d ms for close channel PC2FR Fr1000(%s)")
		% delay
		% m_numFR1000;

	m_timerLivePC2FR.start(delay);
}

void DevIOFR1000::stopTimerLivePC2FR()
{
	m_timerLivePC2FR.stop();
}

void DevIOFR1000::timerTimeout(const DevIOTimerEvent & event)
{
	Interface::global().GLswVortex.get()->eventManagerVortex.pushEvent(
		new EventTimer( m_numFR1000, event )
		);
}

void DevIOFR1000::timerReConnect(const DevIOTimerEvent & event)
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n Timer Retry Connect occured for FR1000(num=%d @%s:%s PC=%s)") % m_numFR1000 % m_ip.c_str() % m_port.c_str() % m_PC.c_str();
	Interface::global().GLswVortex.get()->eventManagerVortex.pushEvent(
		new EventConnect( m_numFR1000 )
		);
}
void DevIOFR1000::timerReSend(const DevIOTimerEvent & event)
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n Timer Retry Send occured for FR1000(num=%d @%s:%s PC=%s)") % m_numFR1000 % m_ip.c_str() % m_port.c_str() % m_PC.c_str();
	Interface::global().GLswVortex.get()->eventManagerVortex.pushEvent(
		new EventSendMsgs( m_numFR1000 )
		);
}
void DevIOFR1000::timerLivePC2FR(const DevIOTimerEvent & event)
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n Timer Live channel PC2FR occured for FR1000(num=%d @%s:%s PC=%s)") % m_numFR1000 % m_ip.c_str() % m_port.c_str() % m_PC.c_str();
	Interface::global().GLswVortex.get()->eventManagerVortex.pushEvent(
		new EventCloseChannelPC2FR( m_numFR1000 )
		);
}

void DevIOFR1000::startNextAction()
{
	while ( !m_actions.empty() )
	{
		try
		{
			// Démarrer la 1ere action de la file
			ActionFr1000::Result result = m_actions.front()->doStart();
			if ( result == ActionFr1000::StillActive )
			{
				// L'action se poursuivra à la réception du prochain évenement
				return;
			}

			m_actions.front()->traceEnd( result );
		}
		catch ( Error & e )
		{
			DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Error while processing event for Fr1000(%d)\n %s")
				% m_numFR1000
				% e;

			// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
			m_actions.front()->cleanSubAction();
		}

		// L'action est terminée. Dépiler l'action, avant de commencer l'action suivante.
		m_actions.pop();
	}
}

void DevIOFR1000::startAction(ActionFr1000 * pAction)
{
	ActionFr1000::Ptr action(pAction);

	// Empiler l'action
	m_actions.push( action );

	if ( m_actions.size() == 1 )
	{
		// S'il n'y avait pas d'action en cours,
		// commencer l'action que l'on vient d'ajouter
		startNextAction();
	}
}

void DevIOFR1000::processEvent(const EventTimer & event)
{
	if ( !event.isGeneratedBy( m_timer ) ) return;
	processEventForFr1000( event, *this, m_actions, &DevIOFR1000::startNextAction );
}

void DevIOFR1000::processEvent(const EventOnConnected & event)
{
	processEventForFr1000( event, *this, m_actions, &DevIOFR1000::startNextAction );
}
void DevIOFR1000::processEvent(const EventOnChannelCreated & event)
{
	processEventForFr1000( event, *this, m_actions, &DevIOFR1000::startNextAction );
}
void DevIOFR1000::processEvent(const EventReceived & event)
{
	processEventForFr1000( event, *this, m_actions, &DevIOFR1000::startNextAction );
}


void DevIOFR1000::Connect()
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n Try Connect FR1000(num=%d @%s:%s PC=%s)")% m_numFR1000 % m_ip.c_str() % m_port.c_str() % m_PC.c_str();
	
	vortex_connection_timeout(m_vortex->my_ctx,1000*m_timeout);
	vortex_connection_connect_timeout(m_vortex->my_ctx,5000*m_timeout);
	// connect to remote vortex listener
	connection = vortex_connection_new(m_vortex->my_ctx,m_ip.c_str(),m_port.c_str(), 
                                         // provide an on_connected_handler 
                                         on_connectedBack, this);
	
}
bool DevIOFR1000::checkProfiles()
{
	bool profileIDENTPC=false;
	bool profilePC2FR=false;
	 
	 
	axlList * profiles = NULL;
	int      iterator = 0;			
	// get a list of profiles supported
	profiles = vortex_connection_get_remote_profiles(connection);
	DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n ... %d remotes profiles for this connection")% axl_list_length(profiles);
	// for each item do
	while (iterator < axl_list_length (profiles)) {
		// show a message 
		std::string Profile =  std::string((char *)axl_list_get_nth(profiles, iterator));
		DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n Profile %d is:%s\n")% iterator %  Profile.c_str();
		// update iterator 
		if(strstr( Profile.c_str(),"http://sofrel.com/Lacbus-PC/IDENTPC"))
			profileIDENTPC = true;
		else if(strstr( Profile.c_str(),"http://sofrel.com/Lacbus-PC/PC2FR"))
			profilePC2FR = true;				
		iterator++;
	}
	axl_list_free (profiles);
	if(profileIDENTPC && profilePC2FR)
	{
		return true;
	}
	else
	{
		return false;
	}
}

void DevIOFR1000::CreateChannelIdentPC()
{
	 m_channelIdentPC = vortex_channel_new_full(connection, 0,
									  "FR1000",
									  "http://sofrel.com/Lacbus-PC/IDENTPC",
									  VortexEncoding::EncodingUnknown,
									  m_PC.c_str(),
									  strlen(m_PC.c_str()),
                                      // no close handling 
                                      NULL, NULL,
                                      // frame receive async
                                      // handling 
                                      receivedBack,this,
                                      // async channel creation 
									  on_channel_createdBack, this);
	 
}
void DevIOFR1000::CreateChannelPC2FR()
{
	 m_channelPC2FR = vortex_channel_new(connection, 0,
									  "http://sofrel.com/Lacbus-PC/PC2FR",
                                      // no close handling 
                                      NULL, NULL,
                                      // frame receive async
                                      // handling 
                                      receivedBack,this,
                                      // async channel creation 
									  on_channel_createdBack, this);
	 
}

void DevIOFR1000::on_connected(VortexConnection *connection, axlPointer user_data)
{
	Interface::global().GLswVortex.get()->eventManagerVortex.pushEvent(new EventOnConnected(this->m_numFR1000, connection));
}
void DevIOFR1000::on_channel_created(int channel_num, VortexChannel *channel, VortexConnection *connection, axlPointer user_data)
{
	Interface::global().GLswVortex.get()->eventManagerVortex.pushEvent(new EventOnChannelCreated(this->m_numFR1000, channel_num, channel));
}
void DevIOFR1000::received(VortexChannel *channel, VortexConnection *connection, VortexFrame *frame, axlPointer user_data)
{
	Interface::global().GLswVortex.get()->eventManagerVortex.pushEvent(new EventReceived(this->m_numFR1000, channel, connection, frame));
}
void DevIOFR1000::on_closed(int channel_num, axl_bool was_closed, const char *code, const char *msg)
{
	if(was_closed)
		DevIO::kit::ScreenMsg( DEVIO_SCR_BLACK, "\n Channel %d is Closed") % channel_num;
	else
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Channel %d is not Closed code:%s Msg:%s") % channel_num % code % msg;
}
void DevIOFR1000::setConnected(bool bConnect)
{
	if(bConnect != m_connect)
	{
		DevIOReqUnsollicitedCall(
						(PSZ) Interface::global().serverName().c_str(),
						bConnect? DEVIO_RID_UNSOLLICITED_CONNECTION : DEVIO_RID_UNSOLLICITED_DISCONNECTION,
						"",
						"",
						"0",
						""
						);
	}
	if(bConnect == true)
	{
		m_connect = true;
		usCountErrorSend = 0;
	}
	else
	{
		m_connect = false;
	}
	
}
void DevIOFR1000::setLastErrorMsg(char * msg)
{
	std::ostringstream error;
	SYSTEMTIME s_now;
	GetLocalTime(&s_now);
	error << std::setw(2) << std::setfill('0') << (USHORT) s_now.wHour << ":"
		<< std::setw(2) << std::setfill('0') << (USHORT)s_now.wMinute<< ":"
		<< std::setw(2) << std::setfill('0') << (USHORT)s_now.wSecond << ":"
		<< std::setw(3) << std::setfill('0') << (USHORT) s_now.wMilliseconds << " " <<  msg; 

	//pServer->eventManagerServer.pushEvent(new EventFr1000LastErrorMsg( InfosId( (DWORD)0,(DWORD)m_numFR1000,InfosId::STATE_FR, DecodeTools::getProtocole(InfosId::TEQUI::FR1000)), error.str() )  );
}

void DevIOFR1000::KeepAliveFR1000()
{
	VORTEX_SOCKET sock;
	// Installation d'un "keep-alive" TCP
	sock = vortex_connection_get_socket(connection);

	  // Paramètrage du keep-alive :
	// Envoi d'une 'sonde' après 15 secondes d'inactivité
	// Répetition toutes les 5 secondes
	// Attente de 3 essais avant de considérer la liaison comme coupée
	tcp_keepalive StrKeepAlive;

	StrKeepAlive.onoff = TRUE;
	StrKeepAlive.keepaliveinterval = 2000;
	StrKeepAlive.keepalivetime = 10000;

	DWORD         dwBytesRet=0;

	if(WSAIoctl(sock,              
	  SIO_KEEPALIVE_VALS,                  // dwIoControlCode
	  (LPVOID) &StrKeepAlive,    // pointer to tcp_keepalive struct 
	  (DWORD) sizeof(StrKeepAlive),      // length of input buffer 
	  NULL,         // output buffer
	  0,       // size of output buffer
	  &dwBytesRet,    // number of bytes returned
	  NULL,   // OVERLAPPED structure
	  NULL )== SOCKET_ERROR)
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_YELLOW,"\n WSAIotcl(SIO_KEEPALIVE_VALS) return %d  for FR1000(num=%d @%s:%s PC=%s)")   
			 % WSAGetLastError() % m_numFR1000 % m_ip.c_str() % m_port.c_str() % m_PC.c_str();  
	}
	else
		DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n WSAIotcl(SIO_KEEPALIVE_VALS) SUCCES for FR1000(num=%d @%s:%s PC=%s)")   
			 % m_numFR1000 % m_ip.c_str() % m_port.c_str() % m_PC.c_str();   

}
void DevIOFR1000::VortexConnectionOnCloseFull(VortexConnection *connection, axlPointer data)
{

	
	DevIO::kit::ScreenMsg(Interface::global().Stopped() ? DEVIO_SCR_YELLOW : DEVIO_SCR_GREEN ,"\n Shutdown of connection of FR1000(num=%d @%s:%s PC=%s)")   
			 % m_numFR1000 % m_ip.c_str() % m_port.c_str() % m_PC.c_str();
	if(!Interface::global().Stopped())
		Interface::global().GLswVortex.get()->eventManagerVortex.pushEvent(new EventShutDown(this->m_numFR1000));
}


void DevIOFR1000::DisConnect()
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n START DisConnect FR1000(num=%d @%s:%s PC=%s)")% m_numFR1000 % m_ip.c_str() % m_port.c_str() % m_PC.c_str();
	if(vortex_channel_is_opened(m_channelPC2FR))
	{
		if( vortex_channel_close(m_channelPC2FR,NULL))
		{
			m_channelPC2FR = NULL;
			DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n close channel PC2FR FR1000(num=%d @%s:%s PC=%s)")% m_numFR1000 % m_ip.c_str() % m_port.c_str() % m_PC.c_str();
		}
		else
			DevIO::kit::ScreenMsg( DEVIO_SCR_YELLOW,"\n Error close channel PC2FR FR1000(num=%d @%s:%s PC=%s)")% m_numFR1000 % m_ip.c_str() % m_port.c_str() % m_PC.c_str();			
	}
	else
		DevIO::kit::ScreenMsg( DEVIO_SCR_YELLOW,"\n channel PC2FR is not opened FR1000(num=%d @%s:%s PC=%s)")% m_numFR1000 % m_ip.c_str() % m_port.c_str() % m_PC.c_str();
		
	if(m_channelIdentPC != NULL)
	{
		if( vortex_channel_close(m_channelIdentPC,NULL))
		{
			m_channelIdentPC = NULL;
			DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n close channel IDENTPC FR1000(num=%d @%s:%s PC=%s)")% m_numFR1000 % m_ip.c_str() % m_port.c_str() % m_PC.c_str();
		}
		else
			DevIO::kit::ScreenMsg( DEVIO_SCR_YELLOW,"\n Error close channel IDENTPC FR1000(num=%d @%s:%s PC=%s)")% m_numFR1000 % m_ip.c_str() % m_port.c_str() % m_PC.c_str();			
	}
	else
		DevIO::kit::ScreenMsg( DEVIO_SCR_YELLOW,"\n channel IDENTPC don't exist FR1000(num=%d @%s:%s PC=%s)")% m_numFR1000 % m_ip.c_str() % m_port.c_str() % m_PC.c_str();

	if(vortex_connection_close(connection))
		DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n close connection FR1000(num=%d @%s:%s PC=%s)")% m_numFR1000 % m_ip.c_str() % m_port.c_str() % m_PC.c_str();
	else
		DevIO::kit::ScreenMsg( DEVIO_SCR_YELLOW,"\n Error close connection FR1000(num=%d @%s:%s PC=%s)")% m_numFR1000 % m_ip.c_str() % m_port.c_str() % m_PC.c_str();
}

void  DevIOFR1000::PushLacbusPCMsg(PtrLacbusPCMsg msg,DevIOAutoRequest<DEVIO_SRV_READWRITE> aReadWriteRequest)
{
	lacbusPCMsgs.push_back(Msg(msg,aReadWriteRequest));
}
void  DevIOFR1000::PushLacbusPCMsgEqCNX(PtrLacbusPCMsg msg,DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> aConnectRequest)
{
	lacbusPCMsgs.push_back(Msg(msg,aConnectRequest));
}

void DevIOFR1000::ackLastMsg(USHORT Quality)
{
	Msg msg = lacbusPCMsgs.front();
	LacbusPCMsg *lacbusPCMsg = msg.pLacbusPCMsg.get();
	if(!msg.bCnxRequest)
		m_vortex->ackRequest(msg.pReadWriteRequest,Quality);
	else
	{
		if(Quality == DEVIO_OK)
			m_vortex->ackRequestEq(msg.pConnectRequest, DEVIO_EQUIPMENT_CONNECTION);
		else
			m_vortex->ackRequestEq(msg.pConnectRequest, DEVIO_EQUIPMENT_DISCONNECTION);
	}
	lacbusPCMsgs.pop_front();
}

void DevIOFR1000::checkRetryLastMsg()
{
	Msg msg = lacbusPCMsgs.front();
	LacbusPCMsg *lacbusPCMsg = msg.pLacbusPCMsg.get();
	msg.usCountError++;
	std::ostringstream oss;
	for(int i=0 ; i < lacbusPCMsg->payloadsize();i++)
	{
		BYTE b = (lacbusPCMsg->payload())[i];
		oss << std::hex << std::setw(2) << std::setfill( '0' ) << (USHORT) b;
	}
	if(msg.usCountError < Interface::global().defaultMaxTentatives() )
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_YELLOW, "\n FR1000(%d): Error (%d/%d) for send Msg: %s")% m_numFR1000 % msg.usCountError % (Interface::global().defaultMaxRetry()*2) % oss.str();
		lacbusPCMsgs.pop_front();
		lacbusPCMsgs.push_front(msg); //on remet à jour le compteur d'Error
	}
	else
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n FR1000(%d): Error (%d/%d) Abort Msg: %s")% m_numFR1000 % msg.usCountError % (Interface::global().defaultMaxRetry()*2) % oss.str();
		if(!msg.bCnxRequest)
			m_vortex->ackRequest(msg.pReadWriteRequest,DEVIO_NO_OK);
		else
			m_vortex->ackRequestEq(msg.pConnectRequest, DEVIO_EQUIPMENT_DISCONNECTION);
		lacbusPCMsgs.pop_front();
	}
}

bool DevIOFR1000::SendMsg(int * msg_no)
{
	
	Msg msg = lacbusPCMsgs.front();
	LacbusPCMsg *lacbusPCMsg = msg.pLacbusPCMsg.get();

	if(vortex_channel_send_msg(this->m_channelPC2FR,lacbusPCMsg->payload(),lacbusPCMsg->payloadsize(),msg_no))
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n FR1000(%d)PC2FR: %s")% m_numFR1000 % lacbusPCMsg->TraceHeaderAndDataZone().c_str();
		return true;
	}
	else
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED,"\n FR1000(num=%d @%s:%s PC=%s)PC2FR -> Unable to send message")% m_numFR1000 % m_ip.c_str() % m_port.c_str() % m_PC.c_str() ;
		return false;
	}
}

} }
