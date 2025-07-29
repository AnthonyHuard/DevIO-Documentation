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

#ifndef _lacbusie_ActionReadFile_h_
#define _lacbusie_ActionReadFile_h_

#include "ActionReadWriteFile.h"
#include "ActionReadPlanning.h"
#include "ActionReadBadges.h"

namespace DevIO { namespace LacbusIE
{

	class ActionReadFile : public ActionReadWriteFile
	{
		public:
			ActionReadFile(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);

			ActionReadPlanning::Ptr m_actionReadPlanning;
			ActionReadBadges::Ptr m_actionReadBadges;
	};

} }

#endif // _lacbusie_ActionReadFile_h_
