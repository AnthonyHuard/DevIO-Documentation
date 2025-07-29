//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _sigfoxie_ActionAcknowledgeUnsollData_h_
#define _sigfoxie_ActionAcknowledgeUnsollData_h_

#include "Action.h"

namespace DevIO { namespace SigFoxIE
{
	class ActionAcknowledgeUnsollData : public Action
	{
		public:
			ActionAcknowledgeUnsollData(Equipment & equipment,int receptionNumber,json_spirit::mValue data,bool Misc=false);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			int m_receptionNumber;
			bool m_Misc;
			json_spirit::mValue m_data;
			std::string device;
			std::string deviceType;
			std::string time;
			std::string downlinkAck;
			std::string downlinkOverusage;
			std::string infoCode;
			std::string infoMessage;
			std::string snr;
			std::string rssi;
			void SendUnsollData();
	};

} }

#endif