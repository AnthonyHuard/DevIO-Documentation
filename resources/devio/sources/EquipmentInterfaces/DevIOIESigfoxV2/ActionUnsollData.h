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

#ifndef _sigfoxie_ActionUnsollData_h_
#define _sigfoxie_ActionUnsollData_h_

#include "Action.h"

namespace DevIO { namespace SigFoxIE
{
	class ActionUnsollData : public Action
	{
		public:
			ActionUnsollData(Equipment & equipment, int receptionNumber, json_spirit::mValue data, const std::string& model, bool Misc=false);

		protected:
			void TransformForDecoder(std::string device,std::string time,std::string data,std::string lqi,std::string seqNumber,double rssi,double snr, std::string ack, bool bMisc);

			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			int m_receptionNumber;
			bool m_Misc;
			json_spirit::mValue m_data;
			json_spirit::mArray m_dataArray;
			std::string m_model;
	};

} }

#endif