
#include "DevioIETrendIQ.h"
#include "DevioIETrendPhV2.h"


#define WAIT_AND_SEE 30000

#define DEVIO_RID_OPEN_LOCAL_NETWORK DEVIO_RID_USER+2
#define DEVIO_RID_TIMERCALLBACK DEVIO_RID_USER+3
#define DEVIO_RID_REPLYRCVD DEVIO_RID_USER+4
#define DEVIO_RID_NEWLOGDATA DEVIO_RID_USER+5
#define DEVIO_RID_TIMERLIFE DEVIO_RID_USER+6
// structure d'informations globales de méorisation de contexte
typedef struct _sDevIoTrendInfo{

	UCHAR	aucInternalName[DEVIO_NAME_LAYER+1];	// nom symbolique de l'exécutable
	_DEVIO_OBJECT_HANDLE hIEHandle;					// handle de l'IE dans la conf
	UCHAR	aucServerName[DEVIO_NAME_LAYER+1];		// nom symbolique du serveur.						
	ULONG	ulDefaultTimeOut;				// issu de la conf		TIME OUT
	USHORT	usDefaultMaxRetry;				// issu de la conf		MAX RETRY
	BOOL					bScreen;		// trace écran demandées
	BOOL					bLog;			// trace écrans dans fichier
	BOOL					bOldRealTime;	// ancien format de lecture
	BOOL					bOldHisto;		// utilisation de l'objet TpuLOG;
	BOOL					bPH2ENGIE;		// utiliser le format V3 spécifique à ENGIE pour les PHV2	
	int						iAlarmPort;     // port d'écoute alarme IP
	ULONG					ulMCD;			// MaxClockDifference
}DEVIO_TREND_GLOBAL_INFOS,PDEVIO_TREND_GLOBAL_INFOS;


enum TrendANCState{
	ANC_AVAILABLE,
	ANC_NOT_AVAILABLE,
};

enum LastEvent{
	ANC_IDLE,
	ANC_DIALLING,
	ANC_CONNECTED,
	ANC_NOANCSONTHISSITE,
	ANC_GONE,
	ANC_THISLOGGEDOFFTHATFCT,
	ANC_UNKNOWN,
};

VOID DevioIETrendIqxxHandlerTimer(USHORT usIdxTimer,PVOID   pvCtxtTimer,ULONG ulIdx);

typedef struct _sDevIoTrendAncTIMER{
	short my_aOs;
	UCHAR aucCnc[DEVIO_LEN_ADDRESS+1];
}DEVIO_TREND_ANC_TIMER,*PDEVIO_TREND_ANC_TIMER,DEVIO_3XTEND_CONNSTATE,*PDEVIO_3XTEND_CONNSTATE;



ref class DevIOTrendANC
{
	public:
	short my_aOs;
	bool bCnxIn;
	PSZ my_pszChannelInterfaceName;
	PSZ my_pszChannelAddress;
	System::String ^aANCCurrentNumber;
	
	
	private:
	System::String	^my_Cnc;
	DEVIO_SRV_STATUS *my_psSrvStatus;

	USHORT usANCState;
	USHORT usLastEVEN;
	System::Threading::Timer ^My_Timer;
	System::Threading::TimerCallback ^My_delegateTimerCallBack;
	int iTimeOut;
	public:	
	void StartTimer(void)
	{
		My_Timer->Change(iTimeOut,System::Threading::Timeout::Infinite);
	};
	void ReStartTimer(void)
	{
		My_Timer->Change(System::Threading::Timeout::Infinite,System::Threading::Timeout::Infinite);
		My_Timer->Change(iTimeOut,System::Threading::Timeout::Infinite);
	};
	void StopTimer(void)
	{
		My_Timer->Change(System::Threading::Timeout::Infinite,System::Threading::Timeout::Infinite);
	};

	void SendStatus(USHORT usStatus)
	{
		my_psSrvStatus->sStatus.usChannel = usStatus;
		DevIOReqSendL(my_pszChannelInterfaceName,DEVIO_RID_STATUS,my_psSrvStatus,sizeof(DEVIO_SRV_STATUS),
								DEVIO_PRIORITY_HIGHT);
	};


	void ChangeState(USHORT usState);
	void ChangeState(USHORT usState,System::String ^aNumber);
	USHORT GetState(System::String ^aNumber);
	void SetLastEVEN(USHORT usEven)
	{
		usLastEVEN = usEven;
	};
	USHORT GetLastEVEN(void)
	{
		return(usLastEVEN);
	};

	void timercallBack( Object^ stateInfo );
	

	
	DevIOTrendANC(PSZ pszSource,_DEVIO_CHANNEL	sChannel, short aOs,System::String ^cnc)
	{
		
		
		my_Cnc = gcnew String(cnc);
		aANCCurrentNumber = nullptr;
		usANCState = ANC_AVAILABLE;
		usLastEVEN = ANC_UNKNOWN;
		bCnxIn = false;
		
		
		my_pszChannelInterfaceName =(PSZ) new UCHAR[DEVIO_NAME_LAYER+1];
		my_pszChannelAddress =(PSZ) new UCHAR[DEVIO_LEN_ADDRESS+1];
		my_psSrvStatus = new DEVIO_SRV_STATUS();
		my_aOs = aOs;
		sprintf(my_pszChannelInterfaceName,"%s",pszSource);
		sprintf(my_pszChannelAddress,"%s",sChannel.aucAddress);
		memset(my_psSrvStatus,0,sizeof(DEVIO_SRV_STATUS));
		
		my_psSrvStatus->sObjectId.hObjectHandle =  sChannel.sHeader.hHandle;
		my_psSrvStatus->sObjectId.usObjectType = (USHORT)DEVIO_CHANNEL;
		strcpy((PSZ) my_psSrvStatus->sObjectId.aucName,(PSZ) sChannel.sHeader.aucName);

		My_delegateTimerCallBack = gcnew System::Threading::TimerCallback(this,&DevIOTrendANC::timercallBack);
		My_Timer = gcnew System::Threading::Timer(My_delegateTimerCallBack);
		iTimeOut = 120000;
		PSZ pszTimeout = strstr((PSZ) sChannel.aucParameters,"-TIMEOUT ");
		if(pszTimeout)
		{
			iTimeOut = atoi(&pszTimeout[strlen("-TIMEOUT ")]) * 1000;
		}
		

	};

};

