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

#ifndef _opcuaclient_ActionDeleteFileSINUMERIK_h_
#define _opcuaclient_ActionDeleteFileSINUMERIK_h_

#include "Equipment.h"
#include "ActionReadWriteFile.h"

namespace DevIO { namespace OPCUAClientIE {

	class ActionCallFileMethod;
	class ActionDeleteFileSINUMERIK : public ActionReadWriteFile
	{
		public:
			ActionDeleteFileSINUMERIK(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest, const std::string& objectNodeName, const std::string& source,
				const std::string& blocParameters, const std::string& file);
			USHORT failureReason() const { return m_failureReason; }

		protected:
			virtual std::string traceName() const;
			virtual Result start();

			Result subActionCallFileDeleteMethodCompleted(Result subActionResult, ActionCallFileMethod & subAction);
		private:
			std::string m_blocParameters;
			std::string m_source;
			std::string m_file;
			std::string m_objectNodeName;
			int m_fileType;

			USHORT m_failureReason;
	};
}}
#endif

