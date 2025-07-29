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
#ifndef _Event_Vortex_h
#define _Event_Vortex_h

#include "Event.h"

namespace DevIO { namespace LacbusPCIE
{

class EventConnectFull : public Event
{
	public:
		EventConnectFull(int aFR1000,std::string aIP,std::string aPort,std::string aPC, DWORD timeOut);
	protected:
		virtual void process();
		int m_FR1000;
		std::string m_IP;
		std::string m_Port;
		std::string m_PC;
		DWORD		m_timeout;
};

class EventConnect : public EventConnectFull
{
	public:
		EventConnect(int aFR1000);
	
};

class EventDisconnect : public Event
{
	public:
		EventDisconnect(int aFR1000);
	protected:
		virtual void process();
		int m_FR1000;
};

class EventSendMsgs : public Event
{
	public:
		EventSendMsgs(int aFR1000);
	protected:
		virtual void process();
		int m_FR1000;
};

class EventTimer : public Event, public DevIOTimerEvent
{
		public:
			EventTimer(
				const int numFR1000,
				const DevIOTimerEvent & timerEvent);

			const int m_numFR1000 ;

		protected:
			virtual void process();
};

class EventOnConnected : public Event
{
	public:
		EventOnConnected(int aFR1000,VortexConnection *aconnection);
		VortexConnection *connection;
	protected:
		virtual void process();
		int m_FR1000;
		
};
class EventOnChannelCreated : public Event
{
	public:
		EventOnChannelCreated(int aFR1000,int achannel_num, VortexChannel *achannel);
		int channel_num;
		VortexChannel *channel;
	protected:
		virtual void process();
		int m_FR1000;
		
};

class EventReceived : public Event
{
	public:
		EventReceived(int aFR1000, VortexChannel *achannel, VortexConnection *aconnection, VortexFrame *aframe);
		VortexChannel *channel;
		VortexConnection *connection;
		VortexFrame *frame;
	protected:
		virtual void process();
		virtual void clean();
		int m_FR1000;
		
};

class EventShutDown : public Event
{
	public:
		EventShutDown(int aFR1000);
	protected:
		virtual void process();
		int m_FR1000;
		
};
class EventCloseChannelPC2FR : public Event
{
	public:
		EventCloseChannelPC2FR(int aFR1000);
	protected:
		virtual void process();
		int m_FR1000;
		
};



} }

#endif