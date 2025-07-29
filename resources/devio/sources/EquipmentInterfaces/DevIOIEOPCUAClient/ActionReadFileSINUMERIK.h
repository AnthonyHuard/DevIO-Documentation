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

#ifndef _opcuaclient_ActionReadFileSINUMERIK_h_
#define _opcuaclient_ActionReadFileSINUMERIK_h_

#include "Equipment.h"
#include "ActionReadWriteFile.h"

namespace DevIO { namespace OPCUAClientIE {

	class ActionCallFileMethod;
	class ActionReadFileSINUMERIK : public ActionReadWriteFile
	{
		public:
			ActionReadFileSINUMERIK(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest, const std::string& objectNodeName, const std::string& destination, const std::string& source,
				const std::string& blocParameters, const std::string& file, const std::string& wksDir);
			USHORT failureReason() const { return m_failureReason; }

		protected:
			virtual std::string traceName() const;
			virtual Result start();

			Result saveOutputData(const std::string& data, UINT fileHandle);
			Result subActionReadFile(UINT fileHandle);
			Result subActionCallFileReadMethodCompleted(Result subActionResult, ActionCallFileMethod & subAction);
			Result subActionCallFileOpenMethodCompleted(Result subActionResult, ActionCallFileMethod & subAction);
			Result subActionCallFileCloseMethodCompleted(Result subActionResult, ActionCallFileMethod & subAction);

		private:
			std::string m_blocParameters;
			std::string m_source;
			std::string m_destination;
			std::string m_file;
			std::string m_objectNodeName;
			std::string m_wksDir;
			std::string m_data;
			int m_fileType;

			USHORT m_failureReason;
			int m_maxLengthByRequest;
	};
}}
#endif

