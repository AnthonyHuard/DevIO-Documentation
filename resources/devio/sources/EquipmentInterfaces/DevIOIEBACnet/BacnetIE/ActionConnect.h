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

#ifndef _bacnetie_ActionConnect_h_
#define _bacnetie_ActionConnect_h_

#include "BACnetIE/Action.h"
#include "BACnetIE/ActionReadProperty.h"
#include "BACnetIE/ActionReadPropertyMultiple.h"
#include "BACnetIE/EventRequestChannelSC.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace BACnetIE
{

	DEFINE_ERROR_MESSAGE_EXCEPTION( ErrorBadInstanceNumberAddress )

	class ActionGetDeviceInfoByBroadcast : public Action
	{
		protected:
			ActionGetDeviceInfoByBroadcast(Equipment & equipment);

			virtual void clean();
			virtual Result processEvent(const EventTimerEquipment & event);

			std::string deviceAddress;
	};

	class ActionGetDeviceInstanceNumber : public ActionGetDeviceInfoByBroadcast
	{
		public:
			typedef DevIOSharedPtr<ActionGetDeviceInstanceNumber> Ptr;

			ActionGetDeviceInstanceNumber(Equipment & equipment);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventUnconfServIndication & event);
	};

	class ActionGetDeviceObjectAddress : public ActionGetDeviceInfoByBroadcast
	{
		public:
			typedef DevIOSharedPtr<ActionGetDeviceObjectAddress> Ptr;

			ActionGetDeviceObjectAddress(Equipment & equipment);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventUnconfServIndication & event);
	};

	class ActionGetDirectUrl : public Action
	{
		public:
			typedef DevIOSharedPtr<ActionGetDirectUrl> Ptr;

			ActionGetDirectUrl(Equipment& equipment);

		protected:
			virtual void clean();
			virtual std::string traceName() const;
			virtual Result start();

			virtual Result processEvent(const EventTimerEquipment& event);
			virtual Result processEvent(const EventRequestChannelSC& event);

			Address deviceObjectAddress;	
	};

	class ActionConnect : public Action
	{
		public:
			ActionConnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);

		protected:
			typedef ActionReadProperty<UnsignedIntegerTag> ActionReadPropertyUnsigned;
			typedef ActionReadProperty<ASN::BACnetSegmentation> ActionReadPropertyBACnetSegmentation;

			virtual std::string traceName() const;
			virtual void clean();
			virtual Result processEvent(const EventTimerEquipment& event);
			virtual Result start();
			Result subActionGetDeviceInstanceNumberCompleted(Result subActionResult, ActionGetDeviceInstanceNumber & subAction);
			Result subActionGetDeviceObjectAddressCompleted(Result subActionResult, ActionGetDeviceObjectAddress & subAction);
			Result subActionGetDirectUrlCompleted(Result subActionResult, ActionGetDirectUrl& subAction);
			Result readProtocolVersion();	
			Result subActionReadProtocolVersionCompleted(Result subActionResult, ActionReadPropertyUnsigned & subAction);
			Result subActionReadProtocolRevisionCompleted(Result subActionResult, ActionReadPropertyUnsigned & subAction);
			Result subActionReadVendorIdentifierCompleted(Result subActionResult, ActionReadPropertyUnsigned & subAction);
			Result readMaxApduLengthAccepted();
			Result subActionReadMaxApduLengthAcceptedCompleted(Result subActionResult, ActionReadPropertyUnsigned & subAction);
			Result subActionReadSegmentationSupportedCompleted(Result subActionResult, ActionReadPropertyBACnetSegmentation & subAction);
			Result subActionReadMaxSegmentsAcceptedCompleted(Result subActionResult, ActionReadPropertyUnsigned & subAction);
			Result setEquipmentClock();
			void createReadTimePropertiesAction(ActionReadPropertyMultiple::Ptr readAction, const BACnetObjectIdentifierTag & objectIdentifier);
			void setInstanceNumber(const std::string& deviceAddress);
			Result subActionReadTimePropertiesCompleted(Result subActionResult, ActionReadPropertyMultiple & subAction);
			Result connectCompleted();
			Result processEvent(const EventRequestChannelSC& evnt);

			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;

			DateTag localDate;
			USHORT localDateStatus;

			TimeTag localTime;
			USHORT localTimeStatus;
	};

} }

#endif // _bacnetie_ActionConnect_h_