ref class DevIO3xtend
{
	//TREND ANC	
	private:
	Trend::TccSuite::TcTuaC::Tua ^my_TuaLocalnetworkofANCs;
	
	Trend::TccSuite::TccServer::TCCSiteCommunicator ^my_TccSiteCommunicator;
	Trend::TccSuite::TccServer::TCCSiteCommunicator::evConnectionStateDelegate ^my_ptrConnectionState;
	Trend::TccSuite::TccServer::TCCDiagnosticMgr ^my_TccDiagnosticMgr;
	Trend::TccSuite::TccServer::TCCDiagnosticMgr::evFrameCameInFromCNCDelegate ^my_ptrFrameCameInFromCNC;
	Trend::TccSuite::TccServer::TCCDiagnosticMgr::evFrameGoneOutToCNCDelegate ^my_ptrFrameGoneOutToCNC;
	
	
	//pour suivre l'etat des modem
	Trend::TccSuite::TccServer::TCCAncInformant::evAncIdleDelegate ^my_ptrevAncIdle; 
	Trend::TccSuite::TccServer::TCCAncInformant::evAncDiallingDelegate ^my_ptrAncDialling; 
	Trend::TccSuite::TccServer::TCCAncInformant::evAncConnectedDelegate ^my_ptrAncConnected; 
	Trend::TccSuite::TccServer::TCCAncInformant::evNoAncsOnThisSiteDelegate ^my_ptrNoAncsOnThisSite;
	Trend::TccSuite::TccServer::TCCAncInformant::evThisAncGoneDelegate ^my_ptrThisAncGone;
	Trend::TccSuite::TccServer::TCCAncInformant::evThisLoggedOffThatDelegate ^my_ptrThisLoggedOffThat;

	void  evConnectionState(Trend::TccSuite::TccServer::tcConnState State);
	void evFrameCameInFromCNC(short aDest,short aSource,
		System::String ^aT1,System::String ^aT2,System::String ^aT3,
		Trend::TccSuite::TccServer::tcMsgClass aMsgClass,short aX1,short aX2,System::String ^aDataField);
	void evFrameGoneOutToCNC(short aDest,short aSource,
		System::String ^aT1,System::String ^aT2,System::String ^aT3,
		Trend::TccSuite::TccServer::tcMsgClass aMsgClass,short aX1,short aX2,System::String ^aDataField);

	void  evAncIdlefct(Trend::TccSuite::TccServer::tcAncPosition aposition,
				   short aOs,
				   Trend::TccSuite::TccServer::tcDiallerTech atechnlogie,
				   System::String ^aversion,
				   System::String ^anumber,
				   Trend::TccSuite::TccServer::tcAncFailReason areason);

	void  evAncDiallingfct(Trend::TccSuite::TccServer::tcAncPosition aposition,
				   short aOs,
				   Trend::TccSuite::TccServer::tcDiallerTech atechnlogie,
				   System::String ^aversion,
				   System::String ^anumber,
				   short alan);

	void  evAncConnectedfct(Trend::TccSuite::TccServer::tcAncPosition aposition,
				   short aOs,
				   Trend::TccSuite::TccServer::tcDiallerTech atechnlogie,
				   System::String ^aversion,
				   System::String ^anumber,
				   short alan1,
				   short alan2,
				   short alan3,
				   short alan4,
				   short alan5);

	void  evNoAncsOnThisSitefct(void);

	void  evThisAncGonefct(Trend::TccSuite::TccServer::tcAncPosition aposition,
				   short aOs,
				   Trend::TccSuite::TccServer::tcDiallerTech atechnlogie,
				   System::String ^aversion);

	void  evThisLoggedOffThatfct(Trend::TccSuite::TccServer::tcAncPosition aposition,
				   short aOs,
				   short alan);
	public:
	String ^cnc;
	List<DevIOTrendANC^> ListAnc;
	DevIOTrendANC^ foundAnc(short aOs);
	Trend::TccSuite::TccServer::TCCAncInformant ^my_tccancinformant;
	void clean(void);
	void StartTCC(void);
	

	//constructor
	DevIO3xtend(String^ acnc);

};

