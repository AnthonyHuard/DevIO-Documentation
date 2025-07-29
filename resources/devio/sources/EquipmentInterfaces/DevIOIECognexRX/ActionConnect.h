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

#ifndef _cognex_ActionConnect_h_
#define _cognex_ActionConnect_h_

#include "Action.h"

#include <DevIoKitAutoRequest.h>

#include <boost/shared_array.hpp>

namespace DevIO { namespace CognexIE
{
	class ActionReadOneData;
	class ActionWriteDateTime;
	class ActionWriteButton;

	class ActionConnect : public Action
	{
		public:
			ActionConnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);

		protected:

			enum { SerialNumber, TaskFlags, VersionNumber, NumberOfObjects };

			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();

			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;

	};

} }

#endif
