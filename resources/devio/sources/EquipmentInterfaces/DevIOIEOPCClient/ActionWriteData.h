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

#ifndef _opcclient_actionwritedata_h_
#define _opcclient_actionwritedata_h_

#include "ActionReadWriteData.h"
#include "Interface.h"
#include <vector>

namespace DevIO { namespace IEOpcClient
{
	class ActionWriteData : public ActionReadWriteData
	{
		public:
			ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);
			

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual VOID setWriteValue(std::string &groupName);

		private:
			
			int m_index;
			ULONG m_updateRate;
	};

} }

#endif //
