//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _sincom_ActionReadWriteFile_h_
#define _sincom_ActionReadWriteFile_h_

#include "ActionRpc.h"
#include "Login.h"
#include "ActionFtpProcess.h"
#include <DevIoKitAutoRequest.h>
#include <DevIoKitError.h>
#include <DevIoKitThreads.h>
#include <DevIoKitMemory.h>

#include <queue>
#include <boost/shared_ptr.hpp>

namespace DevIO { namespace Sincom
{

	class ActionReadWriteFile : public ActionRpc
	{
		public:
			struct Job {
				typedef boost::shared_ptr<Job> Ptr;
				std::string hostname;
				std::string machineHostname;
				std::string machine;
				long orderNum;
				std::string source;
				std::string destination;
				DevIO::kit::Session& session;
				LogInfo logInfo;
				Job( const std::string& h, const std::string& mh, const std::string& m, long o, const std::string& s, const std::string& d, const LogInfo& li, DevIO::kit::Session& se) : hostname(h), machineHostname(mh), machine(m), orderNum(o), source(s), destination(d), logInfo(li), session(se) {}
			};

			class SynchronizedJobQueue {
			public:
				class Error : public ServNT::ErrorMessage<Error> {};

				SynchronizedJobQueue();
				~SynchronizedJobQueue();
				void submitJob(Job::Ptr job);
				Job::Ptr getJob();

			private:
				typedef std::queue<Job::Ptr> JobQueue;

				JobQueue m_jobQueue;
				HANDLE m_sem;
				HANDLE m_mutex;
			};
			friend class SynchronizedJobQueue;


		protected:

			ActionReadWriteFile(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest, bool synchronous = false);

			virtual void clean();
			virtual Result processEvent(const EventTimerEquipment & event);
			void setState(USHORT usState);
			void prepareCopyJobs();
			static std::string errorCodeToText(unsigned long aErrorCode);

			DevIOAutoRequest<DEVIO_SRV_FILE> m_fileRequest;
			DevIOSharedPtr<ActionSincomFtp> m_actionSincomFtp;

			static SynchronizedJobQueue	m_synchronizedJobQueue;

			static std::vector<DevIOSharedPtr<DevIO::kit::Thread> >	m_copyThreads;
			static DWORD copyProcessing(LPVOID unused);

			std::string m_source, m_tmpFile, m_destination;
			void deleteTmpFile(bool put);

			int m_fileProcessingIndex;
			int m_fileStateIndex;
			int m_filePercentIndex;
			int m_fileSizeIndex;
			int m_fileLineIndex;
			int m_fileSizeTransferedIndex;
			
			SincomResult m_finalResult;
	};

} }

#endif // _sincom_ActionReadWriteFile_h_
