#include "DevioIETrendMutex.h"
#include "DevioIETrendStateMachine.h"
#include "DevioIETrendRequest.h"



#define DISCOVERY_NB_DATA_MAX 5

enum
{
	IQ_TIME_EQUAL,
	IQ_TIME_UPPER,
	IQ_TIME_LOWER,
};

struct sIq2Periode
{
	USHORT usStartHour;
	USHORT usStartMinute;
	USHORT usStopHour;
	USHORT usStopMinute;
};

struct sIq2Day
{
	sIq2Periode dayPeriode[3];
};

struct sIq2ExceptDays
{
	sIq2Day exceptDay[5];
};
struct sIq2Weeks
{
	sIq2Day day[14];
};
struct sIq2Plannings
{
	sIq2Weeks weeks[5];
};
struct sIq2Calendar
{
	USHORT usStartDay;
	USHORT usStartMonth;
	USHORT usStopDay;
	USHORT usStopMonth;
	BOOL useExecptday[5];
};
struct sIq2Calendars
{
	sIq2Calendar calendar[20];
};
struct sIq2Phs
{
	sIq2ExceptDays exceptDays;
	sIq2Plannings  plannings;
	sIq2Calendars  calendars;
};
ref struct sSendIQ3Ph
{
	System::String ^DataSend;
	Trend::TccSuite::TccServer::tcMsgClass MsgClassSend;
};

ref class ProgContext
{

	PDEVIO_TIME_ZONE_FILE_ORDER			*ppsZoneFileOrderWrite;
	PDEVIO_TIME_ZONE_PLANNING			psCurrentPlanning;
	PDEVIO_TIME_ZONE_DAY					psCurrentPlanningDay;
	PDEVIO_TIME_ZONE_TIME_PERIOD				psCurrentPlanningDayTimePeriod;
	PDEVIO_TIME_ZONE_EXCEPTION_PERIOD		psCurrentPlanningException;
	PDEVIO_TIME_ZONE_DAY						psCurrentPlanningExceptionDay;
	PDEVIO_TIME_ZONE_TIME_PERIOD					psCurrentPlanningExceptionDayTimePeriod;
	System::String ^Iq2Z1Name;
	System::String ^Iq2Z2Name;
	System::String ^Iq2Z3Name;
	System::String ^Iq2Z4Name;
	System::String ^Iq2Z5Name;

	sIq2Phs *Iq2Phs;
	
	public : 
	Trend::TccSuite::TccServer::tcMsgClass MsgClass;
	USHORT usStateReadFile;
    USHORT usVersion; 
	bool bIq3;
	List<System::String^> ListDiscoveryIq3Ph;
	bool bCountPhIq3;
	bool bPhIq3;
	bool bLastPhIq3;
	List<System::String^> ListDiscoveryIq2Ph;
	bool bPhIq2;
	bool bNamePhIq2;
	bool bLastPhIq2;
	List<sSendIQ3Ph^> EncodedIq3PhV3;
	List<sSendIQ3Ph^> EncodedIq3PhV1;
	USHORT EncodeIq3PhV3ToSend();
	USHORT EncodeIq3PhV1ToSend();
	
	USHORT usIoCtrl;

	System::String^ EncodeProgPartToSend(PUSHORT pusError,BOOL bIQ3);
	bool CurrentPartNext();
	USHORT CountPH(PDEVIO_SRV_FILE pSrvFile, System::String^ DataReceive);
	USHORT DecodePhIQ3V1(PDEVIO_SRV_FILE pSrvFile, System::String^ DataReceive);
	USHORT DecodePhIQ3V3(PDEVIO_SRV_FILE pSrvFile, System::String^ DataReceive);
	USHORT DecodeProgNameIQ2(System::String^ DataReceive);
	USHORT DecodePhIQ2(System::String^ DataReceive);
	USHORT DecodeCalendarIQ2(System::String^ DataReceive);
	USHORT finalysePhsIq2(PDEVIO_SRV_FILE pSrvFile);
	USHORT finalysePhsIq3(PDEVIO_SRV_FILE pSrvFile);

	bool FoundFirstData();
	void ChangeIn24(PDEVIO_TIME_ZONE_FILE_ORDER psZoneFileOrder);
	void ChangeIn00(PDEVIO_TIME_ZONE_FILE_ORDER psZoneFileOrder);
	
	

	ProgContext(PDEVIO_SRV_FILE pSrvFile, bool abIq3);

	void Free(void);

	

};




