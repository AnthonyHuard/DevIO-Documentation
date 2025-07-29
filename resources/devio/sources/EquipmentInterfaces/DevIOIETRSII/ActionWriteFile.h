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

#ifndef _trsiiie_ActionWriteFile_h_
#define _trsiiie_ActionWriteFile_h_

#include "ActionReadWriteFile.h"
#include "ActionWritePlanning.h"

namespace DevIO { namespace TrsIIIE
{

	class ActionWriteFile : public ActionReadWriteFile
	{
		public:
			ActionWriteFile(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);

			ActionWritePlanning::Ptr m_actionWritePlanning;
	};

} }

#endif
