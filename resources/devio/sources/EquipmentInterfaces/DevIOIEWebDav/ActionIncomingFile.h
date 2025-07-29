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

#ifndef _IEWdav_ActionIncomingFile_h_
#define _IEWdav_ActionIncomingFile_h_

#include "Action.h"

#include <DevIoKitAutoRequest.h>


namespace DevIO { namespace IEWdav
{
	class ActionReadOneData;

	class ActionIncomingFile : public Action
	{
		public:
			ActionIncomingFile(Equipment & equipment,std::string sdata);
			std::string m_data;
			
		protected:
			std::string eqName, flName;
			virtual std::string traceName() const;
			virtual Result start();
			virtual void clean();
			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;

	};

} }

#endif
