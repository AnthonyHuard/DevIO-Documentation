//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2018					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _LoRaWANIE_ActionDiscovery_h_
#define _LoRaWANIE_ActionDiscovery_h_

#include "Action.h"
#include "ActionHttp.h"
#include "Interface.h"

namespace DevIO { namespace LoRaWANIE
{
	class ActionDiscovery : public Action
	{
		public:
			typedef std::map<std::string, bool>::iterator idownLinkInfo;
			typedef std::pair<std::string, bool> downLinkInfo_Pair;
			typedef std::map<std::string, s_DEVICE_INFO> DeviceInfoMap;
			typedef std::list<std::string> DeviceList;

			ActionDiscovery(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest);

			DevIO::kit::DiscoveredEquipment m_discoveredEquipment;

		protected:

			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			USHORT DiscoveryLoRaWan();
			Result DiscoveryLoRaWan(Interface::Parameters discoType);
			USHORT getDevicesOfFile(Interface::Parameters discoType);
			USHORT insertData(s_DEVICE_INFO& deviceData);
			void insertBlocDownlinkData(s_DEVICE_INFO& deviceData, bool bFr);
			void insertMQTTRCNXData();
			void AckRequestWithError(USHORT usError);
			void AckRequestWithFailed();
			void AckRequestWithHttpError(long httpError);
			void flushIODevice(s_DEVICE_INFO deviceInfo, USHORT usError);

			USHORT addOrUpdateParameters(s_DEVICE_INFO* deviceData, const std::string& equipmentAddress);
			USHORT DeleteParameters(std::string devEUI);

			Result subActionGetClusterCompleted(Result subActionResult, ActionHttp & subAction);
			Result subActionGetEndDeviceCompleted(Result subActionResult, ActionHttp & subAction);
			Result subActionCreateDeviceCompleted(Result subActionResult, ActionHttp & subAction);

			// WMC
			Result wmcGetClusterId();
			Result wmcGetEndDevice(s_DEVICE_INFO deviceInfo);
			Result wmcCreateDevice(s_DEVICE_INFO deviceInfo);

			bool isFr();
			bool oneDevicedownlink();
			DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> m_discoveryRequest;

			DeviceInfoMap m_deviceInfos;
			std::map<std::string, bool>	m_downLinkInfo;
	};
}}
#endif