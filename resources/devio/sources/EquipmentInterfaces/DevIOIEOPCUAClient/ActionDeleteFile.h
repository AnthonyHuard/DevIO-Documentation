//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2021					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _opcuaclient_ActionDeleteFile_h_
#define _opcuaclient_ActionDeleteFile_h_

#include "Equipment.h"
#include "ActionReadWriteFile.h"

namespace DevIO { namespace OPCUAClientIE {

	class ActionDeleteFileSINUMERIK;
	class ActionCallFileMethod;
	class ActionDeleteFile : public ActionReadWriteFile
	{
		public:
			ActionDeleteFile(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest);

		protected:
			virtual std::string traceName() const;
			virtual Result start();

			Result subActionDeleteFileSinumerikCompleted(Result subActionResult, ActionDeleteFileSINUMERIK & subAction);
	};
}}
#endif
