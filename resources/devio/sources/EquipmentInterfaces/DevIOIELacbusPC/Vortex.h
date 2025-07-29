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

#ifndef _LacbusPC_Vortex_H_
#define _LacbusPC_Vortex_H_

#include "EventManager.h"

namespace DevIO { namespace LacbusPCIE
{
	class DevIOFR1000;
	typedef DevIOSharedPtr<DevIOFR1000> PtrFR1000;

	class  DevIOVortex : public DevIONonCopiable
	{		
		public:
		static void	 frame_received_FR2PC_BACK (VortexChannel    * channel,
                     VortexConnection * connection,
                     VortexFrame      * frame,
					 axlPointer           user_data){
					 DevIOVortex * deviovortex = (DevIOVortex*)user_data ;
					 deviovortex->frame_received_FR2PC(channel,connection,frame,user_data);	
					 }
		static int      start_channel_FR2PC_BACK (int                channel_num, 
                        VortexConnection * connection, 
                        axlPointer           user_data){
					 DevIOVortex * deviovortex = (DevIOVortex*)user_data ;
					 return deviovortex->start_channel_FR2PC(channel_num,connection,user_data);	
					 }
		static int      close_channel_FR2PC_BACK (int                channel_num, 
                        VortexConnection * connection, 
                        axlPointer           user_data){
					 DevIOVortex * deviovortex = (DevIOVortex*)user_data ;
					 return deviovortex->close_channel_FR2PC(channel_num,connection,user_data);	
					 }

		typedef std::map<int,PtrFR1000>	FR1000S;
		typedef FR1000S::iterator itFr1000;		
		volatile EventManager eventManagerVortex;
		bool init();
		void ackRequest(DevIOAutoRequest<DEVIO_SRV_READWRITE> pReadWriteRequest,USHORT Quality);
		void ackRequestEq(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> pConnectRequest,USHORT Quality);
		~DevIOVortex();
		VortexCtx * my_ctx;
		DevIOFR1000 * findFR1000(int num);
		void        eraseFR1000(int num);
		DevIOFR1000 * addFR1000(int num,std::string IP,std::string Port,std::string PC,DWORD	timeout);       
		private: 
		int getNumFR1000(VortexConnection * connection);
		FR1000S FR1000s;
		void	 frame_received_FR2PC (VortexChannel    * channel,
                     VortexConnection * connection,
                     VortexFrame      * frame,
                     axlPointer           user_data);
		int      start_channel_FR2PC (int                channel_num, 
                        VortexConnection * connection, 
                        axlPointer           user_data);
		int      close_channel_FR2PC (int                channel_num, 
                        VortexConnection * connection, 
                        axlPointer           user_data);
	};
	typedef DevIOSharedPtr<DevIOVortex> ptrVortex;


}}
#endif