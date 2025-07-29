//----------------------------------------------------------------------------+
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2015					  |
//                           All Rights Reserved                              |
//                                                                            |
//----------------------------------------------------------------------------+

#ifndef _sql_actionreaddata_h_
#define _sql_actionreaddata_h_

#include "ActionReadWriteData.h"
#include "Interface.h"
#include <vector>

namespace DevIO { namespace IESQL
{
	class ActionReadData : public ActionReadWriteData
	{
		public:
			ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

			void setData(std::vector<Box> &vBox);

		protected:
			virtual std::string traceName() const;
			virtual Result start();

		private:
			
			int m_index;
			ULONG m_updateRate;
	};

} }

#endif 
