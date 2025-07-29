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

#ifndef _bacnetie_ApplicationLayer_h_
#define _bacnetie_ApplicationLayer_h_

#include "BACnetIE/NetworkLayer.h"
#include "BACnetIE/ApplicationLayerTsm.h"
#include "BACnetIE/TsmMap.h"
#include "BACnetIE/Error.h"
#include <map>
#include <set>

namespace DevIO { namespace BACnetIE
{

	DEFINE_ERROR_MESSAGE_EXCEPTION( ErrorInvokeId )
	DEFINE_ERROR_MESSAGE_EXCEPTION( ErrorCannotSend )

	class LayerStack;

	class EventTimerApplicationLayer;
	class EventNetworkIndication;

	template <class Tsm>
	class ApplicationLayerTsms : public Tsms<ApplicationLayer, Tsm>
	{
		public:
			virtual void erase( const typename Tsm::Id & id )
			{
				Tsms<ApplicationLayer, Tsm>::erase( id );
				m_layer->releaseInvokeId( id );
			}
	};

	class ApplicationLayer
	{
		public:
			ApplicationLayer(LayerStack & aLayerStack);

			void processEvent(const EventTimerApplicationLayer & event);
			void processEvent(const EventNetworkIndication & event);

			ApplicationLayerTsm::Id CONF_SERV_request(	const Address & destination,
														ASN::BACnetConfirmedServiceChoice::ValueType serviceChoice,
														const std::string & serviceRequest,
														NetworkLayer::Priority priority,
														unsigned char proposedWindowSize,
														unsigned short maxTransmittableLength,
														unsigned long maxSegmentsAccepted );
			void CONF_SERV_indication(	const ApplicationLayerTsm::Id & id,
										ASN::BACnetConfirmedServiceChoice::ValueType serviceChoice,
										const std::string & serviceRequest,
										bool segmentedResponseAccepted,
										BACnetConfirmedRequestPdu::MaxSegmentsAccepted maxSegmentsAccepted,
										BACnetConfirmedRequestPdu::MaxApduLengthAccepted maxApduLengthAccepted );

			bool CONF_SERV_response(	const ApplicationLayerTsm::Id & id,
										ASN::BACnetConfirmedServiceChoice::ValueType serviceChoice );
			bool CONF_SERV_response(	const ApplicationLayerTsm::Id & id,
										ASN::BACnetConfirmedServiceChoice::ValueType serviceChoice,
										const std::string & serviceAck,
										unsigned char proposedWindowSize,
										bool segmentedResponseAccepted,
										unsigned short maxTransmittableLength,
										unsigned long maxSegmentsAccepted );
			bool CONF_SERV_response(	const ApplicationLayerTsm::Id & id,
										ASN::BACnetConfirmedServiceChoice::ValueType errorChoice,
										const std::string & error );

			void CONF_SERV_confirm(	const ApplicationLayerTsm::Id & id );
			void CONF_SERV_confirm(	const ApplicationLayerTsm::Id & id,
									ASN::BACnetConfirmedServiceChoice::ValueType serviceChoice,
									const std::string & serviceAck );
			void CONF_SERV_confirm(	const ApplicationLayerTsm::Id & id,
									const BACnetErrorPdu & errorPdu );
			void CONF_SERV_confirm(	const ApplicationLayerTsm::Id & id,
									e_DEVIO_Status status );

			void UNCONF_SERV_request(	const Address & destination,
										ASN::BACnetUnconfirmedServiceChoice::ValueType serviceChoice,
										const std::string & serviceRequest,
										NetworkLayer::Priority priority );
			void UNCONF_SERV_indication(	const Address & source,
											const BACnetUnconfirmedRequestPdu & unconfirmedRequestPdu );

			bool REJECT_request(	const ApplicationLayerTsm::Id & id,
									ASN::BACnetRejectReason::ValueType rejectReason );
			void REJECT_indication(	const ApplicationLayerTsm::Id & id,
									ASN::BACnetRejectReason::ValueType rejectReason );

			void ABORT_request(		const ApplicationLayerTsm::Id & id,
									ASN::BACnetAbortReason::ValueType abortReason );
			void ABORT_indication(	const ApplicationLayerTsm::Id & id,
									ASN::BACnetAbortReason::ValueType abortReason );

			void releaseInvokeId(const ApplicationLayerTsm::Id & id);

			enum { MinimumMessageSize = 50 };

			LayerStack & layerStack;

		private:
			ApplicationLayerTsm::Id newInvokeId(const Address & destination);

			class UsedInvokeIds
			{
				public:
					UsedInvokeIds();
					unsigned char reserveId();
					void releaseId(unsigned char id);

				private:
					typedef std::set<unsigned char> UsedIds;
					UsedIds m_usedIds;
					unsigned char m_lastUsedId;
			};

			typedef std::map<Address, UsedInvokeIds> UsedInvokeIdsByDestination;
			UsedInvokeIdsByDestination m_usedInvokeIdsByDestination;

			typedef ApplicationLayerTsms<ApplicationLayerTsmClient> TsmClients;
			typedef ApplicationLayerTsms<ApplicationLayerTsmServer> TsmServers;
			TsmClients m_tsmClients;
			TsmServers m_tsmServers;
	};

} }

#endif // _bacnetie_ApplicationLayer_h_
