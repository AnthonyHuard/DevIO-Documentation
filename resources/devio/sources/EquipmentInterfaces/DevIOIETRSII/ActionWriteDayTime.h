//----------------------------------------------------------------------------+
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
//----------------------------------------------------------------------------+

#ifndef _trsiiie_ActionWriteDayTime_h_
#define _trsiiie_ActionWriteDayTime_h_

#include "Action.h"

namespace DevIO { namespace TrsIIIE
{
	class ActionWriteDayTime : public Action
	{
		public:
			ActionWriteDayTime(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_TIME> readWriteRequest);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);
			void setState(USHORT usState);

		private:
			DevIOAutoRequest<DEVIO_SRV_TIME> m_readWriteRequest;
			std::string m_date;
			std::string m_time;
			bool		m_firstPass;
	};

} }

#endif //
