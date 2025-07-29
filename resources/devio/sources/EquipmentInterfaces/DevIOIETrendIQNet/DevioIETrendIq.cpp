// DevioIETrend.cpp : Defines the entry point for the console application.
//
#include "stdafx.h"
#include "DevioIETrendInterface.h"
#include "DevIOKitScrambleText.h"
#define MAX_DATA_ALARMS 4

#define DEFAULT_PERIODICITY		100

VOID AckRequestWithState(PVOID pRequest,USHORT usRid,USHORT usState);
extern DEVIO_TREND_GLOBAL_INFOS sDevioTrendInfo;
bool FoundChp(cli::array<System::String^,1> ^ArrayChamps,int *piIndiceFound,System::String ^StrSearch);

USHORT DevIOReqUnsollicitedDisconnectOfANetworkedEq(PSZ pszServerName,
										  PSZ pszChannelInterface,
										  PSZ pszChannelAddress, PSZ pszEquipmentAddress,
										  PSZ pszEquipmentCallAddress,
										  PSZ pszIEName )
{
USHORT usErreur=DEVIO_OK ;
DEVIO_SRV_CNX sReqCnxDcnx;	
	memset(&sReqCnxDcnx,0,sizeof(sReqCnxDcnx));
	strcpy((PSZ)sReqCnxDcnx.sChannelInterface.sHeader.aucName,pszChannelInterface);
	strcpy((PSZ)sReqCnxDcnx.sChannel.aucAddress,pszChannelAddress);
	strcpy((PSZ)sReqCnxDcnx.aucEquipmentAddress,pszEquipmentAddress);
	strcpy((PSZ)sReqCnxDcnx.aucEquipmentCallAddress,pszEquipmentCallAddress);
	strcpy((PSZ)sReqCnxDcnx.aucEquipmentInterfaceName,pszIEName);
	sReqCnxDcnx.sHeader.sStatus.iFreeCodification = 666;
	sReqCnxDcnx.sHeader.sStatus.usChannel = DEVIO_DISCONNECTION;	
	usErreur = DevIOReqSend(pszServerName,DEVIO_RID_UNSOLLICITED_DISCONNECTION,&sReqCnxDcnx,sizeof(sReqCnxDcnx),
							DEVIO_PRIORITY_HIGH);
	return usErreur;
}



int DevIOTrendSite::ActRetryCnx(void)
{
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::ActRetryCnx ",my_ChannelAddress,my_CallAddress);
	if(my_ReqCnxDcnx == nullptr)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::ActRetryCnx my_ReqCnxDcnx is empty",my_ChannelAddress,my_CallAddress);					   
		return EVT_NOT_SEND_CNX;
	}
	DevIOTrendIQ ^currentIQ=nullptr;
	PDEVIO_SRV_CNX psReqCnxDcnx=0;
	PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment=0;
	switch(my_ReqCnxDcnx->usRid)
	{
		case DEVIO_RID_CONNECTION: 
			psReqCnxDcnx = (PDEVIO_SRV_CNX)my_ReqCnxDcnx->pRequest;
			sprintf(my_pszChannelInterfaceName,"%s",my_ReqCnxDcnx->pszSource);
			currentIQ = getCurrentIQ(gcnew System::String((PSZ)psReqCnxDcnx->aucEquipmentAddress));
			break;
		case DEVIO_RID_EQUIPMENT:
			psReqEquipment = (PDEVIO_SRV_IOCTRL_EQUIPMENT) my_ReqCnxDcnx->pRequest;
			sprintf(my_pszChannelInterfaceName,"%s",psReqEquipment->sHeader.aucChannelInterface);
			currentIQ = getCurrentIQ(gcnew System::String((PSZ)psReqEquipment->sEquipment[0].aucAddress));
			break;
	}
	if(my_TccRequestsender == nullptr)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::ActRetryCnx my_TpuRequestsender == nullptr",my_ChannelAddress,my_CallAddress);
		//!GRAVE pas d'outil pour dialoguer
		if(psReqCnxDcnx)
		{
			psReqCnxDcnx->sHeader.sStatus.usChannel = DEVIO_SYSTEM_ERROR;
			psReqCnxDcnx->sHeader.sStatus.usEquipment = DEVIO_SYSTEM_ERROR;
		}
		else if(psReqEquipment)
		{
			psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_SYSTEM_ERROR;
		}
		my_ReqCnxDcnx->FreeRequest();
		my_ReqCnxDcnx = nullptr;
		return EVT_NOT_SEND_CNX;	
	}
	if(currentIQ == nullptr)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::ActRetryCnx currentIQ == nullptr",my_ChannelAddress,my_CallAddress);
		//!GRAVE pas d'outil pour dialoguer
		if(psReqCnxDcnx)
		{
			psReqCnxDcnx->sHeader.sStatus.usChannel = DEVIO_SYSTEM_ERROR;
			psReqCnxDcnx->sHeader.sStatus.usEquipment = DEVIO_SYSTEM_ERROR;
		}
		else if(psReqEquipment)
		{
			psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_SYSTEM_ERROR;
		}
		my_ReqCnxDcnx->FreeRequest();
		my_ReqCnxDcnx = nullptr;
		return EVT_NOT_SEND_CNX;	
	}
	else
	{
		//on peut bosser pour tester la connection et la présence de l'IQ
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::SendRequest T(H,N,D,M,Y),R(C)",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
		Trend::TccSuite::TccServer::tcSendStatus theSendStatus;
		bool bTccRequestSenderDisable = false;
		try{
			bTccRequestSenderDisable = my_TccRequestsender->MeAsITccDisabled->prDisabled;
			if(bTccRequestSenderDisable)
				DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::my_TccRequestsender->MeAsITccDisabled->prDisabled = TRUE",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
		}
		catch( Exception^)
		{
			if(bTccRequestSenderDisable)
				DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::my_TccRequestsender = nullptr",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
			bTccRequestSenderDisable = true;
		}
		if(bTccRequestSenderDisable)
		{
			this->FreeTccRessource();
			if(this->StartTCC(false,currentIQ)==false)
			{
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ActRetryCnx StartTCC fail",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
				//on aurra pas de reponse!
				if(psReqCnxDcnx)
				{
					psReqCnxDcnx->sHeader.sStatus.usChannel = DEVIO_SYSTEM_ERROR;
					psReqCnxDcnx->sHeader.sStatus.usEquipment = DEVIO_SYSTEM_ERROR;
				}
				else if(psReqEquipment)
				{
					psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_SYSTEM_ERROR;
				}
				my_ReqCnxDcnx->FreeRequest();
				my_ReqCnxDcnx = nullptr;
				return EVT_NOT_SEND_CNX;	
			}
		}
		if(my_TccRequestsender->MeAsITccRequestSender->requestMessage(L"v",L"C",L"X",Trend::TccSuite::TccServer::tcMsgClass::ENQ,L"T(H,N,D,M,Y),R(C)",currentIQ->my_Tua->Outstation->Address,currentIQ->my_Tua->Lan->Address, theSendStatus)==false)
		{
			if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ActRetryCnx SendRequest fail",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
			//on aurra pas de reponse!
			if(psReqCnxDcnx)
			{
				psReqCnxDcnx->sHeader.sStatus.usChannel = DEVIO_SYSTEM_ERROR;
				psReqCnxDcnx->sHeader.sStatus.usEquipment = DEVIO_SYSTEM_ERROR;
			}
			else if(psReqEquipment)
			{
				psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_SYSTEM_ERROR;
			}
			my_ReqCnxDcnx->FreeRequest();
			my_ReqCnxDcnx = nullptr;
			return EVT_NOT_SEND_CNX;	
		}
		return DEVIO_STATEMACHINE_OK;
	}
};


int DevIOTrendSite::ActEmetCnx(void)
{
	short OutStation = -1;
	short Lan = -1;
	bool bUseLan0ForIP=false;
	bool bUseRealLanwith3xtend=false;
	System::String ^aEquipmentParameter;
	System::String ^aEquipmentPassword;
	char password[256 + 1];

	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::ActEmetCnx ",my_ChannelAddress,my_CallAddress);
	DepileReqCnxDcnx(); //depile la request de deconnexion
	if(my_ReqCnxDcnx == nullptr)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::ActEmetCnx DepileReqCnxDcnx return nullptr",my_ChannelAddress,my_CallAddress);					   
		return EVT_NOT_SEND_CNX;
	}
	DevIOTrendIQ ^currentIQ=nullptr;
	PDEVIO_SRV_CNX psReqCnxDcnx=0;
	PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment=0;
	
	this->usNbRetryCnx = 0;
	
	switch(my_ReqCnxDcnx->usRid)
	{
		case DEVIO_RID_CONNECTION: 
			//on libere toute les ressource TCC pour cet equipement on va les recréer
			this->FreeTccRessource();
			psReqCnxDcnx = (PDEVIO_SRV_CNX)my_ReqCnxDcnx->pRequest;
			sprintf(my_pszChannelInterfaceName,"%s",my_ReqCnxDcnx->pszSource);
			aEquipmentParameter = gcnew String((PCHAR)psReqCnxDcnx->aucEquipmentParameters);
			if (DevIOKitUnscrambleText64((PSZ)psReqCnxDcnx->aucEquipmentPassword, password, 256) == DEVIO_OK)
				aEquipmentPassword = gcnew String(password);
			else
				aEquipmentPassword = gcnew String("");
			currentIQ = getCurrentIQ(gcnew System::String((PSZ)psReqCnxDcnx->aucEquipmentAddress));
			break;
		case DEVIO_RID_EQUIPMENT:
			psReqEquipment = (PDEVIO_SRV_IOCTRL_EQUIPMENT) my_ReqCnxDcnx->pRequest;
			sprintf(my_pszChannelInterfaceName,"%s",psReqEquipment->sHeader.aucChannelInterface);
			aEquipmentParameter = gcnew String((PCHAR)psReqEquipment->sEquipment[0].aucParameters);
			if (DevIOKitUnscrambleText64((PSZ)psReqEquipment->sEquipment[0].aucPassword, password, 256) == DEVIO_OK)
				aEquipmentPassword = gcnew String(password);
			else
				aEquipmentPassword = gcnew String("");
			currentIQ = getCurrentIQ(gcnew System::String((PSZ)psReqEquipment->sEquipment[0].aucAddress));
			break;
	}
	if(currentIQ == nullptr)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::ActEmetCnx currentIQ == nullptr",my_ChannelAddress,my_CallAddress);
		//!GRAVE pas d'outil pour dialoguer
		if(psReqCnxDcnx)
		{
			psReqCnxDcnx->sHeader.sStatus.usChannel = DEVIO_SYSTEM_ERROR;
			psReqCnxDcnx->sHeader.sStatus.usEquipment = DEVIO_SYSTEM_ERROR;
		}
		else if(psReqEquipment)
		{
			psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_SYSTEM_ERROR;
		}
		my_ReqCnxDcnx->FreeRequest();
		my_ReqCnxDcnx = nullptr;
		return EVT_NOT_SEND_CNX;	
	}
	System::String ^parameter = "";
	System::String ^callAd = "";
	if(psReqCnxDcnx)
	{
		parameter = gcnew System::String((PSZ) psReqCnxDcnx->aucEquipmentParameters);
		callAd = gcnew System::String((PSZ) psReqCnxDcnx->aucEquipmentCallAddress);
	}
	else if(psReqEquipment)
	{
		parameter = gcnew System::String((PSZ) psReqEquipment->sEquipment[0].aucParameters);
		callAd = gcnew System::String((PSZ) psReqEquipment->sEquipment[0].aucEquipmentCallAddress);
	}
	if(callAd->Contains(L"-TCP S "))
	{
		if(parameter->Contains(L"-USELAN"))
		{
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\nSITE(%s|%s)::IQ(%s)::ActEmetCnx use Real LAN %d",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,currentIQ->realLan);
			currentIQ->my_Tua->Lan->Address = currentIQ->realLan;
		}
		else
		{
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\nSITE(%s|%s)::IQ(%s)::ActEmetCnx use local LAN (0)",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
			currentIQ->my_Tua->Lan->Address = 0;
		}
	}
	currentIQ->my_Tua->Outstation->Pin = "";
	if(System::String::IsNullOrEmpty(aEquipmentPassword) == false)
	{
		DevIOScreenMsg(DEVIO_SCR_BLACK, "\nSITE(%s|%s)::IQ(%s)::ActEmetCnx set PIN CODE: %s", my_ChannelAddress, my_CallAddress, currentIQ->my_iqAddress, aEquipmentPassword);
		currentIQ->my_Tua->Outstation->Pin = aEquipmentPassword;
	}
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nSITE(%s|%s)::IQ(%s)::ActEmetCnx use this TUA: %s",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,currentIQ->my_Tua->TuaString);
	if(currentIQ->my_Tua->IsCncConnectable == false)
	{
		//la tua n'est pas valide on acquitte la requete 
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ActEmetCnx, tua is not connectable",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
		if(psReqCnxDcnx)
		{
			psReqCnxDcnx->sHeader.sStatus.usChannel = DEVIO_BAD_PARAMETERS;
			psReqCnxDcnx->sHeader.sStatus.usEquipment = DEVIO_BAD_PARAMETERS;
		}
		else if(psReqEquipment)
		{
			psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_BAD_PARAMETERS;
		}
		my_ReqCnxDcnx->FreeRequest();
		my_ReqCnxDcnx = nullptr;
		currentIQ->my_bConnectInProgress = false;
		return EVT_NOT_SEND_CNX;		
	}
	if(psReqCnxDcnx) //DDM6557
		this->ResetDelaylist(currentIQ);
	if(this->StartTCC(false,currentIQ)==false)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ActEmetCnx StartTCC fail",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
		//on aurra pas de reponse!
		if(psReqCnxDcnx)
		{
			psReqCnxDcnx->sHeader.sStatus.usChannel = DEVIO_SYSTEM_ERROR;
			psReqCnxDcnx->sHeader.sStatus.usEquipment = DEVIO_SYSTEM_ERROR;
		}
		else if(psReqEquipment)
		{
			psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_SYSTEM_ERROR;
		}
		my_ReqCnxDcnx->FreeRequest();
		my_ReqCnxDcnx = nullptr;
		currentIQ->my_bConnectInProgress = false;
		return EVT_NOT_SEND_CNX;	
	}	
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nSITE(%s|%s)::IQ(%s)::ActEmetCnx prepare to send : T(H,N,D,M,Y),R(C)",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
	Trend::TccSuite::TccServer::tcSendStatus theSendStatus;
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nSITE(%s|%s)::IQ(%s)::my_TccRequestsender MaxNumOfResponses=%d MaxNumOfTries=%d RetryIntervalInSecs=%d)",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress
		,my_TccRequestsender->MeAsITccTimeoutable->prwMaxNumOfResponses
		,my_TccRequestsender->MeAsITccTimeoutable->prwMaxNumOfTries
		,my_TccRequestsender->MeAsITccTimeoutable->prwRetryIntervalInSecs);

	if(my_TccRequestsender->MeAsITccRequestSender->requestMessage(L"v",L"C",L"X",Trend::TccSuite::TccServer::tcMsgClass::ENQ,L"T(H,N,D,M,Y),R(C)",currentIQ->my_Tua->Outstation->Address,currentIQ->my_Tua->Lan->Address, theSendStatus)==false)
	{
		//on aurra pas de reponse!
		if(psReqCnxDcnx)
		{
			psReqCnxDcnx->sHeader.sStatus.usChannel = DEVIO_SYSTEM_ERROR;
			psReqCnxDcnx->sHeader.sStatus.usEquipment = DEVIO_SYSTEM_ERROR;
		}
		else if(psReqEquipment)
		{
			psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_SYSTEM_ERROR;
		}
		my_ReqCnxDcnx->FreeRequest();
		my_ReqCnxDcnx = nullptr;
		currentIQ->my_bConnectInProgress = false;
		return EVT_NOT_SEND_CNX;	
	}
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ActEmetCnx SendRequest OK",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
	return DEVIO_STATEMACHINE_OK;
};

int DevIOTrendSite::ActEmetLogin2(void)
{
	short OutStation = -1;
	short Lan = -1;
	bool bUseLan0ForIP=false;
	bool bUseRealLanwith3xtend=false;
	System::String ^aEquipmentParameter;
	System::String ^aEquipmentPassword;
	char password[256 + 1];

	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::ActEmetLogin2 ",my_ChannelAddress,my_CallAddress);
	DepileReqRealTime(); //depile la request de deconnexion
	if(my_ReqCnxDcnx == nullptr)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::ActEmetLogin2 DepileReqCnxDcnx return nullptr",my_ChannelAddress,my_CallAddress);					   
		return EVT_NOT_SEND_CNX;
	}
	DevIOTrendIQ ^currentIQ=nullptr;
	
	/*//on libere toute les ressource TCC pour cet equipement on va les recréer
	this->FreeTccRessource();*/
	this->usNbRetryCnx = 0;
	
	PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment = (PDEVIO_SRV_IOCTRL_EQUIPMENT) my_ReqCnxDcnx->pRequest;
	sprintf(my_pszChannelInterfaceName,"%s",psReqEquipment->sHeader.aucChannelInterface);
	aEquipmentParameter = gcnew String((PCHAR)psReqEquipment->sEquipment[0].aucParameters);
	if (DevIOKitUnscrambleText64((PSZ)psReqEquipment->sEquipment[0].aucPassword, password, 256) == DEVIO_OK)
		aEquipmentPassword = gcnew String(password);
	else
		aEquipmentPassword = gcnew String("");
	currentIQ = getCurrentIQ(gcnew System::String((PSZ)psReqEquipment->sEquipment[0].aucAddress));

	if(currentIQ == nullptr)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::ActEmetLogin2 currentIQ == nullptr",my_ChannelAddress,my_CallAddress);
		//!GRAVE pas d'outil pour dialoguer	
		psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_SYSTEM_ERROR;
		my_ReqCnxDcnx->FreeRequest();
		my_ReqCnxDcnx = nullptr;
		return EVT_NOT_SEND_CNX;	
	}
	
	
	System::String ^parameter = gcnew System::String((PSZ) psReqEquipment->sEquipment[0].aucParameters);
	System::String ^callAd = gcnew System::String((PSZ) psReqEquipment->sEquipment[0].aucEquipmentCallAddress);
	
	if(callAd->Contains(L"-TCP S "))
	{
		if(parameter->Contains(L"-USELAN"))
		{
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\nSITE(%s|%s)::IQ(%s)::ActEmetLogin2 use Real LAN %d",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,currentIQ->realLan);
			currentIQ->my_Tua->Lan->Address = currentIQ->realLan;
		}
		else
		{
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\nSITE(%s|%s)::IQ(%s)::ActEmetLogin2 use local LAN (0)",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
			currentIQ->my_Tua->Lan->Address = 0;
		}
	}
	currentIQ->my_Tua->Outstation->Pin = "";
	if (System::String::IsNullOrEmpty(aEquipmentPassword) == false)
	{
		DevIOScreenMsg(DEVIO_SCR_BLACK, "\nSITE(%s|%s)::IQ(%s)::ActEmetCnx set PIN CODE: %s", my_ChannelAddress, my_CallAddress, currentIQ->my_iqAddress, aEquipmentPassword);
		currentIQ->my_Tua->Outstation->Pin = aEquipmentPassword;
	}
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nSITE(%s|%s)::IQ(%s)::ActEmetLogin2 use this TUA: %s",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,currentIQ->my_Tua->TuaString);
	if(currentIQ->my_Tua->IsCncConnectable == false)
	{
		//la tua n'est pas valide on acquitte la requete 
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ActEmetLogin2, tua is not connectable",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);	
		psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_BAD_PARAMETERS;
		my_ReqCnxDcnx->FreeRequest();
		my_ReqCnxDcnx = nullptr;
		return EVT_NOT_SEND_CNX;		
	}

	if(this->StartTCC(false,currentIQ)==false)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ActEmetLogin2 StartTCC fail",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
		psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_SYSTEM_ERROR;
		my_ReqCnxDcnx->FreeRequest();
		my_ReqCnxDcnx = nullptr;
		return EVT_NOT_SEND_CNX;	
	}	
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nSITE(%s|%s)::IQ(%s)::ActEmetLogin2 prepare to send : T(H,N,D,M,Y),R(C)",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
	Trend::TccSuite::TccServer::tcSendStatus theSendStatus;
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nSITE(%s|%s)::IQ(%s)::my_TccRequestsender MaxNumOfResponses=%d MaxNumOfTries=%d RetryIntervalInSecs=%d)",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress
		,my_TccRequestsender->MeAsITccTimeoutable->prwMaxNumOfResponses
		,my_TccRequestsender->MeAsITccTimeoutable->prwMaxNumOfTries
		,my_TccRequestsender->MeAsITccTimeoutable->prwRetryIntervalInSecs);

	if(my_TccRequestsender->MeAsITccRequestSender->requestMessage(L"v",L"C",L"X",Trend::TccSuite::TccServer::tcMsgClass::ENQ,L"T(H,N,D,M,Y),R(C)",currentIQ->my_Tua->Outstation->Address,currentIQ->my_Tua->Lan->Address, theSendStatus)==false)
	{
		//on aurra pas de reponse!	
		psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_SYSTEM_ERROR;
		my_ReqCnxDcnx->FreeRequest();
		my_ReqCnxDcnx = nullptr;
		return EVT_NOT_SEND_CNX;	
	}
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ActEmetLogin2 SendRequest OK",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
	return DEVIO_STATEMACHINE_OK;
};

void DecodeValDevio(System::String ^ReplyRcvd_Data,PDEVIO_SRV_READWRITE psSrvReadWrite);

int DevIOTrendSite::ActRepCnx(void)
{
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::ActRepCnx ",my_ChannelAddress,my_CallAddress);
	int iEvt;
	BOOL bRetry=false;
	DevIOTrendIQ ^currentIQ=nullptr;
	PDEVIO_SRV_CNX psReqCnxDcnx=0;
	PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment=0;
	switch(my_ReqCnxDcnx->usRid)
	{
		case DEVIO_RID_CONNECTION: 
			psReqCnxDcnx = (PDEVIO_SRV_CNX)my_ReqCnxDcnx->pRequest;
			currentIQ = getCurrentIQ(gcnew System::String((PSZ)psReqCnxDcnx->aucEquipmentAddress));
			break;
		case DEVIO_RID_EQUIPMENT:
			psReqEquipment = (PDEVIO_SRV_IOCTRL_EQUIPMENT) my_ReqCnxDcnx->pRequest;
			currentIQ = getCurrentIQ(gcnew System::String((PSZ)psReqEquipment->sEquipment[0].aucAddress));
			break;
	}
	if(currentIQ == nullptr)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::ActRepCnx currentIQ == nullptr",my_ChannelAddress,my_CallAddress);
		//!GRAVE pas d'outil pour dialoguer
		if(psReqCnxDcnx)
		{
			psReqCnxDcnx->sHeader.sStatus.usChannel = DEVIO_DISCONNECTION;
			psReqCnxDcnx->sHeader.sStatus.usEquipment = DEVIO_DISCONNECTION;
			psReqCnxDcnx->sHeader.sStatus.iFreeCodification = DEVIO_NO_ANSWER;
		}
		else if(psReqEquipment)
		{
			psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		}
		my_ReqCnxDcnx->FreeRequest();
		my_ReqCnxDcnx = nullptr;
		iEvt = this->GetEvtReqCnxDcnx();
		if(iEvt == DEVIO_STATEMACHINE_OK)
			iEvt = this->GetEvtReqRealTime();
	}
	if((my_ReplyRcvd_aReason == Trend::TccSuite::TccServer::tcFailureReason::OK)&&(my_ReplyRcvd_aMsgClass == Trend::TccSuite::TccServer::tcMsgClass::FF)&&
		(my_ReplyRcvd_protocolstring->Contains(L"vCX"))	)
	{
		if(sDevioTrendInfo.bScreen)
		{
			DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ActRepCnx OK (%s)reponse(%s)",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,my_ReplyRcvd_protocolstring,my_ReplyRcvd_Data);
		}
		if(my_ReplyRcvd_Data->Contains(L"T(H="))
		{
			PDEVIO_SRV_READWRITE psSrvReadWrite;
			USHORT usLenRequest = sizeof(DEVIO_SRV_READ) +  (11 * sizeof(DEVIO_SRV_OBJECT));
			psSrvReadWrite = (PDEVIO_SRV_READ)DevIOMemAlloc(usLenRequest) ;
			if(psSrvReadWrite)
			{
				memset((PSZ) psSrvReadWrite,0,usLenRequest);
				sprintf((PSZ)psSrvReadWrite->aucEquipmentAddress,"%s",	currentIQ->my_iqAddress);
				sprintf((PSZ)psSrvReadWrite->aucEquipmentCallAddress,"%s", my_CallAddress);
				strcpy((PSZ)psSrvReadWrite->aucBlocAddress,"T(H,N,D,M,Y)");
				psSrvReadWrite->usNumberOfData = 5;
				psSrvReadWrite->usBlocTypeIO = DEVIO_INPUT;
				USHORT usCmp=0;
				for(usCmp = 0;usCmp < psSrvReadWrite->usNumberOfData;usCmp++)
				{
					psSrvReadWrite->sObject[usCmp].usState = DEVIO_OK;
					psSrvReadWrite->sObject[usCmp].usTypeIO = DEVIO_INPUT;
					psSrvReadWrite->sObject[usCmp].usType = DEVIO_DATA_INT;
				}
				strcpy((PSZ)psSrvReadWrite->sObject[0].aucAddress,"T(H)");
				strcpy((PSZ)psSrvReadWrite->sObject[1].aucAddress,"T(N)");
				strcpy((PSZ)psSrvReadWrite->sObject[2].aucAddress,"T(D)");
				strcpy((PSZ)psSrvReadWrite->sObject[3].aucAddress,"T(M)");
				strcpy((PSZ)psSrvReadWrite->sObject[4].aucAddress,"T(Y)");		
				//prendre l'heure de l'equipement pour synchro avec les historiques!
				DecodeValDevio(my_ReplyRcvd_Data,psSrvReadWrite);
				//heure locale
				System::DateTime DateTimeLocal = System::DateTime::Now::get(); 
				//heure IQ
				try
				{
					System::DateTime DateTimeIQ = System::DateTime::DateTime(2000 + psSrvReadWrite->sObject[4].sValue.i,
															psSrvReadWrite->sObject[3].sValue.i,
															psSrvReadWrite->sObject[2].sValue.i,
															psSrvReadWrite->sObject[0].sValue.i,
															psSrvReadWrite->sObject[1].sValue.i,
															0);
					if(DateTimeIQ < DateTimeLocal)
					{
						currentIQ->my_sIQTimeEqualUpperLower = IQ_TIME_LOWER;
						currentIQ->my_IQTimediff = DateTimeLocal.Subtract(DateTimeIQ);	
					}
					else if(DateTimeIQ  > DateTimeLocal)
					{
						currentIQ->my_sIQTimeEqualUpperLower = IQ_TIME_UPPER;
						currentIQ->my_IQTimediff = DateTimeIQ.Subtract(DateTimeLocal);
					}
					else
					{
						currentIQ->my_sIQTimeEqualUpperLower = IQ_TIME_EQUAL;
					}
				}
				catch( Exception^)
				{
					DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ActRepCnx exception decode time",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
					currentIQ->my_sIQTimeEqualUpperLower = IQ_TIME_EQUAL;
				}	
				DevIOMemFree((PSZ)psSrvReadWrite);	
			}
			if(my_ReplyRcvd_Data->Contains(L"R(C=\""))
			{
				currentIQ->fversion = my_ReplyRcvd_Data->Substring(my_ReplyRcvd_Data->IndexOf(L"R(C=\"")+(int)strlen("R(C=\""));
				if(currentIQ->fversion->Contains(L"\""))
					currentIQ->fversion = currentIQ->fversion->Remove(currentIQ->fversion->IndexOf(L"\""));
			}
			//information importante pour les alarmes et programes horaire
			//il y a des difference entre les requetes
			if(my_ReplyRcvd_Data->Contains(L"IQ3"))
			{
				currentIQ->my_bTypeIQ3 = TRUE;
				if(my_ReplyRcvd_Data->Contains(L"Iss"))
				{
					//On a la version
					System::String ^version;
					version = my_ReplyRcvd_Data->Substring(my_ReplyRcvd_Data->IndexOf(L"Iss")+(int)strlen("Iss"));
					if(version->Contains(L" "))
						version = version->Remove(version->IndexOf(L" "));
					if(version->Contains(L"\""))
						version = version->Remove(version->IndexOf(L"\""));
					float fVersion;
					float fVersion2_1;
					try
					{
						try
						{
							fVersion =  Convert::ToSingle(version);
							fVersion2_1 = Convert::ToSingle("2.1");
						}
						catch( Exception^ )
						{
							version = version->Replace(L".",L",");
							fVersion =  Convert::ToSingle(version);
							fVersion2_1 = Convert::ToSingle("2,1");
						}
						DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ActRepCnx, version is %f",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,fVersion);
						if(fVersion >= fVersion2_1)
							currentIQ->my_bUseProtocolV2 = TRUE;
						else
							currentIQ->my_bUseProtocolV2 = FALSE;				
					}
					catch( Exception^ )
					{
						currentIQ->my_bUseProtocolV2 = FALSE;
					}
				}
				else
					currentIQ->my_bUseProtocolV2 = FALSE;
			}
			else if(my_ReplyRcvd_Data->Contains(L"IQL") || my_ReplyRcvd_Data->Contains(L"IQ2") || my_ReplyRcvd_Data->Contains(L"IQ1"))
			{
				currentIQ->my_bTypeIQ3 = FALSE;
				currentIQ->my_bUseProtocolV2 = FALSE;
			}
			else //IQ4 ou IQeco32 ou futur modèle
			{
				currentIQ->my_bTypeIQ3 = TRUE;
				currentIQ->my_bUseProtocolV2 = TRUE;
				if(my_ReplyRcvd_Data->Contains(L"IQeco32"))
					currentIQ->my_bTypeIQeco32 = TRUE;
			}	
			if(psReqCnxDcnx)
			{
				psReqCnxDcnx->sHeader.sStatus.usChannel = DEVIO_CONNECTION;
				psReqCnxDcnx->sHeader.sStatus.usEquipment = DEVIO_CONNECTION;
			}
			else if(psReqEquipment)
			{
				psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
			}
			currentIQ->my_bConnect = true;
			currentIQ->my_bErrorLastCnx = false;
			currentIQ->usNBReceiveError = 0;
		}
		else
		{
			this->usNbRetryCnx++;
			USHORT usMaxRetry = 0;
				//on aurra pas de reponse!
			if(psReqCnxDcnx)
			{
				psReqCnxDcnx->sHeader.sStatus.usChannel = DEVIO_DISCONNECTION;
				psReqCnxDcnx->sHeader.sStatus.usEquipment = DEVIO_DISCONNECTION;
				psReqCnxDcnx->sHeader.sStatus.iFreeCodification = DEVIO_NO_ANSWER;
			}
			else if(psReqEquipment)
			{
				psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
			}
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ActRepCnx Retry %d/%d",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,usNbRetryCnx,usMaxRetry);
			if(this->usNbRetryCnx <= usMaxRetry)
			{
				bRetry = true;
			}
			if(!bRetry)
			{
				this->FreeTccRessource();
			}
		}
	}
	else
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ActRepCnxActRepCnx NOT OK:  aMsgClass: %d, aReason: %d, Data:(%s)",
			my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
			my_ReplyRcvd_aMsgClass,
			my_ReplyRcvd_aReason,
			my_ReplyRcvd_Data);

		if(my_ReplyRcvd_aReason == Trend::TccSuite::TccServer::tcFailureReason::REQUEST_TIMED_OUT)
		{
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ActRepCnx TP_REQUEST_TIMED_OUT we can retry!",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
			this->usNbRetryCnx++;
			USHORT usMaxRetry = 0;
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ActRepCnx Retry %d/%d",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
							usNbRetryCnx,usMaxRetry);
			if(this->usNbRetryCnx <= usMaxRetry)
			{
				bRetry = true;
			}		
		}	
		//on aurra pas de reponse!
		if(psReqCnxDcnx)
		{
			psReqCnxDcnx->sHeader.sStatus.usChannel = DEVIO_DISCONNECTION;
			psReqCnxDcnx->sHeader.sStatus.usEquipment = DEVIO_DISCONNECTION;
			psReqCnxDcnx->sHeader.sStatus.iFreeCodification = DEVIO_NO_ANSWER;
		}
		else if(psReqEquipment)
		{
			psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		}
		currentIQ->my_bConnect = false;
		currentIQ->my_bErrorLastCnx = true;
		if(!bRetry)
		{
			if(psReqCnxDcnx)
			{
				if(currentIQ->my_Tua->VnSpec != nullptr)
				{
					try{
						for(short i=0;i<currentIQ->my_Tua->VnSpec->DialerCount;i++)
						{
							bool bParam;
							Trend::TccSuite::TccServer::TCCAncInformant ^tccAncInfo;
							my_TccSiteCommunicator->MeAsITccSiteCommunicator->giveMeTheAncInformant(tccAncInfo);
							Trend::TccSuite::TccServer::tcAncPosition ^pos = gcnew Trend::TccSuite::TccServer::tcAncPosition(Trend::TccSuite::TccServer::tcAncPosition::LOCAL_LAN);
							tccAncInfo->MeAsITccAncInformant->dropLinkOf(currentIQ->my_Tua->VnSpec->GetDialer(i,bParam),(Trend::TccSuite::TccServer::tcAncPosition %) pos);
						}
					}
					catch(Exception^)
					{
					}
				}
			}	
			this->FreeTccRessource();
		}
	}
	if(bRetry)
	{
		iEvt = EVT_RETRY_CNX;
	}
	else
	{
		currentIQ->my_bConnectInProgress=false;
		if(	psReqEquipment && 
			sDevioTrendInfo.ulMCD &&
			currentIQ->my_bConnect &&
			currentIQ->my_sIQTimeEqualUpperLower != IQ_TIME_EQUAL &&
			currentIQ->my_IQTimediff.TotalSeconds > ((double) sDevioTrendInfo.ulMCD) )
		{
			return EVT_SET_TIME;
		}
		my_ReqCnxDcnx->FreeRequest();
		my_ReqCnxDcnx = nullptr;
		
		iEvt = this->GetEvtReqCnxDcnx();
		if(iEvt == DEVIO_STATEMACHINE_OK)
			iEvt = this->GetEvtReqRealTime();

	}
	return iEvt;
};
int DevIOTrendSite::ActSetTime(void)
{
	int iEvt = DEVIO_STATEMACHINE_OK;
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::ActSetTime ",my_ChannelAddress,my_CallAddress);

	PDEVIO_SRV_CNX psReqCnxDcnx=0;
	PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment=0;
	DevIOTrendIQ ^currentIQ=nullptr;

	switch(my_ReqCnxDcnx->usRid)
	{
		case DEVIO_RID_CONNECTION: 
			psReqCnxDcnx = (PDEVIO_SRV_CNX)my_ReqCnxDcnx->pRequest;
			currentIQ = getCurrentIQ(gcnew System::String((PSZ)psReqCnxDcnx->aucEquipmentAddress));
			break;
		case DEVIO_RID_EQUIPMENT:
			psReqEquipment = (PDEVIO_SRV_IOCTRL_EQUIPMENT) my_ReqCnxDcnx->pRequest;
			currentIQ = getCurrentIQ(gcnew System::String((PSZ)psReqEquipment->sEquipment[0].aucAddress));
			break;
	}
	if(currentIQ == nullptr)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::ActSetTime currentIQ == nullptr",my_ChannelAddress,my_CallAddress);
		my_ReqCnxDcnx->FreeRequest();
		my_ReqCnxDcnx = nullptr;
		iEvt = EVT_NOT_SEND_REQ;	
		return iEvt;	
	}
	Trend::TccSuite::TccServer::tcMsgClass ^MsgClass;	
	MsgClass = gcnew Trend::TccSuite::TccServer::tcMsgClass();	
	*MsgClass = Trend::TccSuite::TccServer::tcMsgClass::EOT; //ecriture attente ack
	UCHAR aucDataSend[255];
	System::DateTime LocalTime = System::DateTime::Now::get();
	sprintf((PSZ) aucDataSend,"T(H=%d,N=%d,D=%d,M=%d,Y=%d)",
			LocalTime.Hour,
			LocalTime.Minute,
			LocalTime.Day,
			LocalTime.Month,
			LocalTime.Year-2000);
	System::String	^DataSend = gcnew String((PSZ)aucDataSend);
	
	DevIOScreenMsg(DEVIO_SCR_GREEN,
		"\nSITE(%s|%s)::IQ(%s)::ActSetTime Encode:(%s)",
		my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
		DataSend);
	System::String ^aProtocoleString;
	CHAR aucProtoString[20];
	usProtoStringCount++;
	if(usProtoStringCount == 100)
		usProtoStringCount = 0;
	sprintf((PSZ)aucProtoString,"v%02d",usProtoStringCount);	
	aProtocoleString = gcnew String((PSZ)aucProtoString);
	System::String ^EncodedPinSendData;		
	System::String ^EncodedPin;
	EncodedPin = Trend::TccSuite::TcSupportB::TpsGeneralTrendFunctions::TpsGetEncodedPin(currentIQ->my_Tua->Outstation->Pin);		
	if(!System::String::IsNullOrEmpty(EncodedPin))
	{
		EncodedPinSendData = EncodedPin->Insert(EncodedPin->Length,DataSend);
		DevIOScreenMsg(DEVIO_SCR_GREEN,
		"\nSITE(%s|%s)::IQ(%s)::ActSetTime SEND (encoded):: %s",
			my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
			EncodedPinSendData);
	}
	else
	{
		DevIOScreenMsg(DEVIO_SCR_RED,
		"\nSITE(%s|%s)::IQ(%s)::ActSetTime code PIN (%s) not encoded",
			my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
			currentIQ->my_Tua->Outstation->Pin);
		EncodedPinSendData = DataSend;
	}
	
	Trend::TccSuite::TccServer::tcSendStatus theSendStatus;
	bool bTccRequestSenderDisable = false;
	try{
		bTccRequestSenderDisable = my_TccRequestsender->MeAsITccDisabled->prDisabled;
		if(bTccRequestSenderDisable)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::my_TccRequestsender->MeAsITccDisabled->prDisabled = TRUE",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
	}
	catch( Exception^)
	{
		if(bTccRequestSenderDisable)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::my_TccRequestsender = nullptr",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
		bTccRequestSenderDisable = true;
	}
	if(bTccRequestSenderDisable)
	{
		this->FreeTccRessource();
		if(this->StartTCC(false,currentIQ)==false)
		{
			DevIOScreenMsg(DEVIO_SCR_RED,
			"\nSITE(%s|%s)::IQ(%s)::ActSetTime StartTCC fail",
			my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
			my_ReqCnxDcnx->FreeRequest();
			my_ReqCnxDcnx = nullptr;
			iEvt = EVT_NOT_SEND_REQ;
			return iEvt;
		}
	}
	if(my_TccRequestsender->MeAsITccRequestSender->requestMessage(aProtocoleString->Substring(0,1),aProtocoleString->Substring(1,1),aProtocoleString->Substring(2,1),*MsgClass,EncodedPinSendData,currentIQ->my_Tua->Outstation->Address,currentIQ->my_Tua->Lan->Address, theSendStatus)==false)
	{
		//on aurra pas de reponse!
		DevIOScreenMsg(DEVIO_SCR_RED,
			"\nSITE(%s|%s)::IQ(%s)::ActSetTime SEND ERROR",
			my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
		this->FreeTccRessource();
		this->StartTCC(false,currentIQ);
		my_ReqCnxDcnx->FreeRequest();
		my_ReqCnxDcnx = nullptr;
		iEvt = EVT_NOT_SEND_REQ;	
	}
	DataSend = nullptr;
	MsgClass = nullptr;
	return iEvt;
}
int DevIOTrendSite::ActRepSetTime(void)
{
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::ActRepSetTime ",my_ChannelAddress,my_CallAddress);
	
	PDEVIO_SRV_CNX psReqCnxDcnx=0;
	PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment=0;
	DevIOTrendIQ ^currentIQ=nullptr;

	switch(my_ReqCnxDcnx->usRid)
	{
		case DEVIO_RID_CONNECTION: 
			psReqCnxDcnx = (PDEVIO_SRV_CNX)my_ReqCnxDcnx->pRequest;
			currentIQ = getCurrentIQ(gcnew System::String((PSZ)psReqCnxDcnx->aucEquipmentAddress));
			break;
		case DEVIO_RID_EQUIPMENT:
			psReqEquipment = (PDEVIO_SRV_IOCTRL_EQUIPMENT) my_ReqCnxDcnx->pRequest;
			currentIQ = getCurrentIQ(gcnew System::String((PSZ)psReqEquipment->sEquipment[0].aucAddress));
			break;
	}
	if(currentIQ == nullptr)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::ActRepSetTime currentIQ == nullptr",my_ChannelAddress,my_CallAddress);
		AckRequestWithState(my_ReqRealTime->pRequest,my_ReqRealTime->usRid,DEVIO_SYSTEM_ERROR);	
	}
	else
	{
		if(my_ReplyRcvd_aReason != Trend::TccSuite::TccServer::tcFailureReason::OK)
		{
			currentIQ->usNBReceiveError++;
			if(my_ReplyRcvd_aReason == Trend::TccSuite::TccServer::tcFailureReason::REQUEST_TIMED_OUT)
			{
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ActRepSetTime REQUEST_TIMED_OUT ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
				
			}
			else if(my_ReplyRcvd_aReason == Trend::TccSuite::TccServer::tcFailureReason::SYN_IN)
			{
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ActRepSetTime SYN_IN ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
				
			}
			else if(my_ReplyRcvd_aReason == Trend::TccSuite::TccServer::tcFailureReason::SITE_DISCONNECTED)
			{
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ActRepSetTime SITE_DISCONNECTED ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
				if(psReqCnxDcnx)
				{
					psReqCnxDcnx->sHeader.sStatus.usChannel = DEVIO_DISCONNECTION;
					psReqCnxDcnx->sHeader.sStatus.usEquipment = DEVIO_DISCONNECTION;
					psReqCnxDcnx->sHeader.sStatus.iFreeCodification = DEVIO_NO_ANSWER;
				}
				else if(psReqEquipment)
				{
					psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
				}
			}
			else
			{
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ActRepSetTime Reply not ok unknohw reason ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);		
			}
		}
		else
		{
			currentIQ->usNBReceiveError = 0;
			if(my_ReplyRcvd_aMsgClass == Trend::TccSuite::TccServer::tcMsgClass::ACK)
			{
				//c'est la reponse à une ecriture
				if(sDevioTrendInfo.bScreen)
						DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ActRepSetTime TP_ACK_6 ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);	
			}
			else if(my_ReplyRcvd_aMsgClass == Trend::TccSuite::TccServer::tcMsgClass::NAK)
			{
				if(sDevioTrendInfo.bScreen)
						DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ActRepSetTime TP_NAK_21 ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);		
			}
			else
			{
				if(sDevioTrendInfo.bScreen)
						DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ActRepSetTime MSGClass=%d ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,(short) my_ReplyRcvd_aMsgClass);
			}
		}
	}
	my_ReqCnxDcnx->FreeRequest();
	my_ReqCnxDcnx = nullptr;
	int iEvt = this->GetEvtReqCnxDcnx();
	if(iEvt == DEVIO_STATEMACHINE_OK)
	{
		iEvt = this->GetEvtReqRealTime();
	}
	return iEvt;
}

int DevIOTrendSite::ActAllReadyDcnx(void)
{
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::ActAllReadyDcnx ",my_ChannelAddress,my_CallAddress);
	DepileReqCnxDcnx(); //depile la request de deconnexion
	if(my_ReqCnxDcnx == nullptr)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::ActAllReadyDcnx DepileReqCnxDcnx return nullptr",my_ChannelAddress,my_CallAddress);					   
		return DEVIO_STATEMACHINE_INHIBIT;
	}
	PDEVIO_SRV_CNX psReqCnxDcnx = (PDEVIO_SRV_CNX)my_ReqCnxDcnx->pRequest;
	psReqCnxDcnx->sHeader.sStatus.usChannel = DEVIO_DISCONNECTION;
	psReqCnxDcnx->sHeader.sStatus.usEquipment = DEVIO_DISCONNECTION;
	my_ReqCnxDcnx->FreeRequest();
	my_ReqCnxDcnx = nullptr;
	int iEvt = this->GetEvtReqCnxDcnx();
	if(iEvt == DEVIO_STATEMACHINE_OK)
		iEvt = this->GetEvtReqRealTime();
	return iEvt;
};
int DevIOTrendSite::ActReturnToNeutre(void)
{
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::ActReturnToNeutre ",my_ChannelAddress,my_CallAddress);
	return DEVIO_STATEMACHINE_OK;
};
int DevIOTrendSite::ActIllegal(void)
{
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::ActIllegal ",my_ChannelAddress,my_CallAddress);
	return DEVIO_STATEMACHINE_OK;
};
int DevIOTrendSite::ActAllReadyCnx(void)
{
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::ActAllReadyCnx ",my_ChannelAddress,my_CallAddress);
	DepileReqCnxDcnx(); //depile la request de deconnexion
	
	if(my_ReqCnxDcnx == nullptr)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::ActAllReadyCnx DepileReqCnxDcnx return nullptr",my_ChannelAddress,my_CallAddress);
						   
		return EVT_NOT_SEND_CNX;
	}
	PDEVIO_SRV_CNX psReqCnxDcnx = (PDEVIO_SRV_CNX)my_ReqCnxDcnx->pRequest;
	psReqCnxDcnx->sHeader.sStatus.usChannel = DEVIO_CONNECTION;
	psReqCnxDcnx->sHeader.sStatus.usEquipment = DEVIO_CONNECTION;
	my_ReqCnxDcnx->FreeRequest();
	my_ReqCnxDcnx = nullptr;
	int iEvt = this->GetEvtReqCnxDcnx();
	if(iEvt == DEVIO_STATEMACHINE_OK)
		iEvt = this->GetEvtReqRealTime();
	return iEvt;
};

int DevIOTrendSite::ActDislogin(void)
{
	//on signale la deconnexion pour ne plus empilé de de request
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::ActDislogin ",my_ChannelAddress,my_CallAddress);
	
	bool bfoundIQConnectedUseTrendNetwork = false;

	DepileReqCnxDcnx(); //depile la request de deconnexion
	PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment = (PDEVIO_SRV_IOCTRL_EQUIPMENT) my_ReqCnxDcnx->pRequest;

	DevIOTrendIQ ^currentIQ=nullptr;
	//le requete de deconnexion la requete en cour on l'arrette!
	if(my_ReqCnxDcnx != nullptr)
	{
		currentIQ = getCurrentIQ(gcnew System::String((PSZ)psReqEquipment->sEquipment[0].aucAddress));
		if(currentIQ != nullptr)
		{
			currentIQ->my_bConnect = false;
			if(sDevioTrendInfo.bScreen)
				DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::ActDislogin IQ(%s) ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
		}
		bfoundIQConnectedUseTrendNetwork = DevIOTrendInterface::global()->foundIQConnectedUseTrendNetwork((PSZ)psReqEquipment->sEquipment[0].aucEquipmentCallAddress,(PSZ)psReqEquipment->sHeader.aucChannelAddress);
		AckRequestWithState(my_ReqCnxDcnx->pRequest,my_ReqCnxDcnx->usRid,DEVIO_EQUIPMENT_DISCONNECTION);
		my_ReqCnxDcnx->FreeRequest();
		my_ReqCnxDcnx = nullptr;
	}
	if(currentIQ != nullptr)
	{
		if(!bfoundIQConnectedUseTrendNetwork)
		{
			this->ResetAllErrorLastCnx();
			this->FreeTccRessource();		
		}
		//on libere les request empilée;
		this->FreeIQRequests(currentIQ->my_iqAddress);
	}
	
	int iEvt = this->GetEvtReqCnxDcnx();
	if(iEvt == DEVIO_STATEMACHINE_OK)
		iEvt = this->GetEvtReqRealTime();
	return iEvt;
};
void DecodeObj(System::String ^StrVal,PDEVIO_SRV_OBJECT psObject)
{
	_DEVIO_TIME sDevIOTime;
	wchar_t *WCData;
	System::String ^StrValString = nullptr;
	System::String ^StrValString2 = nullptr;
	array<Char>^ ValString = nullptr;
	// Datation
	DevIOGetTime(&sDevIOTime);
	psObject->sTime = sDevIOTime;
	psObject->usState = DEVIO_OK;
	try
	{
		switch(psObject->usType)
		{
			case DEVIO_DATA_BOOL:
				if(StrVal[0] == L'I')
					psObject->sValue.b = TRUE;
				else if(StrVal[0] == L'O')
					psObject->sValue.b = FALSE;
				else
					psObject->sValue.b = Convert::ToBoolean(Convert::ToInt32(StrVal));
				break;
			case DEVIO_DATA_BYTE:			
			case DEVIO_DATA_UCHAR:
			case DEVIO_DATA_CHAR:
				psObject->sValue.by = Convert::ToByte(StrVal);
				break;
			case DEVIO_DATA_USHORT:
				psObject->sValue.us = Convert::ToUInt16(StrVal);
				break;
			case DEVIO_DATA_SHORT:  
				psObject->sValue.s = Convert::ToInt16(StrVal);
				break;
			case DEVIO_DATA_UINT:
				psObject->sValue.ui = Convert::ToUInt32(StrVal);
				break;
			case DEVIO_DATA_INT:		
				psObject->sValue.i = Convert::ToInt32(StrVal);
				break;
			case DEVIO_DATA_ULONG:
				psObject->sValue.ui = Convert::ToUInt32(StrVal);
			case DEVIO_DATA_LONG:
				psObject->sValue.i = Convert::ToUInt32(StrVal);
				break;
			case DEVIO_DATA_FLOAT:	
				psObject->sValue.f =  Convert::ToSingle(StrVal);
				break;
			case DEVIO_DATA_DOUBLE:
				psObject->sValue.d = Convert::ToDouble(StrVal);
				break;
			case DEVIO_DATA_STRING:	
				StrValString = StrVal->Trim(L'\"');
				StrValString2 = StrValString->TrimEnd(L'\"');
				ValString = StrValString->ToCharArray();
				psObject->sValue.sBuffer.usLength = (USHORT) min( (psObject->sValue.sBuffer.usLengthMax),(2*ValString->Length));
				USHORT usCmp;
				WCData = (wchar_t*)psObject->sValue.sBuffer.pvData;
				for(usCmp=0; usCmp < (psObject->sValue.sBuffer.usLength/2); usCmp++)
				{
					WCData[usCmp] = ValString[usCmp];
				}
				ValString = nullptr;
				StrValString = nullptr;
				StrValString2 = nullptr;
				break;
			default:
				psObject->usState = DEVIO_NOT_SUPPORTED;
				break;

		}
	}
	catch( System::OverflowException^)
	{
		psObject->usState = DEVIO_TOO_SMALL;
	}
	catch( System::FormatException^)
	{	
		System::String ^StrVal2;
		StrVal2 = StrVal->Replace(L".",L",");
		try
		{
			switch(psObject->usType)
			{
				case DEVIO_DATA_FLOAT:	
					psObject->sValue.f =  Convert::ToSingle(StrVal2);
					break;
				case DEVIO_DATA_DOUBLE:
					psObject->sValue.d = Convert::ToDouble(StrVal2);
					break;
				default:
					psObject->usState = DEVIO_BAD_CONFIG;
					break;
			}
		}
		catch( System::OverflowException^)
		{
			psObject->usState = DEVIO_TOO_SMALL;
		}
		catch( System::FormatException^)
		{
			psObject->usState = DEVIO_BAD_CONFIG;
		}
		catch( System::ArgumentException^)
		{
			psObject->usState = DEVIO_NO_DATA;
		}
		StrVal2 = nullptr;		
	}
	catch( System::ArgumentException^)
	{
		psObject->usState = DEVIO_NO_DATA;
	}
}
void DecodeValDevio(System::String ^ReplyRcvd_Data,PDEVIO_SRV_READWRITE psSrvReadWrite)
{
	USHORT usCmp;
	for(usCmp = 0 ; usCmp < psSrvReadWrite->usNumberOfData ; usCmp++)
	{
		if(psSrvReadWrite->sObject[usCmp].usTypeIO == DEVIO_OUTPUT)
		{
			psSrvReadWrite->sObject[usCmp].usState = DEVIO_NO_BD_REFRESH;
		}
		else
		{
			int indexPS;
			int indexPE;
			System::String ^objAdd = gcnew String((PSZ)psSrvReadWrite->sObject[usCmp].aucAddress);
			System::String ^objPrefixAdd;
			if(sDevioTrendInfo.bScreen)
				DevIOScreenMsg(DEVIO_SCR_BLACK,"\nDecodeValDevio OBJ %s",objAdd);
			indexPS = objAdd->IndexOf(L"(");			
			indexPE = objAdd->LastIndexOf(L")");		
			if((indexPS < 0)||
				(indexPE <= indexPS))
			{
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_RED,"\nDecodeValDevio DEVIO_BAD_PARAMETERS0");

				psSrvReadWrite->sObject[usCmp].usState = DEVIO_BAD_PARAMETERS;
			}
			else
			{
				int iLength = indexPE - (indexPS +1);
				if(iLength <= 0)
				{
					if(sDevioTrendInfo.bScreen)
						DevIOScreenMsg(DEVIO_SCR_RED,"\nDecodeValDevio DEVIO_BAD_PARAMETERS1");
					psSrvReadWrite->sObject[usCmp].usState = DEVIO_BAD_PARAMETERS;
				}
				else
				{
					System::String ^TypeVal;
					TypeVal = objAdd->Substring((indexPS +1),iLength);
					if(sDevioTrendInfo.bScreen)
						DevIOScreenMsg(DEVIO_SCR_BLACK,"\nDecodeValDevio Type %s",TypeVal);
					objPrefixAdd = objAdd->Remove(indexPS);
					if(ReplyRcvd_Data->Contains(objPrefixAdd))
					{
						int indexStart,indexStop;
						int indexCurrentData =ReplyRcvd_Data->IndexOf(objPrefixAdd);
						System::String ^ReplyRcvd_Data2;
						ReplyRcvd_Data2 = ReplyRcvd_Data->Substring(indexCurrentData);	
						if(TypeVal->Contains("(") && TypeVal->Contains(")"))
						{
							System::String ^prefixTypeVal = TypeVal->Remove(TypeVal->IndexOf("(")+1);
							indexStart = ReplyRcvd_Data2->IndexOf(prefixTypeVal);
							if(indexStart >= 0)
								indexStop = ReplyRcvd_Data2->IndexOf(L")",indexStart);
							TypeVal = TypeVal->Substring(TypeVal->IndexOf("(")+1);
							TypeVal = TypeVal->Remove(TypeVal->IndexOf(")"));
						}
						else
						{
							indexStart = ReplyRcvd_Data2->IndexOf(L"(");
							indexStop = ReplyRcvd_Data2->IndexOf(L")");
						}
						if((indexStart >= 0)&&
							(indexStop > indexStart)	)
						{
							array<Char>^PartOfData =ReplyRcvd_Data2->ToCharArray(indexStart,(indexStop-indexStart) + 1);
							System::String ^strPartOfData = gcnew String(PartOfData);
							int IndexTypeVal = strPartOfData->IndexOf(TypeVal);
							if(IndexTypeVal >= 0)
							{
								int IndexFin;
								int Indexequal = strPartOfData->IndexOf(L'=',IndexTypeVal);
								if(Indexequal >=0)
								{
									IndexFin = strPartOfData->IndexOf(L',',Indexequal);
									if(IndexFin < 0)
									{
										IndexFin = strPartOfData->IndexOf(L')',Indexequal);
									}
								}
								if((Indexequal < 0)&&
								   (IndexFin < 0)		)
								{
									psSrvReadWrite->sObject[usCmp].usState = DEVIO_NOT_FOUND;
								}
								else
								{
									int iLen = IndexFin-Indexequal;
									array<Char> ^ArrayVal = strPartOfData->ToCharArray(Indexequal+1,iLen);
									ArrayVal[iLen-1] = 0;		
									System::String ^StrVal = gcnew System::String(ArrayVal);
									DecodeObj(StrVal,&psSrvReadWrite->sObject[usCmp]);		
									StrVal = nullptr;
									ArrayVal = nullptr;	
								}
							}
							else
							{
								psSrvReadWrite->sObject[usCmp].usState = DEVIO_NOT_FOUND;
							}
							PartOfData = nullptr;
							strPartOfData = nullptr;
						}
						else
						{
							psSrvReadWrite->sObject[usCmp].usState = DEVIO_NOT_FOUND;
						}
						ReplyRcvd_Data2= nullptr;
					}
					else
					{	//object non present dans la reponse
						psSrvReadWrite->sObject[usCmp].usState = DEVIO_NOT_FOUND;
					}
				}
			}
			objAdd = nullptr;
			objPrefixAdd = nullptr;
		}				
	}
};
System::String^ EncodeValDevio(DEVIO_SRV_OBJECT	sObject)
{
	System::String^ val = nullptr;
	CHAR aucval[200];
	val = nullptr;
	switch(sObject.usType)
	{
		case DEVIO_DATA_BOOL:
			if(sObject.sValue.b == TRUE)
				val = gcnew String("=I");
			else
				val = gcnew String("=O");
			break;
		case DEVIO_DATA_BYTE:
		case DEVIO_DATA_UCHAR:
		case DEVIO_DATA_CHAR:
		case DEVIO_DATA_USHORT:
		case DEVIO_DATA_SHORT:       
		case DEVIO_DATA_UINT:
		case DEVIO_DATA_INT:
		case DEVIO_DATA_ULONG:
		case DEVIO_DATA_LONG:
			 sprintf((PSZ) aucval,"=%d",sObject.sValue.i);
			 val = gcnew String((PSZ) aucval);
			break;
		case DEVIO_DATA_FLOAT:
			sprintf((PSZ) aucval,"=%f",sObject.sValue.f);
			val = gcnew String((PSZ) aucval);
			val->Replace(L',',L'.');
			break;
		case DEVIO_DATA_DOUBLE:
			sprintf((PSZ) aucval,"=%f",sObject.sValue.d);
			val = gcnew String((PSZ) aucval);
			val->Replace(L',',L'.');
			break;
		case DEVIO_DATA_STRING:
			val = gcnew String((wchar_t*) sObject.sValue.sBuffer.pvData);
			val->Insert(0,L"=\"");
			val->Insert(val->Length,L"\"");
			break;
	}
	return val;
};

int ExtractNumResource(System::String ^ Address)
{
	int intAddress = 0;
	int indexStart = Address->IndexOf(L"(");
	if(indexStart >= 0)
	{
		Address = Address->Remove(indexStart);
		Address = Address->Remove(0,1);
		try
		{
			intAddress = Convert::ToInt32(Address);
		}
		catch( Exception^ )
		{
			intAddress = 0;
		}
	}
	return intAddress;
}

System::String ^ EncodeReadV2(PDEVIO_SRV_READWRITE pRead)
{
	List<int> ressources;
	ressources.Clear();
	System::String ^blocbAddress = gcnew System::String((PSZ)pRead->aucBlocAddress);
	System::String ^filtreIQ2 = "";
	if(blocbAddress->Contains("/?*"))
		filtreIQ2 = "/?*";
	wchar_t FirstChar = blocbAddress[0];
	int indexEndAddress = blocbAddress->IndexOf(L"(");
	if(indexEndAddress == -1)
		return nullptr;
	System::String ^EndAddress = blocbAddress->Substring(indexEndAddress);
	for(USHORT usCmp = 0 ; usCmp < pRead->usNumberOfData ; usCmp++)
	{
		DEVIO_SRV_OBJECT  Object = pRead->sObject[usCmp];
		INT iNum = ExtractNumResource( gcnew System::String((PSZ)Object.aucAddress));
		if(iNum > 0)
		{
			if(!ressources.Contains(iNum))
				ressources.Add(iNum);
		}	
	}
	if(!ressources.Count)
		return blocbAddress;
	ressources.Sort();
	System::String ^EncodedString = gcnew System::String("");
	if(ressources.Count == 1)
	{
		EncodedString = FirstChar.ToString() + ressources[0].ToString() + EndAddress;
		return EncodedString;
	}
	List<int> differences;
	int maxDifference = 0;
	for(int i=0; i < ressources.Count ; i++)
	{
		if(i < (ressources.Count - 1))
		{
			if((ressources[i+1]-ressources[i]) > maxDifference)
				maxDifference = ressources[i+1]-ressources[i]; 
			differences.Add(ressources[i+1]-ressources[i]);
		}
	}
	if(maxDifference <= 2)
	{
		EncodedString = FirstChar.ToString() + ressources[0].ToString() + "-" + ressources[ressources.Count-1].ToString() + filtreIQ2 + EndAddress;
		return EncodedString;
	}
	int indexOfSeparation = differences.IndexOf(maxDifference);
	List<int> ressourcesA;
	List<int> ressourcesB;	
	for(int i=0; i < ressources.Count ; i++)
	{ 
		if(i < indexOfSeparation+1)
			ressourcesA.Add( ressources[i]);
		else
			ressourcesB.Add( ressources[i]);
	}
	if(ressourcesA.Count == 1)
	{
		EncodedString += FirstChar.ToString() + ressources[0].ToString() + EndAddress;
	}
	else
	{
		List<int> differencesA;
		int maxDifferenceA = 0;
		for(int i=0; i < ressourcesA.Count ; i++)
		{
			if(i < (ressourcesA.Count - 1))
			{
				if((ressourcesA[i+1]-ressourcesA[i]) > maxDifferenceA)
					maxDifferenceA = ressourcesA[i+1]-ressourcesA[i]; 
				differencesA.Add(ressourcesA[i+1]-ressourcesA[i]);
			}
		}
		if(maxDifferenceA <= 2)
		{
			EncodedString += FirstChar.ToString() + ressourcesA[0].ToString() + "-" + ressourcesA[ressourcesA.Count-1].ToString() + filtreIQ2 + EndAddress;
		}
		else
		{
			int indexOfSeparationA = differencesA.IndexOf(maxDifferenceA);
			List<int> ressourcesA1;
			List<int> ressourcesA2;
			for(int i=0; i < ressourcesA.Count ; i++)
			{ 
				if(i < indexOfSeparationA+1)
					ressourcesA1.Add( ressourcesA[i]);
				else
					ressourcesA2.Add( ressourcesA[i]);
			}
			if(ressourcesA1.Count == 1)
			{
				EncodedString += FirstChar.ToString() + ressourcesA1[0].ToString() + EndAddress;
			}
			else
			{
				EncodedString += FirstChar.ToString() + ressourcesA1[0].ToString() + "-" + ressourcesA1[ressourcesA1.Count-1].ToString() + filtreIQ2 + EndAddress;
			}
			EncodedString += ",";
			if(ressourcesA2.Count == 1)
			{
				EncodedString += FirstChar.ToString() + ressourcesA2[0].ToString() + EndAddress;
			}
			else
			{
				EncodedString += FirstChar.ToString() + ressourcesA2[0].ToString() + "-" + ressourcesA2[ressourcesA2.Count-1].ToString() + filtreIQ2 + EndAddress;
			}
		}
	}

	EncodedString += ",";

	if(ressourcesB.Count == 1)
	{
		EncodedString += FirstChar.ToString() + ressourcesB[0].ToString() + EndAddress;
	}
	else
	{
		List<int> differencesB;
		int maxDifferenceB = 0;
		for(int i=0; i < ressourcesB.Count ; i++)
		{
			if(i < (ressourcesB.Count - 1))
			{
				if((ressourcesB[i+1]-ressourcesB[i]) > maxDifferenceB)
					maxDifferenceB = ressourcesB[i+1]-ressourcesB[i]; 
				differencesB.Add(ressourcesB[i+1]-ressourcesB[i]);
			}
		}
		if(maxDifferenceB <= 2)
		{
			EncodedString += FirstChar.ToString() + ressourcesB[0].ToString() + "-" + ressourcesB[ressourcesB.Count-1].ToString() + filtreIQ2 + EndAddress;
		}
		else
		{
			int indexOfSeparationB = differencesB.IndexOf(maxDifferenceB);

			List<int> ressourcesB1;
			List<int> ressourcesB2;
			for(int i=0; i < ressourcesB.Count ; i++)
			{ 
				if(i < indexOfSeparationB+1)
					ressourcesB1.Add( ressourcesB[i]);
				else
					ressourcesB2.Add( ressourcesB[i]);
			}
			if(ressourcesB1.Count == 1)
			{
				EncodedString += FirstChar.ToString() + ressourcesB1[0].ToString() + EndAddress;
			}
			else
			{
				EncodedString += FirstChar.ToString() + ressourcesB1[0].ToString() + "-" + ressourcesB1[ressourcesB1.Count-1].ToString() + filtreIQ2 + EndAddress;
			}
			EncodedString += ",";
			if(ressourcesB2.Count == 1)
			{
				EncodedString += FirstChar.ToString() + ressourcesB2[0].ToString() + EndAddress;
			}
			else
			{
				EncodedString += FirstChar.ToString() + ressourcesB2[0].ToString() + "-" + ressourcesB2[ressourcesB2.Count-1].ToString() + filtreIQ2 + EndAddress;
			}
		}
	}
	return EncodedString;
}


System::String ^ EncodeReqRealTime(USHORT usRid,PVOID pRequest,Trend::TccSuite::TccServer::tcMsgClass ^MsgClass,PUSHORT pusError)
{
	
	PDEVIO_SRV_READWRITE	psSrvReadWrite;
	USHORT usNbDatatoRead = 0;
	BOOL bDataToRead = FALSE;
	BOOL bDataToWrite = FALSE;
	USHORT usNbDatatoWrite = 0;
	USHORT usCmp;
	System::String ^DataSend=nullptr;
	*pusError = DEVIO_OK;
	switch(usRid)
	{
	case DEVIO_RID_READ :
		
		psSrvReadWrite = (PDEVIO_SRV_READWRITE)pRequest ;
		*MsgClass = Trend::TccSuite::TccServer::tcMsgClass::ENQ; //Lecture attente Data	
		if((strcmp((PSZ)psSrvReadWrite->aucBlocAddress,"")== 0)||
		   (strcmp((PSZ)psSrvReadWrite->aucBlocAddress,"FREE")== 0))
		{

			for(usCmp = 0 ; usCmp < psSrvReadWrite->usNumberOfData ; usCmp++)
			{
				if(psSrvReadWrite->sObject[usCmp].usTypeIO != DEVIO_OUTPUT)
				{
					usNbDatatoRead++;
				}		
			}
			if(usNbDatatoRead != 0 )
			{
				array<String^>^strObjects = gcnew array<String^>(usNbDatatoRead);
				USHORT uscmpReadData = 0;

				for(usCmp = 0 ; usCmp < psSrvReadWrite->usNumberOfData ; usCmp++)
				{
					if(psSrvReadWrite->sObject[usCmp].usTypeIO != DEVIO_OUTPUT)
					{
						System::String ^strObject = gcnew String((PSZ) psSrvReadWrite->sObject[usCmp].aucAddress); 
						strObjects[uscmpReadData] = strObject;
						uscmpReadData++;
						strObject = nullptr;
					}
				}
				DataSend = System::String::Join(L",",strObjects);
				strObjects = nullptr;
			}
			else
			{
				*pusError = DEVIO_NO_BD_REFRESH;
			}
		}
		else
		{
			for(usCmp = 0 ; usCmp < psSrvReadWrite->usNumberOfData ; usCmp++)
			{
				if(psSrvReadWrite->sObject[usCmp].usTypeIO != DEVIO_OUTPUT)
				{
					bDataToRead	= TRUE;
					break;
				}	
			}
			if(bDataToRead)
			{	
				if(sDevioTrendInfo.bOldRealTime)
					DataSend = gcnew String((PSZ) psSrvReadWrite->aucBlocAddress);
				else
					DataSend = EncodeReadV2(psSrvReadWrite);
			}
			else
			{
				*pusError = DEVIO_NO_BD_REFRESH;
			}
		}
		break;
	case DEVIO_RID_WRITE :
		psSrvReadWrite = (PDEVIO_SRV_READWRITE)pRequest ;
		*MsgClass = Trend::TccSuite::TccServer::tcMsgClass::EOT; //ecriture attente ack
		for(usCmp = 0 ; usCmp < psSrvReadWrite->usNumberOfData ; usCmp++)
		{
			if(psSrvReadWrite->sObject[usCmp].usTypeIO != DEVIO_INPUT)
			{
				usNbDatatoWrite++;
			}		
		}
		DevIOScreenMsg(DEVIO_SCR_GREEN,
			"\nEncodeReqRealTime: number data to write = %d",
			usNbDatatoWrite);
		if(usNbDatatoWrite != 0 )
		{
			if((usNbDatatoWrite == 1)&&
				(strcmp((PSZ)psSrvReadWrite->sObject[0].aucAddress,"SYNCHROTIME")== 0)	)
			{
				if(psSrvReadWrite->sObject[0].sValue.b != FALSE)
				{
					UCHAR aucDataSend[255];
					System::DateTime LocalTime = System::DateTime::Now::get();
					sprintf((PSZ) aucDataSend,"T(H=%d,N=%d,D=%d,M=%d,Y=%d)",
							LocalTime.Hour,
							LocalTime.Minute,
							LocalTime.Day,
							LocalTime.Month,
							LocalTime.Year-2000);
					DataSend = gcnew String((PSZ)aucDataSend);
				}
			}
			else
			{
				array<String^>^strObjects = gcnew array<String^>(usNbDatatoWrite);
				USHORT uscmpReadWrite = 0;		
				for(usCmp = 0 ; usCmp < psSrvReadWrite->usNumberOfData ; usCmp++)
				{
					if(psSrvReadWrite->sObject[usCmp].usTypeIO != DEVIO_INPUT)
					{			
						System::String ^val;
						val = EncodeValDevio(psSrvReadWrite->sObject[usCmp]);		
						if(val != nullptr)
						{
							DevIOScreenMsg(DEVIO_SCR_GREEN,
								"\n	Data(uscmp = %d) EncodeValDevio return = %s",
								usCmp,
								val);
							bDataToWrite = TRUE;
							System::String ^strObject = gcnew String((PSZ) psSrvReadWrite->sObject[usCmp].aucAddress); 
							int indexparanthese	= strObject->IndexOf(L"(");
							System::String ^strObjectVal = strObject->Insert(indexparanthese+2,val);
							strObjects[uscmpReadWrite] = strObjectVal;
							DevIOScreenMsg(DEVIO_SCR_GREEN,
								"\nEncodeReqRealTime: Data(uscmp = %d) = %s",
								usCmp, strObjects[uscmpReadWrite]);
							uscmpReadWrite++;
							strObject = nullptr;
							val = nullptr;
						}
						else
						{
							usNbDatatoWrite--;
							strObjects->Resize(strObjects,usNbDatatoWrite);
							psSrvReadWrite->sObject[usCmp].usState = DEVIO_BAD_CONFIG;
						}			
					}
				}
				if(bDataToWrite)
				{
					DataSend = System::String::Join(L",",strObjects);
					DevIOScreenMsg(DEVIO_SCR_GREEN,
								"\nEncodeReqRealTime: DataSend = %s",
								DataSend);
				}
				else 
					*pusError = DEVIO_BAD_CONFIG; // on a rien de valide à envoyé;		
				strObjects = nullptr;
			}
		}
		else
		{
			*pusError = DEVIO_NO_BD_REFRESH;
		}
		break;
	case DEVIO_RID_FILE :
		*pusError = DEVIO_NOT_SUPPORTED;
		break;
	case DEVIO_RID_READ_DAYTIME :
	case DEVIO_RID_WRITE_DAYTIME :
		// Lecture écriture de l'heure équipement.
		*pusError = DEVIO_NOT_SUPPORTED;
		break;
	default:
		*pusError = DEVIO_NOT_SUPPORTED;
		break;
	}
	return DataSend;
};

System::String ^EncodeReqAutoConf(bool bIQ3,DiscovContext ^CtxDiscov,PUSHORT pusError)
{
	System::String ^DataSend=nullptr;
	*pusError = DEVIO_OK;
	if(CtxDiscov->ListDiscoveryRequest.Count == 0)
	{
		//création de la liste 
		if(bIQ3)
		{
			CtxDiscov->ListDiscoveryRequest.Add("T(M),S(V)");
			CtxDiscov->ListDiscoveryRequest.Add("T(M),I(S)");
			CtxDiscov->ListDiscoveryRequest.Add("T(M),K(V)");
			CtxDiscov->ListDiscoveryRequest.Add("T(M),W(S)");
			CtxDiscov->ListDiscoveryRequest.Add("T(M),D(V)");
			CtxDiscov->ListDiscoveryRequest.Add("T(M),P(P,Sc)");
		}
		else
		{
			CtxDiscov->ListDiscoveryRequest.Add("T(M),S/?*(V)");
			CtxDiscov->ListDiscoveryRequest.Add("T(M),I/?*(S)");
			CtxDiscov->ListDiscoveryRequest.Add("T(M),K/?*(V)");
			CtxDiscov->ListDiscoveryRequest.Add("T(M),W/?*(S)");
			CtxDiscov->ListDiscoveryRequest.Add("T(M),D/?*(V)");
			CtxDiscov->ListDiscoveryRequest.Add("T(M),P{S>0}(P,S)");
		}
	}	
	if(CtxDiscov->ListDiscoveryRequest.Count != 0)
	{
		//on prend toujours le premier!
		DataSend = CtxDiscov->ListDiscoveryRequest[0];
		//on l'enleve de la liste d'autodécouverte
		CtxDiscov->ListDiscoveryRequest.RemoveAt(0);
	}
	else
	{
		*pusError = DEVIO_SYSTEM_ERROR;
	}
return DataSend;
}

int DevIOTrendSite::ActEmetReq(void)
{
	int iEvt = DEVIO_STATEMACHINE_OK;
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::ActEmetReq ",my_ChannelAddress,my_CallAddress);
	DepileReqRealTime();//depile la request REALTIME
	
	if(my_ReqRealTime == nullptr)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::ActEmetReq DepileReqRealTime return nullptr",my_ChannelAddress,my_CallAddress);	
		iEvt = EVT_NOT_SEND_REQ;
		return iEvt;
	}
	PDEVIO_SRV_READWRITE	psSrvReadWrite = (PDEVIO_SRV_READWRITE) my_ReqRealTime->pRequest;
	DevIOTrendIQ ^currentIQ = getCurrentIQ(gcnew System::String((PSZ)psSrvReadWrite->aucEquipmentAddress));
	if(currentIQ == nullptr)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::ActEmetReq currentIQ == nullptr",my_ChannelAddress,my_CallAddress);
		AckRequestWithState(my_ReqRealTime->pRequest,my_ReqRealTime->usRid,DEVIO_SYSTEM_ERROR);
		my_ReqRealTime->FreeRequest();
		my_ReqRealTime = nullptr;
		iEvt = EVT_NOT_SEND_REQ;	
		return iEvt;	
	}
	Trend::TccSuite::TccServer::tcMsgClass ^MsgClass;
	System::String ^DataSend;	
	MsgClass = gcnew Trend::TccSuite::TccServer::tcMsgClass();	
	USHORT usError;
	DataSend = EncodeReqRealTime(my_ReqRealTime->usRid,my_ReqRealTime->pRequest,MsgClass,&usError);
	if((usError == DEVIO_OK)&&
		(DataSend != nullptr)	)
	{
		DevIOScreenMsg(DEVIO_SCR_GREEN,
			"\nSITE(%s|%s)::IQ(%s)::ActEmetReq EncodeReqRealTime:(%s)",
			my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
			DataSend);
		System::String ^aProtocoleString;
		CHAR aucProtoString[20];
		usProtoStringCount++;
		if(usProtoStringCount == 100)
			usProtoStringCount = 0;
		if(currentIQ->my_bTypeIQ3 == FALSE)
		{
			sprintf((PSZ)aucProtoString,"v%02d",usProtoStringCount); 
		}
		else
		{
			//pour avoir une date non numéroté et une seule  "T(M=.." au lieu de T1(M=.."
			if(DataSend[0] == L'T')
				sprintf((PSZ)aucProtoString,"v%02d",usProtoStringCount);
			else
				sprintf((PSZ)aucProtoString,"t%02d",usProtoStringCount);
		}		
		aProtocoleString = gcnew String((PSZ)aucProtoString);
		System::String ^EncodedPinSendData;
		if(*MsgClass == Trend::TccSuite::TccServer::tcMsgClass::EOT)
		{
			System::String ^EncodedPin;
			EncodedPin = Trend::TccSuite::TcSupportB::TpsGeneralTrendFunctions::TpsGetEncodedPin(currentIQ->my_Tua->Outstation->Pin);		
			if(!System::String::IsNullOrEmpty(EncodedPin))
			{
				EncodedPinSendData = EncodedPin->Insert(EncodedPin->Length,DataSend);
				DevIOScreenMsg(DEVIO_SCR_GREEN,
				"\nSITE(%s|%s)::IQ(%s)::ActEmetReq SEND (encoded):: %s",
					my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
					EncodedPinSendData);
			}
			else
			{
				DevIOScreenMsg(DEVIO_SCR_RED,
				"\nSITE(%s|%s)::IQ(%s)::ActEmetReq code PIN (%s) not encoded",
					my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
					currentIQ->my_Tua->Outstation->Pin);
				EncodedPinSendData = DataSend;
			}
		}
		else
		{
			EncodedPinSendData = DataSend;
		}
		Trend::TccSuite::TccServer::tcSendStatus theSendStatus;
		bool bTccRequestSenderDisable = false;
		try{
			bTccRequestSenderDisable = my_TccRequestsender->MeAsITccDisabled->prDisabled;
			if(bTccRequestSenderDisable)
				DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::my_TccRequestsender->MeAsITccDisabled->prDisabled = TRUE",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
		}
		catch( Exception^)
		{
			if(bTccRequestSenderDisable)
				DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::my_TccRequestsender = nullptr",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
			bTccRequestSenderDisable = true;
		}
		if(bTccRequestSenderDisable)
		{
			this->FreeTccRessource();
			if(this->StartTCC(false,currentIQ)==false)
			{
				DevIOScreenMsg(DEVIO_SCR_RED,
				"\nSITE(%s|%s)::IQ(%s)::ActEmetReq StartTCC fail",
				my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
				AckRequestWithState(my_ReqRealTime->pRequest,my_ReqRealTime->usRid,DEVIO_SYSTEM_ERROR);
				my_ReqRealTime->FreeRequest();
				my_ReqRealTime = nullptr;
				iEvt = EVT_NOT_SEND_REQ;
				return iEvt;
			}
		}
		if(my_TccRequestsender->MeAsITccRequestSender->requestMessage(aProtocoleString->Substring(0,1),aProtocoleString->Substring(1,1),aProtocoleString->Substring(2,1),*MsgClass,EncodedPinSendData,currentIQ->my_Tua->Outstation->Address,currentIQ->my_Tua->Lan->Address, theSendStatus)==false)
		{
			//on aurra pas de reponse!
			DevIOScreenMsg(DEVIO_SCR_RED,
				"\nSITE(%s|%s)::IQ(%s)::ActEmetReq SEND ERROR",
				my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
			this->FreeTccRessource();
			this->StartTCC(false,currentIQ);
			AckRequestWithState(my_ReqRealTime->pRequest,my_ReqRealTime->usRid,DEVIO_SYSTEM_ERROR);
			my_ReqRealTime->FreeRequest();
			my_ReqRealTime = nullptr;
			iEvt = EVT_NOT_SEND_REQ;	
		}
	}
	else if(usError == DEVIO_OK)
	{
		DevIOScreenMsg(DEVIO_SCR_RED,
				"\nSITE(%s|%s)::IQ(%s)::ActEmetReq OK but no data to send",
				my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
		AckRequestWithState(my_ReqRealTime->pRequest,my_ReqRealTime->usRid,usError);
		my_ReqRealTime->FreeRequest();
		my_ReqRealTime = nullptr;
		iEvt = EVT_NOT_SEND_REQ;	
	}
	else
	{
		DevIOScreenMsg(DEVIO_SCR_RED,
				"\nSITE(%s|%s)::IQ(%s)::ActEmetReq ENCODE ERROR",
				my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
		AckRequestWithState(my_ReqRealTime->pRequest,my_ReqRealTime->usRid,usError);
		my_ReqRealTime->FreeRequest();
		my_ReqRealTime = nullptr;
		iEvt = EVT_NOT_SEND_REQ;	
	}
	DataSend = nullptr;
	MsgClass = nullptr;
	return iEvt;
};
LONG CalculNumValueWanted(PSZ pszIEContext,
						  LONG IntervalSecs,
						  short my_sIQTimeEqualUpperLower,
						  System::TimeSpan my_IQTimediff)
{
	long iNbMax = 1000;
	if( (strcmp(pszIEContext,"")!=0)&&(IntervalSecs))	
	{//! si il y a une date et une periode
		System::String ^StrIEcontext = gcnew String(pszIEContext);
		try
		{
			long long ticksIEContext = Convert::ToInt64(StrIEcontext);
			System::DateTime DateTimeIEcontext = System::DateTime::FromFileTime(ticksIEContext); 
			System::DateTime DateTimeLocal = System::DateTime::Now::get(); 
			System::DateTime DateTimeIQ;
			switch(my_sIQTimeEqualUpperLower)
			{
				case IQ_TIME_EQUAL:
					DateTimeIQ = DateTimeLocal;
					break;
				case IQ_TIME_UPPER:
					DateTimeIQ = DateTimeLocal.Add(my_IQTimediff);
					break;
				case IQ_TIME_LOWER:
					DateTimeIQ = DateTimeLocal.Subtract(my_IQTimediff);
					break;
			};		
			if(DateTimeIQ  > DateTimeIEcontext)
			{
				System::TimeSpan diffTime = DateTimeIQ.Subtract(DateTimeIEcontext);
				double dNbMax =  (diffTime.TotalSeconds/IntervalSecs);
				iNbMax = Convert::ToInt32(dNbMax);
				if(iNbMax > 1000)
					iNbMax = 1000;
				else if(iNbMax <= 0)
					iNbMax = 10;
			}
			else
			{
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCalculNumValueWanted Heure locale > heure Eq ");
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_GREEN,"\nOn demande 10 histo quand meme");
				iNbMax = 10 ;
			}
		}
		catch( Exception^ )
		{
			if(sDevioTrendInfo.bScreen)
				DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCalculNumValueWanted EXEPTION ");
			iNbMax = 1000;
		}
	}
	return(iNbMax);
};

int DevIOTrendSite::ActEmetHisto2(void)
{
	my_firstTrameHisto2 = true;
	ListHisto2Requests.Clear();
	Records.Clear();
	int iEvt = DEVIO_STATEMACHINE_OK;
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::ActEmetHisto2 ",my_ChannelAddress,my_CallAddress);
	DepileReqRealTime();
	if(my_ReqHisto == nullptr)
	{// Grave
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::ActEmetHisto2 DepileReqRealTime return nullptr",my_ChannelAddress,my_CallAddress);					   
		return EVT_NOT_SEND_HISTO;
	}
	PDEVIO_SRV_HISTORICAL pSrvHistorical = (PDEVIO_SRV_HISTORICAL) my_ReqHisto->pRequest;
	DevIOTrendIQ ^currentIQ = getCurrentIQ(gcnew System::String((PSZ)pSrvHistorical->aucEquipmentAddress));
	if(currentIQ == nullptr)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::ActEmetHisto2 currentIQ == nullptr",my_ChannelAddress,my_CallAddress);
		AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,DEVIO_BAD_CONFIG);
		my_ReqHisto->FreeRequest();
		my_ReqHisto = nullptr;
		iEvt = EVT_NOT_SEND_HISTO;
		return iEvt;
	}
	String ^AddHisto;
	AddHisto = gcnew String((PCHAR) pSrvHistorical->sHistorical.aucDirFileEquipment);
	System::String^ plotNumber = AddHisto->Substring(0,AddHisto->IndexOf(L','));
	plotNumber = plotNumber->Trim(L'P');
	System::String^ Periode = AddHisto->Substring(AddHisto->IndexOf(L',')+1);	
	try
	{
		my_iPlotNumber = Convert::ToInt32(plotNumber);
		my_iPeriod = Convert::ToInt32(Periode);
	}
	catch( Exception^ )
	{
		DevIOScreenMsg(DEVIO_SCR_RED,
			"\nSITE(%s|%s)::IQ(%s)::ActEmetHisto2 config Address histo Error :%s",
				my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
				AddHisto);
		AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,DEVIO_BAD_CONFIG);
		my_ReqHisto->FreeRequest();
		my_ReqHisto = nullptr;
		iEvt = EVT_NOT_SEND_HISTO;
		return iEvt;
	}
	System::String ^aProtocoleString;
	CHAR aucProtoString[20];
	usProtoStringCount++;
	if(usProtoStringCount == 100)
		usProtoStringCount = 0;
	sprintf((PSZ)aucProtoString,"t%02d",usProtoStringCount); 
	aProtocoleString = gcnew String((PSZ)aucProtoString);
	System::String ^FisrtSend = gcnew String("");
	FisrtSend = "P" + my_iPlotNumber + "(T,P,R,C)";
	Trend::TccSuite::TccServer::tcSendStatus theSendStatus;
	bool bTccRequestSenderDisable = false;
	try{
		bTccRequestSenderDisable = my_TccRequestsender->MeAsITccDisabled->prDisabled;
		if(bTccRequestSenderDisable)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::my_TccRequestsender->MeAsITccDisabled->prDisabled = TRUE",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
	}
	catch( Exception^)
	{
		if(bTccRequestSenderDisable)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::my_TccRequestsender = nullptr",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
		bTccRequestSenderDisable = true;
	}
	if(bTccRequestSenderDisable)
	{
		this->FreeTccRessource();
		if(this->StartTCC(false,currentIQ)==false)
		{
			DevIOScreenMsg(DEVIO_SCR_RED,
				"\nSITE(%s|%s)::IQ(%s)::ActEmetHisto2 StartTCC fail",
				my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
			AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,DEVIO_SYSTEM_ERROR);
			my_ReqHisto->FreeRequest();
			my_ReqHisto = nullptr;
			iEvt = EVT_NOT_SEND_REQ;
			return iEvt;
		}
	}
	if(my_TccRequestsender->MeAsITccRequestSender->requestMessage(aProtocoleString->Substring(0,1),aProtocoleString->Substring(1,1),aProtocoleString->Substring(2,1),Trend::TccSuite::TccServer::tcMsgClass::ENQ,FisrtSend,currentIQ->my_Tua->Outstation->Address,currentIQ->my_Tua->Lan->Address, theSendStatus)==false)
	{
		//on aurra pas de reponse!
		DevIOScreenMsg(DEVIO_SCR_RED,
			"\nSITE(%s|%s)::IQ(%s)::ActEmetHisto2 SEND ERROR",
			my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
		this->FreeTccRessource();
		this->StartTCC(false,currentIQ);
		AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,DEVIO_SYSTEM_ERROR);
		my_ReqHisto->FreeRequest();
		my_ReqHisto = nullptr;
		iEvt = EVT_NOT_SEND_REQ;	
	}
return iEvt;
};

Trend::TccSuite::TcTuaC::tcTrendLogIntervals retrieveLogInterval(int iperiod)
{
	switch(iperiod)
	{
		case 1:
			return Trend::TccSuite::TcTuaC::tcTrendLogIntervals::TC_LOG_1SEC;
			break;
		case 60:
			return Trend::TccSuite::TcTuaC::tcTrendLogIntervals::TC_LOG_1MIN;
			break;
		case 300:
			return Trend::TccSuite::TcTuaC::tcTrendLogIntervals::TC_LOG_5MINS;
			break;
		case 600:
			return Trend::TccSuite::TcTuaC::tcTrendLogIntervals::TC_LOG_10MINS;
			break;
		case 900:
			return Trend::TccSuite::TcTuaC::tcTrendLogIntervals::TC_LOG_15MINS;
			break;
		case 1200:
			return Trend::TccSuite::TcTuaC::tcTrendLogIntervals::TC_LOG_20MINS;
			break;
		case 1800:
			return Trend::TccSuite::TcTuaC::tcTrendLogIntervals::TC_LOG_30MINS;
			break;
		case 3600:
			return Trend::TccSuite::TcTuaC::tcTrendLogIntervals::TC_LOG_1HOUR;
			break;
		case 21600:
			return Trend::TccSuite::TcTuaC::tcTrendLogIntervals::TC_LOG_6HOURS;
			break;
		case 86400:
			return Trend::TccSuite::TcTuaC::tcTrendLogIntervals::TC_LOG_24HOURS;
			break;
		default:
			return Trend::TccSuite::TcTuaC::tcTrendLogIntervals::TC_LOG_NONE;
			break;
	}
}
int DevIOTrendSite::ActEmetHisto(void)
{
	my_currentProtocolV2=false;
	Trend::TccSuite::TcTuaC::Tua ^TuaLog;
	int iPlotNumber;
	int iPeriod;
	int iEvt = DEVIO_STATEMACHINE_OK;
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::ActEmetHisto ",my_ChannelAddress,my_CallAddress);
	DepileReqRealTime();
	if(my_ReqHisto == nullptr)
	{// Grave
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::ActEmetHisto DepileReqRealTime return nullptr",my_ChannelAddress,my_CallAddress);
						   
		return EVT_NOT_SEND_HISTO;
	}
	PDEVIO_SRV_HISTORICAL pSrvHistorical = (PDEVIO_SRV_HISTORICAL) my_ReqHisto->pRequest;
	DevIOTrendIQ ^currentIQ = getCurrentIQ(gcnew System::String((PSZ)pSrvHistorical->aucEquipmentAddress));
	if(currentIQ == nullptr)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::ActEmetHisto currentIQ == nullptr",my_ChannelAddress,my_CallAddress);
		AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,DEVIO_BAD_CONFIG);
		my_ReqHisto->FreeRequest();
		my_ReqHisto = nullptr;
		iEvt = EVT_NOT_SEND_HISTO;
		return iEvt;
	}

	if(currentIQ->my_Tua == nullptr)
	{//impossible! 
		DevIOScreenMsg(DEVIO_SCR_RED,
				"\nSITE(%s|%s)::IQ(%s)::ActEmetHisto ERROR my_Tua is nullptr",
					my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
		AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,DEVIO_SYSTEM_ERROR);
		my_ReqHisto->FreeRequest();
		my_ReqHisto = nullptr;
		iEvt = EVT_NOT_SEND_HISTO;
		return iEvt;
	}
	else
	{
		//on creé une autre reference à la tua pour les log;
		TuaLog = currentIQ->my_Tua;
	}
	
	String ^AddHisto;
	AddHisto = gcnew String((PCHAR) pSrvHistorical->sHistorical.aucDirFileEquipment);
	TuaLog->EntityRef->Entity = Trend::TccSuite::TcTuaC::tcDeviceEntity::TC_ENTITY_LOG;
	if(AddHisto->Contains(L"LOG,"))
	{
		String ^strSensor;
		String ^strIntervalSecs;
		int indexFirstVirgule = AddHisto->IndexOf(L',');
		int indexLastVirgule  = AddHisto->LastIndexOf(L',');
		if(	(indexLastVirgule > indexFirstVirgule)&&
			(indexFirstVirgule > 0))
		{			
			strSensor = AddHisto->Substring((indexFirstVirgule+1),(indexLastVirgule-(indexFirstVirgule+1)));
			strIntervalSecs = AddHisto->Substring(indexLastVirgule+1);
			if((strSensor != nullptr)&&
			  (strIntervalSecs != nullptr))
			{
				try
				{
					TuaLog->EntityRef->MeAsITuaLog->SensorNumber = Convert::ToInt32(strSensor);
					TuaLog->EntityRef->MeAsITuaLog->IntervalSecs = (long) Convert::ToInt32(strIntervalSecs);
				}
				catch( System::OverflowException^)
				{
					DevIOScreenMsg(DEVIO_SCR_RED,
					"\nSITE(%s|%s)::IQ(%s)::ActEmetHisto OverflowException Error :%s,%s",
						my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
						strSensor,strIntervalSecs);
					AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,DEVIO_BAD_CONFIG);
					my_ReqHisto->FreeRequest();
					my_ReqHisto = nullptr;
					iEvt = EVT_NOT_SEND_HISTO;
					return iEvt;
				}
				catch( System::FormatException^)
				{
					DevIOScreenMsg(DEVIO_SCR_RED,
					"\nSITE(%s|%s)::IQ(%s)::ActEmetHisto FormatException Error :%s,%s",
						my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
						strSensor,strIntervalSecs);
					AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,DEVIO_BAD_CONFIG);
					my_ReqHisto->FreeRequest();
					my_ReqHisto = nullptr;
					iEvt = EVT_NOT_SEND_HISTO;
					return iEvt;					
				}
				catch( System::ArgumentException^)
				{
					DevIOScreenMsg(DEVIO_SCR_RED,
					"\nSITE(%s|%s)::IQ(%s)::ActEmetHisto ArgumentException Error :%s,%s",
						my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
						strSensor,strIntervalSecs);
					AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,DEVIO_BAD_CONFIG);
					my_ReqHisto->FreeRequest();
					my_ReqHisto = nullptr;
					iEvt = EVT_NOT_SEND_HISTO;
					return iEvt;					
				}			
			}
			else
			{
				DevIOScreenMsg(DEVIO_SCR_RED,
					"\nSITE(%s|%s)::IQ(%s)::ActEmetHisto config Address histo Error :%s",
						my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
						AddHisto);
				AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,DEVIO_BAD_CONFIG);
				my_ReqHisto->FreeRequest();
				my_ReqHisto = nullptr;
				iEvt = EVT_NOT_SEND_HISTO;
				return iEvt;
			}
		}
		else if(indexFirstVirgule > 0)
		{
			strSensor = AddHisto->Substring((indexFirstVirgule+1),(indexLastVirgule-(indexFirstVirgule+1)));
			if(strSensor != nullptr)
			{
				try
				{
					TuaLog->EntityRef->MeAsITuaLog->SensorNumber = Convert::ToInt32(strSensor);
					TuaLog->EntityRef->MeAsITuaLog->IntervalSecs = 0;
				}
				catch( System::OverflowException^)
				{
					DevIOScreenMsg(DEVIO_SCR_RED,
					"\nSITE(%s|%s)::IQ(%s)::ActEmetHisto OverflowException Error :%s",
						my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
						strSensor);
					AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,DEVIO_BAD_CONFIG);
					my_ReqHisto->FreeRequest();
					my_ReqHisto = nullptr;
					iEvt = EVT_NOT_SEND_HISTO;
					return iEvt;
				}
				catch( System::FormatException^)
				{
					DevIOScreenMsg(DEVIO_SCR_RED,
					"\nSITE(%s|%s)::IQ(%s)::ActEmetHisto FormatException Error :%s",
						my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
						strSensor);
					AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,DEVIO_BAD_CONFIG);
					my_ReqHisto->FreeRequest();
					my_ReqHisto = nullptr;
					iEvt = EVT_NOT_SEND_HISTO;
					return iEvt;				
				}
				catch( System::ArgumentException^)
				{
					DevIOScreenMsg(DEVIO_SCR_RED,
					"\nSITE(%s|%s)::IQ(%s)::ActEmetHisto ArgumentException Error :%s",
						my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
						strSensor);
					AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,DEVIO_BAD_CONFIG);
					my_ReqHisto->FreeRequest();
					my_ReqHisto = nullptr;
					iEvt = EVT_NOT_SEND_HISTO;
					return iEvt;					
				}
			}
			else
			{
				DevIOScreenMsg(DEVIO_SCR_RED,
					"\nSITE(%s|%s)::IQ(%s)::ActEmetHisto config Address histo Error :%s",
						my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
						AddHisto);
				AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,DEVIO_BAD_CONFIG);
				my_ReqHisto->FreeRequest();
				my_ReqHisto = nullptr;
				iEvt = EVT_NOT_SEND_HISTO;
				return iEvt;
			}
		}
		else
		{
			DevIOScreenMsg(DEVIO_SCR_RED,
					"\nSITE(%s|%s)::IQ(%s)::ActEmetHisto config Address histo Error :%s",
						my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
						AddHisto);
				AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,DEVIO_BAD_CONFIG);
				my_ReqHisto->FreeRequest();
				my_ReqHisto = nullptr;
				iEvt = EVT_NOT_SEND_HISTO;
				return iEvt;
		}
	}
	else if(AddHisto->Contains(L"P"))
	{
		my_currentProtocolV2 = true;
		System::String^ plotNumber = AddHisto->Substring(0,AddHisto->IndexOf(L','));
		plotNumber = plotNumber->Trim(L'P');
		System::String^ Periode = AddHisto->Substring(AddHisto->IndexOf(L',')+1);	
		try
		{
			iPlotNumber = Convert::ToInt32(plotNumber);
			iPeriod = Convert::ToInt32(Periode);
		}
		catch( Exception^ )
		{
			DevIOScreenMsg(DEVIO_SCR_RED,
				"\nSITE(%s|%s)::IQ(%s)::ActEmetHisto config Address histo Error :%s",
					my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
					AddHisto);
			AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,DEVIO_BAD_CONFIG);
			my_ReqHisto->FreeRequest();
			my_ReqHisto = nullptr;
			iEvt = EVT_NOT_SEND_HISTO;
			return iEvt;
		}	
	}
	else
	{
		DevIOScreenMsg(DEVIO_SCR_RED,
			"\nSITE(%s|%s)::IQ(%s)::ActEmetHisto Address histo Error :%s",
				my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
				AddHisto);
		AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,DEVIO_BAD_OBJECT);
		my_ReqHisto->FreeRequest();
		my_ReqHisto = nullptr;
		iEvt = EVT_NOT_SEND_HISTO;
		return iEvt;
	}
	//on initialise la tua de la refernece du tpulog
	//my_TpuLog->TuaString = TuaLog->TuaString;	
	long aNumValueWanted = CalculNumValueWanted((PSZ) pSrvHistorical->sHistorical.achIEContext,
	                                       (my_currentProtocolV2 ? iPeriod:TuaLog->EntityRef->MeAsITuaLog->IntervalSecs),
											currentIQ->my_sIQTimeEqualUpperLower,currentIQ->my_IQTimediff);
	DevIOScreenMsg(DEVIO_SCR_GREEN,
			"\nSITE(%s|%s)::IQ(%s)::ActEmetHisto aNumValueWanted=%d",
				my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
				aNumValueWanted);	

	iCountNewLogDataaLogReceived = 0;

	// on libere les outils histo
	if(my_TpuLog != nullptr)
	{
		if(my_ptrLongHandProgress != nullptr)
		{
			my_TpuLog->LongHandProgress::remove(my_ptrLongHandProgress);
			delete my_ptrLongHandProgress;
		}
		my_ptrLongHandProgress = nullptr;
		if(my_ptrNewLogData != nullptr)
		{
			my_TpuLog->NewLogData::remove(my_ptrNewLogData);
			delete my_ptrNewLogData;
		}
		my_ptrNewLogData = nullptr;
		delete my_TpuLog;
	}
	my_TpuLog = nullptr;
	if(my_RequestPool != nullptr)
	{
		delete my_RequestPool;
	}
	//DDM12015: startTCC test le my_TccSiteCommunicator qui peut être null suite à la non connexion d'un equipement et réinitialise le TccSiteCommunicator si besoin
	if(this->StartTCC(false,currentIQ)==false)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,
				"\nSITE(%s|%s)::IQ(%s)::ActEmetHisto StartTCC fail",
					my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
		AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,DEVIO_SYSTEM_ERROR);
		my_ReqHisto->FreeRequest();
		my_ReqHisto = nullptr;
		iEvt = EVT_NOT_SEND_HISTO;
		return iEvt;
	}	
	my_RequestPool = nullptr;

	my_RequestPool = gcnew Trend::TccSuite::TccServer::RequestPool(my_TccSiteCommunicator,1);

	//on crée la reference à TpulogChannel
	my_TpuLog = gcnew  Trend::TccSuite::TpoLogA::TplLogChannelEx(my_RequestPool,
																	 TuaLog->Lan->Address,
																	 TuaLog->Outstation->Address,
																	 (my_currentProtocolV2 ? Trend::TccSuite::TccServer::DeviceClass::IQ_3 : Trend::TccSuite::TccServer::DeviceClass::IQ_2),
																	 (my_currentProtocolV2 ? iPlotNumber : TuaLog->EntityRef->MeAsITuaLog->SensorNumber),
																	 retrieveLogInterval((my_currentProtocolV2 ? iPeriod : TuaLog->EntityRef->MeAsITuaLog->IntervalSecs))	);


	//on verifie que l'on a toujour les callback
	if(my_ptrLongHandProgress == nullptr)
	{
		my_ptrLongHandProgress = gcnew Trend::TccSuite::TpoLogA::TplLogChannelEx::LongHandProgressEventHandler(this,&DevIOTrendSite::LongHandProgress);
	}
	//on valide la callback
	my_TpuLog->LongHandProgress::add(my_ptrLongHandProgress);	
	if(my_ptrNewLogData == nullptr)
	{
		my_ptrNewLogData = gcnew Trend::TccSuite::TpoLogA::TplLogChannelEx::NewLogDataEventHandler(this,&DevIOTrendSite::NewLogData);
	}
	//on valide la callback
	my_TpuLog->NewLogData::add(my_ptrNewLogData);

	Trend::TccSuite::TpoLogA::tpLogErrors aReason;
	my_TpuLog->UseOutstationDate = true;
	DevIOScreenMsg(DEVIO_SCR_GREEN,
			"\nSITE(%s|%s)::IQ(%s)::ActEmetHisto UseProtocolV2=%s",
				my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
				my_currentProtocolV2.ToString());
	
	if(my_TpuLog->GetLongHandLog(aNumValueWanted, aReason) == false)
	{
			USHORT usError = DEVIO_NO_OK;
		DevIOScreenMsg(DEVIO_SCR_RED,
			"\nSITE(%s|%s)::IQ(%s)::ActEmetHisto my_TpuLog->GetLongHandLog not send reason :%d",
				my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
				aReason);
		switch(aReason)
		{
			case Trend::TccSuite::TpoLogA::tpLogErrors::TP_LOGERR_BADFORMAT :
				DevIOScreenMsg(DEVIO_SCR_RED,
					"TP_LOGERR_BADFORMAT");
				usError = DEVIO_BAD_PARAMETERS;
			break;
			case Trend::TccSuite::TpoLogA::tpLogErrors::TP_LOGERR_BADPARAMS :
				DevIOScreenMsg(DEVIO_SCR_RED,
					"TP_LOGERR_BADPARAMS");
				usError = DEVIO_BAD_PARAMETERS;
			break;
			case Trend::TccSuite::TpoLogA::tpLogErrors::TP_LOGERR_BADRESPONSE :
				DevIOScreenMsg(DEVIO_SCR_RED,
					"TP_LOGERR_BADRESPONSE");
				usError = DEVIO_NO_OK;
			break;
			case Trend::TccSuite::TpoLogA::tpLogErrors::TP_LOGERR_BUSY :
				DevIOScreenMsg(DEVIO_SCR_RED,
					"TP_LOGERR_BUSY");
				usError = DEVIO_NO_OK;
				currentIQ->usNBReceiveError++;
			break;
			case Trend::TccSuite::TpoLogA::tpLogErrors::TP_LOGERR_COMMSFAILED :
				DevIOScreenMsg(DEVIO_SCR_RED,
					"TP_LOGERR_COMMSFAILED");
				usError = DEVIO_MAX_ECHANGES;
				currentIQ->usNBReceiveError++;
			break;
			case Trend::TccSuite::TpoLogA::tpLogErrors::TP_LOGERR_NOTSENT :
				DevIOScreenMsg(DEVIO_SCR_RED,
					"TP_LOGERR_NOTSENT");
				usError = DEVIO_NOT_FOUND;
				currentIQ->usNBReceiveError++;
			break;
			case Trend::TccSuite::TpoLogA::tpLogErrors::TP_LOGERR_OK :
				DevIOScreenMsg(DEVIO_SCR_RED,
					"TP_LOGERR_OK");
				usError = DEVIO_NO_OK;
				currentIQ->usNBReceiveError++;
			break;
			case Trend::TccSuite::TpoLogA::tpLogErrors::TP_LOGERR_OSNAKED :
				DevIOScreenMsg(DEVIO_SCR_RED,
					"TP_LOGERR_OSNAKED");
				usError = DEVIO_SYSTEM_ERROR;
			break;
		}	
		AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,usError);
		my_ReqHisto->FreeRequest();
		my_ReqHisto = nullptr;
		if(currentIQ->usNBReceiveError > 1)
		{
			if(currentIQ->my_bConnect)
			{
				currentIQ->usNBReceiveError = 0;
				if(sDevioTrendInfo.bScreen)
				{
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\nSITE(%s|%s)::IQ(%s)::DEVIO_RID_UNSOLLICITED_DISCONNECTION NETWORK S:%s IE:%s Ch:%s Call:%s ",
							  my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
							 (PSZ) sDevioTrendInfo.aucServerName,
							 (PSZ) my_pszChannelInterfaceName,
							  my_ChannelAddress,
							  my_CallAddress);
				}
				UCHAR	aucChannelAddress[DEVIO_LEN_ADDRESS+1];
				UCHAR	aucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
				UCHAR	aucEquipmentCallAddress[DEVIO_LEN_CALL_ADDRESS+1];
				memset((PSZ)aucChannelAddress,0,DEVIO_LEN_ADDRESS+1);
				memset((PSZ)aucEquipmentAddress,0,DEVIO_LEN_ADDRESS_EQUIPMENT+1);
				memset((PSZ)aucEquipmentCallAddress,0,DEVIO_LEN_CALL_ADDRESS+1);
				sprintf((PSZ)aucChannelAddress,"%s",my_ChannelAddress);
				sprintf((PSZ)aucEquipmentAddress,"%s",currentIQ->my_iqAddress);
				sprintf((PSZ)aucEquipmentCallAddress,"%s",my_CallAddress);
				DevIOReqUnsollicitedDisconnectOfANetworkedEq(    (PSZ)sDevioTrendInfo.aucServerName,
									 (PSZ) this->my_pszChannelInterfaceName,
									 (PSZ) aucChannelAddress,
									 (PSZ) aucEquipmentAddress,
									 (PSZ) aucEquipmentCallAddress,(PSZ) sDevioTrendInfo.aucInternalName);//(PSZ) this->my_InfoSrvCnx->aucEquipmentCallAddress);

			}
		}
		iEvt = EVT_NOT_SEND_HISTO;
		return iEvt;
	}
	return iEvt;
};

int DevIOTrendSite::ActEmpiledCnxDcnx(void)
{
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::ActEmpiledCnxDcnx ",my_ChannelAddress,my_CallAddress);
	return DEVIO_STATEMACHINE_OK;
};

int DevIOTrendSite::ActUnsollDislogin(void)
{
	//on signale la deconnexion pour ne plus empilé de request
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::ActUnsollDislogin ",my_ChannelAddress,my_CallAddress);

	bool bfoundIQConnectedUseTrendNetwork = false;
	
	DepileReqCnxDcnx(); //depile la request de deconnexion
	PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment = (PDEVIO_SRV_IOCTRL_EQUIPMENT) my_ReqCnxDcnx->pRequest;
	DevIOTrendIQ ^currentIQ = getCurrentIQ(gcnew System::String((PSZ)psReqEquipment->sEquipment[0].aucAddress));
	currentIQ = getCurrentIQ(gcnew System::String((PSZ)psReqEquipment->sEquipment[0].aucAddress));
	if(currentIQ != nullptr)
	{
		currentIQ->my_bConnect = false;
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::ActUnsollDislogin IQ(%s) ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
	}
	//le requete de deconnexion la requete en cour on l'arrette!
	if(my_ReqCnxDcnx != nullptr)
	{
		bfoundIQConnectedUseTrendNetwork = DevIOTrendInterface::global()->foundIQConnectedUseTrendNetwork((PSZ)psReqEquipment->sEquipment[0].aucEquipmentCallAddress,(PSZ)psReqEquipment->sHeader.aucChannelAddress);
		AckRequestWithState(my_ReqCnxDcnx->pRequest,my_ReqCnxDcnx->usRid,DEVIO_EQUIPMENT_DISCONNECTION);
		my_ReqCnxDcnx->FreeRequest();
		my_ReqCnxDcnx = nullptr;
	}
	//quelque soit la requete en cour on l'arrette!
	if(my_ReqRealTime != nullptr)
	{
		AckRequestWithState(my_ReqRealTime->pRequest,my_ReqRealTime->usRid,DEVIO_EQUIPMENT_DISCONNECTION);
		my_ReqRealTime->FreeRequest();
		my_ReqRealTime = nullptr;
	}
	if(my_ReqHisto != nullptr)
	{
		AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,DEVIO_EQUIPMENT_DISCONNECTION);
		my_ReqHisto->FreeRequest();
		my_ReqHisto = nullptr;
	}
	if(currentIQ != nullptr)
	{	
		if(!bfoundIQConnectedUseTrendNetwork)
		{
			this->ResetAllErrorLastCnx();
			this->FreeTccRessource();	
		}
		//on libere les request empilée;
		this->FreeIQRequests(currentIQ->my_iqAddress);	
	}
	int iEvt = this->GetEvtReqCnxDcnx();
	if(iEvt == DEVIO_STATEMACHINE_OK)
		iEvt = this->GetEvtReqRealTime();
	return iEvt;
};

int DevIOTrendSite::ActEmpiledReq(void)
{
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::ActEmpiledReq ",my_ChannelAddress,my_CallAddress);
	return DEVIO_STATEMACHINE_OK;
};

int DevIOTrendSite::ActEmpiledHisto(void)
{
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::ActEmpiledHisto ",my_ChannelAddress,my_CallAddress);
	return DEVIO_STATEMACHINE_OK;
};

int DevIOTrendSite::ActRepReq(void)
{
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::ActRepReq ",my_ChannelAddress,my_CallAddress);
	
	PDEVIO_SRV_READWRITE	psSrvReadWrite = (PDEVIO_SRV_READWRITE) my_ReqRealTime->pRequest;
	DevIOTrendIQ ^currentIQ = getCurrentIQ(gcnew System::String((PSZ)psSrvReadWrite->aucEquipmentAddress));
	if(currentIQ == nullptr)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::ActRepReq currentIQ == nullptr",my_ChannelAddress,my_CallAddress);
		AckRequestWithState(my_ReqRealTime->pRequest,my_ReqRealTime->usRid,DEVIO_SYSTEM_ERROR);	
	}
	else
	{
		if(my_ReplyRcvd_aReason != Trend::TccSuite::TccServer::tcFailureReason::OK)
		{
			currentIQ->usNBReceiveError++;
			if(my_ReplyRcvd_aReason == Trend::TccSuite::TccServer::tcFailureReason::REQUEST_TIMED_OUT)
			{
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ActRepReq REQUEST_TIMED_OUT ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
				AckRequestWithState(my_ReqRealTime->pRequest,my_ReqRealTime->usRid,DEVIO_TIMEOUT_RESPONSE);
			}
			else if(my_ReplyRcvd_aReason == Trend::TccSuite::TccServer::tcFailureReason::SYN_IN)
			{
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ActRepReq SYN_IN ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
				AckRequestWithState(my_ReqRealTime->pRequest,my_ReqRealTime->usRid,DEVIO_DISCONNECTION);
			}
			else if(my_ReplyRcvd_aReason == Trend::TccSuite::TccServer::tcFailureReason::SITE_DISCONNECTED)
			{
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ActRepReq SITE_DISCONNECTED ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
				AckRequestWithState(my_ReqRealTime->pRequest,my_ReqRealTime->usRid,DEVIO_DISCONNECTION);
				if(currentIQ->my_bConnect)
				{
					currentIQ->usNBReceiveError = 0;
					if(sDevioTrendInfo.bScreen)
					{
						DevIOScreenMsg(DEVIO_SCR_BLACK,"\nSITE(%s|%s)::IQ(%s)::ActRepReq DEVIO_RID_UNSOLLICITED_DISCONNECTION my_ReplyRcvd_aReason == SITE_DISCONNECTED S:%s IE:%s Ch:%s Call:%s ",
								  my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
								 (PSZ) sDevioTrendInfo.aucServerName,
								 (PSZ) my_pszChannelInterfaceName,
								  my_ChannelAddress,
								  my_CallAddress);
					}
					UCHAR	aucChannelAddress[DEVIO_LEN_ADDRESS+1];
					UCHAR	aucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
					UCHAR	aucEquipmentCallAddress[DEVIO_LEN_CALL_ADDRESS+1];
					memset((PSZ)aucChannelAddress,0,DEVIO_LEN_ADDRESS+1);
					memset((PSZ)aucEquipmentAddress,0,DEVIO_LEN_ADDRESS_EQUIPMENT+1);
					memset((PSZ)aucEquipmentCallAddress,0,DEVIO_LEN_CALL_ADDRESS+1);
					sprintf((PSZ)aucChannelAddress,"%s",my_ChannelAddress);
					sprintf((PSZ)aucEquipmentAddress,"%s",currentIQ->my_iqAddress);
					sprintf((PSZ)aucEquipmentCallAddress,"%s",my_CallAddress);
					DevIOReqUnsollicitedCall2(    (PSZ)sDevioTrendInfo.aucServerName,
										 DEVIO_RID_UNSOLLICITED_DISCONNECTION,
										 (PSZ) this->my_pszChannelInterfaceName,
										 (PSZ) aucChannelAddress,
										 (PSZ) aucEquipmentAddress,
										 (PSZ) aucEquipmentCallAddress,(PSZ) sDevioTrendInfo.aucInternalName);
				}
			}
			else
			{
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ActRepReq Reply not ok unknohw reason ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
				AckRequestWithState(my_ReqRealTime->pRequest,my_ReqRealTime->usRid,DEVIO_NO_OK);
			}
			if(currentIQ->usNBReceiveError > 1)
			{
				if(currentIQ->my_bConnect)
				{
					currentIQ->usNBReceiveError = 0;
					if(sDevioTrendInfo.bScreen)
					{
						DevIOScreenMsg(DEVIO_SCR_BLACK,"\nSITE(%s|%s)::IQ(%s)::ActRepReq DEVIO_RID_UNSOLLICITED_DISCONNECTION NETWORKED S:%s IE:%s Ch:%s Call:%s ",
								  my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
								 (PSZ) sDevioTrendInfo.aucServerName,
								 (PSZ) my_pszChannelInterfaceName,
								  my_ChannelAddress,
								  my_CallAddress);
					}
					UCHAR	aucChannelAddress[DEVIO_LEN_ADDRESS+1];
					UCHAR	aucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
					UCHAR	aucEquipmentCallAddress[DEVIO_LEN_CALL_ADDRESS+1];
					memset((PSZ)aucChannelAddress,0,DEVIO_LEN_ADDRESS+1);
					memset((PSZ)aucEquipmentAddress,0,DEVIO_LEN_ADDRESS_EQUIPMENT+1);
					memset((PSZ)aucEquipmentCallAddress,0,DEVIO_LEN_CALL_ADDRESS+1);
					sprintf((PSZ)aucChannelAddress,"%s",my_ChannelAddress);
					sprintf((PSZ)aucEquipmentAddress,"%s",currentIQ->my_iqAddress);
					sprintf((PSZ)aucEquipmentCallAddress,"%s",my_CallAddress);
					DevIOReqUnsollicitedDisconnectOfANetworkedEq(    (PSZ)sDevioTrendInfo.aucServerName,
										 (PSZ) this->my_pszChannelInterfaceName,
										 (PSZ) aucChannelAddress,
										 (PSZ) aucEquipmentAddress,
										 (PSZ) aucEquipmentCallAddress,(PSZ) sDevioTrendInfo.aucInternalName);
				}
			}
			my_ReqRealTime->FreeRequest();
			my_ReqRealTime = nullptr;
		}
		else
		{
			currentIQ->usNBReceiveError = 0;
			if( (my_ReqRealTime->usRid == DEVIO_RID_WRITE )&&
				(my_ReplyRcvd_aMsgClass == Trend::TccSuite::TccServer::tcMsgClass::ACK)	)
			{
				//c'est la reponse à une ecriture
				if(sDevioTrendInfo.bScreen)
						DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ActRepReq TP_ACK_6 ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
				AckRequestWithState(my_ReqRealTime->pRequest,my_ReqRealTime->usRid,DEVIO_OK);
				my_ReqRealTime->FreeRequest();
				my_ReqRealTime = nullptr;	
			}
			else if((my_ReqRealTime->usRid == DEVIO_RID_WRITE )&&
				(my_ReplyRcvd_aMsgClass == Trend::TccSuite::TccServer::tcMsgClass::NAK))
			{
				if(sDevioTrendInfo.bScreen)
						DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ActRepReq TP_NAK_21 ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
				AckRequestWithState(my_ReqRealTime->pRequest,my_ReqRealTime->usRid,DEVIO_NO_OK);
				my_ReqRealTime->FreeRequest();
				my_ReqRealTime = nullptr;		
			}
			else if( (my_ReqRealTime->usRid == DEVIO_RID_READ )&&
				(my_ReplyRcvd_aMsgClass == Trend::TccSuite::TccServer::tcMsgClass::FF)	)
			{
				if(sDevioTrendInfo.bScreen)
				{
					DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ActRepReq TP_FF_REPLY_12 \n (%s)REPONSE(%s)",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,my_ReplyRcvd_protocolstring,my_ReplyRcvd_Data);
				}
				PDEVIO_SRV_READWRITE psSrvRead  = (PDEVIO_SRV_READWRITE) my_ReqRealTime->pRequest;
				DecodeValDevio(my_ReplyRcvd_Data,psSrvRead);			
				if(strcmp((PSZ)psSrvRead->aucBlocAddress,"T(H,N,D,M,Y)")==0)
				{
					PDEVIO_SRV_READ psSrvReadWrite;
					USHORT usLenRequest = sizeof(DEVIO_SRV_READ) +  (11 * sizeof(DEVIO_SRV_OBJECT));
					psSrvReadWrite = (PDEVIO_SRV_READ)DevIOMemAlloc(usLenRequest) ;
					if(psSrvReadWrite)
					{
						memset((PSZ) psSrvReadWrite,0,usLenRequest);
						strcpy((PSZ)psSrvReadWrite->aucEquipmentAddress,(PSZ) psSrvRead->aucEquipmentAddress);
						strcpy((PSZ)psSrvReadWrite->aucEquipmentCallAddress,(PSZ) psSrvRead->aucEquipmentCallAddress);
						strcpy((PSZ)psSrvReadWrite->aucBlocAddress,"T(H,N,D,M,Y)");
						psSrvReadWrite->usNumberOfData = 5;
						psSrvReadWrite->usBlocTypeIO = DEVIO_INPUT;
						USHORT usCmp=0;
						for(usCmp = 0;usCmp < psSrvReadWrite->usNumberOfData;usCmp++)
						{
							psSrvReadWrite->sObject[usCmp].usState = DEVIO_OK;
							psSrvReadWrite->sObject[usCmp].usTypeIO = DEVIO_INPUT;
							psSrvReadWrite->sObject[usCmp].usType = DEVIO_DATA_INT;
						}
						strcpy((PSZ)psSrvReadWrite->sObject[0].aucAddress,"T(H)");
						strcpy((PSZ)psSrvReadWrite->sObject[1].aucAddress,"T(N)");
						strcpy((PSZ)psSrvReadWrite->sObject[2].aucAddress,"T(D)");
						strcpy((PSZ)psSrvReadWrite->sObject[3].aucAddress,"T(M)");
						strcpy((PSZ)psSrvReadWrite->sObject[4].aucAddress,"T(Y)");
						//prendre l'heure de l'equipement pour synchro avec les historiques!
						DecodeValDevio(my_ReplyRcvd_Data,psSrvReadWrite);
						//heure locale
						System::DateTime DateTimeLocal = System::DateTime::Now::get(); 
						//heure IQ
						System::DateTime DateTimeIQ = System::DateTime::DateTime(2000 + psSrvReadWrite->sObject[4].sValue.i,
																psSrvReadWrite->sObject[3].sValue.i,
																psSrvReadWrite->sObject[2].sValue.i,
																psSrvReadWrite->sObject[0].sValue.i,
																psSrvReadWrite->sObject[1].sValue.i,
																0);
						if(DateTimeIQ < DateTimeLocal)
						{
							currentIQ->my_sIQTimeEqualUpperLower = IQ_TIME_LOWER;
							currentIQ->my_IQTimediff = DateTimeLocal.Subtract(DateTimeIQ);	
						}
						else if(DateTimeIQ  > DateTimeLocal)
						{
							currentIQ->my_sIQTimeEqualUpperLower = IQ_TIME_UPPER;
							currentIQ->my_IQTimediff = DateTimeIQ.Subtract(DateTimeLocal);
						}
						else
						{
							currentIQ->my_sIQTimeEqualUpperLower = IQ_TIME_EQUAL;
						}	
						DevIOMemFree((PSZ)psSrvReadWrite);			
					}
				}
				my_ReqRealTime->FreeRequest();
				my_ReqRealTime = nullptr;			
			}
			else
			{
				if(sDevioTrendInfo.bScreen)
						DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ActRepReq MSGClass=%d ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,(short) my_ReplyRcvd_aMsgClass);
				AckRequestWithState(my_ReqRealTime->pRequest,my_ReqRealTime->usRid,DEVIO_NO_OK);
				my_ReqRealTime->FreeRequest();
				my_ReqRealTime = nullptr;			
			}
		}
	}
	this->my_ReplyRcvd_Data = nullptr;
	this->my_ReplyRcvd_protocolstring = nullptr;
	int iEvt = this->GetEvtReqCnxDcnx();
	if(iEvt == DEVIO_STATEMACHINE_OK)
	{
		iEvt = this->GetEvtReqRealTime();
	}
	return iEvt;
};

void DevIOTrendSite::GetHisto2Period(void)
{
	switch(my_EnumPeriod)
	{
		case 0:
			//1 Heure
			my_iPeriod = 3600;
		break;
		case 1:
			//15 minutes
			my_iPeriod = 900;
		break;
		case 2:
			//24 heures
			my_iPeriod = 86400;
		break;
		case 3:
			//1 minute
			my_iPeriod = 60;
		break;
		case 4:
			//5 minutes
			my_iPeriod = 300;
		break;
		case 5:
			//10 minutes
			my_iPeriod = 600;
		break;
		case 6:
			//20 minutes
			my_iPeriod = 1200;
		break;
		case 7:
			//30 minutes
			my_iPeriod = 1800;
		break;
		case 8:
			//6 heures
			my_iPeriod = 21600;
		break;
		case 9:
			//6 heures
			my_iPeriod = 1;
		break;
		default:
			//maybe none
			my_iPeriod = 0;
		break;
	};	
}

System::DateTime ^ DevIOTrendSite::GetHisto2Time( System::String ^strtime)
{
	try
	{
		int annee = Convert::ToInt32(strtime->Substring(0,4));
		int mois = Convert::ToInt32(strtime->Substring(5,2));
		int jour = Convert::ToInt32(strtime->Substring(8,2));
		int heure = Convert::ToInt32(strtime->Substring(11,2));
		int minute = Convert::ToInt32(strtime->Substring(14,2));
		int seconde = Convert::ToInt32(strtime->Substring(17,2));
		System::DateTime ^Time = gcnew System::DateTime(annee,mois,jour,heure,minute,seconde);
		return Time;
	}
	catch( Exception^ )
	{
		return( gcnew System::DateTime( 0) );
	}
	
}

int DevIOTrendSite::CalculNumValueWanted2(void)
{
	int iNbMax = my_NumberOfRecord;
	PDEVIO_SRV_HISTORICAL pSrvHistorical = (PDEVIO_SRV_HISTORICAL) my_ReqHisto->pRequest;
	System::String ^StrIEcontext = gcnew String( (PSZ) pSrvHistorical->sHistorical.achIEContext);
	my_DateTimeIEcontext = nullptr;
	if( !System::String::IsNullOrEmpty(StrIEcontext))	
	{ //! si il y a une date et une periode
		try
		{
			long long ticksIEContext = Convert::ToInt64(StrIEcontext);
			System::DateTime DateTimeIEcontext = System::DateTime::FromFileTime(ticksIEContext);
			my_DateTimeIEcontext = DateTimeIEcontext;
			if(my_iPeriod)
			{
				if(*my_DateTimeLastRecord  > DateTimeIEcontext)
				{
					System::TimeSpan diffTime = my_DateTimeLastRecord->Subtract(DateTimeIEcontext);
					double dNbMax =  (diffTime.TotalSeconds/my_iPeriod);
					iNbMax = Convert::ToInt32(dNbMax);
					if(iNbMax > my_NumberOfRecord)
						iNbMax = my_NumberOfRecord;
				}
				else
				{
					if(sDevioTrendInfo.bScreen)
						DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCalculNumValueWanted2 LastRecord = currentRecord");
					iNbMax = 0;
				}
			}
		}
		catch( Exception^ )
		{
			if(sDevioTrendInfo.bScreen)
				DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCalculNumValueWanted2 EXEPTION ");		
		}
	}	
	return iNbMax;
}

void DevIOTrendSite::EncodeDataToReadForHisto2(void)
{
	int maxPacket=50;
	if(my_iPeriod == 0)
		maxPacket=30;				
	int FirstRecord = (my_LastRecord - my_NbValueWanted)+1;
	int Emax = my_LastRecord + 1;
	int Emin = 0;
	do
	{
		System::String ^DataSend = gcnew System::String("");
		Emin = ( ((Emax-1)- maxPacket)+ 1) - 1; 
		Emin = max((FirstRecord-1),Emin);
		DataSend += "P" + my_iPlotNumber + "#2(T,C,B{E>" + Emin + "&E<" + Emax + "}(V";
		if(my_iPeriod == 0)
			DataSend += ",O))";
		else
			DataSend += "))" ;
		if(Emin >= FirstRecord)
		{
			Emax = Emin + 1; 	
		}
		ListHisto2Requests.Add(DataSend);
	}while(Emin >= FirstRecord);
}

int DevIOTrendSite::DecodeHisto2(void)
{
	PDEVIO_SRV_HISTORICAL pSrvHistorical = (PDEVIO_SRV_HISTORICAL) my_ReqHisto->pRequest;
	DevIOTrendIQ ^currentIQ = getCurrentIQ(gcnew System::String((PSZ)pSrvHistorical->aucEquipmentAddress));
	if(currentIQ == nullptr)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::DecodeHisto2 currentIQ == nullptr",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
		AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,DEVIO_SYSTEM_ERROR);
		my_ReqHisto->FreeRequest();
		my_ReqHisto = nullptr;
		return DEVIO_STATEMACHINE_OK;
	}
	HANDLE  hHistoricalHandle=NULL;
	int iEvt = DEVIO_STATEMACHINE_INHIBIT;
	if(my_firstTrameHisto2)
	{
		my_firstTrameHisto2 = false;
		if(	my_ReplyRcvd_Data->Contains("T=")&&
			my_ReplyRcvd_Data->Contains("P=")&&
			my_ReplyRcvd_Data->Contains("R=")&&
			my_ReplyRcvd_Data->Contains("C=")	 )
		{
			System::String ^Time = my_ReplyRcvd_Data->Substring(my_ReplyRcvd_Data->IndexOf("T=")+2);
			Time = Time->Substring(0,Time->IndexOf(","));
			System::String ^EnumPeriod = my_ReplyRcvd_Data->Substring(my_ReplyRcvd_Data->IndexOf("P=")+2);
			EnumPeriod = EnumPeriod->Substring(0,EnumPeriod->IndexOf(","));
			System::String ^NBRecord = my_ReplyRcvd_Data->Substring(my_ReplyRcvd_Data->IndexOf("R=")+2);
			NBRecord = NBRecord->Substring(0,NBRecord->IndexOf(","));
			System::String ^CurrentRecord = my_ReplyRcvd_Data->Substring(my_ReplyRcvd_Data->IndexOf("C=")+2);
			CurrentRecord = CurrentRecord->Substring(0,CurrentRecord->IndexOf(")"));
			my_LastRecord = Convert::ToUInt32(CurrentRecord);
			my_NumberOfRecord = Convert::ToInt32(NBRecord);
			try{
				my_EnumPeriod = Convert::ToInt32(EnumPeriod);
				GetHisto2Period();
			}
			catch(Exception^)
			{
				my_iPeriod = 0;
			}
			my_DateTimeLastRecord = GetHisto2Time(Time);
			my_NbValueWanted = CalculNumValueWanted2();
			if(sDevioTrendInfo.bScreen)
				DevIOScreenMsg(DEVIO_SCR_GREEN,
					"\nSITE(%s|%s)::IQ(%s)::CalculNumValueWanted2 = %d",
					my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
					my_NbValueWanted);
			if(!my_NbValueWanted)
			{
				//on aurra pas de reponse!
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_GREEN,
					"\nSITE(%s|%s)::IQ(%s)::DecodeHisto2 no records to read",
					my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
				DevIOStartHistoricalRecord(pSrvHistorical, &hHistoricalHandle);
				//on envoi rien
				// fin des historiques.... 
				DevIOStopHistoricalRecord(hHistoricalHandle,DEVIO_NO_DATA);
				AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,DEVIO_OK);
				my_ReqHisto->FreeRequest();
				my_ReqHisto = nullptr;
				return DEVIO_STATEMACHINE_OK;
			}
			else{
				EncodeDataToReadForHisto2();
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_GREEN,
						"\nSITE(%s|%s)::IQ(%s)::DecodeHisto2 EncodeDataToReadForHisto2: calcul %d request to send",
						my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
						ListHisto2Requests.Count);
			}
		}
		else
		{
			//on aurra pas de reponse!
			if(sDevioTrendInfo.bScreen)
				DevIOScreenMsg(DEVIO_SCR_RED,
					"\nSITE(%s|%s)::IQ(%s)::DecodeHisto2 unexpected FRAME",
						my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
			AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,DEVIO_NO_OK);
			my_ReqHisto->FreeRequest();
			my_ReqHisto = nullptr;
			return DEVIO_STATEMACHINE_OK;
		}
	}
	else
	{
		if(	my_ReplyRcvd_Data->Contains("T=")&&
			my_ReplyRcvd_Data->Contains("C=")	)
		{
			if(	!my_ReplyRcvd_Data->Contains(",B"))
			{				
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_GREEN,
					"\nSITE(%s|%s)::IQ(%s)::DecodeHisto2 Records are Replace",
					my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
				ListHisto2Requests.Clear();
			}
			System::String ^Time = my_ReplyRcvd_Data->Substring(my_ReplyRcvd_Data->IndexOf("T=")+2);
			Time = Time->Substring(0,Time->IndexOf(","));
			my_DateTimeLastRecord = GetHisto2Time(Time);
			array<System::String^,1> ^strings = {",B"};
			cli::array<System::String^,1> ^ArrayRecords = my_ReplyRcvd_Data->Split(strings,StringSplitOptions::RemoveEmptyEntries);
			for(int i = 1; i < ArrayRecords->Length;i++)
			{
				try{
					System::String ^stringRecord =  ArrayRecords[i];
					double offset;
					System::String ^stringValue = stringRecord->Substring(stringRecord->IndexOf("V=")+2);
					if(stringRecord->Contains("O="))
					{
						stringValue  = stringValue->Substring(0,stringValue->IndexOf(","));
						System::String ^stringOffset = stringRecord->Substring(stringRecord->IndexOf("O=")+2);
						stringOffset = stringOffset->Substring(0,stringOffset->IndexOf(")"));
						offset = (-1 * (Convert::ToDouble(stringOffset)));
					}
					else
					{
						stringValue  = stringValue->Substring(0,stringValue->IndexOf(")"));	
						System::String ^stringOffset = stringRecord->Substring(stringRecord->IndexOf("B")+1);
						stringOffset = stringOffset->Substring(0,stringOffset->IndexOf("("));
						int iNumRecord = Convert::ToInt32(stringOffset);
						offset = (-1 * ( (iNumRecord - 1) * my_iPeriod )); 
					}
					System::DateTime ^DateTimeRecord = my_DateTimeLastRecord->AddSeconds(offset);
					if(my_DateTimeIEcontext != nullptr)
					{
						if(*my_DateTimeIEcontext >= *DateTimeRecord )
						{
							ListHisto2Requests.Clear();
							if(sDevioTrendInfo.bScreen)
								DevIOScreenMsg(DEVIO_SCR_GREEN,
								"\nSITE(%s|%s)::IQ(%s)::DecodeHisto2 Finish JOB because old Record: %s",
								my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
								DateTimeRecord->ToString());
							break;
						}
					}
					Records.Add( gcnew Record2(stringValue,DateTimeRecord) );
				}
				catch(Exception^ e)
				{		
					if(sDevioTrendInfo.bScreen)
						DevIOScreenMsg(DEVIO_SCR_RED,
						"\nSITE(%s|%s)::IQ(%s)::DecodeHisto2 exception to record %d:%s",
								my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,i,e->ToString());
					AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,DEVIO_NO_OK);
					my_ReqHisto->FreeRequest();
					my_ReqHisto = nullptr;
					return DEVIO_STATEMACHINE_OK;
				}
			}
		}
		else
		{
			if(sDevioTrendInfo.bScreen)
				DevIOScreenMsg(DEVIO_SCR_RED,
					"\nSITE(%s|%s)::IQ(%s)::DecodeHisto2 unexpected FRAME",
						my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
			AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,DEVIO_NO_OK);
			my_ReqHisto->FreeRequest();
			my_ReqHisto = nullptr;
			return DEVIO_STATEMACHINE_OK;
		}
	}
	if(ListHisto2Requests.Count != 0)
	{
		//on prend toujours le premier!
		System::String ^DataSend = ListHisto2Requests[0];
		//on l'enleve de la liste d'autodécouverte
		ListHisto2Requests.RemoveAt(0);
		System::String ^aProtocoleString;
		CHAR aucProtoString[20];
		usProtoStringCount++;
		if(usProtoStringCount == 100)
			usProtoStringCount = 0;
		sprintf((PSZ)aucProtoString,"t%02d",usProtoStringCount); 
		aProtocoleString = gcnew String((PSZ)aucProtoString);
		Trend::TccSuite::TccServer::tcSendStatus theSendStatus;
		bool bTccRequestSenderDisable = false;
		try{
			bTccRequestSenderDisable = my_TccRequestsender->MeAsITccDisabled->prDisabled;
			if(bTccRequestSenderDisable)
				DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::my_TccRequestsender->MeAsITccDisabled->prDisabled = TRUE",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
		}
		catch( Exception^)
		{
			if(bTccRequestSenderDisable)
				DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::my_TccRequestsender = nullptr",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
			bTccRequestSenderDisable = true;
		}
		if(bTccRequestSenderDisable)
		{
			this->FreeTccRessource();
			if(this->StartTCC(false,currentIQ)==false)
			{
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_RED,
					"\nSITE(%s|%s)::IQ(%s)::DecodeHisto2 StartTCC fail",
					my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
				AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,DEVIO_SYSTEM_ERROR);
				my_ReqHisto->FreeRequest();
				my_ReqHisto = nullptr;
				iEvt = EVT_NOT_SEND_REQ;
				return iEvt;
			}
		}
		if(my_TccRequestsender->MeAsITccRequestSender->requestMessage(aProtocoleString->Substring(0,1),aProtocoleString->Substring(1,1),aProtocoleString->Substring(2,1),Trend::TccSuite::TccServer::tcMsgClass::ENQ,DataSend,currentIQ->my_Tua->Outstation->Address,currentIQ->my_Tua->Lan->Address, theSendStatus)==false)
		{
			//on aurra pas de reponse!
			if(sDevioTrendInfo.bScreen)
				DevIOScreenMsg(DEVIO_SCR_RED,
					"\nSITE(%s|%s)::IQ(%s)::DecodeHisto2 SEND ERROR",
					my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
			this->FreeTccRessource();
			this->StartTCC(false,currentIQ);
			AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,DEVIO_SYSTEM_ERROR);
			my_ReqHisto->FreeRequest();
			my_ReqHisto = nullptr;
			iEvt = EVT_NOT_SEND_REQ;	
		}	
	}
	else
	{
		SendRecord2(pSrvHistorical);
		iEvt = DEVIO_STATEMACHINE_OK;
	}
	return iEvt;
}

void DevIOTrendSite::SendRecord2(PDEVIO_SRV_HISTORICAL pSrvHistorical)
{
	HANDLE  hHistoricalHandle=NULL;
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nSITE(%s|%s)::SendRecord2",my_ChannelAddress,my_CallAddress);
	DevIOStartHistoricalRecord(pSrvHistorical, &hHistoricalHandle);
	System::DateTime DateTimeLastReceive;
	bool bFileDateTimeLast = false;
	try
	{
		if(strcmp((PSZ) pSrvHistorical->sHistorical.achIEContext,"")!=0)
		{
			System::String ^StrFileTime = gcnew String((PSZ) pSrvHistorical->sHistorical.achIEContext);
			
			long long llTicksFiletime = Convert::ToInt64(StrFileTime);
			DateTimeLastReceive = 	System::DateTime::FromFileTime(llTicksFiletime);
			bFileDateTimeLast = true;
		}
	}
	catch( Exception^ )
	{
		bFileDateTimeLast = false;
	}
	Records.Reverse();
	bool sendAnythings=false;
	for(int i =0;i < Records.Count; i++)
	{
		Record2 ^Record = Records[i];
		bool bRecordAlreadyExist = FALSE;
		_DEVIO_HISTO_RECORD sRecord;
		memset(&sRecord,0,sizeof(_DEVIO_HISTO_RECORD));
		bool bFreepvData = false;
		PSZ pszAddBloc, pszAddData, pszFirstCoteBloc, pszSecondCoteBloc, pszFirstCote, pszSecondCote;
		pszFirstCoteBloc = strchr((PSZ)pSrvHistorical->sObject[0].aucAddress,'[');
		pszSecondCoteBloc = strchr((PSZ)pSrvHistorical->sObject[0].aucAddress,']');
		if((pszFirstCoteBloc != 0)&&
		   (pszSecondCoteBloc != 0))
		{
			if( (pszSecondCoteBloc - (pszFirstCoteBloc+1)) > 0 )
			{
				pszSecondCoteBloc[0] = 0;
				pszAddBloc = pszFirstCoteBloc+1;
				//l'adresse Bloc
				strcpy((PSZ) sRecord.aucBlocAddress,pszAddBloc);
				pszSecondCoteBloc[0] = ']';
			}
			pszFirstCote = strchr((pszSecondCoteBloc+1),'[');
			pszSecondCote = strchr((pszSecondCoteBloc+1),']');
			if(	(pszFirstCote != 0)&&
				(pszSecondCote != 0))
			{
				if( (pszSecondCote - (pszFirstCote+1)) > 0 )
				{
					pszSecondCote[0] = 0;
					pszAddData = pszFirstCote+1;
					//l'adresse Bloc
					strcpy((PSZ) sRecord.aucDataAddress,pszAddData);
					pszSecondCote[0] = ']';
				}
			}		
		}
		else
		{
			//l'adresse
			strcpy((PSZ) sRecord.aucDataAddress,(PSZ)pSrvHistorical->sObject[0].aucAddress);
		}
		// le type
		sRecord.usObjectType = pSrvHistorical->sObject[0].usType ;
		sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
		//init etat par default
		sRecord.usState = DEVIO_OK;			
		try{		
			if(bFileDateTimeLast)
			{
				if(DateTimeLastReceive >= *Record->dateTime)
					bRecordAlreadyExist = true;		
			}
			if(!bRecordAlreadyExist)
			{
				if(i == (Records.Count - 1) )
				{
					//it whas le dernier RECORD
					long long llFileTime;
					llFileTime = Record->dateTime->ToFileTime();
					System::String ^StrFileTime = Convert::ToString(llFileTime);
					//on enregistre son heure dans le contexte de l'interface équipement
					sprintf((PSZ) pSrvHistorical->sHistorical.achIEContext,"%s",StrFileTime);
				}			
				struct tm tmTime;		
				tmTime.tm_hour = Record->dateTime->Hour;
				tmTime.tm_min  = Record->dateTime->Minute;
				tmTime.tm_sec  = Record->dateTime->Second;
				tmTime.tm_year = (Record->dateTime->Year - 1900);
				tmTime.tm_mday = Record->dateTime->Day;
				tmTime.tm_mon = Record->dateTime->Month-1;
				tmTime.tm_isdst = -1;
				sRecord.sTime.ulTimeT = (ULONG) mktime(&tmTime);
				sRecord.sTime.usMs = (USHORT) 0;	
				wchar_t *WCData;
				switch(sRecord.usObjectType)
				{
					case DEVIO_DATA_BOOL:
						{
						FLOAT value = 0;
						try{
							value	= Convert::ToSingle(Record->value);
						}
						catch( Exception^ )
						{
							Record->value = Record->value->Replace(L".",L",");
							value =  Convert::ToSingle(Record->value);		
						}
						if(value == 0)
							sRecord.sValue.b = FALSE;
						else
							sRecord.sValue.b = TRUE;
						}
						break;
					case DEVIO_DATA_BYTE:			
					case DEVIO_DATA_UCHAR:
					case DEVIO_DATA_CHAR:
						if(Record->value->Contains("."))
							Record->value = Record->value->Substring(0,Record->value->IndexOf("."));
						sRecord.sValue.by = Convert::ToByte(Record->value);
						break;
					case DEVIO_DATA_USHORT:
						if(Record->value->Contains("."))
							Record->value = Record->value->Substring(0,Record->value->IndexOf("."));
						sRecord.sValue.us = Convert::ToUInt16(Record->value);
						break;
					case DEVIO_DATA_SHORT:
						if(Record->value->Contains("."))
							Record->value = Record->value->Substring(0,Record->value->IndexOf("."));
						sRecord.sValue.s = Convert::ToInt16(Record->value);
						break;
					case DEVIO_DATA_UINT:
						if(Record->value->Contains("."))
							Record->value = Record->value->Substring(0,Record->value->IndexOf("."));
						sRecord.sValue.ui = Convert::ToUInt32(Record->value);
						break;
					case DEVIO_DATA_INT:
						if(Record->value->Contains("."))
							Record->value = Record->value->Substring(0,Record->value->IndexOf("."));
						sRecord.sValue.i = Convert::ToInt32(Record->value);
						break;
					case DEVIO_DATA_ULONG:
						if(Record->value->Contains("."))
							Record->value = Record->value->Substring(0,Record->value->IndexOf("."));
						sRecord.sValue.ui = Convert::ToUInt32(Record->value);
					case DEVIO_DATA_LONG:
						if(Record->value->Contains("."))
							Record->value = Record->value->Substring(0,Record->value->IndexOf("."));
						sRecord.sValue.i = Convert::ToUInt32(Record->value);
						break;
					case DEVIO_DATA_FLOAT:	
						try{
							sRecord.sValue.f =  Convert::ToSingle(Record->value);	
						}
						catch( Exception^ )
						{
							Record->value = Record->value->Replace(L".",L",");
							sRecord.sValue.f =  Convert::ToSingle(Record->value);		
						}
						break;
					case DEVIO_DATA_DOUBLE:
						try{
							sRecord.sValue.d = Convert::ToDouble(Record->value);
						}
						catch( Exception^ )
						{
							Record->value = Record->value->Replace(L".",L",");
							sRecord.sValue.d =  Convert::ToDouble(Record->value);		
						}
						break;
					case DEVIO_DATA_STRING:
						{
						System::String^ strVal			= Record->value;
						System::String^ StrValString	= strVal->Trim(L'"');
						System::String^ StrValString2	= StrValString->TrimEnd(L'"');					
						array<Char>^ ValString = StrValString2->ToCharArray();
						sRecord.sValue.sBuffer.usLengthMax = pSrvHistorical->sObject[0].sValue.sBuffer.usLengthMax;
						sRecord.sValue.sBuffer.pvData = (PVOID) new char[sRecord.sValue.sBuffer.usLengthMax];
						bFreepvData = true;
						sRecord.sValue.sBuffer.usLength = (USHORT) min( (sRecord.sValue.sBuffer.usLengthMax),(2*ValString->Length));
						USHORT usCmp;			
						WCData = (wchar_t*)sRecord.sValue.sBuffer.pvData;
						for(usCmp=0; usCmp < (sRecord.sValue.sBuffer.usLength/2); usCmp++)
						{
							WCData[usCmp] = ValString[usCmp];
						}
						ValString = nullptr;
						strVal = nullptr;
						StrValString = nullptr;
						StrValString2 = nullptr;
						}
						break;
					default:
						sRecord.usState = DEVIO_NOT_SUPPORTED;
						break;
				}	
			}
		}
		catch( Exception^ )
		{
			sRecord.usState = DEVIO_BAD_CONFIG;
		}
		if(!bRecordAlreadyExist)
		{
			DevIOSetHistoricalRecord(hHistoricalHandle,sRecord);
			sendAnythings = true;
		}
		if(bFreepvData)
			delete(sRecord.sValue.sBuffer.pvData);
	}
	if(sendAnythings)
		DevIOStopHistoricalRecord(hHistoricalHandle,DEVIO_OK);
	else
		DevIOStopHistoricalRecord(hHistoricalHandle,DEVIO_NO_DATA);
	AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,DEVIO_OK);
	my_ReqHisto->FreeRequest();
	my_ReqHisto = nullptr;
}

int DevIOTrendSite::ActRepHisto2(void)
{
	int iEvt = DEVIO_STATEMACHINE_OK;
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::ActRepHisto2 ",my_ChannelAddress,my_CallAddress);
	PDEVIO_SRV_HISTORICAL pSrvHistorical = (PDEVIO_SRV_HISTORICAL) my_ReqHisto->pRequest;
	DevIOTrendIQ ^currentIQ = getCurrentIQ(gcnew System::String((PSZ)pSrvHistorical->aucEquipmentAddress));
	if(currentIQ == nullptr)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::ActRepHisto2 currentIQ == nullptr",my_ChannelAddress,my_CallAddress);
		AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,DEVIO_SYSTEM_ERROR);
		my_ReqHisto->FreeRequest();
		my_ReqHisto = nullptr;
	}
	else
	{
		if(my_ReplyRcvd_aReason != Trend::TccSuite::TccServer::tcFailureReason::OK)
		{
			currentIQ->usNBReceiveError++;
			if(my_ReplyRcvd_aReason == Trend::TccSuite::TccServer::tcFailureReason::REQUEST_TIMED_OUT)
			{
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ActRepHisto2 REQUEST_TIMED_OUT ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
				AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,DEVIO_TIMEOUT_RESPONSE);
				my_ReqHisto->FreeRequest();
				my_ReqHisto = nullptr;
			}
			else if(my_ReplyRcvd_aReason == Trend::TccSuite::TccServer::tcFailureReason::SYN_IN)
			{
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ActRepHisto2 SYN_IN ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
				AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,DEVIO_DISCONNECTION);
				my_ReqHisto->FreeRequest();
				my_ReqHisto = nullptr;
			}
			else if(my_ReplyRcvd_aReason == Trend::TccSuite::TccServer::tcFailureReason::SITE_DISCONNECTED)
			{
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ActRepHisto2 SITE_DISCONNECTED ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
				AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,DEVIO_DISCONNECTION);
				my_ReqHisto->FreeRequest();
				my_ReqHisto = nullptr;
				if(currentIQ->my_bConnect)
				{
					currentIQ->usNBReceiveError = 0;
					if(sDevioTrendInfo.bScreen)
					{
						DevIOScreenMsg(DEVIO_SCR_BLACK,"\nSITE(%s|%s)::IQ(%s)::ActRepHisto2 DEVIO_RID_UNSOLLICITED_DISCONNECTION my_ReplyRcvd_aReason == SITE_DISCONNECTED S:%s IE:%s Ch:%s Call:%s ",
								  my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
								 (PSZ) sDevioTrendInfo.aucServerName,
								 (PSZ) my_pszChannelInterfaceName,
								  my_ChannelAddress,
								  my_CallAddress);
					}
					UCHAR	aucChannelAddress[DEVIO_LEN_ADDRESS+1];
					UCHAR	aucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
					UCHAR	aucEquipmentCallAddress[DEVIO_LEN_CALL_ADDRESS+1];
					memset((PSZ)aucChannelAddress,0,DEVIO_LEN_ADDRESS+1);
					memset((PSZ)aucEquipmentAddress,0,DEVIO_LEN_ADDRESS_EQUIPMENT+1);
					memset((PSZ)aucEquipmentCallAddress,0,DEVIO_LEN_CALL_ADDRESS+1);
					sprintf((PSZ)aucChannelAddress,"%s",my_ChannelAddress);
					sprintf((PSZ)aucEquipmentAddress,"%s",currentIQ->my_iqAddress);
					sprintf((PSZ)aucEquipmentCallAddress,"%s",my_CallAddress);
					DevIOReqUnsollicitedCall2(    (PSZ)sDevioTrendInfo.aucServerName,
										 DEVIO_RID_UNSOLLICITED_DISCONNECTION,
										 (PSZ) this->my_pszChannelInterfaceName,
										 (PSZ) aucChannelAddress,
										 (PSZ) aucEquipmentAddress,
										 (PSZ) aucEquipmentCallAddress,(PSZ) sDevioTrendInfo.aucInternalName);
				}		
			}
			else
			{
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ActRepHisto2 Reply not ok unknohw reason ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
				AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,DEVIO_NO_OK);
				my_ReqHisto->FreeRequest();
				my_ReqHisto = nullptr;
			}
			if(currentIQ->usNBReceiveError > 1)
			{
				if(currentIQ->my_bConnect)
				{
					currentIQ->usNBReceiveError = 0;
					if(sDevioTrendInfo.bScreen)
					{
						DevIOScreenMsg(DEVIO_SCR_BLACK,"\nSITE(%s|%s)::IQ(%s)::ActRepHisto2 DEVIO_RID_UNSOLLICITED_DISCONNECTION NETWORKED S:%s IE:%s Ch:%s Call:%s ",
								  my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
								 (PSZ) sDevioTrendInfo.aucServerName,
								 (PSZ) my_pszChannelInterfaceName,
								  my_ChannelAddress,
								  my_CallAddress);
					}
					UCHAR	aucChannelAddress[DEVIO_LEN_ADDRESS+1];
					UCHAR	aucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
					UCHAR	aucEquipmentCallAddress[DEVIO_LEN_CALL_ADDRESS+1];
					memset((PSZ)aucChannelAddress,0,DEVIO_LEN_ADDRESS+1);
					memset((PSZ)aucEquipmentAddress,0,DEVIO_LEN_ADDRESS_EQUIPMENT+1);
					memset((PSZ)aucEquipmentCallAddress,0,DEVIO_LEN_CALL_ADDRESS+1);
					sprintf((PSZ)aucChannelAddress,"%s",my_ChannelAddress);
					sprintf((PSZ)aucEquipmentAddress,"%s",currentIQ->my_iqAddress);
					sprintf((PSZ)aucEquipmentCallAddress,"%s",my_CallAddress);
					DevIOReqUnsollicitedDisconnectOfANetworkedEq(    (PSZ)sDevioTrendInfo.aucServerName,
										 (PSZ) this->my_pszChannelInterfaceName,
										 (PSZ) aucChannelAddress,
										 (PSZ) aucEquipmentAddress,
										 (PSZ) aucEquipmentCallAddress,(PSZ) sDevioTrendInfo.aucInternalName);
				}
			}
		}
		else if(my_ReplyRcvd_aMsgClass == Trend::TccSuite::TccServer::tcMsgClass::FF)
		{ 
			if(sDevioTrendInfo.bScreen)
			{
				DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ActRepHisto2 TP_FF_REPLY_12 \n (%s)REPONSE(%s)",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,my_ReplyRcvd_protocolstring,my_ReplyRcvd_Data);
			}
			currentIQ->usNBReceiveError = 0;
			iEvt = DecodeHisto2();
		}
		else
		{
			if(sDevioTrendInfo.bScreen)
						DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ActRepHisto2 MSGClass=%d ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,(short) my_ReplyRcvd_aMsgClass);
			AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,DEVIO_NO_OK);
			my_ReqHisto->FreeRequest();
			my_ReqHisto = nullptr;
		}
	}
	if(iEvt == DEVIO_STATEMACHINE_OK)
	{
		iEvt = this->GetEvtReqCnxDcnx();
		if(iEvt == DEVIO_STATEMACHINE_OK)
		{
			iEvt = this->GetEvtReqRealTime();
		}
	}
	return iEvt;
};

int DevIOTrendSite::ActRepHisto(void)
{
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::ActRepHisto ",my_ChannelAddress,my_CallAddress);
	HANDLE  hHistoricalHandle;
	PDEVIO_SRV_HISTORICAL pSrvHistorical = (PDEVIO_SRV_HISTORICAL) this->my_ReqHisto->pRequest;
	DevIOTrendIQ ^currentIQ = getCurrentIQ(gcnew System::String((PSZ)pSrvHistorical->aucEquipmentAddress));
	if(currentIQ == nullptr)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::ActRepHisto currentIQ == nullptr",my_ChannelAddress,my_CallAddress);
		AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,DEVIO_SYSTEM_ERROR);
		my_ReqHisto->FreeRequest();
		my_ReqHisto = nullptr;
	}
	else
	{
		System::DateTime DateTimeLastReceive;
		if(this->my_NewLogData_aLogReceived)
		{
			//on a quelquechose
			array<Trend::TccSuite::TpoLogA::TplLogChannelBase::DoubleAndDateTime>^ theValTimeObject;
			theValTimeObject = my_TpuLog->GetTimeStampedValues();
			if(theValTimeObject != nullptr)
			{
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\nSITE(%s|%s)::IQ(%s)::ActRepHisto GetTimeStampedValues return OK",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
				DevIOStartHistoricalRecord(pSrvHistorical, &hHistoricalHandle);
				bool sendAnythings=false;
				int iLength = theValTimeObject->Length;
				int iCmp;
				bool bFileDateTimeLast = false;
				try
				{
					if(strcmp((PSZ) pSrvHistorical->sHistorical.achIEContext,"")!=0)
					{
						System::String ^StrFileTime = gcnew String((PSZ) pSrvHistorical->sHistorical.achIEContext);
						
						long long llTicksFiletime = Convert::ToInt64(StrFileTime);
						DateTimeLastReceive = 	System::DateTime::FromFileTime(llTicksFiletime);
						bFileDateTimeLast = true;
					}
				}
				catch( Exception^ )
				{
					bFileDateTimeLast = false;
				}		
				for(iCmp=0;iCmp < iLength;iCmp++)
				{
					bool bRecordAlreadyExist = FALSE;
					_DEVIO_HISTO_RECORD sRecord;
					memset(&sRecord,0,sizeof(_DEVIO_HISTO_RECORD));			
					bool bFreepvData = false;
					PSZ pszAddBloc;
					PSZ pszAddData;
					PSZ pszFirstCoteBloc;
					PSZ pszSecondCoteBloc;
					PSZ pszFirstCote;
					PSZ pszSecondCote;		
					pszFirstCoteBloc = strchr((PSZ)pSrvHistorical->sObject[0].aucAddress,'[');
					pszSecondCoteBloc = strchr((PSZ)pSrvHistorical->sObject[0].aucAddress,']');
					if((pszFirstCoteBloc != 0)&&
					   (pszSecondCoteBloc != 0))
					{
						if( (pszSecondCoteBloc - (pszFirstCoteBloc+1)) > 0 )
						{
							pszSecondCoteBloc[0] = 0;
							pszAddBloc = pszFirstCoteBloc+1;
							//l'adresse Bloc
							strcpy((PSZ) sRecord.aucBlocAddress,pszAddBloc);
							pszSecondCoteBloc[0] = ']';
						}
						pszFirstCote = strchr((pszSecondCoteBloc+1),'[');
						pszSecondCote = strchr((pszSecondCoteBloc+1),']');
						if(	(pszFirstCote != 0)&&
							(pszSecondCote != 0))
						{
							if( (pszSecondCote - (pszFirstCote+1)) > 0 )
							{
								pszSecondCote[0] = 0;
								pszAddData = pszFirstCote+1;
								//l'adresse Bloc
								strcpy((PSZ) sRecord.aucDataAddress,pszAddData);
								pszSecondCote[0] = ']';
							}
						}		
					}
					else
					{
						//l'adresse
						strcpy((PSZ) sRecord.aucDataAddress,(PSZ)pSrvHistorical->sObject[0].aucAddress);
					}
					// le type
					sRecord.usObjectType = pSrvHistorical->sObject[0].usType ;
					sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
					//init etat par default
					sRecord.usState = DEVIO_OK;					
					try{
						System::DateTime^ DateTimeRecord = theValTimeObject[iCmp].DateTimeStamp;				
						if(bFileDateTimeLast)
						{
							if(DateTimeLastReceive >= *DateTimeRecord)
								bRecordAlreadyExist = true;				
						}
						if(!bRecordAlreadyExist)
						{
							if(iCmp == (iLength-1))
							{
									//it whas le dernier RECORD
									long long llFileTime;
									llFileTime = DateTimeRecord->ToFileTime();
									System::String ^StrFileTime = Convert::ToString(llFileTime);
									//on enregistre son heure dans le contexte de l'interface équipement
									sprintf((PSZ) pSrvHistorical->sHistorical.achIEContext,"%s",StrFileTime);
							}						
							struct tm tmTime;
							if(DateTimeRecord->Kind == System::DateTimeKind::Utc)
								DateTimeRecord = DateTimeRecord->ToLocalTime();
							tmTime.tm_hour = DateTimeRecord->Hour;
							tmTime.tm_min  = DateTimeRecord->Minute;
							tmTime.tm_sec  = DateTimeRecord->Second;
							tmTime.tm_year = (DateTimeRecord->Year - 1900);
							tmTime.tm_mday = DateTimeRecord->Day;
							tmTime.tm_mon = DateTimeRecord->Month-1;
							tmTime.tm_isdst = -1;
							sRecord.sTime.ulTimeT = (ULONG) mktime(&tmTime);
							sRecord.sTime.usMs = (USHORT) DateTimeRecord->Millisecond;
							System::String^ strVal=nullptr;
							System::String^ StrValString=nullptr;
							System::String^ StrValString2=nullptr;
							array<Char>^	ValString=nullptr;
							wchar_t *WCData;
							switch(sRecord.usObjectType)
							{
								case DEVIO_DATA_BOOL:
									strVal = Convert::ToString(theValTimeObject[iCmp].LogValue);
									if(strVal[0] == L'I')
										sRecord.sValue.b = TRUE;
									else if(strVal[0] == L'O')
										sRecord.sValue.b = FALSE;
									else
										sRecord.sValue.b = Convert::ToBoolean(theValTimeObject[iCmp].LogValue);
									strVal = nullptr;
									break;
								case DEVIO_DATA_BYTE:			
								case DEVIO_DATA_UCHAR:
								case DEVIO_DATA_CHAR:
									sRecord.sValue.by = Convert::ToByte(theValTimeObject[iCmp].LogValue);
									break;
								case DEVIO_DATA_USHORT:
									sRecord.sValue.us = Convert::ToUInt16(theValTimeObject[iCmp].LogValue);
									break;
								case DEVIO_DATA_SHORT:  
									sRecord.sValue.s = Convert::ToInt16(theValTimeObject[iCmp].LogValue);
									break;
								case DEVIO_DATA_UINT:
									sRecord.sValue.ui = Convert::ToUInt32(theValTimeObject[iCmp].LogValue);
									break;
								case DEVIO_DATA_INT:		
									sRecord.sValue.i = Convert::ToInt32(theValTimeObject[iCmp].LogValue);
									break;
								case DEVIO_DATA_ULONG:
									sRecord.sValue.ui = Convert::ToUInt32(theValTimeObject[iCmp].LogValue);
								case DEVIO_DATA_LONG:
									sRecord.sValue.i = Convert::ToUInt32(theValTimeObject[iCmp].LogValue);
									break;
								case DEVIO_DATA_FLOAT:	
									sRecord.sValue.f =  Convert::ToSingle(theValTimeObject[iCmp].LogValue);
									break;
								case DEVIO_DATA_DOUBLE:
									sRecord.sValue.d = Convert::ToDouble(theValTimeObject[iCmp].LogValue);
									break;
								case DEVIO_DATA_STRING:
									strVal			= Convert::ToString(theValTimeObject[iCmp].LogValue);
									StrValString	= strVal->Trim(L'"');
									StrValString2	= StrValString->TrimEnd(L'"');								
									ValString = StrValString2->ToCharArray();
									sRecord.sValue.sBuffer.usLengthMax = pSrvHistorical->sObject[0].sValue.sBuffer.usLengthMax;
									sRecord.sValue.sBuffer.pvData = (PVOID) new char[sRecord.sValue.sBuffer.usLengthMax];
									bFreepvData = true;
									sRecord.sValue.sBuffer.usLength = (USHORT) min( (sRecord.sValue.sBuffer.usLengthMax),(2*ValString->Length));
									USHORT usCmp;							
									WCData = (wchar_t*)sRecord.sValue.sBuffer.pvData;
									for(usCmp=0; usCmp < (sRecord.sValue.sBuffer.usLength/2); usCmp++)
									{
										WCData[usCmp] = ValString[usCmp];
									}
									ValString = nullptr;
									strVal = nullptr;
									StrValString = nullptr;
									StrValString2 = nullptr;
									break;
								default:
									sRecord.usState = DEVIO_NOT_SUPPORTED;
									break;
							}	
						}
					}
					catch( Exception^ )
					{
						sRecord.usState = DEVIO_BAD_CONFIG;
					}
					if(!bRecordAlreadyExist)
					{
						DevIOSetHistoricalRecord(hHistoricalHandle,sRecord);
						sendAnythings = true;
					}
					if(bFreepvData)
						delete(sRecord.sValue.sBuffer.pvData);				
				}

				if(sendAnythings)
					DevIOStopHistoricalRecord(hHistoricalHandle,DEVIO_OK);
				else
					DevIOStopHistoricalRecord(hHistoricalHandle,DEVIO_NO_DATA);
			}
			else
			{
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\nSITE(%s|%s)::IQ(%s)::ActRepHisto no Data ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
				// on ouvre un contexte d'historiques pour DevI/O : 
				DevIOStartHistoricalRecord(pSrvHistorical, &hHistoricalHandle);
				//on envoi rien
				// fin des historiques.... 
				DevIOStopHistoricalRecord(hHistoricalHandle,DEVIO_NO_DATA);		
			}
			AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,DEVIO_OK);
			my_ReqHisto->FreeRequest();
			my_ReqHisto = nullptr;
		}
		else
		{
			USHORT usError;
			switch(this->my_NewLogData_tpLogErrors)
			{
				case Trend::TccSuite::TpoLogA::tpLogErrors::TP_LOGERR_BADFORMAT :
					DevIOScreenMsg(DEVIO_SCR_RED,
						"\nSITE(%s|%s)::IQ(%s)::ActRepHisto  TP_LOGERR_BADFORMAT",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
					usError = DEVIO_BAD_PARAMETERS;
				break;
				case Trend::TccSuite::TpoLogA::tpLogErrors::TP_LOGERR_BADPARAMS :
					DevIOScreenMsg(DEVIO_SCR_RED,
						"\nSITE(%s|%s)::IQ(%s)::ActRepHisto  TP_LOGERR_BADPARAMS",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
					usError = DEVIO_BAD_PARAMETERS;
				break;
				case Trend::TccSuite::TpoLogA::tpLogErrors::TP_LOGERR_BADRESPONSE :
					DevIOScreenMsg(DEVIO_SCR_RED,
						"\nSITE(%s|%s)::IQ(%s)::ActRepHisto  TP_LOGERR_BADRESPONSE",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
					usError = DEVIO_NO_OK;
				break;
				case Trend::TccSuite::TpoLogA::tpLogErrors::TP_LOGERR_BUSY :
					DevIOScreenMsg(DEVIO_SCR_RED,
						"\nSITE(%s|%s)::IQ(%s)::ActRepHisto  TP_LOGERR_BUSY",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
					usError = DEVIO_BUSY;
					currentIQ->usNBReceiveError++;
				break;
				case Trend::TccSuite::TpoLogA::tpLogErrors::TP_LOGERR_COMMSFAILED :
					DevIOScreenMsg(DEVIO_SCR_RED,
						"\nSITE(%s|%s)::IQ(%s)::ActRepHisto  TP_LOGERR_COMMSFAILED",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
					usError = DEVIO_MAX_ECHANGES;
					currentIQ->usNBReceiveError++;
				break;
				case Trend::TccSuite::TpoLogA::tpLogErrors::TP_LOGERR_NOTSENT :
					DevIOScreenMsg(DEVIO_SCR_RED,
						"\nSITE(%s|%s)::IQ(%s)::ActRepHisto  TP_LOGERR_NOTSENT",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
					usError = DEVIO_NOT_FOUND;
					currentIQ->usNBReceiveError++;
				break;
				case Trend::TccSuite::TpoLogA::tpLogErrors::TP_LOGERR_OK :
					DevIOScreenMsg(DEVIO_SCR_RED,
						"\nSITE(%s|%s)::IQ(%s)::ActRepHisto  TP_LOGERR_OK",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
					usError = DEVIO_NO_OK;
					currentIQ->usNBReceiveError++;
				break;
				case Trend::TccSuite::TpoLogA::tpLogErrors::TP_LOGERR_OSNAKED :
					DevIOScreenMsg(DEVIO_SCR_RED,
						"\nSITE(%s|%s)::IQ(%s)::ActRepHisto  TP_LOGERR_OSNAKED",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
					//Ce n'est pas une erreur! retour d etrend si cette table d'historique est vide!
					// on ouvre un contexte d'historiques pour DevI/O : 
					DevIOStartHistoricalRecord(pSrvHistorical, &hHistoricalHandle);
					//on envoi rien
					// fin des historiques.... 
					DevIOStopHistoricalRecord(hHistoricalHandle,DEVIO_NO_DATA);

					usError = DEVIO_OK;
				break;
				default:
					DevIOScreenMsg(DEVIO_SCR_RED,
						"\nSITE(%s|%s)::IQ(%s)::ActRepHisto default DEVIO_NO_OK",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
					usError = DEVIO_NO_OK;
					currentIQ->usNBReceiveError++;
				break;
			}
			AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,usError);
			my_ReqHisto->FreeRequest();
			my_ReqHisto = nullptr;
			if(currentIQ->usNBReceiveError > 1)
			{
				if(currentIQ->my_bConnect)
				{
					currentIQ->usNBReceiveError = 0;
					if(sDevioTrendInfo.bScreen)
					{
						DevIOScreenMsg(DEVIO_SCR_BLACK,"\nSITE(%s|%s)::IQ(%s)::ActRepHisto DEVIO_RID_UNSOLLICITED_DISCONNECTION NETWORK S:%s IE:%s Ch:%s Call:%s ",
								  my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
								 (PSZ) sDevioTrendInfo.aucServerName,
								 (PSZ) my_pszChannelInterfaceName,
								  my_ChannelAddress,
								  my_CallAddress);
					}
					UCHAR	aucChannelAddress[DEVIO_LEN_ADDRESS+1];
					UCHAR	aucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
					UCHAR	aucEquipmentCallAddress[DEVIO_LEN_CALL_ADDRESS+1];
					memset((PSZ)aucChannelAddress,0,DEVIO_LEN_ADDRESS+1);
					memset((PSZ)aucEquipmentAddress,0,DEVIO_LEN_ADDRESS_EQUIPMENT+1);
					memset((PSZ)aucEquipmentCallAddress,0,DEVIO_LEN_CALL_ADDRESS+1);
					sprintf((PSZ)aucChannelAddress,"%s",my_ChannelAddress);
					sprintf((PSZ)aucEquipmentAddress,"%s",currentIQ->my_iqAddress);
					sprintf((PSZ)aucEquipmentCallAddress,"%s",my_CallAddress);
					DevIOReqUnsollicitedDisconnectOfANetworkedEq(    (PSZ)sDevioTrendInfo.aucServerName,
										 (PSZ) this->my_pszChannelInterfaceName,
										 (PSZ) aucChannelAddress,
										 (PSZ) aucEquipmentAddress,
										 (PSZ) aucEquipmentCallAddress,(PSZ) sDevioTrendInfo.aucInternalName);
				}
			}
		}
	}
	int iEvt = this->GetEvtReqCnxDcnx();
	if(iEvt == DEVIO_STATEMACHINE_OK)
	{
		iEvt = this->GetEvtReqRealTime();
	}
	return iEvt;
};

int DevIOTrendSite::ActDoNothing(void)
{
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::ActDoNothing ",my_ChannelAddress,my_CallAddress);
	return DEVIO_STATEMACHINE_OK;
};

int DevIOTrendSite::ActUpdateParam(void)
{
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::ActUpdateParam ",my_ChannelAddress,my_CallAddress);
	DepileReqCnxDcnx(); //depile la request de deconnexion	
	if(my_ReqCnxDcnx == nullptr)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::ActUpdateParam DepileReqCnxDcnx return nullptr",my_ChannelAddress,my_CallAddress);
						   
		return DEVIO_STATEMACHINE_OK;
	}
	PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment = (PDEVIO_SRV_IOCTRL_EQUIPMENT) my_ReqCnxDcnx->pRequest;
	psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	//on libere les request empilée;
	my_ReqCnxDcnx->FreeRequest();
	my_ReqCnxDcnx = nullptr;
	//on peut envoyer l'heure de l'IQ de façon nom sollicité
	//on libère les requetes qui sont rester empiler pour cet équipement
	int iEvt = this->GetEvtReqCnxDcnx();
	if(iEvt == DEVIO_STATEMACHINE_OK)
		iEvt = this->GetEvtReqRealTime();
	return iEvt;
};

int DevIOTrendSite::ActRetablirReqs(void)
{
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::ActRetablirReqs ",my_ChannelAddress,my_CallAddress);
	int iEvt = this->GetEvtReqCnxDcnx();
	//int iEvt = DEVIO_STATEMACHINE_OK;
	if(iEvt == DEVIO_STATEMACHINE_OK)
	{
		iEvt = this->GetEvtReqRealTime();
	}
return iEvt;
};

int DevIOTrendSite::ActRetablirCnx(void)
{
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::ActRetablirCnx ",my_ChannelAddress,my_CallAddress);
	int iEvt = this->GetEvtReqCnxDcnx();
	//int iEvt = DEVIO_STATEMACHINE_OK;
	if(iEvt == DEVIO_STATEMACHINE_OK)
	{
		iEvt = this->GetEvtReqRealTime();
	}
return iEvt;
};

int DevIOTrendSite::ActRetablirHistos(void)
{
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::ActRetablirHistos ",my_ChannelAddress,my_CallAddress);
	int iEvt = this->GetEvtReqCnxDcnx();
	//int iEvt = DEVIO_STATEMACHINE_OK;
	if(iEvt == DEVIO_STATEMACHINE_OK)
	{
		iEvt = this->GetEvtReqRealTime();
	}
return iEvt;
};

int DevIOTrendSite::ActEmetAutoDiscoStart(void)
{
	int iEvt = DEVIO_STATEMACHINE_OK;
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::ActEmetAutoDiscoStart ",my_ChannelAddress,my_CallAddress);
	DepileReqRealTime();//depile la request REALTIME
	if(my_ReqRealTime == nullptr)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::ActEmetAutoDiscoStart DepileReqRealTime return nullptr",my_ChannelAddress,my_CallAddress);	
		iEvt = EVT_NOT_SEND_AUTO_DISCO;
		return iEvt;
	}
	PDEVIO_SRV_EQUIPMENT_DISCOVERY pSrvdiscovery = (PDEVIO_SRV_EQUIPMENT_DISCOVERY) my_ReqRealTime->pRequest;
	DevIOTrendIQ ^currentIQ = getCurrentIQ(gcnew System::String((PSZ)pSrvdiscovery->aucEquipmentAddress));
	if(currentIQ == nullptr)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::ActEmetAutoDiscoStart currentIQ == nullptr",my_ChannelAddress,my_CallAddress);
		AckRequestWithState(my_ReqRealTime->pRequest,my_ReqRealTime->usRid,DEVIO_SYSTEM_ERROR);
		my_ReqRealTime->FreeRequest();
		my_ReqRealTime = nullptr;
		if(my_CtxDiscov != nullptr)
			my_CtxDiscov->Free();
		my_CtxDiscov = nullptr;
		iEvt = EVT_NOT_SEND_AUTO_DISCO;
		return iEvt;
	}
	//initialisation à 0 le nombre de requête à envoyer
	my_CtxDiscov = gcnew DiscovContext(); 
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,
			"\nSITE(%s|%s)::DiscovContext gcnew OK",my_ChannelAddress,my_CallAddress);
	USHORT usError;
	System::String ^DataSend;
	DataSend = EncodeReqAutoConf(currentIQ->my_bTypeIQ3,my_CtxDiscov,&usError);
	if((usError == DEVIO_OK)&&
		(DataSend != nullptr)	)
	{
		DevIOScreenMsg(DEVIO_SCR_GREEN,
			"\nSITE(%s|%s)::IQ(%s)::ActEmetAutoDiscoStart SEND:(%s)",
			my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
			DataSend);
		System::String ^aProtocoleString;
		CHAR aucProtoString[20];
		usProtoStringCount++;
		if(usProtoStringCount == 100)
			usProtoStringCount = 0;
		if(currentIQ->my_bTypeIQ3 == FALSE)
		{
			sprintf((PSZ)aucProtoString,"v%02d",usProtoStringCount); 
		}
		else
		{
			//pour avoir une date non numéroté et une seule  "T(M=.." au lieu de T1(M=.."
			if(DataSend[0] == L'T')
				sprintf((PSZ)aucProtoString,"v%02d",usProtoStringCount);
			else
				sprintf((PSZ)aucProtoString,"t%02d",usProtoStringCount);
		}		
		aProtocoleString  = gcnew String((PSZ)aucProtoString);		
		Trend::TccSuite::TccServer::tcSendStatus theSendStatus;
		bool bTccRequestSenderDisable = false;
		try{
			bTccRequestSenderDisable = my_TccRequestsender->MeAsITccDisabled->prDisabled;
			if(bTccRequestSenderDisable)
				DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::my_TccRequestsender->MeAsITccDisabled->prDisabled = TRUE",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
		}
		catch( Exception^)
		{
			if(bTccRequestSenderDisable)
				DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::my_TccRequestsender = nullptr",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
			bTccRequestSenderDisable = true;
		}
		if(bTccRequestSenderDisable)
		{
			this->FreeTccRessource();
			if(this->StartTCC(false,currentIQ)==false)
			{
				DevIOScreenMsg(DEVIO_SCR_RED,
				"\nSITE(%s|%s)::IQ(%s)::ActEmetAutoDiscoStart StartTCC fail",
				my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
				AckRequestWithState(my_ReqRealTime->pRequest,my_ReqRealTime->usRid,DEVIO_SYSTEM_ERROR);
				my_ReqRealTime->FreeRequest();
				my_ReqRealTime = nullptr;
				if(my_CtxDiscov != nullptr)
					my_CtxDiscov->Free();
				my_CtxDiscov = nullptr;
				iEvt = EVT_NOT_SEND_AUTO_DISCO;
				return iEvt;
			}
		}
		if(my_TccRequestsender->MeAsITccRequestSender->requestMessage(aProtocoleString->Substring(0,1),aProtocoleString->Substring(1,1),aProtocoleString->Substring(2,1),Trend::TccSuite::TccServer::tcMsgClass::ENQ,DataSend,currentIQ->my_Tua->Outstation->Address,currentIQ->my_Tua->Lan->Address, theSendStatus)==false)
		{
			//on aurra pas de reponse!
			DevIOScreenMsg(DEVIO_SCR_RED,
				"\nSITE(%s|%s)::IQ(%s)::ActEmetAutoDiscoStart SEND ERROR",
				my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
			this->FreeTccRessource();
			this->StartTCC(false,currentIQ);
			AckRequestWithState(my_ReqRealTime->pRequest,my_ReqRealTime->usRid,DEVIO_SYSTEM_ERROR);		
			my_ReqRealTime->FreeRequest();
			my_ReqRealTime = nullptr;
			if(my_CtxDiscov != nullptr)
				my_CtxDiscov->Free();
			my_CtxDiscov = nullptr;
			iEvt = EVT_NOT_SEND_AUTO_DISCO;	
		}
	}
	else
	{
		DevIOScreenMsg(DEVIO_SCR_RED,
				"\nSITE(%s|%s)::IQ(%s)::EncodeReqAutoConf ENCODE ERROR(%d)",
				my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
		AckRequestWithState(my_ReqRealTime->pRequest,my_ReqRealTime->usRid,usError);		
		my_ReqRealTime->FreeRequest();
		my_ReqRealTime = nullptr;
		if(my_CtxDiscov != nullptr)
			my_CtxDiscov->Free();
		my_CtxDiscov = nullptr;
		iEvt = EVT_NOT_SEND_AUTO_DISCO;	
	}
	DataSend = nullptr;
	return iEvt;
};

bool ProgContext::FoundFirstData(void)
{
	bool bRet = FALSE;
	PDEVIO_TIME_ZONE_FILE_ORDER psZoneFileOrderWrite =  *(this->ppsZoneFileOrderWrite); 
	if(psZoneFileOrderWrite != 0)
	{
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nFoundFirstData psZoneFileOrderWrite OK Ln2742");
		this->psCurrentPlanning = 0;
		this->psCurrentPlanningDay = 0;
		this->psCurrentPlanningDayTimePeriod = 0;
		this->psCurrentPlanningException = 0;
		this->psCurrentPlanningExceptionDay = 0;
		this->psCurrentPlanningExceptionDayTimePeriod = 0;
		if(psZoneFileOrderWrite->usNbPlannings)
		{
			DevIOScreenMsg(DEVIO_SCR_GREEN,"\n FoundFirstData usNbPlannings = %d Ln2751",psZoneFileOrderWrite->usNbPlannings);
			this->psCurrentPlanning = psZoneFileOrderWrite->pFirstPlanning;
			do 
			{
				if(this->psCurrentPlanning->usNbDays)
				{
					DevIOScreenMsg(DEVIO_SCR_GREEN,"\n  FoundFirstData usNbDays = %d Ln2757",this->psCurrentPlanning->usNbDays);
					this->psCurrentPlanningDay = this->psCurrentPlanning->pFirstDay;
					do
					{
						if(this->psCurrentPlanningDay->usNbTimePeriods)
						{
							DevIOScreenMsg(DEVIO_SCR_GREEN,"\n   FoundFirstData usNbTimePeriods = %d Ln2763",this->psCurrentPlanningDay->usNbTimePeriods);
							bRet = TRUE;
							this->psCurrentPlanningDayTimePeriod = this->psCurrentPlanningDay->pFirstTimePeriod;						
						}
						else
						{
							PDEVIO_TIME_ZONE_DAY	psPlanningDay = this->psCurrentPlanningDay->pNextDay;
							this->psCurrentPlanningDay = psPlanningDay;
						}
					}while((this->psCurrentPlanningDayTimePeriod == 0)&&
						   (this->psCurrentPlanningDay != 0)	);
				}
				if(!bRet)
				{
					this->psCurrentPlanningDay = 0;
					this->psCurrentPlanningDayTimePeriod = 0;
					if(this->psCurrentPlanning->usNbExceptionPeriods)
					{
						DevIOScreenMsg(DEVIO_SCR_GREEN,"\n  FoundFirstData usNbExceptionPeriods = %d Ln2784",this->psCurrentPlanning->usNbExceptionPeriods);
						this->psCurrentPlanningException = this->psCurrentPlanning->pFirstExceptionPeriod;
						do
						{
							if(this->psCurrentPlanningException->usNbDays)
							{
								DevIOScreenMsg(DEVIO_SCR_GREEN,"\n   FoundFirstData usNbDays = %d Ln2790",this->psCurrentPlanningException->usNbDays);
								this->psCurrentPlanningExceptionDay = this->psCurrentPlanningException->pFirstDay;
								do
								{
									if(this->psCurrentPlanningExceptionDay->usNbTimePeriods)
									{
										bRet = TRUE;
										this->psCurrentPlanningExceptionDayTimePeriod = this->psCurrentPlanningExceptionDay->pFirstTimePeriod;
										DevIOScreenMsg(DEVIO_SCR_GREEN,"\n    FoundFirstData usNbTimePeriods = %d Ln2798",this->psCurrentPlanningExceptionDay->usNbTimePeriods);
									}
									else
									{
										PDEVIO_TIME_ZONE_DAY psPlanningExceptionDay = this->psCurrentPlanningExceptionDay->pNextDay;
										this->psCurrentPlanningExceptionDay = psPlanningExceptionDay;
									}
								}while(	(this->psCurrentPlanningExceptionDayTimePeriod == 0)&&
										(this->psCurrentPlanningExceptionDay != 0)	);
								if(this->psCurrentPlanningExceptionDay == 0)
								{
									PDEVIO_TIME_ZONE_EXCEPTION_PERIOD psPlanningException = this->psCurrentPlanningException->pNextExceptionPeriod;
									this->psCurrentPlanningException = psPlanningException;
								}
							}
							else
							{
								PDEVIO_TIME_ZONE_EXCEPTION_PERIOD psPlanningException = this->psCurrentPlanningException->pNextExceptionPeriod;
								this->psCurrentPlanningException = psPlanningException;
							}
						}while((this->psCurrentPlanningExceptionDayTimePeriod == 0)&&
						   (this->psCurrentPlanningException != 0)	);
					}
				}
				if(!bRet)
				{
					PDEVIO_TIME_ZONE_PLANNING psPlaning = this->psCurrentPlanning->pNextPlanning;
					this->psCurrentPlanning = psPlaning;
					this->psCurrentPlanningDay = 0;
					this->psCurrentPlanningDayTimePeriod = 0;
					this->psCurrentPlanningException = 0;
					this->psCurrentPlanningExceptionDay = 0;
					this->psCurrentPlanningExceptionDayTimePeriod = 0;
				}
			}while( (this->psCurrentPlanningDayTimePeriod == 0)&&
					(this->psCurrentPlanningExceptionDayTimePeriod == 0)&&
					(this->psCurrentPlanning != 0));
		}
	}
	DevIOScreenMsg(DEVIO_SCR_GREEN,"\nFoundFirst return %d",bRet);
	return(bRet);
};

System::String ^FoundInParanthese(PSZ pszData)
{
	System::String ^strReturn = nullptr;
	if(strlen(pszData))
	{
		System::String ^strReturnTmp1 = gcnew String(pszData);
		if(strReturnTmp1->Contains(L"("))
		{
			System::String ^strReturnTmp2 = strReturnTmp1->Substring(strReturnTmp1->IndexOf(L'('));
			if(strReturnTmp2)
			{
				array<Char>^ChampsSep = {'(',')'};
				strReturn = strReturnTmp2->Trim(ChampsSep);
			}
		}
	}
	return strReturn;
}
USHORT ProgContext::EncodeIq3PhV1ToSend()
{
	PDEVIO_TIME_ZONE_FILE_ORDER psZoneFileOrder =  *(this->ppsZoneFileOrderWrite); 
	if(!psZoneFileOrder)
		return DEVIO_SYSTEM_ERROR;

	PDEVIO_TIME_ZONE_PLANNING pPlanning = psZoneFileOrder->pFirstPlanning;

	while ( pPlanning )
	{
		PDEVIO_TIME_ZONE_DAY        pDay = pPlanning->pFirstDay;
		while( pDay)
		{
			sSendIQ3Ph ^Errase = gcnew sSendIQ3Ph;
			Errase->DataSend = gcnew System::String((PSZ) pPlanning->achIDPlanning);
			Errase->DataSend += "(";
			USHORT usDay = pDay->eIDDay;
			if(usDay == DEVIO_TIME_ZONE_ID_DAY_SUNDAY)
				usDay = 7;
			Errase->DataSend += "W" + System::UInt16(usDay).ToString() + ")" ;
			Errase->MsgClassSend = (Trend::TccSuite::TccServer::tcMsgClass) 13;
			EncodedIq3PhV1.Add(Errase);
			
			PDEVIO_TIME_ZONE_TIME_PERIOD pTimePeriod = pDay->pFirstTimePeriod;
			
			USHORT usIDPeriod = 0;
			while((pTimePeriod)&&(usIDPeriod < 19))
			{
				if( strstr(pTimePeriod->achInPeriodValue,"1")||
					strstr(pTimePeriod->achInPeriodValue,"true"))
				{
					sSendIQ3Ph ^Create = gcnew sSendIQ3Ph;
					Create->DataSend = gcnew System::String((PSZ) pPlanning->achIDPlanning);
					Create->DataSend += "(W" + System::UInt16(usDay).ToString();
					usIDPeriod++;
					Create->DataSend += "(P" + System::UInt16(usIDPeriod).ToString();
					Create->DataSend += "(T=" + System::UInt16(pTimePeriod->usStartHour).ToString("00") + ":" + System::UInt16(pTimePeriod->usStartMinute).ToString("00") + ",V=1),";
					usIDPeriod++;
					Create->DataSend += "P" + System::UInt16(usIDPeriod).ToString();
					Create->DataSend += "(T=" + System::UInt16(pTimePeriod->usStopHour).ToString("00") + ":" + System::UInt16(pTimePeriod->usStopMinute).ToString("00") + ",V=0)))";	
					Create->MsgClassSend = (Trend::TccSuite::TccServer::tcMsgClass) 14;
					EncodedIq3PhV1.Add(Create);
				}
				pTimePeriod = pTimePeriod->pNextTimePeriod;
			}
			if(!usIDPeriod)
			{
				sSendIQ3Ph ^Create = gcnew sSendIQ3Ph;
				Create->DataSend = gcnew System::String((PSZ) pPlanning->achIDPlanning);
				Create->DataSend += "(W" + System::UInt16(usDay).ToString() + ")";
				Create->MsgClassSend = (Trend::TccSuite::TccServer::tcMsgClass) 14;
				EncodedIq3PhV1.Add(Create);
			}
			pDay = pDay->pNextDay;
		}
		PDEVIO_TIME_ZONE_EXCEPTION_PERIOD pExceptionPeriod = pPlanning->pFirstExceptionPeriod;
		while(pExceptionPeriod)
		{
			USHORT usIdC = 0;
			System::String ^aExceptionC = FoundInParanthese(pExceptionPeriod->achName);
			if(System::String::IsNullOrEmpty(aExceptionC))
				usIdC = atoi(pExceptionPeriod->achIDExceptionPeriod);
			else{
				try{
					usIdC = Convert::ToInt16(aExceptionC->Remove(0,1));
				}
				catch( Exception^)
				{

				}
			}
			USHORT usIDnewC = 0;			
			if(!pExceptionPeriod->bActive)
			{		
				if(System::String::IsNullOrEmpty(aExceptionC) == false)
				{
					sSendIQ3Ph ^Errase = gcnew sSendIQ3Ph;
					Errase->DataSend = gcnew System::String((PSZ) pPlanning->achIDPlanning);
					Errase->DataSend += "(" + aExceptionC + ")";
					Errase->MsgClassSend = (Trend::TccSuite::TccServer::tcMsgClass) 13;
					EncodedIq3PhV1.Add(Errase);
				}
			}
			else if((usIdC <= 50))
			{
				sSendIQ3Ph ^Send = gcnew sSendIQ3Ph;
				Send->DataSend = gcnew System::String((PSZ) pPlanning->achIDPlanning);
				Send->DataSend += "(C" + System::UInt16(usIdC) + "(";
				Send->DataSend += "S=" + System::UInt16(pExceptionPeriod->usStartDay).ToString() + ",";
				Send->DataSend += "O=" + System::UInt16(pExceptionPeriod->usStartMonth).ToString() + ",";
				Send->DataSend += "E=" + System::UInt16(pExceptionPeriod->usStopDay).ToString() + ",";
				Send->DataSend += "T=" + System::UInt16(pExceptionPeriod->usStopMonth).ToString() + ",";
				Send->DataSend += "P=1,U=1))";
				Send->MsgClassSend = (Trend::TccSuite::TccServer::tcMsgClass) 14;
				EncodedIq3PhV1.Add(Send);

				PDEVIO_TIME_ZONE_DAY        pDay = pExceptionPeriod->pFirstDay;
				while( pDay)
				{
					USHORT usDay = pDay->eIDDay;
					if(usDay == DEVIO_TIME_ZONE_ID_DAY_EVERYDAY)
					{
						sSendIQ3Ph ^Errase = gcnew sSendIQ3Ph;
						Errase->DataSend = gcnew System::String((PSZ) pPlanning->achIDPlanning);
						Errase->DataSend += "(C" + System::UInt16(usIdC) + "(D1))";
						Errase->MsgClassSend = (Trend::TccSuite::TccServer::tcMsgClass) 13;
						EncodedIq3PhV1.Add(Errase);
						PDEVIO_TIME_ZONE_TIME_PERIOD pTimePeriod = pDay->pFirstTimePeriod;
						USHORT usIDPeriod = 0;
						while((pTimePeriod)&&(usIDPeriod < 19))
						{
							if( strstr(pTimePeriod->achInPeriodValue,"1")||
								strstr(pTimePeriod->achInPeriodValue,"true"))
							{
								sSendIQ3Ph ^Create = gcnew sSendIQ3Ph;
								Create->DataSend = gcnew System::String((PSZ) pPlanning->achIDPlanning);
								Create->DataSend += "(C" + System::UInt16(usIdC) +"(D1";
								usIDPeriod++;
								Create->DataSend += "(P" + System::UInt16(usIDPeriod).ToString();
								Create->DataSend += "(T=" + System::UInt16(pTimePeriod->usStartHour).ToString("00") + ":" + System::UInt16(pTimePeriod->usStartMinute).ToString("00") + ",V=1),";
								usIDPeriod++;
								Create->DataSend += "P" + System::UInt16(usIDPeriod).ToString();
								Create->DataSend += "(T=" + System::UInt16(pTimePeriod->usStopHour).ToString("00") + ":" + System::UInt16(pTimePeriod->usStopMinute).ToString("00") + ",V=0))))";	
								Create->MsgClassSend = (Trend::TccSuite::TccServer::tcMsgClass) 14;
								EncodedIq3PhV1.Add(Create);
							}
							pTimePeriod = pTimePeriod->pNextTimePeriod;
						}
						if(!usIDPeriod)
						{
							sSendIQ3Ph ^Create = gcnew sSendIQ3Ph;
							Create->DataSend = gcnew System::String((PSZ) pPlanning->achIDPlanning);
							Create->DataSend += "(C" + System::UInt16(usIdC) + "(D1))";
							Create->MsgClassSend = (Trend::TccSuite::TccServer::tcMsgClass) 14;
							EncodedIq3PhV1.Add(Create);
						}

					}
					pDay = pDay->pNextDay;
				}
			}	
			pExceptionPeriod = pExceptionPeriod->pNextExceptionPeriod;
		}
		pPlanning = pPlanning->pNextPlanning;
	}

	return DEVIO_OK;
}
USHORT ProgContext::EncodeIq3PhV3ToSend()
{
	PDEVIO_TIME_ZONE_FILE_ORDER psZoneFileOrder =  *(this->ppsZoneFileOrderWrite); 
	if(!psZoneFileOrder)
		return DEVIO_SYSTEM_ERROR;
	PIQ3_TIME_ZONE_PLANNINGS  pPlannings = NULL;	
	PIQ3_TIME_ZONE_EXCEPTION_PERIOD pExceptionPeriod = NULL;
	pPlannings = (PIQ3_TIME_ZONE_PLANNINGS) psZoneFileOrder->pPlanningsV2;
	if(!pPlannings)
		return DEVIO_SYSTEM_ERROR;
	PIQ3_TIME_ZONE_PLANNING pPlanning = pPlannings->pFirstPlanning;
	while ( pPlanning )
	{
		PIQ3_TIME_ZONE_DAY        pDay = pPlanning->pFirstDay;
		while( pDay)
		{
			PIQ3_TIME_ZONE_INSTANT pInstant = pDay->pFirstInstant;
			while( pInstant)
			{
				System::String ^Action = gcnew System::String((PSZ) pInstant->achAction);
				sSendIQ3Ph ^Send = gcnew sSendIQ3Ph;

				Send->DataSend = gcnew System::String((PSZ) pPlanning->achIDPlanning);
				Send->DataSend += "(";
				USHORT usDay = pDay->eIDDay;
				if(usDay == DEVIO_TIME_ZONE_ID_DAY_SUNDAY)
					usDay = 7;
				Send->DataSend += "W" + System::UInt16(usDay).ToString() + "(" ;
				System::String ^IdP  = gcnew System::String((PSZ) pInstant->achIDInstant);
				Send->DataSend += "P" + IdP ;
				if(Action->Contains(L"supprime"))
				{
					Send->DataSend += "))";
					Send->MsgClassSend = (Trend::TccSuite::TccServer::tcMsgClass) 13;
				}
				else 
				{
					if(Action->Contains(L"ajout"))
						Send->MsgClassSend = (Trend::TccSuite::TccServer::tcMsgClass) 14;
					else
						Send->MsgClassSend = Trend::TccSuite::TccServer::tcMsgClass::EOT;
					Send->DataSend += "(T=" + System::UInt16(pInstant->usHour).ToString("00") + ":" + System::UInt16(pInstant->usMinute).ToString("00");
					System::String^ Value = gcnew System::String((PSZ) pInstant->achValue);
					Send->DataSend += ",V=" + Value + ")))"; 
				}
				EncodedIq3PhV3.Add(Send);
				pInstant = pInstant->pNextInstant;
			}		
			pDay = pDay->pNextDay;
		}
		PIQ3_TIME_ZONE_EXCEPTION_PERIOD pExceptionPeriod = pPlanning->pFirstExceptionPeriod;
		while( pExceptionPeriod)
		{		
			sSendIQ3Ph ^Send = gcnew sSendIQ3Ph;
			Send->DataSend = gcnew System::String((PSZ) pPlanning->achIDPlanning);
			Send->DataSend += "(";
			System::String ^IdC  = gcnew System::String((PSZ) pExceptionPeriod->achIDExceptionPeriod);
			Send->DataSend += IdC ;
			System::String ^Action = gcnew System::String((PSZ) pExceptionPeriod->achAction); 
			if(Action->Contains(L"supprime"))
			{
				Send->DataSend += ")";
				Send->MsgClassSend = (Trend::TccSuite::TccServer::tcMsgClass) 13;
				EncodedIq3PhV3.Add(Send);
			}
			else
			{
				Send->DataSend += "(";
				if(Action->Contains(L"ajout"))
				{
					System::String ^NomComplet = gcnew System::String((PSZ) pExceptionPeriod->achName);
					System::String ^Nom;
					if( NomComplet->Contains(" - ") )
					{
						Nom = NomComplet->Substring( NomComplet->IndexOf(" - ")+ 3);
					}
					else
						Nom = NomComplet;
					Send->DataSend += "$=\"" + Nom + "\",";
					Send->MsgClassSend = (Trend::TccSuite::TccServer::tcMsgClass) 14;
				}
				else 
					Send->MsgClassSend = Trend::TccSuite::TccServer::tcMsgClass::EOT;
				Send->DataSend += "S=" + System::UInt16(pExceptionPeriod->usStartDay).ToString() + ",";
				Send->DataSend += "O=" + System::UInt16(pExceptionPeriod->usStartMonth).ToString() + ",";
				Send->DataSend += "E=" + System::UInt16(pExceptionPeriod->usStopDay).ToString() + ",";
				Send->DataSend += "T=" + System::UInt16(pExceptionPeriod->usStopMonth).ToString() + ",";
				Send->DataSend += "P=" + System::UInt16(pExceptionPeriod->usPriority).ToString();
				System::String ^Use = gcnew System::String((PSZ) pExceptionPeriod->achUse);
				if(Use->Contains("une_fois"))
					Send->DataSend += ",U=0";
				else if(Use->Contains("chaque_annee"))
					Send->DataSend += ",U=1";
				else if(Use->Contains("libre"))
					Send->DataSend += ",U=2";
				Send->DataSend += "))";
				EncodedIq3PhV3.Add(Send);
				PIQ3_TIME_ZONE_DAY pDay = pExceptionPeriod->pFirstDay;
				if(pDay) // 1 seul jour... normalement
				{
				
					PIQ3_TIME_ZONE_INSTANT pInstant = pDay->pFirstInstant;
					while( pInstant)
					{
						Send = gcnew sSendIQ3Ph;
						Send->DataSend = gcnew System::String((PSZ) pPlanning->achIDPlanning);
						Send->DataSend += "(";
						System::String ^IdC  = gcnew System::String((PSZ) pExceptionPeriod->achIDExceptionPeriod);
						Send->DataSend += IdC + "(D1";
						System::String ^IdP  = gcnew System::String((PSZ) pInstant->achIDInstant);
						Send->DataSend += "(P" + IdP ;
						System::String ^ActionP = gcnew System::String((PSZ) pInstant->achAction);
						if(ActionP->Contains(L"supprime"))
						{
							Send->DataSend += ")))";
							Send->MsgClassSend = (Trend::TccSuite::TccServer::tcMsgClass) 13;
						}
						else 
						{
							if(ActionP->Contains(L"ajout"))
								Send->MsgClassSend = (Trend::TccSuite::TccServer::tcMsgClass) 14;
							else
								Send->MsgClassSend = Trend::TccSuite::TccServer::tcMsgClass::EOT;
							Send->DataSend += "(T=" + System::UInt16(pInstant->usHour).ToString("00") + ":" + System::UInt16(pInstant->usMinute).ToString("00");
							System::String^ Value = gcnew System::String((PSZ) pInstant->achValue);
							Send->DataSend += ",V=" + Value + "))))"; 
						}
						EncodedIq3PhV3.Add(Send);
						pInstant = pInstant->pNextInstant;
					}					
				}
			}
			pExceptionPeriod = pExceptionPeriod->pNextExceptionPeriod;
		}
		pPlanning = pPlanning->pNextPlanning;
	}
	return DEVIO_OK;
}
System::String^ ProgContext::EncodeProgPartToSend(PUSHORT pusError,BOOL bIQ3)
{
	USHORT usError = DEVIO_OK;
	System::String ^DataSend=nullptr;
	PDEVIO_TIME_ZONE_FILE_ORDER psZoneFileOrderWrite =  *(this->ppsZoneFileOrderWrite); 
	if(psZoneFileOrderWrite != 0)
	{
		usError = DEVIO_NO_DATA;
		char aucTrame[255];
		memset(aucTrame,0,255);
		if(bIQ3)
		{	
			if((this->psCurrentPlanning)&&(this->psCurrentPlanningDay)&&(this->psCurrentPlanningDayTimePeriod))
			{
				USHORT usDay;
				if(this->psCurrentPlanningDay->eIDDay == 0)
					usDay = 7;
				else
					usDay = (USHORT) this->psCurrentPlanningDay->eIDDay;
				if(	(strlen(this->psCurrentPlanningDayTimePeriod->achInPeriodValue) == 0)||
					(strlen(this->psCurrentPlanning->achOffPeriodValue) == 0	)	)
				{
					sprintf(aucTrame,"%s(W%u(P%u(T=%02d:%02d),P%u(T=%02d:%02d)))",
						FoundInParanthese(this->psCurrentPlanning->achName),//this->psCurrentPlanning->achIDPlanning,
					usDay,
					((atoi(this->psCurrentPlanningDayTimePeriod->achIDTimePeriod)*2)-1),
					this->psCurrentPlanningDayTimePeriod->usStartHour,
					this->psCurrentPlanningDayTimePeriod->usStartMinute,
					(atoi(this->psCurrentPlanningDayTimePeriod->achIDTimePeriod)*2),
					this->psCurrentPlanningDayTimePeriod->usStopHour,
					this->psCurrentPlanningDayTimePeriod->usStopMinute);
				}
				else
				{
					sprintf(aucTrame,"%s(W%u(P%u(T=%02d:%02d,V=%s),P%u(T=%02d:%02d,V=%s)))",
						FoundInParanthese(this->psCurrentPlanning->achName),//this->psCurrentPlanning->achIDPlanning,
					usDay,
					((atoi(this->psCurrentPlanningDayTimePeriod->achIDTimePeriod)*2)-1),
					this->psCurrentPlanningDayTimePeriod->usStartHour,
					this->psCurrentPlanningDayTimePeriod->usStartMinute,
					this->psCurrentPlanningDayTimePeriod->achInPeriodValue,
					(atoi(this->psCurrentPlanningDayTimePeriod->achIDTimePeriod)*2),
					this->psCurrentPlanningDayTimePeriod->usStopHour,
					this->psCurrentPlanningDayTimePeriod->usStopMinute,
					this->psCurrentPlanning->achOffPeriodValue);
				}
			}
			else if((this->psCurrentPlanning)&&
					(this->psCurrentPlanningException)&&
					(this->psCurrentPlanningExceptionDay)&&
					(this->psCurrentPlanningExceptionDayTimePeriod)	)
			{
				System::String ^strExeptionName = gcnew String((PSZ)this->psCurrentPlanningException->achName);
				if(strExeptionName->Contains(L"C"))	
				{
					if(	(strlen(this->psCurrentPlanningExceptionDayTimePeriod->achInPeriodValue) == 0)||
						(strlen(this->psCurrentPlanning->achOffPeriodValue) == 0	)	)
					{
						sprintf(aucTrame,"%s(%s(S=%d,O=%d,E=%d,T=%d,D1(P%u(T=%02d:%02d),P%u(T=%02d:%02d)))",
							FoundInParanthese(this->psCurrentPlanning->achName),//this->psCurrentPlanning->achIDPlanning,
							FoundInParanthese(this->psCurrentPlanningException->achName),//this->psCurrentPlanningException->achIDExceptionPeriod,
							this->psCurrentPlanningException->usStartDay,
							this->psCurrentPlanningException->usStartMonth,
							this->psCurrentPlanningException->usStopDay,
							this->psCurrentPlanningException->usStopMonth,
							((atoi(this->psCurrentPlanningExceptionDayTimePeriod->achIDTimePeriod)*2)-1),
							this->psCurrentPlanningExceptionDayTimePeriod->usStartHour,
							this->psCurrentPlanningExceptionDayTimePeriod->usStartMinute,
							(atoi(this->psCurrentPlanningExceptionDayTimePeriod->achIDTimePeriod)*2),
							this->psCurrentPlanningExceptionDayTimePeriod->usStopHour,
							this->psCurrentPlanningExceptionDayTimePeriod->usStopMinute);
					}
					else
					{
						sprintf(aucTrame,"%s(%s(S=%d,O=%d,E=%d,T=%d,D1(P%u(T=%02d:%02d,V=%s),P%u(T=%02d:%02d)))",
							FoundInParanthese(this->psCurrentPlanning->achName),//this->psCurrentPlanning->achIDPlanning,
							FoundInParanthese(this->psCurrentPlanningException->achName),//this->psCurrentPlanningException->achIDExceptionPeriod,
							this->psCurrentPlanningException->usStartDay,
							this->psCurrentPlanningException->usStartMonth,
							this->psCurrentPlanningException->usStopDay,
							this->psCurrentPlanningException->usStopMonth,
							((atoi(this->psCurrentPlanningExceptionDayTimePeriod->achIDTimePeriod)*2)-1),
							this->psCurrentPlanningExceptionDayTimePeriod->usStartHour,
							this->psCurrentPlanningExceptionDayTimePeriod->usStartMinute,
							this->psCurrentPlanningExceptionDayTimePeriod->achInPeriodValue,
							(atoi(this->psCurrentPlanningExceptionDayTimePeriod->achIDTimePeriod)*2),
							this->psCurrentPlanningExceptionDayTimePeriod->usStopHour,
							this->psCurrentPlanningExceptionDayTimePeriod->usStopMinute);
					}
				}							
			}
		}
		else
		{
			if((this->psCurrentPlanning)&&(this->psCurrentPlanningDay)&&(this->psCurrentPlanningDayTimePeriod))
			{
				USHORT usDay2;
				USHORT usDay;
				if(this->psCurrentPlanningDay->eIDDay == 0)
					usDay2 = 7;
				else
					usDay2 = (USHORT) this->psCurrentPlanningDay->eIDDay ;			
				usDay = usDay2 + 7; 
				switch(this->psCurrentPlanningDayTimePeriod->achIDTimePeriod[0])
				{
					case '1':
						sprintf(aucTrame,"%s,%u(E=%02d:%02d,F=%02d:%02d)",
								FoundInParanthese(this->psCurrentPlanning->achName),
								usDay,
								this->psCurrentPlanningDayTimePeriod->usStartHour,
								this->psCurrentPlanningDayTimePeriod->usStartMinute,
								this->psCurrentPlanningDayTimePeriod->usStopHour,
								this->psCurrentPlanningDayTimePeriod->usStopMinute);

					break;
					case '2':
						sprintf(aucTrame,"%s,%u(G=%02d:%02d,H=%02d:%02d)",
								FoundInParanthese(this->psCurrentPlanning->achName),
								usDay,
								this->psCurrentPlanningDayTimePeriod->usStartHour,
								this->psCurrentPlanningDayTimePeriod->usStartMinute,
								this->psCurrentPlanningDayTimePeriod->usStopHour,
								this->psCurrentPlanningDayTimePeriod->usStopMinute);
					break;
					case '3':
						sprintf(aucTrame,"%s,%u(I=%02d:%02d,J=%02d:%02d)",
								FoundInParanthese(this->psCurrentPlanning->achName),
								usDay,
								this->psCurrentPlanningDayTimePeriod->usStartHour,
								this->psCurrentPlanningDayTimePeriod->usStartMinute,
								this->psCurrentPlanningDayTimePeriod->usStopHour,
								this->psCurrentPlanningDayTimePeriod->usStopMinute);
					break;
				}
			}
			else if((this->psCurrentPlanning)&&
					(this->psCurrentPlanningException)&&
					(this->psCurrentPlanningExceptionDay)&&
					(this->psCurrentPlanningExceptionDayTimePeriod)	)
			{
				if(this->psCurrentPlanningException->usNbDays == 7)
				{ // semaine courante
					USHORT usDay;
					if(this->psCurrentPlanningExceptionDay->eIDDay == 0)
						usDay = 7;
					else
						usDay = (USHORT) this->psCurrentPlanningExceptionDay->eIDDay ;			
					switch(this->psCurrentPlanningExceptionDayTimePeriod->achIDTimePeriod[0])
					{
						case '1':
							sprintf(aucTrame,"%s,%u(E=%02d:%02d,F=%02d:%02d)",
									FoundInParanthese(this->psCurrentPlanning->achName),//this->psCurrentPlanning->achIDPlanning,
									usDay,
									this->psCurrentPlanningExceptionDayTimePeriod->usStartHour,
									this->psCurrentPlanningExceptionDayTimePeriod->usStartMinute,
									this->psCurrentPlanningExceptionDayTimePeriod->usStopHour,
									this->psCurrentPlanningExceptionDayTimePeriod->usStopMinute);

						break;
						case '2':
							sprintf(aucTrame,"%s,%u(G=%02d:%02d,H=%02d:%02d)",
									FoundInParanthese(this->psCurrentPlanning->achName),//this->psCurrentPlanning->achIDPlanning,
									usDay,
									this->psCurrentPlanningExceptionDayTimePeriod->usStartHour,
									this->psCurrentPlanningExceptionDayTimePeriod->usStartMinute,
									this->psCurrentPlanningExceptionDayTimePeriod->usStopHour,
									this->psCurrentPlanningExceptionDayTimePeriod->usStopMinute);
						break;
						case '3':
							sprintf(aucTrame,"%s,%u(I=%02d:%02d,J=%02d:%02d)",
									FoundInParanthese(this->psCurrentPlanning->achName),//this->psCurrentPlanning->achIDPlanning,
									usDay,
									this->psCurrentPlanningExceptionDayTimePeriod->usStartHour,
									this->psCurrentPlanningExceptionDayTimePeriod->usStartMinute,
									this->psCurrentPlanningExceptionDayTimePeriod->usStopHour,
									this->psCurrentPlanningExceptionDayTimePeriod->usStopMinute);
						break;
					}
				}
				else
				{
					//Cas particulier on enverra les trois periode en meme temps
					//on repositionne le time period sur la derniere time period
					if(this->psCurrentPlanningExceptionDay->usNbTimePeriods == 3)
					{
						DevIOScreenMsg(DEVIO_SCR_GREEN,"\nEncodeProgPartToSend  this->psCurrentPlanningExceptionDay->usNbTimePeriods = 3");
						//on recupere les periode P1,P2 et P3
						USHORT startHourP1 = this->psCurrentPlanningExceptionDay->pFirstTimePeriod->usStartHour; 
						USHORT startMinuteP1 = this->psCurrentPlanningExceptionDay->pFirstTimePeriod->usStartMinute;
						USHORT StopHourP1 = this->psCurrentPlanningExceptionDay->pFirstTimePeriod->usStopHour;
						USHORT StopMinuteP1 = this->psCurrentPlanningExceptionDay->pFirstTimePeriod->usStopMinute;
						PDEVIO_TIME_ZONE_TIME_PERIOD P2 = this->psCurrentPlanningExceptionDay->pFirstTimePeriod->pNextTimePeriod;
						USHORT startHourP2 = P2->usStartHour;
						USHORT startMinuteP2 = P2->usStartMinute; 
						USHORT StopHourP2 = P2->usStopHour;
						USHORT StopMinuteP2 = P2->usStopMinute;
						PDEVIO_TIME_ZONE_TIME_PERIOD P3 = P2->pNextTimePeriod;
						USHORT startHourP3 = P3->usStartHour; 
						USHORT startMinuteP3 = P3->usStartMinute;
						USHORT StopHourP3 = P3->usStopHour;
						USHORT StopMinuteP3 = P3->usStopMinute;
						DevIOScreenMsg(DEVIO_SCR_GREEN,"\nEncodeProgPartToSend P1(%02d:%02d,%02d:%02d) P2(%02d:%02d,%02d:%02d) P3(%02d:%02d,%02d:%02d)",
										startHourP1,startMinuteP1,StopHourP1,StopMinuteP1,
										startHourP2,startMinuteP2,StopHourP2,StopMinuteP2,
										startHourP3,startMinuteP3,StopHourP3,StopMinuteP3);
						//on repositionne le time period sur la derniere time period
						this->psCurrentPlanningExceptionDayTimePeriod = P3;
						System::String ^strName = gcnew String((PSZ)	this->psCurrentPlanning->achName);
						System::String ^strCalendrier2 = strName->Remove(strName->IndexOf(L"_Z0"));
						System::String ^strCalendrier = strCalendrier2->Remove(strCalendrier2->IndexOf(L'('),1);
						if((startHourP1 == 24)&&(startHourP2 == 24)&&(startHourP3 == 24))
						{
							DevIOScreenMsg(DEVIO_SCR_GREEN,"\nEncodeProgPartToSend startHourP1 = 24,startHourP2 == 24,startHourP3 == 24");
							//aucune periode de valide
							//On indique au calandrier du trend que la journée d'expetion n'est pas utilisé
							if(strName->Contains("Z0_1"))
							{
								sprintf(aucTrame,"%s(F=0)",strCalendrier);
							}
							else if(strName->Contains("Z0_2"))
							{
								sprintf(aucTrame,"%s(G=0)",strCalendrier);
							}
							else if(strName->Contains("Z0_3"))
							{
								sprintf(aucTrame,"%s(H=0)",strCalendrier);
							}
							else if(strName->Contains("Z0_4"))
							{
								sprintf(aucTrame,"%s(I=0)",strCalendrier);
							}
							else if(strName->Contains("Z0_5"))
							{
								sprintf(aucTrame,"%s(J=0)",strCalendrier);
							}
						}
						else
						{
							if(strName->Contains("Z0_1"))
							{
								DevIOScreenMsg(DEVIO_SCR_GREEN,"\nEncodeProgPartToSend Z0,1");
								sprintf(aucTrame,"Z0,1(E=%02d:%02d,F=%02d:%02d,G=%02d:%02d,H=%02d:%02d,I=%02d:%02d,J=%02d:%02d),%s(F=1,S=%d,O=%d,E=%d,T=%d)",
										startHourP1,startMinuteP1,StopHourP1,StopMinuteP1,
										startHourP2,startMinuteP2,StopHourP2,StopMinuteP2,
										startHourP3,startMinuteP3,StopHourP3,StopMinuteP3,
										strCalendrier,
										this->psCurrentPlanningException->usStartDay,
										this->psCurrentPlanningException->usStartMonth,
										this->psCurrentPlanningException->usStopDay,
										this->psCurrentPlanningException->usStopMonth);

							}
							else if(strName->Contains("Z0_2"))
							{
								DevIOScreenMsg(DEVIO_SCR_GREEN,"\nEncodeProgPartToSend Z0,2");
								sprintf(aucTrame,"Z0,2(E=%02d:%02d,F=%02d:%02d,G=%02d:%02d,H=%02d:%02d,I=%02d:%02d,J=%02d:%02d),%s(G=1,S=%d,O=%d,E=%d,T=%d)",
										startHourP1,startMinuteP1,StopHourP1,StopMinuteP1,
										startHourP2,startMinuteP2,StopHourP2,StopMinuteP2,
										startHourP3,startMinuteP3,StopHourP3,StopMinuteP3,
										strCalendrier,
										this->psCurrentPlanningException->usStartDay,
										this->psCurrentPlanningException->usStartMonth,
										this->psCurrentPlanningException->usStopDay,
										this->psCurrentPlanningException->usStopMonth);
							}
							else if(strName->Contains("Z0_3"))
							{
								DevIOScreenMsg(DEVIO_SCR_GREEN,"\nEncodeProgPartToSend Z0,3");
								sprintf(aucTrame,"Z0,3(E=%02d:%02d,F=%02d:%02d,G=%02d:%02d,H=%02d:%02d,I=%02d:%02d,J=%02d:%02d),%s(H=1,S=%d,O=%d,E=%d,T=%d)",
										startHourP1,startMinuteP1,StopHourP1,StopMinuteP1,
										startHourP2,startMinuteP2,StopHourP2,StopMinuteP2,
										startHourP3,startMinuteP3,StopHourP3,StopMinuteP3,
										strCalendrier,
										this->psCurrentPlanningException->usStartDay,
										this->psCurrentPlanningException->usStartMonth,
										this->psCurrentPlanningException->usStopDay,
										this->psCurrentPlanningException->usStopMonth);
							}
							else if(strName->Contains("Z0_4"))
							{
								DevIOScreenMsg(DEVIO_SCR_GREEN,"\nEncodeProgPartToSend Z0,4");
								sprintf(aucTrame,"Z0,4(E=%02d:%02d,F=%02d:%02d,G=%02d:%02d,H=%02d:%02d,I=%02d:%02d,J=%02d:%02d),%s(I=1,S=%d,O=%d,E=%d,T=%d)",
										startHourP1,startMinuteP1,StopHourP1,StopMinuteP1,
										startHourP2,startMinuteP2,StopHourP2,StopMinuteP2,
										startHourP3,startMinuteP3,StopHourP3,StopMinuteP3,
										strCalendrier,
										this->psCurrentPlanningException->usStartDay,
										this->psCurrentPlanningException->usStartMonth,
										this->psCurrentPlanningException->usStopDay,
										this->psCurrentPlanningException->usStopMonth);
							}
							else if(strName->Contains("Z0_5"))
							{
								DevIOScreenMsg(DEVIO_SCR_GREEN,"\nEncodeProgPartToSend Z0,5");
								sprintf(aucTrame,"Z0,5(E=%02d:%02d,F=%02d:%02d,G=%02d:%02d,H=%02d:%02d,I=%02d:%02d,J=%02d:%02d),%s(J=1,S=%d,O=%d,E=%d,T=%d)",
										startHourP1,startMinuteP1,StopHourP1,StopMinuteP1,
										startHourP2,startMinuteP2,StopHourP2,StopMinuteP2,
										startHourP3,startMinuteP3,StopHourP3,StopMinuteP3,
										strCalendrier,
										this->psCurrentPlanningException->usStartDay,
										this->psCurrentPlanningException->usStartMonth,
										this->psCurrentPlanningException->usStopDay,
										this->psCurrentPlanningException->usStopMonth);
							}
						}
					}
				}			
			}
		}
		if(strlen((PSZ)aucTrame))
		{
			DataSend = gcnew String((PSZ) aucTrame);
			usError = DEVIO_OK;
		}
	}
	else
	{
		usError = DEVIO_BAD_PARAMETERS;
	}
	*pusError = usError;
	return DataSend;
};

int DevIOTrendSite::ActEmetProgStart(void)
{
	USHORT usError = DEVIO_OK;
	int iEvt = DEVIO_STATEMACHINE_OK;
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::ActEmetProgStart ",my_ChannelAddress,my_CallAddress);
	DepileReqRealTime();//depile la request REALTIME
	if(my_ReqRealTime == nullptr)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::ActEmetProgStart DepileReqRealTime return nullptr",my_ChannelAddress,my_CallAddress);	
		iEvt = EVT_NOT_SEND_PROG;
		return iEvt;
	}
	PDEVIO_SRV_FILE			psSrvFile;
	psSrvFile = (PDEVIO_SRV_FILE) my_ReqRealTime->pRequest;
	DevIOTrendIQ ^currentIQ = getCurrentIQ(gcnew System::String((PSZ)psSrvFile->aucEquipmentAddress));
	if(currentIQ == nullptr)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::ActEmetProgStart currentIQ == nullptr",my_ChannelAddress,my_CallAddress);
		AckRequestWithState(my_ReqRealTime->pRequest,my_ReqRealTime->usRid,DEVIO_SYSTEM_ERROR);
		my_ReqRealTime->FreeRequest();
		my_ReqRealTime = nullptr;
		if(my_CtxProg != nullptr)
			my_CtxProg->Free();
		my_CtxProg = nullptr;
		iEvt = EVT_NOT_SEND_PROG;
		return iEvt;
	}

	System::String ^DataSend;
	System::String ^aProtocoleString;
	CHAR aucProtoString[20];
	usProtoStringCount++;
	if(usProtoStringCount == 100)
		usProtoStringCount = 0;
	if(currentIQ->my_bTypeIQ3 == FALSE)
		sprintf((PSZ)aucProtoString,"v%02d",usProtoStringCount); 
	else
		sprintf((PSZ)aucProtoString,"t%02d",usProtoStringCount);
	//Par defaut MSG d'ecriture 
	Trend::TccSuite::TccServer::tcMsgClass MsgClassSend = Trend::TccSuite::TccServer::tcMsgClass::EOT;
	aProtocoleString  = gcnew String((PSZ)aucProtoString);
	my_CtxProg = gcnew ProgContext(psSrvFile,currentIQ->my_bTypeIQ3);
	if(my_CtxProg != nullptr)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::ActEmetProgStart my_CtxProg != nullptr ",my_ChannelAddress,my_CallAddress);
	}


	if(my_CtxProg->usStateReadFile)
	{
		usError = my_CtxProg->usStateReadFile;
	}
	else
	{	
		if(my_CtxProg->usIoCtrl == DEVIO_UNLOAD)
		{
			if(currentIQ->my_bTypeIQ3 == FALSE)
				DataSend = gcnew String(L"Z1,1($),Z2,1($),Z3,1($),Z4,1($),Z5,1($)"); 
			else
				DataSend = gcnew String(L"T(M),Z(V)"); 
		}
		else
		{
			if((my_CtxProg->usVersion < 3)||(currentIQ->my_bTypeIQ3 == FALSE))
			{
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ActEmetProgStart  FoundFirstData ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);

				if(currentIQ->my_bTypeIQ3 == FALSE)
				{
					if(my_CtxProg->FoundFirstData())
					{
						
						DataSend = nullptr;
						System::String ^DataPart;
						int i=3;
						do{
							DataPart = my_CtxProg->EncodeProgPartToSend(&usError,currentIQ->my_bTypeIQ3);
							if(DataPart != nullptr)
							{
								if(i==3)
									DataSend = DataPart;
								else
								{
									DataSend += L",";
									DataSend += DataPart;
								}
							}
							i--;
							if(i) //si c'est pas le dernier on fait avancer notre pointeur du fichier XML()
								my_CtxProg->CurrentPartNext();
						}while(( DataPart != nullptr ) && i);

						if(DataSend==nullptr)
							usError = DEVIO_BAD_OBJECT;
					}
					else
					{
						usError = DEVIO_NO_DATA;
					}	
				}
				else
				{
					usError = my_CtxProg->EncodeIq3PhV1ToSend();
					if(my_CtxProg->EncodedIq3PhV1.Count == 0)
						usError = DEVIO_NO_DATA;
					else
					{
						DataSend = (my_CtxProg->EncodedIq3PhV1[0])->DataSend;
						MsgClassSend = (my_CtxProg->EncodedIq3PhV1[0])->MsgClassSend;
						my_CtxProg->EncodedIq3PhV1.RemoveAt(0);
					}
				}

			}
			else
			{
				usError = my_CtxProg->EncodeIq3PhV3ToSend();
				if(my_CtxProg->EncodedIq3PhV3.Count == 0)
					usError = DEVIO_NO_DATA;
				else
				{
					DataSend = (my_CtxProg->EncodedIq3PhV3[0])->DataSend;
					MsgClassSend = (my_CtxProg->EncodedIq3PhV3[0])->MsgClassSend;
					my_CtxProg->EncodedIq3PhV3.RemoveAt(0);
				}				
			}
		}
	}
	if(!usError)
	{
		DevIOScreenMsg(DEVIO_SCR_GREEN,
			"\nSITE(%s|%s)::IQ(%s)::ActEmetProgStart SEND :: %s",
				my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
				DataSend);
		bool bSend = false;	
		Trend::TccSuite::TccServer::tcSendStatus theSendStatus;
		if(my_CtxProg->usIoCtrl == DEVIO_UNLOAD)
		{
			bool bTccRequestSenderDisable = false;
			try{
				bTccRequestSenderDisable = my_TccRequestsender->MeAsITccDisabled->prDisabled;
				if(bTccRequestSenderDisable)
					DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::my_TccRequestsender->MeAsITccDisabled->prDisabled = TRUE",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
			}
			catch( Exception^)
			{
				if(bTccRequestSenderDisable)
					DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::my_TccRequestsender = nullptr",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
				bTccRequestSenderDisable = true;
			}
			if(bTccRequestSenderDisable)
			{
				this->FreeTccRessource();
				if(this->StartTCC(false,currentIQ)==false)
				{
					DevIOScreenMsg(DEVIO_SCR_GREEN,
						"\nSITE(%s|%s)::IQ(%s)::ActEmetProgStart StartTCC fail",
							my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
					AckRequestWithState(my_ReqRealTime->pRequest,my_ReqRealTime->usRid,DEVIO_SYSTEM_ERROR);
					my_ReqRealTime->FreeRequest();
					my_ReqRealTime = nullptr;
					if(my_CtxProg != nullptr)
						my_CtxProg->Free();
					my_CtxProg = nullptr;
					iEvt = EVT_NOT_SEND_PROG;
					return iEvt;
				}
			}
			bSend = my_TccRequestsender->MeAsITccRequestSender->requestMessage(aProtocoleString->Substring(0,1),aProtocoleString->Substring(1,1),aProtocoleString->Substring(2,1),Trend::TccSuite::TccServer::tcMsgClass::ENQ,DataSend,currentIQ->my_Tua->Outstation->Address,currentIQ->my_Tua->Lan->Address, theSendStatus);
			my_CtxProg->MsgClass = Trend::TccSuite::TccServer::tcMsgClass::ENQ;
		}
		else
		{	
			System::String ^EncodedPin;
			EncodedPin = Trend::TccSuite::TcSupportB::TpsGeneralTrendFunctions::TpsGetEncodedPin(currentIQ->my_Tua->Outstation->Pin);
			System::String ^EncodedPinSendData;
			if(!System::String::IsNullOrEmpty(EncodedPin))
			{
				EncodedPinSendData = EncodedPin->Insert(EncodedPin->Length,DataSend);
				DevIOScreenMsg(DEVIO_SCR_GREEN,
				"\nSITE(%s|%s)::IQ(%s)::ActEmetProgStart SEND (encoded):: %s",
				my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
				EncodedPinSendData);		
			}
			else
			{
				DevIOScreenMsg(DEVIO_SCR_RED,
				"\nSITE(%s|%s)::IQ(%s)::ActEmetProgStart code PIN (%s) not encoded",
					my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
					currentIQ->my_Tua->Outstation->Pin);
				EncodedPinSendData = DataSend;
			}		
			bool bTccRequestSenderDisable = false;
			try{
				bTccRequestSenderDisable = my_TccRequestsender->MeAsITccDisabled->prDisabled;
				if(bTccRequestSenderDisable)
					DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::my_TccRequestsender->MeAsITccDisabled->prDisabled = TRUE",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
			}
			catch( Exception^)
			{
				if(bTccRequestSenderDisable)
					DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::my_TccRequestsender = nullptr",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
				bTccRequestSenderDisable = true;
			}
			if(bTccRequestSenderDisable)
			{
				this->FreeTccRessource();
				if(this->StartTCC(false,currentIQ)==false)
				{
					DevIOScreenMsg(DEVIO_SCR_GREEN,
						"\nSITE(%s|%s)::IQ(%s)::ActEmetProgStart StartTCC fail",
							my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
					AckRequestWithState(my_ReqRealTime->pRequest,my_ReqRealTime->usRid,DEVIO_SYSTEM_ERROR);
					my_ReqRealTime->FreeRequest();
					my_ReqRealTime = nullptr;
					if(my_CtxProg != nullptr)
						my_CtxProg->Free();
					my_CtxProg = nullptr;
					iEvt = EVT_NOT_SEND_PROG;
					return iEvt;
				}
			}
			bSend = my_TccRequestsender->MeAsITccRequestSender->requestMessage(aProtocoleString->Substring(0,1),aProtocoleString->Substring(1,1),aProtocoleString->Substring(2,1),MsgClassSend,EncodedPinSendData,currentIQ->my_Tua->Outstation->Address,currentIQ->my_Tua->Lan->Address, theSendStatus);
			my_CtxProg->MsgClass = MsgClassSend;
		}	
		if( bSend == 0)
		{
			//on aurra pas de reponse!
			DevIOScreenMsg(DEVIO_SCR_RED,
				"\nSITE(%s|%s)::IQ(%s)::ActEmetProgStart SEND ERROR",
				my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
			this->FreeTccRessource();
			this->StartTCC(false,currentIQ);
			AckRequestWithState(my_ReqRealTime->pRequest,my_ReqRealTime->usRid,DEVIO_SYSTEM_ERROR);		
			my_ReqRealTime->FreeRequest();
			my_ReqRealTime = nullptr;
			if(my_CtxProg != nullptr)
				my_CtxProg->Free();
			my_CtxProg = nullptr;
			iEvt = EVT_NOT_SEND_PROG;	
		}	
	}
	else
	{
		DevIOScreenMsg(DEVIO_SCR_RED,
				"\nSITE(%s|%s)::IQ(%s)::EncodeReqProg ENCODE ERROR(%d)",
				my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,usError);
		AckRequestWithState(my_ReqRealTime->pRequest,my_ReqRealTime->usRid,usError);	
		my_ReqRealTime->FreeRequest();
		my_ReqRealTime = nullptr;
		if(my_CtxProg != nullptr)
			my_CtxProg->Free();
		my_CtxProg = nullptr;
		iEvt = EVT_NOT_SEND_PROG;	
	}
	return iEvt;
}

int DevIOTrendSite::ActEmetProgNext(void)
{
	USHORT usError = DEVIO_OK;
	int iEvt = DEVIO_STATEMACHINE_OK;
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::ActEmetProgNext ",my_ChannelAddress,my_CallAddress);
	PDEVIO_SRV_FILE			psSrvFile;
	psSrvFile = (PDEVIO_SRV_FILE) my_ReqRealTime->pRequest;
	DevIOTrendIQ ^currentIQ = getCurrentIQ(gcnew System::String((PSZ)psSrvFile->aucEquipmentAddress));
	if(currentIQ == nullptr)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::ActEmetProgNext currentIQ == nullptr",my_ChannelAddress,my_CallAddress);
		AckRequestWithState(my_ReqRealTime->pRequest,my_ReqRealTime->usRid,DEVIO_SYSTEM_ERROR);
		my_ReqRealTime->FreeRequest();
		my_ReqRealTime = nullptr;
		if(my_CtxProg != nullptr)
			my_CtxProg->Free();
		my_CtxProg = nullptr;
		iEvt = EVT_NOT_SEND_PROG;
		return iEvt;
	}

	System::String ^DataSend;
	System::String ^aProtocoleString;
	CHAR aucProtoString[20];
	usProtoStringCount++;
	if(usProtoStringCount == 100)
		usProtoStringCount = 0;
	if(currentIQ->my_bTypeIQ3 == FALSE)
		sprintf((PSZ)aucProtoString,"v%02d",usProtoStringCount); 
	else
		sprintf((PSZ)aucProtoString,"t%02d",usProtoStringCount);
	//Par defaut MSG d'ecriture 
	Trend::TccSuite::TccServer::tcMsgClass MsgClassSend = Trend::TccSuite::TccServer::tcMsgClass::EOT;
	aProtocoleString  = gcnew String((PSZ)aucProtoString);
	if(my_CtxProg->usIoCtrl == DEVIO_LOAD)
	{
		if((my_CtxProg->usVersion < 3)||(currentIQ->my_bTypeIQ3 == FALSE))
		{
			if(currentIQ->my_bTypeIQ3 == FALSE)
			{		
				DataSend = nullptr;
				System::String ^DataPart;
				int i=3;
				do{
					DataPart = my_CtxProg->EncodeProgPartToSend(&usError,currentIQ->my_bTypeIQ3);
					if(DataPart != nullptr)
					{
						if(i==3)
							DataSend = DataPart;
						else
						{
							DataSend += L",";
							DataSend += DataPart;
						}
					}
					i--;
					if(i) //si c'est pas le dernier on fait avancer notre pointeur du fichier XML()
						my_CtxProg->CurrentPartNext();
				}while(( DataPart != nullptr ) && i);
				if(DataSend==nullptr)
					usError = DEVIO_BAD_OBJECT;
			}
			else
			{
				if(my_CtxProg->EncodedIq3PhV1.Count == 0)
					usError = DEVIO_NO_DATA;
				else
				{
					DataSend = (my_CtxProg->EncodedIq3PhV1[0])->DataSend;
					MsgClassSend = (my_CtxProg->EncodedIq3PhV1[0])->MsgClassSend;
					my_CtxProg->EncodedIq3PhV1.RemoveAt(0);
				}	
			}
		}
		else
		{
			if(my_CtxProg->EncodedIq3PhV3.Count == 0)
				usError = DEVIO_NO_DATA;
			else
			{
				DataSend = (my_CtxProg->EncodedIq3PhV3[0])->DataSend;
				MsgClassSend = (my_CtxProg->EncodedIq3PhV3[0])->MsgClassSend;
				my_CtxProg->EncodedIq3PhV3.RemoveAt(0);
			}	
		}
	}
	else
	{
		if(currentIQ->my_bTypeIQ3 == FALSE)
		{	
			if(my_CtxProg->bNamePhIq2)
			{
				my_CtxProg->bNamePhIq2=false;
				my_CtxProg->bPhIq2=true;
			}
			if(my_CtxProg->bPhIq2)
			{
				if(my_CtxProg->ListDiscoveryIq2Ph.Count == 1)
				{
					my_CtxProg->bLastPhIq2 = true;
				}
				DataSend = my_CtxProg->ListDiscoveryIq2Ph[0];
				my_CtxProg->ListDiscoveryIq2Ph.RemoveAt(0);
			}
			else
				usError = DEVIO_SYSTEM_ERROR;	
		}
		else
		{
			if(my_CtxProg->bCountPhIq3)
			{
				my_CtxProg->bCountPhIq3=false;
				my_CtxProg->bPhIq3=true;
			}
			if(my_CtxProg->bPhIq3)
			{
				if(my_CtxProg->ListDiscoveryIq3Ph.Count == 1)
				{
					my_CtxProg->bLastPhIq3 = true;
				}
				DataSend = my_CtxProg->ListDiscoveryIq3Ph[0];
				my_CtxProg->ListDiscoveryIq3Ph.RemoveAt(0);
				bTemporizeResponse = true;
			}
			else
				usError = DEVIO_SYSTEM_ERROR;
		}		
	}
	if(!usError)
	{
		DevIOScreenMsg(DEVIO_SCR_GREEN,
			"\nSITE(%s|%s)::IQ(%s)::ActEmetProgNext SEND :: %s",
				my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
				DataSend);
		bool bSend;
		Trend::TccSuite::TccServer::tcSendStatus theSendStatus;
		if(my_CtxProg->usIoCtrl == DEVIO_UNLOAD)
		{
			bool bTccRequestSenderDisable = false;
			try{
				bTccRequestSenderDisable = my_TccRequestsender->MeAsITccDisabled->prDisabled;
				if(bTccRequestSenderDisable)
					DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::my_TccRequestsender->MeAsITccDisabled->prDisabled = TRUE",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
			}
			catch( Exception^)
			{
				if(bTccRequestSenderDisable)
					DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::my_TccRequestsender = nullptr",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
				bTccRequestSenderDisable = true;
			}
			if(bTccRequestSenderDisable)
			{
				this->FreeTccRessource();
				if(this->StartTCC(false,currentIQ)==false)
				{
					DevIOScreenMsg(DEVIO_SCR_GREEN,
						"\nSITE(%s|%s)::IQ(%s)::ActEmetProgNext StartTCC fail",
							my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
					AckRequestWithState(my_ReqRealTime->pRequest,my_ReqRealTime->usRid,DEVIO_SYSTEM_ERROR);
					my_ReqRealTime->FreeRequest();
					my_ReqRealTime = nullptr;
					if(my_CtxProg != nullptr)
						my_CtxProg->Free();
					my_CtxProg = nullptr;
					iEvt = EVT_NOT_SEND_PROG;
					return iEvt;
				}
			}
			bSend = my_TccRequestsender->MeAsITccRequestSender->requestMessage(aProtocoleString->Substring(0,1),aProtocoleString->Substring(1,1),aProtocoleString->Substring(2,1),Trend::TccSuite::TccServer::tcMsgClass::ENQ,DataSend,currentIQ->my_Tua->Outstation->Address,currentIQ->my_Tua->Lan->Address, theSendStatus);
			my_CtxProg->MsgClass = Trend::TccSuite::TccServer::tcMsgClass::ENQ;
		}
		else
		{
			System::String ^EncodedPin;
			EncodedPin = Trend::TccSuite::TcSupportB::TpsGeneralTrendFunctions::TpsGetEncodedPin(currentIQ->my_Tua->Outstation->Pin);		
			System::String ^EncodedPinSendData;		
			if(!System::String::IsNullOrEmpty(EncodedPin))
			{
				EncodedPinSendData = EncodedPin->Insert(EncodedPin->Length,DataSend);
				DevIOScreenMsg(DEVIO_SCR_GREEN,
				"\nSITE(%s|%s)::IQ(%s)::ActEmetProgNext SEND (encoded):: %s",
				my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
				EncodedPinSendData);		
			}
			else
			{
				DevIOScreenMsg(DEVIO_SCR_RED,
				"\nSITE(%s|%s)::IQ(%s)::ActEmetProgNext code PIN (%s) not encoded",
					my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
					currentIQ->my_Tua->Outstation->Pin);
				EncodedPinSendData = DataSend;
			}
			bool bTccRequestSenderDisable = false;
			try{
				bTccRequestSenderDisable = my_TccRequestsender->MeAsITccDisabled->prDisabled;
				if(bTccRequestSenderDisable)
					DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::my_TccRequestsender->MeAsITccDisabled->prDisabled = TRUE",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
			}
			catch( Exception^)
			{
				if(bTccRequestSenderDisable)
					DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::my_TccRequestsender = nullptr",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
				bTccRequestSenderDisable = true;
			}
			if(bTccRequestSenderDisable)
			{
				this->FreeTccRessource();
				if(this->StartTCC(false,currentIQ)==false)
				{
					DevIOScreenMsg(DEVIO_SCR_GREEN,
						"\nSITE(%s|%s)::IQ(%s)::ActEmetProgNext StartTCC fail",
							my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
					AckRequestWithState(my_ReqRealTime->pRequest,my_ReqRealTime->usRid,DEVIO_SYSTEM_ERROR);
					my_ReqRealTime->FreeRequest();
					my_ReqRealTime = nullptr;
					if(my_CtxProg != nullptr)
						my_CtxProg->Free();
					my_CtxProg = nullptr;
					iEvt = EVT_NOT_SEND_PROG;
					return iEvt;
				}
			}
			bSend = my_TccRequestsender->MeAsITccRequestSender->requestMessage(aProtocoleString->Substring(0,1),aProtocoleString->Substring(1,1),aProtocoleString->Substring(2,1),MsgClassSend,EncodedPinSendData,currentIQ->my_Tua->Outstation->Address,currentIQ->my_Tua->Lan->Address, theSendStatus);
			my_CtxProg->MsgClass = MsgClassSend;
		}	
		if( bSend == 0)
		{
			//on aurra pas de reponse!
			DevIOScreenMsg(DEVIO_SCR_RED,
				"\nSITE(%s|%s)::IQ(%s)::ActEmetProgStart SEND ERROR",
				my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
			this->FreeTccRessource();
			this->StartTCC(false,currentIQ);
			AckRequestWithState(my_ReqRealTime->pRequest,my_ReqRealTime->usRid,DEVIO_SYSTEM_ERROR);		
			my_ReqRealTime->FreeRequest();
			my_ReqRealTime = nullptr;
			if(my_CtxProg != nullptr)
				my_CtxProg->Free();
			my_CtxProg = nullptr;
			iEvt = EVT_NOT_SEND_PROG;	
		}	
	}
	else
	{
		DevIOScreenMsg(DEVIO_SCR_RED,
				"\nSITE(%s|%s)::IQ(%s)::EncodeReqProg ENCODE ERROR(%d)",
				my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,usError);
		AckRequestWithState(my_ReqRealTime->pRequest,my_ReqRealTime->usRid,usError);	
		my_ReqRealTime->FreeRequest();
		my_ReqRealTime = nullptr;
		if(my_CtxProg != nullptr)
			my_CtxProg->Free();
		my_CtxProg = nullptr;
		iEvt = EVT_NOT_SEND_PROG;	
	}
	return iEvt;
}

int DevIOTrendSite::ActEmetAutoDiscoNext(void)
{
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::ActEmetAutoDiscoNext ",my_ChannelAddress,my_CallAddress);
	int iEvt = DEVIO_STATEMACHINE_OK;

	PDEVIO_SRV_EQUIPMENT_DISCOVERY pSrvdiscovery = (PDEVIO_SRV_EQUIPMENT_DISCOVERY) my_ReqRealTime->pRequest;
	DevIOTrendIQ ^currentIQ = getCurrentIQ(gcnew System::String((PSZ)pSrvdiscovery->aucEquipmentAddress));
	if(currentIQ == nullptr)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::ActEmetAutoDiscoNext currentIQ == nullptr",my_ChannelAddress,my_CallAddress);
		AckRequestWithState(my_ReqRealTime->pRequest,my_ReqRealTime->usRid,DEVIO_SYSTEM_ERROR);
		my_ReqRealTime->FreeRequest();
		my_ReqRealTime = nullptr;
		if(my_CtxDiscov != nullptr)
			my_CtxDiscov->Free();
		my_CtxDiscov = nullptr;
		iEvt = EVT_NOT_SEND_AUTO_DISCO;
		return iEvt;
	}


	System::String ^DataSend;
	USHORT usError;
	DataSend = EncodeReqAutoConf(currentIQ->my_bTypeIQ3,my_CtxDiscov,&usError);
	if((usError == DEVIO_OK)&&
		(DataSend != nullptr)	)
	{
		DevIOScreenMsg(DEVIO_SCR_GREEN,
			"\nSITE(%s|%s)::IQ(%s)::ActEmetAutoDiscoStart SEND:(%s)",
			my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
			DataSend);
		System::String ^aProtocoleString;
		CHAR aucProtoString[20];
		usProtoStringCount++;
		if(usProtoStringCount == 100)
			usProtoStringCount = 0;
		if(currentIQ->my_bTypeIQ3 == FALSE)
		{
			sprintf((PSZ)aucProtoString,"v%02d",usProtoStringCount); 
		}
		else
		{
			//pour avoir une date non numéroté et une seule  "T(M=.." au lieu de T1(M=.."
			if(DataSend[0] == L'T')
				sprintf((PSZ)aucProtoString,"v%02d",usProtoStringCount);
			else
				sprintf((PSZ)aucProtoString,"t%02d",usProtoStringCount);
		}		
		aProtocoleString  = gcnew String((PSZ)aucProtoString);
		Trend::TccSuite::TccServer::tcSendStatus theSendStatus;
		bool bTccRequestSenderDisable = false;
		try{
			bTccRequestSenderDisable = my_TccRequestsender->MeAsITccDisabled->prDisabled;
			if(bTccRequestSenderDisable)
				DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::my_TccRequestsender->MeAsITccDisabled->prDisabled = TRUE",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
		}
		catch( Exception^)
		{
			if(bTccRequestSenderDisable)
				DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::my_TccRequestsender = nullptr",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
			bTccRequestSenderDisable = true;
		}
		if(bTccRequestSenderDisable)
		{
			this->FreeTccRessource();
			if(this->StartTCC(false,currentIQ)==false)
			{
				DevIOScreenMsg(DEVIO_SCR_GREEN,
					"\nSITE(%s|%s)::IQ(%s)::ActEmetAutoDiscoNext StartTCC fail",
						my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
				AckRequestWithState(my_ReqRealTime->pRequest,my_ReqRealTime->usRid,DEVIO_SYSTEM_ERROR);
				my_ReqRealTime->FreeRequest();
				my_ReqRealTime = nullptr;
				if(my_CtxDiscov != nullptr)
					my_CtxDiscov->Free();
				my_CtxDiscov = nullptr;
				iEvt = EVT_NOT_SEND_AUTO_DISCO;	
				return iEvt;
			}
		}
		if(my_TccRequestsender->MeAsITccRequestSender->requestMessage(aProtocoleString->Substring(0,1),aProtocoleString->Substring(1,1),aProtocoleString->Substring(2,1),Trend::TccSuite::TccServer::tcMsgClass::ENQ,DataSend,currentIQ->my_Tua->Outstation->Address,currentIQ->my_Tua->Lan->Address, theSendStatus)==false)
		{
		//on aurra pas de reponse!
			DevIOScreenMsg(DEVIO_SCR_RED,
				"\nSITE(%s|%s)::IQ(%s)::ActEmetAutoDiscoNext SEND ERROR",
				my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
			this->FreeTccRessource();
			this->StartTCC(false,currentIQ);
			if(my_CtxDiscov->HandleEquipementDiscovery)
			{
				DevIOStopDiscovery(my_CtxDiscov->HandleEquipementDiscovery,DEVIO_SYSTEM_ERROR,0);
			}
			pSrvdiscovery->sHeader.sStatus.usEquipment = DEVIO_SYSTEM_ERROR;
			my_ReqRealTime->FreeRequest();
			my_ReqRealTime = nullptr;
			if(my_CtxDiscov != nullptr)
				my_CtxDiscov->Free();
			my_CtxDiscov = nullptr;
			iEvt = EVT_NOT_SEND_AUTO_DISCO;	
		}
	}
	else
	{
		DevIOScreenMsg(DEVIO_SCR_RED,
				"\nSITE(%s|%s)::IQ(%s)::EncodeReqAutoConf ENCODE ERROR(%d)",
				my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,usError);
		if(my_CtxDiscov->HandleEquipementDiscovery)
		{
			DevIOStopDiscovery(my_CtxDiscov->HandleEquipementDiscovery,DEVIO_BAD_PARAMETERS,0);
		}
		pSrvdiscovery->sHeader.sStatus.usEquipment = DEVIO_BAD_PARAMETERS;
		my_ReqRealTime->FreeRequest();
		my_ReqRealTime = nullptr;
		if(my_CtxDiscov != nullptr)
			my_CtxDiscov->Free();
		my_CtxDiscov = nullptr;
		iEvt = EVT_NOT_SEND_AUTO_DISCO;	
	}
	DataSend = nullptr;
	return iEvt;
};

int DevIOTrendSite::ActEmpiledAutoDiscoStart(void)
{
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::ActEmpiledAutoDiscoStart ",my_ChannelAddress,my_CallAddress);
	return DEVIO_STATEMACHINE_OK;
};

int DevIOTrendSite::ActEmpiledProgStart(void)
{
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::ActEmpiledProgStart ",my_ChannelAddress,my_CallAddress);
	return DEVIO_STATEMACHINE_OK;
};

bool FoundChp(cli::array<System::String^,1> ^ArrayChamps,int *piIndiceFound,System::String ^StrSearch)
{
	bool bFoundChp = FALSE;
	*piIndiceFound = -1; 
	int iCmp; 
	for(iCmp = 0;iCmp < ArrayChamps->Length;iCmp++)
	{
		if(ArrayChamps[iCmp]->Contains(StrSearch))
		{
			bFoundChp = TRUE;
			*piIndiceFound = iCmp;
			break;
		}		
	}
	return bFoundChp;
};

bool FoundChpsuivant(cli::array<System::String^,1> ^ArrayChamps,int *piIndiceFound,System::String ^StrSearch,bool bDeb=0)
{
	bool bFoundChp = FALSE;
	int iCmp;
	int iIndiceStart = *piIndiceFound;
	*piIndiceFound = -1;
	for(iCmp = iIndiceStart;iCmp < ArrayChamps->Length;iCmp++)
	{
		if(ArrayChamps[iCmp]->Contains(StrSearch)) 
		{
			if(!bDeb || ArrayChamps[iCmp]->IndexOf(StrSearch)==0)
			{
				int indexDollard = ArrayChamps[iCmp]->IndexOf(L'$');
				if(indexDollard < 0)
				{
					bFoundChp = TRUE;
					*piIndiceFound = iCmp;
					break;
				}
				else if(indexDollard >= 0 )
				{
					int indexStrSearch = ArrayChamps[iCmp]->IndexOf(StrSearch);
					if(indexStrSearch < indexDollard)
					{
						bFoundChp = TRUE;
						*piIndiceFound = iCmp;
						break;
					}
				}
			}
		}		
	}
	return bFoundChp;
};

void CreateDataBonus(DiscovContext ^ my_CtxDiscov)
{
	_DEVIO_BLOC sDevIOBloc;
	_DEVIO_DATA sDevioData;
	_DEVIO_FILE_DATA		sFile;
	_DEVIO_PSTRUCT	sDevIODBStruct;
	DEVIO_DISCOVERY_OBJECT_HANDLE hFileDiscoveryHandle;
	USHORT usNumberOfOthersParameters;
	DEVIO_DISCOVERY_OTHERS_PARAMETERS	*psOthersParameters;

	psOthersParameters = (DEVIO_DISCOVERY_OTHERS_PARAMETERS* )new char[sizeof(DEVIO_DISCOVERY_OTHERS_PARAMETERS)* (USHORT) DEVIO_ID_PARAMETER_MAX];

	memset( &sDevIOBloc, 0, sizeof(sDevIOBloc) );
	//sprintf((PSZ) sDevIOBloc.sHeader.aucName,"TIME_IQ");
	usNumberOfOthersParameters = 1;
	psOthersParameters[0].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
	psOthersParameters[0].pszValue = (PSZ) new char[(strlen("TIME_IQ"))+1];
	if(psOthersParameters[0].pszValue)
		sprintf((PSZ) psOthersParameters[0].pszValue,"TIME_IQ");
	sprintf((PSZ) sDevIOBloc.sHeaderIO.aucAddress ,"T(H,N,D,M,Y)");
	sDevIOBloc.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	sprintf((PSZ) sDevIOBloc.sHeaderIO.aucParameters ,"-SINGLEWRITE");
	sDevIOBloc.usNumberOfObjects = 5;
	sDevIOBloc.sHeaderIO.ulPeriodicity = DEFAULT_PERIODICITY;
	DEVIO_DISCOVERY_OBJECT_HANDLE	HandleBlocDiscovery;
	DEVIO_DISCOVERY_OBJECT_HANDLE   HandleDataDiscovery;
	sDevIODBStruct.psBloc = &sDevIOBloc;		
	DevIOStartDiscovery(	my_CtxDiscov->HandleEquipementDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
								DEVIO_BLOC,		//	
								sDevIODBStruct, // 
								usNumberOfOthersParameters,			// autres paramètres découverts Version
								psOthersParameters, // tableaux des paramètres découverts
								&HandleBlocDiscovery,DEVIO_NO_FLAG);	
	delete psOthersParameters[0].pszValue;

	USHORT usCmp;
	for(usCmp = 0;usCmp <5;usCmp++)
	{
		char chChps[5] = {'H','N','D','M','Y'};
		array<System::String^,1> ^strings = {"HOURS","MINUTES","DAY","MONTH","YEAR"};
		memset( &sDevioData, 0, sizeof(sDevioData) );
		//sprintf((PSZ) sDevioData.sHeader.aucName,"%s",strings[usCmp]);
		usNumberOfOthersParameters = 1;
		psOthersParameters[0].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
		psOthersParameters[0].pszValue = (PSZ) new char[(strings[usCmp]->Length+1)];
		if(psOthersParameters[0].pszValue)
			sprintf((PSZ) psOthersParameters[0].pszValue,"%s",strings[usCmp]);
		sprintf((PSZ) sDevioData.sHeaderIO.aucAddress ,"T(%c)",chChps[usCmp]);
		sDevioData.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
		sDevIODBStruct.psData = &sDevioData;
		DevIOStartDiscovery(HandleBlocDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
									(e_DEVIO_Objects) DEVIO_DATA_INT,		//	
									sDevIODBStruct, // 
									usNumberOfOthersParameters,			// autres paramètres découverts Version
									psOthersParameters, // tableaux des paramètres découverts
									&HandleDataDiscovery,DEVIO_NO_FLAG);	
		DevIOStopDiscovery(HandleDataDiscovery,DEVIO_OK,0);
		delete psOthersParameters[0].pszValue;

	}
	DevIOStopDiscovery(HandleBlocDiscovery,DEVIO_OK,0);
	delete psOthersParameters;

	memset( &sDevioData, 0, sizeof(sDevioData) );
	sprintf((PSZ) sDevioData.sHeader.aucName,"SYNCHROTIME");
	sprintf((PSZ) sDevioData.sHeaderIO.aucAddress ,"SYNCHROTIME");
	sDevioData.sHeaderIO.usIOType = DEVIO_OUTPUT;
	sDevIODBStruct.psData = &sDevioData;
	DevIOStartDiscovery(my_CtxDiscov->HandleEquipementDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
									(e_DEVIO_Objects) DEVIO_DATA_BOOL,		//	
									sDevIODBStruct, // 
									0,			// autres paramètres découverts Version
									NULL, // tableaux des paramètres découverts
									&HandleDataDiscovery,DEVIO_NO_FLAG);	
	DevIOStopDiscovery(HandleDataDiscovery,DEVIO_OK,0);
	// on crée le fichier associé aux programmes horaires
	memset( &sFile, 0, sizeof(sFile) );
	strcpy((PSZ)sFile.sHeader.aucName,"Planning");
	strcpy((PSZ)sFile.sHeaderIO.aucAddress,"Planning");
	sFile.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	sDevIODBStruct.psFile = &sFile;
	DevIOStartDiscovery(
						my_CtxDiscov->HandleEquipementDiscovery, // handle retourné par un appel précédent à DevIOStartDiscovery
									// ou adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
						DEVIO_DATA_FILE, // Type de l'entité découverte : DEVIO_EQUIPMENT à DEVIO_DATA_FILE	
						sDevIODBStruct,		// structure DB Devio renseignés pour les champs découverts..		usNumberOfOthersParameters, // Nombre de paramètres "suplémentaires", non DevIO
						0,
						NULL,		// tableaux des paramètres "suplémentaires", non DeIO
						&(hFileDiscoveryHandle) ,DEVIO_NO_FLAG);	
	DevIOStopDiscovery(hFileDiscoveryHandle,DEVIO_OK,0);	
}

bool DiscovHisto(PUSHORT pusObjectType,System::String ^DataDiscov,_PDEVIO_DATA *ppsDevioData,s_DEVIO_HISTORICAL_DATA *psDevioHisto,_DEVIO_HISTORICAL_LINK *psDevIOHistoricalLink,DiscovContext ^ my_CtxDiscov,bool useProtocoleV2,PUSHORT pusNumberOfOthersParameters,
								  PDEVIO_DISCOVERY_OTHERS_PARAMETERS	*ppsOthersParameters,PULONG pulInfoFLag)
{
	bool bHisto = FALSE;
	array<Char>^ChampsSep = {'(',',',')'};
	cli::array<System::String^,1> ^ArrayChamps = DataDiscov->Split(ChampsSep,StringSplitOptions::RemoveEmptyEntries);
	*pusNumberOfOthersParameters = 0;
	*ppsDevioData = NULL;
	*ppsOthersParameters = NULL;
	memset(psDevioHisto,0,sizeof(*psDevioHisto));
	memset(psDevIOHistoricalLink,0,sizeof(*psDevIOHistoricalLink));
	if(ArrayChamps->Length >= 3 )
	{
		INT indiceSensor;
		INT indicePeriod;
		if(	(FoundChp(ArrayChamps,&indiceSensor,L"Sc="))	&&
			(FoundChp(ArrayChamps,&indicePeriod,L"P="))		)
		{
			sprintf((PSZ)psDevioHisto->sHeader.aucName,"%s",ArrayChamps[0]);
			System::String ^Period = ArrayChamps[indicePeriod]->Remove(0,2);
			int iPeriod;
			try
			{
				iPeriod = Convert::ToInt32(Period);
			}
			catch( Exception^ )
			{
				iPeriod = -1;
			}
			int iPeriodSeconde = 0;
			switch(iPeriod)
			{
				case 0:
					//1 Heure
					iPeriodSeconde = 3600;
				break;
				case 1:
					//15 minutes
					iPeriodSeconde = 900;
				break;
				case 2:
					//24 heures
					iPeriodSeconde = 86400;
				break;
				case 3:
					//1 minute
					iPeriodSeconde = 60;
				break;
				case 4:
					//5 minutes
					iPeriodSeconde = 300;
				break;
				case 5:
					//10 minutes
					iPeriodSeconde = 600;
				break;
				case 6:
					//20 minutes
					iPeriodSeconde = 1200;
				break;
				case 7:
					//30 minutes
					iPeriodSeconde = 1800;
				break;
				case 8:
					//6 heures
					iPeriodSeconde = 21600;
				break;
				case 9:
					//6 heures
					iPeriodSeconde = 1;
				break;
				default:
					//maybe none
					iPeriodSeconde = 0;
				break;
			};	
			if(useProtocoleV2)
			{	
				//nouveau protocole; on utilise le numéro de plot!
				sprintf((PSZ)psDevioHisto->sHeaderIO.aucAddress,"%s,%d",(PSZ)psDevioHisto->sHeader.aucName,iPeriodSeconde);
				//historique 
				System::String ^dataLink = ArrayChamps[indiceSensor]->Remove(0,3);
				if(dataLink->Contains(L"[") && dataLink->Contains(L"]") && (dataLink->Length >= 5 ))
				{
					System::String ^dataLinkNumber = dataLink->Remove(0,2);
					dataLinkNumber = dataLinkNumber->Remove((dataLinkNumber->IndexOf(L']')-1));
					int iNumber;
					try
					{
						iNumber = Convert::ToInt32(dataLinkNumber);
					}
					catch( Exception^ )
					{
						iNumber = 0;
					}
					if(iNumber)
					{
						psDevIOHistoricalLink->bLongName = FALSE;
						if( (dataLink[(dataLink->IndexOf(L'[')+1)] == L'S')&&
							(dataLink[(dataLink->IndexOf(L']')-1)] == L'V')	)
						{	 
							
							sprintf((PSZ)psDevIOHistoricalLink->aucDataAddress,"S%d(V)",iNumber);
							sprintf((PSZ)psDevIOHistoricalLink->aucLinkAddress,"S%d(V)",iNumber);
							for(int iCmp = 0;iCmp < my_CtxDiscov->SensorsDiscov.Count;iCmp++)
							{
								_DEVIO_DATA *pData = my_CtxDiscov->SensorsDiscov[iCmp]->psDevioData;
								if(strcmp((PSZ)pData->sHeaderIO.aucAddress,(PSZ) psDevIOHistoricalLink->aucDataAddress)==0)
								{
									//strcpy((PSZ)psDevIOHistoricalLink->aucName,(PSZ)pData->sHeader.aucName);
									*pusNumberOfOthersParameters = my_CtxDiscov->SensorsDiscov[iCmp]->usNumberOfOthersParameters;
									*ppsOthersParameters = my_CtxDiscov->SensorsDiscov[iCmp]->psOthersParameters;
									*pulInfoFLag = my_CtxDiscov->SensorsDiscov[iCmp]->ulInfoFlags;
									*pusObjectType = my_CtxDiscov->SensorsDiscov[iCmp]->usDataType;
									if(DevIOTrendInterface::global()->bIHDC)
									{
										*pulInfoFLag += DEVIO_FLAG_HISTORICAL;
										*ppsDevioData = new _DEVIO_DATA();
										memcpy(*ppsDevioData,my_CtxDiscov->SensorsDiscov[iCmp]->psDevioData,sizeof(_DEVIO_DATA));
										strcat((PSZ) (*ppsDevioData)->sHeaderIO.aucAddress,"_H");
										strcat((PSZ) psDevIOHistoricalLink->aucDataAddress,"_H");
										strcat((PSZ) psDevIOHistoricalLink->aucLinkAddress,"_H");
										(*ppsDevioData)->sHeaderIO.usIOType = DEVIO_INPUT;
										(*ppsDevioData)->sHeaderIO.ulPeriodicity = 0;
									}
									if((my_CtxDiscov->SensorsDiscov.Count > 1)&&(!DevIOTrendInterface::global()->bIHDC))
										sprintf((PSZ)psDevIOHistoricalLink->aucBlocAddress,"S(V,S)");
									bHisto = TRUE;
									break;
								}
							}
						}
						else if(	(dataLink[(dataLink->IndexOf(L'[')+1)] == L'K')&&
									((dataLink[(dataLink->IndexOf(L']')-1)] == L'V')||
									 (dataLink[(dataLink->IndexOf(L']')-1)] == L'D')	))
						{
							
							sprintf((PSZ)psDevIOHistoricalLink->aucDataAddress,"K%d(V)",iNumber);
							sprintf((PSZ)psDevIOHistoricalLink->aucLinkAddress,"K%d(V)",iNumber);
							for(int iCmp = 0;iCmp < my_CtxDiscov->KnobsDiscov.Count;iCmp++)
							{
								_DEVIO_DATA *pData = my_CtxDiscov->KnobsDiscov[iCmp]->psDevioData;
								if(strcmp((PSZ)pData->sHeaderIO.aucAddress,(PSZ) psDevIOHistoricalLink->aucDataAddress)==0)
								{
									//strcpy((PSZ)psDevIOHistoricalLink->aucName,(PSZ)pData->sHeader.aucName);
									*pusNumberOfOthersParameters = my_CtxDiscov->KnobsDiscov[iCmp]->usNumberOfOthersParameters;
									*ppsOthersParameters = my_CtxDiscov->KnobsDiscov[iCmp]->psOthersParameters;
									*pulInfoFLag = my_CtxDiscov->KnobsDiscov[iCmp]->ulInfoFlags;
									*pusObjectType = my_CtxDiscov->KnobsDiscov[iCmp]->usDataType;
									if(DevIOTrendInterface::global()->bIHDC)
									{
										*pulInfoFLag += DEVIO_FLAG_HISTORICAL;
										*ppsDevioData = new _DEVIO_DATA();
										memcpy(*ppsDevioData,my_CtxDiscov->KnobsDiscov[iCmp]->psDevioData,sizeof(_DEVIO_DATA));
										strcat((PSZ) (*ppsDevioData)->sHeaderIO.aucAddress,"_H");
										strcat((PSZ) psDevIOHistoricalLink->aucDataAddress,"_H");
										strcat((PSZ) psDevIOHistoricalLink->aucLinkAddress,"_H");
										(*ppsDevioData)->sHeaderIO.usIOType = DEVIO_INPUT;
										(*ppsDevioData)->sHeaderIO.ulPeriodicity = 0;
									}
									if((my_CtxDiscov->KnobsDiscov.Count > 1)&&(!DevIOTrendInterface::global()->bIHDC))
										sprintf((PSZ)psDevIOHistoricalLink->aucBlocAddress,"K(V)");						
									bHisto = TRUE;
									break;
								}
							}
						}
						else if(	(dataLink[(dataLink->IndexOf(L'[')+1)] == L'W')&&
									(dataLink[(dataLink->IndexOf(L']')-1)] == L'S')	)
						{
							
							sprintf((PSZ)psDevIOHistoricalLink->aucDataAddress,"W%d(S)",iNumber);
							sprintf((PSZ)psDevIOHistoricalLink->aucLinkAddress,"W%d(S)",iNumber);
							for(int iCmp = 0;iCmp < my_CtxDiscov->SwitchsDiscov.Count;iCmp++)
							{
								_DEVIO_DATA *pData = my_CtxDiscov->SwitchsDiscov[iCmp]->psDevioData;
								if(strcmp((PSZ)pData->sHeaderIO.aucAddress,(PSZ) psDevIOHistoricalLink->aucDataAddress)==0)
								{
									//strcpy((PSZ)psDevIOHistoricalLink->aucName,(PSZ)pData->sHeader.aucName);
									*pusNumberOfOthersParameters = my_CtxDiscov->SwitchsDiscov[iCmp]->usNumberOfOthersParameters;
									*ppsOthersParameters = my_CtxDiscov->SwitchsDiscov[iCmp]->psOthersParameters;
									*pulInfoFLag = my_CtxDiscov->SwitchsDiscov[iCmp]->ulInfoFlags;
									*pusObjectType = my_CtxDiscov->SwitchsDiscov[iCmp]->usDataType;
									if(DevIOTrendInterface::global()->bIHDC)
									{
										*pulInfoFLag += DEVIO_FLAG_HISTORICAL;
										*ppsDevioData = new _DEVIO_DATA();
										memcpy(*ppsDevioData,my_CtxDiscov->SwitchsDiscov[iCmp]->psDevioData,sizeof(_DEVIO_DATA));
										strcat((PSZ) (*ppsDevioData)->sHeaderIO.aucAddress,"_H");
										strcat((PSZ) psDevIOHistoricalLink->aucDataAddress,"_H");
										strcat((PSZ) psDevIOHistoricalLink->aucLinkAddress,"_H");
										(*ppsDevioData)->sHeaderIO.usIOType = DEVIO_INPUT;
										(*ppsDevioData)->sHeaderIO.ulPeriodicity = 0;
									}
									if((my_CtxDiscov->SwitchsDiscov.Count > 1)&&(!DevIOTrendInterface::global()->bIHDC))
										sprintf((PSZ)psDevIOHistoricalLink->aucBlocAddress,"W(S)");						
									bHisto = TRUE;
									break;
								}
							}
						}
						else if(	(dataLink[(dataLink->IndexOf(L'[')+1)] == L'I')&&
									(dataLink[(dataLink->IndexOf(L']')-1)] == L'S')	)
						{
							
							sprintf((PSZ)psDevIOHistoricalLink->aucDataAddress,"I%d(S)",iNumber);
							sprintf((PSZ)psDevIOHistoricalLink->aucLinkAddress,"I%d(S)",iNumber);
							for(int iCmp = 0;iCmp < my_CtxDiscov->InputsDiscov.Count;iCmp++)
							{
								_DEVIO_DATA *pData = my_CtxDiscov->InputsDiscov[iCmp]->psDevioData;
								if(strcmp((PSZ)pData->sHeaderIO.aucAddress,(PSZ) psDevIOHistoricalLink->aucDataAddress)==0)
								{
									//strcpy((PSZ)psDevIOHistoricalLink->aucName,(PSZ)pData->sHeader.aucName);
									*pusNumberOfOthersParameters = my_CtxDiscov->InputsDiscov[iCmp]->usNumberOfOthersParameters;
									*ppsOthersParameters = my_CtxDiscov->InputsDiscov[iCmp]->psOthersParameters;
									*pulInfoFLag = my_CtxDiscov->InputsDiscov[iCmp]->ulInfoFlags;
									*pusObjectType = my_CtxDiscov->InputsDiscov[iCmp]->usDataType;
									if(DevIOTrendInterface::global()->bIHDC)
									{
										*pulInfoFLag += DEVIO_FLAG_HISTORICAL;
										*ppsDevioData = new _DEVIO_DATA();
										memcpy(*ppsDevioData,my_CtxDiscov->InputsDiscov[iCmp]->psDevioData,sizeof(_DEVIO_DATA));
										strcat((PSZ) (*ppsDevioData)->sHeaderIO.aucAddress,"_H");
										strcat((PSZ) psDevIOHistoricalLink->aucDataAddress,"_H");
										strcat((PSZ) psDevIOHistoricalLink->aucLinkAddress,"_H");
										(*ppsDevioData)->sHeaderIO.usIOType = DEVIO_INPUT;
										(*ppsDevioData)->sHeaderIO.ulPeriodicity = 0;
									}
									if((my_CtxDiscov->InputsDiscov.Count > 1)&&(!DevIOTrendInterface::global()->bIHDC))
										sprintf((PSZ)psDevIOHistoricalLink->aucBlocAddress,"I(S)");						
									bHisto = TRUE;
									break;
								}
							}
						}
						else if(	(dataLink[(dataLink->IndexOf(L'[')+1)] == L'D')&&
									((dataLink[(dataLink->IndexOf(L']')-1)] == L'l')||
									(dataLink[(dataLink->IndexOf(L']')-1)] == L'V') ))
						{
							sprintf((PSZ)psDevIOHistoricalLink->aucDataAddress,"D%d(V)",iNumber);
							sprintf((PSZ)psDevIOHistoricalLink->aucLinkAddress,"D%d(V)",iNumber);
							for(int iCmp = 0;iCmp < my_CtxDiscov->DriversDiscov.Count;iCmp++)
							{
								_DEVIO_DATA *pData = my_CtxDiscov->DriversDiscov[iCmp]->psDevioData;
								if(strcmp((PSZ)pData->sHeaderIO.aucAddress,(PSZ) psDevIOHistoricalLink->aucDataAddress)==0)
								{
									//strcpy((PSZ)psDevIOHistoricalLink->aucName,(PSZ)pData->sHeader.aucName);
									*pusNumberOfOthersParameters = my_CtxDiscov->DriversDiscov[iCmp]->usNumberOfOthersParameters;
									*ppsOthersParameters = my_CtxDiscov->DriversDiscov[iCmp]->psOthersParameters;
									*pulInfoFLag = my_CtxDiscov->DriversDiscov[iCmp]->ulInfoFlags;
									*pusObjectType = my_CtxDiscov->DriversDiscov[iCmp]->usDataType;
									if(DevIOTrendInterface::global()->bIHDC)
									{
										*pulInfoFLag += DEVIO_FLAG_HISTORICAL;
										*ppsDevioData = new _DEVIO_DATA();
										memcpy(*ppsDevioData,my_CtxDiscov->DriversDiscov[iCmp]->psDevioData,sizeof(_DEVIO_DATA));
										strcat((PSZ) (*ppsDevioData)->sHeaderIO.aucAddress,"_H");
										strcat((PSZ) psDevIOHistoricalLink->aucDataAddress,"_H");
										strcat((PSZ) psDevIOHistoricalLink->aucLinkAddress,"_H");
										(*ppsDevioData)->sHeaderIO.usIOType = DEVIO_INPUT;
										(*ppsDevioData)->sHeaderIO.ulPeriodicity = 0;
									}
									if((my_CtxDiscov->DriversDiscov.Count > 1)&&(!DevIOTrendInterface::global()->bIHDC))
										sprintf((PSZ)psDevIOHistoricalLink->aucBlocAddress,"D(l,V)");						
									bHisto = TRUE;
									break;
								}
							}
						}
					}
				}						
			}
			else
			{
				//historique périodique de Sensor
				System::String ^Sensor2 = ArrayChamps[indiceSensor]->Remove(0,3);
				array<Char>^ChampsSep = {'[',']','S','V'};
				System::String ^Sensor = Sensor2->Trim(ChampsSep);
				psDevIOHistoricalLink->bLongName = FALSE;
				sprintf((PSZ)psDevioHisto->sHeaderIO.aucAddress,"LOG,%s,%d",Sensor,iPeriodSeconde);
				
				sprintf((PSZ)psDevIOHistoricalLink->aucDataAddress,"S%s(V)",Sensor);
				sprintf((PSZ)psDevIOHistoricalLink->aucLinkAddress,"S%s(V)",Sensor);

				for(int iCmp = 0;iCmp < my_CtxDiscov->SensorsDiscov.Count;iCmp++)
				{
					_DEVIO_DATA *pData = my_CtxDiscov->SensorsDiscov[iCmp]->psDevioData;
					if(strcmp((PSZ)pData->sHeaderIO.aucAddress,(PSZ) psDevIOHistoricalLink->aucDataAddress)==0)
					{
						*pusNumberOfOthersParameters = my_CtxDiscov->SensorsDiscov[iCmp]->usNumberOfOthersParameters;
						*ppsOthersParameters = my_CtxDiscov->SensorsDiscov[iCmp]->psOthersParameters;
						*pulInfoFLag = my_CtxDiscov->SensorsDiscov[iCmp]->ulInfoFlags;
						*pusObjectType = my_CtxDiscov->SensorsDiscov[iCmp]->usDataType;
						if(DevIOTrendInterface::global()->bIHDC)
						{
							*pulInfoFLag += DEVIO_FLAG_HISTORICAL;
							*ppsDevioData = new _DEVIO_DATA();
							memcpy(*ppsDevioData,my_CtxDiscov->SensorsDiscov[iCmp]->psDevioData,sizeof(_DEVIO_DATA));
							strcat((PSZ) (*ppsDevioData)->sHeaderIO.aucAddress,"_H");
							strcat((PSZ) psDevIOHistoricalLink->aucDataAddress,"_H");
							strcat((PSZ) psDevIOHistoricalLink->aucLinkAddress,"_H");
							(*ppsDevioData)->sHeaderIO.usIOType = DEVIO_INPUT;
							(*ppsDevioData)->sHeaderIO.ulPeriodicity = 0;
						}
						//strcpy((PSZ)psDevIOHistoricalLink->aucName,(PSZ)pData->sHeader.aucName);
						if((my_CtxDiscov->SensorsDiscov.Count > 1)&&(!DevIOTrendInterface::global()->bIHDC))
							sprintf((PSZ)psDevIOHistoricalLink->aucBlocAddress,"S(V,S)");					
						bHisto = TRUE;
						break;
					}
				}			
			}	
		}
		else  if(	(FoundChp(ArrayChamps,&indiceSensor,L"S="))	&&
			(FoundChp(ArrayChamps,&indicePeriod,L"P="))		)
		{
			//historique périodique de Sensor
			sprintf((PSZ)psDevioHisto->sHeader.aucName,"%s",ArrayChamps[0]);
			System::String ^Sensor = ArrayChamps[indiceSensor]->Remove(0,2);
			System::String ^Period = ArrayChamps[indicePeriod]->Remove(0,2);
			int iPeriod;
			try
			{
				iPeriod = Convert::ToInt32(Period);
			}
			catch( Exception^ )
			{
				iPeriod = -1;
			}
			int iPeriodSeconde = 0;
			switch(iPeriod)
			{
				case 0:
					//1 Heure
					iPeriodSeconde = 3600;
				break;
				case 1:
					//15 minutes
					iPeriodSeconde = 900;
				break;
				case 2:
					//24 heures
					iPeriodSeconde = 86400;
				break;
				case 3:
					//1 minute
					iPeriodSeconde = 60;
				break;
				case 4:
					//5 minutes
					iPeriodSeconde = 300;
				break;
				case 5:
					//10 minutes
					iPeriodSeconde = 600;
				break;
				case 6:
					//20 minutes
					iPeriodSeconde = 1200;
				break;
				case 7:
					//30 minutes
					iPeriodSeconde = 1800;
				break;
				case 8:
					//6 heures
					iPeriodSeconde = 21600;
				break;
				case 9:
					//6 heures
					iPeriodSeconde = 1;
				break;
				default:
					//maybe none
					iPeriodSeconde = 0;
				break;
		
			};
			psDevIOHistoricalLink->bLongName = FALSE;
			sprintf((PSZ)psDevioHisto->sHeaderIO.aucAddress,"LOG,%s,%d",Sensor,iPeriodSeconde);
			
			sprintf((PSZ)psDevIOHistoricalLink->aucDataAddress,"S%s(V)",Sensor);
			sprintf((PSZ)psDevIOHistoricalLink->aucLinkAddress,"S%s(V)",Sensor);

			for(int iCmp = 0;iCmp < my_CtxDiscov->SensorsDiscov.Count;iCmp++)
			{
				_DEVIO_DATA *pData = my_CtxDiscov->SensorsDiscov[iCmp]->psDevioData;
				if(strcmp((PSZ)pData->sHeaderIO.aucAddress,(PSZ) psDevIOHistoricalLink->aucDataAddress)==0)
				{
					//strcpy((PSZ)psDevIOHistoricalLink->aucName,(PSZ)pData->sHeader.aucName);
					*pusNumberOfOthersParameters = my_CtxDiscov->SensorsDiscov[iCmp]->usNumberOfOthersParameters;
					*ppsOthersParameters = my_CtxDiscov->SensorsDiscov[iCmp]->psOthersParameters;
					*pulInfoFLag = my_CtxDiscov->SensorsDiscov[iCmp]->ulInfoFlags;
					*pusObjectType = my_CtxDiscov->SensorsDiscov[iCmp]->usDataType;
					if(DevIOTrendInterface::global()->bIHDC)
					{
						*pulInfoFLag += DEVIO_FLAG_HISTORICAL;
						*ppsDevioData = new _DEVIO_DATA();
						memcpy(*ppsDevioData,my_CtxDiscov->SensorsDiscov[iCmp]->psDevioData,sizeof(_DEVIO_DATA));
						strcat((PSZ) (*ppsDevioData)->sHeaderIO.aucAddress,"_H");
						strcat((PSZ) psDevIOHistoricalLink->aucDataAddress,"_H");
						strcat((PSZ) psDevIOHistoricalLink->aucLinkAddress,"_H");
						(*ppsDevioData)->sHeaderIO.usIOType = DEVIO_INPUT;
						(*ppsDevioData)->sHeaderIO.ulPeriodicity = 0;
					}
					if((my_CtxDiscov->SensorsDiscov.Count > 1)&&(!DevIOTrendInterface::global()->bIHDC))
						sprintf((PSZ)psDevIOHistoricalLink->aucBlocAddress,"S/?*(V,S)");					
					bHisto = TRUE;
					break;
				}
			}				
		}
	}
	return bHisto;
}

bool DiscovBlocAlarm(System::String ^DataReceived,
					_DEVIO_BLOC *psDevIOBloc,BOOL bIQ3)
{
	bool bRet = FALSE;
	memset(psDevIOBloc,0,sizeof(_DEVIO_BLOC));
	array<Char>^ChampsSep = {'(',',',')'};
	cli::array<System::String^,1> ^ArrayChamps = DataReceived->Split(ChampsSep,StringSplitOptions::RemoveEmptyEntries);
	//on cherche les alarmes 
	if(ArrayChamps->Length >= 2 )
	{
		System::String ^strPrefixAddress = ArrayChamps[0];
		if(strPrefixAddress[0] == L'D')
		{			
			sprintf((PSZ) psDevIOBloc->sHeader.aucName,"AL_Drivers");
			if(bIQ3)
				sprintf((PSZ) psDevIOBloc->sHeaderIO.aucAddress ,"D(m1(S),r1(S))");										
			else
				sprintf((PSZ) psDevIOBloc->sHeaderIO.aucAddress ,"D/?*(M0,M1,M2,M3)");
			psDevIOBloc->sHeaderIO.usIOType = DEVIO_INPUT;
			bRet = TRUE;
		}
		else if(strPrefixAddress[0] == L'S')
		{
			sprintf((PSZ) psDevIOBloc->sHeader.aucName,"AL_Sensors");
			if(bIQ3)
				sprintf((PSZ) psDevIOBloc->sHeaderIO.aucAddress ,"S(M0,M1,M2,M3)");
			else
				sprintf((PSZ) psDevIOBloc->sHeaderIO.aucAddress ,"S/?*(M0,M1,M2,M3)");
			psDevIOBloc->sHeaderIO.usIOType = DEVIO_INPUT;
			bRet = TRUE;
		}
		else if(strPrefixAddress[0] == L'L')
		{
			sprintf((PSZ) psDevIOBloc->sHeader.aucName,"AL_Loops");
			if(bIQ3)
				sprintf((PSZ) psDevIOBloc->sHeaderIO.aucAddress ,"L(M0,M1)");
			else
				sprintf((PSZ) psDevIOBloc->sHeaderIO.aucAddress ,"L/?*(M0,M1)");
			psDevIOBloc->sHeaderIO.usIOType = DEVIO_INPUT;
			bRet = TRUE;
		}
		else
		{
			bRet = FALSE;
		}
	}
	else
	{
		bRet = FALSE;
	}
	if(bRet)
	{
		if(bIQ3 == FALSE)
		{
			bRet = FALSE;
			int iIndiceCurrent;
			for(iIndiceCurrent = 0;iIndiceCurrent < ArrayChamps->Length;iIndiceCurrent++)
			{
				if(psDevIOBloc->sHeaderIO.aucAddress[0]=='S')
				{
					if(ArrayChamps[iIndiceCurrent]->Contains("N="))
					{
						int indexstringStart = ArrayChamps[iIndiceCurrent]->IndexOf(L'=');			
						System::String ^strDesc = ArrayChamps[iIndiceCurrent]->Substring(indexstringStart+1);
						if(strDesc->Length >= 1)
						{
							int iCmp;
							for(iCmp = 0; iCmp < strDesc->Length;iCmp++)
							{
								if(strDesc[iCmp] == L'I')
								{	
									psDevIOBloc->sHeaderIO.ulPeriodicity = DEFAULT_PERIODICITY;
									psDevIOBloc->usNumberOfObjects++;
									bRet = TRUE;
								}
							}		
						}
					}
				}
				else if(psDevIOBloc->sHeaderIO.aucAddress[0]=='D')
				{
					if(ArrayChamps[iIndiceCurrent]->Contains("E="))
					{
						int indexstringStart = ArrayChamps[iIndiceCurrent]->IndexOf(L'=');			
						System::String ^strDesc = ArrayChamps[iIndiceCurrent]->Substring(indexstringStart+1);
						if(strDesc->Length >= 1)
						{
							int iCmp;
							for(iCmp = 0; iCmp < strDesc->Length;iCmp++)
							{
								if(strDesc[iCmp] == L'I')
								{	
									psDevIOBloc->sHeaderIO.ulPeriodicity = DEFAULT_PERIODICITY;
									psDevIOBloc->usNumberOfObjects++;
									bRet = TRUE;
								}
							}		
						}
					}
				}
				else if(psDevIOBloc->sHeaderIO.aucAddress[0]=='L')
				{
					if(ArrayChamps[iIndiceCurrent]->Contains("N="))
					{
						int indexstringStart = ArrayChamps[iIndiceCurrent]->IndexOf(L'=');			
						System::String ^strDesc = ArrayChamps[iIndiceCurrent]->Substring(indexstringStart+1);
						if(strDesc->Length >= 1)
						{
							int iCmp;
							for(iCmp = 0; iCmp < strDesc->Length;iCmp++)
							{
								if(strDesc[iCmp] == L'I')
								{	
									psDevIOBloc->sHeaderIO.ulPeriodicity = DEFAULT_PERIODICITY;
									psDevIOBloc->usNumberOfObjects++;
									bRet = TRUE;
								}
							}		
						}
					}
				}			
			}		
		}
		else
		{
			bRet = FALSE;
			int iIndiceCurrent;
			for(iIndiceCurrent = 0;iIndiceCurrent < ArrayChamps->Length;iIndiceCurrent++)
			{
				if(psDevIOBloc->sHeaderIO.aucAddress[0]=='S')
				{
					if(	(ArrayChamps[iIndiceCurrent]->Contains("r1{"))&&
						(ArrayChamps[iIndiceCurrent]->Contains("E=I"))	)
					{
						psDevIOBloc->sHeaderIO.ulPeriodicity = DEFAULT_PERIODICITY;
						psDevIOBloc->usNumberOfObjects++;
						bRet = TRUE;
					}
					else if(	(ArrayChamps[iIndiceCurrent]->Contains("o1{"))&&
								(ArrayChamps[iIndiceCurrent]->Contains("E=I"))	)
					{
						psDevIOBloc->sHeaderIO.ulPeriodicity = DEFAULT_PERIODICITY;
						psDevIOBloc->usNumberOfObjects++;
						bRet = TRUE;
					}
					else if(	(ArrayChamps[iIndiceCurrent]->Contains("l1{"))&&
								(ArrayChamps[iIndiceCurrent]->Contains("E=I"))	)
					{
						psDevIOBloc->sHeaderIO.ulPeriodicity = DEFAULT_PERIODICITY;
						psDevIOBloc->usNumberOfObjects++;
						bRet = TRUE;
					}
					else if(	(ArrayChamps[iIndiceCurrent]->Contains("h1{"))&&
								(ArrayChamps[iIndiceCurrent]->Contains("E=I"))	)
					{
						psDevIOBloc->sHeaderIO.ulPeriodicity = DEFAULT_PERIODICITY;
						psDevIOBloc->usNumberOfObjects++;
						bRet = TRUE;
					}
				}
				else if(psDevIOBloc->sHeaderIO.aucAddress[0]=='D')
				{
					if(	(ArrayChamps[iIndiceCurrent]->Contains("r1{"))&&
						(ArrayChamps[iIndiceCurrent]->Contains("E=I"))	)
					{
						psDevIOBloc->sHeaderIO.ulPeriodicity = DEFAULT_PERIODICITY;
						psDevIOBloc->usNumberOfObjects++;
						bRet = TRUE;
					}
					else if(	(ArrayChamps[iIndiceCurrent]->Contains("m1{"))&&
								(ArrayChamps[iIndiceCurrent]->Contains("E=I"))	)
					{
						psDevIOBloc->sHeaderIO.ulPeriodicity = DEFAULT_PERIODICITY;
						psDevIOBloc->usNumberOfObjects++;
						bRet = TRUE;
					}
				}
				else if(psDevIOBloc->sHeaderIO.aucAddress[0]=='L')
				{
					if(	(ArrayChamps[iIndiceCurrent]->Contains("f1{"))&&
						(ArrayChamps[iIndiceCurrent]->Contains("E=I"))	)
					{
						psDevIOBloc->sHeaderIO.ulPeriodicity = DEFAULT_PERIODICITY;
						psDevIOBloc->usNumberOfObjects++;
						bRet = TRUE;
					}
					else if(	(ArrayChamps[iIndiceCurrent]->Contains("s1{"))&&
								(ArrayChamps[iIndiceCurrent]->Contains("E=I"))	)
					{
						psDevIOBloc->sHeaderIO.ulPeriodicity = DEFAULT_PERIODICITY;
						psDevIOBloc->usNumberOfObjects++;
						bRet = TRUE;
					}
				}
			}
		}
	}
return bRet;
}

void DiscovAlarms(System::String ^DataDiscov,
								  PUSHORT pusNumberOfAlarms,
								  _DEVIO_DATA *psDevioAlarms,ULONG *pulInfoFlag,BOOL bIQ3)
{
	array<Char>^ChampsSep = {'(',',',')'};
	cli::array<System::String^,1> ^ArrayChamps = DataDiscov->Split(ChampsSep,StringSplitOptions::RemoveEmptyEntries);
	*pusNumberOfAlarms = 0;
	memset(psDevioAlarms,0,sizeof(_DEVIO_DATA) * MAX_DATA_ALARMS);
	psDevioAlarms->sHeaderIO.ulPeriodicity = DEFAULT_PERIODICITY;
	int iIndiceCurrent;
	//on cherche les alarmes 
	if(ArrayChamps->Length >= 2 )
	{
		System::String ^strPrefixAddress = ArrayChamps[0];
		if(bIQ3==FALSE)
		{
			if(	(strPrefixAddress[0] == L'D')&&
				(FoundChp(ArrayChamps,&iIndiceCurrent,L"E="))	)
			{
				int indexstringStart = ArrayChamps[iIndiceCurrent]->IndexOf(L'=');			
				System::String ^strDesc = ArrayChamps[iIndiceCurrent]->Substring(indexstringStart+1);
				if(strDesc->Length == 4)
				{
					if(strDesc[2] == L'I')
					{
						//Alarm Maintenace				
						psDevioAlarms[(*pusNumberOfAlarms)].sHeaderIO.usIOType = DEVIO_INPUT;
						//sprintf((PSZ)psDevioAlarms[(*pusNumberOfAlarms)].sHeader.aucName,"AL_MAINTENANCE_%s",ArrayChamps[0]);
						sprintf((PSZ)psDevioAlarms[(*pusNumberOfAlarms)].sHeaderIO.aucAddress,"%s(M1)",ArrayChamps[0]);
						pulInfoFlag[(*pusNumberOfAlarms)] = DEVIO_FLAG_AL_MAINTENANCE;
						*pusNumberOfAlarms = (*pusNumberOfAlarms) + 1;
					}
					if(strDesc[3] == L'I')
					{
						//ReadBack Alarm					
						psDevioAlarms[(*pusNumberOfAlarms)].sHeaderIO.usIOType = DEVIO_INPUT;
						//sprintf((PSZ)psDevioAlarms[(*pusNumberOfAlarms)].sHeader.aucName,"AL_READBACK_%s",ArrayChamps[0]);
						sprintf((PSZ)psDevioAlarms[(*pusNumberOfAlarms)].sHeaderIO.aucAddress,"%s(M0)",ArrayChamps[0]);
						pulInfoFlag[(*pusNumberOfAlarms)] = DEVIO_FLAG_AL_READ_BACK;
						*pusNumberOfAlarms = (*pusNumberOfAlarms) + 1;
					}
				}		
			}
			else if(	(strPrefixAddress[0] == L'S')&&
						(FoundChp(ArrayChamps,&iIndiceCurrent,L"N="))	)
			{
				int indexstringStart = ArrayChamps[iIndiceCurrent]->IndexOf(L'=');			
				System::String ^strDesc = ArrayChamps[iIndiceCurrent]->Substring(indexstringStart+1);
				if(strDesc->Length == 4)
				{
					if(strDesc[0] == L'I')
					{
						//HARD FAILURE Alarm				
						psDevioAlarms[(*pusNumberOfAlarms)].sHeaderIO.usIOType = DEVIO_INPUT;
						//sprintf((PSZ)psDevioAlarms[(*pusNumberOfAlarms)].sHeader.aucName,"AL_HARD_FAILURE_%s",ArrayChamps[0]);
						sprintf((PSZ)psDevioAlarms[(*pusNumberOfAlarms)].sHeaderIO.aucAddress,"%s(M3)",ArrayChamps[0]);
						pulInfoFlag[(*pusNumberOfAlarms)] = DEVIO_FLAG_AL_HARD_FAILURE;
						*pusNumberOfAlarms = (*pusNumberOfAlarms) + 1;
					}
					if(strDesc[1] == L'I')
					{
						//Out of limits Alarm			
						psDevioAlarms[(*pusNumberOfAlarms)].sHeaderIO.usIOType = DEVIO_INPUT;
						//sprintf((PSZ)psDevioAlarms[(*pusNumberOfAlarms)].sHeader.aucName,"AL_OUT_OF_LIMITS_%s",ArrayChamps[0]);
						sprintf((PSZ)psDevioAlarms[(*pusNumberOfAlarms)].sHeaderIO.aucAddress,"%s(M2)",ArrayChamps[0]);
						pulInfoFlag[(*pusNumberOfAlarms)] = DEVIO_FLAG_AL_EXCEPT_RANGE;
						*pusNumberOfAlarms = (*pusNumberOfAlarms) + 1;
					}
					if(strDesc[2] == L'I')
					{
						//LOW Alarm					
						psDevioAlarms[(*pusNumberOfAlarms)].sHeaderIO.usIOType = DEVIO_INPUT;
						//sprintf((PSZ)psDevioAlarms[(*pusNumberOfAlarms)].sHeader.aucName,"AL_LOW_%s",ArrayChamps[0]);
						sprintf((PSZ)psDevioAlarms[(*pusNumberOfAlarms)].sHeaderIO.aucAddress,"%s(M1)",ArrayChamps[0]);
						pulInfoFlag[(*pusNumberOfAlarms)] = DEVIO_FLAG_AL_MIN;
						*pusNumberOfAlarms = (*pusNumberOfAlarms) + 1;
					}
					if(strDesc[3] == L'I')
					{
						//HIGH Alarm		
						psDevioAlarms[(*pusNumberOfAlarms)].sHeaderIO.usIOType = DEVIO_INPUT;
						//sprintf((PSZ)psDevioAlarms[(*pusNumberOfAlarms)].sHeader.aucName,"AL_HIGH_%s",ArrayChamps[0]);
						sprintf((PSZ)psDevioAlarms[(*pusNumberOfAlarms)].sHeaderIO.aucAddress,"%s(M0)",ArrayChamps[0]);
						pulInfoFlag[(*pusNumberOfAlarms)] = DEVIO_FLAG_AL_MAX;
						*pusNumberOfAlarms = (*pusNumberOfAlarms) + 1;
					}
				}
			}
			/*else if(	(strPrefixAddress[0] == L'L')&&
						(FoundChp(ArrayChamps,&iIndiceCurrent,L"N="))	)
			{
				int indexstringStart = ArrayChamps[iIndiceCurrent]->IndexOf(L'=');			
				System::String ^strDesc = ArrayChamps[iIndiceCurrent]->Substring(indexstringStart+1);
				if(strDesc->Length == 2)
				{
					if(strDesc[0] == L'I')
					{
						//PV FAILURE				
						psDevioAlarms[(*pusNumberOfAlarms)].sHeaderIO.usIOType = DEVIO_INPUT;
						sprintf((PSZ)psDevioAlarms[(*pusNumberOfAlarms)].sHeader.aucName,"AL_PV_FAILURE_%s",ArrayChamps[0]);
						sprintf((PSZ)psDevioAlarms[(*pusNumberOfAlarms)].sHeaderIO.aucAddress,"%s(M1)",ArrayChamps[0]);
						*pusNumberOfAlarms = (*pusNumberOfAlarms) + 1;
					}
					if(strDesc[1] == L'I')
					{
						//SET POINT DEVIATION Alarm			
						psDevioAlarms[(*pusNumberOfAlarms)].sHeaderIO.usIOType = DEVIO_INPUT;
						sprintf((PSZ)psDevioAlarms[(*pusNumberOfAlarms)].sHeader.aucName,"AL_SET_POINT_DEV_%s",ArrayChamps[0]);
						sprintf((PSZ)psDevioAlarms[(*pusNumberOfAlarms)].sHeaderIO.aucAddress,"%s(M0)",ArrayChamps[0]);
						*pusNumberOfAlarms = (*pusNumberOfAlarms) + 1;
					}			
				}
			}*/
			else if(	(strPrefixAddress[0] == L'I')&&
						(FoundChp(ArrayChamps,&iIndiceCurrent,L"E="))	)
			{
				int indexstringStart = ArrayChamps[iIndiceCurrent]->IndexOf(L'=');			
				System::String ^strDesc = ArrayChamps[iIndiceCurrent]->Substring(indexstringStart+1);
				if(strDesc->Length == 1)
				{
					if(strDesc[0] == L'I')
					{
						//PV FAILURE
						
						psDevioAlarms[(*pusNumberOfAlarms)].sHeaderIO.usIOType = DEVIO_INPUT;
						//sprintf((PSZ)psDevioAlarms[(*pusNumberOfAlarms)].sHeader.aucName,"AL_%s",ArrayChamps[0]);
						sprintf((PSZ)psDevioAlarms[(*pusNumberOfAlarms)].sHeaderIO.aucAddress,"%s(K)",ArrayChamps[0]);
						pulInfoFlag[(*pusNumberOfAlarms)] = DEVIO_FLAG_ALARM;
						*pusNumberOfAlarms = (*pusNumberOfAlarms) + 1;
					}
					
					
				}

			}
		}
		else
		{
			if(strPrefixAddress[0]=='I')
			{
				if(FoundChp(ArrayChamps,&iIndiceCurrent,L"d1{"))
				{
					if(ArrayChamps[iIndiceCurrent]->Contains(L"E=I"))
					{
						psDevioAlarms[(*pusNumberOfAlarms)].sHeaderIO.usIOType = DEVIO_INPUT;
						//sprintf((PSZ)psDevioAlarms[(*pusNumberOfAlarms)].sHeader.aucName,"AL_%s",ArrayChamps[0]);
						sprintf((PSZ)psDevioAlarms[(*pusNumberOfAlarms)].sHeaderIO.aucAddress,"%s(!)",ArrayChamps[0]);
						pulInfoFlag[(*pusNumberOfAlarms)] = DEVIO_FLAG_ALARM;
						*pusNumberOfAlarms = (*pusNumberOfAlarms) + 1;
					}
				}
			}
			else if(strPrefixAddress[0] == L'S')
			{
				if(FoundChp(ArrayChamps,&iIndiceCurrent,L"h1{"))
				{
					if(ArrayChamps[iIndiceCurrent]->Contains(L"E=I"))
					{
						//HIGH Alarm		
						psDevioAlarms[(*pusNumberOfAlarms)].sHeaderIO.usIOType = DEVIO_INPUT;
						//sprintf((PSZ)psDevioAlarms[(*pusNumberOfAlarms)].sHeader.aucName,"AL_HIGH_%s",ArrayChamps[0]);
						sprintf((PSZ)psDevioAlarms[(*pusNumberOfAlarms)].sHeaderIO.aucAddress,"%s(M0)",ArrayChamps[0]);
						pulInfoFlag[(*pusNumberOfAlarms)] = DEVIO_FLAG_AL_MAX;
						*pusNumberOfAlarms = (*pusNumberOfAlarms) + 1;
					}
				}
				if(FoundChp(ArrayChamps,&iIndiceCurrent,L"l1{"))
				{
					if(ArrayChamps[iIndiceCurrent]->Contains(L"E=I"))
					{
						//LOW Alarm
						psDevioAlarms[(*pusNumberOfAlarms)].sHeaderIO.usIOType = DEVIO_INPUT;
						//sprintf((PSZ)psDevioAlarms[(*pusNumberOfAlarms)].sHeader.aucName,"AL_LOW_%s",ArrayChamps[0]);
						sprintf((PSZ)psDevioAlarms[(*pusNumberOfAlarms)].sHeaderIO.aucAddress,"%s(M1)",ArrayChamps[0]);
						pulInfoFlag[(*pusNumberOfAlarms)] = DEVIO_FLAG_AL_MIN;
						*pusNumberOfAlarms = (*pusNumberOfAlarms) + 1;
					}
				}
				if(FoundChp(ArrayChamps,&iIndiceCurrent,L"r1{"))
				{
					if(ArrayChamps[iIndiceCurrent]->Contains(L"E=I"))
					{
						//HARD FAILURE Alarm						
						psDevioAlarms[(*pusNumberOfAlarms)].sHeaderIO.usIOType = DEVIO_INPUT;
						//sprintf((PSZ)psDevioAlarms[(*pusNumberOfAlarms)].sHeader.aucName,"AL_HARD_FAILURE_%s",ArrayChamps[0]);
						sprintf((PSZ)psDevioAlarms[(*pusNumberOfAlarms)].sHeaderIO.aucAddress,"%s(M3)",ArrayChamps[0]);
						pulInfoFlag[(*pusNumberOfAlarms)] = DEVIO_FLAG_AL_HARD_FAILURE;
						*pusNumberOfAlarms = (*pusNumberOfAlarms) + 1;
					}
				}
				if(FoundChp(ArrayChamps,&iIndiceCurrent,L"o1{"))
				{
					if(ArrayChamps[iIndiceCurrent]->Contains(L"E=I"))
					{
						//Out of limits Alarm
						psDevioAlarms[(*pusNumberOfAlarms)].sHeaderIO.usIOType = DEVIO_INPUT;
						//sprintf((PSZ)psDevioAlarms[(*pusNumberOfAlarms)].sHeader.aucName,"AL_OUT_OF_LIMITS_%s",ArrayChamps[0]);
						sprintf((PSZ)psDevioAlarms[(*pusNumberOfAlarms)].sHeaderIO.aucAddress,"%s(M2)",ArrayChamps[0]);
						pulInfoFlag[(*pusNumberOfAlarms)] = DEVIO_FLAG_AL_EXCEPT_RANGE;
						*pusNumberOfAlarms = (*pusNumberOfAlarms) + 1;
					}
				}
			}
			else if(strPrefixAddress[0] == L'D')
			{
				if(FoundChp(ArrayChamps,&iIndiceCurrent,L"r1{"))
				{
					if(ArrayChamps[iIndiceCurrent]->Contains(L"E=I"))
					{
						//ReadBack Alarm							
						psDevioAlarms[(*pusNumberOfAlarms)].sHeaderIO.usIOType = DEVIO_INPUT;
						//sprintf((PSZ)psDevioAlarms[(*pusNumberOfAlarms)].sHeader.aucName,"AL_READBACK_%s",ArrayChamps[0]);
						sprintf((PSZ)psDevioAlarms[(*pusNumberOfAlarms)].sHeaderIO.aucAddress,"%s(r1(S))",ArrayChamps[0]);
						pulInfoFlag[(*pusNumberOfAlarms)] = DEVIO_FLAG_AL_READ_BACK;
						*pusNumberOfAlarms = (*pusNumberOfAlarms) + 1;
					}				
				}
				if(FoundChp(ArrayChamps,&iIndiceCurrent,L"m1{"))
				{
					if(ArrayChamps[iIndiceCurrent]->Contains(L"E=I"))
					{
						//Alarm Maintenace		
						psDevioAlarms[(*pusNumberOfAlarms)].sHeaderIO.usIOType = DEVIO_INPUT;
						//sprintf((PSZ)psDevioAlarms[(*pusNumberOfAlarms)].sHeader.aucName,"AL_MAINTENANCE_%s",ArrayChamps[0]);
						sprintf((PSZ)psDevioAlarms[(*pusNumberOfAlarms)].sHeaderIO.aucAddress,"%s(m1(S))",ArrayChamps[0]);
						pulInfoFlag[(*pusNumberOfAlarms)] = DEVIO_FLAG_AL_MAINTENANCE;
						*pusNumberOfAlarms = (*pusNumberOfAlarms) + 1;
					}			
				}
			}
		}
	}
}

bool DiscovData(PUSHORT pusObjectType,System::String ^DataDiscov,_DEVIO_DATA *psDevioData,								
								  PUSHORT pusNumberOfOthersParameters,
								  PDEVIO_DISCOVERY_OTHERS_PARAMETERS	psOthersParameters)
{
	bool bData = FALSE;
	array<Char>^ChampsSep = {'(',',',')'};
	cli::array<System::String^,1> ^ArrayChamps = DataDiscov->Split(ChampsSep,StringSplitOptions::RemoveEmptyEntries);
	memset(psDevioData,0,sizeof(*psDevioData));
	psDevioData->sHeaderIO.ulPeriodicity = DEFAULT_PERIODICITY;
	*pusNumberOfOthersParameters = 0;	
	if(ArrayChamps->Length >= 2 )
	{
		System::String ^strSuffixAddress;
		System::String ^strPrefixAddress;	
		//1st le type de Valeur
		int iIndiceCurrent;
		int iIndiceNotFound;
		//si on avait demandé la valeur c'etait pour avoir une precision sur son type
		strPrefixAddress = ArrayChamps[0];
		//si on avait demandé la valeur c'etait pour avoir une precision sur son type
		if( (strPrefixAddress[0] == L'D') &&
			(FoundChp(ArrayChamps,&iIndiceCurrent,L"V="))	&&
			(!FoundChp(ArrayChamps,&iIndiceNotFound,L"V=inv"))	)
		{
			strSuffixAddress = gcnew String(L"(V)");
			if(ArrayChamps[iIndiceCurrent]->Contains(L"\""))
				*pusObjectType = DEVIO_DATA_STRING;
			else if(ArrayChamps[iIndiceCurrent]->Contains(L".")) 
				*pusObjectType = DEVIO_DATA_FLOAT;
			else if((ArrayChamps[iIndiceCurrent]->Contains(L"I"))||
					(ArrayChamps[iIndiceCurrent]->Contains(L"O"))	)
				*pusObjectType = DEVIO_DATA_BOOL;
			else
				*pusObjectType = DEVIO_DATA_INT;
		}
		else if(	(FoundChp(ArrayChamps,&iIndiceCurrent,L"V="))	&&
					(!FoundChp(ArrayChamps,&iIndiceNotFound,L"V=inv"))	)
		{
			strSuffixAddress = gcnew String(L"(V)");
			if(ArrayChamps[iIndiceCurrent]->Contains(L"\""))
				*pusObjectType = DEVIO_DATA_STRING;
			else if(ArrayChamps[iIndiceCurrent]->Contains(L".")) 
				*pusObjectType = DEVIO_DATA_FLOAT;
			else if((ArrayChamps[iIndiceCurrent]->Contains(L"I"))||
					(ArrayChamps[iIndiceCurrent]->Contains(L"O"))	)
				*pusObjectType = DEVIO_DATA_BOOL;
			else
				*pusObjectType = DEVIO_DATA_INT;
		}
		else if( (FoundChp(ArrayChamps,&iIndiceCurrent,L"S="))	&&
				 (!FoundChp(ArrayChamps,&iIndiceNotFound,L"S=inv"))	)
		{
			strSuffixAddress = gcnew String(L"(S)");
			*pusObjectType = DEVIO_DATA_BOOL;
		}
		else 
		{
			strSuffixAddress = gcnew String(L"(V)");
			//type par default
			*pusObjectType = DEVIO_DATA_FLOAT;
		}
		//nom de l'objet
		sprintf((PSZ)psDevioData->sHeader.aucName,"%s",strPrefixAddress);
		//adresse de l'Objet
		sprintf((PSZ)psDevioData->sHeaderIO.aucAddress,"%s%s",strPrefixAddress,strSuffixAddress); 
		//typeIO
		if(strPrefixAddress[0] == L'S')
		{
			psDevioData->sHeaderIO.usIOType = DEVIO_INPUT;
		}
		else if(strPrefixAddress[0] == L'K')
		{	
			psDevioData->sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
		}
		else if(strPrefixAddress[0] == L'D')
		{
			psDevioData->sHeaderIO.usIOType = DEVIO_INPUT;	
		}
		else if(strPrefixAddress[0] == L'W')
		{
			psDevioData->sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;	
		}
		else if(strPrefixAddress[0] == L'I')
		{
			psDevioData->sHeaderIO.usIOType = DEVIO_INPUT;	
		}
		else
		{
			psDevioData->sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
		}
		//on cherche les autre params
		if(FoundChp(ArrayChamps,&iIndiceCurrent,L"$="))
		{		
			int indexstringStart = ArrayChamps[iIndiceCurrent]->IndexOf(L'"');
			int indexstringStop =	ArrayChamps[iIndiceCurrent]->LastIndexOf(L'"');
			int iLength = indexstringStop-(indexstringStart+1);
			if(iLength > 0)
			{
				psOthersParameters[*pusNumberOfOthersParameters].pszValue= DevIOMemAlloc(iLength+1);
				psOthersParameters[*pusNumberOfOthersParameters].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
				System::String ^strDesc = ArrayChamps[iIndiceCurrent]->Substring(indexstringStart+1 ,iLength);
				sprintf((PSZ)psOthersParameters[*pusNumberOfOthersParameters].pszValue,"%s",strDesc);
				(*pusNumberOfOthersParameters)++;		
			}
		}
		if(FoundChp(ArrayChamps,&iIndiceCurrent,L"%="))
		{	
			int indexstringStart = ArrayChamps[iIndiceCurrent]->IndexOf(L'"');
			int indexstringStop =	ArrayChamps[iIndiceCurrent]->LastIndexOf(L'"');
			int iLength = indexstringStop-(indexstringStart+1);
			if(iLength > 0)
			{
				psOthersParameters[*pusNumberOfOthersParameters].pszValue= DevIOMemAlloc(iLength+1);
				psOthersParameters[*pusNumberOfOthersParameters].usID = DEVIO_ID_PARAMETER_UNIT;
				System::String ^strDesc = ArrayChamps[iIndiceCurrent]->Substring(indexstringStart+1 ,iLength);
				sprintf((PSZ)psOthersParameters[*pusNumberOfOthersParameters].pszValue,"%s",strDesc);
				(*pusNumberOfOthersParameters)++;		
			}
		}
		if (strPrefixAddress[0] == L'K')
		{
			if(	FoundChp(ArrayChamps,&iIndiceCurrent,L"T=")	)
			{	
				int indexstringStart = ArrayChamps[iIndiceCurrent]->IndexOf(L'=');	
				System::String ^strDesc = ArrayChamps[iIndiceCurrent]->Substring(indexstringStart+1);
				if(	(!strDesc->Equals(L"0.00"))&&
					(!strDesc->Equals(L"inv")) )
				{
					psOthersParameters[*pusNumberOfOthersParameters].pszValue= DevIOMemAlloc(strDesc->Length+1);
					psOthersParameters[*pusNumberOfOthersParameters].usID = DEVIO_ID_PARAMETER_MAXIMUM_PHYS;
					sprintf((PSZ)psOthersParameters[*pusNumberOfOthersParameters].pszValue,"%s",strDesc);
					(*pusNumberOfOthersParameters)++;
				}
			}
			if(FoundChp(ArrayChamps,&iIndiceCurrent,L"B=")	)
			{	
				int indexstringStart = ArrayChamps[iIndiceCurrent]->IndexOf(L'=');			
				System::String ^strDesc = ArrayChamps[iIndiceCurrent]->Substring(indexstringStart+1);
				if(	(!strDesc->Equals(L"0.00"))&&
					(!strDesc->Equals(L"inv")) )
				{
					psOthersParameters[*pusNumberOfOthersParameters].pszValue= DevIOMemAlloc(strDesc->Length+1);
					psOthersParameters[*pusNumberOfOthersParameters].usID = DEVIO_ID_PARAMETER_MINIMUM_PHYS;
					sprintf((PSZ)psOthersParameters[*pusNumberOfOthersParameters].pszValue,"%s",strDesc);
					(*pusNumberOfOthersParameters)++;
				}
			}
		}
		else if (strPrefixAddress[0] == L'S')
		{
			if(	FoundChp(ArrayChamps,&iIndiceCurrent,L"H=")	)
			{	
				int indexstringStart = ArrayChamps[iIndiceCurrent]->IndexOf(L'=');	
				System::String ^strDesc = ArrayChamps[iIndiceCurrent]->Substring(indexstringStart+1);
				if(	(!strDesc->Equals(L"0.00"))&&
					(!strDesc->Equals(L"inv")) )
				{
					psOthersParameters[*pusNumberOfOthersParameters].pszValue= DevIOMemAlloc(strDesc->Length+1);
					psOthersParameters[*pusNumberOfOthersParameters].usID = DEVIO_ID_PARAMETER_MAXIMUM_PHYS;
					sprintf((PSZ)psOthersParameters[*pusNumberOfOthersParameters].pszValue,"%s",strDesc);
					(*pusNumberOfOthersParameters)++;
				}
			}
			if(FoundChp(ArrayChamps,&iIndiceCurrent,L"L=")	)
			{	
				int indexstringStart = ArrayChamps[iIndiceCurrent]->IndexOf(L'=');			
				System::String ^strDesc = ArrayChamps[iIndiceCurrent]->Substring(indexstringStart+1);
				if(	(!strDesc->Equals(L"0.00"))&&
					(!strDesc->Equals(L"inv")) )
				{
					psOthersParameters[*pusNumberOfOthersParameters].pszValue= DevIOMemAlloc(strDesc->Length+1);
					psOthersParameters[*pusNumberOfOthersParameters].usID = DEVIO_ID_PARAMETER_MINIMUM_PHYS;
					sprintf((PSZ)psOthersParameters[*pusNumberOfOthersParameters].pszValue,"%s",strDesc);
					(*pusNumberOfOthersParameters)++;
				}
			}
		}
		bData = TRUE;
	}
	return bData;
};

void DiscovBloc(System::String ^aucPrefixBloc,_DEVIO_BLOC *psDevIOBloc,USHORT usNBData)
{
	memset( psDevIOBloc, 0, sizeof(*psDevIOBloc) );
	psDevIOBloc->usNumberOfObjects = usNBData;
	psDevIOBloc->sHeaderIO.ulPeriodicity = DEFAULT_PERIODICITY;
	if(System::String::Equals(aucPrefixBloc,L"?*"))
	{ 
		//sprintf((PSZ) psDevIOBloc->sHeader.aucName,"FREE");
		sprintf((PSZ) psDevIOBloc->sHeaderIO.aucAddress ,"FREE");
		psDevIOBloc->sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	}
	else
	{
		if(aucPrefixBloc[0] == L'S')
		{
			//sprintf((PSZ) psDevIOBloc->sHeader.aucName,"Sensors");
			sprintf((PSZ) psDevIOBloc->sHeaderIO.aucAddress ,"%s(V,S)",aucPrefixBloc);
			psDevIOBloc->sHeaderIO.usIOType = DEVIO_INPUT;
		}
		else if(aucPrefixBloc[0] == L'K')
		{
			//sprintf((PSZ) psDevIOBloc->sHeader.aucName,"Knobs");
			sprintf((PSZ) psDevIOBloc->sHeaderIO.aucAddress ,"%s(V)",aucPrefixBloc);
			psDevIOBloc->sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
			sprintf((PSZ) psDevIOBloc->sHeaderIO.aucParameters ,"-SINGLEWRITE");	
		}
		else if(aucPrefixBloc[0] == L'D')
		{
			//sprintf((PSZ) psDevIOBloc->sHeader.aucName,"Drivers");
			sprintf((PSZ) psDevIOBloc->sHeaderIO.aucAddress ,"%s(l,V)",aucPrefixBloc);
			psDevIOBloc->sHeaderIO.usIOType = DEVIO_INPUT;	
		}
		else if(aucPrefixBloc[0] == L'W')
		{
			//sprintf((PSZ) psDevIOBloc->sHeader.aucName,"Switches");
			sprintf((PSZ) psDevIOBloc->sHeaderIO.aucAddress ,"%s(S)",aucPrefixBloc);
			psDevIOBloc->sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
			sprintf((PSZ) psDevIOBloc->sHeaderIO.aucParameters ,"-SINGLEWRITE");	
		}
		else if(aucPrefixBloc[0] == L'I')
		{
			//sprintf((PSZ) psDevIOBloc->sHeader.aucName,"Digital_Inputs");
			sprintf((PSZ) psDevIOBloc->sHeaderIO.aucAddress ,"%s(S)",aucPrefixBloc);
			psDevIOBloc->sHeaderIO.usIOType = DEVIO_INPUT;	
		}
		else
		{
			//sprintf((PSZ) psDevIOBloc->sHeader.aucName,"%c",aucPrefixBloc[0]);
			sprintf((PSZ) psDevIOBloc->sHeaderIO.aucAddress ,"%s(V)",aucPrefixBloc);
			psDevIOBloc->sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
			sprintf((PSZ) psDevIOBloc->sHeaderIO.aucParameters ,"-SINGLEWRITE");
		}
	}
};

System::String ^FiltreTrameIQ3(System::String ^LastStr,bool bCleanPH=false)
{
	if(bCleanPH)
	{	
		while(LastStr->Contains(L",Y="))
		{
			int indexofY = LastStr->IndexOf(L",Y=");
			int indexofVirgule = LastStr->IndexOf(",",indexofY+1);
			int indexofLastparanthèse = LastStr->IndexOf(")",indexofY+1);
			int lastIndex = -1;	
			if(indexofVirgule != -1)
				lastIndex = indexofVirgule;
			if(indexofLastparanthèse != -1)
			{
				if(lastIndex == -1)
					lastIndex = indexofLastparanthèse;
				else
					lastIndex = System::Math::Min(lastIndex,indexofLastparanthèse);
			}
			
			if(lastIndex == -1)
				LastStr = LastStr->Remove(indexofY);
			else
				LastStr = LastStr->Remove(indexofY,(lastIndex -indexofY));				
		}
	}
	System::String ^NewStr=nullptr;
	cli::array <wchar_t,1> ^aucStr =LastStr->ToCharArray();
	int iCmp;
	int LevelZERO=0;
	bool bCrochet = false;
	for(iCmp = 0;iCmp <  aucStr->Length;iCmp++)
	{
		if(aucStr[iCmp] == L'(')
		{
			if(LevelZERO > 0)
			{
				aucStr[iCmp] = L'{';
				bCrochet = true;
			}
			LevelZERO++;
		}
		else if(aucStr[iCmp] == L')')
		{
			LevelZERO--;
			if(LevelZERO > 0)
			{
				aucStr[iCmp] = L'}';
				if(LevelZERO <=1)
					bCrochet = false;
			}		
		}
		else if((aucStr[iCmp] == L',')&&
				(bCrochet)	)	
		{
			aucStr[iCmp] = L';';
		}
	}
	NewStr = gcnew String(aucStr); 
	return(NewStr);
}
void DiscovContext::CreateHistoAlarmsBlocData(void)
{

	if((ListHistoAlarmsAddress.Count > 0)&&(ListHistoAlarmsAddress.Count == ListHistoAlarmsDescription.Count)&&(ListHistoAlarmsAddress.Count == ListHistoAlarmsInfoFlags.Count))
	{
		_DEVIO_BLOC sDevIOBloc;
		_DEVIO_DATA sDevioData;
		_DEVIO_PSTRUCT	sDevIODBStruct;

		memset( &sDevIOBloc, 0, sizeof(sDevIOBloc) );
		//sprintf((PSZ) sDevIOBloc.sHeader.aucName,"BlocAlarms");
		sprintf((PSZ) sDevIOBloc.sHeaderIO.aucAddress ,"BlocAlarms");
		sDevIOBloc.sHeaderIO.usIOType = DEVIO_INPUT;
		sDevIOBloc.usNumberOfObjects = ListHistoAlarmsAddress.Count;
		sDevIOBloc.sHeaderIO.ulPeriodicity = 0;

		DEVIO_DISCOVERY_OBJECT_HANDLE	HandleBlocDiscovery;
		DEVIO_DISCOVERY_OBJECT_HANDLE   HandleDataDiscovery;

		sDevIODBStruct.psBloc = &sDevIOBloc;
			
		DevIOStartDiscovery(	this->HandleEquipementDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
									DEVIO_BLOC,		//	
									sDevIODBStruct, // 
									0,			// autres paramètres découverts Version
									NULL, // tableaux des paramètres découverts
									&HandleBlocDiscovery,DEVIO_FLAG_ALARM+DEVIO_FLAG_HISTORICAL);	

		if(HandleBlocDiscovery)
		{
			int iCmp;
			for(iCmp=0;iCmp < ListHistoAlarmsAddress.Count;iCmp++)
			{
				memset( &sDevioData, 0, sizeof(sDevioData) );
				sprintf((PSZ) sDevioData.sHeaderIO.aucAddress ,"%s_AH",ListHistoAlarmsAddress[iCmp]);
				sDevioData.sHeaderIO.usIOType = DEVIO_INPUT;
				sDevIODBStruct.psData = &sDevioData;
				if(System::String::IsNullOrEmpty(ListHistoAlarmsDescription[iCmp]))
					DevIOStartDiscovery(HandleBlocDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
												(e_DEVIO_Objects) DEVIO_DATA_BOOL,		//	
												sDevIODBStruct, // 
												0,			// autres paramètres découverts Version
												NULL, // tableaux des paramètres découverts
												&HandleDataDiscovery,ListHistoAlarmsInfoFlags[iCmp]);	
				else
				{
					DEVIO_DISCOVERY_OTHERS_PARAMETERS	*psOthersParameters;
					psOthersParameters = (DEVIO_DISCOVERY_OTHERS_PARAMETERS* )new char[sizeof(DEVIO_DISCOVERY_OTHERS_PARAMETERS)* (USHORT) DEVIO_ID_PARAMETER_MAX];
					psOthersParameters[0].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
					psOthersParameters[0].pszValue = (PSZ) new char[ListHistoAlarmsDescription[iCmp]->Length + 1];
					sprintf((PSZ) psOthersParameters[0].pszValue,"%s", ListHistoAlarmsDescription[iCmp]);

					DevIOStartDiscovery(HandleBlocDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
												(e_DEVIO_Objects) DEVIO_DATA_BOOL,		//	
												sDevIODBStruct, // 
												1,			// autres paramètres découverts Version
												psOthersParameters, // tableaux des paramètres découverts
												&HandleDataDiscovery,ListHistoAlarmsInfoFlags[iCmp]);	
					delete psOthersParameters[0].pszValue;
					delete psOthersParameters;
				}


				DevIOStopDiscovery(HandleDataDiscovery,DEVIO_OK,0);

			}
			DevIOStopDiscovery(HandleBlocDiscovery,DEVIO_OK,0);
		}
	}

}
void DiscovContext::CreateHistoAlarms(void)
{
	if((ListHistoAlarmsAddress.Count > 0)&&(ListHistoAlarmsAddress.Count == ListHistoAlarmsDescription.Count)&&(ListHistoAlarmsAddress.Count == ListHistoAlarmsInfoFlags.Count))
	{
		
		USHORT usError = DEVIO_OK;
		DEVIO_DISCOVERY_OBJECT_HANDLE		HandleHistoDiscovery;
		DEVIO_DISCOVERY_OBJECT_HANDLE		HandleHistoLinkDiscovery ;
		_DEVIO_PSTRUCT	sDevIODBStruct;
		_DEVIO_HISTORICAL_DATA sDevioHisto;
		_DEVIO_HISTORICAL_LINK sDevIOHistoricalLink;
		memset(&sDevioHisto,0,sizeof(_DEVIO_HISTORICAL_DATA));
		memset(&sDevIOHistoricalLink,0,sizeof(_DEVIO_HISTORICAL_LINK));
		sprintf((PSZ)sDevioHisto.sHeader.aucName,"Histoalarms");
		sprintf((PSZ)sDevioHisto.sHeaderIO.aucAddress,"Histoalarms");
		sprintf((PSZ)sDevioHisto.sHeaderIO.aucParameters,"-ALARMS");
		sDevIODBStruct.psHistorical = &sDevioHisto;
		DevIOStartDiscovery(this->HandleEquipementDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
									DEVIO_DATA_HISTORICAL,		//	
									sDevIODBStruct, // 
									0,			// autres paramètres découverts Version
									NULL, // tableaux des paramètres découverts
									&HandleHistoDiscovery,DEVIO_NO_FLAG);
		if(HandleHistoDiscovery)
		{
			DiscovHistoAlarms^ myHistoAlarms=nullptr;
			int iCmp;
			for(iCmp=0;iCmp < ListHistoAlarmsAddress.Count;iCmp++)
			{			
				sprintf((PSZ)sDevIOHistoricalLink.aucBlocAddress,"BlocAlarms");
				sprintf((PSZ)sDevIOHistoricalLink.aucDataAddress,"%s_AH",ListHistoAlarmsAddress[iCmp]);
				sprintf((PSZ)sDevIOHistoricalLink.aucLinkAddress,"%s_AH",ListHistoAlarmsAddress[iCmp]);
				sDevIOHistoricalLink.bLongName = FALSE;
				sDevIODBStruct.psHistoricalLink = &sDevIOHistoricalLink;
				if(System::String::IsNullOrEmpty(ListHistoAlarmsDescription[iCmp]))
					DevIOStartDiscovery(HandleHistoDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
										DEVIO_LINK_HISTORICAL,		//	
										sDevIODBStruct, // 
										0,			// autres paramètres découverts Version
										NULL, // tableaux des paramètres découverts
										&HandleHistoLinkDiscovery,ListHistoAlarmsInfoFlags[iCmp]);
				else
				{
					DEVIO_DISCOVERY_OTHERS_PARAMETERS	*psOthersParameters;
					psOthersParameters = (DEVIO_DISCOVERY_OTHERS_PARAMETERS* )new char[sizeof(DEVIO_DISCOVERY_OTHERS_PARAMETERS)* (USHORT) DEVIO_ID_PARAMETER_MAX];
					psOthersParameters[0].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
					psOthersParameters[0].pszValue = (PSZ) new char[ListHistoAlarmsDescription[iCmp]->Length + 1];
					sprintf((PSZ) psOthersParameters[0].pszValue,"%s", ListHistoAlarmsDescription[iCmp]);
					DevIOStartDiscovery(HandleHistoDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
												DEVIO_LINK_HISTORICAL,		//	
												sDevIODBStruct, // 
												1,			// autres paramètres découverts Version
												psOthersParameters, // tableaux des paramètres découverts
												&HandleHistoLinkDiscovery,ListHistoAlarmsInfoFlags[iCmp]);	
					delete psOthersParameters[0].pszValue;
					delete psOthersParameters;
				}

				DevIOStopDiscovery(HandleHistoLinkDiscovery,usError,0);	
			}
			DevIOStopDiscovery(HandleHistoDiscovery,usError,0);
		}
	}
}

int DevIOTrendSite::ActRepAutoDisco(void)
{
	bool bLastDiscov = FALSE;
	int iEvt = DEVIO_STATEMACHINE_OK;
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::ActRepAutoDisco ",my_ChannelAddress,my_CallAddress);
	USHORT usError;

	PDEVIO_SRV_EQUIPMENT_DISCOVERY pSrvdiscovery = (PDEVIO_SRV_EQUIPMENT_DISCOVERY) my_ReqRealTime->pRequest;
	DevIOTrendIQ ^currentIQ = getCurrentIQ(gcnew System::String((PSZ)pSrvdiscovery->aucEquipmentAddress));
	if(currentIQ == nullptr)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::ActRepAutoDisco currentIQ == nullptr",my_ChannelAddress,my_CallAddress);
		usError = DEVIO_SYSTEM_ERROR;
	}
	else
	{
		//analyse rapide de la reponse 
		if(my_ReplyRcvd_aReason != Trend::TccSuite::TccServer::tcFailureReason::OK)
		{
			if(my_ReplyRcvd_aReason == Trend::TccSuite::TccServer::tcFailureReason::REQUEST_TIMED_OUT)
			{
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ActRepAutoDisco REQUEST_TIMED_OUT ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
				usError = DEVIO_TIMEOUT_RESPONSE;
			}
			else if(my_ReplyRcvd_aReason == Trend::TccSuite::TccServer::tcFailureReason::SYN_IN)
			{
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ActRepAutoDisco SYN_IN ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
				usError = DEVIO_DISCONNECTION;
			}
			else if(my_ReplyRcvd_aReason == Trend::TccSuite::TccServer::tcFailureReason::SITE_DISCONNECTED)
			{
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ActRepAutoDisco SITE_DISCONNECTED ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
				if(currentIQ->my_bConnect)
				{		
					if(sDevioTrendInfo.bScreen)
					{
						DevIOScreenMsg(DEVIO_SCR_BLACK,"\nSITE(%s|%s)::IQ(%s)::ActRepAutoDisco DEVIO_RID_UNSOLLICITED_DISCONNECTION my_ReplyRcvd_aReason == SITE_DISCONNECTED S:%s IE:%s Ch:%s Call:%s ",
								  my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
								 (PSZ) sDevioTrendInfo.aucServerName,
								 (PSZ) my_pszChannelInterfaceName,
								  my_ChannelAddress,
								  my_CallAddress);
					}
					UCHAR	aucChannelAddress[DEVIO_LEN_ADDRESS+1];
					UCHAR	aucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
					UCHAR	aucEquipmentCallAddress[DEVIO_LEN_CALL_ADDRESS+1];
					memset((PSZ)aucChannelAddress,0,DEVIO_LEN_ADDRESS+1);
					memset((PSZ)aucEquipmentAddress,0,DEVIO_LEN_ADDRESS_EQUIPMENT+1);
					memset((PSZ)aucEquipmentCallAddress,0,DEVIO_LEN_CALL_ADDRESS+1);
					sprintf((PSZ)aucChannelAddress,"%s",my_ChannelAddress);
					sprintf((PSZ)aucEquipmentAddress,"%s",currentIQ->my_iqAddress);
					sprintf((PSZ)aucEquipmentCallAddress,"%s",my_CallAddress);
					DevIOReqUnsollicitedCall2(    (PSZ)sDevioTrendInfo.aucServerName,
										 DEVIO_RID_UNSOLLICITED_DISCONNECTION,
										 (PSZ) this->my_pszChannelInterfaceName,
										 (PSZ) aucChannelAddress,
										 (PSZ) aucEquipmentAddress,
										 (PSZ) aucEquipmentCallAddress,(PSZ) sDevioTrendInfo.aucInternalName);

				}
				usError = DEVIO_DISCONNECTION;
			}
			else
			{
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ActRepAutoDisco Reply not ok unknohw reason ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
				usError = DEVIO_NO_OK;
			}
		}
		else
		{		
			if( (my_ReqRealTime->usRid == DEVIO_RID_DISCOVERY )&&
				(my_ReplyRcvd_aMsgClass == Trend::TccSuite::TccServer::tcMsgClass::FF)	)
			{
				if(sDevioTrendInfo.bScreen)
				{
					DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ActRepAutoDisco FF REPLY 12 \n (%s)REPONSE(%s)",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,my_ReplyRcvd_protocolstring,my_ReplyRcvd_Data);
				}
				usError = DEVIO_OK;		
			}
			else
			{
				if(sDevioTrendInfo.bScreen)
						DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ActRepAutoDisco MSGClass=%d ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,(short) my_ReplyRcvd_aMsgClass);
				usError = DEVIO_NO_OK;
			}
		}
	}
	USHORT usNbData;
	if(!(my_CtxDiscov->HandleEquipementDiscovery))
	{		
		// On crée l'equipement pour remonter une eventuel erreur de l'AD
		_DEVIO_EQUIPMENT sDevIOEquipment;
		memset( &sDevIOEquipment, 0, sizeof(sDevIOEquipment) );
		DEVIO_DISCOVERY_OTHERS_PARAMETERS	sOthersParameters;
		USHORT usNumberOfOthersParameters = 0;
		strcpy( (PSZ)sDevIOEquipment.aucCallAddress, (PSZ)pSrvdiscovery->aucEquipmentCallAddress); 
		strcpy( (PSZ)sDevIOEquipment.aucAddress, (PSZ)pSrvdiscovery->aucEquipmentAddress );
		strcpy( (PSZ)sDevIOEquipment.aucParameters,(PSZ)pSrvdiscovery->aucEquipmentParameters );
		_DEVIO_PSTRUCT	sDevIODBStruct;
		sDevIODBStruct.psEquipment = &sDevIOEquipment;
		if(!System::String::IsNullOrEmpty(currentIQ->fversion))
		{
			memset(&sOthersParameters,0,sizeof(DEVIO_DISCOVERY_OTHERS_PARAMETERS));
			sOthersParameters.usID = DEVIO_ID_PARAMETER_SOFTWARE_VERSION;
			sOthersParameters.pszValue = new char[currentIQ->fversion->Length + 1];
			sprintf((PCHAR) sOthersParameters.pszValue,"%s",currentIQ->fversion);
			usNumberOfOthersParameters = 1;
		}

		DEVIO_DISCOVERY_OBJECT_HANDLE HandleEq;
		DevIOStartDiscovery(	pSrvdiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
							DEVIO_EQUIPMENT,		//	
							sDevIODBStruct, // 
							usNumberOfOthersParameters,			// autres paramètres découverts Version
							(usNumberOfOthersParameters==0)? NULL:&sOthersParameters, // tableaux des paramètres découverts
							&HandleEq,DEVIO_NO_FLAG);

		if(usNumberOfOthersParameters == 1)
			delete sOthersParameters.pszValue;

		my_CtxDiscov->HandleEquipementDiscovery = HandleEq;
	}
	if(!usError)
	{
		//on peut bosser
		array<Char>^chars = {')'};
		cli::array<System::String^,1> ^ArrayDiscover=nullptr;
		System::String ^my_ReplyRcvd_DataFiltre;
		if(currentIQ->my_bTypeIQ3)
		{
			my_ReplyRcvd_DataFiltre = FiltreTrameIQ3(my_ReplyRcvd_Data);
		}
		else
		{
			my_ReplyRcvd_DataFiltre = my_ReplyRcvd_Data;
		}
		ArrayDiscover = my_ReplyRcvd_DataFiltre->Split(chars);
		if(ArrayDiscover->Length >= 2)
			usNbData = ArrayDiscover->Length -1;		
		if(usNbData)
		{		
			if(ArrayDiscover[0]->Contains("T(M="))
			{			
				//c'était une demande pour compter le nombre d'entité,
				//précédée de la demande du moi pour ne pas avoir de timeout
				//(exemple T(M),S(V))
				usNbData = usNbData - 1;
				//on enleve le moi
				if(usNbData)
				{	//on a au moins une donnée en dehors du moi
					USHORT usCount = 1;
					List<int> ListEntityNumber;
					System::String ^strPrefixFirstAddress;

					for(usCount = 1;usCount <= usNbData;usCount++)
					{
						array<Char>^ChampsSep = {'(',',',')'};
						cli::array<System::String^,1> ^ArrayChamps = ArrayDiscover[usCount]->Split(ChampsSep,StringSplitOptions::RemoveEmptyEntries);
						if(ArrayChamps->Length >= 2 )
						{
							System::String ^strPrefixAddress;
							System::String ^strNumberEntity;
							strPrefixAddress = ArrayChamps[0];
							if(usCount == 1)
								strPrefixFirstAddress = strPrefixAddress;

							strNumberEntity = strPrefixAddress->Remove(0,1);
							try
							{
								int iEntityNumber;
								iEntityNumber = Convert::ToInt32(strNumberEntity);
								ListEntityNumber.Add(iEntityNumber);
							}
							catch( Exception^ )
							{	
							}
						}
					}
					if(ListEntityNumber.Count != 0)
					{
						DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ActRepAutoDisco Number data for this entity is %d ",
							my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,ListEntityNumber.Count);
						if(strPrefixFirstAddress[0] == L'P')
						{ 
							USHORT usCmp;
							// Pour les histo la reponse convient pour créer les entité historique
							PDEVIO_DISCOVERY_OTHERS_PARAMETERS	psOthersParameters=NULL;
							USHORT usNumberOfOthersParameters;

							for(usCmp =1; usCmp <= usNbData;usCmp++ )
							{
								_DEVIO_DATA *psDevioData;
								_DEVIO_HISTORICAL_DATA sDevioHisto;
								_DEVIO_HISTORICAL_LINK sDevIOHistoricalLink;
								USHORT usObjectType;
								ULONG ulInfoFlags;
								psDevioData = NULL;
								usNumberOfOthersParameters = 0;
								if(DiscovHisto(&usObjectType,ArrayDiscover[usCmp],&psDevioData,&sDevioHisto,&sDevIOHistoricalLink,my_CtxDiscov,currentIQ->my_bUseProtocolV2,&usNumberOfOthersParameters,&psOthersParameters,&ulInfoFlags))
								{
									entityDiscov ^RefEntityDiscov;
									RefEntityDiscov = gcnew entityDiscov(psDevioData,&sDevioHisto,&sDevIOHistoricalLink,usNumberOfOthersParameters,psOthersParameters,ulInfoFlags,usObjectType);
									if(RefEntityDiscov != nullptr)
									{
										//on stocke le résultat dans la liste des historique de mesure
										my_CtxDiscov->PlotsDiscov.Add(RefEntityDiscov);
									}
								}
								if(psDevioData)
									delete psDevioData;
								
							}
							
						}
						else
						{
							//on insert maintenant les vrai requêtes d'autodécouverte
							int i;
							int indexInsertRequest = 0;
							for(i= 0; i < ListEntityNumber.Count;i=i+DISCOVERY_NB_DATA_MAX)
							{
								if(i < ListEntityNumber.Count)
								{
									PSZ pszRequest;
									pszRequest = new char[100];
									memset(pszRequest,0,100);
									switch(strPrefixFirstAddress[0])
									{
										case L'S':
											DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ActRepAutoDisco encode part SENSORs AD ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
											if(currentIQ->my_bTypeIQ3)
											{
												if(i == (ListEntityNumber.Count - 1))
												{
													if(currentIQ->my_bTypeIQeco32)
													{
														sprintf(pszRequest,
																"S%d($,%%,V,S,H,L,h1(E),l1(E))",
																ListEntityNumber[i]);
													}
													else
													{
														sprintf(pszRequest,
																"S%d($,%%,V,S,H,L,h1(E),l1(E),r1(E),o1(E))",
																ListEntityNumber[i]);
													}
												}
												else
												{
													int indiceEnd = min((i+DISCOVERY_NB_DATA_MAX-1),(ListEntityNumber.Count-1));
													if(currentIQ->my_bTypeIQeco32)
													{
														sprintf(pszRequest,
																"S%d-%d($,%%,V,S,H,L,h1(E),l1(E))",
																ListEntityNumber[i],
																ListEntityNumber[indiceEnd]);
													}
													else
													{
														sprintf(pszRequest,
																"S%d-%d($,%%,V,S,H,L,h1(E),l1(E),r1(E),o1(E))",
																ListEntityNumber[i],
																ListEntityNumber[indiceEnd]);
													}
												}
											}
											else
											{
												if(i == (ListEntityNumber.Count - 1))
												{
													sprintf(pszRequest,
															"S%d($,%%,V,S,H,L,N)",
															ListEntityNumber[i]);
												}
												else
												{
													int indiceEnd = min((i+DISCOVERY_NB_DATA_MAX-1),(ListEntityNumber.Count-1));
													sprintf(pszRequest,
															"S%d-%d/?*($,%%,V,S,H,L,N)",
															ListEntityNumber[i],
															ListEntityNumber[indiceEnd]);
												}
											}
										break;
										case L'D':
											DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ActRepAutoDisco encode part DRIVERs AD ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
											if(currentIQ->my_bTypeIQ3)
											{
												if(i == (ListEntityNumber.Count - 1))
												{
													if(currentIQ->my_bTypeIQeco32)
													{
														sprintf(pszRequest,
																"D%d($,%%,l,V)",
																ListEntityNumber[i]);
													}
													else
													{
														sprintf(pszRequest,
																"D%d($,%%,l,V,r1(E),m1(E))",
																ListEntityNumber[i]);
													}
												}
												else
												{
													int indiceEnd = min((i+DISCOVERY_NB_DATA_MAX-1),(ListEntityNumber.Count-1));
													if(currentIQ->my_bTypeIQeco32)
													{
														sprintf(pszRequest,
																"D%d-%d($,%%,l,V)",
																ListEntityNumber[i],
																ListEntityNumber[indiceEnd]);
													}
													else
													{
														sprintf(pszRequest,
																"D%d-%d($,%%,l,V,r1(E),m1(E))",
																ListEntityNumber[i],
																ListEntityNumber[indiceEnd]);
													}
												}
											}
											else
											{
												if(i == (ListEntityNumber.Count - 1))
												{
													sprintf(pszRequest,
															"D%d($,%%,l,V,E)",
															ListEntityNumber[i]);
												}
												else
												{
													int indiceEnd = min((i+DISCOVERY_NB_DATA_MAX-1),(ListEntityNumber.Count-1));
													sprintf(pszRequest,
															"D%d-%d/?*($,%%,l,V,E)",
															ListEntityNumber[i],
															ListEntityNumber[indiceEnd]);
												}
											}
										break;
										case L'K':
											DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ActRepAutoDisco encode part KNOBs AD ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
											if(currentIQ->my_bTypeIQ3)
											{
												if(i == (ListEntityNumber.Count - 1))
												{
													sprintf(pszRequest,
															"K%d($,%%,V,T,B)",
															ListEntityNumber[i]);
												}
												else
												{
													int indiceEnd = min((i+DISCOVERY_NB_DATA_MAX-1),(ListEntityNumber.Count-1));
													sprintf(pszRequest,
															"K%d-%d($,%%,V,T,B)",
															ListEntityNumber[i],
															ListEntityNumber[indiceEnd]);
												}
											}
											else
											{
												if(i == (ListEntityNumber.Count - 1))
												{
													sprintf(pszRequest,
															"K%d($,%%,V,T,B)",
															ListEntityNumber[i]);
												}
												else
												{
													int indiceEnd = min((i+DISCOVERY_NB_DATA_MAX-1),(ListEntityNumber.Count-1));
													sprintf(pszRequest,
															"K%d-%d/?*($,%%,T,B)",
															ListEntityNumber[i],
															ListEntityNumber[indiceEnd]);
												}
											}
										break;
										case L'W':
											DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ActRepAutoDisco encode part SWITCHs AD ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
											if(currentIQ->my_bTypeIQ3)
											{
												if(i == (ListEntityNumber.Count - 1))
												{
													sprintf(pszRequest,
															"W%d($,%%,S)",
															ListEntityNumber[i]);
												}
												else
												{
													int indiceEnd = min((i+DISCOVERY_NB_DATA_MAX-1),(ListEntityNumber.Count-1));
													sprintf(pszRequest,
															"W%d-%d($,%%,S)",
															ListEntityNumber[i],
															ListEntityNumber[indiceEnd]);
												}
											}
											else
											{
												if(i == (ListEntityNumber.Count - 1))
												{
													sprintf(pszRequest,
															"W%d($,%%,S)",
															ListEntityNumber[i]);
												}
												else
												{
													int indiceEnd = min((i+DISCOVERY_NB_DATA_MAX-1),(ListEntityNumber.Count-1));
													sprintf(pszRequest,
															"W%d-%d/?*($,%%,S)",
															ListEntityNumber[i],
															ListEntityNumber[indiceEnd]);
												}
											}
										break;
										case L'I':
											DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ActRepAutoDisco encode part INPUTs AD ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
											if(currentIQ->my_bTypeIQ3)
											{
												if(i == (ListEntityNumber.Count - 1))
												{
													sprintf(pszRequest,
															"I%d($,%%,S,d1(E))",
															ListEntityNumber[i]);
												}
												else
												{
													int indiceEnd = min((i+DISCOVERY_NB_DATA_MAX-1),(ListEntityNumber.Count-1));
													sprintf(pszRequest,
															"I%d-%d($,%%,S,d1(E))",
															ListEntityNumber[i],
															ListEntityNumber[indiceEnd]);
												}
											}
											else
											{
												if(i == (ListEntityNumber.Count - 1))
												{
													sprintf(pszRequest,
															"I%d($,%%,S,E)",
															ListEntityNumber[i]);
												}
												else
												{
													
													int indiceEnd = min((i+DISCOVERY_NB_DATA_MAX-1),(ListEntityNumber.Count-1));
													sprintf(pszRequest,
															"I%d-%d/?*($,%%,S,E)",
															ListEntityNumber[i],
															ListEntityNumber[indiceEnd]);
												}
											}
										break;
										default:
										break;
									}
									if(strcmp(pszRequest,"")!= 0)
									{
										System::String ^strRequest;
										strRequest = gcnew String(pszRequest);
										this->my_CtxDiscov->ListDiscoveryRequest.Insert(indexInsertRequest,strRequest);
										DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ActRepAutoDisco Add a request is %s ",
										my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,strRequest);
									}
									delete pszRequest;
									indexInsertRequest++;
								}
							}
						}		
					}
				}
			}
			else
			{ // c'est une vrai réponse d'AD avec tous les params
				USHORT usObjectType;
				_DEVIO_DATA sDevioData;	
				_DEVIO_DATA sDevioAlarms[MAX_DATA_ALARMS];
				ULONG		aulInfoFlag[MAX_DATA_ALARMS];
				DEVIO_DISCOVERY_OTHERS_PARAMETERS	sOthersParameters[DEVIO_ID_PARAMETER_MAX];
				USHORT usNumberOfOthersParameters;
				USHORT usNumberOfAlarms;
				USHORT usCmp;
				for(usCmp = 0; usCmp < usNbData;usCmp++ )
				{
					memset(sOthersParameters,0,sizeof(DEVIO_DISCOVERY_OTHERS_PARAMETERS)*DEVIO_ID_PARAMETER_MAX);
					usNumberOfOthersParameters = 0;
					if(DiscovData(&usObjectType,ArrayDiscover[usCmp],&sDevioData,&usNumberOfOthersParameters,
						(PDEVIO_DISCOVERY_OTHERS_PARAMETERS) &sOthersParameters))
					{
						DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ActRepAutoDisco DiscovData %d OK",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,usCmp);
						entityDiscov ^RefEntityData;
						RefEntityData = gcnew entityDiscov(&sDevioData,usNumberOfOthersParameters,(DEVIO_DISCOVERY_OTHERS_PARAMETERS	*)&sOthersParameters,DEVIO_NO_FLAG,usObjectType);
						if(RefEntityData != nullptr)
						{
							//on stocke le résultat dans la liste des historique de mesure
							switch(sDevioData.sHeader.aucName[0])
							{
								case 'S':
									DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ActRepAutoDisco Add to SensorsDiscov %s",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,RefEntityData->psDevioData->sHeaderIO.aucAddress);
									my_CtxDiscov->SensorsDiscov.Add(RefEntityData);
									my_CtxDiscov->SensorsDiscov[(my_CtxDiscov->SensorsDiscov.Count-1)]->trace();
								break;
								case 'I':
									DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ActRepAutoDisco Add to InputsDiscov %s",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,RefEntityData->psDevioData->sHeaderIO.aucAddress);
									my_CtxDiscov->InputsDiscov.Add(RefEntityData);
									my_CtxDiscov->InputsDiscov[(my_CtxDiscov->InputsDiscov.Count-1)]->trace();
								break;
								case 'W':
									DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ActRepAutoDisco Add to SwitchsDiscov %s",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,RefEntityData->psDevioData->sHeaderIO.aucAddress);
									my_CtxDiscov->SwitchsDiscov.Add(RefEntityData);
									my_CtxDiscov->SwitchsDiscov[(my_CtxDiscov->SwitchsDiscov.Count-1)]->trace();
									
								break;
								case 'K':
									DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ActRepAutoDisco Add to KnobsDiscov %s",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,RefEntityData->psDevioData->sHeaderIO.aucAddress);
									my_CtxDiscov->KnobsDiscov.Add(RefEntityData);
									my_CtxDiscov->KnobsDiscov[(my_CtxDiscov->KnobsDiscov.Count-1)]->trace();
								break;
								case 'D':
									DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ActRepAutoDisco Add to DriversDiscov %s",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,RefEntityData->psDevioData->sHeaderIO.aucAddress);
									my_CtxDiscov->DriversDiscov.Add(RefEntityData);
									my_CtxDiscov->DriversDiscov[(my_CtxDiscov->DriversDiscov.Count-1)]->trace();
								break;
								default:
								break;
							}
							//On crée les eventuelles entitées de type alarme 
							USHORT usCmp3;
							DiscovAlarms(ArrayDiscover[usCmp],&usNumberOfAlarms,(_DEVIO_DATA*) &sDevioAlarms,aulInfoFlag,currentIQ->my_bTypeIQ3);
							for(usCmp3 = 0;usCmp3<usNumberOfAlarms;usCmp3++)
							{
								entityDiscov ^RefEntityAlarm;
								RefEntityAlarm = gcnew entityDiscov(&sDevioAlarms[usCmp3],usNumberOfOthersParameters,(DEVIO_DISCOVERY_OTHERS_PARAMETERS	*)&sOthersParameters,aulInfoFlag[usCmp3],DEVIO_DATA_BOOL);
								if(RefEntityAlarm)
								{
									switch(sDevioData.sHeader.aucName[0])
									{
										case 'S':
											DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ActRepAutoDisco Add to AL_SensorsDiscov %s",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,RefEntityAlarm->psDevioData->sHeaderIO.aucAddress);
											my_CtxDiscov->AL_SensorsDiscov.Add(RefEntityAlarm);
											my_CtxDiscov->AL_SensorsDiscov[(my_CtxDiscov->AL_SensorsDiscov.Count-1)]->trace();
										break;
										case 'D':
											DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ActRepAutoDisco Add to AL_DriversDiscov %s",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,RefEntityAlarm->psDevioData->sHeaderIO.aucAddress);
											my_CtxDiscov->AL_DriversDiscov.Add(RefEntityAlarm);
											my_CtxDiscov->AL_DriversDiscov[(my_CtxDiscov->AL_DriversDiscov.Count-1)]->trace();
										break;
										case 'I':
											DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ActRepAutoDisco Add to AL_InputsDiscov %s",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,RefEntityAlarm->psDevioData->sHeaderIO.aucAddress);
											my_CtxDiscov->AL_InputsDiscov.Add(RefEntityAlarm);
											my_CtxDiscov->AL_InputsDiscov[(my_CtxDiscov->AL_InputsDiscov.Count-1)]->trace();
										default:
										break;
									}
								}					
							}				
						}
						USHORT usCmp2;
						for(usCmp2 = 0;usCmp2<usNumberOfOthersParameters;usCmp2++)
						{
							DevIOMemFree((PCHAR) sOthersParameters[usCmp2].pszValue);
						}
					}		
				}
			}
		}
		if(my_CtxDiscov->ListDiscoveryRequest.Count == 0)
		{
			DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ActRepAutoDisco dsicovery end start Xml create",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
			//on a fini!! 
			if(my_CtxDiscov->SensorsDiscov.Count)
			{
				DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ActRepAutoDisco Nb sensor=%d",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,my_CtxDiscov->SensorsDiscov.Count);
				bool bBloc=true;
				//On a des Sensors
				if(my_CtxDiscov->SensorsDiscov.Count == 1)
					bBloc = false;
				_DEVIO_PSTRUCT	sDevIODBStruct;
				DEVIO_DISCOVERY_OBJECT_HANDLE	HandleBlocDiscovery=0;
				if(bBloc)
				{	
					_DEVIO_BLOC sDevIOBloc;
					DEVIO_DISCOVERY_OTHERS_PARAMETERS	*psOthersParameters;
					psOthersParameters = (DEVIO_DISCOVERY_OTHERS_PARAMETERS* )new char[sizeof(DEVIO_DISCOVERY_OTHERS_PARAMETERS)* (USHORT) DEVIO_ID_PARAMETER_MAX];
					System::String ^auPrefixbloc;
					if(currentIQ->my_bTypeIQ3)
						auPrefixbloc = gcnew String("S");
					else
						auPrefixbloc = gcnew String("S/?*");
					DiscovBloc(auPrefixbloc,&sDevIOBloc,my_CtxDiscov->SensorsDiscov.Count);
					sDevIODBStruct.psBloc = &sDevIOBloc;
					psOthersParameters[0].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
					psOthersParameters[0].pszValue = (PSZ) new char[(strlen("Sensors"))+1];
					if(psOthersParameters[0].pszValue)
						sprintf((PSZ) psOthersParameters[0].pszValue,"Sensors");

					DevIOStartDiscovery(	my_CtxDiscov->HandleEquipementDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
								DEVIO_BLOC,		//	
								sDevIODBStruct, // 
								1,			// autres paramètres découverts Version
								psOthersParameters, // tableaux des paramètres découverts
								&HandleBlocDiscovery,DEVIO_NO_FLAG);	

					delete psOthersParameters[0].pszValue;
					delete psOthersParameters;
				}
				USHORT usCmp;
				for(usCmp = 0;usCmp < my_CtxDiscov->SensorsDiscov.Count;usCmp++)
				{  
					my_CtxDiscov->SensorsDiscov[usCmp]->trace();
					DEVIO_DISCOVERY_OBJECT_HANDLE	HandleDataDiscovery;
					sDevIODBStruct.psData = my_CtxDiscov->SensorsDiscov[usCmp]->psDevioData;
					if(bBloc)
					{		
						DevIOStartDiscovery(HandleBlocDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
										(e_DEVIO_Objects)	my_CtxDiscov->SensorsDiscov[usCmp]->usDataType,		//	
										sDevIODBStruct, // 
										my_CtxDiscov->SensorsDiscov[usCmp]->usNumberOfOthersParameters,			// autres paramètres découverts Version
										(PDEVIO_DISCOVERY_OTHERS_PARAMETERS) my_CtxDiscov->SensorsDiscov[usCmp]->psOthersParameters, // tableaux des paramètres découverts
										&HandleDataDiscovery,my_CtxDiscov->SensorsDiscov[usCmp]->ulInfoFlags);	
					}
					else
					{
						DevIOStartDiscovery(my_CtxDiscov->HandleEquipementDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
										(e_DEVIO_Objects)	my_CtxDiscov->SensorsDiscov[usCmp]->usDataType,		//	
										sDevIODBStruct, // 
										my_CtxDiscov->SensorsDiscov[usCmp]->usNumberOfOthersParameters,			// autres paramètres découverts Version
										(PDEVIO_DISCOVERY_OTHERS_PARAMETERS) my_CtxDiscov->SensorsDiscov[usCmp]->psOthersParameters, // tableaux des paramètres découverts
										&HandleDataDiscovery,my_CtxDiscov->SensorsDiscov[usCmp]->ulInfoFlags);
					}
					if(HandleDataDiscovery)
						DevIOStopDiscovery(HandleDataDiscovery,usError,0);
				}
				if(HandleBlocDiscovery)
					DevIOStopDiscovery(HandleBlocDiscovery,usError,0);
			}
			if(my_CtxDiscov->InputsDiscov.Count)
			{
				DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ActRepAutoDisco Nb inputs=%d",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,my_CtxDiscov->InputsDiscov.Count);
				bool bBloc=true;
				//On a des Inputs
				if(my_CtxDiscov->InputsDiscov.Count == 1)
					bBloc = false;
				_DEVIO_PSTRUCT	sDevIODBStruct;
				DEVIO_DISCOVERY_OBJECT_HANDLE	HandleBlocDiscovery=0;
				if(bBloc)
				{
					_DEVIO_BLOC sDevIOBloc;
					DEVIO_DISCOVERY_OTHERS_PARAMETERS	*psOthersParameters;
					psOthersParameters = (DEVIO_DISCOVERY_OTHERS_PARAMETERS* )new char[sizeof(DEVIO_DISCOVERY_OTHERS_PARAMETERS)* (USHORT) DEVIO_ID_PARAMETER_MAX];
					System::String ^auPrefixbloc;
					if(currentIQ->my_bTypeIQ3)
						auPrefixbloc = gcnew String("I");
					else
						auPrefixbloc = gcnew String("I/?*");
					DiscovBloc(auPrefixbloc,&sDevIOBloc,my_CtxDiscov->InputsDiscov.Count);
					sDevIODBStruct.psBloc = &sDevIOBloc;
					psOthersParameters[0].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
					psOthersParameters[0].pszValue = (PSZ) new char[(strlen("Inputs"))+1];
					if(psOthersParameters[0].pszValue)
						sprintf((PSZ) psOthersParameters[0].pszValue,"Inputs");
					DevIOStartDiscovery(	my_CtxDiscov->HandleEquipementDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
								DEVIO_BLOC,		//	
								sDevIODBStruct, // 
								1,			// autres paramètres découverts Version
								psOthersParameters, // tableaux des paramètres découverts
								&HandleBlocDiscovery,DEVIO_NO_FLAG);
					delete psOthersParameters[0].pszValue;
					delete psOthersParameters;
				}
				USHORT usCmp;
				for(usCmp = 0;usCmp < my_CtxDiscov->InputsDiscov.Count;usCmp++)
				{   
					my_CtxDiscov->InputsDiscov[usCmp]->trace();
					DEVIO_DISCOVERY_OBJECT_HANDLE	HandleDataDiscovery;
					sDevIODBStruct.psData = my_CtxDiscov->InputsDiscov[usCmp]->psDevioData;
					if(bBloc)
					{		
						DevIOStartDiscovery(HandleBlocDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
										(e_DEVIO_Objects)	my_CtxDiscov->InputsDiscov[usCmp]->usDataType,		//	
										sDevIODBStruct, // 
										my_CtxDiscov->InputsDiscov[usCmp]->usNumberOfOthersParameters,			// autres paramètres découverts Version
										(PDEVIO_DISCOVERY_OTHERS_PARAMETERS) my_CtxDiscov->InputsDiscov[usCmp]->psOthersParameters, // tableaux des paramètres découverts
										&HandleDataDiscovery,my_CtxDiscov->InputsDiscov[usCmp]->ulInfoFlags);	
					}
					else
					{
						DevIOStartDiscovery(my_CtxDiscov->HandleEquipementDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
										(e_DEVIO_Objects)	my_CtxDiscov->InputsDiscov[usCmp]->usDataType,		//	
										sDevIODBStruct, // 
										my_CtxDiscov->InputsDiscov[usCmp]->usNumberOfOthersParameters,			// autres paramètres découverts Version
										(PDEVIO_DISCOVERY_OTHERS_PARAMETERS) my_CtxDiscov->InputsDiscov[usCmp]->psOthersParameters, // tableaux des paramètres découverts
										&HandleDataDiscovery,my_CtxDiscov->InputsDiscov[usCmp]->ulInfoFlags);
					}
					// on stocke les input pour les ajouter aux historique d'alarmes
					/*ULONG HistoLinkInfoFlags = my_CtxDiscov->InputsDiscov[usCmp]->ulInfoFlags+DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM;
					System::String^ HistoLinkAddress = gcnew String((PSZ)my_CtxDiscov->InputsDiscov[usCmp]->psDevioData->sHeaderIO.aucAddress);
					System::String^ HistoLinkDescription = gcnew String(L"");
					for(USHORT x=0;x < my_CtxDiscov->InputsDiscov[usCmp]->usNumberOfOthersParameters;x++)
					{
						if(my_CtxDiscov->InputsDiscov[usCmp]->psOthersParameters[x].usID == DEVIO_ID_PARAMETER_DESCRIPTION)
							HistoLinkDescription = gcnew String((PSZ)my_CtxDiscov->InputsDiscov[usCmp]->psOthersParameters[x].pszValue);

					} 
					my_CtxDiscov->ListHistoAlarmsDescription.Add(HistoLinkDescription);
					my_CtxDiscov->ListHistoAlarmsInfoFlags.Add(HistoLinkInfoFlags);
					my_CtxDiscov->ListHistoAlarmsAddress.Add(HistoLinkAddress);
					if(HandleDataDiscovery)
						DevIOStopDiscovery(HandleDataDiscovery,usError,0);*/
				}
				if(HandleBlocDiscovery)
					DevIOStopDiscovery(HandleBlocDiscovery,usError,0);
			}
			if(my_CtxDiscov->DriversDiscov.Count)
			{
				DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ActRepAutoDisco Nb drivers=%d",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,my_CtxDiscov->DriversDiscov.Count);
				bool bBloc=true;
				//On a des Drivers
				if(my_CtxDiscov->DriversDiscov.Count == 1)
					bBloc = false;
				_DEVIO_PSTRUCT	sDevIODBStruct;
				DEVIO_DISCOVERY_OBJECT_HANDLE	HandleBlocDiscovery=0;
				if(bBloc)
				{
					_DEVIO_BLOC sDevIOBloc;
					DEVIO_DISCOVERY_OTHERS_PARAMETERS	*psOthersParameters;
					psOthersParameters = (DEVIO_DISCOVERY_OTHERS_PARAMETERS* )new char[sizeof(DEVIO_DISCOVERY_OTHERS_PARAMETERS)* (USHORT) DEVIO_ID_PARAMETER_MAX];
					System::String ^auPrefixbloc;
					if(currentIQ->my_bTypeIQ3)
						auPrefixbloc = gcnew String("D");
					else
						auPrefixbloc = gcnew String("D/?*");
					DiscovBloc(auPrefixbloc,&sDevIOBloc,my_CtxDiscov->DriversDiscov.Count);
					sDevIODBStruct.psBloc = &sDevIOBloc;
					psOthersParameters[0].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
					psOthersParameters[0].pszValue = (PSZ) new char[(strlen("Drivers"))+1];
					if(psOthersParameters[0].pszValue)
						sprintf((PSZ) psOthersParameters[0].pszValue,"Drivers");
					DevIOStartDiscovery(	my_CtxDiscov->HandleEquipementDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
								DEVIO_BLOC,		//	
								sDevIODBStruct, // 
								1,			// autres paramètres découverts Version
								psOthersParameters, // tableaux des paramètres découverts
								&HandleBlocDiscovery,DEVIO_NO_FLAG);
					delete psOthersParameters[0].pszValue;
					delete psOthersParameters;
				}
				USHORT usCmp;
				for(usCmp = 0;usCmp < my_CtxDiscov->DriversDiscov.Count;usCmp++)
				{   
					my_CtxDiscov->DriversDiscov[usCmp]->trace();
					DEVIO_DISCOVERY_OBJECT_HANDLE	HandleDataDiscovery;
					sDevIODBStruct.psData = my_CtxDiscov->DriversDiscov[usCmp]->psDevioData;
					if(bBloc)
					{		
						DevIOStartDiscovery(HandleBlocDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
										(e_DEVIO_Objects)	my_CtxDiscov->DriversDiscov[usCmp]->usDataType,		//	
										sDevIODBStruct, // 
										my_CtxDiscov->DriversDiscov[usCmp]->usNumberOfOthersParameters,			// autres paramètres découverts Version
										(PDEVIO_DISCOVERY_OTHERS_PARAMETERS) my_CtxDiscov->DriversDiscov[usCmp]->psOthersParameters, // tableaux des paramètres découverts
										&HandleDataDiscovery,my_CtxDiscov->DriversDiscov[usCmp]->ulInfoFlags);	
					}
					else
					{
						DevIOStartDiscovery(my_CtxDiscov->HandleEquipementDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
										(e_DEVIO_Objects)	my_CtxDiscov->DriversDiscov[usCmp]->usDataType,		//	
										sDevIODBStruct, // 
										my_CtxDiscov->DriversDiscov[usCmp]->usNumberOfOthersParameters,			// autres paramètres découverts Version
										(PDEVIO_DISCOVERY_OTHERS_PARAMETERS) my_CtxDiscov->DriversDiscov[usCmp]->psOthersParameters, // tableaux des paramètres découverts
										&HandleDataDiscovery,my_CtxDiscov->DriversDiscov[usCmp]->ulInfoFlags);
					}
					if(HandleDataDiscovery)
						DevIOStopDiscovery(HandleDataDiscovery,usError,0);
				}
				if(HandleBlocDiscovery)
					DevIOStopDiscovery(HandleBlocDiscovery,usError,0);
			}
			if(my_CtxDiscov->KnobsDiscov.Count)
			{
				DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ActRepAutoDisco Nb knobs=%d",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,my_CtxDiscov->KnobsDiscov.Count);
				bool bBloc=true;
				//On a des consignes
				if(my_CtxDiscov->KnobsDiscov.Count == 1)
					bBloc = false;
				_DEVIO_PSTRUCT	sDevIODBStruct;
				DEVIO_DISCOVERY_OBJECT_HANDLE	HandleBlocDiscovery=0;
				if(bBloc)
				{
					_DEVIO_BLOC sDevIOBloc;
					DEVIO_DISCOVERY_OTHERS_PARAMETERS	*psOthersParameters;
					psOthersParameters = (DEVIO_DISCOVERY_OTHERS_PARAMETERS* )new char[sizeof(DEVIO_DISCOVERY_OTHERS_PARAMETERS)* (USHORT) DEVIO_ID_PARAMETER_MAX];
					System::String ^auPrefixbloc;
					if(currentIQ->my_bTypeIQ3)
						auPrefixbloc = gcnew String("K");
					else
						auPrefixbloc = gcnew String("K/?*");
					DiscovBloc(auPrefixbloc,&sDevIOBloc,my_CtxDiscov->KnobsDiscov.Count);
					sDevIODBStruct.psBloc = &sDevIOBloc;
					sDevIODBStruct.psBloc = &sDevIOBloc;
					psOthersParameters[0].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
					psOthersParameters[0].pszValue = (PSZ) new char[(strlen("Knobs"))+1];
					if(psOthersParameters[0].pszValue)
						sprintf((PSZ) psOthersParameters[0].pszValue,"Knobs");
					DevIOStartDiscovery(	my_CtxDiscov->HandleEquipementDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
								DEVIO_BLOC,		//	
								sDevIODBStruct, // 
								1,			// autres paramètres découverts Version
								psOthersParameters, // tableaux des paramètres découverts
								&HandleBlocDiscovery,DEVIO_NO_FLAG);
					delete psOthersParameters[0].pszValue;
					delete psOthersParameters;
				}
				USHORT usCmp;
				for(usCmp = 0;usCmp < my_CtxDiscov->KnobsDiscov.Count;usCmp++)
				{   
					my_CtxDiscov->KnobsDiscov[usCmp]->trace();
					DEVIO_DISCOVERY_OBJECT_HANDLE	HandleDataDiscovery;
					sDevIODBStruct.psData = my_CtxDiscov->KnobsDiscov[usCmp]->psDevioData;
					if(bBloc)
					{		
						DevIOStartDiscovery(HandleBlocDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
										(e_DEVIO_Objects)	my_CtxDiscov->KnobsDiscov[usCmp]->usDataType,		//	
										sDevIODBStruct, // 
										my_CtxDiscov->KnobsDiscov[usCmp]->usNumberOfOthersParameters,			// autres paramètres découverts Version
										(PDEVIO_DISCOVERY_OTHERS_PARAMETERS) my_CtxDiscov->KnobsDiscov[usCmp]->psOthersParameters, // tableaux des paramètres découverts
										&HandleDataDiscovery,my_CtxDiscov->KnobsDiscov[usCmp]->ulInfoFlags);	
					}
					else
					{
						DevIOStartDiscovery(my_CtxDiscov->HandleEquipementDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
										(e_DEVIO_Objects)	my_CtxDiscov->KnobsDiscov[usCmp]->usDataType,		//	
										sDevIODBStruct, // 
										my_CtxDiscov->KnobsDiscov[usCmp]->usNumberOfOthersParameters,			// autres paramètres découverts Version
										(PDEVIO_DISCOVERY_OTHERS_PARAMETERS) my_CtxDiscov->KnobsDiscov[usCmp]->psOthersParameters, // tableaux des paramètres découverts
										&HandleDataDiscovery,my_CtxDiscov->KnobsDiscov[usCmp]->ulInfoFlags);
					}
					if(HandleDataDiscovery)
						DevIOStopDiscovery(HandleDataDiscovery,usError,0);
				}
				if(HandleBlocDiscovery)
					DevIOStopDiscovery(HandleBlocDiscovery,usError,0);
			}
			if(my_CtxDiscov->SwitchsDiscov.Count)
			{
				DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ActRepAutoDisco Nb Switchs=%d",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,my_CtxDiscov->SwitchsDiscov.Count);
				bool bBloc=true;
				//On a des Switchs
				if(my_CtxDiscov->SwitchsDiscov.Count == 1)
					bBloc = false;
				_DEVIO_PSTRUCT	sDevIODBStruct;
				DEVIO_DISCOVERY_OBJECT_HANDLE	HandleBlocDiscovery=0;
				if(bBloc)
				{
					_DEVIO_BLOC sDevIOBloc;
					DEVIO_DISCOVERY_OTHERS_PARAMETERS	*psOthersParameters;
					psOthersParameters = (DEVIO_DISCOVERY_OTHERS_PARAMETERS* )new char[sizeof(DEVIO_DISCOVERY_OTHERS_PARAMETERS)* (USHORT) DEVIO_ID_PARAMETER_MAX];
					System::String ^auPrefixbloc;
					if(currentIQ->my_bTypeIQ3)
						auPrefixbloc = gcnew String("W");
					else
						auPrefixbloc = gcnew String("W/?*");
					DiscovBloc(auPrefixbloc,&sDevIOBloc,my_CtxDiscov->SwitchsDiscov.Count);
					sDevIODBStruct.psBloc = &sDevIOBloc;
					psOthersParameters[0].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
					psOthersParameters[0].pszValue = (PSZ) new char[(strlen("Switchs"))+1];
					if(psOthersParameters[0].pszValue)
						sprintf((PSZ) psOthersParameters[0].pszValue,"Switchs");
					DevIOStartDiscovery(	my_CtxDiscov->HandleEquipementDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
								DEVIO_BLOC,		//	
								sDevIODBStruct, // 
								1,			// autres paramètres découverts Version
								psOthersParameters, // tableaux des paramètres découverts
								&HandleBlocDiscovery,DEVIO_NO_FLAG);
					delete psOthersParameters[0].pszValue;
					delete psOthersParameters;
				}
				USHORT usCmp;
				for(usCmp = 0;usCmp < my_CtxDiscov->SwitchsDiscov.Count;usCmp++)
				{   
					my_CtxDiscov->SwitchsDiscov[usCmp]->trace();
					DEVIO_DISCOVERY_OBJECT_HANDLE	HandleDataDiscovery;
					sDevIODBStruct.psData = my_CtxDiscov->SwitchsDiscov[usCmp]->psDevioData;
					if(bBloc)
					{		
						DevIOStartDiscovery(HandleBlocDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
										(e_DEVIO_Objects)	my_CtxDiscov->SwitchsDiscov[usCmp]->usDataType,		//	
										sDevIODBStruct, // 
										my_CtxDiscov->SwitchsDiscov[usCmp]->usNumberOfOthersParameters,			// autres paramètres découverts Version
										(PDEVIO_DISCOVERY_OTHERS_PARAMETERS) my_CtxDiscov->SwitchsDiscov[usCmp]->psOthersParameters, // tableaux des paramètres découverts
										&HandleDataDiscovery,my_CtxDiscov->SwitchsDiscov[usCmp]->ulInfoFlags);	
					}
					else
					{
						DevIOStartDiscovery(my_CtxDiscov->HandleEquipementDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
										(e_DEVIO_Objects)	my_CtxDiscov->SwitchsDiscov[usCmp]->usDataType,		//	
										sDevIODBStruct, // 
										my_CtxDiscov->SwitchsDiscov[usCmp]->usNumberOfOthersParameters,			// autres paramètres découverts Version
										(PDEVIO_DISCOVERY_OTHERS_PARAMETERS) my_CtxDiscov->SwitchsDiscov[usCmp]->psOthersParameters, // tableaux des paramètres découverts
										&HandleDataDiscovery,my_CtxDiscov->SwitchsDiscov[usCmp]->ulInfoFlags);
					}
					if(HandleDataDiscovery)
						DevIOStopDiscovery(HandleDataDiscovery,usError,0);
				}
				if(HandleBlocDiscovery)
					DevIOStopDiscovery(HandleBlocDiscovery,usError,0);
			}
			if(my_CtxDiscov->AL_InputsDiscov.Count)
			{
				DevIOScreenMsg(DEVIO_SCR_WHITE,"\nSite(%s|%s)::IQ(%s)::ActRepAutoDisco Nb Inputs alarms=%d",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,my_CtxDiscov->AL_InputsDiscov.Count);
				bool bBloc=true;
				//On a des alarmes sur les input
				if(my_CtxDiscov->AL_InputsDiscov.Count == 1)
					bBloc = false;
				_DEVIO_PSTRUCT	sDevIODBStruct;
				DEVIO_DISCOVERY_OBJECT_HANDLE	HandleBlocDiscovery=0;
				if(bBloc)
				{
					_DEVIO_BLOC sDevIOBloc;
					DEVIO_DISCOVERY_OTHERS_PARAMETERS	*psOthersParameters;
					psOthersParameters = (DEVIO_DISCOVERY_OTHERS_PARAMETERS* )new char[sizeof(DEVIO_DISCOVERY_OTHERS_PARAMETERS)* (USHORT) DEVIO_ID_PARAMETER_MAX];
					memset( &sDevIOBloc, 0, sizeof(sDevIOBloc) );
					sDevIOBloc.usNumberOfObjects = my_CtxDiscov->AL_InputsDiscov.Count;
					sDevIOBloc.sHeaderIO.ulPeriodicity = DEFAULT_PERIODICITY;
					if(currentIQ->my_bTypeIQ3)
						sprintf((PSZ) sDevIOBloc.sHeaderIO.aucAddress ,"I(!)");
					else
						sprintf((PSZ) sDevIOBloc.sHeaderIO.aucAddress ,"I/?*(K)");
					sDevIOBloc.sHeaderIO.usIOType = DEVIO_INPUT;
					sDevIODBStruct.psBloc = &sDevIOBloc;
					psOthersParameters[0].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
					psOthersParameters[0].pszValue = (PSZ) new char[(strlen("Inputs"))+1];
					if(psOthersParameters[0].pszValue)
						sprintf((PSZ) psOthersParameters[0].pszValue,"Inputs");
					DevIOStartDiscovery(	my_CtxDiscov->HandleEquipementDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
								DEVIO_BLOC,		//	
								sDevIODBStruct, // 
								1,			// autres paramètres découverts Version
								psOthersParameters, // tableaux des paramètres découverts
								&HandleBlocDiscovery,DEVIO_FLAG_ALARM);
					delete psOthersParameters[0].pszValue;
					delete psOthersParameters;
				}
				USHORT usCmp;
				for(usCmp = 0;usCmp < my_CtxDiscov->AL_InputsDiscov.Count;usCmp++)
				{   
					my_CtxDiscov->AL_InputsDiscov[usCmp]->trace();
					DEVIO_DISCOVERY_OBJECT_HANDLE	HandleDataDiscovery;
					sDevIODBStruct.psData = my_CtxDiscov->AL_InputsDiscov[usCmp]->psDevioData;
					if(bBloc)
					{		
						DevIOStartDiscovery(HandleBlocDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
										(e_DEVIO_Objects)	DEVIO_DATA_BOOL,		//	
										sDevIODBStruct, // 
										my_CtxDiscov->AL_InputsDiscov[usCmp]->usNumberOfOthersParameters,			// autres paramètres découverts Version
										(PDEVIO_DISCOVERY_OTHERS_PARAMETERS) my_CtxDiscov->AL_InputsDiscov[usCmp]->psOthersParameters, // tableaux des paramètres découverts
										&HandleDataDiscovery,my_CtxDiscov->AL_InputsDiscov[usCmp]->ulInfoFlags);	
					}
					else
					{
						DevIOStartDiscovery(my_CtxDiscov->HandleEquipementDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
										(e_DEVIO_Objects)	DEVIO_DATA_BOOL,		//	
										sDevIODBStruct, // 
										my_CtxDiscov->AL_InputsDiscov[usCmp]->usNumberOfOthersParameters,			// autres paramètres découverts Version
										(PDEVIO_DISCOVERY_OTHERS_PARAMETERS) my_CtxDiscov->AL_InputsDiscov[usCmp]->psOthersParameters, // tableaux des paramètres découverts
										&HandleDataDiscovery,my_CtxDiscov->AL_InputsDiscov[usCmp]->ulInfoFlags);	
					}
					// on stocke les alarmes des inputs pour les ajouter aux historique d'alarmes
					ULONG HistoLinkInfoFlags = my_CtxDiscov->AL_InputsDiscov[usCmp]->ulInfoFlags+DEVIO_FLAG_HISTORICAL;
					System::String^ HistoLinkAddress = gcnew String((PSZ)my_CtxDiscov->AL_InputsDiscov[usCmp]->psDevioData->sHeaderIO.aucAddress);
					if(currentIQ->my_bTypeIQ3)
						HistoLinkAddress = HistoLinkAddress->Replace(L"(!)",L"(S)");
					else
						HistoLinkAddress = HistoLinkAddress->Replace(L"(K)",L"(S)");
					System::String^ HistoLinkDescription = gcnew String(L"");
					for(USHORT x=0;x < my_CtxDiscov->AL_InputsDiscov[usCmp]->usNumberOfOthersParameters;x++)
					{
						if(my_CtxDiscov->AL_InputsDiscov[usCmp]->psOthersParameters[x].usID == DEVIO_ID_PARAMETER_DESCRIPTION)
							HistoLinkDescription = gcnew String((PSZ)my_CtxDiscov->AL_InputsDiscov[usCmp]->psOthersParameters[x].pszValue);

					} 
					my_CtxDiscov->ListHistoAlarmsDescription.Add(HistoLinkDescription);
					my_CtxDiscov->ListHistoAlarmsInfoFlags.Add(HistoLinkInfoFlags);
					my_CtxDiscov->ListHistoAlarmsAddress.Add(HistoLinkAddress);
					if(HandleDataDiscovery)
						DevIOStopDiscovery(HandleDataDiscovery,usError,0);
				}
				if(HandleBlocDiscovery)
					DevIOStopDiscovery(HandleBlocDiscovery,usError,0);

			}
			if(my_CtxDiscov->AL_SensorsDiscov.Count)
			{
				DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ActRepAutoDisco Nb sensor alarms=%d",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,my_CtxDiscov->AL_SensorsDiscov.Count);
				bool bBloc=true;
				//On a des alarmes sur les sensor
				if(my_CtxDiscov->AL_SensorsDiscov.Count == 1)
					bBloc = false;
				_DEVIO_PSTRUCT	sDevIODBStruct;
				DEVIO_DISCOVERY_OBJECT_HANDLE	HandleBlocDiscovery=0;
				if(bBloc)
				{
					_DEVIO_BLOC sDevIOBloc;
					DEVIO_DISCOVERY_OTHERS_PARAMETERS	*psOthersParameters;
					psOthersParameters = (DEVIO_DISCOVERY_OTHERS_PARAMETERS* )new char[sizeof(DEVIO_DISCOVERY_OTHERS_PARAMETERS)* (USHORT) DEVIO_ID_PARAMETER_MAX];
					memset( &sDevIOBloc, 0, sizeof(sDevIOBloc) );
					sDevIOBloc.usNumberOfObjects = my_CtxDiscov->AL_SensorsDiscov.Count;
					sDevIOBloc.sHeaderIO.ulPeriodicity = DEFAULT_PERIODICITY;
					if(currentIQ->my_bTypeIQ3)
						sprintf((PSZ) sDevIOBloc.sHeaderIO.aucAddress ,"S(M0,M1,M2,M3)");
					else
						sprintf((PSZ) sDevIOBloc.sHeaderIO.aucAddress ,"S/?*(M0,M1,M2,M3)");
					sDevIOBloc.sHeaderIO.usIOType = DEVIO_INPUT;
					sDevIODBStruct.psBloc = &sDevIOBloc;
					psOthersParameters[0].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
					psOthersParameters[0].pszValue = (PSZ) new char[(strlen("Sensors"))+1];
					if(psOthersParameters[0].pszValue)
						sprintf((PSZ) psOthersParameters[0].pszValue,"Sensors");
					DevIOStartDiscovery(	my_CtxDiscov->HandleEquipementDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
								DEVIO_BLOC,		//	
								sDevIODBStruct, // 
								1,			// autres paramètres découverts Version
								psOthersParameters, // tableaux des paramètres découverts
								&HandleBlocDiscovery,DEVIO_FLAG_ALARM);
					delete psOthersParameters[0].pszValue;
					delete psOthersParameters;
				}
				USHORT usCmp;
				for(usCmp = 0;usCmp < my_CtxDiscov->AL_SensorsDiscov.Count;usCmp++)
				{   
					my_CtxDiscov->AL_SensorsDiscov[usCmp]->trace();
					DEVIO_DISCOVERY_OBJECT_HANDLE	HandleDataDiscovery;
					sDevIODBStruct.psData = my_CtxDiscov->AL_SensorsDiscov[usCmp]->psDevioData;
					if(bBloc)
					{		
						DevIOStartDiscovery(HandleBlocDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
										(e_DEVIO_Objects)	DEVIO_DATA_BOOL,		//	
										sDevIODBStruct, // 
										my_CtxDiscov->AL_SensorsDiscov[usCmp]->usNumberOfOthersParameters,			// autres paramètres découverts Version
										(PDEVIO_DISCOVERY_OTHERS_PARAMETERS) my_CtxDiscov->AL_SensorsDiscov[usCmp]->psOthersParameters, // tableaux des paramètres découverts
										&HandleDataDiscovery,my_CtxDiscov->AL_SensorsDiscov[usCmp]->ulInfoFlags);	
					}
					else
					{
						DevIOStartDiscovery(my_CtxDiscov->HandleEquipementDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
										(e_DEVIO_Objects)	DEVIO_DATA_BOOL,		//	
										sDevIODBStruct, // 
										my_CtxDiscov->AL_SensorsDiscov[usCmp]->usNumberOfOthersParameters,			// autres paramètres découverts Version
										(PDEVIO_DISCOVERY_OTHERS_PARAMETERS) my_CtxDiscov->AL_SensorsDiscov[usCmp]->psOthersParameters, // tableaux des paramètres découverts
										&HandleDataDiscovery,my_CtxDiscov->AL_SensorsDiscov[usCmp]->ulInfoFlags);	
					}
					// on stocke les alarmes des sensor pour les ajouter aux historique d'alarmes
					ULONG HistoLinkInfoFlags = my_CtxDiscov->AL_SensorsDiscov[usCmp]->ulInfoFlags+DEVIO_FLAG_HISTORICAL;
					System::String^ HistoLinkAddress = gcnew String((PSZ)my_CtxDiscov->AL_SensorsDiscov[usCmp]->psDevioData->sHeaderIO.aucAddress);
					System::String^ HistoLinkDescription = gcnew String(L"");
					for(USHORT x=0;x < my_CtxDiscov->AL_SensorsDiscov[usCmp]->usNumberOfOthersParameters;x++)
					{
						if(my_CtxDiscov->AL_SensorsDiscov[usCmp]->psOthersParameters[x].usID == DEVIO_ID_PARAMETER_DESCRIPTION)
							HistoLinkDescription = gcnew String((PSZ)my_CtxDiscov->AL_SensorsDiscov[usCmp]->psOthersParameters[x].pszValue);

					} 
					my_CtxDiscov->ListHistoAlarmsDescription.Add(HistoLinkDescription);
					my_CtxDiscov->ListHistoAlarmsInfoFlags.Add(HistoLinkInfoFlags);
					my_CtxDiscov->ListHistoAlarmsAddress.Add(HistoLinkAddress);
					if(HandleDataDiscovery)
						DevIOStopDiscovery(HandleDataDiscovery,usError,0);
				}
				if(HandleBlocDiscovery)
					DevIOStopDiscovery(HandleBlocDiscovery,usError,0);
			}
			if(my_CtxDiscov->AL_DriversDiscov.Count)
			{
				DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ActRepAutoDisco Nb alarms drivers=%d",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,my_CtxDiscov->AL_DriversDiscov.Count);
				bool bBloc=true;
				//On a des alarmes sur les drivers
				if(my_CtxDiscov->AL_DriversDiscov.Count == 1)
					bBloc = false;
				_DEVIO_PSTRUCT	sDevIODBStruct;
				DEVIO_DISCOVERY_OBJECT_HANDLE	HandleBlocDiscovery=0;
				if(bBloc)
				{
					_DEVIO_BLOC sDevIOBloc;
					DEVIO_DISCOVERY_OTHERS_PARAMETERS	*psOthersParameters;
					psOthersParameters = (DEVIO_DISCOVERY_OTHERS_PARAMETERS* )new char[sizeof(DEVIO_DISCOVERY_OTHERS_PARAMETERS)* (USHORT) DEVIO_ID_PARAMETER_MAX];
					memset( &sDevIOBloc, 0, sizeof(sDevIOBloc) );
					sDevIOBloc.usNumberOfObjects = my_CtxDiscov->AL_DriversDiscov.Count;
					sDevIOBloc.sHeaderIO.ulPeriodicity = DEFAULT_PERIODICITY;
					if(currentIQ->my_bTypeIQ3)
						sprintf((PSZ) sDevIOBloc.sHeaderIO.aucAddress ,"D(m1(S),r1(S))");
					else
						sprintf((PSZ) sDevIOBloc.sHeaderIO.aucAddress ,"D/?*(M0,M1,M2,M3)");
					sDevIOBloc.sHeaderIO.usIOType = DEVIO_INPUT;
					sDevIODBStruct.psBloc = &sDevIOBloc;
					psOthersParameters[0].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
					psOthersParameters[0].pszValue = (PSZ) new char[(strlen("Drivers"))+1];
					if(psOthersParameters[0].pszValue)
						sprintf((PSZ) psOthersParameters[0].pszValue,"Drivers");
					DevIOStartDiscovery(	my_CtxDiscov->HandleEquipementDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
								DEVIO_BLOC,		//	
								sDevIODBStruct, // 
								1,			// autres paramètres découverts Version
								psOthersParameters, // tableaux des paramètres découverts
								&HandleBlocDiscovery,DEVIO_FLAG_ALARM);
					delete psOthersParameters[0].pszValue;
					delete psOthersParameters;
				}
				USHORT usCmp;
				for(usCmp = 0;usCmp < my_CtxDiscov->AL_DriversDiscov.Count;usCmp++)
				{   
					my_CtxDiscov->AL_DriversDiscov[usCmp]->trace();
					DEVIO_DISCOVERY_OBJECT_HANDLE	HandleDataDiscovery;
					sDevIODBStruct.psData = my_CtxDiscov->AL_DriversDiscov[usCmp]->psDevioData;
					if(bBloc)
					{		
						DevIOStartDiscovery(HandleBlocDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
										(e_DEVIO_Objects)	DEVIO_DATA_BOOL,		//	
										sDevIODBStruct, // 
										my_CtxDiscov->AL_DriversDiscov[usCmp]->usNumberOfOthersParameters,			// autres paramètres découverts Version
										(PDEVIO_DISCOVERY_OTHERS_PARAMETERS) my_CtxDiscov->AL_DriversDiscov[usCmp]->psOthersParameters, // tableaux des paramètres découverts
										&HandleDataDiscovery,my_CtxDiscov->AL_DriversDiscov[usCmp]->ulInfoFlags);
					}
					else
					{
						DevIOStartDiscovery(my_CtxDiscov->HandleEquipementDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
										(e_DEVIO_Objects)	DEVIO_DATA_BOOL,		//	
										sDevIODBStruct, // 
										my_CtxDiscov->AL_DriversDiscov[usCmp]->usNumberOfOthersParameters,			// autres paramètres découverts Version
										(PDEVIO_DISCOVERY_OTHERS_PARAMETERS) my_CtxDiscov->AL_DriversDiscov[usCmp]->psOthersParameters, // tableaux des paramètres découverts
										&HandleDataDiscovery,my_CtxDiscov->AL_DriversDiscov[usCmp]->ulInfoFlags);
					}
					// on stocke les alarmes des driver pour les ajouter aux historique d'alarmes
					ULONG HistoLinkInfoFlags = my_CtxDiscov->AL_DriversDiscov[usCmp]->ulInfoFlags+DEVIO_FLAG_HISTORICAL;
					System::String^ HistoLinkAddress = gcnew String((PSZ)my_CtxDiscov->AL_DriversDiscov[usCmp]->psDevioData->sHeaderIO.aucAddress);
					System::String^ HistoLinkDescription = gcnew String(L"");
					for(USHORT x=0;x < my_CtxDiscov->AL_DriversDiscov[usCmp]->usNumberOfOthersParameters;x++)
					{
						if(my_CtxDiscov->AL_DriversDiscov[usCmp]->psOthersParameters[x].usID == DEVIO_ID_PARAMETER_DESCRIPTION)
							HistoLinkDescription = gcnew String((PSZ)my_CtxDiscov->AL_DriversDiscov[usCmp]->psOthersParameters[x].pszValue);

					} 
					my_CtxDiscov->ListHistoAlarmsDescription.Add(HistoLinkDescription);
					my_CtxDiscov->ListHistoAlarmsInfoFlags.Add(HistoLinkInfoFlags);
					my_CtxDiscov->ListHistoAlarmsAddress.Add(HistoLinkAddress);
					if(HandleDataDiscovery)
						DevIOStopDiscovery(HandleDataDiscovery,usError,0);
				}
				if(HandleBlocDiscovery)
					DevIOStopDiscovery(HandleBlocDiscovery,usError,0);
			}
			if(my_CtxDiscov->PlotsDiscov.Count)
			{
				DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ActRepAutoDisco Nb Plots=%d",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,my_CtxDiscov->PlotsDiscov.Count);
				_DEVIO_PSTRUCT	sDevIODBStruct;
				//correction BUG doublon IHDC vu par Anthony
				List<System::String^> ListNodoublon;
				ListNodoublon.Clear();
				for(USHORT usCmp = 0;usCmp < my_CtxDiscov->PlotsDiscov.Count;usCmp++)
				{
					my_CtxDiscov->PlotsDiscov[usCmp]->trace();
					DEVIO_DISCOVERY_OBJECT_HANDLE	HandlehistoricalDiscovery;
					DEVIO_DISCOVERY_OBJECT_HANDLE	HandlehistoricallinkDiscovery;
					

					if(my_CtxDiscov->PlotsDiscov[usCmp]->psDevioData)
					{
						DEVIO_DISCOVERY_OBJECT_HANDLE	HandleDataDiscovery;
						sDevIODBStruct.psData = my_CtxDiscov->PlotsDiscov[usCmp]->psDevioData;
						System::String^add= gcnew System::String((PSZ)sDevIODBStruct.psData->sHeaderIO.aucAddress); 
						if(!ListNodoublon.Contains(add))
						{
							DevIOStartDiscovery(my_CtxDiscov->HandleEquipementDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
												(e_DEVIO_Objects)	my_CtxDiscov->PlotsDiscov[usCmp]->usDataType,		//	
											sDevIODBStruct, // 
											my_CtxDiscov->PlotsDiscov[usCmp]->usNumberOfOthersParameters,			// autres paramètres découverts Version
											my_CtxDiscov->PlotsDiscov[usCmp]->psOthersParameters, // tableaux des paramètres découverts
											&HandleDataDiscovery,my_CtxDiscov->PlotsDiscov[usCmp]->ulInfoFlags);

							if(HandleDataDiscovery)
								DevIOStopDiscovery(HandleDataDiscovery,usError,0);
							ListNodoublon.Add(add);
						}
					}

					sDevIODBStruct.psHistorical = my_CtxDiscov->PlotsDiscov[usCmp]->psDevioHisto;
					DevIOStartDiscovery(my_CtxDiscov->HandleEquipementDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
										(e_DEVIO_Objects)	DEVIO_DATA_HISTORICAL,		//	
										sDevIODBStruct, // 
										0,			// autres paramètres découverts Version
										NULL, // tableaux des paramètres découverts
										&HandlehistoricalDiscovery,DEVIO_NO_FLAG);
					if(HandlehistoricalDiscovery)
					{
						sDevIODBStruct.psHistoricalLink = my_CtxDiscov->PlotsDiscov[usCmp]->psDevIOHistoricalLink;
						DevIOStartDiscovery(HandlehistoricalDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
										(e_DEVIO_Objects)	DEVIO_LINK_HISTORICAL,		//	
										sDevIODBStruct, // 
										my_CtxDiscov->PlotsDiscov[usCmp]->usNumberOfOthersParameters,			// autres paramètres découverts Version
										my_CtxDiscov->PlotsDiscov[usCmp]->psOthersParameters, // tableaux des paramètres découverts
										&HandlehistoricallinkDiscovery,my_CtxDiscov->PlotsDiscov[usCmp]->ulInfoFlags);
						if(HandlehistoricallinkDiscovery)
							DevIOStopDiscovery(HandlehistoricallinkDiscovery,usError,0);
						DevIOStopDiscovery(HandlehistoricalDiscovery,usError,0);
					}
				}
			}
			// on créer l'historique d'alarme
			my_CtxDiscov->CreateHistoAlarmsBlocData();
			my_CtxDiscov->CreateHistoAlarms();
			// on créer des données non demandées par l'AD
			CreateDataBonus(my_CtxDiscov);
			if(my_CtxDiscov->HandleEquipementDiscovery)
				DevIOStopDiscovery(my_CtxDiscov->HandleEquipementDiscovery,usError,0);
			pSrvdiscovery->sHeader.sStatus.usEquipment = usError;
			my_ReqRealTime->FreeRequest();
			my_ReqRealTime = nullptr;
			my_CtxDiscov->Free();
			my_CtxDiscov = nullptr;
			iEvt = this->GetEvtReqCnxDcnx();
			if(iEvt == DEVIO_STATEMACHINE_OK)
			{
				iEvt = this->GetEvtReqRealTime();	
			}
		}
		else
		{ //il reste du boulot pour l'AD en cours
			iEvt = EVT_AUTO_DISCO_NEXT;
		}
	}
	else
	{
		//ERREUR donc on fait rien!! on retourne 
		if(my_CtxDiscov->HandleEquipementDiscovery)
			DevIOStopDiscovery(my_CtxDiscov->HandleEquipementDiscovery,usError,0);
		pSrvdiscovery->sHeader.sStatus.usEquipment = usError;
		my_ReqRealTime->FreeRequest();
		my_ReqRealTime = nullptr;
		if(my_CtxDiscov != nullptr)
			my_CtxDiscov->Free();
		my_CtxDiscov = nullptr;
		iEvt = this->GetEvtReqCnxDcnx();
		if(iEvt == DEVIO_STATEMACHINE_OK)
		{
			iEvt = this->GetEvtReqRealTime();	
		}
	}
return iEvt;
};

void ProgContext::ChangeIn00(PDEVIO_TIME_ZONE_FILE_ORDER psZoneFileOrder)
{
	PDEVIO_TIME_ZONE_PLANNING pPlanning = psZoneFileOrder->pFirstPlanning; 
	while(	pPlanning 	)
	{
		PDEVIO_TIME_ZONE_DAY pDay = pPlanning->pFirstDay;
		while(pDay)
		{
			PDEVIO_TIME_ZONE_TIME_PERIOD pPeriod =  pDay->pFirstTimePeriod;
			while(pPeriod)
			{
				if((pPeriod->usStartHour == 24)&&
				   (pPeriod->usStopHour == 24)	)
				{
					DevIOScreenMsg(DEVIO_SCR_GREEN,"\nChangeIn00 PERIOD VIDE");
					pPeriod->usStartHour = 0;
					pPeriod->usStopHour = 0;
					pPeriod->usStartMinute = 0;
					pPeriod->usStopMinute = 0;
				}
				pPeriod = pPeriod->pNextTimePeriod;
			}
			pDay = pDay->pNextDay;
		}
		PDEVIO_TIME_ZONE_EXCEPTION_PERIOD pExeption = pPlanning->pFirstExceptionPeriod;
		while(pExeption)
		{
			PDEVIO_TIME_ZONE_DAY pDayEx = pExeption->pFirstDay;
			while(pDayEx)
			{
				PDEVIO_TIME_ZONE_TIME_PERIOD pPeriod =  pDayEx->pFirstTimePeriod;
				while(pPeriod)
				{
					if(	(pPeriod->usStartHour == 24)&&
						(pPeriod->usStopHour == 24)	)
					{
						DevIOScreenMsg(DEVIO_SCR_GREEN,"\nChangeIn00 PERIOD VIDE");
						pPeriod->usStartHour = 0;
						pPeriod->usStopHour =	0;
						pPeriod->usStartMinute = 0;
						pPeriod->usStopMinute = 0;
					}
					pPeriod = pPeriod->pNextTimePeriod;
				}
				pDayEx = pDayEx->pNextDay;
			}
			pExeption = pExeption->pNextExceptionPeriod;
		}
		pPlanning = pPlanning->pNextPlanning;
	}
}

void ProgContext::ChangeIn24(PDEVIO_TIME_ZONE_FILE_ORDER psZoneFileOrder)
{
	PDEVIO_TIME_ZONE_PLANNING pPlanning = psZoneFileOrder->pFirstPlanning; 
	while(	pPlanning 	)
	{
		PDEVIO_TIME_ZONE_DAY pDay = pPlanning->pFirstDay;
		while(pDay)
		{
			PDEVIO_TIME_ZONE_TIME_PERIOD pPeriod =  pDay->pFirstTimePeriod;
			while(pPeriod)
			{
				if((pPeriod->usStartHour == 0)&&
					   (pPeriod->usStartMinute == 0)&&
					   (pPeriod->usStopHour == 0)&&
					   (pPeriod->usStopMinute == 0)	)
				{
					DevIOScreenMsg(DEVIO_SCR_GREEN,"\nChangeIn24 PERIOD VIDE");
						pPeriod->usStartHour = 24;
						pPeriod->usStopHour = 24;
						pPeriod->usStartMinute = 0;
						pPeriod->usStopMinute = 0;
				}
				pPeriod = pPeriod->pNextTimePeriod;
			}
			pDay = pDay->pNextDay;
		}
		PDEVIO_TIME_ZONE_EXCEPTION_PERIOD pExeption = pPlanning->pFirstExceptionPeriod;
		while(pExeption)
		{
			PDEVIO_TIME_ZONE_DAY pDayEx = pExeption->pFirstDay;
			while(pDayEx)
			{
				PDEVIO_TIME_ZONE_TIME_PERIOD pPeriod =  pDayEx->pFirstTimePeriod;
				while(pPeriod)
				{
					if((pPeriod->usStartHour == 0)&&
					   (pPeriod->usStartMinute == 0)&&
					   (pPeriod->usStopHour == 0)&&
					   (pPeriod->usStopMinute == 0)	)
					{
						DevIOScreenMsg(DEVIO_SCR_GREEN,"\nChangeIn24 PERIOD VIDE");
						pPeriod->usStartHour = 24;
						pPeriod->usStopHour = 24;
						pPeriod->usStartMinute = 0;
						pPeriod->usStopMinute = 0;
					}
					pPeriod = pPeriod->pNextTimePeriod;
				}
				pDayEx = pDayEx->pNextDay;
			}
			pExeption = pExeption->pNextExceptionPeriod;
		}
		pPlanning = pPlanning->pNextPlanning;
	}
}

bool ProgContext::CurrentPartNext()
{
	bool bLast = TRUE;
	if(this->psCurrentPlanningDayTimePeriod)
	{
		//si on avait traiter une periode on regarde si il y en a une autre!
		if(this->psCurrentPlanningDayTimePeriod->pNextTimePeriod)
		{
			//on traitera la suivante
			PDEVIO_TIME_ZONE_TIME_PERIOD psPlanningDayTimePeriod = this->psCurrentPlanningDayTimePeriod->pNextTimePeriod;
			this->psCurrentPlanningDayTimePeriod = psPlanningDayTimePeriod;
			bLast = FALSE;
			DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCurrentPartNext is this->psCurrentPlanningDayTimePeriod->pNextTimePeriod Ln6925");
		}
		if((this->psCurrentPlanningDay->pNextDay)&&(bLast)) //sinon il n'y avait plus de periode pour ce jour on regarde si on à une pour les jour suivant
		{
			this->psCurrentPlanningDayTimePeriod = 0;
			do
			{			
				//on traite le jour suivant
				PDEVIO_TIME_ZONE_DAY	psPlanningDay = this->psCurrentPlanningDay->pNextDay;
				this->psCurrentPlanningDay = psPlanningDay;
				if(this->psCurrentPlanningDay)
				{
					DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCurrentPartNext Day is %d Ln6938",this->psCurrentPlanningDay->eIDDay);
					if(this->psCurrentPlanningDay->usNbTimePeriods)
					{
						this->psCurrentPlanningDayTimePeriod = this->psCurrentPlanningDay->pFirstTimePeriod;
						bLast = FALSE;
						DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCurrentPartNext is this->psCurrentPlanningDay->pFirstTimePeriod Ln6943");
					}
				}
			}while( (this->psCurrentPlanningDay != 0)&&
					(bLast)	);
		}
		if((this->psCurrentPlanning->usNbExceptionPeriods)&&(bLast)) // sinon meme plus de jour on regarde les exeptions
		{
			this->psCurrentPlanningDay = 0;
			this->psCurrentPlanningDayTimePeriod = 0;
			this->psCurrentPlanningException = this->psCurrentPlanning->pFirstExceptionPeriod;
			do
			{
				if(this->psCurrentPlanningException->usNbDays)
				{
					this->psCurrentPlanningExceptionDay = this->psCurrentPlanningException->pFirstDay;
					do
					{
						if(this->psCurrentPlanningExceptionDay->usNbTimePeriods)
						{
							bLast = FALSE;
							this->psCurrentPlanningExceptionDayTimePeriod = this->psCurrentPlanningExceptionDay->pFirstTimePeriod;
							DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCurrentPartNext is this->psCurrentPlanningExceptionDay->pFirstTimePeriod Ln6965");
						}
						if(bLast)
						{
							PDEVIO_TIME_ZONE_DAY psPlanningExceptionDay = this->psCurrentPlanningExceptionDay->pNextDay;
							this->psCurrentPlanningExceptionDay = psPlanningExceptionDay;
						}
					}while(	(bLast)&&
							(this->psCurrentPlanningExceptionDay != 0)	);	
				}
				if(bLast) // On a rien trouvé on passe à l'exeption suivante!
				{
					PDEVIO_TIME_ZONE_EXCEPTION_PERIOD psPlanningException = this->psCurrentPlanningException->pNextExceptionPeriod;
					this->psCurrentPlanningException = psPlanningException;
				}
			}while((bLast)&&
			   (this->psCurrentPlanningException != 0)	);	
		}
		if((this->psCurrentPlanning->pNextPlanning)&&(bLast))
		{
			do 
			{
				DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCurrentPartNext pNextPlanning Ln6989");
				PDEVIO_TIME_ZONE_PLANNING psPlaning = this->psCurrentPlanning->pNextPlanning;
				this->psCurrentPlanning = psPlaning;
				if(this->psCurrentPlanning)
				{
					this->psCurrentPlanningDay = 0;
					this->psCurrentPlanningDayTimePeriod = 0;
					this->psCurrentPlanningException = 0;
					this->psCurrentPlanningExceptionDay = 0;
					this->psCurrentPlanningExceptionDayTimePeriod = 0;
					if(this->psCurrentPlanning->usNbDays)
					{
						this->psCurrentPlanningDay = this->psCurrentPlanning->pFirstDay;
						DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCurrentPartNext pFirstDay Ln7003");
						do
						{						
							if(this->psCurrentPlanningDay->usNbTimePeriods)
							{
								bLast = FALSE;
								this->psCurrentPlanningDayTimePeriod = this->psCurrentPlanningDay->pFirstTimePeriod;
								DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCurrentPartNext is this->psCurrentPlanningDay->pFirstTimePeriod Ln7011");
							}
							if(bLast)
							{
								PDEVIO_TIME_ZONE_DAY	psPlanningDay = this->psCurrentPlanningDay->pNextDay;
								DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCurrentPartNext pNextDay Ln7016");
								this->psCurrentPlanningDay = psPlanningDay;
							}
						}while((bLast)&&
							   (this->psCurrentPlanningDay != 0)	);
					}
					if(bLast)
					{
						this->psCurrentPlanningDay = 0;
						this->psCurrentPlanningDayTimePeriod = 0;
						if(this->psCurrentPlanning->usNbExceptionPeriods)
						{
							this->psCurrentPlanningException = this->psCurrentPlanning->pFirstExceptionPeriod;
							DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCurrentPartNext pFirstExceptionPeriod Ln7031");
							do
							{
								if(this->psCurrentPlanningException->usNbDays)
								{
									this->psCurrentPlanningExceptionDay = this->psCurrentPlanningException->pFirstDay;
									DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCurrentPartNext pFirstDay Ln7037");
									do
									{
										if(this->psCurrentPlanningExceptionDay->usNbTimePeriods)
										{
											bLast = FALSE;
											this->psCurrentPlanningExceptionDayTimePeriod = this->psCurrentPlanningExceptionDay->pFirstTimePeriod;
											DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCurrentPartNext is this->psCurrentPlanningExceptionDay->pFirstTimePeriod Ln7044");
										}
										if(bLast)
										{
											PDEVIO_TIME_ZONE_DAY psPlanningExceptionDay = this->psCurrentPlanningExceptionDay->pNextDay;
											this->psCurrentPlanningExceptionDay = psPlanningExceptionDay;
											DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCurrentPartNext pNextDay Ln7050");
										}
									}while(	(bLast)&&
											(this->psCurrentPlanningExceptionDay != 0)	);
									if(this->psCurrentPlanningExceptionDay == 0)
									{
										PDEVIO_TIME_ZONE_EXCEPTION_PERIOD psPlanningException = this->psCurrentPlanningException->pNextExceptionPeriod;
										DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCurrentPartNext pNextExceptionPeriod Ln7058");
										this->psCurrentPlanningException = psPlanningException;
									}
								}
								else
								{
									PDEVIO_TIME_ZONE_EXCEPTION_PERIOD psPlanningException = this->psCurrentPlanningException->pNextExceptionPeriod;
									DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCurrentPartNext pNextExceptionPeriod Ln7066");
									this->psCurrentPlanningException = psPlanningException;
								}
							}while((bLast)&&
							   (this->psCurrentPlanningException != 0)	);
						}
					}
				}	
			}while( (this->psCurrentPlanningDayTimePeriod == 0)&&
					(this->psCurrentPlanningExceptionDayTimePeriod == 0)&&
					(this->psCurrentPlanning != 0));
		}
	}
	else if(this->psCurrentPlanningExceptionDayTimePeriod)
	{
		//si on avait traiter une periode on regarde si il y en a une autre!
		if(this->psCurrentPlanningExceptionDayTimePeriod->pNextTimePeriod)
		{
			//on traitera la suivante
			PDEVIO_TIME_ZONE_TIME_PERIOD psPlanningExceptionDayTimePeriod = this->psCurrentPlanningExceptionDayTimePeriod->pNextTimePeriod;
			DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCurrentPartNext this->psCurrentPlanningExceptionDayTimePeriod->pNextTimePeriod Ln7092");
			this->psCurrentPlanningExceptionDayTimePeriod = psPlanningExceptionDayTimePeriod;
			bLast = FALSE;
		}
		if((this->psCurrentPlanningExceptionDay->pNextDay)&&(bLast)) //sinon il n'y avait plus de periode pour ce jour on regarde si on à une pour les jour suivant
		{
			do
			{
				//on traite le jour suivant
				DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCurrentPartNext pNextDay Ln7101");
				PDEVIO_TIME_ZONE_DAY	PlanningExceptionDay = this->psCurrentPlanningExceptionDay->pNextDay;			
				this->psCurrentPlanningExceptionDay = PlanningExceptionDay;
				if(this->psCurrentPlanningExceptionDay)
				{
					if(this->psCurrentPlanningExceptionDay->usNbTimePeriods)
					{
						this->psCurrentPlanningExceptionDayTimePeriod = this->psCurrentPlanningExceptionDay->pFirstTimePeriod;
						bLast = FALSE;
						DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCurrentPartNext this->psCurrentPlanningExceptionDay->pFirstTimePeriod Ln7111");
					}
				}
			}while( (this->psCurrentPlanningExceptionDay != 0)&&
					(bLast)	);
		}
		if((this->psCurrentPlanningException->pNextExceptionPeriod)&&(bLast)) //sinon il n'y avait plus de periode pour exception
		{
			do 
			{
				DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCurrentPartNext pNextExceptionPeriod Ln7121");
				PDEVIO_TIME_ZONE_EXCEPTION_PERIOD psPlanningException = this->psCurrentPlanningException->pNextExceptionPeriod;
				this->psCurrentPlanningException = psPlanningException;
				if(this->psCurrentPlanningException)
				{
					if(this->psCurrentPlanningException->usNbDays)
					{
						this->psCurrentPlanningExceptionDay = this->psCurrentPlanningException->pFirstDay;
						DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCurrentPartNext pFirstDay Ln7129");
						do
						{
							if(this->psCurrentPlanningExceptionDay->usNbTimePeriods)
							{
								bLast = FALSE;
								this->psCurrentPlanningExceptionDayTimePeriod = this->psCurrentPlanningExceptionDay->pFirstTimePeriod;
								DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCurrentPartNext this->psCurrentPlanningExceptionDay->pFirstTimePeriod Ln7136");
							}
							if(bLast)
							{
								DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCurrentPartNext pNextDay Ln7140");
								PDEVIO_TIME_ZONE_DAY psPlanningExceptionDay = this->psCurrentPlanningExceptionDay->pNextDay;
								this->psCurrentPlanningExceptionDay = psPlanningExceptionDay;
							}
						}while(	(bLast)&&
								(this->psCurrentPlanningExceptionDay != 0)	);
					}
				}
			}while( (this->psCurrentPlanningException != 0)&&
					(bLast)	);
		}
		if((this->psCurrentPlanning->pNextPlanning)&&(bLast))
		{
			do 
			{
				DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCurrentPartNext pNextPlanning Ln7158");
				PDEVIO_TIME_ZONE_PLANNING psPlaning = this->psCurrentPlanning->pNextPlanning;
				this->psCurrentPlanning = psPlaning;
				if(this->psCurrentPlanning)
				{
					DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCurrentPartNext name %s Ln7163",this->psCurrentPlanning->achName);
					DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCurrentPartNext usNbDays %d Ln7164",this->psCurrentPlanning->usNbDays);
					DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCurrentPartNext usNbExceptionPeriods %d Ln7165",this->psCurrentPlanning->usNbExceptionPeriods);
					this->psCurrentPlanningDay = 0;
					this->psCurrentPlanningDayTimePeriod = 0;
					this->psCurrentPlanningException = 0;
					this->psCurrentPlanningExceptionDay = 0;
					this->psCurrentPlanningExceptionDayTimePeriod = 0;
					if(this->psCurrentPlanning->usNbDays)
					{
						this->psCurrentPlanningDay = this->psCurrentPlanning->pFirstDay;
						DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCurrentPartNext pFirstDay Ln7175");
						do
						{
							if(this->psCurrentPlanningDay->usNbTimePeriods)
							{
								bLast = FALSE;
								this->psCurrentPlanningDayTimePeriod = this->psCurrentPlanningDay->pFirstTimePeriod;
								DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCurrentPartNext this->psCurrentPlanningDay->pFirstTimePeriod Ln7182");
							}
							if(bLast)
							{
								DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCurrentPartNext pNextDay Ln7186");
								PDEVIO_TIME_ZONE_DAY	psPlanningDay = this->psCurrentPlanningDay->pNextDay;
								this->psCurrentPlanningDay = psPlanningDay;
							}
						}while((bLast)&&
							   (this->psCurrentPlanningDay != 0)	);
					}
					if(bLast)
					{
						this->psCurrentPlanningDay = 0;
						this->psCurrentPlanningDayTimePeriod = 0;
						if(this->psCurrentPlanning->usNbExceptionPeriods)
						{
							this->psCurrentPlanningException = this->psCurrentPlanning->pFirstExceptionPeriod;
							DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCurrentPartNext pFirstExceptionPeriod Ln7202");
							do
							{
								if(this->psCurrentPlanningException->usNbDays)
								{
									this->psCurrentPlanningExceptionDay = this->psCurrentPlanningException->pFirstDay;
									DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCurrentPartNext pFirstDay Ln7208");
									do
									{
										if(this->psCurrentPlanningExceptionDay->usNbTimePeriods)
										{
											DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCurrentPartNext this->psCurrentPlanningExceptionDay->pFirstTimePeriod Ln7213");
											bLast = FALSE;
											this->psCurrentPlanningExceptionDayTimePeriod = this->psCurrentPlanningExceptionDay->pFirstTimePeriod;
										}
										if(bLast)
										{
											PDEVIO_TIME_ZONE_DAY psPlanningExceptionDay = this->psCurrentPlanningExceptionDay->pNextDay;
											this->psCurrentPlanningExceptionDay = psPlanningExceptionDay;
											DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCurrentPartNext pNextDay Ln7221");
										}
									}while(	(bLast)&&
											(this->psCurrentPlanningExceptionDay != 0)	);
									if(this->psCurrentPlanningExceptionDay == 0)
									{
										PDEVIO_TIME_ZONE_EXCEPTION_PERIOD psPlanningException = this->psCurrentPlanningException->pNextExceptionPeriod;
										DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCurrentPartNext pNextExceptionPeriod Ln7229");
										this->psCurrentPlanningException = psPlanningException;
									}
								}
								else
								{
									DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCurrentPartNext pNextExceptionPeriod Ln7236");
									PDEVIO_TIME_ZONE_EXCEPTION_PERIOD psPlanningException = this->psCurrentPlanningException->pNextExceptionPeriod;
									this->psCurrentPlanningException = psPlanningException;
								}
							}while((bLast)&&
							   (this->psCurrentPlanningException != 0)	);
						}
					}			
				}
			}while( (bLast)&&
					(this->psCurrentPlanning != 0));
		}
	}	
	DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCurrentPartNext bLast ::%d Ln7257",bLast);
	return bLast;
}

VOID ExtractHourMinutes(System::String^ strHour,PUSHORT pusHour,PUSHORT pusMinute)
{
	array<Char>^ChampsSep = {':'};
	System::String^ strHour2 = strHour->Trim();
	cli::array<System::String^,1> ^ArrayChamps = strHour2->Split(ChampsSep,StringSplitOptions::RemoveEmptyEntries);	
	//par default heure invalide
	*pusHour = 24;
	*pusMinute = 0;
	if(ArrayChamps->Length == 2)
	{
		try
		{
			*pusHour = Convert::ToUInt16(ArrayChamps[0]);
			*pusMinute = Convert::ToUInt16(ArrayChamps[1]);
		}
		catch( Exception^ )
		{
		}
	}
}

USHORT ProgContext::CountPH(PDEVIO_SRV_FILE pSrvFile, System::String^ DataReceive)
{
	USHORT usError = DEVIO_NO_DATA;
	PDEVIO_TIME_ZONE_FILE_ORDER			psZoneFileOrder = *ppsZoneFileOrderWrite;
	array<System::String^,1> ^strings = {"),"};
	cli::array<System::String^,1> ^ArrayProg = DataReceive->Split(strings,StringSplitOptions::RemoveEmptyEntries);
	if(ArrayProg->Length > 0)
	{
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\ndecodeProgIQ3 DevIOTimeZoneReadFile with: %s",(PCSTR)pSrvFile->sFile.aucDirFileSource);
		int iCmp;
		for(iCmp = 0;iCmp < ArrayProg->Length; iCmp++)
		{
			array<Char>^ChampsSep = {'(',',',')'};
			cli::array<System::String^,1> ^ArrayChamps = ArrayProg[iCmp]->Split(ChampsSep,StringSplitOptions::RemoveEmptyEntries);		
			if(ArrayChamps->Length > 1)
			{
				if(	(ArrayChamps[0]->Contains(L"Z"))&&
					(ArrayChamps[0]->Length > 1)	)
				{
					usError = DEVIO_OK;
					System::String ^discoveryPlanning;
					discoveryPlanning = ArrayChamps[0]+ L"(*)";
					ListDiscoveryIq3Ph.Add(discoveryPlanning);
				}
			}
		}		
	}
	return usError;
}

USHORT ProgContext::DecodePhIQ3V3(PDEVIO_SRV_FILE pSrvFile, System::String^ DataReceive)
{
	USHORT usError = DEVIO_NO_DATA;
	PDEVIO_TIME_ZONE_FILE_ORDER			psZoneFileOrder = *ppsZoneFileOrderWrite;
	PIQ3_TIME_ZONE_PLANNINGS  pPlannings = NULL;
	PIQ3_TIME_ZONE_PLANNING   pPlanning =  NULL;
	PIQ3_TIME_ZONE_DAY        pDay = NULL;
	PIQ3_TIME_ZONE_INSTANT    pInstant = NULL;
	PIQ3_TIME_ZONE_EXCEPTION_PERIOD pExceptionPeriod = NULL;
	if(!psZoneFileOrder)
		return DEVIO_SYSTEM_ERROR;
	pPlannings = (PIQ3_TIME_ZONE_PLANNINGS) psZoneFileOrder->pPlanningsV2;
	if(!pPlannings)
	{
		pPlannings = IQ3AllocPlannings();
		if(!pPlannings)
			return DEVIO_SYSTEM_ERROR;
		psZoneFileOrder->pPlanningsV2 = pPlannings;
	}
	array<System::String^,1> ^strings = {"),"};
	cli::array<System::String^,1> ^ArrayProg = DataReceive->Split(strings,StringSplitOptions::RemoveEmptyEntries);
	if(ArrayProg->Length > 0)
	{
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nDecodePhIQ3V3 with: %s",(PCSTR)pSrvFile->sFile.aucDirFileSource);
	}
	int iCmp;
	// on traite les planning
	for(iCmp = 0;iCmp < ArrayProg->Length; iCmp++)
	{
		array<Char>^ChampsSep = {'(',',',')'};
		cli::array<System::String^,1> ^ArrayChamps = ArrayProg[iCmp]->Split(ChampsSep,StringSplitOptions::RemoveEmptyEntries);
		if(ArrayChamps->Length > 2)
		{
			if(	(ArrayChamps[0]->Contains(L"Z"))&&
				(ArrayChamps[0]->Length > 1)	)
			{
				usError = DEVIO_OK;
				pPlanning = NULL;
				pPlanning = IQ3AllocPlanning();
				if(!pPlanning)
					return DEVIO_SYSTEM_ERROR;
				System::String ^CurrentPlaning = ArrayChamps[0];
				sprintf((PSZ)pPlanning->achIDPlanning,"%s",CurrentPlaning);			
				int indiceDescrip;
				if(	FoundChp(ArrayChamps,&indiceDescrip,L"$=")	)
				{
					if(ArrayChamps[indiceDescrip]->Contains(L"$=\"\""))
					{
						sprintf((PSZ)pPlanning->achName, "%s - %s", CurrentPlaning, "" );
					}
					else
					{
						System::String ^strDescrip;
						System::String ^strDescrip2;
						int startindex = ArrayChamps[indiceDescrip]->IndexOf(L'\"') + 1;
						strDescrip2 =  ArrayChamps[indiceDescrip]->Substring(startindex);
						strDescrip = strDescrip2->TrimEnd(L'\"');				
						sprintf((PSZ)pPlanning->achName, "%s - %s", CurrentPlaning, strDescrip );
					}
				}
				else
				{
					sprintf((PSZ)pPlanning->achName, "%s - %s", CurrentPlaning, "" );
				}
				if(FoundChp(ArrayChamps,&indiceDescrip,L"V="))
				{
					int startValue = ArrayChamps[indiceDescrip]->IndexOf(L'=') + 1;
					System::String ^strValue =  ArrayChamps[indiceDescrip]->Substring(startValue);
					if(strValue->Contains("I"))
						strValue = "1";
					else if(strValue->Contains("O"))
						strValue = "0";
					sprintf((PSZ)pPlanning->achCurrentValue, "%s" , strValue);
				}
				DevIOScreenMsg(DEVIO_SCR_GREEN,"\nDecodePhIQ3V3: NewPlaning %s V=%s",(PSZ)pPlanning->achName,(PSZ)pPlanning->achCurrentValue);
				int indiceW=0;
				do{
					if(	FoundChpsuivant(ArrayChamps,&indiceW,L"W",true)	)
					{
						DevIOScreenMsg(DEVIO_SCR_GREEN,"\n	DecodePhIQ3V3: Found W");
						DevIOScreenMsg(DEVIO_SCR_GREEN,"\n	DecodePhIQ3V3  %s",ArrayChamps[indiceW]);
						pDay = NULL;
						pDay = IQ3AllocDay();
						if(!pDay)
						  return DEVIO_SYSTEM_ERROR;					
						System::String ^StrDay2 = ArrayChamps[indiceW]->Remove(0,1);
						System::String ^StrDay = StrDay2->Remove(StrDay2->IndexOf(L'{'));
						USHORT usDay;
						try
						{
							usDay = Convert::ToUInt16(StrDay);
							DevIOScreenMsg(DEVIO_SCR_GREEN,"\n		DecodePhIQ3V3: Day %u",usDay);
						}
						catch( Exception^ )
						{
							return DEVIO_SYSTEM_ERROR;
						}
						USHORT usRealDay = usDay;
						if(usRealDay == 7)
							usRealDay = DEVIO_TIME_ZONE_ID_DAY_SUNDAY;
						pDay->eIDDay = (E_DEVIO_TIME_ZONE_ID_DAY) usRealDay;
						if(ArrayChamps[indiceW]->Contains(L"P"))
						{
							array<System::String^,1> ^substrings = {"};"};
						    cli::array<System::String^,1> ^ArraysubChamps = ArrayChamps[indiceW]->Split(substrings,StringSplitOptions::RemoveEmptyEntries);
							int indiceP=0;
							do{
								if(	FoundChpsuivant(ArraysubChamps,&indiceP,L"P")	)
								{
									array<Char>^ChampsSepP = {'{',';','}'};			
									cli::array<System::String^,1> ^Instant = ArraysubChamps[indiceP]->Split(ChampsSepP,StringSplitOptions::RemoveEmptyEntries);
									if(Instant->Length)
									{
										pInstant = NULL;
										pInstant = IQ3AllocInstant();
										if(!pInstant)
											return DEVIO_SYSTEM_ERROR;
										int indiceId;
										if(FoundChp(Instant,&indiceId,L"P"))
										{
											System::String ^ID = Instant[indiceId]->Remove(0,1);
											sprintf(pInstant->achIDInstant,"%s",ID);
										}
										int indiceTime;
										if(FoundChp(Instant,&indiceTime,L"T="))
										{
											System::String ^ Hour= Instant[indiceTime]->Substring(2);
											ExtractHourMinutes(Hour,&(pInstant->usHour),&(pInstant->usMinute));
										}
										int indiceVal;
										if(FoundChp(Instant,&indiceVal,L"V="))
										{
											System::String ^ Val= Instant[indiceVal]->Substring(2);
											sprintf(pInstant->achValue,"%s",Val);
										}
										DevIOScreenMsg(DEVIO_SCR_GREEN,"\n			DecodePhIQ3V3: P%s(T=%d:%d,V=%s)",(PSZ) pInstant->achIDInstant,pInstant->usHour,pInstant->usMinute,(PSZ)pInstant->achValue);
										IQ3AddDayInstant(pDay,pInstant);	
									}
									indiceP++;
								}
							}while((indiceP >= 0));
						}
						IQ3AddPlanningDay(pPlanning,pDay);	
						indiceW++;
					}
				}while((indiceW >= 0));
				int indiceC=0;
				do{
					if(	FoundChpsuivant(ArrayChamps,&indiceC,L"C")	)
					{
						DevIOScreenMsg(DEVIO_SCR_GREEN,"\n	DecodePhIQ3V3: Found C");
						pExceptionPeriod = NULL;
						pExceptionPeriod = IQ3AllocExceptionPeriod();
						if(!pExceptionPeriod)
						  return DEVIO_SYSTEM_ERROR;							
						array<Char>^ChampsSepP = {'{',';','}'};
						cli::array<System::String^,1> ^ArrayChampsCx = ArrayChamps[indiceC]->Split(ChampsSepP,StringSplitOptions::RemoveEmptyEntries);
						System::String ^CurrentExceptionPeriod = ArrayChampsCx[0];
						sprintf(pExceptionPeriod->achIDExceptionPeriod,"%s",CurrentExceptionPeriod);
						if(	FoundChp(ArrayChampsCx,&indiceDescrip,L"$=")	)
						{
							if(ArrayChampsCx[indiceDescrip]->Contains(L"$=\"\""))
							{
								sprintf((PSZ)pExceptionPeriod->achName, "%s", "" );
							}
							else
							{
								System::String ^strDescrip;
								System::String ^strDescrip2;
								int startindex = ArrayChampsCx[indiceDescrip]->IndexOf(L'\"') + 1;
								strDescrip2 =  ArrayChampsCx[indiceDescrip]->Substring(startindex);
								strDescrip = strDescrip2->TrimEnd(L'\"');
								sprintf((PSZ)pExceptionPeriod->achName,"%s",strDescrip);
							}
						}
						else
						{
							sprintf((PSZ)pExceptionPeriod->achName, "%s", "" );
						}
						DevIOScreenMsg(DEVIO_SCR_GREEN,"\n		DecodePhIQ3V3: Exeption period name %s",pExceptionPeriod->achName);
						int indicedate;
						if(	FoundChp(ArrayChampsCx,&indicedate,L"S=")	)
						{
							System::String ^ Date= ArrayChampsCx[indicedate]->Substring(2);
							try
							{
								pExceptionPeriod->usStartDay = Convert::ToUInt16(Date);
								DevIOScreenMsg(DEVIO_SCR_GREEN,"\n		DecodePhIQ3V3: StartDay %u",pExceptionPeriod->usStartDay);
							}
							catch( Exception^ )
							{
								return DEVIO_SYSTEM_ERROR;
							}				
						}
						if(	FoundChp(ArrayChampsCx,&indicedate,L"O=")	)
						{
							System::String ^ Date= ArrayChampsCx[indicedate]->Substring(2);
							try
							{
								pExceptionPeriod->usStartMonth = Convert::ToUInt16(Date);
								DevIOScreenMsg(DEVIO_SCR_GREEN,"\n		DecodePhIQ3V3: StartMonth %u",pExceptionPeriod->usStartMonth);
							}
							catch( Exception^ )
							{
								return DEVIO_SYSTEM_ERROR;
							}				
						}
						if(	FoundChp(ArrayChampsCx,&indicedate,L"E=")	)
						{
							System::String ^ Date= ArrayChampsCx[indicedate]->Substring(2);
							try
							{
								pExceptionPeriod->usStopDay = Convert::ToUInt16(Date);
								DevIOScreenMsg(DEVIO_SCR_GREEN,"\n		DecodePhIQ3V3: usStopDay %u",pExceptionPeriod->usStopDay);
							}
							catch( Exception^ )
							{
								return DEVIO_SYSTEM_ERROR;
							}				
						}
						if(	FoundChp(ArrayChampsCx,&indicedate,L"T=")	)
						{
							System::String ^ Date= ArrayChampsCx[indicedate]->Substring(2);
							try
							{
								pExceptionPeriod->usStopMonth = Convert::ToUInt16(Date);
								DevIOScreenMsg(DEVIO_SCR_GREEN,"\n		DecodePhIQ3V1: usStopMonth %u",pExceptionPeriod->usStopMonth);
							}
							catch( Exception^ )
							{
								return DEVIO_SYSTEM_ERROR;
							}				
						}
						int indicePriority;
						if(	FoundChp(ArrayChampsCx,&indicePriority,L"P=")	)
						{
							System::String ^ Priority= ArrayChampsCx[indicePriority]->Substring(2);
							try
							{
								pExceptionPeriod->usPriority = Convert::ToUInt16(Priority);
								DevIOScreenMsg(DEVIO_SCR_GREEN,"\n		DecodePhIQ3V1: Priority %u",pExceptionPeriod->usPriority);
							}
							catch( Exception^ )
							{
								return DEVIO_SYSTEM_ERROR;
							}				
						}
						int indiceUse;
						if(	FoundChp(ArrayChampsCx,&indiceUse,L"U=")	)
						{
							System::String ^ Use= ArrayChampsCx[indiceUse]->Substring(2);
							try
							{
								USHORT usUse  = Convert::ToUInt16(Use);
								System::String ^aUse = gcnew System::String(L"une_fois");
								switch(usUse)
								{
									case 1: 
										aUse = L"chaque_annee";
										break;
									case 2:
										aUse = L"libre";
										break;
									case 0:
									default:
										break;
								}
								sprintf(pExceptionPeriod->achUse,"%s",aUse);
								DevIOScreenMsg(DEVIO_SCR_GREEN,"\n		DecodePhIQ3V1: USE %s",aUse);
							}
							catch( Exception^ )
							{
								return DEVIO_SYSTEM_ERROR;
							}				
						}
						if(ArrayChamps[indiceC]->Contains(L"D1"))
						{
							DevIOScreenMsg(DEVIO_SCR_GREEN,"\n		DecodePhIQ3V3: Cx contains D1");
							System::String ^ArrayChampsD = ArrayChamps[indiceC]->Substring(ArrayChamps[indiceC]->IndexOf(L"D1"));
							pDay = NULL;
							pDay =	IQ3AllocDay();
							if(!pDay)
								return DEVIO_SYSTEM_ERROR;				
							pDay->eIDDay = DEVIO_TIME_ZONE_ID_DAY_EVERYDAY;					
							if(ArrayChampsD->Contains(L"P"))
							{
								DevIOScreenMsg(DEVIO_SCR_GREEN,"\n			DecodePhIQ3V3 Cx D1 contain P");
								System::String ^ ArrayChampsJustD = nullptr;
								if(ArrayChampsD->Contains("}}}"))
									ArrayChampsJustD = ArrayChampsD->Remove(ArrayChampsD->IndexOf(L"}}}"));
								else if(ArrayChampsD->Contains("}};"))
									ArrayChampsJustD = ArrayChampsD->Remove(ArrayChampsD->IndexOf(L"}};"));
								else if(ArrayChampsD->Contains("};"))
									ArrayChampsJustD = ArrayChampsD->Remove(ArrayChampsD->LastIndexOf(L"};"));
								else
									ArrayChampsJustD = ArrayChampsD;
								array<System::String^,1> ^substrings = {"};"};
								cli::array<System::String^,1> ^ArraysubChamps = ArrayChampsJustD->Split(substrings,StringSplitOptions::RemoveEmptyEntries);
								int indiceP=0;
								do{
									if(	FoundChpsuivant(ArraysubChamps,&indiceP,L"P")	)
									{
										array<Char>^ChampsSepP = {'{',';','}'};			
										cli::array<System::String^,1> ^Instant = ArraysubChamps[indiceP]->Split(ChampsSepP,StringSplitOptions::RemoveEmptyEntries);
										if(Instant->Length)
										{
											pInstant = NULL;
											pInstant = IQ3AllocInstant();
											if(!pInstant)
												return DEVIO_SYSTEM_ERROR;
											int indiceId;
											if(FoundChp(Instant,&indiceId,L"P"))
											{
												System::String ^ID = Instant[indiceId]->Remove(0,1);
												sprintf(pInstant->achIDInstant,"%s",ID);
											}
											int indiceTime;
											if(FoundChp(Instant,&indiceTime,L"T="))
											{
												System::String ^ Hour= Instant[indiceTime]->Substring(2);
												ExtractHourMinutes(Hour,&(pInstant->usHour),&(pInstant->usMinute));
											}
											int indiceVal;
											if(FoundChp(Instant,&indiceVal,L"V="))
											{
												System::String ^ Val= Instant[indiceVal]->Substring(2);
												sprintf(pInstant->achValue,"%s",Val);
											}
											DevIOScreenMsg(DEVIO_SCR_GREEN,"\n			DecodePhIQ3V3: P%s(T=%d:%d,V=%s)",(PSZ) pInstant->achIDInstant,pInstant->usHour,pInstant->usMinute,(PSZ)pInstant->achValue);
											IQ3AddDayInstant(pDay,pInstant);	
										}
										indiceP++;
									}
								}while((indiceP >= 0));
							}
							IQ3AddExceptionPeriodDay(pExceptionPeriod,pDay);
						}
						IQ3AddExceptionPeriod(pPlanning,pExceptionPeriod);
						indiceC++;
					}
				}while((indiceC >= 0));
			}
			IQ3AddPlanning(pPlannings,pPlanning);
		}			
	}
	return usError;
}

USHORT ProgContext::DecodePhIQ3V1(PDEVIO_SRV_FILE pSrvFile, System::String^ DataReceive)
{
	USHORT usError = DEVIO_NO_DATA;
	PDEVIO_TIME_ZONE_FILE_ORDER			psZoneFileOrder = *ppsZoneFileOrderWrite;
	PDEVIO_TIME_ZONE_PLANNING		psPlanning =  NULL;
	PDEVIO_TIME_ZONE_DAY			psDay = NULL;
	PDEVIO_TIME_ZONE_TIME_PERIOD	psTimePeriod = NULL;
	PDEVIO_TIME_ZONE_EXCEPTION_PERIOD	psExceptionPeriod = NULL;
	PDEVIO_TIME_ZONE_DAY			psDayExceptionPeriod = NULL;
	array<System::String^,1> ^strings = {"),"};
	cli::array<System::String^,1> ^ArrayProg = DataReceive->Split(strings,StringSplitOptions::RemoveEmptyEntries);
	if(ArrayProg->Length > 0)
	{
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nDecodePhIQ3V1 with: %s",(PCSTR)pSrvFile->sFile.aucDirFileSource);
		if(psZoneFileOrder)
		{
			ChangeIn24(psZoneFileOrder);
			int iCmp;
			// on traite les planning
			for(iCmp = 0;iCmp < ArrayProg->Length; iCmp++)
			{
				array<Char>^ChampsSep = {'(',',',')'};
				cli::array<System::String^,1> ^ArrayChamps = ArrayProg[iCmp]->Split(ChampsSep,StringSplitOptions::RemoveEmptyEntries);
				if(ArrayChamps->Length > 2)
				{
					if(	(ArrayChamps[0]->Contains(L"Z"))&&
						(ArrayChamps[0]->Length > 1)	)
					{					
						//on a au moin un planing
						USHORT usIDExceptionPeriod = 1;
						usError = DEVIO_OK;
						psPlanning = DevIOTimeZoneAllocPlanning();
						if(psPlanning)
						{
							System::String ^CurrentPlaning = ArrayChamps[0];
							memset(psPlanning,0,sizeof(DEVIO_TIME_ZONE_PLANNING));		
							sprintf((PSZ)psPlanning->achIDPlanning,"%s",CurrentPlaning);				
							
							int indiceDescrip;
							if(	FoundChp(ArrayChamps,&indiceDescrip,L"$=")	)
							{
								if(ArrayChamps[indiceDescrip]->Contains(L"$=\"\""))
								{
									sprintf((PSZ)psPlanning->achName,"(%s)",CurrentPlaning);
								}
								else
								{
									System::String ^strDescrip;
									System::String ^strDescrip2;
									System::String ^strDescripReplaceESP;
									int startindex = ArrayChamps[indiceDescrip]->IndexOf(L'\"') + 1;
									strDescrip2 =  ArrayChamps[indiceDescrip]->Substring(startindex);
									strDescrip = strDescrip2->TrimEnd(L'\"');
									strDescripReplaceESP = strDescrip->Replace(L' ',L'_');
									sprintf((PSZ)psPlanning->achName,"%s(%s)",strDescripReplaceESP,CurrentPlaning);
								}
							}
							else
							{
								sprintf((PSZ)psPlanning->achName,"(%s)",CurrentPlaning);
							}
							DevIOScreenMsg(DEVIO_SCR_GREEN,"\nDecodePhIQ3V1: NewPlaning %s",(PSZ)psPlanning->achName);
							int indiceW=0;
							do{

								if(	FoundChpsuivant(ArrayChamps,&indiceW,L"W",true)	)
								{
									DevIOScreenMsg(DEVIO_SCR_GREEN,"\n	DecodePhIQ3V1: Found W");
									DevIOScreenMsg(DEVIO_SCR_GREEN,"\n	%s",ArrayChamps[indiceW]);
									if(ArrayChamps[indiceW]->IndexOf(L'{') >= 0)
									{
										psDay = DevIOTimeZoneAllocDay();
										if(psDay)
										{
											memset(psDay,0,sizeof(DEVIO_TIME_ZONE_DAY));
											System::String ^StrDay2 = ArrayChamps[indiceW]->Remove(0,1);
											System::String ^StrDay = StrDay2->Remove(StrDay2->IndexOf(L'{'));
											USHORT usDay;
											try
											{
												usDay = Convert::ToUInt16(StrDay);
												DevIOScreenMsg(DEVIO_SCR_GREEN,"\n		DecodePhIQ3V1: Day %u",usDay);
											}
											catch( Exception^ )
											{
												usDay = 0;
											}
											USHORT usRealDay = usDay;
											if(usRealDay == 7)
												usRealDay = DEVIO_TIME_ZONE_ID_DAY_SUNDAY;
											
											psDay->eIDDay = (E_DEVIO_TIME_ZONE_ID_DAY) usRealDay;
											
											USHORT usNbTimePeriods = 0;
											if(ArrayChamps[indiceW]->Contains(L"P"))
											{
												DevIOScreenMsg(DEVIO_SCR_GREEN,"\n			DecodePhIQ3V1 Wx contain P");
												array<System::String^,1> ^substrings = {"};"};
												cli::array<System::String^,1> ^ArraysubChamps = ArrayChamps[indiceW]->Split(substrings,StringSplitOptions::RemoveEmptyEntries);

												
												DevIOScreenMsg(DEVIO_SCR_GREEN,"\n			DecodePhIQ3V1 NB champs Px %u",ArraysubChamps->Length);
												if(ArraysubChamps->Length > 0)
												{
													usNbTimePeriods = ArraysubChamps->Length / 2;
													if(ArraysubChamps->Length % 2)
														usNbTimePeriods++;
												}
												DevIOScreenMsg(DEVIO_SCR_GREEN,"\n			DecodePhIQ3V1 NB period %u",usNbTimePeriods);
												USHORT usCmpPeriod;
												for(usCmpPeriod=0;usCmpPeriod<usNbTimePeriods;usCmpPeriod++)
												{
													array<Char>^ChampsSepP = {'{',';','}'};			
													cli::array<System::String^,1> ^StrPStartTime = ArraysubChamps[(usCmpPeriod*2)]->Split(ChampsSepP,StringSplitOptions::RemoveEmptyEntries);
													cli::array<System::String^,1> ^StrPStopTime;
													if (((usCmpPeriod*2)+1) < ArraysubChamps->Length) 
														StrPStopTime = ArraysubChamps[((usCmpPeriod*2)+1)]->Split(ChampsSepP,StringSplitOptions::RemoveEmptyEntries);
													else
														StrPStopTime = nullptr;
													if(StrPStartTime->Length > 0)
													{
														DevIOScreenMsg(DEVIO_SCR_GREEN,"\n				DecodePhIQ3V1: Periode %u",(usCmpPeriod+1));
														psTimePeriod =  DevIOTimeZoneAllocTimePeriod();
														if(psTimePeriod)
														{
															// les champs pas gérés sont vidés..
															memset(psTimePeriod,0,sizeof(DEVIO_TIME_ZONE_TIME_PERIOD));
															sprintf(psTimePeriod->achIDTimePeriod,"%u",(usCmpPeriod+1));
															sprintf(psTimePeriod->achName,"TimePeriod%u",(usCmpPeriod+1));
															int indiceTime;
															if(	FoundChp(StrPStartTime,&indiceTime,L"T=")	)
															{
																System::String ^ PeriodStart= StrPStartTime[indiceTime]->Substring(2);
																ExtractHourMinutes(PeriodStart,&(psTimePeriod->usStartHour),&(psTimePeriod->usStartMinute));			
																DevIOScreenMsg(DEVIO_SCR_GREEN,"\n					DecodePhIQ3V1: Start %s",PeriodStart);
															}
															if(StrPStopTime != nullptr)
															{
																if(	FoundChp(StrPStopTime,&indiceTime,L"T=")	)
																{
																	System::String ^ PeriodStop= StrPStopTime[indiceTime]->Substring(2);
																	ExtractHourMinutes(PeriodStop,&(psTimePeriod->usStopHour),&(psTimePeriod->usStopMinute));			
																	DevIOScreenMsg(DEVIO_SCR_GREEN,"\n					DecodePhIQ3V1: Stop %s",PeriodStop);
																}
																else
																{
																	psTimePeriod->usStopHour = 24;
																	psTimePeriod->usStopMinute = 0;
																}
															}
															else
															{
																psTimePeriod->usStopHour = 24;
																psTimePeriod->usStopMinute = 0;
															}
															int indiceVal;
															if(	FoundChp(StrPStartTime,&indiceVal,L"V=")	)
															{
																System::String ^ Val= StrPStartTime[indiceVal]->Substring(2);
																sprintf((PSZ) psTimePeriod->achInPeriodValue,"%s",Val);	
																DevIOScreenMsg(DEVIO_SCR_GREEN,"\n					DecodePhIQ3V1: INPERIOD %s",Val);
															}
															if(StrPStopTime != nullptr)
															{
																if(	FoundChp(StrPStopTime,&indiceVal,L"V=")	)
																{
																	System::String ^ Val= StrPStopTime[indiceVal]->Substring(2);
																	sprintf((PSZ) psPlanning->achOffPeriodValue,"%s",Val);	
																	DevIOScreenMsg(DEVIO_SCR_GREEN,"\n					DecodePhIQ3V1: OUTPERIOD %s",Val);
																}
															}
															DevIOTimeZoneAddDayTimePeriod(psDay,psTimePeriod);
														}
														
													}						
												}
											}			
										}				
										DevIOTimeZoneAddPlanningDay(psPlanning, psDay);
									}
									indiceW++;
								}
							}while((indiceW >= 0));
							int indiceC=0;
							do{
								if(	FoundChpsuivant(ArrayChamps,&indiceC,L"C")	)
								{
									DevIOScreenMsg(DEVIO_SCR_GREEN,"\n	DecodePhIQ3V1: Found C");
									psExceptionPeriod = DevIOTimeZoneAllocExceptionPeriod();
									if(psExceptionPeriod)
									{
										array<Char>^ChampsSepP = {'{',';','}'};
										cli::array<System::String^,1> ^ArrayChampsCx = ArrayChamps[indiceC]->Split(ChampsSepP,StringSplitOptions::RemoveEmptyEntries);
										memset(psExceptionPeriod,0,sizeof(PDEVIO_TIME_ZONE_EXCEPTION_PERIOD));
										sprintf(psExceptionPeriod->achIDExceptionPeriod,"%d",usIDExceptionPeriod);
										usIDExceptionPeriod++;
										int indiceDescrip;
										if(	FoundChp(ArrayChampsCx,&indiceDescrip,L"$=")	)
										{
											if(ArrayChampsCx[indiceDescrip]->Contains(L"$=\"\""))
											{
												sprintf((PSZ)psExceptionPeriod->achName,"(%s)",ArrayChampsCx[0]);
											}
											else
											{
												System::String ^strDescrip;
												System::String ^strDescrip2;
												System::String ^strDescripReplaceESP;
												int startindex = ArrayChampsCx[indiceDescrip]->IndexOf(L'\"') + 1;
												strDescrip2 =  ArrayChampsCx[indiceDescrip]->Substring(startindex);
												strDescrip = strDescrip2->TrimEnd(L'\"');
												strDescripReplaceESP = strDescrip->Replace(L' ',L'_');
												sprintf((PSZ)psExceptionPeriod->achName,"%s(%s)",strDescripReplaceESP,ArrayChampsCx[0]);
											}
										}
										else
										{
											sprintf((PSZ)psExceptionPeriod->achName,"(%s)",ArrayChampsCx[0]);
										}
										DevIOScreenMsg(DEVIO_SCR_GREEN,"\n	DecodePhIQ3V1: Exeption period name %s",psExceptionPeriod->achName);
										int indicedate;
										if(	FoundChp(ArrayChampsCx,&indicedate,L"S=")	)
										{
											System::String ^ Date= ArrayChampsCx[indicedate]->Substring(2);
											try
											{
												psExceptionPeriod->usStartDay = Convert::ToUInt16(Date);
												DevIOScreenMsg(DEVIO_SCR_GREEN,"\n	DecodePhIQ3V1: StartDay %u",psExceptionPeriod->usStartDay);
											}
											catch( Exception^ )
											{
												psExceptionPeriod->usStartDay = 0;
											}				
										}
										if(	FoundChp(ArrayChampsCx,&indicedate,L"O=")	)
										{
											System::String ^ Date= ArrayChampsCx[indicedate]->Substring(2);
											try
											{
												psExceptionPeriod->usStartMonth = Convert::ToUInt16(Date);
												DevIOScreenMsg(DEVIO_SCR_GREEN,"\n	DecodePhIQ3V1: StartMonth %u",psExceptionPeriod->usStartMonth);
											}
											catch( Exception^ )
											{
												psExceptionPeriod->usStartMonth = 0;
											}				
										}
										if(	FoundChp(ArrayChampsCx,&indicedate,L"E=")	)
										{
											System::String ^ Date= ArrayChampsCx[indicedate]->Substring(2);
											try
											{
												psExceptionPeriod->usStopDay = Convert::ToUInt16(Date);
												DevIOScreenMsg(DEVIO_SCR_GREEN,"\n	DecodePhIQ3V1: usStopDay %u",psExceptionPeriod->usStopDay);
											}
											catch( Exception^ )
											{
												psExceptionPeriod->usStopDay = 0;
											}				
										}
										if(	FoundChp(ArrayChampsCx,&indicedate,L"T=")	)
										{
											System::String ^ Date= ArrayChampsCx[indicedate]->Substring(2);
											try
											{
												psExceptionPeriod->usStopMonth = Convert::ToUInt16(Date);
												DevIOScreenMsg(DEVIO_SCR_GREEN,"\n	DecodePhIQ3V1: usStopMonth %u",psExceptionPeriod->usStopMonth);
											}
											catch( Exception^ )
											{
												psExceptionPeriod->usStopMonth = 0;
											}				
										}
										if(ArrayChamps[indiceC]->Contains(L"D1"))
										{
											DevIOScreenMsg(DEVIO_SCR_GREEN,"\n		DecodePhIQ3V1: Cx contains D1");
											System::String ^ArrayChampsD = ArrayChamps[indiceC]->Substring(ArrayChamps[indiceC]->IndexOf(L"D1"));
											psDayExceptionPeriod =	DevIOTimeZoneAllocDay();
											if(psDayExceptionPeriod)
											{
												memset(psDayExceptionPeriod,0,sizeof(DEVIO_TIME_ZONE_DAY));
												psDayExceptionPeriod->eIDDay = DEVIO_TIME_ZONE_ID_DAY_EVERYDAY;

												USHORT usNbTimePeriods = 0;
												if(ArrayChampsD->Contains(L"P"))
												{
													DevIOScreenMsg(DEVIO_SCR_GREEN,"\n			DecodePhIQ3V1 Cx D1 contain P");
													System::String ^ ArrayChampsJustD = nullptr;
													if(ArrayChampsD->Contains("}}}"))
														ArrayChampsJustD = ArrayChampsD->Remove(ArrayChampsD->IndexOf(L"}}}"));
													else if(ArrayChampsD->Contains("}};"))
														ArrayChampsJustD = ArrayChampsD->Remove(ArrayChampsD->IndexOf(L"}};"));
													else if(ArrayChampsD->Contains("};"))
														ArrayChampsJustD = ArrayChampsD->Remove(ArrayChampsD->LastIndexOf(L"};"));
													else
														ArrayChampsJustD = ArrayChampsD;
													array<System::String^,1> ^substrings = {"};"};
													cli::array<System::String^,1> ^ArraysubChamps = ArrayChampsJustD->Split(substrings,StringSplitOptions::RemoveEmptyEntries);									
													DevIOScreenMsg(DEVIO_SCR_GREEN,"\n			DecodePhIQ3V1 NB champs Px %u",ArraysubChamps->Length);
													if((ArraysubChamps->Length > 0))
													{
														usNbTimePeriods = ArraysubChamps->Length / 2;
														if((ArraysubChamps->Length % 2))
															usNbTimePeriods++;								
													}
													DevIOScreenMsg(DEVIO_SCR_GREEN,"\n			DecodePhIQ3V1 NB period %u",usNbTimePeriods);
													USHORT usCmpPeriod;
													for(usCmpPeriod=0;usCmpPeriod<usNbTimePeriods;usCmpPeriod++)
													{
														array<Char>^ChampsSepP = {'{',';','}'};			
														cli::array<System::String^,1> ^StrPStartTime = ArraysubChamps[(usCmpPeriod*2)]->Split(ChampsSepP,StringSplitOptions::RemoveEmptyEntries);														
														cli::array<System::String^,1> ^StrPStopTime;
														if (((usCmpPeriod*2)+1) < ArraysubChamps->Length) 
															StrPStopTime = ArraysubChamps[((usCmpPeriod*2)+1)]->Split(ChampsSepP,StringSplitOptions::RemoveEmptyEntries);
														else
															StrPStopTime = nullptr;
														if(	(StrPStartTime->Length > 0) )
														{
															DevIOScreenMsg(DEVIO_SCR_GREEN,"\n				DecodePhIQ3V1: Periode %u",(usCmpPeriod+1));
															psTimePeriod =  DevIOTimeZoneAllocTimePeriod();
															if(psTimePeriod)
															{
																// les champs pas gérés sont vidés..
																memset(psTimePeriod,0,sizeof(DEVIO_TIME_ZONE_TIME_PERIOD));
																sprintf(psTimePeriod->achIDTimePeriod,"%u",(usCmpPeriod+1));
																sprintf(psTimePeriod->achName,"TimePeriod%u",(usCmpPeriod+1));
																int indiceTime;
																if(	FoundChp(StrPStartTime,&indiceTime,L"T=")	)
																{
																	System::String ^ PeriodStart= StrPStartTime[indiceTime]->Substring(2);
																	ExtractHourMinutes(PeriodStart,&(psTimePeriod->usStartHour),&(psTimePeriod->usStartMinute));			
																	DevIOScreenMsg(DEVIO_SCR_GREEN,"\n					DecodePhIQ3V1: Start %s",PeriodStart);
																}
																if(StrPStopTime != nullptr)
																{
																	if(	FoundChp(StrPStopTime,&indiceTime,L"T=")	)
																	{
																		System::String ^ PeriodStop= StrPStopTime[indiceTime]->Substring(2);
																		ExtractHourMinutes(PeriodStop,&(psTimePeriod->usStopHour),&(psTimePeriod->usStopMinute));			
																		DevIOScreenMsg(DEVIO_SCR_GREEN,"\n					DecodePhIQ3V1: Stop %s",PeriodStop);
																	}
																	else
																	{
																		psTimePeriod->usStopHour = 24;
																		psTimePeriod->usStopMinute = 0;
																	}
																}
																else
																{
																	psTimePeriod->usStopHour = 24;
																	psTimePeriod->usStopMinute = 0;
																}
																int indiceVal;
																if(	FoundChp(StrPStartTime,&indiceVal,L"V=")	)
																{
																	System::String ^ Val= StrPStartTime[indiceVal]->Substring(2);
																	sprintf((PSZ) psTimePeriod->achInPeriodValue,"%s",Val);	
																	DevIOScreenMsg(DEVIO_SCR_GREEN,"\n					DecodePhIQ3V1: INPERIOD %s",Val);
																}
																DevIOTimeZoneAddDayTimePeriod(psDayExceptionPeriod,psTimePeriod);
															}							
														}
													}			
												}
												DevIOTimeZoneAddExceptionPeriodDay(psExceptionPeriod,psDayExceptionPeriod);
											}
										}
										psExceptionPeriod->bActive = TRUE;
										DevIOTimeZoneAddExceptionPeriod(psPlanning,psExceptionPeriod);
									}
								indiceC++;
								}
							}while((indiceC >= 0));
							DevIOTimeZoneAddPlanning(psZoneFileOrder, psPlanning);
						}
					}
				}
			}
		}
		else
		{
			usError = DEVIO_SYSTEM_ERROR;
		}
	}
	else
	{
		usError = DEVIO_NO_DATA;
	}
	return usError;
};

USHORT ProgContext::DecodePhIQ2(System::String^ DataReceive)
{
	USHORT usError= DEVIO_OK;
	USHORT usStartHour_P1 = 24;
	USHORT usStartMinute_P1 = 00;
	USHORT usStopHour_P1 = 24;
	USHORT usStopMinute_P1 = 00;
	USHORT usStartHour_P2 = 24;
	USHORT usStartMinute_P2 = 00;
	USHORT usStopHour_P2 = 24;
	USHORT usStopMinute_P2 = 00;
	USHORT usStartHour_P3 = 24;
	USHORT usStartMinute_P3 = 00;
	USHORT usStopHour_P3 = 24;
	USHORT usStopMinute_P3 = 00;
	USHORT usX;
	USHORT usY;	
	array<System::String^,1> ^strings = {"),"};
	cli::array<System::String^,1> ^ArrayProg = DataReceive->Split(strings,StringSplitOptions::RemoveEmptyEntries);
	if(ArrayProg->Length > 0)
	{
		int iCmp;
		// on traite les planing
		for(iCmp = 0;iCmp < ArrayProg->Length; iCmp++)
		{
			array<Char>^ChampsSep = {'Z','(',',',')'};
			cli::array<System::String^,1> ^ArrayChamps = ArrayProg[iCmp]->Split(ChampsSep,StringSplitOptions::RemoveEmptyEntries);
			if(ArrayChamps->Length > 2)
			{
				int indicePeriod;
				int indiceFinPeriod;
				if(FoundChp(ArrayChamps,&indicePeriod,L"E="))
				{
					System::String ^ PeriodStart= ArrayChamps[indicePeriod]->Substring(3);
					ExtractHourMinutes(PeriodStart,&(usStartHour_P1),&(usStartMinute_P1));		
				}
				if(FoundChp(ArrayChamps,&indiceFinPeriod,L"F="))
				{
					System::String ^ PeriodStop = ArrayChamps[indiceFinPeriod]->Substring(3);
					ExtractHourMinutes(PeriodStop,&(usStopHour_P1),&(usStopMinute_P1));
				}
				if(FoundChp(ArrayChamps,&indicePeriod,L"G="))
				{
					System::String ^ PeriodStart= ArrayChamps[indicePeriod]->Substring(3);
					ExtractHourMinutes(PeriodStart,&(usStartHour_P2),&(usStartMinute_P2));		
				}
				if(FoundChp(ArrayChamps,&indiceFinPeriod,L"H="))
				{
					System::String ^ PeriodStop = ArrayChamps[indiceFinPeriod]->Substring(3);
					ExtractHourMinutes(PeriodStop,&(usStopHour_P2),&(usStopMinute_P2));
				}
				if(FoundChp(ArrayChamps,&indicePeriod,L"I="))
				{
					System::String ^ PeriodStart= ArrayChamps[indicePeriod]->Substring(3);
					ExtractHourMinutes(PeriodStart,&(usStartHour_P3),&(usStartMinute_P3));		
				}
				if(FoundChp(ArrayChamps,&indiceFinPeriod,L"J="))
				{
					System::String ^ PeriodStop = ArrayChamps[indiceFinPeriod]->Substring(3);
					ExtractHourMinutes(PeriodStop,&(usStopHour_P3),&(usStopMinute_P3));
				}	
				try
				{
					usX = Convert::ToUInt16(ArrayChamps[0]);
					usY = Convert::ToUInt16(ArrayChamps[1]);
					if(usX == 0)
					{
						if((usY > 0)&&(usY <= 5))
						{
							this->Iq2Phs->exceptDays.exceptDay[usY-1].dayPeriode[0].usStartHour = usStartHour_P1;
							this->Iq2Phs->exceptDays.exceptDay[usY-1].dayPeriode[0].usStartMinute = usStartMinute_P1;
							this->Iq2Phs->exceptDays.exceptDay[usY-1].dayPeriode[0].usStopHour = usStopHour_P1;
							this->Iq2Phs->exceptDays.exceptDay[usY-1].dayPeriode[0].usStopMinute = usStopMinute_P1;
							this->Iq2Phs->exceptDays.exceptDay[usY-1].dayPeriode[1].usStartHour = usStartHour_P2;
							this->Iq2Phs->exceptDays.exceptDay[usY-1].dayPeriode[1].usStartMinute = usStartMinute_P2;
							this->Iq2Phs->exceptDays.exceptDay[usY-1].dayPeriode[1].usStopHour = usStopHour_P2;
							this->Iq2Phs->exceptDays.exceptDay[usY-1].dayPeriode[1].usStopMinute = usStopMinute_P2;
							this->Iq2Phs->exceptDays.exceptDay[usY-1].dayPeriode[2].usStartHour = usStartHour_P3;
							this->Iq2Phs->exceptDays.exceptDay[usY-1].dayPeriode[2].usStartMinute = usStartMinute_P3;
							this->Iq2Phs->exceptDays.exceptDay[usY-1].dayPeriode[2].usStopHour = usStopHour_P3;
							this->Iq2Phs->exceptDays.exceptDay[usY-1].dayPeriode[2].usStopMinute = usStopMinute_P3;
						}
						else
							usError = DEVIO_ILLEGAL;
					}
					else if(usX <= 5)
					{ 
						if((usY > 0)&&(usY <= 14))
						{
							this->Iq2Phs->plannings.weeks[usX-1].day[usY-1].dayPeriode[0].usStartHour = usStartHour_P1;
							this->Iq2Phs->plannings.weeks[usX-1].day[usY-1].dayPeriode[0].usStartMinute = usStartMinute_P1; 
							this->Iq2Phs->plannings.weeks[usX-1].day[usY-1].dayPeriode[0].usStopHour = usStopHour_P1;
							this->Iq2Phs->plannings.weeks[usX-1].day[usY-1].dayPeriode[0].usStopMinute = usStopMinute_P1;																		  
							this->Iq2Phs->plannings.weeks[usX-1].day[usY-1].dayPeriode[1].usStartHour = usStartHour_P2; 
							this->Iq2Phs->plannings.weeks[usX-1].day[usY-1].dayPeriode[1].usStartMinute = usStartMinute_P2;
							this->Iq2Phs->plannings.weeks[usX-1].day[usY-1].dayPeriode[1].usStopHour = usStopHour_P2;
							this->Iq2Phs->plannings.weeks[usX-1].day[usY-1].dayPeriode[1].usStopMinute = usStopMinute_P2;																			  
							this->Iq2Phs->plannings.weeks[usX-1].day[usY-1].dayPeriode[2].usStartHour = usStartHour_P3; 
							this->Iq2Phs->plannings.weeks[usX-1].day[usY-1].dayPeriode[2].usStartMinute = usStartMinute_P3;
							this->Iq2Phs->plannings.weeks[usX-1].day[usY-1].dayPeriode[2].usStopHour = usStopHour_P3;
							this->Iq2Phs->plannings.weeks[usX-1].day[usY-1].dayPeriode[2].usStopMinute = usStopMinute_P3;
						}
						else
							usError = DEVIO_ILLEGAL;
					}
					else
						usError = DEVIO_ILLEGAL;
				}
				catch( Exception^ )
				{
					usError = DEVIO_NO_DATA;
				}
			}	
		}
	}
	else
		usError = DEVIO_NO_DATA;
	return usError;
};

USHORT ProgContext::DecodeCalendarIQ2(System::String^ DataReceive)
{
	USHORT usError= DEVIO_OK;
	array<System::String^,1> ^strings = {"),"};
	cli::array<System::String^,1> ^ArrayProg = DataReceive->Split(strings,StringSplitOptions::RemoveEmptyEntries);
	if(ArrayProg->Length > 0)
	{
		int iCmp;
		// on traite les planing
		for(iCmp = 0;iCmp < ArrayProg->Length; iCmp++)
		{
			array<Char>^ChampsSep = {'(',',',')'};
			cli::array<System::String^,1> ^ArrayChamps = ArrayProg[iCmp]->Split(ChampsSep,StringSplitOptions::RemoveEmptyEntries);
			if(ArrayChamps->Length > 1)
			{			 
				if(ArrayProg[iCmp]->Contains(L"E"))
				{
					int indicedate,indiceJourSpec;
					USHORT usStartDay;
					USHORT usStartMonth;
					USHORT usStopDay;
					USHORT usStopMonth;
					BOOL useExecptday1 = FALSE;
					BOOL useExecptday2 = FALSE;
					BOOL useExecptday3 = FALSE;
					BOOL useExecptday4 = FALSE;
					BOOL useExecptday5 = FALSE;	
					if(FoundChp(ArrayChamps,&indicedate,L"S="))
					{
						System::String ^strDate = ArrayChamps[indicedate]->Substring(2); 
						try{
							usStartDay = Convert::ToUInt16(strDate);
						}
						catch( Exception^ )
						{
							usStartDay = 0;
						}
					}	
					if(FoundChp(ArrayChamps,&indicedate,L"O="))
					{
						System::String ^strDate = ArrayChamps[indicedate]->Substring(2); 
						try{
							usStartMonth = Convert::ToUInt16(strDate);
						}
						catch( Exception^ )
						{
							usStartMonth = 0;
						}
					}
					if(FoundChp(ArrayChamps,&indicedate,L"E="))
					{
						System::String ^strDate = ArrayChamps[indicedate]->Substring(2); 
						try{
							usStopDay = Convert::ToUInt16(strDate);
						}
						catch( Exception^ )
						{
							usStopDay = 0;
						}
					}
					if(FoundChp(ArrayChamps,&indicedate,L"T="))
					{
						System::String ^strDate = ArrayChamps[indicedate]->Substring(2); 
						try{
							usStopMonth = Convert::ToUInt16(strDate);
						}
						catch( Exception^ )
						{
							usStopMonth = 0;
						}
					}
					if(	(FoundChp(ArrayChamps,&indiceJourSpec,L"F=1"))||
									(FoundChp(ArrayChamps,&indiceJourSpec,L"F=I"))	)
						useExecptday1 = TRUE;
					if(	(FoundChp(ArrayChamps,&indiceJourSpec,L"G=1"))||
									(FoundChp(ArrayChamps,&indiceJourSpec,L"G=I"))	)
						useExecptday2 = TRUE;
					if(	(FoundChp(ArrayChamps,&indiceJourSpec,L"H=1"))||
									(FoundChp(ArrayChamps,&indiceJourSpec,L"H=I"))	)
						useExecptday3 = TRUE;
					if(	(FoundChp(ArrayChamps,&indiceJourSpec,L"I=1"))||
									(FoundChp(ArrayChamps,&indiceJourSpec,L"I=I"))	)
						useExecptday4 = TRUE;
					if(	(FoundChp(ArrayChamps,&indiceJourSpec,L"J=1"))||
									(FoundChp(ArrayChamps,&indiceJourSpec,L"J=I"))	)
						useExecptday5 = TRUE;
					try
					{
						USHORT usNumCalendar = Convert::ToUInt16( ArrayChamps[0]->Remove(ArrayChamps[0]->IndexOf(L"E"),1));
						if((usNumCalendar > 0)&&(usNumCalendar <= 20))
						{
							this->Iq2Phs->calendars.calendar[usNumCalendar-1].useExecptday[0] = useExecptday1;
							this->Iq2Phs->calendars.calendar[usNumCalendar-1].useExecptday[1] = useExecptday2;
							this->Iq2Phs->calendars.calendar[usNumCalendar-1].useExecptday[2] = useExecptday3;
							this->Iq2Phs->calendars.calendar[usNumCalendar-1].useExecptday[3] = useExecptday4;
							this->Iq2Phs->calendars.calendar[usNumCalendar-1].useExecptday[4] = useExecptday5;
							this->Iq2Phs->calendars.calendar[usNumCalendar-1].usStartDay = usStartDay;
							this->Iq2Phs->calendars.calendar[usNumCalendar-1].usStartMonth = usStartMonth;
							this->Iq2Phs->calendars.calendar[usNumCalendar-1].usStopDay = usStopDay;
							this->Iq2Phs->calendars.calendar[usNumCalendar-1].usStopMonth = usStopMonth;
						}
						else
							usError = DEVIO_ILLEGAL;
					}
					catch( Exception^ )
					{
						usError = DEVIO_NO_DATA;
					}
				}
				else
					usError = DEVIO_BAD_OBJECT;
			}
		}
	}
	else
	{
		usError = DEVIO_NO_DATA;
	}
	return usError;
};

USHORT ProgContext::DecodeProgNameIQ2(System::String^ DataReceive)
{
	USHORT usError= DEVIO_OK;
	array<System::String^,1> ^strings = {"),"};
	cli::array<System::String^,1> ^ArrayProg = DataReceive->Split(strings,StringSplitOptions::RemoveEmptyEntries);
	if(ArrayProg->Length > 0)
	{
		int iCmp;
		// on traite les planing
		for(iCmp = 0;iCmp < ArrayProg->Length; iCmp++)
		{
			array<Char>^ChampsSep = {'(',',',')'};
			cli::array<System::String^,1> ^ArrayChamps = ArrayProg[iCmp]->Split(ChampsSep,StringSplitOptions::RemoveEmptyEntries);
			if(ArrayChamps->Length > 1)
			{
				if(ArrayChamps[0]->Contains(L"Z1"))
				{
					int indiceDescrip;
					if(	FoundChp(ArrayChamps,&indiceDescrip,L"$=")	)
					{
						if(ArrayChamps[indiceDescrip]->Contains(L"$=\"\""))
						{
							Iq2Z1Name = gcnew String(L"");
						}
						else
						{
							System::String ^strDescrip;
							int startindex = ArrayChamps[indiceDescrip]->IndexOf(L'\"') + 1;
							strDescrip =  ArrayChamps[indiceDescrip]->Substring(startindex);
							strDescrip = strDescrip->TrimEnd(L'\"');
							Iq2Z1Name = strDescrip->Replace(L' ',L'_');	
						}
					}
				}
				else if(ArrayChamps[0]->Contains(L"Z2"))
				{
					int indiceDescrip;
					if(	FoundChp(ArrayChamps,&indiceDescrip,L"$=")	)
					{
						if(ArrayChamps[indiceDescrip]->Contains(L"$=\"\""))
						{
							Iq2Z2Name = gcnew String(L"");
						}
						else
						{
							System::String ^strDescrip;
							int startindex = ArrayChamps[indiceDescrip]->IndexOf(L'\"') + 1;
							strDescrip =  ArrayChamps[indiceDescrip]->Substring(startindex);
							strDescrip = strDescrip->TrimEnd(L'\"');
							Iq2Z2Name = strDescrip->Replace(L' ',L'_');	
						}
					}
				}
				else if(ArrayChamps[0]->Contains(L"Z3"))
				{
					int indiceDescrip;
					if(	FoundChp(ArrayChamps,&indiceDescrip,L"$=")	)
					{
						if(ArrayChamps[indiceDescrip]->Contains(L"$=\"\""))
						{
							Iq2Z3Name = gcnew String(L"");
						}
						else
						{
							System::String ^strDescrip;
							int startindex = ArrayChamps[indiceDescrip]->IndexOf(L'\"') + 1;
							strDescrip =  ArrayChamps[indiceDescrip]->Substring(startindex);
							strDescrip = strDescrip->TrimEnd(L'\"');
							Iq2Z3Name = strDescrip->Replace(L' ',L'_');	
						}
					}
				}
				else if(ArrayChamps[0]->Contains(L"Z4"))
				{
					int indiceDescrip;
					if(	FoundChp(ArrayChamps,&indiceDescrip,L"$=")	)
					{
						if(ArrayChamps[indiceDescrip]->Contains(L"$=\"\""))
						{
							Iq2Z4Name = gcnew String(L"");
						}
						else
						{
							System::String ^strDescrip;
							int startindex = ArrayChamps[indiceDescrip]->IndexOf(L'\"') + 1;
							strDescrip =  ArrayChamps[indiceDescrip]->Substring(startindex);
							strDescrip = strDescrip->TrimEnd(L'\"');
							Iq2Z4Name = strDescrip->Replace(L' ',L'_');	
						}
					}
				}
				else if(ArrayChamps[0]->Contains(L"Z5"))
				{
					int indiceDescrip;
					if(	FoundChp(ArrayChamps,&indiceDescrip,L"$=")	)
					{
						if(ArrayChamps[indiceDescrip]->Contains(L"$=\"\""))
						{
							Iq2Z5Name = gcnew String(L"");
						}
						else
						{
							System::String ^strDescrip;
							int startindex = ArrayChamps[indiceDescrip]->IndexOf(L'\"') + 1;
							strDescrip =  ArrayChamps[indiceDescrip]->Substring(startindex);
							strDescrip = strDescrip->TrimEnd(L'\"');
							Iq2Z5Name = strDescrip->Replace(L' ',L'_');	
						}
					}
				}	
			}
		}
	}
	else
	{
		usError = DEVIO_NO_DATA;
	}
	return usError;
};

USHORT ProgContext::finalysePhsIq3(PDEVIO_SRV_FILE pSrvFile)
{
	USHORT usError= DEVIO_OK;
	PDEVIO_TIME_ZONE_FILE_ORDER			psZoneFileOrder = *ppsZoneFileOrderWrite;
	if(psZoneFileOrder)
	{
		sprintf(psZoneFileOrder->achType,"IQ3");
		if(usVersion < 3)
			ChangeIn00(psZoneFileOrder);
		if(usVersion < 3)
			DevIOTimeZoneWriteFileV2((PSZ) pSrvFile->sFile.aucDirFileSource,psZoneFileOrder ,NULL);
		else
			DevIOTimeZoneWriteFileV2((PSZ) pSrvFile->sFile.aucDirFileSource,psZoneFileOrder ,TrendWritePhV2);
	}
	else
		usError = DEVIO_SYSTEM_ERROR;
	return usError;
}

USHORT ProgContext::finalysePhsIq2(PDEVIO_SRV_FILE pSrvFile)
{
	USHORT usError= DEVIO_OK;
	PDEVIO_TIME_ZONE_PLANNING		psPlanning =  NULL;
	PDEVIO_TIME_ZONE_DAY			psDay = NULL;
	PDEVIO_TIME_ZONE_TIME_PERIOD	psTimePeriod = NULL;
	PDEVIO_TIME_ZONE_EXCEPTION_PERIOD psCurrentWeek = NULL;
	PDEVIO_TIME_ZONE_EXCEPTION_PERIOD psExeptionE = NULL;
	PDEVIO_TIME_ZONE_FILE_ORDER			psZoneFileOrder = *ppsZoneFileOrderWrite;
	//psZoneFileOrder = DevIOTimeZoneAllocFileOrder();
	if(psZoneFileOrder)
	{
		sprintf(psZoneFileOrder->achType,"IQ2");
		ChangeIn24(psZoneFileOrder);
		int i;
		for(i=0;i<5;i++)
		{
			psPlanning = DevIOTimeZoneAllocPlanning();
			if(psPlanning)
			{
				memset(psPlanning,0,sizeof(DEVIO_TIME_ZONE_PLANNING));			
				sprintf((PSZ)psPlanning->achIDPlanning,"Z%d",i+1);
				if( ((i+1) == 1) && !System::String::IsNullOrEmpty(Iq2Z1Name))
					sprintf((PSZ)psPlanning->achName,"%s(%s)",Iq2Z1Name,psPlanning->achIDPlanning);
				else if( ((i+1) == 2)&& !System::String::IsNullOrEmpty(Iq2Z2Name))
					sprintf((PSZ)psPlanning->achName,"%s(%s)",Iq2Z2Name,psPlanning->achIDPlanning);
				else if( ((i+1) == 3)&& !System::String::IsNullOrEmpty(Iq2Z3Name))
					sprintf((PSZ)psPlanning->achName,"%s(%s)",Iq2Z3Name,psPlanning->achIDPlanning);
				else if( ((i+1) == 4)&& !System::String::IsNullOrEmpty(Iq2Z4Name))
					sprintf((PSZ)psPlanning->achName,"%s(%s)",Iq2Z4Name,psPlanning->achIDPlanning);
				else if( ((i+1) == 5)&& !System::String::IsNullOrEmpty(Iq2Z5Name))
					sprintf((PSZ)psPlanning->achName,"%s(%s)",Iq2Z5Name,psPlanning->achIDPlanning);
				else
					sprintf((PSZ)psPlanning->achName,"(%s)",psPlanning->achIDPlanning);
				sprintf((PSZ) psPlanning->achOffPeriodValue, "FALSE");
				sprintf((PSZ) psPlanning->achInPeriodValue, "TRUE");
				psCurrentWeek = DevIOTimeZoneAllocExceptionPeriod();
				if(psCurrentWeek)
				{
					memset(psCurrentWeek,0,sizeof(DEVIO_TIME_ZONE_EXCEPTION_PERIOD));
					psCurrentWeek->usStartDay = 1;
					psCurrentWeek->usStartMonth = 1;
					psCurrentWeek->usStopDay = 31;
					psCurrentWeek->usStopMonth = 12;
					sprintf((PSZ) psCurrentWeek->achIDExceptionPeriod,"%d",1);
					sprintf((PSZ) psCurrentWeek->achName,"CurrentWeek(%s)",(PSZ)psPlanning->achIDPlanning);
					//psZoneFileOrder->usNbPlannings++;
					// les champs pas gérés sont vidés..
					int j;
					for(j=0;j<14;j++)
					{
						if(j<7)
						{	
							USHORT usRealDay = j+1;
							if(usRealDay == 7)
								usRealDay = DEVIO_TIME_ZONE_ID_DAY_SUNDAY;
							psDay = DevIOTimeZoneAllocDay();
							if(psDay)
							{
								memset(psDay,0,sizeof(DEVIO_TIME_ZONE_DAY));
								psDay->eIDDay = (E_DEVIO_TIME_ZONE_ID_DAY) usRealDay;
								int k;
								for(k=0;k<3;k++)
								{
									psTimePeriod =  DevIOTimeZoneAllocTimePeriod();
									if(psTimePeriod)
									{
										// les champs pas gérés sont vidés..
										memset(psTimePeriod,0,sizeof(DEVIO_TIME_ZONE_TIME_PERIOD));
										sprintf(psTimePeriod->achIDTimePeriod,"%u",(k+1));
										sprintf(psTimePeriod->achName,"TimePeriod%u",(k+1));
										psTimePeriod->usStartHour = this->Iq2Phs->plannings.weeks[i].day[j].dayPeriode[k].usStartHour;
										psTimePeriod->usStartMinute = this->Iq2Phs->plannings.weeks[i].day[j].dayPeriode[k].usStartMinute;
										psTimePeriod->usStopHour = this->Iq2Phs->plannings.weeks[i].day[j].dayPeriode[k].usStopHour;
										psTimePeriod->usStopMinute = this->Iq2Phs->plannings.weeks[i].day[j].dayPeriode[k].usStopMinute;
										DevIOTimeZoneAddDayTimePeriod(psDay,psTimePeriod);
										psTimePeriod = NULL;
									}
								}
								DevIOTimeZoneAddExceptionPeriodDay(psCurrentWeek,psDay);
								psDay = NULL;
							}
						}
						else
						{
							// nouveau jour semaine standart
							psDay = DevIOTimeZoneAllocDay();
							if(psDay)
							{
								memset(psDay,0,sizeof(DEVIO_TIME_ZONE_DAY));
								USHORT usRealDay = j+1 - 7;
								if(usRealDay == 7)
									usRealDay = DEVIO_TIME_ZONE_ID_DAY_SUNDAY;
								psDay->eIDDay = (E_DEVIO_TIME_ZONE_ID_DAY) usRealDay;
								int k;
								for(k=0;k<3;k++)
								{
									psTimePeriod =  DevIOTimeZoneAllocTimePeriod();
									if(psTimePeriod)
									{
										// les champs pas gérés sont vidés..
										memset(psTimePeriod,0,sizeof(DEVIO_TIME_ZONE_TIME_PERIOD));
										sprintf(psTimePeriod->achIDTimePeriod,"%u",(k+1));
										sprintf(psTimePeriod->achName,"TimePeriod%u",(k+1));
										psTimePeriod->usStartHour = this->Iq2Phs->plannings.weeks[i].day[j].dayPeriode[k].usStartHour;
										psTimePeriod->usStartMinute = this->Iq2Phs->plannings.weeks[i].day[j].dayPeriode[k].usStartMinute;
										psTimePeriod->usStopHour = this->Iq2Phs->plannings.weeks[i].day[j].dayPeriode[k].usStopHour;
										psTimePeriod->usStopMinute = this->Iq2Phs->plannings.weeks[i].day[j].dayPeriode[k].usStopMinute;
										DevIOTimeZoneAddDayTimePeriod(psDay,psTimePeriod);
										psTimePeriod = NULL;
									}
								}
								DevIOTimeZoneAddPlanningDay(psPlanning, psDay);
								psDay = NULL;
							}
						}
					}
					psCurrentWeek->bActive = TRUE;
					DevIOTimeZoneAddExceptionPeriod(psPlanning,psCurrentWeek);
					psCurrentWeek = NULL;
				}
				DevIOScreenMsg(DEVIO_SCR_GREEN,"\nfinalysePhsIq2 ad PH %s",psPlanning->achName);
				DevIOTimeZoneAddPlanning(psZoneFileOrder, psPlanning);
				psPlanning = NULL;		
			}
		}
		ChangeIn00(psZoneFileOrder);
		DevIOTimeZoneWriteFileV2((PSZ) pSrvFile->sFile.aucDirFileSource,psZoneFileOrder ,NULL);
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nfinalysePhsIq2 DevIOTimeZoneWriteFile()");
	}
	else
	{
		usError = DEVIO_SYSTEM_ERROR;
	}
	return usError;
}

void ProgContext::Free(void)
{
	ListDiscoveryIq2Ph.Clear();
	ListDiscoveryIq3Ph.Clear();
	EncodedIq3PhV3.Clear();
	EncodedIq3PhV1.Clear();
	if(ppsZoneFileOrderWrite)
	{
		if((*ppsZoneFileOrderWrite)&&(!usStateReadFile))
		{
			if(bIq3&&(this->usVersion >= 3))
				DevIOTimeZoneFreeFileOrderV2(*ppsZoneFileOrderWrite,TrendFreePhV2);
			else
				DevIOTimeZoneFreeFileOrder(*ppsZoneFileOrderWrite);
		}
		delete(ppsZoneFileOrderWrite);
	}
	if(Iq2Phs)
	{
		delete(Iq2Phs);
	}
}

ProgContext::ProgContext(PDEVIO_SRV_FILE pSrvFile, bool abIq3)
{
	usIoCtrl = pSrvFile->sFile.usIoCtrl;
	bIq3 = abIq3;
	ppsZoneFileOrderWrite = new PDEVIO_TIME_ZONE_FILE_ORDER; 
	Iq2Phs = new sIq2Phs;

	usStateReadFile = DevIOTimeZoneReadFile((PCSTR)pSrvFile->sFile.aucDirFileSource,ppsZoneFileOrderWrite,TRUE);
	
	if((!usStateReadFile)&&(*ppsZoneFileOrderWrite))
	{
		usVersion = (*ppsZoneFileOrderWrite)->usVersion;

		if( sDevioTrendInfo.bPH2ENGIE && (usVersion >= 2))
			usVersion = 3;
	}


	if(usIoCtrl == DEVIO_LOAD)
	{ 
		PDEVIO_TIME_ZONE_FILE_ORDER	psZoneFileOrder = *ppsZoneFileOrderWrite;
		psZoneFileOrder = 0; //Pour ne pas tester le ReadFile!
		if(bIq3&&(usVersion >=3))
			usStateReadFile = DevIOTimeZoneReadFileV2((PCSTR)pSrvFile->sFile.aucDirFileSource,ppsZoneFileOrderWrite,FALSE,TrendReadPhV2);
		else
			usStateReadFile = DevIOTimeZoneReadFileV2((PCSTR)pSrvFile->sFile.aucDirFileSource,ppsZoneFileOrderWrite,FALSE,NULL);
		if(psZoneFileOrder)
		{
			ChangeIn24( psZoneFileOrder );
		}
	}
	else
	{
		usStateReadFile = DevIOTimeZoneReadFileV2((PCSTR)pSrvFile->sFile.aucDirFileSource,ppsZoneFileOrderWrite,TRUE,NULL);
	}
	
	psCurrentPlanning = 0;
	psCurrentPlanningDay = 0;
	psCurrentPlanningDayTimePeriod = 0;
	psCurrentPlanningException = 0;
	psCurrentPlanningExceptionDay = 0;
	psCurrentPlanningExceptionDayTimePeriod = 0;
	Iq2Z1Name = nullptr;
	Iq2Z2Name = nullptr;
	Iq2Z3Name = nullptr;
	Iq2Z4Name = nullptr;
	Iq2Z5Name = nullptr;
	ListDiscoveryIq2Ph.Clear();
	ListDiscoveryIq3Ph.Clear();
	ListDiscoveryIq2Ph.Add("Z1,1(E,F,G,H,I,J),Z1,2(E,F,G,H,I,J),Z1,3(E,F,G,H,I,J),Z1,4(E,F,G,H,I,J),Z1,5(E,F,G,H,I,J)");
	ListDiscoveryIq2Ph.Add("Z1,6(E,F,G,H,I,J),Z1,7(E,F,G,H,I,J),Z1,8(E,F,G,H,I,J),Z1,9(E,F,G,H,I,J),Z1,10(E,F,G,H,I,J)");
	ListDiscoveryIq2Ph.Add("Z1,11(E,F,G,H,I,J),Z1,12(E,F,G,H,I,J),Z1,13(E,F,G,H,I,J),Z1,14(E,F,G,H,I,J)");
	ListDiscoveryIq2Ph.Add("Z2,1(E,F,G,H,I,J),Z2,2(E,F,G,H,I,J),Z2,3(E,F,G,H,I,J),Z2,4(E,F,G,H,I,J),Z2,5(E,F,G,H,I,J)");
	ListDiscoveryIq2Ph.Add("Z2,6(E,F,G,H,I,J),Z2,7(E,F,G,H,I,J),Z2,8(E,F,G,H,I,J),Z2,9(E,F,G,H,I,J),Z2,10(E,F,G,H,I,J)");
	ListDiscoveryIq2Ph.Add("Z2,11(E,F,G,H,I,J),Z2,12(E,F,G,H,I,J),Z2,13(E,F,G,H,I,J),Z2,14(E,F,G,H,I,J)");
	ListDiscoveryIq2Ph.Add("Z3,1(E,F,G,H,I,J),Z3,2(E,F,G,H,I,J),Z3,3(E,F,G,H,I,J),Z3,4(E,F,G,H,I,J),Z3,5(E,F,G,H,I,J)");
	ListDiscoveryIq2Ph.Add("Z3,6(E,F,G,H,I,J),Z3,7(E,F,G,H,I,J),Z3,8(E,F,G,H,I,J),Z3,9(E,F,G,H,I,J),Z3,10(E,F,G,H,I,J)");
	ListDiscoveryIq2Ph.Add("Z3,11(E,F,G,H,I,J),Z3,12(E,F,G,H,I,J),Z3,13(E,F,G,H,I,J),Z3,14(E,F,G,H,I,J)");
	ListDiscoveryIq2Ph.Add("Z4,1(E,F,G,H,I,J),Z4,2(E,F,G,H,I,J),Z4,3(E,F,G,H,I,J),Z4,4(E,F,G,H,I,J),Z4,5(E,F,G,H,I,J)");
	ListDiscoveryIq2Ph.Add("Z4,6(E,F,G,H,I,J),Z4,7(E,F,G,H,I,J),Z4,8(E,F,G,H,I,J),Z4,9(E,F,G,H,I,J),Z4,10(E,F,G,H,I,J)");
	ListDiscoveryIq2Ph.Add("Z4,11(E,F,G,H,I,J),Z4,12(E,F,G,H,I,J),Z4,13(E,F,G,H,I,J),Z4,14(E,F,G,H,I,J)");
	ListDiscoveryIq2Ph.Add("Z5,1(E,F,G,H,I,J),Z5,2(E,F,G,H,I,J),Z5,3(E,F,G,H,I,J),Z5,4(E,F,G,H,I,J),Z5,5(E,F,G,H,I,J)");
	ListDiscoveryIq2Ph.Add("Z5,6(E,F,G,H,I,J),Z5,7(E,F,G,H,I,J),Z5,8(E,F,G,H,I,J),Z5,9(E,F,G,H,I,J),Z5,10(E,F,G,H,I,J)");
	ListDiscoveryIq2Ph.Add("Z5,11(E,F,G,H,I,J),Z5,12(E,F,G,H,I,J),Z5,13(E,F,G,H,I,J),Z5,14(E,F,G,H,I,J)");
	bPhIq2 = false;
	bNamePhIq2 = true;
	bLastPhIq2 = false;
	bCountPhIq3 = true;
	bPhIq3 = false;
};

int DevIOTrendSite::ActRepProg(void)
{
	bool bLastProg = FALSE;
	int iEvt = DEVIO_STATEMACHINE_OK;
	USHORT usError=DEVIO_OK;
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::ActRepProg ",my_ChannelAddress,my_CallAddress);
	PDEVIO_SRV_FILE			psSrvFile;
	psSrvFile = (PDEVIO_SRV_FILE) my_ReqRealTime->pRequest;
	DevIOTrendIQ ^currentIQ = getCurrentIQ(gcnew System::String((PSZ)psSrvFile->aucEquipmentAddress));
	if(currentIQ == nullptr)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::ActRepProg currentIQ == nullptr",my_ChannelAddress,my_CallAddress);
		usError = DEVIO_SYSTEM_ERROR;
	}
	else
	{
		if(my_ReplyRcvd_aReason != Trend::TccSuite::TccServer::tcFailureReason::OK)
		{
			currentIQ->usNBReceiveError++;
			if(my_ReplyRcvd_aReason == Trend::TccSuite::TccServer::tcFailureReason::REQUEST_TIMED_OUT)
			{
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ActRepProg REQUEST_TIMED_OUT ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
				usError = DEVIO_TIMEOUT_RESPONSE;
			}
			else if(my_ReplyRcvd_aReason == Trend::TccSuite::TccServer::tcFailureReason::SYN_IN)
			{
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ActRepProg SYN_IN ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
				usError = DEVIO_DISCONNECTION;
			}
			else if(my_ReplyRcvd_aReason == Trend::TccSuite::TccServer::tcFailureReason::SITE_DISCONNECTED)
			{
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ActRepProg SITE_DISCONNECTED ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
				if(currentIQ->my_bConnect)
				{
					currentIQ->usNBReceiveError = 0;
					if(sDevioTrendInfo.bScreen)
					{
						DevIOScreenMsg(DEVIO_SCR_BLACK,"\nSITE(%s|%s)::IQ(%s)::ActRepProg DEVIO_RID_UNSOLLICITED_DISCONNECTION my_ReplyRcvd_aReason == SITE_DISCONNECTED S:%s IE:%s Ch:%s Call:%s ",
								  my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
								 (PSZ) sDevioTrendInfo.aucServerName,
								 (PSZ) my_pszChannelInterfaceName,
								  my_ChannelAddress,
								  my_CallAddress);
					}
					UCHAR	aucChannelAddress[DEVIO_LEN_ADDRESS+1];
					UCHAR	aucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
					UCHAR	aucEquipmentCallAddress[DEVIO_LEN_CALL_ADDRESS+1];
					memset((PSZ)aucChannelAddress,0,DEVIO_LEN_ADDRESS+1);
					memset((PSZ)aucEquipmentAddress,0,DEVIO_LEN_ADDRESS_EQUIPMENT+1);
					memset((PSZ)aucEquipmentCallAddress,0,DEVIO_LEN_CALL_ADDRESS+1);
					sprintf((PSZ)aucChannelAddress,"%s",my_ChannelAddress);
					sprintf((PSZ)aucEquipmentAddress,"%s",currentIQ->my_iqAddress);
					sprintf((PSZ)aucEquipmentCallAddress,"%s",my_CallAddress);
					DevIOReqUnsollicitedCall2(    (PSZ)sDevioTrendInfo.aucServerName,
										 DEVIO_RID_UNSOLLICITED_DISCONNECTION,
										 (PSZ) this->my_pszChannelInterfaceName,
										 (PSZ) aucChannelAddress,
										 (PSZ) aucEquipmentAddress,
										 (PSZ) aucEquipmentCallAddress,(PSZ) sDevioTrendInfo.aucInternalName);

				}
				usError = DEVIO_DISCONNECTION;
			}
			else
			{
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ActRepProg Reply not ok unknohw reason ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
				usError = DEVIO_NO_OK;
			}
			if(currentIQ->usNBReceiveError > 1)
			{
				if(currentIQ->my_bConnect)
				{
					currentIQ->usNBReceiveError = 0;
					if(sDevioTrendInfo.bScreen)
					{
						DevIOScreenMsg(DEVIO_SCR_BLACK,"\nSITE(%s|%s)::IQ(%s)::ActRepProg DEVIO_RID_UNSOLLICITED_DISCONNECTION NETWORK S:%s IE:%s Ch:%s Call:%s ",
								  my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,
								 (PSZ) sDevioTrendInfo.aucServerName,
								 (PSZ) my_pszChannelInterfaceName,
								  my_ChannelAddress,
								  my_CallAddress);
					}
					UCHAR	aucChannelAddress[DEVIO_LEN_ADDRESS+1];
					UCHAR	aucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
					UCHAR	aucEquipmentCallAddress[DEVIO_LEN_CALL_ADDRESS+1];
					memset((PSZ)aucChannelAddress,0,DEVIO_LEN_ADDRESS+1);
					memset((PSZ)aucEquipmentAddress,0,DEVIO_LEN_ADDRESS_EQUIPMENT+1);
					memset((PSZ)aucEquipmentCallAddress,0,DEVIO_LEN_CALL_ADDRESS+1);
					sprintf((PSZ)aucChannelAddress,"%s",my_ChannelAddress);
					sprintf((PSZ)aucEquipmentAddress,"%s",currentIQ->my_iqAddress);
					sprintf((PSZ)aucEquipmentCallAddress,"%s",my_CallAddress);
					DevIOReqUnsollicitedDisconnectOfANetworkedEq(    (PSZ)sDevioTrendInfo.aucServerName,
										 (PSZ) this->my_pszChannelInterfaceName,
										 (PSZ) aucChannelAddress,
										 (PSZ) aucEquipmentAddress,
										 (PSZ) aucEquipmentCallAddress,(PSZ) sDevioTrendInfo.aucInternalName);

				}
			}
		}
		else
		{
			currentIQ->usNBReceiveError = 0 ;
			if( (my_ReqRealTime->usRid == DEVIO_RID_FILE )&&
				(my_ReplyRcvd_aMsgClass == Trend::TccSuite::TccServer::tcMsgClass::FF)	)
			{
				if(sDevioTrendInfo.bScreen)
				{
					DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ActRepProg FF REPLY_12 \n (%s)REPONSE(%s)",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,my_ReplyRcvd_protocolstring,my_ReplyRcvd_Data);
				}
				usError = DEVIO_OK;		
			}
			else if( (my_ReqRealTime->usRid == DEVIO_RID_FILE )&&
				(my_ReplyRcvd_aMsgClass == Trend::TccSuite::TccServer::tcMsgClass::ACK)	)
			{
				//c'est la reponse à une ecriture
				if(sDevioTrendInfo.bScreen)
						DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ActRepProg ACK_6 ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);	
				//on passe à l'etape suivante
				usError = DEVIO_OK;
			}
			else if( (my_ReqRealTime->usRid == DEVIO_RID_FILE )&&
				(my_ReplyRcvd_aMsgClass == Trend::TccSuite::TccServer::tcMsgClass::NAK)&&
				(my_CtxProg->MsgClass == ((Trend::TccSuite::TccServer::tcMsgClass) 13))	)
			{
				//c'est la reponse à une ecriture
				if(sDevioTrendInfo.bScreen)
						DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ActRepProg NACK_21 ERRASE",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
				
				//on passe à l'etape suivante
				usError = DEVIO_OK;
			}
			else
			{
				if(sDevioTrendInfo.bScreen)
						DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ActRepProg MSGClass=%d ",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress,(short) my_ReplyRcvd_aMsgClass);
				usError = DEVIO_NO_OK;
			}
		}
		if(!usError)
		{
			if(my_CtxProg->usIoCtrl == DEVIO_UNLOAD)
			{
				if(currentIQ->my_bTypeIQ3 == FALSE)
				{
					if(my_CtxProg->bPhIq2)
						usError = my_CtxProg->DecodePhIQ2(my_ReplyRcvd_Data);
					if(my_CtxProg->bNamePhIq2)
						usError = my_CtxProg->DecodeProgNameIQ2(my_ReplyRcvd_Data);
				}
				else
				{
					System::String ^my_ReplyRcvd_DataFiltre;
					my_ReplyRcvd_DataFiltre = FiltreTrameIQ3(my_ReplyRcvd_Data,true);
					if(my_CtxProg->bCountPhIq3)
					{
						usError = my_CtxProg->CountPH(psSrvFile,my_ReplyRcvd_DataFiltre);
						if(my_CtxProg->ListDiscoveryIq3Ph.Count == 0)
							my_CtxProg->bLastPhIq3 = true;
					}
					else
					{
						if(my_CtxProg->usVersion < 3)
						{
							try{
								usError = my_CtxProg->DecodePhIQ3V1(psSrvFile,my_ReplyRcvd_DataFiltre);
							}
							catch(Exception^ e)
							{	
								DevIOScreenMsg(DEVIO_SCR_RED,"\n DecodePhIQ3V1 Exception");
								DevIOScreenMsg(DEVIO_SCR_RED,"\n DecodePhIQ3V1 Exception msg:%s",e->ToString());
								usError = DEVIO_SYSTEM_ERROR;
							}	
						}
						else
						{
							try{
								usError = my_CtxProg->DecodePhIQ3V3(psSrvFile,my_ReplyRcvd_DataFiltre);
							}
							catch(Exception^ e)
							{	
								DevIOScreenMsg(DEVIO_SCR_RED,"\n DecodePhIQ3V3 Exception");
								DevIOScreenMsg(DEVIO_SCR_RED,"\n DecodePhIQ3V3 Exception msg:%s",e->ToString());
								usError = DEVIO_SYSTEM_ERROR;
							}	
						}
					}
				}
			}	
		}
		if(my_CtxProg->usIoCtrl == DEVIO_UNLOAD)
		{
			//On lit tous en une seule requete
			if(currentIQ->my_bTypeIQ3)
				bLastProg = my_CtxProg->bLastPhIq3;
			else
				bLastProg = my_CtxProg->bLastPhIq2;
		}
		else
		{
			if((my_CtxProg->usVersion < 3)||(currentIQ->my_bTypeIQ3 == FALSE))
			{
				if(currentIQ->my_bTypeIQ3 == FALSE)
					bLastProg = my_CtxProg->CurrentPartNext();
				else
				{
					if(my_CtxProg->EncodedIq3PhV1.Count == 0)
						bLastProg = true;
					else
						bLastProg = false;
				}
			}
			else
			{
				if(my_CtxProg->EncodedIq3PhV3.Count == 0)
					bLastProg = true;
				else
					bLastProg = false;
			}
		}
	}
	if((bLastProg)||(usError))
	{	
		if((!usError)&&(my_CtxProg->usIoCtrl == DEVIO_UNLOAD))
		{
			if(currentIQ->my_bTypeIQ3 == FALSE)
				usError = my_CtxProg->finalysePhsIq2(psSrvFile);
			else
				usError = my_CtxProg->finalysePhsIq3(psSrvFile);
		}
		//si on a une erreur en ecriture du fichier on arrete les frais
		AckRequestWithState(my_ReqRealTime->pRequest,my_ReqRealTime->usRid,usError);
		my_ReqRealTime->FreeRequest();
		my_ReqRealTime = nullptr;
		if(my_CtxProg != nullptr)
			my_CtxProg->Free();
		my_CtxProg = nullptr;
		iEvt = this->GetEvtReqCnxDcnx();
		if(iEvt == DEVIO_STATEMACHINE_OK)
		{
			iEvt = this->GetEvtReqRealTime();	
		}
	}
	else
	{
		iEvt = EVT_PROG_NEXT;
	}
	this->my_ReplyRcvd_Data = nullptr;
	this->my_ReplyRcvd_protocolstring = nullptr;	
	return iEvt;
};

int DevIOTrendSite::ActRetablirAutoDisco(void)
{
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::ActRetablirAutoDisco ",my_ChannelAddress,my_CallAddress);
	int iEvt = this->GetEvtReqCnxDcnx();
	if(iEvt == DEVIO_STATEMACHINE_OK)
	{
		iEvt = this->GetEvtReqRealTime();	
	}
	return iEvt;
};

int DevIOTrendSite::ActRetablirProg(void)
{
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::ActRetablirProg ",my_ChannelAddress,my_CallAddress);
	int iEvt = this->GetEvtReqCnxDcnx();
	if(iEvt == DEVIO_STATEMACHINE_OK)
	{
		iEvt = this->GetEvtReqRealTime();
	}
	return iEvt;
};
	
void DevIOTrendSite::EmpileReqCnxDcnx(PSZ pszSrc,PVOID pReq,USHORT usRidReq,ULONG ulLengthReq,USHORT usPriorityReq)
{
	DevIOTrendRequest^	Req;
	Req = gcnew DevIOTrendRequest(pszSrc,pReq,usRidReq,ulLengthReq,usPriorityReq);
	my_SyncQueueReqCnxDcnx->Enqueue(Req);
};

void DevIOTrendSite::EmpileReqRealTime(PSZ pszSrc,PVOID pReq,USHORT usRidReq,ULONG ulLengthReq,USHORT usPriorityReq)
{
	DevIOTrendRequest^	Req;
	Req = gcnew DevIOTrendRequest(pszSrc,pReq,usRidReq,ulLengthReq,usPriorityReq);
	my_SyncQueueReqRealTime->Enqueue(Req);
};

void DevIOTrendSite::DepileReqCnxDcnx(void)
{
	my_ReqCnxDcnx = (DevIOTrendRequest ^) my_SyncQueueReqCnxDcnx->Dequeue();
};

void DevIOTrendSite::DepileReqRealTime(void)
{
	DevIOTrendRequest ^myReqRealtimeTmp;
	myReqRealtimeTmp = (DevIOTrendRequest ^) my_SyncQueueReqRealTime->Dequeue();
	if(myReqRealtimeTmp->usRid == DEVIO_RID_HISTORICAL)
		my_ReqHisto = myReqRealtimeTmp;
	else if(myReqRealtimeTmp->usRid == DEVIO_RID_EQUIPMENT)
		my_ReqCnxDcnx = myReqRealtimeTmp;
	else
		my_ReqRealTime = myReqRealtimeTmp;
};


int DevIOTrendSite::GetEvtReqCnxDcnx(void)
{
	int iEvt = DEVIO_STATEMACHINE_OK;
	DevIOTrendRequest^ Req;
	if(my_SyncQueueReqCnxDcnx->Count)
		Req = (DevIOTrendRequest ^) my_SyncQueueReqCnxDcnx->Peek();
	else
		Req =nullptr;	
	if(Req != nullptr)
	{
		switch(Req->usRid)
		{
			case DEVIO_RID_CONNECTION:
				iEvt = EVT_CNX;
			break;
			case DEVIO_RID_DISCONNECTION:
				iEvt = EVT_DCNX;
			break;
			case DEVIO_RID_EQUIPMENT:
				PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment = (PDEVIO_SRV_IOCTRL_EQUIPMENT) Req->pRequest;
				if(psReqEquipment->sIoCtrl.usClass == DEVIO_CNX)
					iEvt = EVT_LOGIN;
				else if(psReqEquipment->sIoCtrl.usClass == DEVIO_DISCNX)
				{
					if(psReqEquipment->sIoCtrl.usFunction == DEVIO_DCNX_UNSOLLICITED)
						iEvt = EVT_UNSOLL_DCNX;
					else
						iEvt = EVT_DISLOGIN;
				}
			break;
		};
		Req = nullptr;
	}
	return iEvt;	
};

int DevIOTrendSite::GetEvtReqRealTime(void)
{
	int iEvt = DEVIO_STATEMACHINE_OK;
	DevIOTrendRequest^ Req;
	if(my_SyncQueueReqRealTime->Count)
		Req = (DevIOTrendRequest ^) my_SyncQueueReqRealTime->Peek();
	else
		Req =nullptr;	
	if(Req != nullptr)
	{
		switch(Req->usRid)
		{
			case DEVIO_RID_READ :
			case DEVIO_RID_WRITE :
			case DEVIO_RID_READ_DAYTIME:
			case DEVIO_RID_WRITE_DAYTIME:
				iEvt = EVT_DEM_REQ;	
			break;
			case DEVIO_RID_DISCOVERY:
				iEvt = EVT_AUTO_DISCO_START;	
			break;
			case DEVIO_RID_FILE:
				iEvt = EVT_PROG_START;	
			break;
			case DEVIO_RID_HISTORICAL:
				{
				PDEVIO_SRV_HISTORICAL pSrvHistorical = (PDEVIO_SRV_HISTORICAL) Req->pRequest;
				System::String ^AddHisto;
				AddHisto = gcnew String((PCHAR) pSrvHistorical->sHistorical.aucDirFileEquipment);
				if(	AddHisto->Contains(L"P")&& (!sDevioTrendInfo.bOldHisto))
					iEvt = EVT_DEM_HISTO2;
				else
					iEvt = EVT_DEM_HISTO;
				}
				break;
			case DEVIO_RID_EQUIPMENT:
				iEvt = EVT_LOGIN2;
				break;
			default:
				iEvt = EVT_DEM_REQ;
			break;

		}
		Req = nullptr;
	}
	return iEvt;
};


System::String ^GetEquipmentAddressOfRequest(PVOID pRequest,USHORT usRid)
{
PDEVIO_SRV_IOCTRL_EQUIPMENT    psSrvEq;
PDEVIO_SRV_READWRITE	psSrvReadWrite;
PDEVIO_SRV_HISTORICAL	psSrvHisto;
PDEVIO_SRV_TIME		 psSrvTime;
PDEVIO_SRV_FILE pReqFile;
PDEVIO_SRV_HEADER pReqHeader;
PDEVIO_SRV_EQUIPMENT_DISCOVERY pSrvdiscovery;
PDEVIO_SRV_CNX psReqCnxDcnx;
System::String ^ aAdd=nullptr;
	// On acquitte la demande au serveur.
	switch(usRid)
	{
	case DEVIO_RID_CONNECTION:
	case DEVIO_RID_DISCONNECTION:
		psReqCnxDcnx = (PDEVIO_SRV_CNX)	pRequest;
		aAdd = gcnew System::String((PSZ)psReqCnxDcnx->aucEquipmentAddress);
	break;
	case DEVIO_RID_EQUIPMENT:
		// CF ??
		psSrvEq = (PDEVIO_SRV_IOCTRL_EQUIPMENT) pRequest ;
		aAdd = gcnew System::String((PSZ)psSrvEq->sEquipment[0].aucAddress);
		break;
	case DEVIO_RID_UNSOLLICITED_READ :	
	case DEVIO_RID_READ :
	case DEVIO_RID_WRITE :
		psSrvReadWrite = (PDEVIO_SRV_READWRITE)pRequest ;
		aAdd = gcnew System::String((PSZ)psSrvReadWrite->aucEquipmentAddress);
		break;
	case DEVIO_RID_DISCOVERY:
		pSrvdiscovery = (PDEVIO_SRV_EQUIPMENT_DISCOVERY) pRequest;
		aAdd = gcnew System::String((PSZ)pSrvdiscovery->aucEquipmentAddress);
		break;
	case DEVIO_RID_READ_DAYTIME :
	case DEVIO_RID_WRITE_DAYTIME :
		psSrvTime = (PDEVIO_SRV_TIME)pRequest ;
		aAdd = gcnew System::String((PSZ)psSrvTime->aucEquipmentAddress);
		break;
	case DEVIO_RID_HISTORICAL:
		psSrvHisto = (PDEVIO_SRV_HISTORICAL)pRequest ;
		aAdd = gcnew System::String((PSZ)psSrvHisto->aucEquipmentAddress);
		break;
	case DEVIO_RID_FILE:
		pReqFile = (PDEVIO_SRV_FILE)pRequest;
		aAdd = gcnew System::String((PSZ)pReqFile->aucEquipmentAddress);
		break;
	default:
		pReqHeader = (PDEVIO_SRV_HEADER)pRequest;
		aAdd = gcnew System::String((PSZ)pReqHeader->sPassport.psEquipment->aucAddress);
		break;
	}
	return aAdd;
}



VOID AckRequestWithState(PVOID pRequest,USHORT usRid,USHORT usState)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;
PDEVIO_SRV_IOCTRL_EQUIPMENT    psSrvEq;
PDEVIO_SRV_CNX	psReqCnxDcnx;
PDEVIO_SRV_READWRITE	psSrvReadWrite;
PDEVIO_SRV_HISTORICAL	psSrvHisto;
PDEVIO_SRV_TIME		 psSrvTime;
PDEVIO_SRV_FILE pReqFile;
PDEVIO_SRV_IOCTRL pReqIoCtrl;
PDEVIO_SRV_EQUIPMENT_DISCOVERY pSrvdiscovery;
USHORT usCmp;
_DEVIO_TIME sDevIOTime;

	// Datation
	DevIOGetTime(&sDevIOTime);

	// On acquitte la demande au serveur.
	switch(usRid)
	{
	case DEVIO_RID_CONNECTION:
	case DEVIO_RID_DISCONNECTION:
		psReqCnxDcnx = (PDEVIO_SRV_CNX) pRequest ;
		if(usState == DEVIO_EQUIPMENT_DISCONNECTION)
			usState = DEVIO_DISCONNECTION;
		psReqCnxDcnx->sHeader.sStatus.usChannel = usState;
		psReqCnxDcnx->sHeader.sStatus.usEquipment = usState;
	case DEVIO_RID_EQUIPMENT:
		// CF ??
		psSrvEq = (PDEVIO_SRV_IOCTRL_EQUIPMENT) pRequest ;
		psSrvEq->sEquipment[0].sStatus.usEquipment = usState ;
		break;
	
	case DEVIO_RID_READ :
	case DEVIO_RID_WRITE :
		psSrvReadWrite = (PDEVIO_SRV_READWRITE)pRequest ;

		for(usCmp = 0 ; usCmp < psSrvReadWrite->usNumberOfData ; usCmp++)
		{
			// état final des infos
			psSrvReadWrite->sObject[usCmp].usState = usState ;
			// datation
			psSrvReadWrite->sObject[usCmp].sTime = sDevIOTime ;
		}

		break;
	case DEVIO_RID_DISCOVERY:
		_DEVIO_PSTRUCT	sDevIODBStruct;
		_DEVIO_EQUIPMENT sDevIOEquipment;
		pSrvdiscovery = (PDEVIO_SRV_EQUIPMENT_DISCOVERY) pRequest;
		DEVIO_DISCOVERY_OBJECT_HANDLE	HandleEquipementDiscovery;

		memset( &sDevIOEquipment, 0, sizeof(sDevIOEquipment) );

		strcpy( (PSZ)sDevIOEquipment.aucCallAddress, (PSZ)pSrvdiscovery->aucEquipmentCallAddress); 
		strcpy( (PSZ)sDevIOEquipment.aucAddress, (PSZ)pSrvdiscovery->aucEquipmentAddress );
		strcpy( (PSZ)sDevIOEquipment.aucParameters,(PSZ)pSrvdiscovery->aucEquipmentParameters );

		sDevIODBStruct.psEquipment = &sDevIOEquipment;


		DevIOStartDiscovery(	pSrvdiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
								DEVIO_EQUIPMENT,		//	
								sDevIODBStruct, // 
								0,			// autres paramètres découverts Version
								NULL, // tableaux des paramètres découverts
								&HandleEquipementDiscovery,DEVIO_NO_FLAG);		

		DevIOStopDiscovery(HandleEquipementDiscovery,usState,0);
		pSrvdiscovery->sHeader.sStatus.usEquipment = usState;

		break;
	case DEVIO_RID_UNSOLLICITED_READ :
		psSrvReadWrite = (PDEVIO_SRV_READWRITE)pRequest ;

		for(usCmp = 0 ; usCmp < psSrvReadWrite->usNumberOfData ; usCmp++)
		{
			// état final des infos
			psSrvReadWrite->sObject[usCmp].usState = usState ;
			// datation
			psSrvReadWrite->sObject[usCmp].sTime = sDevIOTime ;
		}

		break;

	case DEVIO_RID_READ_DAYTIME :
	case DEVIO_RID_WRITE_DAYTIME :
		// Lecture écriture de l'heure équipement.
		psSrvTime = (PDEVIO_SRV_TIME)pRequest ;

		psSrvTime->sTime = sDevIOTime ;
		// Etat de l'info Date Heure.
		psSrvTime->usState = usState ;
		break;
	
	case DEVIO_RID_HISTORICAL:
		psSrvHisto = (PDEVIO_SRV_HISTORICAL)pRequest ;
		
		
		// datation de l'hitorique
		psSrvHisto->sTime = sDevIOTime;

		// Etat de l'info Date Heure.
		psSrvHisto->usState = usState ;

		break;

	case DEVIO_RID_FILE:
		pReqFile = (PDEVIO_SRV_FILE)pRequest;
		
		pReqFile->usState = usState ;

		break;

	case DEVIO_RID_IOCTRL:
		pReqIoCtrl = (PDEVIO_SRV_IOCTRL)pRequest;

		pReqIoCtrl->usState = usState ;
		 
		break;

	}

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Acquittement du serveur pour %d",usRid);

}
DevIOTrendIQ::DevIOTrendIQ( System::String ^aChannelAd, System::String ^aCallAd, System::String ^aEqAd, System::String ^aEquipmentParameter, System::String ^aEquipmentPassword)
{
	my_sIQTimeEqualUpperLower = IQ_TIME_EQUAL;
	my_bTypeIQ3 = FALSE;
	my_bTypeIQeco32 = FALSE;
	my_bUseProtocolV2 = FALSE;
	my_bErrorLastCnx = false;
	usNBReceiveError=0;
	my_bConnectInProgress=false;
	my_iqAddress = aEqAd;
	my_EquipmentParameter = aEquipmentParameter;
	realLan = -1;
	short OutStation = -1;
	short Lan = -1;
	bool bUseLan0ForIP=false;
	bool bUseRealLanwith3xtend=false;
	if(my_Tua != nullptr)
		delete my_Tua;
	my_Tua = nullptr;
	my_Tua = gcnew Trend::TccSuite::TcTuaC::Tua();
	if(System::String::IsNullOrEmpty(aEquipmentParameter) == false)
	{
		if(aEquipmentParameter->Contains(L"-USELAN"))
			bUseRealLanwith3xtend = true;
	}
	my_Tua->FriendlyName = gcnew String((PSZ)sDevioTrendInfo.aucInternalName);
	String ^Cnc = aChannelAd;
	String ^CncReal;
	String ^CallAd = aCallAd;
	String ^CallAdTel;
	String ^Vn;
	if( (CallAd->Contains(L"-PSTN "))&&
		((Cnc->Contains(L"/TMN,"))||
		 (Cnc->Contains(L"/TMNE,")) )		)
	{
		int indexVnc = Cnc->IndexOf(L"/TMN");
		//CNC serial or IP point d'accés local
		CncReal = Cnc->Remove(indexVnc);
		// TMNH modem point d'accés distant
		Vn = Cnc->Substring(indexVnc+1);
		//type modem
		if(Vn->Contains(L"TMN,"))
			my_Tua->VnSpec->Technology = Trend::TccSuite::TcTuaC::tcVnTech::TC_VNTECH_TMNH;
		else if(Vn->Contains(L"TMNE,"))
			my_Tua->VnSpec->Technology = Trend::TccSuite::TcTuaC::tcVnTech::TC_VNTECH_TMNE;
		else
			my_Tua->VnSpec->Technology = Trend::TccSuite::TcTuaC::tcVnTech::TC_VNTECH_UNKNOWN;
		//telephone
		CallAdTel = CallAd->Remove(0,(int) strlen("-PSTN "));
		my_Tua->VnSpec->WanNumber = CallAdTel;
		//DIALER			
		if(Vn->Contains(",I"))
		{
			int indexStartDialer;
			int indexcurrentDialer=0;	
			do{
				indexStartDialer = Vn->IndexOf(L",I",indexcurrentDialer);
				if(indexStartDialer >= 0)
				{
					System::String ^dialer;			
					indexcurrentDialer = indexStartDialer+1;
					int indexStopDialer = Vn->IndexOf(L',',indexcurrentDialer);
					if(indexStopDialer >= indexStartDialer+2)
						dialer  = Vn->Substring(indexStartDialer+2,indexStopDialer-(indexStartDialer+2));
					else
						dialer = Vn->Substring(indexStartDialer+2);
					try{
						short sdialer = Convert::ToInt16(dialer);
						my_Tua->VnSpec->AddDialer(TRUE,sdialer);				
					}
					catch( System::OverflowException^)
					{
					}
					catch( System::FormatException^)
					{			
					}
					catch( System::ArgumentException^)
					{			
					}			
				}		
			}while(indexStartDialer >= 0);
		}
		if(Vn->Contains(",L"))
		{
			int indexStartDialer;
			int indexcurrentDialer=0;	
			do{
				indexStartDialer = Vn->IndexOf(L",L",indexcurrentDialer);
				if(indexStartDialer >= 0)
				{
					System::String ^dialer;			
					indexcurrentDialer = indexStartDialer+1;
					int indexStopDialer = Vn->IndexOf(L',',indexcurrentDialer);
					if(indexStopDialer >= indexStartDialer+2)
						dialer  = Vn->Substring(indexStartDialer+2,indexStopDialer-(indexStartDialer+2));
					else
						dialer = Vn->Substring(indexStartDialer+2);
					try{
						short sdialer = Convert::ToInt16(dialer);
						my_Tua->VnSpec->AddDialer(FALSE,sdialer);
					}
					catch( System::OverflowException^)
					{
					}
					catch( System::FormatException^)
					{					
					}
					catch( System::ArgumentException^)
					{					
					}			
				}		
			}while(indexStartDialer >= 0);
		}
	}
	else
	{
		if(String::IsNullOrEmpty(CallAd))
		{
			// liason directe sans calladresse!
			CncReal = Cnc;
		}
		else if(CallAd->Contains(L"-TCP S "))
		{
			//calladresse de type TCPIP DEVIO
			// "-TCP S 10.1.19.199 10101" ou "-TCP S hostname 10101"
			bUseLan0ForIP = true;
			String ^CallAdTCPIP;
			String ^tcp_s = gcnew String("-TCP S ");
			CallAdTCPIP = CallAd->Remove(CallAd->IndexOf(tcp_s),tcp_s->Length);
			if(CallAdTCPIP->Contains(L" "))
			{
				CallAdTCPIP = CallAdTCPIP->Replace(L' ',L',');	
			}
			CncReal = Cnc + CallAdTCPIP;
		}
		else
		{
			String ^CallAdTCPIP;
			if(CallAd->Contains(L":"))
			{
				bUseLan0ForIP = true;
				//calladresse de type TCPIP
				// 10.1.19.199:10101 ou hostname:10101 				
				CallAdTCPIP = CallAd->Replace(L':',L',');				
			}
			else
				CallAdTCPIP = CallAd;
			//en attendant evolution du decodage xml
			if(CallAdTCPIP->Contains(L"-PSTN "))
			{
				String ^pstn = gcnew String("-PSTN ");
				CallAdTCPIP = CallAdTCPIP->Remove(CallAdTCPIP->IndexOf(pstn),pstn->Length);
			}	 
			CncReal = Cnc + CallAdTCPIP;
		}
	}
	my_Tua->CncSpecs->FieldString = CncReal;
	if(aEqAd->Contains("L") && aEqAd->Contains("O"))
	{
		if(aEqAd->IndexOf("O") > aEqAd->IndexOf("L"))
		{
			System::String ^strLan = aEqAd->Substring(aEqAd->IndexOf("L")+1) ;
			strLan = strLan->Remove(strLan->IndexOf("O"));
			System::String ^strOutStation = aEqAd->Substring(aEqAd->IndexOf("O")+1);
			if(strOutStation->Contains(" "))
			{
				strOutStation = strOutStation->Remove(strOutStation->IndexOf(" "));
			}
			try{
				Lan = Convert::ToInt16(strLan);
				realLan = Lan;
				OutStation = Convert::ToInt16(strOutStation);
				if((bUseLan0ForIP)&&(bUseRealLanwith3xtend==false))
				{
					Lan = 0;
				}
				my_Tua->Lan->Address = Lan;
				my_Tua->Outstation->Address = OutStation;
			}
			catch( System::OverflowException^)
			{
			}
			catch( System::FormatException^)
			{					
			}
			catch( System::ArgumentException^)
			{					
			}			
		}
	}
	if (System::String::IsNullOrEmpty(aEquipmentPassword) == false)
	{
		DevIOScreenMsg(DEVIO_SCR_BLACK, "\nDevIOTrendIQ(%s)::constructor set PIN CODE: %s", my_Tua->TuaString, aEquipmentPassword);
		my_Tua->Outstation->Pin = aEquipmentPassword;
	}
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\nDevIOTrendIQ::DevIOTrendIQ(%s)",my_Tua->TuaString);
}

DevIOTrendIQ ^ DevIOTrendSite::getCurrentIQ(System::String^ IqAd)
{
	DevIOTrendIQ ^ currentIq=nullptr;
	int i = 0;
	while(i < ListIQs.Count)
	{
		if(	ListIQs[i]->my_iqAddress == IqAd)
		{
			currentIq = ListIQs[i];				
			return(currentIq);
		}
		i++;
	}
	return(currentIq);
}

DevIOTrendSite::DevIOTrendSite( PDEVIO_SRV_CNX psReqSrvCnx)
{
	my_ChannelAddress = gcnew System::String((PSZ) psReqSrvCnx->sChannel.aucAddress);
	my_CallAddress = gcnew System::String((PSZ) psReqSrvCnx->aucEquipmentCallAddress);

	System::String^ aEquipmentPassword;
	char password[256 + 1];
	if (DevIOKitUnscrambleText64((PSZ)psReqSrvCnx->aucEquipmentPassword, password, 256) == DEVIO_OK)
		aEquipmentPassword = gcnew String(password);
	else
		aEquipmentPassword = gcnew String("");

	ListIQs.Add(gcnew DevIOTrendIQ(my_ChannelAddress, my_CallAddress, gcnew System::String((PSZ)psReqSrvCnx->aucEquipmentAddress), gcnew System::String((PSZ)psReqSrvCnx->aucEquipmentParameters), gcnew System::String(aEquipmentPassword)));
	my_pszChannelInterfaceName =(PSZ) new UCHAR[DEVIO_NAME_LAYER+1];
	usProtoStringCount=0;
	my_currentProtocolV2=false;
	//initialisation des queues et de leur wrapper de synchronisation
	my_QueueReqCnxDcnx = gcnew System::Collections::Queue();
	my_QueueReqRealTime = gcnew System::Collections::Queue();
	my_SyncQueueReqCnxDcnx = System::Collections::Queue::Synchronized(my_QueueReqCnxDcnx);
	my_SyncQueueReqRealTime = System::Collections::Queue::Synchronized(my_QueueReqRealTime);
	my_CtxDiscov = nullptr;
	my_ReqCnxDcnx = nullptr;
	my_ReqRealTime = nullptr;
	my_ReqHisto = nullptr;
	my_TccRequestsender = nullptr;
	my_TccSiteCommunicator = nullptr; //pour l'etat du dialogue avec l'equipement modem etc..
	my_ptrevConnectionState = nullptr; //pour l'etat du dialogue avec l'equipement;
	my_TccDiagnosticMgr = nullptr; //pour tracer les echanges
	my_ptrevFrameCameInFromCNCEventHandler = nullptr; //evenement trame entrante;
	my_ptrevFrameGoneOutToCNCEventHandler =nullptr;  //evenement trame sortante;
	my_RequestPool = nullptr;
	my_TpuLog = nullptr;
	my_ptrReplyRcvd = nullptr;
	my_ptrLongHandProgress = nullptr;
	my_ptrNewLogData = nullptr;
	bTemporizeResponse = false;
	//init automate + son mutex de protection
	my_StateMachineMutex = new DevIOIETrendMutex();
	StateMachineSetup((P_STATEMACHINE_TRANSITIONS)TransitionsIQ,MAX_ETATS,MAX_EVTS,"toto",ATT_NEUTRE);
	//int timer LIFE
	My_delegateTimerLifeCallBack = gcnew System::Threading::TimerCallback(this,&DevIOTrendSite::timerlifecallBack);
	My_TimerLife = gcnew System::Threading::Timer(My_delegateTimerLifeCallBack);
	iTimeOutLife = 120000;
	bTimeoutLife = false;
	this->StartTimer();
	
}

DevIOTrendSite::DevIOTrendSite( PSZ pszEquipmentAddress,PSZ pszEquipmentCallAddress,PSZ pszChannelAddress,PSZ pszEquipmentParameters, PSZ pszEquipmentPassword)
{
	my_ChannelAddress = gcnew System::String((PSZ) pszChannelAddress);
	my_CallAddress = gcnew System::String((PSZ) pszEquipmentCallAddress);

	System::String^ aEquipmentPassword;
	char password[256 + 1];
	if (DevIOKitUnscrambleText64(pszEquipmentPassword, password, 256) == DEVIO_OK)
		aEquipmentPassword = gcnew String(password);
	else
		aEquipmentPassword = gcnew String("");

	ListIQs.Add(gcnew DevIOTrendIQ(my_ChannelAddress, my_CallAddress, gcnew System::String(pszEquipmentAddress), gcnew System::String(pszEquipmentParameters), gcnew System::String(aEquipmentPassword)));
	my_pszChannelInterfaceName =(PSZ) new UCHAR[DEVIO_NAME_LAYER+1];
	usProtoStringCount=0;
	my_currentProtocolV2=false;
	//initialisation des queues et de leur wrapper de synchronisation
	my_QueueReqCnxDcnx = gcnew System::Collections::Queue();
	my_QueueReqRealTime = gcnew System::Collections::Queue();
	my_SyncQueueReqCnxDcnx = System::Collections::Queue::Synchronized(my_QueueReqCnxDcnx);
	my_SyncQueueReqRealTime = System::Collections::Queue::Synchronized(my_QueueReqRealTime);
	my_CtxDiscov = nullptr;
	my_ReqCnxDcnx = nullptr;
	my_ReqRealTime = nullptr;
	my_ReqHisto = nullptr;
	my_TccRequestsender = nullptr;
	my_TccSiteCommunicator = nullptr; //pour l'etat du dialogue avec l'equipement modem etc..
	my_ptrevConnectionState = nullptr; //pour l'etat du dialogue avec l'equipement;
	my_TccDiagnosticMgr = nullptr; //pour tracer les echanges
	my_ptrevFrameCameInFromCNCEventHandler = nullptr; //evenement trame entrante;
	my_ptrevFrameGoneOutToCNCEventHandler =nullptr;  //evenement trame sortante;
	my_RequestPool = nullptr;
	my_TpuLog = nullptr;
	my_ptrReplyRcvd = nullptr;
	my_ptrLongHandProgress = nullptr;
	my_ptrNewLogData = nullptr;
	bTemporizeResponse = false;
	//init automate + son mutex de protection
	my_StateMachineMutex = new DevIOIETrendMutex();
	StateMachineSetup((P_STATEMACHINE_TRANSITIONS)TransitionsIQ,MAX_ETATS,MAX_EVTS,"toto",ATT_NEUTRE);
	//int timer LIFE
	My_delegateTimerLifeCallBack = gcnew System::Threading::TimerCallback(this,&DevIOTrendSite::timerlifecallBack);
	My_TimerLife = gcnew System::Threading::Timer(My_delegateTimerLifeCallBack);
	iTimeOutLife = 120000;
	bTimeoutLife = false;
	this->StartTimer();
}



void DevIOTrendSite::FreeIQRequestsRealtimeHisto(void)
{
	//on suprime toutes les request DEVIO en pile
	
	while(my_SyncQueueReqRealTime->Count > 0)
	{
		DevIOTrendRequest^	Req;
		Req = (DevIOTrendRequest ^) my_SyncQueueReqRealTime->Dequeue();
		if(Req->usRid == DEVIO_RID_EQUIPMENT)
			AckRequestWithState(Req->pRequest,Req->usRid,DEVIO_EQUIPMENT_DISCONNECTION);
		else
			AckRequestWithState(Req->pRequest,Req->usRid,DEVIO_NO_BD_REFRESH);
		Req->FreeRequest();
	}
}

void DevIOTrendSite::ResetAllErrorLastCnx(void)
{
	int i=0;
	while(i < ListIQs.Count)
	{
		ListIQs[0]->my_bErrorLastCnx = false; 
		i++;
	}
}

void DevIOTrendSite::FreeIQRequests(System::String ^aIqAddress)
{
	//on suprime toutes les request DEVIO en pile
	int imax = my_SyncQueueReqCnxDcnx->Count;
	for(int i=0; i < imax; i++)
	{
		DevIOTrendRequest^	Req;
		Req = (DevIOTrendRequest ^) my_SyncQueueReqCnxDcnx->Dequeue();
		System::String ^add = GetEquipmentAddressOfRequest(Req->pRequest,Req->usRid);
		if(add == aIqAddress)
		{
			AckRequestWithState(Req->pRequest,Req->usRid,DEVIO_EQUIPMENT_DISCONNECTION);
			Req->FreeRequest();
		}
		else
		{
			my_SyncQueueReqCnxDcnx->Enqueue(Req);
		}
	}

	imax = my_SyncQueueReqRealTime->Count;
	for(int i=0; i < imax; i++)
	{
		DevIOTrendRequest^	Req;
		Req = (DevIOTrendRequest ^) my_SyncQueueReqRealTime->Dequeue();
		System::String ^add = GetEquipmentAddressOfRequest(Req->pRequest,Req->usRid);
		if(add == aIqAddress)
		{
			if(Req->usRid == DEVIO_RID_EQUIPMENT)
				AckRequestWithState(Req->pRequest,Req->usRid,DEVIO_EQUIPMENT_DISCONNECTION);
			else
				AckRequestWithState(Req->pRequest,Req->usRid,DEVIO_NO_BD_REFRESH);
			Req->FreeRequest();
		}
		else
		{
			my_SyncQueueReqRealTime->Enqueue(Req);
		}
	}
	
}

void DevIOTrendSite::FreeAllRequests(void)
{
	//le requete de deconnexion la requete en cour on l'arrette!
	if(my_ReqCnxDcnx != nullptr)
	{
		AckRequestWithState(my_ReqCnxDcnx->pRequest,my_ReqCnxDcnx->usRid,DEVIO_EQUIPMENT_DISCONNECTION);
		my_ReqCnxDcnx->FreeRequest();
		my_ReqCnxDcnx = nullptr;
	}
	//quelque soit la requete en cour on l'arrette!
	if(my_ReqRealTime != nullptr)
	{
		if(my_ReqRealTime->usRid == DEVIO_RID_EQUIPMENT)
			AckRequestWithState(my_ReqRealTime->pRequest,my_ReqRealTime->usRid,DEVIO_EQUIPMENT_DISCONNECTION);
		else
			AckRequestWithState(my_ReqRealTime->pRequest,my_ReqRealTime->usRid,DEVIO_TIMEOUT_ACTIVITY);
		my_ReqRealTime->FreeRequest();
		my_ReqRealTime = nullptr;
	}
	if(my_ReqHisto != nullptr)
	{
		AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,DEVIO_TIMEOUT_ACTIVITY);
		my_ReqHisto->FreeRequest();
		my_ReqHisto = nullptr;
	}
	//on suprime toutes les request DEVIO en pile
	int imax = my_SyncQueueReqCnxDcnx->Count;
	for(int i=0; i < imax; i++)
	{
		DevIOTrendRequest^	Req;
		Req = (DevIOTrendRequest ^) my_SyncQueueReqCnxDcnx->Dequeue();
		System::String ^add = GetEquipmentAddressOfRequest(Req->pRequest,Req->usRid);
		AckRequestWithState(Req->pRequest,Req->usRid,DEVIO_EQUIPMENT_DISCONNECTION);
		Req->FreeRequest();
		DevIOTrendIQ ^currentIQ  = getCurrentIQ(add);
		if(currentIQ != nullptr)
			currentIQ->my_bConnect = false;	
	}

	imax = my_SyncQueueReqRealTime->Count;
	for(int i=0; i < imax; i++)
	{
		DevIOTrendRequest^	Req;
		Req = (DevIOTrendRequest ^) my_SyncQueueReqRealTime->Dequeue();
		System::String ^add = GetEquipmentAddressOfRequest(Req->pRequest,Req->usRid);
		
		if(Req->usRid == DEVIO_RID_EQUIPMENT)
		{	
			AckRequestWithState(Req->pRequest,Req->usRid,DEVIO_EQUIPMENT_DISCONNECTION);
			DevIOTrendIQ ^currentIQ  = getCurrentIQ(add);
			if(currentIQ != nullptr)
				currentIQ->my_bConnect = false;
		}
		else
			AckRequestWithState(Req->pRequest,Req->usRid,DEVIO_TIMEOUT_ACTIVITY);
		Req->FreeRequest();
	}
	int i = 0;
	while(i < ListIQs.Count)
	{
		DevIOTrendIQ ^currentIQ = ListIQs[i];
		if(currentIQ->my_bConnect)
		{	
			UCHAR	aucChannelAddress[DEVIO_LEN_ADDRESS+1];
			UCHAR	aucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
			UCHAR	aucEquipmentCallAddress[DEVIO_LEN_CALL_ADDRESS+1];
			memset((PSZ)aucChannelAddress,0,DEVIO_LEN_ADDRESS+1);
			memset((PSZ)aucEquipmentAddress,0,DEVIO_LEN_ADDRESS_EQUIPMENT+1);
			memset((PSZ)aucEquipmentCallAddress,0,DEVIO_LEN_CALL_ADDRESS+1);
			sprintf((PSZ)aucChannelAddress,"%s",my_ChannelAddress);
			sprintf((PSZ)aucEquipmentAddress,"%s",currentIQ->my_iqAddress);
			sprintf((PSZ)aucEquipmentCallAddress,"%s",my_CallAddress);
			DevIOReqUnsollicitedCall2(    (PSZ)sDevioTrendInfo.aucServerName,
								 DEVIO_RID_UNSOLLICITED_DISCONNECTION,
								 (PSZ) this->my_pszChannelInterfaceName,
								 (PSZ) aucChannelAddress,
								 (PSZ) aucEquipmentAddress,
								 (PSZ) aucEquipmentCallAddress,(PSZ) sDevioTrendInfo.aucInternalName);
		}
		i++;
	}

}
void DevIOTrendSite::ErraseTccRessource(void)
{
	my_TpuLog = nullptr;
	my_ptrReplyRcvd = nullptr;
	my_TccRequestsender = nullptr;
	my_ptrevFrameCameInFromCNCEventHandler = nullptr;
	my_ptrevFrameGoneOutToCNCEventHandler = nullptr;
	my_TccDiagnosticMgr = nullptr;
	my_ptrevConnectionState = nullptr;
	my_TccSiteCommunicator = nullptr;
}
void DevIOTrendSite::ResetDelaylist(DevIOTrendIQ ^currentIQ)
{
	if(currentIQ->my_Tua->VnSpec != nullptr)
	{
		if(currentIQ->my_Tua->VnSpec->DialerCount)
		{
			if(sDevioTrendInfo.bScreen)
				DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ResetDelaylist",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
			Trend::TccSuite::TccServer::tcConnState my_tcConnState;
			Trend::TccSuite::TccServer::TCCSiteCommunicator ^TccSiteCommunicator;
			if( DevIOTrendInterface::global()->my_TccConnection->MeAsITccConnection->connectToSite(currentIQ->my_Tua->TuaStringCncOnly,false,my_tcConnState, TccSiteCommunicator) == false)
			{
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ResetDelaylist, connectToSite return FALSE",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
			}
			else
			{
				Trend::TccSuite::TccServer::TCCRequestSender ^TccRequestsender;
				if(TccSiteCommunicator != nullptr)
				{
					if(TccSiteCommunicator->MeAsITccSiteCommunicator->giveMeARequestSender(TccRequestsender)==false)
					{
						if(sDevioTrendInfo.bScreen)
							DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ResetDelaylist, giveMeARequestSender return FALSE",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress);
					}
					else
					{
						if(TccRequestsender != nullptr)
						{
							Trend::TccSuite::TccServer::tcSendStatus theSendStatus;
							System::String ^resetDelayList = String::Format("{0}{1}D{1}z{1}X", Convert::ToChar(15), Convert::ToChar(13));
							for(short i=0;i<currentIQ->my_Tua->VnSpec->DialerCount;i++)
							{
								bool ^b;
								b = gcnew bool;
								if(TccRequestsender->MeAsITccRequestSender->sendMessage("V","D","U", Trend::TccSuite::TccServer::tcMsgClass::BEL, resetDelayList, currentIQ->my_Tua->VnSpec->GetDialer(i,*b), 0, theSendStatus))
									DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::IQ(%s)::ResetDelaylist, send OK for TMNH: %d",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress, currentIQ->my_Tua->VnSpec->GetDialer(i,*b));
								else
									DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::IQ(%s)::ResetDelaylist, not send for TMNH: %d",my_ChannelAddress,my_CallAddress,currentIQ->my_iqAddress, currentIQ->my_Tua->VnSpec->GetDialer(i,*b));
							}
						}
					}
				}
			}
		}
	}
}
bool DevIOTrendSite::StartTCC(bool RealConnect,DevIOTrendIQ ^currentIQ)
{
	
	if(sDevioTrendInfo.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::StartTCC",my_ChannelAddress,my_CallAddress);

	Trend::TccSuite::TccServer::tcConnState my_tcConnState;
	
	if(my_TccSiteCommunicator != nullptr)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::StartTCC already done",my_ChannelAddress,my_CallAddress);
		return true;
	}
	if( DevIOTrendInterface::global()->my_TccConnection->MeAsITccConnection->connectToSite(currentIQ->my_Tua->SiteTuaString,RealConnect,my_tcConnState,my_TccSiteCommunicator) == false)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::StartTCC, connectToSite return FALSE",my_ChannelAddress,my_CallAddress);
		return false;
	}
	else
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::StartTCC, connectToSite(TUA=%s) return TRUE",my_ChannelAddress,my_CallAddress,currentIQ->my_Tua->SiteTuaString->ToString());
	}
	if(my_TccSiteCommunicator == nullptr)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::StartTCC, my_TccSiteCommunicator is nullptr ",my_ChannelAddress,my_CallAddress);
		return false;
	}	
				
	my_ptrevConnectionState = gcnew Trend::TccSuite::TccServer::TCCSiteCommunicator::evConnectionStateDelegate(this,&DevIOTrendSite::evConnectionState);
	my_TccSiteCommunicator->evConnectionState::add(my_ptrevConnectionState);
	if(my_TccSiteCommunicator->MeAsITccSiteCommunicator->giveMeTheDiagnosticMgr(my_TccDiagnosticMgr)==false)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::StartTCC giveMeTheDiagnosticMgr return FALSE",my_ChannelAddress,my_CallAddress);
		return false;
	}
	else
	{
		if(sDevioTrendInfo.bScreen)
				DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::StartTCC giveMeTheDiagnosticMgr return TRUE",my_ChannelAddress,my_CallAddress);
	}
	if(my_TccDiagnosticMgr == nullptr)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::StartTCC, my_TccDiagnosticMgr is nullptr ",my_ChannelAddress,my_CallAddress);
		return false;
	}		
	my_ptrevFrameCameInFromCNCEventHandler = gcnew Trend::TccSuite::TccServer::TCCDiagnosticMgr::evFrameCameInFromCNCDelegate(this,&DevIOTrendSite::evFrameCameInFromCNC);
	my_ptrevFrameGoneOutToCNCEventHandler = gcnew Trend::TccSuite::TccServer::TCCDiagnosticMgr::evFrameGoneOutToCNCDelegate(this,&DevIOTrendSite::evFrameGoneOutToCNC);
	if((my_ptrevFrameCameInFromCNCEventHandler == nullptr)||(my_ptrevFrameGoneOutToCNCEventHandler == nullptr))
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::StartTCC, my_ptrevFrameCameInFromCNCEventHandler or my_ptrevFrameGoneOutToCNCEventHandler not referenced",my_ChannelAddress,my_CallAddress);
		return false;
	}

	my_TccDiagnosticMgr->evFrameCameInFromCNC::add(my_ptrevFrameCameInFromCNCEventHandler);
	my_TccDiagnosticMgr->evFrameGoneOutToCNC::add(my_ptrevFrameGoneOutToCNCEventHandler);
	if(my_TccSiteCommunicator->MeAsITccSiteCommunicator->giveMeARequestSender(my_TccRequestsender)==false)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::StartTCC, giveMeARequestSender return FALSE",my_ChannelAddress,my_CallAddress);
		return false;
	}
	else
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::StartTCC, giveMeARequestSender return TRUE",my_ChannelAddress,my_CallAddress);	
	}
	if(my_TccRequestsender == nullptr)
	{
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::StartTCC, my_TccRequestsender is nullptr ",my_ChannelAddress,my_CallAddress);
		return false;
	}
	my_ptrReplyRcvd = gcnew Trend::TccSuite::TccServer::TCCRequestSender::evReplyRcvdDelegate(this,&DevIOTrendSite::ReplyRcvd);
	my_TccRequestsender->evReplyRcvd::add(my_ptrReplyRcvd);	

	return true;
}
void DevIOTrendSite::FreeTccRessource(void)
{
	
	// on libere les outils histo
	if(my_TpuLog != nullptr)
	{
		if(my_ptrLongHandProgress != nullptr)
		{
			my_TpuLog->LongHandProgress::remove(my_ptrLongHandProgress);
			delete my_ptrLongHandProgress;
		}
		my_ptrLongHandProgress = nullptr;
		if(my_ptrNewLogData != nullptr)
		{
			my_TpuLog->NewLogData::remove(my_ptrNewLogData);
			delete my_ptrNewLogData;
		}
		my_ptrNewLogData = nullptr;
		delete my_TpuLog;
	}
	my_TpuLog = nullptr;
	if(my_RequestPool != nullptr)
	{
		delete my_RequestPool;
	}
	my_RequestPool = nullptr;
	
	// on libere les outils request
	if(my_TccRequestsender != nullptr)
	{
		if(my_ptrReplyRcvd != nullptr)
		{
			my_TccRequestsender->evReplyRcvd::remove(my_ptrReplyRcvd); 
			delete my_ptrReplyRcvd;
		}
		my_ptrReplyRcvd = nullptr;
		delete my_TccRequestsender;
	}
	my_TccRequestsender = nullptr;
	
	// on libere les outils "dialogue avec l'equipement"
	
	if(my_TccDiagnosticMgr != nullptr)
	{
		if(my_ptrevFrameCameInFromCNCEventHandler != nullptr)
		{
			my_TccDiagnosticMgr->evFrameCameInFromCNC::remove(my_ptrevFrameCameInFromCNCEventHandler);
			delete my_ptrevFrameCameInFromCNCEventHandler;
		}
		my_ptrevFrameCameInFromCNCEventHandler = nullptr;

		if(this->my_ptrevFrameGoneOutToCNCEventHandler != nullptr)
		{
			my_TccDiagnosticMgr->evFrameGoneOutToCNC::remove(my_ptrevFrameGoneOutToCNCEventHandler);
			delete my_ptrevFrameGoneOutToCNCEventHandler;
		}
		my_ptrevFrameGoneOutToCNCEventHandler = nullptr;
		delete my_TccDiagnosticMgr;
	}
	my_TccDiagnosticMgr = nullptr;
	if(my_TccSiteCommunicator != nullptr)
	{
		if(my_ptrevConnectionState != nullptr)
		{
			my_TccSiteCommunicator->evConnectionState::remove(my_ptrevConnectionState);
			delete my_ptrevConnectionState;
		}
		my_ptrevConnectionState = nullptr;
		my_TccSiteCommunicator->Close();
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\nSITE(%s|%s)::FreeTccRessource, close TccSiteCommunicator",my_ChannelAddress,my_CallAddress);
		delete my_TccSiteCommunicator ;
	}
	my_TccSiteCommunicator = nullptr;
	
}

DevIOTrendSite::~DevIOTrendSite()
{
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n~DevIOTrendSite");
	this->!DevIOTrendSite();
}
DevIOTrendSite::!DevIOTrendSite()
{	
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n!DevIOTrendSite");

	if(my_CtxDiscov != nullptr)
		my_CtxDiscov->Free();
	if(my_CtxProg != nullptr)
		my_CtxProg->Free();

	delete(my_StateMachine);
	delete(my_StateMachineMutex);
	delete(my_pszChannelInterfaceName);
	
	while(my_SyncQueueReqCnxDcnx->Count > 0)
	{
		DevIOTrendRequest^	Req;
		Req = (DevIOTrendRequest ^) my_SyncQueueReqCnxDcnx->Dequeue();
		AckRequestWithState(Req->pRequest,Req->usRid,DEVIO_EQUIPMENT_DISCONNECTION);
		Req->FreeRequest();
	}
	while(my_SyncQueueReqRealTime->Count > 0)
	{
		DevIOTrendRequest^	Req;
		Req = (DevIOTrendRequest ^) my_SyncQueueReqRealTime->Dequeue();
		if(Req->usRid == DEVIO_RID_EQUIPMENT)
			AckRequestWithState(Req->pRequest,Req->usRid,DEVIO_EQUIPMENT_DISCONNECTION);
		else
			AckRequestWithState(Req->pRequest,Req->usRid,DEVIO_NO_BD_REFRESH);
		Req->FreeRequest();
	}
	my_QueueReqCnxDcnx = nullptr;
	my_QueueReqRealTime = nullptr;
	my_SyncQueueReqCnxDcnx = nullptr;
	my_SyncQueueReqRealTime = nullptr;

	//on supprime les requetes courante
	if(my_ReqCnxDcnx != nullptr)
	{
		AckRequestWithState(my_ReqCnxDcnx->pRequest,my_ReqCnxDcnx->usRid,DEVIO_EQUIPMENT_DISCONNECTION);
		my_ReqCnxDcnx->FreeRequest();
	}
	my_ReqCnxDcnx = nullptr;
	if(my_ReqRealTime != nullptr)
	{
		AckRequestWithState(my_ReqRealTime->pRequest,my_ReqRealTime->usRid,DEVIO_NO_BD_REFRESH);
		my_ReqRealTime->FreeRequest(); 
	}
	my_ReqRealTime = nullptr;
	if(my_ReqHisto != nullptr)
	{
		
		AckRequestWithState(my_ReqHisto->pRequest,my_ReqHisto->usRid,DEVIO_NO_BD_REFRESH);
		my_ReqHisto->FreeRequest();
	}
	my_ReqHisto = nullptr;

	
}
