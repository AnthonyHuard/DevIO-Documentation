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

#ifndef _sigfox_ActionDiscoveryReOrg_h_
#define _sigfox_ActionDiscoveryReOrg_h_

#include "ActionDiscovery.h"

namespace DevIO { namespace SigFoxIE
{
	class MODEL_INFO{
		public:
		MODEL_INFO(s_DEVICE_INFO adevice);
		std::string Model;
		std::string ModelName;
		std::string	productCertificate;
		std::string devicetypeId;
		std::string biDirCallBackID;
		bool bUpdateModel;
		std::list<std::string> devicesToResume;
		std::list<std::string> devicesResumed;
		std::list<std::string> devicesToSuspend;
		std::list<std::string> devicesSuspended;
		std::list<std::string> devicesToDeplace;
		std::list<std::string> devicesDeplaced;
		std::list<std::string> devicesToCreate;
		std::list<std::string> devicesCreated;
		bool bDownlink;
		std::list<std::string> callbacksToDelete;
		std::string suspendJobId;
		std::string resumeJobId;
		std::string transfertJobId;
		std::string createJobId;
	};
	namespace Job {

		enum {
			transfert = 0,		
			create = 1,	  
			suspend = 2,
			resume = 3
		};
	};

	typedef std::map<std::string,MODEL_INFO>::iterator itModelInfo;
	typedef std::pair<std::string,MODEL_INFO> ModelInfo_Pair;

	class ActionDiscoveryReOrg : public ActionDiscovery
	{
			public:
				ActionDiscoveryReOrg(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest);

			protected:			
				virtual std::string traceName() const;
				virtual Result start();
				void initModelsList();
				Result CheckModel();
				Result subActionHttpCheckingModelDeviceType(Result subActionResult, ActionHttp & subAction);
				Result CreateModelDeviceType();
				Result subActionHttpCreateModelDeviceType(Result subActionResult, ActionHttp & subAction);
				Result CreateModelUPLINKCallBack();
				Result subActionHttpModelUPLINKCallBackCreation(Result subActionResult, ActionHttp & subAction);
				Result CreateModelBIDIRCallBack();
				Result subActionHttpModelBIDIRCallBackCreation(Result subActionResult, ActionHttp & subAction);
				Result SelectModelDownLinkCallBack();
				Result subActionHttpModelDownLinkSelection(Result subActionResult, ActionHttp & subAction);
				Result CreateModelDownAckCallBack();
				Result subActionHttpModelDownAckCallBackCreation(Result subActionResult, ActionHttp & subAction);
				Result UpDateModelDeviceType();
				Result  subActionHttpUpDateModelDeviceType(Result subActionResult, ActionHttp & subAction);
				Result GetModelCallbacksList();
				Result  subActionHttpModelCallbacksList(Result subActionResult, ActionHttp & subAction);
				Result DeleteModelCallback();
				Result  subActionHttpDeleteModelCallback(Result subActionResult, ActionHttp & subAction);
				Result checkingAlldevice();
				Result GetDeviceInformation();
				Result subActionHttpGetDeviceInformation(Result subActionResult, ActionHttp & subAction);
				Result GetTheReserveOfTokens();
				Result subActionHttpGetTheReserveOfTokens(Result subActionResult, ActionHttp & subAction);
				Result TransferDevicesForReplaces();
				Result subActionHttpTransferDevicesForReplaces(Result subActionResult, ActionHttp & subAction);
				Result checkingJobTransferForReplaces();
				Result subActionHttpcheckingJobTransferForReplaces(Result subActionResult, ActionHttp & subAction);
				Result subActionTimerReCheckingJobTransferForReplaces(Result subActionResult, ActionTimer & subAction);
				Result ReplaceDevices();
				Result subActionHttpReplaceDevices(Result subActionResult, ActionHttp & subAction);
				Result AbortReplace();
				Result CreateJobs();
				Result SuspendDevices();
				Result subActionHttpSuspendDevices(Result subActionResult, ActionHttp & subAction);
				Result ResumeDevices();
				Result subActionHttpResumeDevices(Result subActionResult, ActionHttp & subAction);
				Result TransferDevicesToModelDeviceType();
				Result subActionHttpTransferDevicesToModelDeviceType(Result subActionResult, ActionHttp & subAction);
				Result CreateDevicesToModelDeviceType();
				Result subActionHttpCreateDevicesToModelDeviceType(Result subActionResult, ActionHttp & subAction);
				Result CheckingJobs();
				Result subActionTimerReCheckingJobs(Result subActionResult, ActionTimer & subAction);
				std::set<std::string> lastCheckJobs;
				Result checkingJob(int aJob);
				Result subActionHttpcheckingSuspendJob(Result subActionResult, ActionHttp & subAction);
				Result subActionHttpcheckingResumeJob(Result subActionResult, ActionHttp & subAction);
				Result subActionHttpcheckingTransfertJob(Result subActionResult, ActionHttp & subAction);
				Result subActionHttpcheckingCreateJob(Result subActionResult, ActionHttp & subAction);

				bool ThereAreJobs();
				std::map<std::string,MODEL_INFO>  m_ModelsInfo;
				itModelInfo GetDeviceModelIt(std::string adevice);
				itModelInfo itCurrentModel;

				std::string transfertJobIdForReplace;
				std::list<std::string> m_destinationDevicesCanBeReplaced;
				std::multimap<unsigned long long,std::string> TokenOrderMap;
				std::map<std::string, std::string> m_DevicesToBeReplaced;
	};

}}

#endif