ref class DevIOTrendInterface
{
	private:

	void DevIOInitLocalNetWork(PDEVIO_3XTEND_CONNSTATE psCnc);
	void DevIOFermeLA(PDEVIO_TREND_ANC_TIMER psModem);
	void DevIOReplyRcvd(PDEVIO_SRV_CNX pInfoCnx);
	void DevIONewLogData(PDEVIO_SRV_CNX pInfoCnx);
	void DevIOTimerLifeSite(PDEVIO_SRV_CNX pInfoCnx);

	
		
	//EVENT
	void MyAlarmReceived(int alan,int aoutstation,System::String ^aTua,
		System::String ^aAlarmCode,System::String ^aItemType,int aItemNumber,
		System::DateTime aTimeAndDate,bool aIsOccurred,
		System::String ^aDeviceIdentifier,System::String ^aItemLabel,
		double aItemValue,System::String ^aMessage,int aGroup,int aPriority,
		TplAlarmChannel::tpoAlarmType aSourceAlarmType);

	DevIOTrendSite^ foundSite(PSZ pszCallAddEq,PSZ pszAdd);
	DevIOTrendSite^ foundIQ(PSZ pszAddEq, PSZ pszCallAddEq, PSZ pszAdd, PSZ pszEquipmentParameters, PSZ pszEquipmentPassword);
	DevIOTrendSite^ foundIQDisConnected(PSZ pszAddEq,PSZ pszCallAddEq,PSZ pszAdd);
	DevIOTrendSite^ foundIQConnected(PSZ pszAddEq,PSZ pszCallAddEq,PSZ pszAdd);
	bool		  foundIQUseThisChannel(PSZ pszAdd);
	bool		  foundIQConnectedWithOutCallAd(PSZ pszAddEq,PSZ pszAdd);

	USHORT	DevIOSetup(USHORT usRid, PDEVIO_SRV_INIT_INTERFACE_EQ psSetup);
	USHORT DevIOReqEquipment(PSZ pszSrc,USHORT usRid, ULONG ulLength, USHORT usPriority,
					   PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment);

	void DevIOReqInitAChannel(PSZ pszSrc,USHORT usRid, ULONG ulLength, USHORT usPriority,
					   PDEVIO_SRV_INIT_INTERFACE_CHANNEL psReqICInit);
	void DevIOReqReInitAChannel(PSZ pszSrc,USHORT usRid, ULONG ulLength, USHORT usPriority,
					   PDEVIO_SRV_INCOMING_CALL_DESTINATION psReqICIncomingCall);

	USHORT DevIOReqCNX(PSZ pszSrc,USHORT usRid, ULONG ulLength, USHORT usPriority,
					   PDEVIO_SRV_CNX psReqCnxDcnx);
	USHORT DevIOReqDCNX(PSZ pszSrc,USHORT usRid, ULONG ulLength, USHORT usPriority,
					   PDEVIO_SRV_CNX psReqCnxDcnx);
	USHORT DevIOReqHisto(PSZ pszSrc,USHORT usRid, ULONG ulLength, USHORT usPriority,
					   PDEVIO_SRV_HISTORICAL psReqEquipment);
	USHORT DevIOReqRealTime(PSZ pszSrc,USHORT usRid, ULONG ulLength, USHORT usPriority,
					   PVOID psReqRealTime);

	DevIO3xtend^ found3xtend(System::String^ aCnc);
	DevIO3xtend^ found3xtendWithOutTheCncPort(String^ acnc,short aOs,DevIOTrendANC ^%currentAnc);
	
	static DevIOTrendInterface ^ pDevIOTrendInterface;		///< Objet statique principal

	public:
	
	bool		  foundIQConnectedUseTrendNetwork(PSZ pszCallAddEq,PSZ pszAdd);
	bool bInit;
	bool bIHDC;
	void StartTCC(void);
	Trend::TccSuite::TccServer::TCCConnection ^my_TccConnection;
	TplAlarmChannel ^my_TpoAlarmRichListener;
	TplAlarmChannel::AlarmReceivedDelegate ^my_ptrAlarmReceivedEvent;
	PSZ my_pszChannelTCPIPInterfaceName;
	PSZ my_pszChannelTCPIPAddress;
	static DevIOTrendInterface ^ global()
				{ return pDevIOTrendInterface; }
	List<DevIO3xtend^> List3xtend;
	List<DevIOTrendSite^> ListSite;
	DevIOIETrendMutex *my_SitesMutex;
	void main(int argc, CHAR* argv[]);
	//constructor
	DevIOTrendInterface( void);
	

};