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

#ifndef _bacnetie_Equipment_h_
#define _bacnetie_Equipment_h_

#include "BACnetIE/EquipmentId.h"
#include "BACnetIE/LayerStack.h"
#include "BACnetIE/Action.h"
#include "BACnetIE/ApplicationLayerTsm.h"
#include "BACnetIE/NetworkLayer.h"
#include "BACnetIE/FixedPartApdu.h"
#include "BACnetIE/Version.h"
#include "DevIoKitMemory.h"
#include "DevIoKitTime.h"

#include <queue>

namespace DevIO { namespace BACnetIE
{

	class EventTimerEquipment;
	class EventTimerEquipmentInactivity;
	class EventUnconfServIndication;
	class EventConfServConfirmPositive;
	class EventConfServConfirmNegativeError;
	class EventConfServConfirmNegativeStatus;
	class EventRejectIndication;
	class EventAbortIndication;
	class EventRequestChannelSC;

	class Equipment
	{
		public:
			typedef DevIOSharedPtr<Equipment> Ptr;
			typedef std::queue<Action::Ptr> ActionQueue;

			Equipment(const EquipmentId & aId);
			~Equipment();

			bool setLayerStack(const LayerStack::Ptr & layerStack);
			void resetLayerStack(const LayerStack::Ptr& layerStack);
			LayerStack::Ptr layerStack() const;

			bool connected() const;
			void setConnected(bool connected);

			const std::string & equipmentParameters() const;
			bool setEquipmentParameters(PUCHAR pszEquipmentParameters);

			unsigned long inactivityTimeout() const;
			unsigned char proposedWindowSize() const;
			unsigned long blocMaxSize() const;
			unsigned long discoMaxSize() const;
			bool discoBloc() const;
			unsigned long discoveryDataPeriod() const;
			unsigned long discoveryHistoAlarmPeriod() const;
			unsigned short discoveryStringSize() const;

			Address deviceObjectAddress() const;
			void setDeviceObjectAddress(Address aDeviceObjectAddress);

			void setIP(const std::string& equipmentCallAddress);
			void setHubUrlEndpointF(const std::string& equipmentCallAddress);

			bool direct() const { return m_direct; }
			bool addressResolution() const { return m_addressResolution; }

			Address urlEndpointAddressP() const;
			void setUrlEndpointAddressP(Address aurlEndpointAddressP);

			Address urlEndpointAddressF() const;
			void setUrlEndpointAddressF(Address aurlEndpointAddressF);

			bool closeSecureConnexion() const
				{ return m_closeSecureConnexion;}

			bool currentUser() const;
			bool acceptUntrusted() const;
			std::string certName() const;

			std::string ipAndPort() const { return m_ipAndPort; }

			unsigned long instanceNumber() const;
			void setInstanceNumber(unsigned long aInstanceNumber);

			const ProtocolVersion & protocolVersion() const;
			void setProtocolVersion(ProtocolVersion aProtocolVersion);

			unsigned short vendorIdentifier() const;
			void setVendorIdentifier(unsigned short aVendorIdentifier);

			unsigned short maxApduLengthAccepted() const;
			void setMaxApduLengthAccepted(unsigned short aMaxApduLengthAccepted);

			unsigned long maxSegmentsAccepted() const;
			void setMaxSegmentsAccepted(unsigned long aMaxSegmentsAccepted);

			bool targetOfUnconfServIndication() const;
			void setTargetOfUnconfServIndication(bool rhs);

			void startTimer(unsigned long delay);
			void stopTimer();

			void startAction(Action * pAction);
			bool isUnneeded() const;

			ApplicationLayerTsm::Id CONF_SERV_request(	ASN::BACnetConfirmedServiceChoice::ValueType serviceChoice,
														const std::string & serviceRequest,
														NetworkLayer::Priority priority = NetworkLayer::Normal );

			void ABORT_request(	const ApplicationLayerTsm::Id & tsmId,
								ASN::BACnetAbortReason::ValueType abortReason );

			void processEvent(const EventTimerEquipmentInactivity & event);
			void processEvent(const EventTimerEquipment & event);
			void processEvent(const EventUnconfServIndication & event);
			void processEvent(const EventConfServConfirmPositive & event);
			void processEvent(const EventConfServConfirmNegativeError & event);
			void processEvent(const EventConfServConfirmNegativeStatus & event);
			void processEvent(const EventRejectIndication & event);
			void processEvent(const EventAbortIndication & event);
			void processEvent(const EventRequestChannelSC& event);

			void unsollDisconnection();

			const EquipmentId id;
			bool discoWithDesc();
			bool discoIhdc();
			bool discoNoEventState();

		private:
			void startNextAction();
			void timerTimeout(const DevIOTimerEvent & event);
			void inactivityTimerTimeout(const DevIOTimerEvent & event);
			void startInactivityTimer();
			void stopInactivityTimer();

			LayerStack::Ptr m_layerStack;
			bool m_connected;
			std::string m_equipmentParameters;
			std::string m_certName;
			std::string m_ipAndPort;
			std::string m_path;
			unsigned long m_inactivityTimeout;
			unsigned char m_proposedWindowSize;
			unsigned long m_blocMaxSize;
			unsigned long m_discoMaxSize;
			bool m_discoBloc;
			unsigned long m_discoveryDataPeriod;
			unsigned long m_discoveryHistoAlarmPeriod;
			unsigned short m_discoveryStringSize;
			Address m_deviceObjectAddress;
			Address m_urlEndpointAddressP;
			Address m_urlEndpointAddressF;
			unsigned long m_instanceNumber;
			ProtocolVersion m_protocolVersion;
			unsigned short m_vendorIdentifier;
			unsigned short m_maxApduLengthAccepted;
			unsigned long m_maxSegmentsAccepted;
			bool m_targetOfUnconfServIndication;
			bool m_discoWithDesc;
			bool m_discoIhdc;
			bool m_discoNoEventState;
			bool m_currentUser;
			bool m_acceptUntrusted;
			bool m_direct;
			bool m_addressResolution;
			bool m_closeSecureConnexion;
			DevIOTimer * m_timer;
			DevIOTimer * m_inactivityTimer;

			ActionQueue m_actions;
	};

} }

#endif // _bacnetie_Equipment_h_
