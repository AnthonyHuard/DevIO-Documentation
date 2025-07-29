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

#ifndef _bacnetie_EventConfServIndication_h
#define _bacnetie_EventConfServIndication_h

#include "BACnetIE/Event.h"
#include "BACnetIE/LayerStackId.h"
#include "BACnetIE/ApplicationLayerTsm.h"

namespace DevIO { namespace BACnetIE
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement CONF_SERV_indication
	class EventConfServIndication : public Event
	{
		public:
			EventConfServIndication(
				const LayerStackId & aLayerStackId,
				const ApplicationLayerTsm::Id & aTsmId,
				ASN::BACnetConfirmedServiceChoice::ValueType aServiceChoice,
				const std::string & aServiceRequest,
				bool aSegmentedResponseAccepted,
				BACnetConfirmedRequestPdu::MaxSegmentsAccepted aMaxSegmentsAccepted,
				BACnetConfirmedRequestPdu::MaxApduLengthAccepted aMaxApduLengthAccepted
				);

			const LayerStackId layerStackId;
			const ApplicationLayerTsm::Id tsmId;
			const ASN::BACnetConfirmedServiceChoice::ValueType serviceChoice;
			const std::string serviceRequest;
			const bool segmentedResponseAccepted;
			const BACnetConfirmedRequestPdu::MaxSegmentsAccepted maxSegmentsAccepted;
			const BACnetConfirmedRequestPdu::MaxApduLengthAccepted maxApduLengthAccepted;

		protected:
			virtual void process();
			void trace();
	};

} }

#endif // _bacnetie_EventConfServIndication_h
