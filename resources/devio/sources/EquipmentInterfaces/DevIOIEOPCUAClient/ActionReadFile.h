//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2019					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _opcuaclient_ActionReadFile_h_
#define _opcuaclient_ActionReadFile_h_

#include "Equipment.h"
#include "ActionReadWriteFile.h"

namespace DevIO { namespace OPCUAClientIE {

	class ActionReadFileSINUMERIK;
	class ActionReadFile : public ActionReadWriteFile
	{
		public:
			ActionReadFile(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest);

		protected:
			virtual std::string traceName() const;
			virtual Result start();

			Result 	subActionReadFileSinumerikCompleted(Result subActionResult, ActionReadFileSINUMERIK & subAction);
	};
}}
#endif