ref class DiscovHistoAlarms
{
	public :
	_DEVIO_DATA *psDevioData;
	USHORT usDevioDataType;

	DiscovHistoAlarms(_DEVIO_DATA sDevioData,USHORT usObjectType)
	{
		psDevioData = new _DEVIO_DATA();
		memcpy(psDevioData,&sDevioData,sizeof(_DEVIO_DATA));
		usDevioDataType = usObjectType;
	};


};


ref class entityDiscov
{
	public:
	_DEVIO_DATA *psDevioData;
	_DEVIO_HISTORICAL_DATA *psDevioHisto;
	_DEVIO_HISTORICAL_LINK *psDevIOHistoricalLink;
	USHORT usDataType;
	USHORT usNumberOfOthersParameters;
	DEVIO_DISCOVERY_OTHERS_PARAMETERS	*psOthersParameters;
	ULONG ulInfoFlags;

	void trace()
	{
		if(psDevioData)
		{
			DevIOScreenMsg(DEVIO_SCR_WHITE,"\npsDevioData name %s @ %s",psDevioData->sHeader.aucName,psDevioData->sHeaderIO.aucAddress);
		}
		if((psOthersParameters)&&(usNumberOfOthersParameters))
		{
			USHORT usCmp;
			for(usCmp = 0;usCmp < usNumberOfOthersParameters;usCmp++)
			{
				DevIOScreenMsg(DEVIO_SCR_WHITE,"\npsOthersParameters[%d] type %d, val %s",usCmp,psOthersParameters[usCmp].usID,psOthersParameters[usCmp].pszValue);
			}

		}
		if(psDevioHisto)
		{
			DevIOScreenMsg(DEVIO_SCR_WHITE,"\npsDevioHisto name %s @ %s",psDevioHisto->sHeader.aucName,psDevioHisto->sHeaderIO.aucAddress);
		}
		if(psDevIOHistoricalLink)
		{
			DevIOScreenMsg(DEVIO_SCR_WHITE,"\npsDevIOHistoricalLink name %s @ %s",psDevIOHistoricalLink->aucName,psDevIOHistoricalLink->aucDataAddress);
		}
	}

	entityDiscov(_DEVIO_DATA* psDevioDataCons,USHORT usNumberOfOthersParametersCons,DEVIO_DISCOVERY_OTHERS_PARAMETERS	*psOthersParametersCons,ULONG aInfoFlags,USHORT usDataTypeCons)
	{
		psDevIOHistoricalLink = NULL;
		psDevioHisto = NULL;
		usDataType = usDataTypeCons; 
		psDevioData = new _DEVIO_DATA();
		psOthersParameters = (DEVIO_DISCOVERY_OTHERS_PARAMETERS* )new char[sizeof(DEVIO_DISCOVERY_OTHERS_PARAMETERS)* (USHORT) DEVIO_ID_PARAMETER_MAX];
		memcpy(psDevioData,psDevioDataCons,sizeof(_DEVIO_DATA));
		usNumberOfOthersParameters = usNumberOfOthersParametersCons;
		ulInfoFlags = aInfoFlags;
		USHORT usCount;
		for(usCount=0;usCount<usNumberOfOthersParameters;usCount++)
		{
			psOthersParameters[usCount].usID = psOthersParametersCons[usCount].usID;
			psOthersParameters[usCount].pszValue = (PSZ) new char[(strlen(psOthersParametersCons[usCount].pszValue))+1];
			if(psOthersParameters[usCount].pszValue)
				strcpy((PSZ) psOthersParameters[usCount].pszValue,(char *)psOthersParametersCons[usCount].pszValue);
			
		}
		
	}
	entityDiscov(_DEVIO_DATA* psDevioDataCons,_DEVIO_HISTORICAL_DATA *psDevioHistoCons,_DEVIO_HISTORICAL_LINK *psDevIOHistoricalLinkCons,USHORT usNumberOfOthersParametersCons,DEVIO_DISCOVERY_OTHERS_PARAMETERS	*psOthersParametersCons,ULONG aInfoFlags,USHORT usDataTypeCons)
	{
		psDevIOHistoricalLink = new _DEVIO_HISTORICAL_LINK();
		psDevioHisto = new _DEVIO_HISTORICAL_DATA();
		psOthersParameters = NULL;
		usDataType = usDataTypeCons; 
		psDevioData = NULL;
		if(psDevioDataCons)
		{
			psDevioData = new _DEVIO_DATA();
			memcpy(psDevioData,psDevioDataCons,sizeof(_DEVIO_DATA));
		}
		memcpy(psDevioHisto,psDevioHistoCons,sizeof(_DEVIO_HISTORICAL_DATA));
		memcpy(psDevIOHistoricalLink,psDevIOHistoricalLinkCons,sizeof(_DEVIO_HISTORICAL_LINK));

		usNumberOfOthersParameters = usNumberOfOthersParametersCons;
		ulInfoFlags = aInfoFlags;
		psOthersParameters = (DEVIO_DISCOVERY_OTHERS_PARAMETERS* )new char[sizeof(DEVIO_DISCOVERY_OTHERS_PARAMETERS)* (USHORT) DEVIO_ID_PARAMETER_MAX];
		USHORT usCount;
		for(usCount=0;usCount<usNumberOfOthersParameters;usCount++)
		{
			psOthersParameters[usCount].usID = psOthersParametersCons[usCount].usID;
			psOthersParameters[usCount].pszValue = (PSZ) new char[(strlen(psOthersParametersCons[usCount].pszValue))+1];
			if(psOthersParameters[usCount].pszValue)
				strcpy((PSZ) psOthersParameters[usCount].pszValue,(char *)psOthersParametersCons[usCount].pszValue);
			
		}
	}

	void free()
	{
		if(psDevioHisto != NULL)
			delete psDevioHisto;
		if(psDevIOHistoricalLink != NULL)
			delete psDevIOHistoricalLink;
		if(psDevioData != NULL)
			delete psDevioData;
		if(psOthersParameters != NULL)
		{
			USHORT usCount;
			for(usCount=0;usCount<usNumberOfOthersParameters;usCount++)
			{
				delete psOthersParameters[usCount].pszValue;
			}
			delete psOthersParameters;
		}
	}

};



