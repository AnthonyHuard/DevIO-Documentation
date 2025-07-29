//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 )
#endif

#include "BACnetIE/interface.h"
#include "BACnetIE/ApplicationLayer.h"
#include "BACnetIE/LayerStack.h"
#include "BACnetIE/EventTimerApplicationLayer.h"
#include "BACnetIE/EventNetworkIndication.h"
#include "BACnetIE/EventConfServIndication.h"
#include "BACnetIE/EventConfServConfirm.h"
#include "BACnetIE/EventUnconfServIndication.h"
#include "BACnetIE/Logger.h"
#include <math.h>


namespace DevIO { namespace BACnetIE {


//-----------------------------------------------------------------------------
// class ApplicationLayer

ApplicationLayer::ApplicationLayer(LayerStack & aLayerStack)
	: layerStack( aLayerStack )
{
	m_tsmClients.setLayer( this );
	m_tsmServers.setLayer( this );
}

void ApplicationLayer::processEvent(const EventTimerApplicationLayer & event)
{
	switch ( event.tsmId.type )
	{
		case ApplicationLayerTsm::Client:
		{
			TsmClients::TsmAutoErasePtr tsm = m_tsmClients.find( event.tsmId );
			if ( tsm ) tsm->processEvent( event );
			break;
		}

		case ApplicationLayerTsm::Server:
		{
			TsmServers::TsmAutoErasePtr tsm = m_tsmServers.find( event.tsmId );
			if ( tsm ) tsm->processEvent( event );
			break;
		}
	}
}

void ApplicationLayer::processEvent(const EventNetworkIndication & event)
{
	PduIterator pduIterator( event.apdu );
	unsigned char pduType = *pduIterator >> 4;

	if ( pduType == BACnetUnconfirmedRequestPdu::PduType )
	{
		// Spec 5.4.5.1: UnconfirmedReceived
		LoggerApplicationLayer(DEVIO_SCR_BLACK, "\n ApplicationLayer(%s): Idle.UnconfirmedReceived from %s")
			% layerStack.id
			% event.source;

		UNCONF_SERV_indication( event.source, BACnetUnconfirmedRequestPdu( pduIterator ) );
	}
	else if ( pduType == BACnetConfirmedRequestPdu::PduType && event.multicastOrBroadcast )
	{
		// Spec 5.4.5.1: ConfirmedBroadcastReceived
		LoggerApplicationLayer(DEVIO_SCR_BLACK, "\n ApplicationLayer(%s): Idle.ConfirmedBroadcastReceived from %s")
			% layerStack.id
			% event.source;
	}
	else
	{
		// Chercher la TSM cible
		ApplicationLayerTsm::Type tsmType;

		if ( pduType == BACnetConfirmedRequestPdu::PduType )
		{
			tsmType = ApplicationLayerTsm::Server;
			++pduIterator; // Skip Max Segs and Max Resp
		}
		else if ( pduType == BACnetSegmentAckPdu::PduType || pduType == BACnetAbortPdu::PduType )
		{
			bool server = *pduIterator & 0x01;
			tsmType = server ? ApplicationLayerTsm::Client : ApplicationLayerTsm::Server;
		}
		else
		{
			tsmType = ApplicationLayerTsm::Client;
		}

		unsigned char invokeId = *++pduIterator;

		ApplicationLayerTsm::Id tsmId( tsmType, event.source, invokeId );

		switch ( tsmType )
		{
			case ApplicationLayerTsm::Client:
			{
				m_tsmClients.findOrCreate( tsmId )->processEvent( event );
				break;
			}

			case ApplicationLayerTsm::Server:
			{
				m_tsmServers.findOrCreate( tsmId )->processEvent( event );
				break;
			}
		}
	}
}

ApplicationLayerTsm::Id ApplicationLayer::CONF_SERV_request(
	const Address & destination,
	ASN::BACnetConfirmedServiceChoice::ValueType serviceChoice,
	const std::string & serviceRequest,
	NetworkLayer::Priority priority,
	unsigned char proposedWindowSize,
	unsigned short maxTransmittableLength,
	unsigned long maxSegmentsAccepted )
{
	if ( maxTransmittableLength < MinimumMessageSize )
	{
		throw ErrorCannotSend("Error: ApplicationLayer(%s): cannot send CONF_SERV_request to %s, maxTransmittableLength (=%d) < MinimumMessageSize (=%d)")
			% layerStack.id
			% destination
			% maxTransmittableLength
			% MinimumMessageSize;
	}

	if (static_cast<unsigned short>(serviceRequest.size()) <= maxTransmittableLength - BACnetConfirmedRequestPdu::UnsegmentedHeaderSize )
	{
		ApplicationLayerTsm::Id tsmId = newInvokeId( destination );
		m_tsmClients.findOrCreate( tsmId )
			->sendConfirmedUnsegmented(serviceChoice, serviceRequest, priority);
		return tsmId;
	}
	else
	{
		if ( maxSegmentsAccepted > 0xFF )
			maxSegmentsAccepted = 0xFF;

		double serviceRequestSize = serviceRequest.size();
		unsigned long nbSegments = static_cast<unsigned long>(ceil( serviceRequestSize / (maxTransmittableLength - BACnetConfirmedRequestPdu::SegmentedHeaderSize) ));

		if ( nbSegments > maxSegmentsAccepted )
		{
			// Spec 5.4.4.1: CannotSend
			throw ErrorCannotSend("Error: ApplicationLayer(%s): cannot send CONF_SERV_request to %s, nbSegments (=%d) > maxSegmentsAccepted (=%d)")
				% layerStack.id
				% destination
				% nbSegments
				% maxSegmentsAccepted;
		}

		ApplicationLayerTsm::Id tsmId = newInvokeId( destination );
		m_tsmClients.findOrCreate( tsmId )->sendConfirmedSegmented(
			serviceChoice,
			serviceRequest,
			priority,
			proposedWindowSize,
			maxTransmittableLength - BACnetConfirmedRequestPdu::SegmentedHeaderSize );
		return tsmId;
	}
}

void ApplicationLayer::CONF_SERV_indication(
	const ApplicationLayerTsm::Id & id,
	ASN::BACnetConfirmedServiceChoice::ValueType serviceChoice,
	const std::string & serviceRequest,
	bool segmentedResponseAccepted,
	BACnetConfirmedRequestPdu::MaxSegmentsAccepted maxSegmentsAccepted,
	BACnetConfirmedRequestPdu::MaxApduLengthAccepted maxApduLengthAccepted )
{
	Interface::global().eventManager.pushEvent( new EventConfServIndication(
		layerStack.id,
		id,
		serviceChoice,
		serviceRequest,
		segmentedResponseAccepted,
		maxSegmentsAccepted,
		maxApduLengthAccepted
		) );
}

bool ApplicationLayer::CONF_SERV_response(
	const ApplicationLayerTsm::Id & id,
	ASN::BACnetConfirmedServiceChoice::ValueType serviceChoice )
{
	bool result = false;

	TsmServers::TsmAutoErasePtr tsm = m_tsmServers.find( id );
	if ( tsm )
	{
		result = tsm->sendSimpleAck( serviceChoice );
	}

	if ( !result )
	{
		LoggerApplicationLayer(DEVIO_SCR_RED, "\n Warning: ApplicationLayer(%s): cannot send CONF_SERV_response, TSM(%s) is not in AwaitResponse state")
			% layerStack.id
			% id;
	}

	return result;
}

bool ApplicationLayer::CONF_SERV_response(
	const ApplicationLayerTsm::Id & id,
	ASN::BACnetConfirmedServiceChoice::ValueType serviceChoice,
	const std::string & serviceAck,
	unsigned char proposedWindowSize,
	bool segmentedResponseAccepted,
	unsigned short maxTransmittableLength,
	unsigned long maxSegmentsAccepted )
{
	bool result = false;

	if ( maxTransmittableLength < MinimumMessageSize )
	{
		throw ErrorCannotSend("Error: ApplicationLayer(%s).TSM(%s): cannot send CONF_SERV_response, maxTransmittableLength (=%d) < MinimumMessageSize (=%d)")
			% layerStack.id
			% id
			% maxTransmittableLength
			% MinimumMessageSize;
	}

	TsmServers::TsmAutoErasePtr tsm = m_tsmServers.find( id );
	if ( tsm )
	{
		if (static_cast<unsigned short>(serviceAck.size()) <= maxTransmittableLength - BACnetComplexAckPdu::UnsegmentedHeaderSize )
		{
			result = tsm->sendUnsegmentedComplexAck( serviceChoice, serviceAck );
		}
		else
		{
			if ( !segmentedResponseAccepted )
			{
				result = tsm->cannotSendSegmentedComplexAck( ASN::BACnetAbortReason::SegmentationNotSupported );
			}
			else
			{
				if ( maxSegmentsAccepted > 0xFF )
					maxSegmentsAccepted = 0xFF;

				double serviceAckSize = serviceAck.size();
				unsigned long nbSegments = static_cast<unsigned long>(ceil( serviceAckSize / (maxTransmittableLength - BACnetComplexAckPdu::SegmentedHeaderSize) ));

				if ( nbSegments > maxSegmentsAccepted )
				{
					result = tsm->cannotSendSegmentedComplexAck( ASN::BACnetAbortReason::BufferOverflow );
				}
				else
				{
					result = tsm->sendSegmentedComplexAck(
						serviceChoice,
						serviceAck,
						proposedWindowSize,
						maxTransmittableLength - BACnetComplexAckPdu::SegmentedHeaderSize );
				}
			}
		}
	}

	if ( !result )
	{
		LoggerApplicationLayer(DEVIO_SCR_RED, "\n Warning: ApplicationLayer(%s): cannot send CONF_SERV_response, TSM(%s) is not in AwaitResponse state")
			% layerStack.id
			% id;
	}

	return result;
}

bool ApplicationLayer::CONF_SERV_response(
	const ApplicationLayerTsm::Id & id,
	ASN::BACnetConfirmedServiceChoice::ValueType errorChoice,
	const std::string & error )
{
	bool result = false;

	TsmServers::TsmAutoErasePtr tsm = m_tsmServers.find( id );
	if ( tsm )
	{
		result = tsm->sendErrorPdu( errorChoice, error );
	}

	if ( !result )
	{
		LoggerApplicationLayer(DEVIO_SCR_RED, "\n Warning: ApplicationLayer(%s): cannot send CONF_SERV_response, TSM(%s) is not in AwaitResponse state")
			% layerStack.id
			% id;
	}

	return result;
}

void ApplicationLayer::CONF_SERV_confirm(const ApplicationLayerTsm::Id & id)
{
	Interface::global().eventManager.pushEvent( new EventConfServConfirmPositive(layerStack.id, id) );
}

void ApplicationLayer::CONF_SERV_confirm(
	const ApplicationLayerTsm::Id & id,
	ASN::BACnetConfirmedServiceChoice::ValueType serviceChoice,
	const std::string & serviceAck )
{
	Interface::global().eventManager.pushEvent( new EventConfServConfirmPositive(layerStack.id, id, serviceChoice, serviceAck) );
}

void ApplicationLayer::CONF_SERV_confirm(
	const ApplicationLayerTsm::Id & id,
	const BACnetErrorPdu & errorPdu )
{
	Interface::global().eventManager.pushEvent( new EventConfServConfirmNegativeError(layerStack.id, id, errorPdu) );
}

void ApplicationLayer::CONF_SERV_confirm(
	const ApplicationLayerTsm::Id & id,
	e_DEVIO_Status status )
{
	Interface::global().eventManager.pushEvent( new EventConfServConfirmNegativeStatus(layerStack.id, id, status) );
}

void ApplicationLayer::UNCONF_SERV_request(
	const Address & destination,
	ASN::BACnetUnconfirmedServiceChoice::ValueType serviceChoice,
	const std::string & serviceRequest,
	NetworkLayer::Priority priority )
{
	// Spec 5.4.4.1: SendUnconfirmed
	LoggerApplicationLayer(DEVIO_SCR_BLACK, "\n ApplicationLayer(%s): Idle.SendUnconfirmed to %s, serviceChoice=%d\n%s")
		% layerStack.id
		% destination
		% serviceChoice
		% DevIO::kit::dump(serviceRequest, "   ");

	BACnetUnconfirmedRequestPdu requestPdu( serviceChoice, serviceRequest );
	layerStack.networkLayer().UNITDATA_request( destination, requestPdu.apdu(), priority, false );
}

void ApplicationLayer::UNCONF_SERV_indication(
	const Address & source,
	const BACnetUnconfirmedRequestPdu & unconfirmedRequestPdu )
{
	Interface::global().eventManager.pushEvent( new EventUnconfServIndication(layerStack.id, source, unconfirmedRequestPdu) );
}

bool ApplicationLayer::REJECT_request(
	const ApplicationLayerTsm::Id & id,
	ASN::BACnetRejectReason::ValueType rejectReason )
{
	bool result = false;
	ASN::BACnetRejectReason rejectReasonTag;
	rejectReasonTag = rejectReason;

	TsmServers::TsmAutoErasePtr tsm = m_tsmServers.find( id );
	if ( tsm )
	{
		LoggerApplicationLayer(DEVIO_SCR_BLACK, "\n ApplicationLayer(%s).TSM(%s): Sending REJECT: rejectReason = %s")
			% layerStack.id
			% id
			% rejectReasonTag;
		result = tsm->sendReject( rejectReason );
	}

	if ( !result )
	{
		LoggerApplicationLayer(DEVIO_SCR_RED, "\n Warning: ApplicationLayer(%s): cannot send REJECT(rejectReason = %s): TSM(%s) is not in AwaitResponse state")
			% layerStack.id
			% rejectReasonTag
			% id;
	}

	return result;
}

void ApplicationLayer::REJECT_indication(
	const ApplicationLayerTsm::Id & id,
	ASN::BACnetRejectReason::ValueType rejectReason )
{
	Interface::global().eventManager.pushEvent( new EventRejectIndication(layerStack.id, id, rejectReason) );
}

void ApplicationLayer::ABORT_request(
	const ApplicationLayerTsm::Id & id,
	ASN::BACnetAbortReason::ValueType abortReason )
{
	ASN::BACnetAbortReason abortReasonTag;
	abortReasonTag = abortReason;

	switch ( id.type )
	{
		case ApplicationLayerTsm::Client:
		{
			TsmClients::TsmAutoErasePtr tsm = m_tsmClients.find( id );
			if ( tsm )
			{
				LoggerApplicationLayer(DEVIO_SCR_BLACK, "\n ApplicationLayer(%s).TSM(%s): Sending ABORT: abortReason = %s")
					% layerStack.id
					% id
					% abortReasonTag;
				tsm->sendAbort( abortReason );
			}
			break;
		}

		case ApplicationLayerTsm::Server:
		{
			TsmServers::TsmAutoErasePtr tsm = m_tsmServers.find( id );
			if ( tsm )
			{
				LoggerApplicationLayer(DEVIO_SCR_BLACK, "\n ApplicationLayer(%s).TSM(%s): Sending ABORT: abortReason = %s")
					% layerStack.id
					% id
					% abortReasonTag;
				tsm->sendAbort( abortReason );
			}
			break;
		}
	}
}

void ApplicationLayer::ABORT_indication(
	const ApplicationLayerTsm::Id & id,
	ASN::BACnetAbortReason::ValueType abortReason )
{
	if ( id.type == ApplicationLayerTsm::Client )
	{
		Interface::global().eventManager.pushEvent( new EventAbortIndication(layerStack.id, id, abortReason) );
	}
	else
	{
		// TODO: ApplicationLayer::ABORT_indication Server
	}
}

ApplicationLayerTsm::Id ApplicationLayer::newInvokeId(const Address & destination)
{
	try
	{
		unsigned char invokeId = m_usedInvokeIdsByDestination[ destination ].reserveId();

		return ApplicationLayerTsm::Id( ApplicationLayerTsm::Client, destination, invokeId );
	}
	catch ( ErrorInvokeId & )
	{
		throw ErrorInvokeId("Error: no InvokeId available for destination %s in ApplicationLayer(%s)")
			% destination
			% layerStack.id;
	}
}

void ApplicationLayer::releaseInvokeId(const ApplicationLayerTsm::Id & id)
{
	UsedInvokeIdsByDestination::iterator usedInvokeIdsIt = m_usedInvokeIdsByDestination.find( id.destination );
	if ( usedInvokeIdsIt == m_usedInvokeIdsByDestination.end() ) return;

	usedInvokeIdsIt->second.releaseId( id.invokeId );

	// TODO: Supprimer les UsedInvokeIds des destinations qui n'ont pas été utilisés depuis un certain temps
}


//-----------------------------------------------------------------------------
// class UsedInvokeIds

ApplicationLayer::UsedInvokeIds::UsedInvokeIds()
	: m_lastUsedId( 0xFF )
{
}

unsigned char ApplicationLayer::UsedInvokeIds::reserveId()
{
	for ( unsigned char nextFreeId = m_lastUsedId + 1; nextFreeId != m_lastUsedId; ++nextFreeId )
	{
		if ( m_usedIds.insert( nextFreeId ).second )
		{
			m_lastUsedId = nextFreeId;
			return nextFreeId;
		}
	}

	throw ErrorInvokeId("Error: no InvokeId available");
}

void ApplicationLayer::UsedInvokeIds::releaseId(unsigned char id)
{
	m_usedIds.erase( id );
}

} }
