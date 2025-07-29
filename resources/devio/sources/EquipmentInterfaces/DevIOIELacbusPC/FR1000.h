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

#ifndef _LacbusPC_FR1000_H_
#define _LacbusPC_FR1000_H_

#include <string>
#include "LacbusPCMsg.h"
#include "EventVortex.h"
#include "ActionFr1000.h"


namespace DevIO { namespace LacbusPCIE
{

	class ActionFr1000;
	class DevIOVortex;
	typedef DevIOSharedPtr<LacbusPCMsg> PtrLacbusPCMsg;
	class  Msg
	{
		public:
		Msg(PtrLacbusPCMsg amsg,DevIOAutoRequest<DEVIO_SRV_READWRITE> aReadWriteRequest)
			: pLacbusPCMsg(amsg)
			,pReadWriteRequest(aReadWriteRequest)
			,pConnectRequest(NULL)
			,usCountError(0)
			,bCnxRequest(false){}
		Msg(PtrLacbusPCMsg amsg,DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> aConnectRequest)
			: pLacbusPCMsg(amsg)
			,pReadWriteRequest(NULL)
			,pConnectRequest(aConnectRequest)
			,usCountError(0)
			,bCnxRequest(true){}
		PtrLacbusPCMsg pLacbusPCMsg;
		DevIOAutoRequest<DEVIO_SRV_READWRITE> pReadWriteRequest; 
		DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> pConnectRequest;
		USHORT usCountError;
		bool bCnxRequest;
	};
	class  DevIOFR1000 : public DevIONonCopiable
	{
		public:

			static  void on_connectedBack(VortexConnection *connection, axlPointer user_data){
				DevIOFR1000 * devioFr1000 = (DevIOFR1000*)user_data ;
				devioFr1000->on_connected(connection, user_data);	
			}
			static void receivedBack(VortexChannel *channel, VortexConnection *connection, VortexFrame *frame, axlPointer user_data){
				DevIOFR1000 * devioFr1000 = (DevIOFR1000*)user_data ;
				devioFr1000->received(channel, connection, frame, user_data);
			}
			static void on_channel_createdBack(int channel_num, VortexChannel *channel, VortexConnection *connection, axlPointer user_data){
				DevIOFR1000 * devioFr1000 = (DevIOFR1000*)user_data ;
				devioFr1000->on_channel_created(channel_num, channel, connection, user_data);
			}
			static void VortexConnectionOnCloseFull_BACK(VortexConnection *connection, axlPointer data){
				DevIOFR1000* Fr1000 = (DevIOFR1000*) data;
				Fr1000->VortexConnectionOnCloseFull(connection,data);
			}
			static void on_closed(int channel_num, axl_bool was_closed, const char *code, const char *msg);
	 
			typedef std::queue<ActionFr1000::Ptr> ActionQueue;
			typedef DevIOSharedPtr<LacbusPCMsg> PtrLacbusPCMsg;
			DevIOFR1000(DevIOVortex * devioVortex,int num,std::string ip,std::string port,std::string PC,DWORD	timeout);
			~DevIOFR1000();
			VortexConnection * connection;
			std::string LastErrorConnection;
			VortexChannel    * m_channelIdentPC;
			VortexChannel    * m_channelPC2FR;
			USHORT	usCountErrorSend;
			void Connect();
			void KeepAliveFR1000();
			bool checkProfiles();
			void CreateChannelIdentPC();
			void CreateChannelPC2FR();
			bool SendMsg(int * msg_no);
			void checkRetryLastMsg();
			void ackLastMsg(USHORT Quality);
			void DisConnect();	
			bool connected(){return m_connect;}
			void setConnected(bool bConnect);
			void setLastErrorMsg(char * msg);
			int  HaveMsgsToSend(){ return lacbusPCMsgs.size();}
			void PushLacbusPCMsg(PtrLacbusPCMsg Msg,DevIOAutoRequest<DEVIO_SRV_READWRITE> aReadWriteRequest);
			void PushLacbusPCMsgEqCNX(PtrLacbusPCMsg Msg,DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> aConnectRequest);
			int m_numFR1000;
			void startAction(ActionFr1000 * pAction);
			DWORD m_timeout;
			void startTimer(unsigned long delay);
			void stopTimer();
			void startTimerReConnect(unsigned long delay);
			void stopTimerReConnect();
			void startTimerReSend(unsigned long delay);
			void stopTimerReSend();
			void startTimerLivePC2FR(unsigned long delay);
			void stopTimerLivePC2FR();
			void processEvent(const EventTimer & event);
			void processEvent(const EventOnConnected & event);
			void processEvent(const EventOnChannelCreated & event);
			void processEvent(const EventReceived & event);
			
		private:
			void on_connected(VortexConnection *connection, axlPointer user_data);
			void VortexConnectionOnCloseFull(VortexConnection *connection, axlPointer data);
			void received(VortexChannel *channel, VortexConnection *connection, VortexFrame *frame, axlPointer user_data);
			void on_channel_created(int channel_num, VortexChannel *channel, VortexConnection *connection, axlPointer user_data);

			void startNextAction();
			void timerTimeout(const DevIOTimerEvent & event);
			void timerReConnect(const DevIOTimerEvent & event);
			void timerReSend(const DevIOTimerEvent & event);
			void timerLivePC2FR(const DevIOTimerEvent & event);
			DevIOVortex * m_vortex;
			std::string m_ip;
			std::string m_port;
			std::string m_PC;
			
			
			std::deque<Msg> lacbusPCMsgs;	
			bool m_connect;
			USHORT m_usCountTimeout;
			void Shutdown();
			
			DevIOTimer m_timer;
			DevIOTimer m_timerReconnect;
			DevIOTimer m_timerReSend;
			DevIOTimer m_timerLivePC2FR;
			ActionQueue m_actions;
			
	};


}}
#endif