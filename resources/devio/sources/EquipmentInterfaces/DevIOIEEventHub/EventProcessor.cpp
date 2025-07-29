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

#ifdef _MSC_VER
#pragma warning( disable : 4275 4503 4691 4786)
#endif

#include "stdafx.h"
#include "Interface.h"
#include "EventCallbackConnect.h"
#include "EventIncomingCall.h"
#include "EventProcessor.h"

namespace DevIO { namespace EventHubIE {
//class EventProcessor
template<class T>
EventProcessor<T>::EventProcessor<T>(Equipment& equipment)
	: m_equipment(&equipment)
{
}

template<class T>
Task^ EventProcessor<T>::CloseAsync(Microsoft::Azure::EventHubs::Processor::PartitionContext^ context, CloseReason reason)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): closeAsync partitionId %s of consumerGroupName %s -> %s")
		% m_equipment->id
		% msclr::interop::marshal_as<std::string>(context->PartitionId->ToString())
		% msclr::interop::marshal_as<std::string>(context->ConsumerGroupName->ToString())
		% msclr::interop::marshal_as<std::string>(reason.ToString());
	return Task::CompletedTask;
}

template<class T>
Task^ EventProcessor<T>::OpenAsync(Microsoft::Azure::EventHubs::Processor::PartitionContext^ context)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s): openAsync partitionId %s of consumerGroupName %s")
		% m_equipment->id
		% msclr::interop::marshal_as<std::string>(context->PartitionId->ToString())
		% msclr::interop::marshal_as<std::string>(context->ConsumerGroupName->ToString());

	if(context->PartitionId->ToString() == "0")
		Interface::global().eventManager.pushEvent(new EventCallbackConnect(*m_equipment, true));

	return Task::CompletedTask;
}

template<class T>
Task^ EventProcessor<T>::ProcessErrorAsync(Microsoft::Azure::EventHubs::Processor::PartitionContext^ context, Exception^ error)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): processErrorAsync partitionId %s of consumerGroupName %s -> %s")
		% m_equipment->id
		% msclr::interop::marshal_as<std::string>(context->PartitionId->ToString())
		% msclr::interop::marshal_as<std::string>(context->ConsumerGroupName->ToString())
		% msclr::interop::marshal_as<std::string>(error->Message);

	return Task::CompletedTask;
}

template<class T>
Task^ EventProcessor<T>::ProcessEventsAsync(Microsoft::Azure::EventHubs::Processor::PartitionContext^ context, IEnumerable<T>^ messages)
{

	for each(auto eventData in messages)
	{
		auto data = Encoding::UTF8->GetString(eventData->Body.Array, eventData->Body.Offset, eventData->Body.Count);
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s): receive message from partitionId %s of consumerGroupName %s -> %s")
			% m_equipment->id
			% msclr::interop::marshal_as<std::string>(context->PartitionId->ToString())
			% msclr::interop::marshal_as<std::string>(context->ConsumerGroupName->ToString())
			% msclr::interop::marshal_as<std::string>(data);

		Interface::global().queueDelayedWrite(Event::Ptr(new EventIncomingCall(msclr::interop::marshal_as<std::string>(data))));
	}

	return context->CheckpointAsync(); // point de contrôle
}

//class EventProcessorFactory
EventProcessorFactory::EventProcessorFactory(Equipment& equipment)
	: m_equipment(&equipment)
{

}
IEventProcessor^ EventProcessorFactory::CreateEventProcessor(Microsoft::Azure::EventHubs::Processor::PartitionContext^ context)
{
	return gcnew EventProcessor<Microsoft::Azure::EventHubs::EventData^>(*m_equipment);
}
}}