ref class DiscovContext
{
	public : 
	int iCurrentPartDiscovery;
	DEVIO_DISCOVERY_OBJECT_HANDLE	HandleEquipementDiscovery;
	DEVIO_DISCOVERY_OBJECT_HANDLE	HandleBlocHistoAlarms;
	DEVIO_DISCOVERY_OBJECT_HANDLE	HandleHistoAlarms;

	List<System::String^> ListHistoAlarmsDescription;
	List<System::UInt32> ListHistoAlarmsInfoFlags;
	List<System::String^> ListHistoAlarmsAddress;
	List<System::String^> ListSensor;	
	List<System::String^> ListDiscoveryRequest;
	List<entityDiscov^> SensorsDiscov;
	List<entityDiscov^> AL_SensorsDiscov;
	List<entityDiscov^> InputsDiscov;
	List<entityDiscov^> AL_InputsDiscov;
	List<entityDiscov^> SwitchsDiscov;
	List<entityDiscov^> DriversDiscov;
	List<entityDiscov^> AL_DriversDiscov;
	List<entityDiscov^>	KnobsDiscov;
	List<entityDiscov^> PlotsDiscov;

	bool bBlocSensor;

	DiscovContext()
	{
		iCurrentPartDiscovery = 0;
		HandleEquipementDiscovery = 0;
		HandleHistoAlarms = 0;
		HandleBlocHistoAlarms = 0;
		ListSensor.Clear();
		ListHistoAlarmsInfoFlags.Clear();
		ListHistoAlarmsDescription.Clear();
		ListHistoAlarmsAddress.Clear();
		ListDiscoveryRequest.Clear();
		bBlocSensor = FALSE;
	};

	void Free()
	{
		int iCmp;
		
		if(SensorsDiscov.Count != 0)
		{
			for(iCmp = 0;iCmp < SensorsDiscov.Count;iCmp++)
			{
				SensorsDiscov[iCmp]->free();
			}
			SensorsDiscov.Clear();
		}
		if(AL_SensorsDiscov.Count != 0)
		{
			for(iCmp = 0;iCmp < AL_SensorsDiscov.Count;iCmp++)
			{
				AL_SensorsDiscov[iCmp]->free();
			}
			AL_SensorsDiscov.Clear();
		}
		if(InputsDiscov.Count != 0)
		{
			for(iCmp = 0;iCmp < InputsDiscov.Count;iCmp++)
			{
				InputsDiscov[iCmp]->free();
			}
			InputsDiscov.Clear();
		}
		if(AL_InputsDiscov.Count != 0)
		{
			for(iCmp = 0;iCmp < AL_InputsDiscov.Count;iCmp++)
			{
				AL_InputsDiscov[iCmp]->free();
			}
			AL_InputsDiscov.Clear();
		}
		if(SwitchsDiscov.Count != 0)
		{
			for(iCmp = 0;iCmp < SwitchsDiscov.Count;iCmp++)
			{
				SwitchsDiscov[iCmp]->free();
			}
			SwitchsDiscov.Clear();
		}
		if(DriversDiscov.Count != 0)
		{
			for(iCmp = 0;iCmp < DriversDiscov.Count;iCmp++)
			{
				DriversDiscov[iCmp]->free();
			}
			DriversDiscov.Clear();
		}
		if(AL_DriversDiscov.Count != 0)
		{
			for(iCmp = 0;iCmp < AL_DriversDiscov.Count;iCmp++)
			{
				AL_DriversDiscov[iCmp]->free();
			}
			AL_DriversDiscov.Clear();
		}
		if(KnobsDiscov.Count != 0)
		{
			for(iCmp = 0;iCmp < KnobsDiscov.Count;iCmp++)
			{
				KnobsDiscov[iCmp]->free();
			}
			KnobsDiscov.Clear();
		}
		if(PlotsDiscov.Count != 0)
		{
			for(iCmp = 0;iCmp < PlotsDiscov.Count;iCmp++)
			{
				PlotsDiscov[iCmp]->free();
			}
			PlotsDiscov.Clear();
		}
	}
	void CreateHistoAlarmsBlocData(void);
	void CreateHistoAlarms(void);
};
ref class Record2
{
	public:
	System::String ^value;
	System::DateTime   ^dateTime;
	Record2(System::String ^aValue,System::DateTime ^aDateTime)
	{
		value = aValue;
		dateTime = aDateTime;
	}
};

