//-----------------------------------------------------------------------------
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
//-----------------------------------------------------------------------------

#ifndef _sql_actionreadwritedata_h_
#define _sql_actionreadwritedata_h_

#include "Action.h"
#include "DevIoKitAutoRequest.h"
#include "ActionDiscovery.h"

namespace DevIO { namespace IESQL
{

	class ActionReadWriteData : public Action
	{
		protected:
			ActionReadWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

			virtual void	clean();
			virtual bool	setup();
			virtual void	setAllDataState( USHORT usState );

			bool getIdAndColumnName(std::string address, std::string &id, std::string &ColumnName);
			std::string devioToSqlDate(_DEVIO_TIME timestamp);

			DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;
	};

} }

#endif
