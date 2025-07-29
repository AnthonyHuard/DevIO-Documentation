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

#ifndef _focas_ActionFocas_h_
#define _focas_ActionFocas_h_

#include "Action.h"
#include <DevIoKitAutoRequest.h>
#include <DevIoKitError.h>
#include <DevIoKitTime.h>
#include <DevIoKitThreads.h>

#include <list>
#include <set>
#include <boost/shared_ptr.hpp>

namespace DevIO { namespace Focas
{

	class ActionFocas : public Action
	{
		public:
			void startTimer(unsigned long delay);
			void stopTimer();

			unsigned long orderNum() const { return m_orderNum; }
			static void prepareJobThreads(short tc);
			static const char * resultCodeToText(short resultCode);
			static USHORT resultCodeToDevIO(short resultCode);

			class Job {
			public:
				typedef boost::shared_ptr<Job> Ptr;

				virtual void process(Ptr self) = 0;
				virtual unsigned short getStatus() const { return DEVIO_OK; }
				bool operator<(const Job& r) const { return jobNumber < r.jobNumber; }

				unsigned long getJobNumber() const { return jobNumber; }
				void setOrderNum(unsigned long o) { orderNum = o; }

				std::string machine;
				DWORD threadId;
				DWORD threadAffinity;
				int index;

			protected:
				unsigned long jobNumber;
				unsigned long orderNum;

				Job(const std::string &m, int i, DWORD a = -1) : jobNumber(ActionFocas::nextJobNumber()), machine(m), index(i), threadAffinity(a), threadId(-1) {}
			};

		protected:
			class SynchronizedJobQueue {
			public:
				class Error : public ServNT::ErrorMessage<Error> {};

				SynchronizedJobQueue();
				~SynchronizedJobQueue();
				Job::Ptr getJob();

			private:
				typedef std::list<Job::Ptr> JobQueue;
				void submitJob(Job::Ptr job);

				JobQueue m_jobQueue;
				HANDLE m_sem;
				HANDLE m_mutex;
				friend class ActionFocas;
			};
			friend class SynchronizedJobQueue;
			friend class Job;

			ActionFocas(Equipment & equipment);
			~ActionFocas();

			virtual void clean();
			void timerTimeout(const DevIOTimerEvent & event);
			void submitJob(Job::Ptr job);
			void commitJobs();
			void rollbackJobs();
			bool jobEnded(Job::Ptr job);

			static SynchronizedJobQueue	m_synchronizedJobQueue;

			static std::vector<DevIOSharedPtr<DevIO::kit::Thread> >	m_focasThreads;
			static DWORD focasProcessing(LPVOID unused);

			DevIOTimer m_timer;
			unsigned long m_orderNum;

			class JobPtrLess {
			public:
				bool operator()(Job::Ptr lhs, Job::Ptr rhs) const {
					return lhs->getJobNumber() < rhs->getJobNumber();
				}
			};
			typedef std::set<Job::Ptr, JobPtrLess> JobPtrSet;
			JobPtrSet m_jobs;
			bool hasJobs() const { return !m_jobs.empty(); }

			static unsigned long m_nextOrderNumber;
			static unsigned long nextOrderNumber();

			static unsigned long m_nextJobNumber;
			static unsigned long nextJobNumber();
	};

} }

#endif // _focas_ActionFocas_h_
