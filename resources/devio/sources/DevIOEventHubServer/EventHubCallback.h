//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2020					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _mevths_eventHubcallback_h_
#define _mevths_eventHubcallback_h_

#include "Equipment.h"

#pragma managed
#include <gcroot.h>
#include <msclr\marshal_cppstd.h>

using namespace System;
using namespace System::Text;
using namespace System::Threading::Tasks;
using namespace System::Collections::Generic;
using namespace Microsoft::Azure::EventHubs;
using namespace Microsoft::Azure::EventHubs::Processor;

namespace DevIO { namespace EventHubServer {

	template <class T>
	ref class EventHubCallback : public IEventProcessor
	{
	public:

		EventHubCallback(Equipment& equipment);

		virtual Task^ CloseAsync(Microsoft::Azure::EventHubs::Processor::PartitionContext^ context, CloseReason reason)
			sealed = IEventProcessor::CloseAsync;

		virtual Task^ OpenAsync(Microsoft::Azure::EventHubs::Processor::PartitionContext^ context)
			sealed = IEventProcessor::OpenAsync;

		virtual Task^ ProcessErrorAsync(Microsoft::Azure::EventHubs::Processor::PartitionContext^ context, Exception^ error)
			sealed = IEventProcessor::ProcessErrorAsync;

		virtual Task^ ProcessEventsAsync(Microsoft::Azure::EventHubs::Processor::PartitionContext^ context, IEnumerable<T>^ messages)
			sealed = IEventProcessor::ProcessEventsAsync;

		bool eventProcessorConnected() { return m_eventProcessorConnected; }

	private:
		Equipment* m_equipment;
	};

	ref class EventProcessorFactory : public IEventProcessorFactory
	{
	public:

		EventProcessorFactory(Equipment& equipment);

		virtual IEventProcessor^ CreateEventProcessor(Microsoft::Azure::EventHubs::Processor::PartitionContext^ context)
			sealed = IEventProcessorFactory::CreateEventProcessor;

	private:
		Equipment* m_equipment;
	};
}}
#endif
