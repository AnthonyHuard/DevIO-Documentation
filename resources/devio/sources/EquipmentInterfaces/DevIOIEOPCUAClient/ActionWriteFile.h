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

#ifndef _opcuaclient_ActionWriteFile_h_
#define _opcuaclient_ActionWriteFile_h_

#include "ActionReadWriteFile.h"

using namespace System;
using namespace Opc::Ua::Client;
namespace DevIO { namespace OPCUAClientIE {

	class ActionWriteFileSINUMERIK;
	class ActionWriteFile : public ActionReadWriteFile
	{
		public:
			ActionWriteFile(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest);

		protected:
			virtual std::string traceName() const;
			virtual Result start();

			Result 	subActionWriteFileSinumerikCompleted(Result subActionResult, ActionWriteFileSINUMERIK & subAction);
	};
}}
#endif 
