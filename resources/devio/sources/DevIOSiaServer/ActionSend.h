//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2022					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _mopcs_actionsend_h_
#define _mopcs_actionsend_h_

#include "Action.h"
#include "ActionTimer.h"
#include "EventAcknowledgement.h"

namespace DevIO { namespace SiaServer {

	class ActionSend : public Action
	{
		public:
			ActionSend(const std::string& frame, FrameInfo& frameInfo);

		protected:
			virtual Result start();
			virtual Result processEvent(const EventAcknowledgement & evt);
			virtual Result processEvent(const EventTimer & evt);

		private:
			Result checkACK(const std::string& ackFrame, bool fromBackup);
			bool ckeckCRC(const std::string& crc, const std::string& frame_crc);

			std::string m_frame;
			int m_retry;
			FrameInfo m_frameInfo;
	};
}}
#endif


