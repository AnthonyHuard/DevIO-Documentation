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

#ifndef _bacnetie_ServerDeviceObject_h_
#define _bacnetie_ServerDeviceObject_h_

#include "BACnetIE/FixedPartApdu.h"
#include "BACnetIE/LayerStacks.h"
#include "BACnetIE/ServerProperty.h"
#include <map>

namespace DevIO { namespace BACnetIE
{

	class EventUnconfServIndication;
	class EventConfServIndication;

	class ServerDeviceObject
	{
		public:
			ServerDeviceObject();

			void setIdentity(unsigned long objectInstanceNumber, const std::string & objectName);
			void setApduParameters(unsigned long newApduTimeout, unsigned long newApduSegmentTimeout, unsigned char newNumberOfApduRetries);

			unsigned long apduTimeout() const { return m_apduTimeoutParam; }
			unsigned long apduSegmentTimeout() const { return m_apduSegmentTimeoutParam; }
			unsigned char numberOfApduRetries() const { return m_numberOfApduRetriesParam; }

			const BACnetConfirmedRequestPdu::MaxApduLengthAccepted maxApduLengthAccepted;
			const BACnetConfirmedRequestPdu::MaxSegmentsAccepted maxSegmentsAccepted;

			void processEvent(const EventConfServIndication & event);
			void processEvent(const EventUnconfServIndication & event);

			static const BACnetObjectIdentifierTag localDeviceObjectIdentifier;
			static const unsigned long minApduTimeoutParam;
			static const unsigned long minApduSegmentTimeoutParam;

		private:
			enum OptionMode
			{
				Required,
				Optional
			};

			void confirmedEventNotification(const EventConfServIndication & event);
			void readProperty(const EventConfServIndication & event);
			void readPropertyMultiple(const EventConfServIndication & event);
			void readAllProperty(ASN::ReadAccessResult & readAccessResult, const UnsignedIntegerTag & propertyArrayIndex, const OptionMode * optionMode);
			void unconfirmedEventNotification(const EventUnconfServIndication & event);
			void whoIs(const EventUnconfServIndication & event);
			void whoHas(const EventUnconfServIndication & event);

			void eventNotification(
				LayerStack::Ptr layerStack,
				BACnetObjectIdentifierTag initiatingDeviceIdentifier,
				BACnetObjectIdentifierTag eventObjectIdentifier,
				ASN::BACnetTimeStamp timeStamp,
				ASN::BACnetNotifyType notifyType,
				ASN::BACnetEventState toState
				);

			template <class T>
			void servePropertyScalar(const ASN::BACnetPropertyIdentifier & propertyIdentifier, const T & tag, OptionMode optionMode = Required)
			{
				m_serverProperties[ propertyIdentifier ] = ServerPropertyBase::Ptr( new ServerPropertyScalar<T>(tag, optionMode == Optional) );
			}

			template <class T>
			void servePropertyArray(const ASN::BACnetPropertyIdentifier & propertyIdentifier, const SequenceOf<T> & tagArray, OptionMode optionMode = Required)
			{
				m_serverProperties[ propertyIdentifier ] = ServerPropertyBase::Ptr( new ServerPropertyArray<T>(tagArray, optionMode == Optional) );
			}

			unsigned long m_apduTimeoutParam;
			unsigned long m_apduSegmentTimeoutParam;
			unsigned char m_numberOfApduRetriesParam;
			BACnetObjectIdentifierTag m_objectIdentifier;
			CharacterStringTag m_objectName;
			ASN::BACnetObjectType m_objectType;
			ASN::BACnetDeviceStatus m_systemStatus;
			CharacterStringTag m_vendorName;
			UnsignedIntegerTag m_vendorIdentifier;
			CharacterStringTag m_modelName;
			CharacterStringTag m_firmwareRevision;
			CharacterStringTag m_applicationSoftwareVersion;
			UnsignedIntegerTag m_protocolVersion;
			UnsignedIntegerTag m_protocolRevision;
			ASN::BACnetServicesSupported m_protocolServicesSupported;
			ASN::BACnetObjectTypesSupported m_protocolObjectTypesSupported;
			SequenceOf<BACnetObjectIdentifierTag> m_objectList;
			UnsignedIntegerTag m_maxApduLengthAccepted;
			ASN::BACnetSegmentation m_segmentationSupported;
			UnsignedIntegerTag m_maxSegmentsAccepted;
			UnsignedIntegerTag m_apduSegmentTimeout;
			UnsignedIntegerTag m_apduTimeout;
			UnsignedIntegerTag m_numberOfApduRetries;
			SequenceOf<ASN::BACnetAddressBinding> m_deviceAddressBinding;
			UnsignedIntegerTag m_databaseRevision;

			typedef std::map<ASN::BACnetPropertyIdentifier, ServerPropertyBase::Ptr> ServerProperties;
			ServerProperties m_serverProperties;
	};


	class UnsolicitedAlarmHistorical
	{
		public:
			UnsolicitedAlarmHistorical(const std::string & equipmentAddress, const std::string & historicalAddress);
			~UnsolicitedAlarmHistorical();

			void setRecord(const std::string & itemDataAddress, const std::string & itemBlocAddress, bool value, _DEVIO_TIME time, USHORT state);

			static const std::string alarmAddress;
			static const std::string eventAddress;

		private:
			HANDLE m_historicalHandle;
	};

} }

#endif // _bacnetie_ServerDeviceObject_h_
