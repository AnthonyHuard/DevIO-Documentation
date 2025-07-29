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

#ifndef _opcclient_actionconnect_h_
#define _opcclient_actionconnect_h_

#include "Action.h"
#include "interface.h"
#include "DevIoKitAutoRequest.h"
#include "EventTimerEquipment.h"

#define TIME_CONNECT 1000

namespace DevIO { namespace IEOpcClient
{
	class ActionConnect : public Action
	{
		public:
			ActionConnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);

			bool	parseEquipment();
			bool	parseEquipment(StringList &vBranch, SOCmnPointer<SOCltBrowseObject> &pBrowser, int index);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();

			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;
	};

} }

#endif