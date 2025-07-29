//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _sigfox_ActionDiscovery_h_
#define _sigfox_ActionDiscovery_h_

#include "Action.h"
#include "ActionHttp.h"
#include "ActionTimer.h"

namespace DevIO { namespace SigFoxIE
{

	struct s_DEVICE_INFO{
		std::string deviceID;
		std::string GatewayOrDeviceId;
		std::string FullAddress;
		std::string PAC;
		std::string Model;
		std::string coeffA;
		std::string coeffB;
		std::string parameters;
		std::string	productCertificate;
		bool bUpdateModel;
		std::set<byte> Slaves;
		DevIO::kit::DiscoveredBloc info;
		DevIO::kit::DiscoveredBloc bloc;
		DevIO::kit::DiscoveredBloc downLink;
		DevIO::kit::DiscoveredHistorical histo;
	};
	typedef std::map< std::string,int>::iterator irefIndex;
	typedef std::map< int,std::string>::iterator iotherline;
	typedef std::pair <std::string,int> refIndex_Pair;
	typedef std::pair <int,std::string> otherline_Pair;
	typedef std::map<std::string,s_DEVICE_INFO>::iterator ideviceTypeInfo;
	typedef std::pair<std::string,s_DEVICE_INFO> deviceTypeInfo_Pair;
	typedef std::pair<std::string, std::string> garbages_Pair;

	class ActionDiscovery : public Action
	{
		#define MAX_SIZE_LINE_FILE_IMPORT 2048
		public:
			ActionDiscovery(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest);

			Equipment & equipment() const;

			DevIO::kit::DiscoveredEquipment discoveredEquipment;

		protected:

			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			USHORT getDevicesOfFile();
			bool isFr();
			USHORT insertData(s_DEVICE_INFO* deviceData);
			bool CallBackWorks();
			bool DownlinkWorks();
			void AckRequestWithError(USHORT usError);
			void AckRequestWithFailed();
			void AckRequestWithHttpError(long httpError);
			void insertParameterDevice(std::string currentDevice,json_spirit::mObject obj);
			void flushIODevice(std::string currentDevice,USHORT usError);
			Result subActionHttpGetDeviceTypeList(Result subActionResult, ActionHttp & subAction);
			Result CreateGarbage();
			Result CreateDeviceType();
			Result UpDateDeviceType();
			Result GetDeviceAssociated();
			Result GetDeviceInformation();
			Result DeleteDeviceType();
			Result TransferDevicesToTheGarbage();
			Result TransferDevicesToTheDeviceType();
			Result CreateDevicesToTheDeviceType();
			Result GetCallbacksList();
			Result DeleteCallback();
			Result CreateCallBack();
			Result CreateDataAdvancedCallBack();
			Result CreateDownAckCallBack();
			Result SelectDownLinkCallBack();
			Result subActionHttpCreateGarbage(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpCreateDeviceType(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpUpDateDeviceType(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpGetDeviceAssociated(Result subActionResult, ActionHttp & subAction);
			Result subActionTimerTransferForGarbage(Result subActionResult, ActionTimer & subAction);
			Result subActionHttpCheckingTransferForGarbage(Result subActionResult, ActionHttp & subAction);						
			Result subActionHttpGetDeviceInformation(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpDeleteDeviceType(Result subActionResult, ActionHttp & subAction);			
			Result subActionHttpBulkTransferForGarbage(Result subActionResult, ActionHttp & subAction);	
			Result subActionHttpBulkTransferForDeviceType(Result subActionResult, ActionHttp & subAction);	
			Result subActionTimerTransferForDeviceType(Result subActionResult, ActionTimer & subAction);
			Result subActionHttpCheckingTransferForDeviceType(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpBulkCreateForDeviceType(Result subActionResult, ActionHttp & subAction);
			Result subActionTimerCreateForDeviceType(Result subActionResult, ActionTimer & subAction);	
			Result subActionHttpCheckingBulkCreate(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpcallbacksListForDelete(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpcallbackDelete(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpcallbackCreation(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpDataAdvancedcallbackCreation(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpDownLinkSelection(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpDownAckCallBackCreation(Result subActionResult, ActionHttp & subAction);
			std::string m_deviceTypeId;
			std::string m_garbageId;
			std::string m_group;
			std::string m_contractId;
			std::string m_callbackType;
			std::string m_callBackId;
			bool m_enableCallBack;
			std::string m_jobId;
			std::list<std::string> m_devicesForGarbage;
			std::list<std::string> m_devicesToFind;
			std::list<std::string> m_devicesToDeplace;
			std::list<std::string> m_devicesDeplaced;
			std::list<std::string> m_devicesToCreate;
			std::list<std::string> m_devicesCreated;
			std::string m_currentDevice;
			std::map<std::string,s_DEVICE_INFO>  m_deviceTypeInfo;
			std::map<std::string, std::string> m_garbages;
			std::list<std::string> m_callbacksToDelete;
			std::list<std::string> m_devicesforCallback;
			std::list<std::string> m_devicesTodelete;
			DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> m_discoveryRequest;

			void insertblocInfoData(s_DEVICE_INFO* deviceData, bool bFr);
			bool insertblocDownlinkData(s_DEVICE_INFO* deviceData, bool bFr);

			USHORT addOrUpdateParameters(s_DEVICE_INFO* deviceData, const std::string& equipmentAddress);
			USHORT DeleteParameters(std::string deviceID);

	};

} }

#endif
