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

#ifndef _null_ActionReadData_h_
#define _null_ActionReadData_h_

#include "ActionReadWriteData.h"


namespace DevIO { namespace IENull
{
	class ActionReadData : public ActionReadWriteData
	{
		public:
			ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);
			static void SimulAutoEvolution(USHORT usDevIOObjectType, _DEVIO_VALUE& psValue, PUCHAR pucParameters);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventTimerEquipment & event);
		private:
			
			int m_index;
			bool m_firstPass;
	};

} }

#endif //
