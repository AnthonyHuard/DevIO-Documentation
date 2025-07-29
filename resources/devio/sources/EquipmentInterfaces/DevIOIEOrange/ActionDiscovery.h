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

#ifndef _orangeie_ActionDiscovery_h_
#define _orangeie_ActionDiscovery_h_

#include "Action.h"
#include "ActionHttp.h"
#include "Equipment.h"

#define MAX_SIZE_LINE_FILE_IMPORT 2048
namespace DevIO { namespace OrangeIE
{
	class ActionDiscovery : public Action
	{
		public:
			typedef std::pair <std::string, int> refIndex_Pair;
			typedef std::pair <int, std::string> otherline_Pair;
			typedef std::map< std::string, int>::iterator irefIndex;
			typedef std::map< int, std::string>::iterator iotherline;
			typedef std::map<std::string, DEVICE_INFO>::iterator idevicesInfo;
			typedef std::pair<std::string, DEVICE_INFO> devicesInfo_Pair;
			typedef std::map<std::string, bool>::iterator idownLinkInfo;
			typedef std::pair<std::string, bool> downLinkInfo_Pair;

			ActionDiscovery(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest);
			Equipment & equipment() const;
			DevIO::kit::DiscoveredEquipment discoveredEquipment;

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();

		private:
			USHORT getDevicesOfFile();
			USHORT insertData(DEVICE_INFO* deviceInfo);
			bool isFr();
			bool oneDevicedownlink();
			void flushIODevice(DEVICE_INFO deviceInfo, USHORT usError);
			void AckRequestWithError(USHORT usError);
			void AckRequestWithFailed();
			void AckRequestWithHttpError(long httpError);
			void interfacesJson(json_spirit::mArray& intrfArray,const std::string& appeui,const std::string& deveui,
								const std::string& profile,const std::string appkey,const std::string& activationType,
								const std::string& connector, const std::string& deviceStatus, std::string& cnxOptions);
			void groupJson(json_spirit::mObject& group,const std::string& groupId, const std::string& groupPath);
			void definitionJson(json_spirit::mObject& definition,const std::string& appeui,const std::string& deveui,
								const std::string& profile,const std::string appkey,const std::string& activationType);
			void getJsonParam(std::string& param,std::string& param1, std::string& param2);
			void propertiesJson(std::string& propertiesList, json_spirit::mObject& properties);
			void insertblocDownlinkData(DEVICE_INFO* deviceInfo, bool bFr);
			void insertMQTTRCNXData();

			USHORT addOrUpdateParameters(DEVICE_INFO* deviceData, const std::string& equipmentAddress);
			USHORT DeleteParameters(std::string devEUI);

			Result subActionHttpGetDeviceInformation(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpCheckDevices(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpCreateDevice(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpUpDateDevice(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpUpDateDeviceInterface(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpDeleteDevice(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpDeleteInterface(Result subActionResult, ActionHttp& subAction);
			Result subActionHttpGetConnectorNode(Result subActionResult, ActionHttp& subAction);

			Result createDevice(DEVICE_INFO& deviceInfo);
			Result updateDevice(DEVICE_INFO& deviceInfo);
			Result deleteDevice(DEVICE_INFO& deviceInfo);
			Result deleteInterface(DEVICE_INFO& deviceInfo);
			Result updateDeviceInterface(DEVICE_INFO& deviceInfo);
			Result getConnectorNode(DEVICE_INFO& deviceInfo);
			Result getDevices();
			Result discoverDevices();

			DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> m_discoveryRequest;

			std::map<std::string, DEVICE_INFO> m_devicesToCreate;
			std::map<std::string, bool>	m_downLinkInfo;
			std::list<DEVICE_INFO> m_devicesCreated;
			std::list<DEVICE_INFO> m_devicesTodelete;

			ULONG m_offset;
			USHORT m_state;
	};
}}
#endif