ref class DevIOTrendIQ
{
	public:
	bool my_bErrorLastCnx;
	Trend::TccSuite::TcTuaC::Tua ^my_Tua; //pour le parametrage adresse equipement modem timeout etc...
	//difference avec heure locale
	short realLan;
	short my_sIQTimeEqualUpperLower; //0=equal 1 = upper 2 lower;
	System::TimeSpan my_IQTimediff;
	bool my_bConnectInProgress;
	bool my_bConnect;
	bool my_bTypeIQ3;
	bool my_bTypeIQeco32;
	bool my_bUseProtocolV2;
	USHORT usNBReceiveError;
	System::String ^my_iqAddress;
	System::String ^my_EquipmentParameter;
	DevIOTrendIQ(System::String ^aChannelAd, System::String ^aCallAd, System::String ^aEqAd, System::String ^aEquipmentParameter, System::String ^aEquipmentPassword);
	System::String ^fversion;
};



ref class DevIOTrendSite
{	
	public:
	// REAL TIME
	Trend::TccSuite::TccServer::tcFailureReason my_ReplyRcvd_aReason;
	System::String ^ my_ReplyRcvd_protocolstring;
	Trend::TccSuite::TccServer::tcMsgClass my_ReplyRcvd_aMsgClass;
	System::String ^ my_ReplyRcvd_Data;
	bool bTemporizeResponse;
	// HISTO
	int iCountNewLogDataaLogReceived;
	bool my_NewLogData_aLogReceived;
	bool my_currentProtocolV2;
	Trend::TccSuite::TpoLogA::tpLogErrors my_NewLogData_tpLogErrors;
	//non manadger à détruire
	P_STATEMACHINE_HANDLE my_StateMachine; //automate logicielle
	private:
	//---------------MANADGED à referencer ou positionner à nullptr---------------//
	DevIOTrendRequest 	^my_ReqCnxDcnx;
	DevIOTrendRequest   ^my_ReqRealTime;
	DevIOTrendRequest   ^my_ReqHisto;
	//Piles  
	Queue ^my_QueueReqCnxDcnx;
	Queue ^my_QueueReqRealTime;
	//Piles synchronisé de requetes
	Queue ^my_SyncQueueReqCnxDcnx;
	Queue ^my_SyncQueueReqRealTime;

	Trend::TccSuite::TccServer::TCCSiteCommunicator ^my_TccSiteCommunicator; //pour l'etat du dialogue avec l'equipement modem etc..
	Trend::TccSuite::TccServer::TCCSiteCommunicator::evConnectionStateDelegate ^my_ptrevConnectionState; //pour l'etat du dialogue avec l'equipement;
	Trend::TccSuite::TccServer::TCCDiagnosticMgr ^my_TccDiagnosticMgr; //pour tracer les echanges
	Trend::TccSuite::TccServer::TCCDiagnosticMgr::evFrameCameInFromCNCDelegate ^my_ptrevFrameCameInFromCNCEventHandler; //evenement trame entrante;
	Trend::TccSuite::TccServer::TCCDiagnosticMgr::evFrameGoneOutToCNCDelegate ^my_ptrevFrameGoneOutToCNCEventHandler;  //evenement trame sortante;
	Trend::TccSuite::TccServer::TCCRequestSender ^my_TccRequestsender; //pour le dialogue  READ WRITE
	Trend::TccSuite::TccServer::RequestPool ^my_RequestPool;
	Trend::TccSuite::TpoLogA::TplLogChannelEx ^my_TpuLog;	//pour les HISTO
	Trend::TccSuite::TccServer::TCCRequestSender::evReplyRcvdDelegate ^my_ptrReplyRcvd ;//pour reponse READ WRITE
	Trend::TccSuite::TpoLogA::TplLogChannelEx::LongHandProgressEventHandler ^my_ptrLongHandProgress; //pour la reception de l'histo
	Trend::TccSuite::TpoLogA::TplLogChannelEx::NewLogDataEventHandler ^my_ptrNewLogData;//pour la reception de l'histo
	//Retry connection
	USHORT usNbRetryCnx;
	// Auto découverte
	int *piCurrentPartDiscovery;
	DEVIO_DISCOVERY_OBJECT_HANDLE	HandleEquipementDiscovery;
	List<System::String^> ListSensor;
	bool bBlocSensor;

	DiscovContext ^ my_CtxDiscov;
	ProgContext	  ^ my_CtxProg;

	void ReplyRcvd(short theLan,short theOutstation ,System::String ^ theT1,System::String ^ theT2,System::String ^ theT3,System::String ^ Data,Trend::TccSuite::TccServer::tcMsgClass aMsgClass,Trend::TccSuite::TccServer::tcFailureReason theReason);
	void LongHandProgress(short aPercentDone);
	void NewLogData(bool aLogReceived, Trend::TccSuite::TpoLogA::tpLogErrors aReason);
	void evConnectionState(Trend::TccSuite::TccServer::tcConnState State);

	void evFrameCameInFromCNC(short aDest,short aSource,
		System::String ^aT1,System::String ^aT2,System::String ^aT3,
		Trend::TccSuite::TccServer::tcMsgClass aMsgClass,short aX1,short aX2,System::String ^aDataField);
	void evFrameGoneOutToCNC(short aDest,short aSource,
		System::String ^aT1,System::String ^aT2,System::String ^aT3,
		Trend::TccSuite::TccServer::tcMsgClass aMsgClass,short aX1,short aX2,System::String ^aDataField);
	//HISTO2
	int my_iPlotNumber;
	int my_iPeriod;
	bool my_firstTrameHisto2;
	int  DecodeHisto2(void);
	void GetHisto2Period(void);
	int my_EnumPeriod;
	int my_NumberOfRecord;
	unsigned int my_LastRecord;
	List<System::String^> ListHisto2Requests;
	List<Record2^> Records;
	System::DateTime ^my_DateTimeIEcontext;
	System::DateTime ^my_DateTimeLastRecord;
	System::DateTime ^GetHisto2Time( System::String ^strTime);
	int my_NbValueWanted;
	int CalculNumValueWanted2(void);
	void EncodeDataToReadForHisto2(void);
	void SendRecord2(PDEVIO_SRV_HISTORICAL pSrvHistorical);
	//non manadger à détruire
	DevIOIETrendMutex *my_StateMachineMutex;//< Protection du compteur de référence
	//peek info
	int GetEvtReqCnxDcnx(void);
	int GetEvtReqRealTime(void);
	//extraction de request
	void DepileReqCnxDcnx(void);
	void DepileReqRealTime(void);
	bool		  foundIQLastErrorCnx(PSZ pszAddEq);

	public:
	USHORT usProtoStringCount;		
	System::String ^my_ChannelAddress;
	System::String ^my_CallAddress;
	List<DevIOTrendIQ^> ListIQs;
	DevIOTrendIQ ^ getCurrentIQ(System::String^ IqAdd);

	//non manadger à détruire
	PSZ my_pszChannelInterfaceName;			//info nom de l'interface channel
	//Injection de request
	void EmpileReqCnxDcnx(PSZ pszSrc,PVOID pReq,USHORT usRidReq,ULONG ulLengthReq,USHORT usPriorityReq);
	void EmpileReqRealTime(PSZ pszSrc,PVOID pReq,USHORT usRidReq,ULONG ulLengthReq,USHORT usPriorityReq);
	//action réalisable par un IQ
	int ActEmetCnx(void);
	int ActEmetLogin2(void);
	int ActRepCnx(void);
	int ActAllReadyDcnx(void);
	int ActIllegal(void);
	int ActAllReadyCnx(void);
	int ActDislogin(void);
	int ActEmetReq(void);
	int ActEmetHisto(void);
	int ActEmetHisto2(void);
	int ActEmpiledCnxDcnx(void);
	int ActUnsollDislogin(void);
	int ActEmpiledReq(void);
	int ActEmpiledHisto(void);
	int ActRepReq(void);
	int ActRepHisto(void);
	int ActRepHisto2(void);
	int ActUpdateParam(void);
	int ActDoNothing(void);
	int ActRetablirReqs(void);
	int ActRetablirCnx(void);
	int ActRetablirHistos(void);
	int ActEmetAutoDiscoStart(void);
	int ActEmetAutoDiscoNext(void);
	int ActEmpiledAutoDiscoStart(void);
	int ActRepAutoDisco(void);
	int ActRetablirAutoDisco(void);
	int ActEmetProgStart(void);
	int ActEmetProgNext(void);
	int ActEmpiledProgStart(void);
	int ActRepProg(void);
	int ActRetablirProg(void);
	int ActRetryCnx(void);
	int ActReturnToNeutre(void);
	int ActSetTime(void);
	int ActRepSetTime(void);
	void StateMachineSetup(	P_STATEMACHINE_TRANSITIONS	pTransTab,
							int	    iNbStates,
                			int	    iNbEvts,
							PCHAR     pcName,
                			int	    iInitState);           	 
  
	int MyStateMachineRunWhitReqCnxDcnx(INT iEvt,PSZ pszSrc,PVOID pReq,USHORT usRidReq,ULONG ulLengthReq,USHORT usPriorityReq);
	int MyStateMachineRunWhitReqRealTime(INT iEvt,PSZ pszSrc,PVOID pReq,USHORT usRidReq,ULONG ulLengthReq,USHORT usPriorityReq);
	int MyStateMachineRunWhitReqHisto(INT iEvt,PSZ pszSrc,PVOID pReq,USHORT usRidReq,ULONG ulLengthReq,USHORT usPriorityReq);
	int MyStateMachineRun(INT iEvt);
	int StateMachineRun(INT iEvt);	
	//Timer life
	System::Threading::Timer ^My_TimerLife;
	System::Threading::TimerCallback ^My_delegateTimerLifeCallBack;
	int iTimeOutLife;
	public:	
	void StartTimer(void)
	{
		My_TimerLife->Change(iTimeOutLife,System::Threading::Timeout::Infinite);
	};
	void ReStartTimer(void)
	{
		My_TimerLife->Change(System::Threading::Timeout::Infinite,System::Threading::Timeout::Infinite);
		My_TimerLife->Change(iTimeOutLife,System::Threading::Timeout::Infinite);
	};
	void StopTimer(void)
	{
		My_TimerLife->Change(System::Threading::Timeout::Infinite,System::Threading::Timeout::Infinite);
	};
	void timerlifecallBack( Object^ stateInfo );
	bool bTimeoutLife;
	//constructor
	DevIOTrendSite( PDEVIO_SRV_CNX psReqSrvCnx);
	DevIOTrendSite( PSZ pszEquipmentAddress,PSZ pszEquipmentCallAddress,PSZ pszChannelAddress,PSZ pszEquipmentParameters, PSZ pszEquipmentPassword);
	void ErraseTccRessource(void);
	void FreeTccRessource(void);
	bool StartTCC(bool RealConnect,DevIOTrendIQ ^currentIQ);
	void ResetDelaylist(DevIOTrendIQ ^aIQ);
	void FreeIQRequests(System::String ^aIqAddress);
	void FreeAllRequests(void);
	void FreeIQRequestsRealtimeHisto(void);
	void ResetAllErrorLastCnx(void);
	~DevIOTrendSite();
	!DevIOTrendSite();
	
	
};