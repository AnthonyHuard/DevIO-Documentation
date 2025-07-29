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

#ifndef _opcuaclient_ActionWriteFileSINUMERIK_h_
#define _opcuaclient_ActionWriteFileSINUMERIK_h_

#include "ActionReadWriteFile.h"

using namespace System;
using namespace Opc::Ua::Client;
namespace DevIO { namespace OPCUAClientIE {

	class ActionCallFileMethod;
	class ActionWriteFileSINUMERIK : public ActionReadWriteFile
	{
		public:
			ActionWriteFileSINUMERIK(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest, const std::string& objectNodeName, const std::string& distination, const std::string& source,
				const std::string& blocParameters, const std::string& file, const std::string& wksDir);
			USHORT failureReason() const { return m_failureReason; }

		protected:
			virtual std::string traceName() const;
			virtual Result start();

			Result subActionCallCreatDirMethodCompleted(Result subActionResult, ActionCallFileMethod & subAction);
			Result subActionCallFileWriteMethodCompleted(Result subActionResult, ActionCallFileMethod & subAction);
			Result subActionCallFileOpenMethodCompleted(Result subActionResult, ActionCallFileMethod & subAction);
			Result subActionCallFileCloseMethodCompleted(Result subActionResult, ActionCallFileMethod & subAction);

		private:
			std::string m_blocParameters;
			std::string m_source;
			std::string m_destination;
			std::string m_file;
			std::string m_objectNodeName;
			std::string m_wksDir;
			int m_fileType;

			USHORT m_failureReason;
	};
}}
#endif 
