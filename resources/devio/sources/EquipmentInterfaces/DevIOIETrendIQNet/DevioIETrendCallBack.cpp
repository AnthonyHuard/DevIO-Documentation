#include "stdafx.h"
#include "DevioIETrendInterface.h"

extern DEVIO_TREND_GLOBAL_INFOS sDevioTrendInfo;
extern bool G_bStop;

void DevIOTrendSite::ReplyRcvd(short theLan,short theOutstation ,System::String ^ theT1,System::String ^ theT2,System::String ^ theT3,System::String ^ Data,Trend::TccSuite::TccServer::tcMsgClass aMsgClass,Trend::TccSuite::TccServer::tcFailureReason theReason)
{	
	if(!G_bStop && !bTimeoutLife)
	{
		this->ReStartTimer();
		if(sDevioTrendInfo.bScreen)
		{
			if(theReason == Trend::TccSuite::TccServer::tcFailureReason::OK)
				DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::ReplyRcvd OK",my_ChannelAddress,my_CallAddress);
			else
				DevIOScreenMsg(DEVIO_SCR_RED,"\nSITE(%s|%s)::ReplyRcvd NOT_OK reason: %d",my_ChannelAddress,my_CallAddress,theReason);
		}
		if(this->bTemporizeResponse)
		{
			bTemporizeResponse = false;
			Sleep(500);
		}
		//On sauvegarde la reponse! pour ne pas enchainé des traitement avec ce Thread!
		my_ReplyRcvd_aReason = theReason;
		my_ReplyRcvd_protocolstring = theT1+theT2+theT3;
		my_ReplyRcvd_aMsgClass = aMsgClass;
		my_ReplyRcvd_Data = Data;
		DEVIO_SRV_CNX InfoSrvCnx;	
		memset( &InfoSrvCnx,  0 ,sizeof(DEVIO_SRV_CNX));
		sprintf((PSZ)InfoSrvCnx.aucEquipmentCallAddress,"%s",my_CallAddress);
		sprintf((PSZ)InfoSrvCnx.sChannel.aucAddress,"%s",my_ChannelAddress);

		DevIOReqSendL((PSZ)sDevioTrendInfo.aucInternalName,DEVIO_RID_REPLYRCVD,
						 &InfoSrvCnx,sizeof(DEVIO_SRV_CNX),	DEVIO_PRIORITY_HIGHT);
	}
};

void DevIOTrendSite::LongHandProgress(short aPercentDone)
{
	if(!G_bStop && !bTimeoutLife)
	{
		this->ReStartTimer();
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::LongHandProgress aPercentDone %d ",my_ChannelAddress,my_CallAddress,aPercentDone);
	}
};

void DevIOTrendSite::NewLogData(bool aLogReceived, Trend::TccSuite::TpoLogA::tpLogErrors aReason)
{
	if(!G_bStop && !bTimeoutLife)
	{
		this->ReStartTimer();
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSITE(%s|%s)::NewLogData aLogReceived %s ",my_ChannelAddress,my_CallAddress,aLogReceived.ToString());	
		if((!iCountNewLogDataaLogReceived)||(!my_currentProtocolV2))
		{
			iCountNewLogDataaLogReceived++;
			my_NewLogData_aLogReceived = aLogReceived;
			my_NewLogData_tpLogErrors = aReason;
			DEVIO_SRV_CNX InfoSrvCnx;
			memset( &InfoSrvCnx,  0 ,sizeof(DEVIO_SRV_CNX));
			sprintf((PSZ)InfoSrvCnx.aucEquipmentCallAddress,"%s",my_CallAddress);
			sprintf((PSZ)InfoSrvCnx.sChannel.aucAddress,"%s",my_ChannelAddress);	    
			DevIOReqSendL((PSZ)sDevioTrendInfo.aucInternalName,DEVIO_RID_NEWLOGDATA,
							 &InfoSrvCnx,sizeof(DEVIO_SRV_CNX),	DEVIO_PRIORITY_HIGHT);
		}
	}
};

