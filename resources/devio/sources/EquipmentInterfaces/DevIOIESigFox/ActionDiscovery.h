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
	typedef std::pair <int,std::string> devicesDeplaced_Pair;
	typedef std::map<int,std::string>::iterator idevicesDeplaced;
	typedef std::pair<std::string,int> devicesCreated_Pair;
	typedef std::map<std::string,int>::iterator idevicesCreated;
	typedef std::map<std::string,s_DEVICE_INFO>::iterator ideviceTypeInfo;
	typedef std::pair<std::string,s_DEVICE_INFO> deviceTypeInfo_Pair;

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
			void encodeCallBack(json_spirit::mArray * callBacks);
			void AckRequestWithError(USHORT usError);
			void AckRequestWithFailed();
			void AckRequestWithHttpError(long httpError);
			void insertParameterDevice(std::string currentDevice,json_spirit::mObject obj);
			void flushIODevice(std::string currentDevice,USHORT usError);
			Result subActionHttpCheckDeviceType(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpCreateGarbage(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpCreateDeviceType(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpUpDateDeviceType(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpGetDeviceAssociated(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpGetDeviceInformation(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpDeleteDeviceType(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpBulkEditForGarbage(Result subActionResult, ActionHttp & subAction);	
			Result subActionHttpBulkEditForDeviceType(Result subActionResult, ActionHttp & subAction);	
			Result subActionHttpBulkCreateForDeviceType(Result subActionResult, ActionHttp & subAction);
			Result subActionTimer(Result subActionResult, ActionTimer & subAction);	
			Result subActionHttpCheckingBulkCreate(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpcallbacksListForDelete(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpcallbackDelete(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpcallbackCreation(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpcallbacksList(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpDownLinkSelection(Result subActionResult, ActionHttp & subAction);
			std::string m_deviceTypeId;
			std::string m_garbageId;
			std::string m_group;
			std::string m_contractId;
			std::string m_callbackType;
			bool m_enableCallBack;
			std::string m_jobId;
			std::list<std::string> m_devicesForGarbage;
			std::list<std::string> m_devicesToFind;
			std::list<std::string> m_devicesToDeplace;
			std::map<int,std::string> m_devicesDeplaced;
			std::list<std::string> m_devicesToCreate;
			std::map<std::string,int> m_devicesCreated;
			std::string m_currentDevice;
			std::map<std::string,s_DEVICE_INFO>  m_deviceTypeInfo;
			std::list<std::string> m_callbacksToDelete;
			std::list<std::string> m_devicesforCallback;
			DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> m_discoveryRequest;

			void insertblocInfoData(s_DEVICE_INFO* deviceData, bool bFr);
			void insertblocDownlinkData(s_DEVICE_INFO* deviceData, bool bFr);

	};

} }

#endif
