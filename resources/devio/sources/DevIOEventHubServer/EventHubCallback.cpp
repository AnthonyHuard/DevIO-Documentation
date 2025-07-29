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

#include "EventHubCallback.h"
#include "EventHubServer.h"

namespace DevIO { namespace EventHubServer {
template<class T>
EventHubCallback<T>::EventHubCallback<T>(Equipment& equipment)
	: m_equipment(&equipment)
{
}

template<class T>
Task^ EventHubCallback<T>::CloseAsync(Microsoft::Azure::EventHubs::Processor::PartitionContext^ context, CloseReason reason)
{
	EventHubServer::global().logMessage((boost::format("EventHubCallback: closeAsync partitionId %1% of consumerGroupName %2% -> %3%")
		% msclr::interop::marshal_as<std::string>(context->PartitionId->ToString())
		% msclr::interop::marshal_as<std::string>(context->ConsumerGroupName->ToString())
		% msclr::interop::marshal_as<std::string>(reason.ToString())).str());
	return Task::CompletedTask;
}

template<class T>
Task^ EventHubCallback<T>::OpenAsync(Microsoft::Azure::EventHubs::Processor::PartitionContext^ context)
{
	EventHubServer::global().logMessage((boost::format("EventHubCallback: openAsync partitionId %1% of consumerGroupName %2%")
		% msclr::interop::marshal_as<std::string>(context->PartitionId->ToString())
		% msclr::interop::marshal_as<std::string>(context->ConsumerGroupName->ToString())).str());

	return Task::CompletedTask;
}

template<class T>
Task^ EventHubCallback<T>::ProcessErrorAsync(Microsoft::Azure::EventHubs::Processor::PartitionContext^ context, Exception^ error)
{
	EventHubServer::global().logMessage((boost::format("EventHubCallback: processErrorAsync partitionId %1% of consumerGroupName %2% -> %3%")
		% msclr::interop::marshal_as<std::string>(context->PartitionId->ToString())
		% msclr::interop::marshal_as<std::string>(context->ConsumerGroupName->ToString())
		% msclr::interop::marshal_as<std::string>(error->Message)).str());

	return Task::CompletedTask;
}

template<class T>
Task^ EventHubCallback<T>::ProcessEventsAsync(Microsoft::Azure::EventHubs::Processor::PartitionContext^ context, IEnumerable<T>^ messages)
{
	for each(auto eventData in messages)
	{
		auto data = Encoding::UTF8->GetString(eventData->Body.Array, eventData->Body.Offset, eventData->Body.Count);
		EventHubServer::global().receivedMessage(msclr::interop::marshal_as<std::string>(data), m_equipment->name());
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
	return gcnew EventHubCallback<Microsoft::Azure::EventHubs::EventData^>(*m_equipment);
}
}}