void DevIOTrendInterface::MyAlarmReceived(int alan,int aoutstation,System::String ^aTua,
		System::String ^aAlarmCode,System::String ^aItemType,int aItemNumber,
		System::DateTime aTimeAndDate,bool aIsOccurred,
		System::String ^aDeviceIdentifier,System::String ^aItemLabel,
		double aItemValue,System::String ^aMessage,int aGroup,int aPriority,
		TplAlarmChannel::tpoAlarmType aSourceAlarmType)
{
	if(!G_bStop)
	{
		if(sDevioTrendInfo.bScreen)
		{
			DevIOScreenMsg(DEVIO_SCR_GREEN,"\nALARM FROM Lan %d, Station %d, DeviceIdentifier %s, tua %s, AlarmCode %s, ItemType %s, ItemNumber %d, date/heure %s %s, %s, ItemLabel %s, ItemValue %f, message %s, Group %d,Priority %d",
							alan,aoutstation,aDeviceIdentifier,aTua,aAlarmCode,aItemType,aItemNumber,aTimeAndDate.ToShortDateString(),aTimeAndDate.ToShortTimeString(),
							aIsOccurred.ToString(),aItemLabel,aItemValue,aMessage,aGroup,aPriority);
		}
		short sDialer = 0;
		DevIO3xtend ^current3xtend;
		DevIOTrendANC ^currentANC;
		currentANC = nullptr;
		if(!System::String::IsNullOrEmpty(aTua))
		{
			if(aTua->Contains(L",L"))
			{
				int indexStartDialer;
				int indexcurrentDialer=0;	
				do{
					indexStartDialer = aTua->IndexOf(L",L",indexcurrentDialer);
					if(indexStartDialer >= 0)
					{
						System::String ^dialer;				
						indexcurrentDialer = indexStartDialer+1;
						int indexStopDialer = aTua->IndexOf(L',',indexcurrentDialer);
						if(indexStopDialer >= indexStartDialer+2)
							dialer  = aTua->Substring(indexStartDialer+2,indexStopDialer-(indexStartDialer+2));
						else
							dialer = aTua->Substring(indexStartDialer+2);
						try{
							 sDialer = Convert::ToInt16(dialer);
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
			else if(aTua->Contains(",I"))
			{
				int indexStartDialer;
				int indexcurrentDialer=0;	
				do{
					indexStartDialer = aTua->IndexOf(L",I",indexcurrentDialer);
					if(indexStartDialer >= 0)
					{
						System::String ^dialer;				
						indexcurrentDialer = indexStartDialer+1;
						int indexStopDialer = aTua->IndexOf(L',',indexcurrentDialer);
						if(indexStopDialer >= indexStartDialer+2)
							dialer  = aTua->Substring(indexStartDialer+2,indexStopDialer-(indexStartDialer+2));
						else
							dialer = aTua->Substring(indexStartDialer+2);
						try{
							sDialer = Convert::ToInt16(dialer);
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
		Trend::TccSuite::TcTuaC::Tua ^TuaReceived = gcnew Trend::TccSuite::TcTuaC::Tua;
		TuaReceived->TuaString = aTua;
		current3xtend = this->found3xtendWithOutTheCncPort(TuaReceived->CncSpecs->FieldString,sDialer,currentANC);
		if(current3xtend)
		{
			DevIOScreenMsg(DEVIO_SCR_GREEN,"\nIE MyAlarmReceived found 3xtend:%s",current3xtend->cnc);
			if(currentANC)
			{
				DevIOScreenMsg(DEVIO_SCR_GREEN,"\nIE MyAlarmReceived found currentANC:%d",currentANC->my_aOs);
			}
			
		}
		BOOL bDecodeAlarm=FALSE;
		BOOL bInversed = FALSE;
		BOOL bMaybe2 = FALSE;
		System::String ^DataAddress;
		System::String ^DataAddress2;
		UCHAR aucDataAddress[DEVIO_LEN_ADDRESS+1];
		if(aItemType->Contains(L"S"))
		{
			if(	(aAlarmCode->Contains(L"HIGH"))||
				(aAlarmCode->Contains(L"CHIH"))	)
			{		
				sprintf((PSZ) aucDataAddress,"S%d(M0)",aItemNumber);
				DataAddress = gcnew String((PSZ)aucDataAddress);
				bDecodeAlarm = TRUE;
			}
			else if(	(aAlarmCode->Contains(L"CLOW"))||
						(aAlarmCode->Contains(L"LOW"))	)
			{
				sprintf((PSZ) aucDataAddress,"S%d(M1)",aItemNumber);
				DataAddress = gcnew String((PSZ)aucDataAddress);
				bDecodeAlarm = TRUE;
			}
			else if(	(aAlarmCode->Contains(L"COUT"))||
						(aAlarmCode->Contains(L"OUTL"))	)
			{
				sprintf((PSZ) aucDataAddress,"S%d(M2)",aItemNumber);
				DataAddress = gcnew String((PSZ)aucDataAddress);
				bDecodeAlarm = TRUE;
			}
			else if(	(aAlarmCode->Contains(L"READ"))||
						(aAlarmCode->Contains(L"O/OK"))	)
			{
				sprintf((PSZ) aucDataAddress,"S%d(M3)",aItemNumber);
				DataAddress = gcnew String((PSZ)aucDataAddress);
				bDecodeAlarm = TRUE;
			}
		}
		else if(aItemType->Contains(L"I"))
		{
			if(	(aAlarmCode->Contains(L"DI=1"))||
				(aAlarmCode->Contains(L"CDI1"))	)
			{
				sprintf((PSZ) aucDataAddress,"I%d(S)",aItemNumber);
				DataAddress = gcnew String((PSZ)aucDataAddress);
				bDecodeAlarm = TRUE;
			}
			else if(	(aAlarmCode->Contains(L"DI=0"))||
						(aAlarmCode->Contains(L"CDI0"))	)
			{
				sprintf((PSZ) aucDataAddress,"I%d(S)",aItemNumber);
				DataAddress = gcnew String((PSZ)aucDataAddress);
				bDecodeAlarm = TRUE;
				bInversed = TRUE;
			}
		}
		else if(aItemType->Contains(L"L"))
		{
			if(	(aAlarmCode->Contains(L"CSDV"))||
				(aAlarmCode->Contains(L"SDEV"))	)
			{
				sprintf((PSZ) aucDataAddress,"L%d(M0)",aItemNumber);
				DataAddress = gcnew String((PSZ)aucDataAddress);
				bDecodeAlarm = TRUE;
			}
			else if(	(aAlarmCode->Contains(L"CPVF"))||
						(aAlarmCode->Contains(L"PVFL"))	)
			{
				sprintf((PSZ) aucDataAddress,"L%d(M1)",aItemNumber);
				DataAddress = gcnew String((PSZ)aucDataAddress);
				bDecodeAlarm = TRUE;
			}
		}
		else if(aItemType->Contains(L"D"))
		{
			if(	(aAlarmCode->Contains(L"CDGT"))||
				(aAlarmCode->Contains(L"SDGT"))	)
			{
				sprintf((PSZ) aucDataAddress,"D%d(M0)",aItemNumber);
				DataAddress = gcnew String((PSZ)aucDataAddress);
				bDecodeAlarm = TRUE;
				bMaybe2 = TRUE;
				sprintf((PSZ) aucDataAddress,"D%d(r1(S))",aItemNumber);
				DataAddress2 = gcnew String((PSZ)aucDataAddress);

			}
			else if(	(aAlarmCode->Contains(L"CMNT"))||
						(aAlarmCode->Contains(L"MINT"))	)
			{
				sprintf((PSZ) aucDataAddress,"D%d(M1)",aItemNumber);
				DataAddress = gcnew String((PSZ)aucDataAddress);
				bDecodeAlarm = TRUE;
				bMaybe2 = TRUE;
				sprintf((PSZ) aucDataAddress,"D%d(m1(S))",aItemNumber);
				DataAddress2 = gcnew String((PSZ)aucDataAddress);
			}
		}	
		if(	bDecodeAlarm )
		{
			PDEVIO_SRV_READ psSrvRead;
			USHORT			usLenRequest;
			usLenRequest = sizeof(DEVIO_SRV_READ);
			psSrvRead = (PDEVIO_SRV_READ)DevIOMemAlloc(usLenRequest) ;
			if(psSrvRead)
			{
				// RAZ de la requete
				memset(psSrvRead,0,sizeof(DEVIO_SRV_READ) ) ;
				System::String ^aDeviceIdentifierAdd;
				if(System::String::IsNullOrEmpty(aDeviceIdentifier) == 0)
				{
					if(aDeviceIdentifier->Contains(L" "))
						aDeviceIdentifierAdd = aDeviceIdentifier->Remove(aDeviceIdentifier->IndexOf(L" "));
					else
						aDeviceIdentifierAdd = aDeviceIdentifier;
				}
				if(System::String::IsNullOrEmpty(aDeviceIdentifierAdd))
					sprintf((PSZ)psSrvRead->aucEquipmentAddress,"L%dO%d",alan,aoutstation);	
				else
					sprintf((PSZ)psSrvRead->aucEquipmentAddress,"L%dO%d %s",alan,aoutstation,aDeviceIdentifierAdd);
				// type lecture ASYNCHRONE
				psSrvRead->sHeader.usAcces	= DEVIO_ASYNCHRONE ;
				// suite à appel entrant
				psSrvRead->sHeader.sStatus.usEquipment = DEVIO_INCOMING_CALL;
				psSrvRead->usNumberOfData = 1;
				sprintf((PSZ)psSrvRead->sObject[0].aucAddress,"%s",DataAddress);
				// le type 
				psSrvRead->sObject[0].usType = DEVIO_DATA_BOOL;
				// le type IO
				psSrvRead->sObject[0].usTypeIO =  DEVIO_INPUT;	
				if(aIsOccurred)
					psSrvRead->sObject[0].sValue.b = TRUE;
				else
					psSrvRead->sObject[0].sValue.b = FALSE;			
				struct tm tmTime;
				if(aTimeAndDate.Kind == System::DateTimeKind::Utc)
					aTimeAndDate = aTimeAndDate.ToLocalTime();
				tmTime.tm_hour = aTimeAndDate.Hour;
				tmTime.tm_min  = aTimeAndDate.Minute;
				tmTime.tm_sec  = aTimeAndDate.Second;
				tmTime.tm_year = (aTimeAndDate.Year - 1900);
				tmTime.tm_mday = aTimeAndDate.Day;
				tmTime.tm_mon = aTimeAndDate.Month-1;
				//DDM 2012 : alarme dans le futur!
				// -1 pour prendre en compte l'heure d'été quand on est en été.
				tmTime.tm_isdst = -1;
				psSrvRead->sObject[0].sTime.ulTimeT = (ULONG) mktime(&tmTime);
				psSrvRead->sObject[0].sTime.usMs = (USHORT) aTimeAndDate.Millisecond;
				//ajout envoi verts historique d'alarmes
				HANDLE  hHistoricalHandle=NULL;
				DEVIO_SRV_HISTORICAL sHisto;
				memset(&sHisto,0,sizeof(sHisto));
				strcpy((PSZ)sHisto.sHistorical.aucDirFileEquipment,"Histoalarms");
				strcpy((PSZ)sHisto.aucBlocAddress,"BlocAlarms");	// en accord avec l'import XML
				strcpy((PSZ)sHisto.aucEquipmentAddress,(PSZ)psSrvRead->aucEquipmentAddress);
				sHisto.hEquipmentHandle = DEVIO_NO_HANDLE;
				sHisto.hHandle = DEVIO_NO_HANDLE;
				if(currentANC != nullptr)
				{
					currentANC->bCnxIn = true;
					currentANC->StopTimer();
					currentANC->StartTimer();
					System::String ^aCallAdd;
					if(System::String::IsNullOrEmpty(currentANC->aANCCurrentNumber))
					{
						aCallAdd = gcnew System::String("");
					}
					else
					{
						aCallAdd = currentANC->aANCCurrentNumber->Trim(L' ');
						aCallAdd = aCallAdd->Insert(0,L"-PSTN ");
					}			
					
				}
				
				DevIOStartHistoricalRecord(&sHisto,&hHistoricalHandle);
				if(hHistoricalHandle)
				{
					_DEVIO_HISTO_RECORD sRecord;
					memset(&sRecord,0,sizeof(sRecord));
					// tous les historiques sont dans le même bloc..d'adresse "Histoalarms", en accord avec l'IMPORT XML
					strcpy((PSZ)sRecord.aucBlocAddress,"BlocAlarms");
					
					sRecord.usState = sRecord.usFreeState = psSrvRead->sObject[0].usState ;
					sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
					sRecord.usObjectType = psSrvRead->sObject[0].usType;
					sprintf((PSZ)sRecord.aucDataAddress,"%s_AH",(PSZ)psSrvRead->sObject[0].aucAddress);
					sRecord.sValue = psSrvRead->sObject[0].sValue;
					sRecord.sTime = psSrvRead->sObject[0].sTime;
					DevIOSetHistoricalRecord(hHistoricalHandle,sRecord);
					if(bMaybe2)
					{
						sprintf((PSZ)sRecord.aucDataAddress,"%s_AH",DataAddress2);
						DevIOSetHistoricalRecord(hHistoricalHandle,sRecord);
					}
					DevIOStopHistoricalRecord(hHistoricalHandle,DEVIO_OK);
				}
				
				DevIOMemFree((PCHAR)psSrvRead);
			}
		}
	}
};

void  DevIOTrendSite::evConnectionState(Trend::TccSuite::TccServer::tcConnState State)
{
	if( !G_bStop && !bTimeoutLife)
	{
		this->ReStartTimer();
		switch(State)
		{
			case Trend::TccSuite::TccServer::tcConnState::ATTEMPTING:
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\nSITE(%s|%s)::evConnectionState ATTEMPTING",my_ChannelAddress,my_CallAddress);
			break;
			case Trend::TccSuite::TccServer::tcConnState::BAD_TUA:
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\nSITE(%s|%s)::evConnectionState BAD_TUA",my_ChannelAddress,my_CallAddress);
			break;
			case Trend::TccSuite::TccServer::tcConnState::CAN_CONNECT:
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\nSITE(%s|%s)::evConnectionState CAN_CONNECT",my_ChannelAddress,my_CallAddress);
			break;
			case Trend::TccSuite::TccServer::tcConnState::CANT_CONNECT:
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\nSITE(%s|%s)::evConnectionState CANT_CONNECT",my_ChannelAddress,my_CallAddress);	
				for(int iCount=0; iCount < ListIQs.Count;iCount++)
				{
					DevIOTrendIQ ^currentIQ = ListIQs[iCount];
					if(currentIQ->my_bConnect)
					{			
						if(sDevioTrendInfo.bScreen)
						{
							DevIOScreenMsg(DEVIO_SCR_BLACK,"\nSITE(%s|%s)::IQ(%s)::evConnectionState CANT_CONNECT DEVIO_RID_UNSOLLICITED_DISCONNECTION  S:%s IE:%s Ch:%s Call:%s ",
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
			break;
			case Trend::TccSuite::TccServer::tcConnState::CONNECTED:
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\nSITE(%s|%s)::evConnectionState CONNECTED",my_ChannelAddress,my_CallAddress);
			break;
			case Trend::TccSuite::TccServer::tcConnState::DISCONNECTED:
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\nSITE(%s|%s)::evConnectionState DISCONNECTED",my_ChannelAddress,my_CallAddress);
				for(int iCount=0; iCount < ListIQs.Count;iCount++)
				{
					DevIOTrendIQ ^currentIQ = ListIQs[iCount];
					if(currentIQ->my_bConnect)
					{			
						if(sDevioTrendInfo.bScreen)
						{
							DevIOScreenMsg(DEVIO_SCR_BLACK,"\nSITE(%s|%s)::IQ(%s)::evConnectionState DISCONNECTED DEVIO_RID_UNSOLLICITED_DISCONNECTION  S:%s IE:%s Ch:%s Call:%s ",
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
			break;
		}
	}
}

void  DevIO3xtend::evConnectionState(Trend::TccSuite::TccServer::tcConnState State)
{
	if(!G_bStop)
	{
		DEVIO_3XTEND_CONNSTATE sData;
		switch(State)
		{
			case Trend::TccSuite::TccServer::tcConnState::ATTEMPTING:
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n3xtend(%s)::evConnectionState ATTEMPTING",this->cnc);
			break;
			case Trend::TccSuite::TccServer::tcConnState::BAD_TUA:
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n3xtend(%s)::evConnectionState BAD_TUA",this->cnc);
			break;
			case Trend::TccSuite::TccServer::tcConnState::CAN_CONNECT:
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n3xtend(%s)::evConnectionState CAN_CONNECT",this->cnc);		
				if(this->cnc->Length <= DEVIO_LEN_ADDRESS)
				{
					sprintf((PSZ)sData.aucCnc,"%s",this->cnc);
					DevIOReqSendL((PSZ)sDevioTrendInfo.aucInternalName,DEVIO_RID_OPEN_LOCAL_NETWORK,
								 &sData,sizeof(DEVIO_3XTEND_CONNSTATE),	DEVIO_PRIORITY_HIGHT);
				}
			break;
			case Trend::TccSuite::TccServer::tcConnState::CANT_CONNECT:
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n3xtend(%s)::evConnectionState CANT_CONNECT",this->cnc);
				if(this->cnc->Length <= DEVIO_LEN_ADDRESS)
				{
					sprintf((PSZ)sData.aucCnc,"%s",this->cnc);
					DevIOReqSendL((PSZ)sDevioTrendInfo.aucInternalName,DEVIO_RID_OPEN_LOCAL_NETWORK,
								 &sData,sizeof(DEVIO_3XTEND_CONNSTATE),	DEVIO_PRIORITY_HIGHT);
				}
			break;
			case Trend::TccSuite::TccServer::tcConnState::CONNECTED:
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n3xtend(%s)::evConnectionState CONNECTED",this->cnc);
			break;
			case Trend::TccSuite::TccServer::tcConnState::DISCONNECTED:
				if(sDevioTrendInfo.bScreen)
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n3xtend(%s)::evConnectionState DISCONNECTED",this->cnc);
				if(this->cnc->Length <= DEVIO_LEN_ADDRESS)
				{
					sprintf((PSZ)sData.aucCnc,"%s",this->cnc);
					DevIOReqSendL((PSZ)sDevioTrendInfo.aucInternalName,DEVIO_RID_OPEN_LOCAL_NETWORK,
								 &sData,sizeof(DEVIO_3XTEND_CONNSTATE),	DEVIO_PRIORITY_HIGHT);
				}
			break;
		}
	}
}


void  DevIO3xtend::evThisLoggedOffThatfct(Trend::TccSuite::TccServer::tcAncPosition aposition,
				   short aOs,
				   short alan)
{
	if(!G_bStop)
	{
		if(aposition == Trend::TccSuite::TccServer::tcAncPosition::LOCAL_LAN)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n3xtend(%s)::evThisLoggedOffThat of Local lan, Os %d ,Lan %s ",this->cnc,aOs,alan);
		else if(aposition == Trend::TccSuite::TccServer::tcAncPosition::INTERNETWORK)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n3xtend(%s)::evThisLoggedOffThat of internetwork, Os %d,lan %s",this->cnc,aOs,alan);
		DevIOTrendANC^ currentANC = this->foundAnc(aOs);
		if(currentANC != nullptr)
		{
			currentANC->ChangeState(ANC_AVAILABLE);
			currentANC->SendStatus((USHORT)DEVIO_NO_ANSWER );
			currentANC->SetLastEVEN(ANC_THISLOGGEDOFFTHATFCT);
			currentANC->StopTimer();
		}	
	}
}

void  DevIO3xtend::evAncDiallingfct(Trend::TccSuite::TccServer::tcAncPosition aposition,
				   short aOs,
				   Trend::TccSuite::TccServer::tcDiallerTech atechnlogie,
				   System::String ^aversion,
				   System::String ^anumber,
				   short alan)
{
	if(!G_bStop)
	{
		if(aposition == Trend::TccSuite::TccServer::tcAncPosition::LOCAL_LAN)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n3xtend(%s)::evAncDialling of Local lan, Os %d  ",this->cnc,aOs);
		else if(aposition == Trend::TccSuite::TccServer::tcAncPosition::INTERNETWORK)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n3xtend(%s)::evAncDialling of internetwork, Os %d",this->cnc,aOs);
		if(atechnlogie == Trend::TccSuite::TccServer::tcDiallerTech::TC_DTECH_ANC)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcDiallerTech is TC_DTECH_ANC"); 
		else if(atechnlogie == Trend::TccSuite::TccServer::tcDiallerTech::TC_DTECH_DONTCARE)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcDiallerTech is TC_DTECH_DONTCARE"); 
		else if(atechnlogie == Trend::TccSuite::TccServer::tcDiallerTech::TC_DTECH_MNC)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcDiallerTech is TC_DTECH_MNC"); 
		else if(atechnlogie == Trend::TccSuite::TccServer::tcDiallerTech::TC_DTECH_TEST)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcDiallerTech is TC_DTECH_TEST"); 
		else if(atechnlogie == Trend::TccSuite::TccServer::tcDiallerTech::TC_DTECH_TMNE)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcDiallerTech is TC_DTECH_TMNE");
		else if(atechnlogie == Trend::TccSuite::TccServer::tcDiallerTech::TC_DTECH_TMNH)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcDiallerTech is TC_DTECH_TMNH");
		else if(atechnlogie == Trend::TccSuite::TccServer::tcDiallerTech::TC_DTECH_UNKNOWN)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcDiallerTech is TC_DTECH_UNKNOWN");
		else if(atechnlogie == Trend::TccSuite::TccServer::tcDiallerTech::TC_DTECH_XN28)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcDiallerTech is TC_DTECH_XN28");
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n		version is %s",aversion);
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n		number is %s",anumber);
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n		alan = %d",alan);
		DevIOTrendANC^ currentANC = this->foundAnc(aOs);
		if(currentANC != nullptr)
		{
			currentANC->ChangeState(ANC_NOT_AVAILABLE,anumber);
			currentANC->SendStatus((USHORT)DEVIO_DIALING );
			currentANC->SetLastEVEN(ANC_DIALLING);
			currentANC->StopTimer();
		}
	}
}

void  DevIO3xtend::evAncConnectedfct(Trend::TccSuite::TccServer::tcAncPosition aposition,
				   short aOs,
				   Trend::TccSuite::TccServer::tcDiallerTech atechnlogie,
				   System::String ^aversion,
				   System::String ^anumber,
				   short alan1,
				   short alan2,
				   short alan3,
				   short alan4,
				   short alan5)
{
	if(!G_bStop)
	{
		if(aposition == Trend::TccSuite::TccServer::tcAncPosition::LOCAL_LAN)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n3xtend(%s)::evAncConnected of Local lan, Os %d ",this->cnc,aOs);
		else if(aposition == Trend::TccSuite::TccServer::tcAncPosition::INTERNETWORK)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n3xtend(%s)::evAncConnected of internetwork, Os %d",this->cnc,aOs);
		if(atechnlogie == Trend::TccSuite::TccServer::tcDiallerTech::TC_DTECH_ANC)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcDiallerTech is TC_DTECH_ANC"); 
		else if(atechnlogie == Trend::TccSuite::TccServer::tcDiallerTech::TC_DTECH_DONTCARE)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcDiallerTech is TC_DTECH_DONTCARE"); 
		else if(atechnlogie == Trend::TccSuite::TccServer::tcDiallerTech::TC_DTECH_MNC)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcDiallerTech is TC_DTECH_MNC"); 
		else if(atechnlogie == Trend::TccSuite::TccServer::tcDiallerTech::TC_DTECH_TEST)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcDiallerTech is TC_DTECH_TEST"); 
		else if(atechnlogie == Trend::TccSuite::TccServer::tcDiallerTech::TC_DTECH_TMNE)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcDiallerTech is TC_DTECH_TMNE");
		else if(atechnlogie == Trend::TccSuite::TccServer::tcDiallerTech::TC_DTECH_TMNH)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcDiallerTech is TC_DTECH_TMNH");
		else if(atechnlogie == Trend::TccSuite::TccServer::tcDiallerTech::TC_DTECH_UNKNOWN)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcDiallerTech is TC_DTECH_UNKNOWN");
		else if(atechnlogie == Trend::TccSuite::TccServer::tcDiallerTech::TC_DTECH_XN28)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcDiallerTech is TC_DTECH_XN28");
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n		version is %s",aversion);
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n		number is %s",anumber);
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n		Lan1=%d,Lan2=%d,Lan3=%d,Lan4=%d,Lan5=%d",alan1,alan2,alan3,alan4,alan5);
		DevIOTrendANC^ currentANC = this->foundAnc(aOs);
		if(currentANC != nullptr)
		{
			bool bSendCnxIn = false;
			currentANC->ChangeState(ANC_NOT_AVAILABLE,anumber);
			currentANC->SendStatus((USHORT)DEVIO_CONNECTION );
			if( currentANC->GetLastEVEN() == ANC_IDLE )
			{
				currentANC->bCnxIn = true;
				bSendCnxIn = true;
			}
			currentANC->SetLastEVEN(ANC_CONNECTED);	
			if(bSendCnxIn)
			{
				System::String ^aCallAdd;
				if(System::String::IsNullOrEmpty(currentANC->aANCCurrentNumber))
				{
					aCallAdd = gcnew System::String("");
				}
				else
				{
					aCallAdd = currentANC->aANCCurrentNumber->Trim(L' ');
					aCallAdd = aCallAdd->Insert(0,L"-PSTN ");
				}		
				if(!(System::String::IsNullOrEmpty(aCallAdd)))
				{
					PSZ pszCallAdd;
					pszCallAdd = (PSZ) new unsigned char[aCallAdd->Length+1];
					sprintf(pszCallAdd,"%s",aCallAdd);
					DevIOReqUnsollicitedCall2(    (PSZ)sDevioTrendInfo.aucServerName,
										 DEVIO_RID_UNSOLLICITED_CONNECTION,
										 currentANC->my_pszChannelInterfaceName,
										 currentANC->my_pszChannelAddress,
										 "",
										 pszCallAdd,(PSZ) sDevioTrendInfo.aucInternalName);
					delete(pszCallAdd);		
				}
				currentANC->ReStartTimer();
			}
		}
	}
}

void  DevIO3xtend::evThisAncGonefct(Trend::TccSuite::TccServer::tcAncPosition aposition,
				   short aOs,
				   Trend::TccSuite::TccServer::tcDiallerTech atechnlogie,
				   System::String ^aversion)
{
	if(!G_bStop)
	{
		if(aposition == Trend::TccSuite::TccServer::tcAncPosition::LOCAL_LAN)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n3xtend(%s)::evThisAncGone of Local lan, Os %d  ",this->cnc,aOs);
		else if(aposition == Trend::TccSuite::TccServer::tcAncPosition::INTERNETWORK)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n3xtend(%s)::evThisAncGone of internetwork, Os %d",this->cnc,aOs);

		if(atechnlogie == Trend::TccSuite::TccServer::tcDiallerTech::TC_DTECH_ANC)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcDiallerTech is TC_DTECH_ANC"); 
		else if(atechnlogie == Trend::TccSuite::TccServer::tcDiallerTech::TC_DTECH_DONTCARE)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcDiallerTech is TC_DTECH_DONTCARE"); 
		else if(atechnlogie == Trend::TccSuite::TccServer::tcDiallerTech::TC_DTECH_MNC)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcDiallerTech is TC_DTECH_MNC"); 
		else if(atechnlogie == Trend::TccSuite::TccServer::tcDiallerTech::TC_DTECH_TEST)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcDiallerTech is TC_DTECH_TEST"); 
		else if(atechnlogie == Trend::TccSuite::TccServer::tcDiallerTech::TC_DTECH_TMNE)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcDiallerTech is TC_DTECH_TMNE");
		else if(atechnlogie == Trend::TccSuite::TccServer::tcDiallerTech::TC_DTECH_TMNH)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcDiallerTech is TC_DTECH_TMNH");
		else if(atechnlogie == Trend::TccSuite::TccServer::tcDiallerTech::TC_DTECH_UNKNOWN)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcDiallerTech is TC_DTECH_UNKNOWN");
		else if(atechnlogie == Trend::TccSuite::TccServer::tcDiallerTech::TC_DTECH_XN28)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcDiallerTech is TC_DTECH_XN28");
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n		version is %s",aversion);
		DevIOTrendANC^ currentANC = this->foundAnc(aOs);
		if(currentANC != nullptr)
		{
			currentANC->ChangeState(ANC_AVAILABLE);
			currentANC->SendStatus((USHORT)DEVIO_HARDWARE_FAILURE );
			currentANC->SetLastEVEN(ANC_GONE);
			currentANC->StopTimer();
		}
	}
}


void  DevIO3xtend::evNoAncsOnThisSitefct(void)
{
	if(!G_bStop)
	{
		int iIndex;
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n3xtend(%s)::evNoAncsOnThisSite",this->cnc);
		for(iIndex = 0; iIndex < this->ListAnc.Count;iIndex++)
		{
			DevIOTrendANC^ currentANC = this->ListAnc[iIndex];
			currentANC->ChangeState(ANC_AVAILABLE);
			currentANC->SendStatus((USHORT) DEVIO_NOT_FOUND);
			currentANC->SetLastEVEN(ANC_NOANCSONTHISSITE);
			currentANC->StopTimer();
		}
	}
}

void  DevIO3xtend::evAncIdlefct(Trend::TccSuite::TccServer::tcAncPosition aposition,
				   short aOs,
				   Trend::TccSuite::TccServer::tcDiallerTech atechnlogie,
				   System::String ^aversion,
				   System::String ^anumber,
				   Trend::TccSuite::TccServer::tcAncFailReason areason)
{
	if(!G_bStop)
	{
		if(aposition == Trend::TccSuite::TccServer::tcAncPosition::LOCAL_LAN)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n3xtend(%s)::evAncIdle of Local lan, Os %d :",this->cnc,aOs);
		else if(aposition == Trend::TccSuite::TccServer::tcAncPosition::INTERNETWORK)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n3xtend(%s)::evAncIdle of internetwork, Os %d: ",this->cnc,aOs);

		if(atechnlogie == Trend::TccSuite::TccServer::tcDiallerTech::TC_DTECH_ANC)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcDiallerTech is TC_DTECH_ANC"); 
		else if(atechnlogie == Trend::TccSuite::TccServer::tcDiallerTech::TC_DTECH_DONTCARE)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcDiallerTech is TC_DTECH_DONTCARE"); 
		else if(atechnlogie == Trend::TccSuite::TccServer::tcDiallerTech::TC_DTECH_MNC)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcDiallerTech is TC_DTECH_MNC"); 
		else if(atechnlogie == Trend::TccSuite::TccServer::tcDiallerTech::TC_DTECH_TEST)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcDiallerTech is TC_DTECH_TEST"); 
		else if(atechnlogie == Trend::TccSuite::TccServer::tcDiallerTech::TC_DTECH_TMNE)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcDiallerTech is TC_DTECH_TMNE");
		else if(atechnlogie == Trend::TccSuite::TccServer::tcDiallerTech::TC_DTECH_TMNH)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcDiallerTech is TC_DTECH_TMNH");
		else if(atechnlogie == Trend::TccSuite::TccServer::tcDiallerTech::TC_DTECH_UNKNOWN)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcDiallerTech is TC_DTECH_UNKNOWN");
		else if(atechnlogie == Trend::TccSuite::TccServer::tcDiallerTech::TC_DTECH_XN28)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcDiallerTech is TC_DTECH_XN28");

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n		version is %s",aversion);
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n		last number is %s",anumber);
		DevIOTrendANC^ currentANC = this->foundAnc(aOs);
		if(currentANC != nullptr)
		{
			if(currentANC->bCnxIn)
			{
				currentANC->bCnxIn = false;
				System::String ^aCallAdd;
				if(System::String::IsNullOrEmpty(anumber))
				{
					aCallAdd = gcnew System::String("");
				}
				else
				{
					aCallAdd = anumber->Trim(L' ');
					aCallAdd = aCallAdd->Insert(0,L"-PSTN ");
				}		
				if(System::String::IsNullOrEmpty(aCallAdd))
				{
					DevIOReqUnsollicitedCall2(    (PSZ)sDevioTrendInfo.aucServerName,
									 DEVIO_RID_UNSOLLICITED_DISCONNECTION,
									 currentANC->my_pszChannelInterfaceName,
									 currentANC->my_pszChannelAddress,
									 "",
									 "",(PSZ) sDevioTrendInfo.aucInternalName);
				}
				else
				{
					PSZ pszCallAdd;
					pszCallAdd = (PSZ) new unsigned char[aCallAdd->Length+1];
					sprintf(pszCallAdd,"%s",aCallAdd);
					DevIOReqUnsollicitedCall2(    (PSZ)sDevioTrendInfo.aucServerName,
									 DEVIO_RID_UNSOLLICITED_DISCONNECTION,
									 currentANC->my_pszChannelInterfaceName,
									 currentANC->my_pszChannelAddress,
									 "",
									 pszCallAdd,(PSZ) sDevioTrendInfo.aucInternalName);
					delete(pszCallAdd);
				}
			}	
		}
		if(currentANC != nullptr)
		{
			currentANC->ChangeState(ANC_AVAILABLE);
			currentANC->SetLastEVEN(ANC_IDLE);
			currentANC->StopTimer();
		}
		if(areason == Trend::TccSuite::TccServer::tcAncFailReason::BUG)
		{
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcAncFailReason is BUG");
		}
		else if(areason == Trend::TccSuite::TccServer::tcAncFailReason::LINK_FAILED)
		{
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcAncFailReason is LINK_FAILED");
		}
		else if(areason == Trend::TccSuite::TccServer::tcAncFailReason::LOCAL_ANC_HAD_TO_DIAL_ELSEWHERE)
		{
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcAncFailReason is LOCAL_ANC_HAD_TO_DIAL_ELSEWHERE");
		}
		else if(areason == Trend::TccSuite::TccServer::tcAncFailReason::MODEM_DROPPED_LINK)
		{
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcAncFailReason is MODEM_DROPPED_LINK");
		}
		else if(areason == Trend::TccSuite::TccServer::tcAncFailReason::MODEM_FAULT_DETECTED)
		{
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcAncFailReason is MODEM_FAULT_DETECTED");
			if(currentANC != nullptr)
				currentANC->SendStatus((USHORT) DEVIO_HARDWARE_FAILURE);
		}
		else if(areason == Trend::TccSuite::TccServer::tcAncFailReason::NO_DIAL_TONE_HEARD_WHEN_DIAL_ATTEMPTED)
		{
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcAncFailReason is NO_DIAL_TONE_HEARD_WHEN_DIAL_ATTEMPTED");
			if(currentANC != nullptr)
				currentANC->SendStatus((USHORT) DEVIO_NO_DIAL_TONE);
		}
		else if(areason == Trend::TccSuite::TccServer::tcAncFailReason::NORMAL_LINK_TERMINATION)
		{
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcAncFailReason is NORMAL_LINK_TERMINATION");
		}
		else if(areason == Trend::TccSuite::TccServer::tcAncFailReason::NUMBER_DID_NOT_ANSWER)
		{
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcAncFailReason is NUMBER_DID_NOT_ANSWER");
			if(currentANC != nullptr)
				currentANC->SendStatus((USHORT) DEVIO_NO_ANSWER);
		}
		else if(areason == Trend::TccSuite::TccServer::tcAncFailReason::NUMBER_ENGAGED_WHEN_DIAL_ATTEMPTED)
		{
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcAncFailReason is NUMBER_ENGAGED_WHEN_DIAL_ATTEMPTED");
			if(currentANC != nullptr)
				currentANC->SendStatus((USHORT) DEVIO_LINE_BUSY);
		}
		else if(areason == Trend::TccSuite::TccServer::tcAncFailReason::REMOTE_ANC_HAD_TO_DIAL_ELSEWHERE)
		{
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcAncFailReason is REMOTE_ANC_HAD_TO_DIAL_ELSEWHERE");
		}
		else if(areason == Trend::TccSuite::TccServer::tcAncFailReason::SECURITY_FAILED)
		{
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcAncFailReason is SECURITY_FAILED");
			if(currentANC != nullptr)
				currentANC->SendStatus((USHORT) DEVIO_ACCES_DENIED);
		}
		else if(areason == Trend::TccSuite::TccServer::tcAncFailReason::UNKNOWN)
		{
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	tcAncFailReason is UNKNOWN");
		}
		if(currentANC != nullptr)
			currentANC->SendStatus((USHORT) DEVIO_DISCONNECTION); 
	}
}

void  DevIOTrendSite::evFrameCameInFromCNC(short aDest, short aSource, System::String ^aT1, System::String ^aT2, System::String ^aT3, Trend::TccSuite::TccServer::tcMsgClass aMsgClass, short aX1, short aX2, System::String ^aDataField)
{
	if(!G_bStop && !bTimeoutLife)
	{
		System::String ^strMsgClass;
		switch(aMsgClass)
		{
		case Trend::TccSuite::TccServer::tcMsgClass::ACK :
				strMsgClass = gcnew System::String(L"ACK"); 
			break;
		case Trend::TccSuite::TccServer::tcMsgClass::BEL :
				strMsgClass = gcnew System::String(L"BEL"); 
			break;
		case Trend::TccSuite::TccServer::tcMsgClass::ENQ :
				strMsgClass = gcnew System::String(L"ENQ"); 
			break;
		case Trend::TccSuite::TccServer::tcMsgClass::EOT :
				strMsgClass = gcnew System::String(L"EOT"); 
			break;
		case Trend::TccSuite::TccServer::tcMsgClass::FF :
				strMsgClass = gcnew System::String(L"FF"); 
			break;
		case Trend::TccSuite::TccServer::tcMsgClass::NAK :
				strMsgClass = gcnew System::String(L"NAK"); 
			break;
		case Trend::TccSuite::TccServer::tcMsgClass::OTHER :
				strMsgClass = gcnew System::String(L"OTHER"); 
			break;
		case Trend::TccSuite::TccServer::tcMsgClass::SYN :
				strMsgClass = gcnew System::String(L"SYN"); 
			break;
		default:
				strMsgClass = gcnew System::String(L"UNKNOW"); 
			break;
		}
		System::String ^strT1;
		System::String ^strT2;
		System::String ^strT3;
		System::String ^strDataField;
		if(System::String::IsNullOrEmpty(aT1))
			strT1 = gcnew System::String(L"NullOrEmpty");
		else
			strT1 = aT1;
		if(System::String::IsNullOrEmpty(aT2))
			strT2 = gcnew System::String(L"NullOrEmpty");
		else
			strT2 = aT2;
		if(System::String::IsNullOrEmpty(aT3))
			strT3 = gcnew System::String(L"NullOrEmpty");
		else
			strT3 = aT3;
		if(System::String::IsNullOrEmpty(aDataField))
			strDataField = gcnew System::String(L"NullOrEmpty");
		else
			strDataField = aDataField;
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nSITE(%s|%s)<=FRAME IN: aDest=%d,	aSource=%d,	aT1=%s,	aT2=%s,	aT3=%s,	aMsgClass=%s, aX1=%d, aX2=%d, aDataField=%s",
			my_ChannelAddress,my_CallAddress,
			aDest,aSource,strT1,strT2,strT3,strMsgClass,aX1,aX2,strDataField);
	}
}

void DevIOTrendSite::evFrameGoneOutToCNC(short aDest, short aSource, System::String ^aT1, System::String ^aT2, System::String ^aT3, Trend::TccSuite::TccServer::tcMsgClass aMsgClass, short aX1, short aX2, System::String ^aDataField)
{
	if(!G_bStop && !bTimeoutLife)
	{
		System::String ^strMsgClass;
		switch(aMsgClass)
		{
		case Trend::TccSuite::TccServer::tcMsgClass::ACK :
				strMsgClass = gcnew System::String(L"ACK"); 
			break;
		case Trend::TccSuite::TccServer::tcMsgClass::BEL :
				strMsgClass = gcnew System::String(L"BEL"); 
			break;
		case Trend::TccSuite::TccServer::tcMsgClass::ENQ :
				strMsgClass = gcnew System::String(L"ENQ"); 
			break;
		case Trend::TccSuite::TccServer::tcMsgClass::EOT :
				strMsgClass = gcnew System::String(L"EOT"); 
			break;
		case Trend::TccSuite::TccServer::tcMsgClass::FF :
				strMsgClass = gcnew System::String(L"FF"); 
			break;
		case Trend::TccSuite::TccServer::tcMsgClass::NAK :
				strMsgClass = gcnew System::String(L"NAK"); 
			break;
		case Trend::TccSuite::TccServer::tcMsgClass::OTHER :
				strMsgClass = gcnew System::String(L"OTHER"); 
			break;
		case Trend::TccSuite::TccServer::tcMsgClass::SYN :
				strMsgClass = gcnew System::String(L"SYN"); 
			break;
		default :
				strMsgClass = gcnew System::String(L"UNKNOW"); 
			break;
		}
		System::String ^strT1;
		System::String ^strT2;
		System::String ^strT3;
		System::String ^strDataField;
		if(System::String::IsNullOrEmpty(aT1))
			strT1 = gcnew System::String(L"NullOrEmpty");
		else
			strT1 = aT1;
		if(System::String::IsNullOrEmpty(aT2))
			strT2 = gcnew System::String(L"NullOrEmpty");
		else
			strT2 = aT2;
		if(System::String::IsNullOrEmpty(aT3))
			strT3 = gcnew System::String(L"NullOrEmpty");
		else
			strT3 = aT3;
		if(System::String::IsNullOrEmpty(aDataField))
			strDataField = gcnew System::String(L"NullOrEmpty");
		else
			strDataField = aDataField;
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nSITE(%s|%s)=>FRAME OUT: aDest=%d, aSource=%d, aT1=%s, aT2=%s, aT3=%s, aMsgClass=%s, aX1=%d, aX2=%d, aDataField=%s",
			my_ChannelAddress,my_CallAddress,
			aDest,aSource,strT1,strT2,strT3,strMsgClass,aX1,aX2,strDataField);
	}
}

void  DevIO3xtend::evFrameCameInFromCNC(short aDest, short aSource, System::String ^aT1, System::String ^aT2, System::String ^aT3, Trend::TccSuite::TccServer::tcMsgClass aMsgClass, short aX1, short aX2, System::String ^aDataField)
{
	if(!G_bStop)
	{
		System::String ^strMsgClass;
		switch(aMsgClass)
		{
		case Trend::TccSuite::TccServer::tcMsgClass::ACK :
				strMsgClass = gcnew System::String(L"ACK"); 
			break;
		case Trend::TccSuite::TccServer::tcMsgClass::BEL :
				strMsgClass = gcnew System::String(L"BEL"); 
			break;
		case Trend::TccSuite::TccServer::tcMsgClass::ENQ :
				strMsgClass = gcnew System::String(L"ENQ"); 
			break;
		case Trend::TccSuite::TccServer::tcMsgClass::EOT :
				strMsgClass = gcnew System::String(L"EOT"); 
			break;
		case Trend::TccSuite::TccServer::tcMsgClass::FF :
				strMsgClass = gcnew System::String(L"FF"); 
			break;
		case Trend::TccSuite::TccServer::tcMsgClass::NAK :
				strMsgClass = gcnew System::String(L"NAK"); 
			break;
		case Trend::TccSuite::TccServer::tcMsgClass::OTHER :
				strMsgClass = gcnew System::String(L"OTHER"); 
			break;
		case Trend::TccSuite::TccServer::tcMsgClass::SYN :
				strMsgClass = gcnew System::String(L"SYN"); 
			break;
		default:
				strMsgClass = gcnew System::String(L"UNKNOW"); 
			break;
		}
		System::String ^strT1;
		System::String ^strT2;
		System::String ^strT3;
		System::String ^strDataField;
		if(System::String::IsNullOrEmpty(aT1))
			strT1 = gcnew System::String(L"NullOrEmpty");
		else
			strT1 = aT1;
		if(System::String::IsNullOrEmpty(aT2))
			strT2 = gcnew System::String(L"NullOrEmpty");
		else
			strT2 = aT2;
		if(System::String::IsNullOrEmpty(aT3))
			strT3 = gcnew System::String(L"NullOrEmpty");
		else
			strT3 = aT3;
		if(System::String::IsNullOrEmpty(aDataField))
			strDataField = gcnew System::String(L"NullOrEmpty");
		else
			strDataField = aDataField;
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n3xtend(%s)<=FRAME IN: aDest=%d, aSource=%d, aT1=%s, aT2=%s, aT3=%s, aMsgClass=%s, aX1=%d, aX2=%d, aDataField=%s",
			this->cnc,
			aDest,aSource,strT1,strT2,strT3,strMsgClass,aX1,aX2,strDataField);
	}
}

void DevIO3xtend::evFrameGoneOutToCNC(short aDest, short aSource, System::String ^aT1, System::String ^aT2, System::String ^aT3, Trend::TccSuite::TccServer::tcMsgClass aMsgClass, short aX1, short aX2, System::String ^aDataField)
{
	if(!G_bStop)
	{
		System::String ^strMsgClass;
		switch(aMsgClass)
		{
		case Trend::TccSuite::TccServer::tcMsgClass::ACK :
				strMsgClass = gcnew System::String(L"ACK"); 
			break;
		case Trend::TccSuite::TccServer::tcMsgClass::BEL :
				strMsgClass = gcnew System::String(L"BEL"); 
			break;
		case Trend::TccSuite::TccServer::tcMsgClass::ENQ :
				strMsgClass = gcnew System::String(L"ENQ"); 
			break;
		case Trend::TccSuite::TccServer::tcMsgClass::EOT :
				strMsgClass = gcnew System::String(L"EOT"); 
			break;
		case Trend::TccSuite::TccServer::tcMsgClass::FF :
				strMsgClass = gcnew System::String(L"FF"); 
			break;
		case Trend::TccSuite::TccServer::tcMsgClass::NAK :
				strMsgClass = gcnew System::String(L"NAK"); 
			break;
		case Trend::TccSuite::TccServer::tcMsgClass::OTHER :
				strMsgClass = gcnew System::String(L"OTHER"); 
			break;
		case Trend::TccSuite::TccServer::tcMsgClass::SYN :
				strMsgClass = gcnew System::String(L"SYN"); 
			break;
		default :
				strMsgClass = gcnew System::String(L"UNKNOW"); 
			break;
		}
		System::String ^strT1;
		System::String ^strT2;
		System::String ^strT3;
		System::String ^strDataField;
		if(System::String::IsNullOrEmpty(aT1))
			strT1 = gcnew System::String(L"NullOrEmpty");
		else
			strT1 = aT1;
		if(System::String::IsNullOrEmpty(aT2))
			strT2 = gcnew System::String(L"NullOrEmpty");
		else
			strT2 = aT2;
		if(System::String::IsNullOrEmpty(aT3))
			strT3 = gcnew System::String(L"NullOrEmpty");
		else
			strT3 = aT3;
		if(System::String::IsNullOrEmpty(aDataField))
			strDataField = gcnew System::String(L"NullOrEmpty");
		else
			strDataField = aDataField;
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n3xtend(%s)=>FRAME OUT: aDest=%d,	aSource=%d,	aT1=%s,	aT2=%s,	aT3=%s,	aMsgClass=%s, aX1=%d, aX2=%d, aDataField=%s",
			this->cnc,
			aDest,aSource,strT1,strT2,strT3,strMsgClass,aX1,aX2,strDataField);
	}
}

void  DevIOTrendANC::timercallBack( Object^ stateInfo )
{
	if(!G_bStop)
	{
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nANC=>Timer of modem %d 3xtend(%s) expired",this->my_aOs,this->my_Cnc);
		DEVIO_TREND_ANC_TIMER sData;
		sData.my_aOs = my_aOs;
		if(this->my_Cnc->Length <= DEVIO_LEN_ADDRESS)
		{
			sprintf((PSZ)sData.aucCnc,"%s",this->my_Cnc);
		}
		DevIOReqSendL((PSZ)sDevioTrendInfo.aucInternalName,DEVIO_RID_TIMERCALLBACK,
						 &sData,sizeof(DEVIO_TREND_ANC_TIMER),	DEVIO_PRIORITY_HIGHT);
	}
}

void DevIOTrendSite::timerlifecallBack( Object^ stateInfo )
{
	if(!G_bStop)
	{
		bTimeoutLife = true;
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nSITE(%s|%s) Timer Life (%d ms) expired",my_ChannelAddress,my_CallAddress,this->iTimeOutLife);
		DEVIO_SRV_CNX InfoSrvCnx;
		memset( &InfoSrvCnx,  0 ,sizeof(DEVIO_SRV_CNX));
		sprintf((PSZ)InfoSrvCnx.aucEquipmentCallAddress,"%s",my_CallAddress);
		sprintf((PSZ)InfoSrvCnx.sChannel.aucAddress,"%s",my_ChannelAddress);	    
		DevIOReqSend((PSZ)sDevioTrendInfo.aucInternalName,DEVIO_RID_TIMERLIFE,
						 &InfoSrvCnx,sizeof(DEVIO_SRV_CNX),	DEVIO_PRIORITY_HIGHT);
	}

}