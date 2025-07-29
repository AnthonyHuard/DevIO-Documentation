// DevioIETrendIQxxx.cpp : Defines the entry point for the console application.
//
#include "stdafx.h"
#include "DevioIETrendInterface.h"
#include "DevioIETrendTCCTracer.h"
#include <tlhelp32.h>

#using <System.dll>

bool G_bStop=false;

PSZ pszVersion = "VJ.00";
DEVIO_TREND_GLOBAL_INFOS sDevioTrendInfo;
CRITICAL_SECTION	AncSection;
BOOL bCriticalSection=false;
#define PROC_MAX     256
USHORT	G_usTccExePrivKill = 0;
//danger ! doit etre seulemetn utiliser dans  DevIOTrendInterface::main
 UCHAR				G_aucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1]="";
 UCHAR				G_aucEquipmentCallAddress[DEVIO_LEN_CALL_ADDRESS+1]="";
 UCHAR				G_aucChannelAddress[DEVIO_LEN_ADDRESS+1]="";	
//helpers aquittement request 
extern VOID AckRequestWithState(PVOID pRequest,USHORT usRid,USHORT usState);

void DevIOTrendANC::ChangeState(USHORT usState)
{
	EnterCriticalSection(&AncSection);
	this->usANCState = usState;
	this->aANCCurrentNumber = nullptr; 
	LeaveCriticalSection(&AncSection);
}

void DevIOTrendANC::ChangeState(USHORT usState,System::String ^aNumber)
{
	EnterCriticalSection(&AncSection);
	this->usANCState = usState;
	this->aANCCurrentNumber = aNumber;
	LeaveCriticalSection(&AncSection);
}

USHORT DevIOTrendANC::GetState(System::String ^aNumber)
{
	USHORT usDEVIOState = DEVIO_OK;
	EnterCriticalSection(&AncSection);
	if(this->usANCState == ANC_AVAILABLE)
	{
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nDevIOTrendANC::GetState OS %d AVAILABLE",this->my_aOs);
		usDEVIOState = DEVIO_OK;
	}
	else
	{
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nDevIOTrendANC::GetState OS %d NOT_AVAILABLE",this->my_aOs);
		usDEVIOState = DEVIO_NOT_AVAILABLE;
		if(!System::String::IsNullOrEmpty(this->aANCCurrentNumber))
		{
			DevIOScreenMsg(DEVIO_SCR_GREEN,"\nDevIOTrendANC::GetState OS %d NOT_AVAILABLE current number %s",this->my_aOs,this->aANCCurrentNumber);
			System::String ^justeleschiffres;
			justeleschiffres = this->aANCCurrentNumber->Remove(this->aANCCurrentNumber->IndexOf(L' '));
			if((!System::String::IsNullOrEmpty(aNumber))&&(!System::String::IsNullOrEmpty(justeleschiffres)))
			{
				DevIOScreenMsg(DEVIO_SCR_GREEN,"\nDevIOTrendANC::GetState OS %d compare Call@=%s/current number=%s",this->my_aOs,aNumber,justeleschiffres);
				if(aNumber->Contains(justeleschiffres))
					usDEVIOState = DEVIO_OK;
			}		
		}	
	}
	LeaveCriticalSection(&AncSection);
	return(usDEVIOState);
}

DevIO3xtend::DevIO3xtend(String^ acnc)
{
	DevIOScreenMsg(DEVIO_SCR_GREEN,"\nDevio3xtend constructor  for this CNC:%s",acnc);
	if(!bCriticalSection)
	{
		InitializeCriticalSection(&AncSection);
		bCriticalSection = true;
	}
	my_TuaLocalnetworkofANCs = nullptr;
	my_TccSiteCommunicator= nullptr;
	my_ptrConnectionState=nullptr;
	my_TccDiagnosticMgr=nullptr;
	my_ptrFrameCameInFromCNC=nullptr;
	my_ptrFrameGoneOutToCNC=nullptr;	
	//pour suivre l'etat des modem
	my_ptrevAncIdle = nullptr; 
	my_ptrAncDialling = nullptr; 
	my_ptrAncConnected = nullptr; 
	my_ptrNoAncsOnThisSite = nullptr;
	my_ptrThisAncGone = nullptr;
	my_ptrThisLoggedOffThat = nullptr;
	cnc = acnc;
	my_TuaLocalnetworkofANCs = gcnew Trend::TccSuite::TcTuaC::Tua();
	//on initialise le nom de la tua
	my_TuaLocalnetworkofANCs->FriendlyName = gcnew String((PSZ)sDevioTrendInfo.aucInternalName);
	//on initialise la partie local de la tua (CNC), liason serie ou tcpip
	//les info /TMN son ignorée
	my_TuaLocalnetworkofANCs->CncSpecs->FieldString = this->cnc;	
	Trend::TccSuite::TccServer::tcConnState my_tcConnState;
	DevIOTrendInterface::global()->my_TccConnection->MeAsITccConnection->connectToSite(my_TuaLocalnetworkofANCs->SiteTuaString,false,my_tcConnState,my_TccSiteCommunicator);	
	if(my_TccSiteCommunicator != nullptr)
	{
		my_ptrConnectionState = gcnew Trend::TccSuite::TccServer::TCCSiteCommunicator::evConnectionStateDelegate(this,&DevIO3xtend::evConnectionState);
		if(my_ptrConnectionState != nullptr)
		{
			my_TccSiteCommunicator->evConnectionState::add(my_ptrConnectionState);
		}
		if(my_TccSiteCommunicator->MeAsITccSiteCommunicator->giveMeTheAncInformant(my_tccancinformant))
		{
			//init des delegates pour la reception d'evenement
			my_ptrevAncIdle = gcnew Trend::TccSuite::TccServer::TCCAncInformant::evAncIdleDelegate(this,&DevIO3xtend::evAncIdlefct);
			my_tccancinformant->evAncIdle::add(my_ptrevAncIdle);

			my_ptrAncDialling = gcnew Trend::TccSuite::TccServer::TCCAncInformant::evAncDiallingDelegate(this,&DevIO3xtend::evAncDiallingfct);
			my_tccancinformant->evAncDialling::add(my_ptrAncDialling);

			my_ptrAncConnected = gcnew Trend::TccSuite::TccServer::TCCAncInformant::evAncConnectedDelegate(this,&DevIO3xtend::evAncConnectedfct);
			my_tccancinformant->evAncConnected::add(my_ptrAncConnected);

			my_ptrNoAncsOnThisSite =  gcnew Trend::TccSuite::TccServer::TCCAncInformant::evNoAncsOnThisSiteDelegate(this,&DevIO3xtend::evNoAncsOnThisSitefct);
			my_tccancinformant->evNoAncsOnThisSite::add(my_ptrNoAncsOnThisSite);

			my_ptrThisAncGone =  gcnew Trend::TccSuite::TccServer::TCCAncInformant::evThisAncGoneDelegate(this,&DevIO3xtend::evThisAncGonefct);
			my_tccancinformant->evThisAncGone::add(my_ptrThisAncGone);

			my_ptrThisLoggedOffThat =  gcnew Trend::TccSuite::TccServer::TCCAncInformant::evThisLoggedOffThatDelegate(this,&DevIO3xtend::evThisLoggedOffThatfct);
			my_tccancinformant->evThisLoggedOffThat::add(my_ptrThisLoggedOffThat);
		}
		if(my_TccSiteCommunicator->MeAsITccSiteCommunicator->giveMeTheDiagnosticMgr(my_TccDiagnosticMgr)==true)
		{
			my_ptrFrameCameInFromCNC = gcnew Trend::TccSuite::TccServer::TCCDiagnosticMgr::evFrameCameInFromCNCDelegate(this,&DevIO3xtend::evFrameCameInFromCNC);
			my_ptrFrameGoneOutToCNC = gcnew Trend::TccSuite::TccServer::TCCDiagnosticMgr::evFrameGoneOutToCNCDelegate(this,&DevIO3xtend::evFrameGoneOutToCNC);
			if((my_ptrFrameCameInFromCNC != nullptr)&&(my_ptrFrameGoneOutToCNC != nullptr))
			{
				my_TccDiagnosticMgr->evFrameCameInFromCNC::add(my_ptrFrameCameInFromCNC);
				my_TccDiagnosticMgr->evFrameGoneOutToCNC::add(my_ptrFrameGoneOutToCNC);
			}
		}
		else
		{
			DevIOScreenMsg(DEVIO_SCR_RED,"\nDevio3xtend constructor don't create my_tccancinformant");
		}
	}
	else
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"\nDevio3xtend constructor don't create my_TccSiteCommunicator");
	}
}

void DevIOTrendInterface::DevIOReqReInitAChannel(PSZ pszSrc,USHORT usRid, ULONG ulLength, USHORT usPriority,
					   PDEVIO_SRV_INCOMING_CALL_DESTINATION psReqICIncomingCall)
{
	String ^Cnc = gcnew String((PSZ)psReqICIncomingCall->sChannel.aucAddress);
	String ^CncReal;
	String ^Vn;
	bool bfoundDialer=false;
	short sdialer;
	if((Cnc->Contains(L"/TMN,"))||(Cnc->Contains(L"/TMNE,")) )
	{
		int indexVnc = Cnc->IndexOf(L"/TMN");
		//on recherche l'adresse de la tmnh
		//CNC serial or IP point d'accés local
		CncReal = Cnc->Remove(indexVnc);
		// TMNH modem point d'accés distant
		Vn = Cnc->Substring(indexVnc+1);
	}
	else
	{
		//on a moin un dialer
		CncReal = Cnc;
		Vn = nullptr;
	}
	if(Vn)
	{
		//DIALER	
		if(Vn->Contains(",I"))
		{
			int indexStartDialer;
			int indexcurrentDialer=0;	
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
					sdialer = Convert::ToInt16(dialer);
					bfoundDialer = true;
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
						sdialer = Convert::ToInt16(dialer);
						bfoundDialer = true;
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
	if(bfoundDialer == true)
	{
		DevIO3xtend^ currentDevio3xtend = found3xtend(CncReal);
		if(currentDevio3xtend == nullptr)
		{
			currentDevio3xtend = gcnew DevIO3xtend(CncReal);
			List3xtend.Add(currentDevio3xtend);		
		}
		if(currentDevio3xtend)
		{
			DevIOTrendANC^ currentANC;
			currentANC  = currentDevio3xtend->foundAnc(sdialer);
			if(currentANC == nullptr)
			{
				currentANC = gcnew DevIOTrendANC(pszSrc,psReqICIncomingCall->sChannel,sdialer,currentDevio3xtend->cnc);
				if(currentANC != nullptr)
					currentDevio3xtend->ListAnc.Add(currentANC);
			}
			else
			{
				DevIOScreenMsg(DEVIO_SCR_GREEN,"\nIE DevIOReqReInitAChannel dialer %d context allready exist for this CNC %s",sdialer,currentDevio3xtend->cnc);
			}
			if((currentANC != nullptr)&&(bInit))
			{	
				currentANC->SendStatus((USHORT)DEVIO_NOT_READY);
				currentDevio3xtend->clean();
				currentDevio3xtend->my_tccancinformant->MeAsITccAncInformant->inquire();
			}
		}	
		//on a  un modem		
	}
}

void DevIOTrendInterface::DevIOReqInitAChannel(PSZ pszSrc,USHORT usRid, ULONG ulLength, USHORT usPriority,
					   PDEVIO_SRV_INIT_INTERFACE_CHANNEL psReqICInit)
{
	String ^Cnc = gcnew String((PSZ)psReqICInit->sChannel.aucAddress);
	String ^CncReal;
	String ^Vn;
	bool bfoundDialer=false;
	short sdialer;
	if((Cnc->Contains(L"/TMN,"))||(Cnc->Contains(L"/TMNE,")) )
	{
		int indexVnc = Cnc->IndexOf(L"/TMN");
		//on recherche l'adresse de la tmnh
		//CNC serial or IP point d'accés local
		CncReal = Cnc->Remove(indexVnc);
		// TMNH modem point d'accés distant
		Vn = Cnc->Substring(indexVnc+1);
	}
	else
	{
		//on a moin un dialer
		CncReal = Cnc;
		Vn = nullptr;
	}
	if(Vn)
	{
		//DIALER	
		if(Vn->Contains(",I"))
		{
			int indexStartDialer;
			int indexcurrentDialer=0;	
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
					sdialer = Convert::ToInt16(dialer);
					bfoundDialer = true;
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
						sdialer = Convert::ToInt16(dialer);
						bfoundDialer = true;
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
	if(bfoundDialer == true)
	{
		DevIO3xtend^ currentDevio3xtend = found3xtend(CncReal);
		if(currentDevio3xtend == nullptr)
		{	
			currentDevio3xtend = gcnew DevIO3xtend(CncReal);
			List3xtend.Add(currentDevio3xtend);
		}
		if(currentDevio3xtend)
		{
			DevIOTrendANC^ currentANC;
			currentANC  = currentDevio3xtend->foundAnc(sdialer);
			if(currentANC == nullptr)
			{
				currentANC = gcnew DevIOTrendANC(pszSrc,psReqICInit->sChannel,sdialer,currentDevio3xtend->cnc);
				if(currentANC != nullptr)
					currentDevio3xtend->ListAnc.Add(currentANC);
			}
			else
			{
				DevIOScreenMsg(DEVIO_SCR_GREEN,"\nIE DevIOReqInitAChannel dialer %d context allready exist for this CNC %s",sdialer,currentDevio3xtend->cnc);
			}
			if((currentANC != nullptr)&&(bInit))
			{
				currentANC->SendStatus((USHORT)DEVIO_NOT_READY);
				currentDevio3xtend->clean();
				currentDevio3xtend->my_tccancinformant->MeAsITccAncInformant->inquire();
			}
		}		
		//on a  un modem	
	}
	if(psReqICInit->sChannelInterface.usType == DEVIO_LNK_ETHERNET)
	{
		sprintf(my_pszChannelTCPIPInterfaceName,"%s",pszSrc);
		sprintf(my_pszChannelTCPIPAddress,"%s",psReqICInit->sChannel.aucAddress);
	}
	DevIOMemFree((PCHAR)psReqICInit);
}

void DevIOTrendInterface::StartTCC(void)
{	
	DevIOScreenMsg(DEVIO_SCR_GREEN,"\nIE DevIOTrendInterface::StartTCC");
	if(my_TpoAlarmRichListener != nullptr)
	{		
		if(my_ptrAlarmReceivedEvent != nullptr)
		{
			my_TpoAlarmRichListener->AlarmReceivedEvent::remove(my_ptrAlarmReceivedEvent);
			delete my_ptrAlarmReceivedEvent;
		}
		delete my_TpoAlarmRichListener;
	}
	my_ptrAlarmReceivedEvent = nullptr;
	my_TpoAlarmRichListener = nullptr;
	my_TpoAlarmRichListener = gcnew TplAlarmChannel(my_TccConnection,sDevioTrendInfo.iAlarmPort,true);
	my_ptrAlarmReceivedEvent = gcnew TplAlarmChannel::AlarmReceivedDelegate(this,&DevIOTrendInterface::MyAlarmReceived);
	my_TpoAlarmRichListener->AlarmReceivedEvent::add(my_ptrAlarmReceivedEvent);	
}


USHORT	DevIOTrendInterface::DevIOSetup(USHORT usRid, PDEVIO_SRV_INIT_INTERFACE_EQ psSetup)
{
	USHORT usErreur = DEVIO_OK;
	sDevioTrendInfo.bScreen = psSetup->sEquipmentInterface.bScreen ; // debug ecran ?
	// initialisation des statuts en retour
	memset(&psSetup->sHeader.sStatus,DEVIO_OK,sizeof(psSetup->sHeader.sStatus));
	DevIOScreenMsgLog(sDevioTrendInfo.bLog,(PSZ) sDevioTrendInfo.aucInternalName,DEVIO_DEFAULT_LOG_SIZE);
	//reception d'alarme
	StartTCC();
	System::String ^arguments = gcnew System::String((PSZ) psSetup->sEquipmentInterface.aucArguments);
	if(arguments->Contains(DEVIO_PREFIXE_DISCOVERY_ITEM_HISTORICAL_DATA_CREATE))
		bIHDC = true;	
	//interogation des 3xtend/einc si le contexte existe déja!
	for(int i=0; i<List3xtend.Count;i++)
	{
		List3xtend[i]->clean();
		List3xtend[i]->my_tccancinformant->MeAsITccAncInformant->inquire();
	}
	DevIOScreenMsg(DEVIO_SCR_GREEN,"\n %d TccExePriv Kill",G_usTccExePrivKill);
	
	return usErreur;
}

void DevIO3xtend::clean(void)
{
	if( my_tccancinformant->MeAsITccDisabled->prDisabled ||
		my_TccSiteCommunicator->MeAsITccDisabled->prDisabled ||
		my_TccDiagnosticMgr->MeAsITccDisabled->prDisabled		)
	{
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\n3xtend(%s)::clean",this->cnc);
		if(my_tccancinformant != nullptr)
		{
			if( my_ptrNoAncsOnThisSite != nullptr)
			{
				my_tccancinformant->evNoAncsOnThisSite::remove(my_ptrNoAncsOnThisSite);
				delete my_ptrNoAncsOnThisSite;
			}
			my_ptrNoAncsOnThisSite = nullptr;
			if( my_ptrAncConnected != nullptr)
			{
				my_tccancinformant->evAncConnected::remove(my_ptrAncConnected);
				delete my_ptrAncConnected;
			}
			my_ptrAncConnected = nullptr;
			if(my_ptrAncDialling != nullptr)
			{
				my_tccancinformant->evAncDialling::remove(my_ptrAncDialling);
				delete my_ptrAncDialling;
			}
			my_ptrAncDialling = nullptr;
			if(my_ptrevAncIdle != nullptr)
			{
				my_tccancinformant->evAncIdle::remove(my_ptrevAncIdle);
				delete my_ptrevAncIdle;
			}
			my_ptrevAncIdle = nullptr;
			if(my_ptrThisAncGone != nullptr)
			{
				my_tccancinformant->evThisAncGone::remove(my_ptrThisAncGone);
				delete my_ptrThisAncGone;
			}
			my_ptrThisAncGone = nullptr;
			if(my_ptrThisLoggedOffThat!= nullptr)
			{
				my_tccancinformant->evThisLoggedOffThat::remove(my_ptrThisLoggedOffThat);
				delete my_ptrThisLoggedOffThat;
			}
			my_ptrThisLoggedOffThat = nullptr;
			delete my_tccancinformant;
		}
		my_tccancinformant = nullptr;
		if(my_TccDiagnosticMgr != nullptr)
		{
			if(my_ptrFrameCameInFromCNC != nullptr)
			{
				my_TccDiagnosticMgr->evFrameCameInFromCNC::remove(my_ptrFrameCameInFromCNC);
				delete my_ptrFrameCameInFromCNC;
			}
			my_ptrFrameCameInFromCNC = nullptr;
			if(my_ptrFrameGoneOutToCNC != nullptr)
			{
				my_TccDiagnosticMgr->evFrameGoneOutToCNC::remove(my_ptrFrameGoneOutToCNC);
				delete my_ptrFrameGoneOutToCNC;
			}
			my_ptrFrameGoneOutToCNC = nullptr;
			delete my_TccDiagnosticMgr;
		}
		my_TccDiagnosticMgr = nullptr;
		if(my_TccSiteCommunicator != nullptr)
		{
			if(my_ptrConnectionState != nullptr)
			{
				my_TccSiteCommunicator->evConnectionState::remove(my_ptrConnectionState);
				delete my_ptrConnectionState;
			}
			my_ptrConnectionState = nullptr;
			delete my_TccSiteCommunicator;
		}
		my_TccSiteCommunicator = nullptr;
		if(my_TuaLocalnetworkofANCs != nullptr)
		{
			delete my_TuaLocalnetworkofANCs;
		}
		my_TuaLocalnetworkofANCs = nullptr;
		my_TuaLocalnetworkofANCs = gcnew Trend::TccSuite::TcTuaC::Tua();
		//on initialise le nom de la tua
		my_TuaLocalnetworkofANCs->FriendlyName = gcnew String((PSZ)sDevioTrendInfo.aucInternalName);
		//on initialise la partie local de la tua (CNC), liason serie ou tcpip
		//les info /TMN son ignorée
		my_TuaLocalnetworkofANCs->CncSpecs->FieldString = this->cnc;
		Trend::TccSuite::TccServer::tcConnState my_tcConnState;	
		DevIOTrendInterface::global()->my_TccConnection->MeAsITccConnection->connectToSite(my_TuaLocalnetworkofANCs->SiteTuaString,false,my_tcConnState,my_TccSiteCommunicator);
		if(my_TccSiteCommunicator != nullptr)
		{
			my_ptrConnectionState = gcnew Trend::TccSuite::TccServer::TCCSiteCommunicator::evConnectionStateDelegate(this,&DevIO3xtend::evConnectionState);
			if(my_ptrConnectionState != nullptr)
			{
				my_TccSiteCommunicator->evConnectionState::add(my_ptrConnectionState);
			}

			if(my_TccSiteCommunicator->MeAsITccSiteCommunicator->giveMeTheAncInformant(my_tccancinformant))
			{
				//init des delegates pour la reception d'evenement
				my_ptrevAncIdle = gcnew Trend::TccSuite::TccServer::TCCAncInformant::evAncIdleDelegate(this,&DevIO3xtend::evAncIdlefct);
				my_tccancinformant->evAncIdle::add(my_ptrevAncIdle);

				my_ptrAncDialling = gcnew Trend::TccSuite::TccServer::TCCAncInformant::evAncDiallingDelegate(this,&DevIO3xtend::evAncDiallingfct);
				my_tccancinformant->evAncDialling::add(my_ptrAncDialling);

				my_ptrAncConnected = gcnew Trend::TccSuite::TccServer::TCCAncInformant::evAncConnectedDelegate(this,&DevIO3xtend::evAncConnectedfct);
				my_tccancinformant->evAncConnected::add(my_ptrAncConnected);

				my_ptrNoAncsOnThisSite = gcnew Trend::TccSuite::TccServer::TCCAncInformant::evNoAncsOnThisSiteDelegate(this,&DevIO3xtend::evNoAncsOnThisSitefct);
				my_tccancinformant->evNoAncsOnThisSite::add(my_ptrNoAncsOnThisSite);

				my_ptrThisAncGone = gcnew Trend::TccSuite::TccServer::TCCAncInformant::evThisAncGoneDelegate(this,&DevIO3xtend::evThisAncGonefct);
				my_tccancinformant->evThisAncGone::add(my_ptrThisAncGone);

				my_ptrThisLoggedOffThat =  gcnew Trend::TccSuite::TccServer::TCCAncInformant::evThisLoggedOffThatDelegate(this,&DevIO3xtend::evThisLoggedOffThatfct);
				my_tccancinformant->evThisLoggedOffThat::add(my_ptrThisLoggedOffThat);
			}
			if(my_TccSiteCommunicator->MeAsITccSiteCommunicator->giveMeTheDiagnosticMgr(my_TccDiagnosticMgr)==true)
			{
				my_ptrFrameCameInFromCNC = gcnew Trend::TccSuite::TccServer::TCCDiagnosticMgr::evFrameCameInFromCNCDelegate(this,&DevIO3xtend::evFrameCameInFromCNC);
				my_ptrFrameGoneOutToCNC = gcnew Trend::TccSuite::TccServer::TCCDiagnosticMgr::evFrameGoneOutToCNCDelegate(this,&DevIO3xtend::evFrameGoneOutToCNC);
				if((my_ptrFrameCameInFromCNC != nullptr)&&(my_ptrFrameGoneOutToCNC != nullptr))
				{
					my_TccDiagnosticMgr->evFrameCameInFromCNC::add(my_ptrFrameCameInFromCNC);
					my_TccDiagnosticMgr->evFrameGoneOutToCNC::add(my_ptrFrameGoneOutToCNC);
				}
			}
		}
	}
}

void DevIO3xtend::StartTCC(void)
{
	DevIOScreenMsg(DEVIO_SCR_GREEN,"\n3xtend(%s)::StartTCC",this->cnc);
	my_ptrNoAncsOnThisSite = nullptr;	
	my_ptrAncConnected = nullptr;		
	my_ptrAncDialling = nullptr;		
	my_ptrevAncIdle = nullptr;	
	my_ptrThisAncGone = nullptr;		
	my_ptrThisLoggedOffThat = nullptr;
	my_tccancinformant = nullptr;
	my_ptrFrameCameInFromCNC = nullptr;		
	my_ptrFrameGoneOutToCNC = nullptr;
	my_TccDiagnosticMgr = nullptr;
	my_ptrConnectionState = nullptr;
	my_TccSiteCommunicator = nullptr;
	my_TuaLocalnetworkofANCs = nullptr;
	my_TuaLocalnetworkofANCs = gcnew Trend::TccSuite::TcTuaC::Tua();
	//on initialise le nom de la tua
	my_TuaLocalnetworkofANCs->FriendlyName = gcnew String((PSZ)sDevioTrendInfo.aucInternalName);
	//on initialise la partie local de la tua (CNC), liason serie ou tcpip
	//les info /TMN son ignorée
	my_TuaLocalnetworkofANCs->CncSpecs->FieldString = this->cnc;
	Trend::TccSuite::TccServer::tcConnState my_tcConnState;
	DevIOTrendInterface::global()->my_TccConnection->MeAsITccConnection->connectToSite(my_TuaLocalnetworkofANCs->SiteTuaString,false,my_tcConnState,my_TccSiteCommunicator);		
	if(my_TccSiteCommunicator != nullptr)
	{
		my_ptrConnectionState = gcnew Trend::TccSuite::TccServer::TCCSiteCommunicator::evConnectionStateDelegate(this,&DevIO3xtend::evConnectionState);
		if(my_ptrConnectionState != nullptr)
		{
			my_TccSiteCommunicator->evConnectionState::add(my_ptrConnectionState);
		}
		if(my_TccSiteCommunicator->MeAsITccSiteCommunicator->giveMeTheAncInformant(my_tccancinformant))
		{
			//init des delegates pour la reception d'evenement
			my_ptrevAncIdle = gcnew Trend::TccSuite::TccServer::TCCAncInformant::evAncIdleDelegate(this,&DevIO3xtend::evAncIdlefct);
			my_tccancinformant->evAncIdle::add(my_ptrevAncIdle);

			my_ptrAncDialling = gcnew Trend::TccSuite::TccServer::TCCAncInformant::evAncDiallingDelegate(this,&DevIO3xtend::evAncDiallingfct);
			my_tccancinformant->evAncDialling::add(my_ptrAncDialling);

			my_ptrAncConnected = gcnew Trend::TccSuite::TccServer::TCCAncInformant::evAncConnectedDelegate(this,&DevIO3xtend::evAncConnectedfct);
			my_tccancinformant->evAncConnected::add(my_ptrAncConnected);

			my_ptrNoAncsOnThisSite =  gcnew Trend::TccSuite::TccServer::TCCAncInformant::evNoAncsOnThisSiteDelegate(this,&DevIO3xtend::evNoAncsOnThisSitefct);
			my_tccancinformant->evNoAncsOnThisSite::add(my_ptrNoAncsOnThisSite);

			my_ptrThisAncGone =  gcnew Trend::TccSuite::TccServer::TCCAncInformant::evThisAncGoneDelegate(this,&DevIO3xtend::evThisAncGonefct);
			my_tccancinformant->evThisAncGone::add(my_ptrThisAncGone);

			my_ptrThisLoggedOffThat =  gcnew Trend::TccSuite::TccServer::TCCAncInformant::evThisLoggedOffThatDelegate(this,&DevIO3xtend::evThisLoggedOffThatfct);
			my_tccancinformant->evThisLoggedOffThat::add(my_ptrThisLoggedOffThat);
		}
		if(my_TccSiteCommunicator->MeAsITccSiteCommunicator->giveMeTheDiagnosticMgr(my_TccDiagnosticMgr)==true)
		{
			my_ptrFrameCameInFromCNC = gcnew Trend::TccSuite::TccServer::TCCDiagnosticMgr::evFrameCameInFromCNCDelegate(this,&DevIO3xtend::evFrameCameInFromCNC);
			my_ptrFrameGoneOutToCNC = gcnew Trend::TccSuite::TccServer::TCCDiagnosticMgr::evFrameGoneOutToCNCDelegate(this,&DevIO3xtend::evFrameGoneOutToCNC);
			if((my_ptrFrameCameInFromCNC != nullptr)&&(my_ptrFrameGoneOutToCNC != nullptr))
			{
				my_TccDiagnosticMgr->evFrameCameInFromCNC::add(my_ptrFrameCameInFromCNC);
				my_TccDiagnosticMgr->evFrameGoneOutToCNC::add(my_ptrFrameGoneOutToCNC);
			}
		}
		if(my_tccancinformant != nullptr)
			my_tccancinformant->MeAsITccAncInformant->inquire();
	}	
}

void DevIOTrendInterface::DevIOInitLocalNetWork(PDEVIO_3XTEND_CONNSTATE psCnc)
{
	if(sDevioTrendInfo.bScreen)
		 DevIOScreenMsg(DEVIO_SCR_GREEN,"\nIE DevIOInitLocalNetWork for %s",psCnc->aucCnc);
	String ^cnc = gcnew String((PSZ)psCnc->aucCnc);
	DevIO3xtend ^current3xtend = this->found3xtend(cnc);
	if(current3xtend != nullptr)
	{	
		current3xtend->clean();
		current3xtend->my_tccancinformant->MeAsITccAncInformant->inquire();
		if(sDevioTrendInfo.bScreen)
			DevIOScreenMsg(DEVIO_SCR_GREEN,"\nIE DevIOInitLocalNetWork for 3xtend(%s) MeAsITccAncInformant->inquire()",cnc);
	}
}

_DEVIO_OBJECT_HANDLE G_hHandleSearch;  // handle de l'objet equipement à trouver



DevIOTrendANC^ DevIO3xtend::foundAnc(short aOs)
{
	DevIOTrendANC^ currentAnc=nullptr;
	if(ListAnc.Count > 0)
	{
		int icount = 0;
		while(icount < ListAnc.Count)
		{
			if(ListAnc[icount]->my_aOs == aOs)
			{
				currentAnc = ListAnc[icount];			
				return(currentAnc);
			}
			icount++;
		}
	}
	return(currentAnc);
};
DevIO3xtend^ DevIOTrendInterface::found3xtendWithOutTheCncPort(String^ acnc,short aOs,DevIOTrendANC ^%currentAnc)
{
	DevIO3xtend^ current3xtend=nullptr;
	currentAnc = nullptr;
	array<Char>^ChampsSep = {','};
	if(!aOs)
	{
		return found3xtend(acnc);
	}
	else
	{
		cli::array<System::String^,1> ^Ip1 = acnc->Split(ChampsSep,StringSplitOptions::None);
		if(Ip1->Length < 4)
			return nullptr;

		if(List3xtend.Count > 0)
		{
			int icount = 0;
			while(icount < List3xtend.Count)
			{	
				cli::array<System::String^,1> ^Ip2 = List3xtend[icount]->cnc->Split(ChampsSep,StringSplitOptions::None);
				if(Ip2->Length >= 4)
				{
					if(Ip1[3] == Ip2[3])
					{
						current3xtend = List3xtend[icount];	
						currentAnc = current3xtend->foundAnc(aOs);
						if(currentAnc != nullptr)
							break;
					}
				}		
				icount++;
			}
		}
	}
	return current3xtend;
}

DevIO3xtend^ DevIOTrendInterface::found3xtend(String^ acnc)
{
	DevIO3xtend^ current3xtend=nullptr;
	Trend::TccSuite::TcTuaC::Tua ^tua1,^tua2;
	if(List3xtend.Count > 0)
	{		
		int icount = 0;
		while(icount < List3xtend.Count)
		{
			tua1 = gcnew Trend::TccSuite::TcTuaC::Tua();
			tua2 = gcnew Trend::TccSuite::TcTuaC::Tua();			
			tua1->FriendlyName = gcnew String((PSZ)sDevioTrendInfo.aucInternalName);
			tua2->FriendlyName = gcnew String((PSZ)sDevioTrendInfo.aucInternalName);
			//on initialise la partie local de la tua (CNC), liason serie ou tcpip
			//les info /TMN son ignorée
			tua1->CncSpecs->FieldString = List3xtend[icount]->cnc;
			tua2->CncSpecs->FieldString = acnc;
			if(tua1->IsThisTUACncIncluded(tua2)) //verifie si l'adresse IP et le port IP des 2 CNC de ces Tua est identique
			{
				current3xtend = List3xtend[icount];	
				return(current3xtend);
			}
			icount++;
		}
	}
	return(current3xtend);
};
DevIOTrendSite^ DevIOTrendInterface::foundSite(PSZ pszCallAddEq,PSZ pszAdd)
{
	DevIOTrendSite^ currentSite=nullptr;
	
	System::String ^aCallAddEq = gcnew System::String(pszCallAddEq);
	System::String ^aAdd = gcnew System::String(pszAdd);
	DevIOIETrendScopedLock lock(*(this->my_SitesMutex));
	if(ListSite.Count > 0)
	{
		int icount = 0;
		while(icount < ListSite.Count)
		{
			if(	(ListSite[icount]->my_ChannelAddress == aAdd)&&
				(ListSite[icount]->my_CallAddress == aCallAddEq) ) 	
			{
				currentSite = ListSite[icount];				
				return(currentSite);
			}
			icount++;
		}
	}
	return(currentSite);
}

DevIOTrendSite^ DevIOTrendInterface::foundIQ(PSZ pszAddEq,PSZ pszCallAddEq,PSZ pszAdd,PSZ pszEquipmentParameters, PSZ pszEquipmentPassword)
{
	DevIOTrendSite^ currentSite=nullptr;
	System::String ^aAddEq = gcnew System::String(pszAddEq);
	System::String ^aCallAddEq = gcnew System::String(pszCallAddEq);
	System::String ^aAdd = gcnew System::String(pszAdd);
	System::String ^aEquipmentParameters = gcnew System::String(pszEquipmentParameters);
	System::String ^aEquipmentPassword = gcnew System::String(pszEquipmentPassword);

	DevIOIETrendScopedLock lock(*(this->my_SitesMutex));
	if(ListSite.Count > 0)
	{
		int icount = 0;
		while(icount < ListSite.Count)
		{
			if(	(ListSite[icount]->my_ChannelAddress == aAdd)&&
				(ListSite[icount]->my_CallAddress == aCallAddEq) ) 	
			{
				int i = 0;
				while(i < ListSite[icount]->ListIQs.Count)
				{
					if(	ListSite[icount]->ListIQs[i]->my_iqAddress == aAddEq)
					{
						currentSite = ListSite[icount];				
						return(currentSite);
					}
					i++;
				}
				ListSite[icount]->ListIQs.Add(gcnew DevIOTrendIQ(aAdd, aCallAddEq, aAddEq, aEquipmentParameters, aEquipmentPassword));
				currentSite = ListSite[icount];				
				return(currentSite);
			}
			icount++;
		}
	}
	return(currentSite);
};

bool DevIOTrendInterface::foundIQUseThisChannel(PSZ pszAdd)
{
	System::String ^aAdd = gcnew System::String(pszAdd);
	DevIOIETrendScopedLock lock(*(this->my_SitesMutex));
	if(ListSite.Count > 0)
	{
		int icount = 0;
		while(icount < ListSite.Count)
		{
			if( ListSite[icount]->my_ChannelAddress == aAdd)
			{
				int i = 0;
				while(i < ListSite[icount]->ListIQs.Count)
				{
					if(ListSite[icount]->ListIQs[i]->my_bConnect)
						return(true);
					i++;
				}
			}
			icount++;
		}
	}
	return(false);
};

bool DevIOTrendInterface::foundIQConnectedUseTrendNetwork(PSZ pszCallAddEq,PSZ pszAdd)
{
	System::String ^aCallAddEq = gcnew System::String(pszCallAddEq);
	System::String ^aAdd = gcnew System::String(pszAdd);
	DevIOIETrendScopedLock lock(*(this->my_SitesMutex));
	if(ListSite.Count > 0)
	{
		int icount = 0;
		while(icount < ListSite.Count)
		{
			if(	(ListSite[icount]->my_CallAddress == aCallAddEq)&&
				(ListSite[icount]->my_ChannelAddress == aAdd)	)
			{	
				int i = 0;
				while(i < ListSite[icount]->ListIQs.Count)
				{
					if(ListSite[icount]->ListIQs[i]->my_bConnect)
						return(true);
					i++;
				}
				return(false);
			}
			icount++;
		}
	}
	return(false);
};

bool DevIOTrendInterface::foundIQConnectedWithOutCallAd(PSZ pszAddEq,PSZ pszAdd)
{
	System::String ^aAddEq = gcnew System::String(pszAddEq);
	System::String ^aAdd = gcnew System::String(pszAdd);
	DevIOIETrendScopedLock lock(*(this->my_SitesMutex));
	if(ListSite.Count > 0)
	{
		int icount = 0;
		while(icount < ListSite.Count)
		{
			if(ListSite[icount]->my_ChannelAddress == aAdd)
			{
				bool FindEquipment = false;
				int i = 0;
				while(i < ListSite[icount]->ListIQs.Count)
				{
					if(ListSite[icount]->ListIQs[i]->my_iqAddress == aAddEq)
					{
						FindEquipment=true;
						break;
					}
					i++;
				}
				if(FindEquipment)
				{
					int j = 0;
					while(j < ListSite[icount]->ListIQs.Count)
					{
						if(ListSite[icount]->ListIQs[j]->my_bConnect)
							return(true);
						j++;
					}
				}

			}
			icount++;
		}
	}
	return(false);
};

DevIOTrendSite^ DevIOTrendInterface::foundIQConnected(PSZ pszAddEq,PSZ pszCallAddEq,PSZ pszAdd)
{
	DevIOTrendSite^ currentSite=nullptr;
	System::String ^aAddEq = gcnew System::String(pszAddEq);
	System::String ^aCallAddEq = gcnew System::String(pszCallAddEq);
	System::String ^aAdd = gcnew System::String(pszAdd);
	DevIOIETrendScopedLock lock(*(this->my_SitesMutex));
	if(ListSite.Count > 0)
	{
		int icount = 0;
		while(icount < ListSite.Count)
		{
			if(	(ListSite[icount]->my_ChannelAddress == aAdd)&&
				(ListSite[icount]->my_CallAddress == aCallAddEq) ) 	
			{
				int i = 0;
				while(i < ListSite[icount]->ListIQs.Count)
				{
					if((ListSite[icount]->ListIQs[i]->my_iqAddress == aAddEq)&&
						ListSite[icount]->ListIQs[i]->my_bConnect)
					{
						currentSite = ListSite[icount];
						return(currentSite);
					}
					i++;
				}
				return(nullptr);
			}
			icount++;
		}
	}
	return(currentSite);
};




DevIOTrendSite^ DevIOTrendInterface::foundIQDisConnected(PSZ pszAddEq,PSZ pszCallAddEq,PSZ pszAdd)
{
	DevIOTrendSite^ currentSite=nullptr;
	System::String ^aAddEq = gcnew System::String(pszAddEq);
	System::String ^aCallAddEq = gcnew System::String(pszCallAddEq);
	System::String ^aAdd = gcnew System::String(pszAdd);
	DevIOIETrendScopedLock lock(*(this->my_SitesMutex));
	if(ListSite.Count > 0)
	{
		int icount = 0;
		while(icount < ListSite.Count)
		{
			if(	(ListSite[icount]->my_ChannelAddress == aAdd)&&
				(ListSite[icount]->my_CallAddress == aCallAddEq) ) 	
			{
				int i = 0;
				while(i < ListSite[icount]->ListIQs.Count)
				{
					if( (ListSite[icount]->ListIQs[i]->my_iqAddress == aAddEq)&&
						(ListSite[icount]->ListIQs[i]->my_bConnect == false)	)
					{
						currentSite = ListSite[icount];
						return(currentSite);
					}
					i++;
				}
				return(nullptr);
			}
			icount++;
		}
	}
	return(currentSite);
};

USHORT DevIOTrendInterface::DevIOReqCNX(PSZ pszSrc,USHORT usRid, ULONG ulLength, USHORT usPriority,
					   PDEVIO_SRV_CNX psReqCnxDcnx)
{
	USHORT usErreur=DEVIO_OK;
	DevIOTrendIQ ^ currentIQ;
	DevIOTrendSite^ currentSite;
	DevIO3xtend^ currentDevio3xtend = nullptr;
	DevIOTrendANC^ currentANC;

	currentSite  = foundIQ((PSZ)psReqCnxDcnx->aucEquipmentAddress,(PSZ)psReqCnxDcnx->aucEquipmentCallAddress,(PSZ)psReqCnxDcnx->sChannel.aucAddress,(PSZ)psReqCnxDcnx->aucEquipmentParameters, (PSZ)psReqCnxDcnx->aucEquipmentPassword);
	if(currentSite == nullptr)
	{
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nIE DevIOReqCNX NOT FOUND IQ(%s,%s,%s) ",
			psReqCnxDcnx->aucEquipmentAddress,
			psReqCnxDcnx->aucEquipmentCallAddress,
			psReqCnxDcnx->sChannel.aucAddress);
		currentSite = gcnew DevIOTrendSite(psReqCnxDcnx);
		if(currentSite != nullptr)
		{
			DevIOIETrendScopedLock lock(*(this->my_SitesMutex));
			ListSite.Add(currentSite);
		}
	}
	if(currentSite != nullptr)
	{
		currentIQ = currentSite->getCurrentIQ(gcnew System::String((PSZ)psReqCnxDcnx->aucEquipmentAddress));
		if(currentIQ != nullptr)
		{
			if(currentIQ->my_Tua->IsVnConnectable == true)
			{
				currentDevio3xtend = found3xtend(currentIQ->my_Tua->CncSpecs->FieldString);
				if(currentDevio3xtend == nullptr)
				{
					currentDevio3xtend = gcnew DevIO3xtend(currentIQ->my_Tua->CncSpecs->FieldString);
					List3xtend.Add(currentDevio3xtend);
				}
				if(currentDevio3xtend)
				{
					bool bParam;
					currentANC  = currentDevio3xtend->foundAnc(currentIQ->my_Tua->VnSpec->GetDialer(0,bParam));
					if(currentANC == nullptr)
					{
						currentANC = gcnew DevIOTrendANC(pszSrc,psReqCnxDcnx->sChannel,currentIQ->my_Tua->VnSpec->GetDialer(0,bParam),currentDevio3xtend->cnc);
						if(currentANC != nullptr)
							currentDevio3xtend->ListAnc.Add(currentANC);
					}
					else
					{
						DevIOScreenMsg(DEVIO_SCR_GREEN,"\nIE DevIOReqCNX dialer %d context allready exist for this CNC %s",currentIQ->my_Tua->VnSpec->GetDialer(0,bParam),currentDevio3xtend->cnc);
					}
					if(currentANC != nullptr)
					{
						currentANC->SendStatus((USHORT)DEVIO_NOT_READY);
						currentDevio3xtend->clean();
						currentDevio3xtend->my_tccancinformant->MeAsITccAncInformant->inquire();
					}
				}
			}
			USHORT usChannelState=DEVIO_OK;
			if(currentIQ->my_Tua->IsVnConnectable == true)
			{
				System::String ^aEquipmentCallAddress;
				aEquipmentCallAddress = gcnew System::String((PSZ)psReqCnxDcnx->aucEquipmentCallAddress);
				if(currentANC != nullptr)
				{
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\nIE DevIOReqCNX getCurrentIQGetState IQ(%s,%s,%s) ",
						psReqCnxDcnx->aucEquipmentAddress,
						psReqCnxDcnx->aucEquipmentCallAddress,
						psReqCnxDcnx->sChannel.aucAddress);
					usChannelState = currentANC->GetState(aEquipmentCallAddress);
				}
			}		
			if(!usChannelState)
			{		
				currentSite->MyStateMachineRunWhitReqCnxDcnx(EVT_CNX,pszSrc,(PVOID) psReqCnxDcnx,usRid,ulLength,usPriority);
			}
			else
			{
				DevIOScreenMsg(DEVIO_SCR_RED,"\nIE DevIOReqCNX CHANNEL NOT AVAILABLE (%s,%s,%s) ",
				psReqCnxDcnx->aucEquipmentAddress,
				psReqCnxDcnx->aucEquipmentCallAddress,
				psReqCnxDcnx->sChannel.aucAddress);
				usErreur = usChannelState;
				psReqCnxDcnx->sHeader.sStatus.usChannel = usChannelState;
			}
		}
		else
		{
			DevIOScreenMsg(DEVIO_SCR_RED,"\nIE DevIOReqCNX ERROR(%s,%s,%s) ",
				psReqCnxDcnx->aucEquipmentAddress,
				psReqCnxDcnx->aucEquipmentCallAddress,
				psReqCnxDcnx->sChannel.aucAddress);
			usErreur = DEVIO_SYSTEM_ERROR;
			psReqCnxDcnx->sHeader.sStatus.usChannel = DEVIO_DISCONNECTION;

		}
	}
	else
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"\nIE DevIOReqCNX getCurrentIQ ERROR(%s,%s,%s) ",
			psReqCnxDcnx->aucEquipmentAddress,
			psReqCnxDcnx->aucEquipmentCallAddress,
			psReqCnxDcnx->sChannel.aucAddress);
		usErreur = DEVIO_SYSTEM_ERROR;
		psReqCnxDcnx->sHeader.sStatus.usChannel = DEVIO_DISCONNECTION;
	}
	return(usErreur);
};

USHORT DevIOTrendInterface::DevIOReqDCNX(PSZ pszSrc,USHORT usRid, ULONG ulLength, USHORT usPriority,
					   PDEVIO_SRV_CNX psReqCnxDcnx)
{
	USHORT usErreur=DEVIO_OK;	
	String ^Cnc = gcnew String((PSZ)psReqCnxDcnx->sChannel.aucAddress);
	String ^CncReal;
	String ^Vn;
	bool bfoundDialer=false;
	short sdialer;
	DevIOScreenMsg(DEVIO_SCR_GREEN,"\nIE DevIOReqDCNX ");
	if((Cnc->Contains(L"/TMN,"))||(Cnc->Contains(L"/TMNE,")) )
	{
		int indexVnc = Cnc->IndexOf(L"/TMN");
		//on recherche l'adresse de la tmnh
		//CNC serial or IP point d'accés local
		CncReal = Cnc->Remove(indexVnc);
		// TMNH modem point d'accés distant
		Vn = Cnc->Substring(indexVnc+1);
	}
	else
	{
		//on a moin un dialer
		CncReal = Cnc;
		Vn = nullptr;
	}
	if(Vn)
	{
		//DIALER	
		if(Vn->Contains(",I"))
		{
			int indexStartDialer;
			int indexcurrentDialer=0;	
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
					sdialer = Convert::ToInt16(dialer);
					bfoundDialer = true;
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
						sdialer = Convert::ToInt16(dialer);
						bfoundDialer = true;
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
	if(bfoundDialer == true)
	{
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nIE DevIOReqDCNX  Found ANC is %d",sdialer);
		DevIO3xtend ^current3xtend = this->found3xtend(CncReal);
		if(current3xtend)
		{
			DevIOScreenMsg(DEVIO_SCR_GREEN,"\nIE DevIOReqDCNX found 3xtend(%s)",current3xtend->cnc);
			DevIOTrendANC^ currentANC = current3xtend->foundAnc(sdialer);
			if(currentANC != nullptr)
			{
				if(!currentANC->bCnxIn)
				{		
					Trend::TccSuite::TccServer::tcAncPosition ^pos = gcnew Trend::TccSuite::TccServer::tcAncPosition(Trend::TccSuite::TccServer::tcAncPosition::LOCAL_LAN);
					current3xtend->my_tccancinformant->MeAsITccAncInformant->dropLinkOf((short %)sdialer,(Trend::TccSuite::TccServer::tcAncPosition %)pos);
					DevIOScreenMsg(DEVIO_SCR_GREEN,"\nIE DevIOReqDCNX::3xtend(%s) send dropLink for currentANC(%d)",current3xtend->cnc,sdialer);
				}
				else
				{
					DevIOScreenMsg(DEVIO_SCR_GREEN,"\nIE DevIOReqDCNX::3xtend(%s) currentANC(%d) is in Incomming call state, DO NOT HANG UP!",current3xtend->cnc,sdialer);
				}
			}
			else
			{
				DevIOScreenMsg(DEVIO_SCR_RED,"\nIE DevIOReqDCNX::3xtend(%s) Not Found currentANC: %d",current3xtend->cnc,sdialer);
			}
		}
		//le channel n'est plus disponible!
		psReqCnxDcnx->sHeader.sStatus.usChannel = DEVIO_DISCONNECTION;
	}
	else
	{
		DevIOTrendSite^ currentSite = nullptr;
		if(!foundIQConnectedUseTrendNetwork((PSZ)psReqCnxDcnx->aucEquipmentCallAddress,(PSZ)psReqCnxDcnx->sChannel.aucAddress))
		{
			DevIOScreenMsg(DEVIO_SCR_GREEN,"\nIE DevIOReqDCNX not found another networked IQ connected");
			currentSite = foundIQ((PSZ)psReqCnxDcnx->aucEquipmentAddress, (PSZ)psReqCnxDcnx->aucEquipmentCallAddress, (PSZ)psReqCnxDcnx->sChannel.aucAddress, (PSZ)psReqCnxDcnx->aucEquipmentParameters, (PSZ)psReqCnxDcnx->aucEquipmentPassword);
			if(currentSite)
			{
				currentSite->ResetAllErrorLastCnx();
				DevIOTrendIQ ^currentIQ = currentSite->getCurrentIQ(gcnew System::String((PSZ)psReqCnxDcnx->aucEquipmentAddress));
				if(currentIQ != nullptr)
				{
					Trend::TccSuite::TccServer::tcConnState Local_tcConnState;
					Trend::TccSuite::TccServer::TCCSiteCommunicator ^Local_TpuSiteCommunicator;								
					//on connecte pas (argument 2 = FAlSE) on initialise my_TccSiteCommunicator pour utiliser aprés
					//l'evenement evConnectionState
					DevIOTrendInterface::global()->my_TccConnection->MeAsITccConnection->connectToSite(currentIQ->my_Tua->SiteTuaString,false,Local_tcConnState,Local_TpuSiteCommunicator);
					if(Local_TpuSiteCommunicator != nullptr)
					{
						Local_TpuSiteCommunicator->Close();
						DevIOScreenMsg(DEVIO_SCR_GREEN,"\nIE DevIOReqDCNX Close connection");
						delete Local_TpuSiteCommunicator;
					}
				}
			}
			psReqCnxDcnx->sHeader.sStatus.usEquipment = DEVIO_DISCONNECTION;
			if(foundIQUseThisChannel((PSZ)psReqCnxDcnx->sChannel.aucAddress))
				psReqCnxDcnx->sHeader.sStatus.usChannel = DEVIO_CONNECTION;
			else
				psReqCnxDcnx->sHeader.sStatus.usChannel = DEVIO_DISCONNECTION;
		}
		else
		{
			DevIOScreenMsg(DEVIO_SCR_GREEN,"\nIE DevIOReqDCNX found another networked IQ connected");
			psReqCnxDcnx->sHeader.sStatus.usEquipment = DEVIO_DISCONNECTION;
			psReqCnxDcnx->sHeader.sStatus.usChannel = DEVIO_CONNECTION;
		}	
	}
	return(usErreur);
};

USHORT DevIOTrendInterface::DevIOReqEquipment(PSZ pszSrc,USHORT usRid, ULONG ulLength, USHORT usPriority,
					   PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment)
{
USHORT usErreur=DEVIO_OK;
DevIOTrendSite^ currentSite;
DevIOTrendIQ ^currentIQ=nullptr;
	switch(psReqEquipment->sIoCtrl.usClass)
	{
	case DEVIO_CNX:
		
		if(psReqEquipment->sIoCtrl.usFunction != DEVIO_CNX_UNSOLLICITED)
		{
			psReqEquipment->sEquipment[0].sStatus.iFreeCodification = DEVIO_NO_ANSWER;
			currentSite  = foundIQ((PSZ)psReqEquipment->sEquipment[0].aucAddress,
											(PSZ)psReqEquipment->sEquipment[0].aucEquipmentCallAddress,
											(PSZ)psReqEquipment->sHeader.aucChannelAddress,
											(PSZ)psReqEquipment->sEquipment[0].aucParameters,
											(PSZ)psReqEquipment->sEquipment[0].aucPassword);
			if(currentSite == nullptr)
			{
				//Dans le cas de plusieur equipement on peut avoir
				//un equipement connecté physiquement et d'aute equipement juste à connecté logiquement
				//
				DevIOScreenMsg(DEVIO_SCR_BLACK,"\nIE DevIOReqEquipment NOT FOUND IQ(%s,%s,%s) ",
					psReqEquipment->sEquipment[0].aucAddress,
					psReqEquipment->sEquipment[0].aucEquipmentCallAddress,
					psReqEquipment->sHeader.aucChannelAddress);
				currentSite = gcnew DevIOTrendSite((PSZ)psReqEquipment->sEquipment[0].aucAddress,
											   (PSZ)psReqEquipment->sEquipment[0].aucEquipmentCallAddress,
											   (PSZ)psReqEquipment->sHeader.aucChannelAddress,
											   (PSZ)psReqEquipment->sEquipment[0].aucParameters,
											   (PSZ)psReqEquipment->sEquipment[0].aucPassword);
				if(currentSite != nullptr)
				{
					DevIOIETrendScopedLock lock(*(this->my_SitesMutex));
					ListSite.Add(currentSite);
				}
				currentIQ = currentSite->getCurrentIQ(gcnew System::String((PSZ)psReqEquipment->sEquipment[0].aucAddress));
				currentIQ->my_bConnectInProgress=true;
				currentSite->MyStateMachineRunWhitReqCnxDcnx(EVT_LOGIN,pszSrc,(PVOID) psReqEquipment,usRid,ulLength,usPriority);		
			}
			else
			{
				currentIQ = currentSite->getCurrentIQ(gcnew System::String((PSZ)psReqEquipment->sEquipment[0].aucAddress));
				if(!currentIQ->my_bConnectInProgress)
				{
					currentIQ->my_bConnectInProgress=true;
					currentSite->MyStateMachineRunWhitReqCnxDcnx(EVT_LOGIN,pszSrc,(PVOID) psReqEquipment,usRid,ulLength,usPriority);
				}
				else 
				{
					return DEVIO_DROPPED;
				}
			}
		}
		else
		{
			// connexion non sollicité on fait rien! 
			// cad on ne crée pas de contexte equipement on ne peut pas utilisé la connexion
			psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
			usErreur = DEVIO_EQUIPMENT_DISCONNECTION;
		}
		break;
	case DEVIO_DISCNX:
		if(psReqEquipment->sIoCtrl.usFunction != DEVIO_DCNX_UNSOLLICITED)
		{
			currentSite  = foundIQConnected((PSZ)psReqEquipment->sEquipment[0].aucAddress,
											(PSZ)psReqEquipment->sEquipment[0].aucEquipmentCallAddress,
											(PSZ)psReqEquipment->sHeader.aucChannelAddress);
			if(currentSite == nullptr)
			{
				//on n'a pas trouvé d'equipemnt connecté
				psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
				usErreur = DEVIO_EQUIPMENT_DISCONNECTION;			
			}
			else
			{
				currentSite->MyStateMachineRunWhitReqCnxDcnx(EVT_DISLOGIN,pszSrc,(PVOID) psReqEquipment,usRid,ulLength,usPriority);		
			}
		}
		else
		{
			currentSite  = foundIQ((PSZ)psReqEquipment->sEquipment[0].aucAddress,
											(PSZ)psReqEquipment->sEquipment[0].aucEquipmentCallAddress,
											(PSZ)psReqEquipment->sHeader.aucChannelAddress,
											(PSZ)psReqEquipment->sEquipment[0].aucParameters,
											(PSZ)psReqEquipment->sEquipment[0].aucPassword);
			if(currentSite == nullptr)
			{
				//on n'a pas trouvé d'equipemnt connecté
				psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
				usErreur = DEVIO_EQUIPMENT_DISCONNECTION;				
			}
			else
			{
				currentSite->MyStateMachineRunWhitReqCnxDcnx(EVT_UNSOLL_DCNX,pszSrc,(PVOID) psReqEquipment,usRid,ulLength,usPriority);
			}
		}
		break;		
	}
return(usErreur);
}

USHORT DevIOTrendInterface::DevIOReqHisto(PSZ pszSrc,USHORT usRid, ULONG ulLength, USHORT usPriority,
					   PDEVIO_SRV_HISTORICAL psReqHistorical)
{
	USHORT usErreur=DEVIO_OK;
	DevIOTrendSite^ currentSite;	
	if(strcmp((PSZ)psReqHistorical->sHistorical.aucDirFileEquipment,"Histoalarms")==0)
	{
		usErreur = DEVIO_NO_BD_REFRESH;
		HANDLE  hHistoricalHandle=NULL;
		DevIOStartHistoricalRecord(psReqHistorical, &hHistoricalHandle);
		//on envoi rien
		// fin des historiques.... 
		DevIOStopHistoricalRecord(hHistoricalHandle,DEVIO_NO_DATA);
	}
	else
	{
		currentSite  = foundIQConnected((PSZ)psReqHistorical->aucEquipmentAddress,
											(PSZ)psReqHistorical->aucEquipmentCallAddress,
											(PSZ)psReqHistorical->sHeader.aucChannelAddress);
		if(currentSite == nullptr)
		{
			AckRequestWithState((PVOID)psReqHistorical,DEVIO_RID_HISTORICAL,DEVIO_EQUIPMENT_DISCONNECTION);
			usErreur = DEVIO_EQUIPMENT_DISCONNECTION;
		}
		else
		{
			System::String ^AddHisto;
			AddHisto = gcnew String((PCHAR) psReqHistorical->sHistorical.aucDirFileEquipment);
			if(	AddHisto->Contains(L"P")&& (!sDevioTrendInfo.bOldHisto))
				currentSite->MyStateMachineRunWhitReqHisto(EVT_DEM_HISTO2,pszSrc,(PVOID)psReqHistorical,usRid,ulLength,usPriority);
			else
				currentSite->MyStateMachineRunWhitReqHisto(EVT_DEM_HISTO,pszSrc,(PVOID)psReqHistorical,usRid,ulLength,usPriority);
		}
	}
	return(usErreur);
}

USHORT DevIOTrendInterface::DevIOReqRealTime(PSZ pszSrc,USHORT usRid, ULONG ulLength, USHORT usPriority,
					   PVOID psReqRealTime)
{
	USHORT usErreur=DEVIO_OK;
	DevIOTrendSite^ currentSite = nullptr;
	PDEVIO_SRV_READWRITE psSrvReadWrite;
	PDEVIO_SRV_TIME		 psSrvTime;
	PDEVIO_SRV_FILE		 pReqFile;
	PDEVIO_SRV_EQUIPMENT_DISCOVERY pReqDisco;
	int iEvt = EVT_DEM_REQ;
	switch(usRid)
	{
		case DEVIO_RID_READ :
			psSrvReadWrite = (PDEVIO_SRV_READWRITE) psReqRealTime;
			currentSite  = foundIQConnected((PSZ)psSrvReadWrite->aucEquipmentAddress,
										(PSZ)psSrvReadWrite->aucEquipmentCallAddress,
										(PSZ)psSrvReadWrite->sHeader.aucChannelAddress);
			iEvt = EVT_DEM_REQ;
			break;
		case DEVIO_RID_WRITE :
			psSrvReadWrite = (PDEVIO_SRV_READWRITE) psReqRealTime;
			if( psSrvReadWrite->sHeader.usAcces == DEVIO_PERIODIC)
			{
				usErreur = DEVIO_NO_BD_REFRESH;
				AckRequestWithState((PVOID)psReqRealTime,usRid,usErreur);
				return(usErreur);
			}
			else
			{
				currentSite  = foundIQConnected((PSZ)psSrvReadWrite->aucEquipmentAddress,
										(PSZ)psSrvReadWrite->aucEquipmentCallAddress,
										(PSZ)psSrvReadWrite->sHeader.aucChannelAddress);
				iEvt = EVT_DEM_REQ;
			}
			break;
		case DEVIO_RID_READ_DAYTIME:
		case DEVIO_RID_WRITE_DAYTIME:
			psSrvTime = (PDEVIO_SRV_TIME) psReqRealTime;
			currentSite  = foundIQConnected((PSZ)psSrvTime->aucEquipmentAddress,
										(PSZ)psSrvTime->aucEquipmentCallAddress,
										(PSZ)psSrvTime->sHeader.aucChannelAddress);
			iEvt = EVT_DEM_REQ;
			break;
		case DEVIO_RID_FILE:
			pReqFile = (PDEVIO_SRV_FILE) psReqRealTime;
			currentSite  = foundIQConnected((PSZ)pReqFile->aucEquipmentAddress,
										(PSZ)pReqFile->aucEquipmentCallAddress,
										(PSZ)pReqFile->sHeader.aucChannelAddress);
			iEvt = EVT_PROG_START;
			break;
		case DEVIO_RID_DISCOVERY:
			pReqDisco = (PDEVIO_SRV_EQUIPMENT_DISCOVERY)psReqRealTime;

			currentSite  = foundIQConnected((PSZ)pReqDisco->aucEquipmentAddress,
										(PSZ)pReqDisco->aucEquipmentCallAddress,
										(PSZ)pReqDisco->sHeader.aucChannelAddress);
			iEvt = EVT_AUTO_DISCO_START;
			break;
	};
	if(currentSite == nullptr)
	{
		AckRequestWithState((PVOID)psReqRealTime,usRid,DEVIO_EQUIPMENT_DISCONNECTION);
		usErreur = DEVIO_EQUIPMENT_DISCONNECTION;
	}
	else
	{
		currentSite->MyStateMachineRunWhitReqRealTime(iEvt,pszSrc,(PVOID)psReqRealTime,usRid,ulLength,usPriority);
	}
	return(usErreur);
}

void DevIOTrendInterface::DevIOFermeLA(PDEVIO_TREND_ANC_TIMER psModem)
{
	short sdialer;
	sdialer = psModem->my_aOs;
	String ^ cnc = gcnew String((PSZ)psModem->aucCnc);
	DevIOScreenMsg(DEVIO_SCR_GREEN,"\nIE DevIOTrendInterface::DevIOTIMEOUT for 3xtend/EINC %s modem %d",cnc,sdialer);
	DevIO3xtend ^current3xtend = this->found3xtend(cnc);
	if(current3xtend != nullptr)
	{
		Trend::TccSuite::TccServer::tcAncPosition ^pos = gcnew Trend::TccSuite::TccServer::tcAncPosition(Trend::TccSuite::TccServer::tcAncPosition::LOCAL_LAN);
		current3xtend->my_tccancinformant->MeAsITccAncInformant->dropLinkOf((short %)sdialer,(Trend::TccSuite::TccServer::tcAncPosition %)pos);
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nIE DevIOTrendInterface::DevIOTIMEOUT dropLinkOf modem %d",sdialer);
	}
}

void DevIOTrendInterface::DevIOReplyRcvd(PDEVIO_SRV_CNX pInfoCnx)
{
	DevIOTrendSite^ currentSite;
	DevIOScreenMsg(DEVIO_SCR_GREEN,"\nIE DevIOTrendInterface::DevIOReplyRcvd");
	currentSite  = foundSite(	(PSZ)pInfoCnx->aucEquipmentCallAddress,
								(PSZ)pInfoCnx->sChannel.aucAddress	);
	if(currentSite != nullptr)
	{
		if(System::String::IsNullOrEmpty(currentSite->my_ReplyRcvd_protocolstring))
		{
			//pas de chance on connait meme pas la question
			// heureusement on synchronise QUESTION/REPONSE
			// cas ou on n'a pas la connection //ou pas de dialogue OK avec l'IQ
			if(	(currentSite->my_StateMachine->iCurrentState == ATT_REP_CNX)||
				(currentSite->my_StateMachine->iCurrentState == ATT_NEUTRE)	)
			{
				//C'est le test de connection
				if((currentSite->my_ReplyRcvd_aReason == Trend::TccSuite::TccServer::tcFailureReason::OK)&&(currentSite->my_ReplyRcvd_aMsgClass == Trend::TccSuite::TccServer::tcMsgClass::FF))
				{
					//je n'y crois pas à ce cas
					//Tous OK mais pas numéro de message == impossible
					currentSite->MyStateMachineRun(EVT_REP_CNX);
				}
				else
				{
					currentSite->MyStateMachineRun(EVT_REP_ERROR_CNX);
				}
			}
			else
			{
				if(currentSite->my_ReplyRcvd_aReason == Trend::TccSuite::TccServer::tcFailureReason::OK)
				{
					currentSite->MyStateMachineRun(EVT_REP_REQ);
				}
				else
				{
					currentSite->MyStateMachineRun(EVT_REP_ERROR_REQ);
				}
			}
		}
		else if( currentSite->my_ReplyRcvd_protocolstring->Contains(L"vCX")	)
		{
			//c'est la reponse au test de connection
			if((currentSite->my_ReplyRcvd_aReason == Trend::TccSuite::TccServer::tcFailureReason::OK)&&(currentSite->my_ReplyRcvd_aMsgClass == Trend::TccSuite::TccServer::tcMsgClass::FF))
			{
				//	on n'est bon et c'est bien une trame de reponse  
				if(currentSite->my_ReplyRcvd_Data->Contains(L"T(H="))
					currentSite->MyStateMachineRun(EVT_REP_CNX);
				else
					currentSite->MyStateMachineRun(EVT_REP_ERROR_CNX);
			}
			else
			{
				// ce n'est pas le bon type attendu
				currentSite->MyStateMachineRun(EVT_REP_ERROR_CNX);
			}

		}
		else //c'est une requete temps réel
		{	
			char aucCrc[20];
			sprintf((PSZ) aucCrc,"%02d",currentSite->usProtoStringCount);
			System::String ^ strTrendPseudoCrc = gcnew String((PSZ)aucCrc);
			if(currentSite->my_ReplyRcvd_protocolstring->Contains(strTrendPseudoCrc))
			{
				//on a le meme numéro que la demande en cour
				//on est bon?
				if(currentSite->my_ReplyRcvd_aReason == Trend::TccSuite::TccServer::tcFailureReason::OK)
				{
					//oui
					currentSite->MyStateMachineRun(EVT_REP_REQ);
				}
				else
				{
					//non
					currentSite->MyStateMachineRun(EVT_REP_ERROR_REQ);
				}
			}
		}
	}
}

void DevIOTrendInterface::DevIONewLogData(PDEVIO_SRV_CNX pInfoCnx)
{
	DevIOTrendSite^ currentSite;
	DevIOScreenMsg(DEVIO_SCR_GREEN,"\nIE DevIOTrendInterface::DevIONewLogData");
	currentSite  = foundSite( (PSZ)pInfoCnx->aucEquipmentCallAddress,
							(PSZ)pInfoCnx->sChannel.aucAddress	);
	if(currentSite != nullptr)
	{
		if(currentSite->my_NewLogData_aLogReceived)
			currentSite->MyStateMachineRun(EVT_REP_HISTO);
		else
			currentSite->MyStateMachineRun(EVT_REP_ERROR_HISTO);
	}
}
void DevIOTrendInterface::DevIOTimerLifeSite(PDEVIO_SRV_CNX pInfoCnx)
{
	DevIOTrendSite^ currentSite;
	DevIOScreenMsg(DEVIO_SCR_RED,"\nIE DevIOTrendInterface::DevIOTimerLifeSite");
	currentSite  = foundSite( (PSZ)pInfoCnx->aucEquipmentCallAddress,
							(PSZ)pInfoCnx->sChannel.aucAddress	);
	if(currentSite != nullptr)
	{
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nSITE(%s|%s)::Timer LIFE",currentSite->my_ChannelAddress,currentSite->my_CallAddress);
		currentSite->FreeTccRessource();
		currentSite->FreeAllRequests();
		{
			DevIOIETrendScopedLock lock(*(this->my_SitesMutex));
			ListSite.Remove(currentSite);
		}
		delete currentSite;
	}
}

void DevIOTrendInterface::main(int Argc, CHAR* Argv[])
{
USHORT usCmp =0 ;
USHORT usError=DEVIO_ERROR_OPEN;
UCHAR  pszSource[DEVIO_NAME_LAYER+1];	// émetteur de la requête
USHORT usRid;							// identifiant de la requête.
ULONG  ulLength;						// longueur de la requête
USHORT usPriority;						// priorité de la requête
ULONG  ulId	;							// Identifiant unique de la requete.	
PVOID  pRequest;						// pointeur sur les requêtes reçues.
	pDevIOTrendInterface = this;
	sDevioTrendInfo.bPH2ENGIE = FALSE;
	sDevioTrendInfo.bOldHisto = FALSE;
	sDevioTrendInfo.bOldRealTime = FALSE;
	sDevioTrendInfo.iAlarmPort = 2774; //par défaut c'est la port d'écoute TREND.
	sDevioTrendInfo.ulMCD = 0; //par défault pas de mise à l'heure.

	while(usCmp < Argc)
	{
		
		if(_stricmp(Argv[usCmp],"-SERVER")==0)
		{
			// les interfaces reçoivent en argument le nom du serveur
			// Ce nom doit être mémorisé.
			strcpy((PCHAR)sDevioTrendInfo.aucServerName,Argv[usCmp+1]);
			usCmp += 1 ;
		}
		if(_stricmp(Argv[usCmp],"-NAME")==0)
		{
			// les interfaces reçoivent en argument leur nom (spécifié dans la DB
			// en configuration par l'utilisateur).
			// Ce nom doit être mémorisé.
			strcpy((PCHAR)sDevioTrendInfo.aucInternalName,Argv[usCmp+1]);

			// il faut s'enregistre dans DEVIO.
			usError = DevIOOpen(sDevioTrendInfo.aucInternalName,sDevioTrendInfo.aucServerName);
			usCmp += 1 ;
		}
		if(_stricmp(Argv[usCmp],"-HANDLE")==0)
		{
			// les interfaces reçoivent en argument leur handle, pour information
			// Mémorisation facultative
			sDevioTrendInfo.hIEHandle = atoi(Argv[usCmp+1]);
			usCmp += 1 ;
		}
		if(_stricmp(Argv[usCmp],DEVIO_PREFIXE_LOG)==0)
		{
			// les interfaces reçoivent en argument leur indexe dans le type 
			// DEVIO_EQUIPMENT_INTERFACE. Pour information: mémorisation facultative
			sDevioTrendInfo.bLog = TRUE;
		}
		if(_stricmp(Argv[usCmp],"-OLDR")==0)
		{
			// les interfaces reçoivent en argument leur indexe dans le type 
			// DEVIO_EQUIPMENT_INTERFACE. Pour information: mémorisation facultative
			sDevioTrendInfo.bOldRealTime = TRUE;
		}
		if(_stricmp(Argv[usCmp],"-OLDH")==0)
		{
			// les interfaces reçoivent en argument leur indexe dans le type 
			// DEVIO_EQUIPMENT_INTERFACE. Pour information: mémorisation facultative
			sDevioTrendInfo.bOldHisto = TRUE;
		}
		if(_stricmp(Argv[usCmp],"-PH2ENGIE")==0)
		{
			// les interfaces reçoivent en argument leur indexe dans le type 
			// DEVIO_EQUIPMENT_INTERFACE. Pour information: mémorisation facultative
			sDevioTrendInfo.bPH2ENGIE = TRUE;
		}
		if(_stricmp(Argv[usCmp],"-AP")==0)
		{
			sDevioTrendInfo.iAlarmPort = atoi(Argv[usCmp+1]);
			usCmp += 1 ;
		}
		if(stricmp(Argv[usCmp],"-MCD")==0)
		{
			sDevioTrendInfo.ulMCD = atoi(Argv[usCmp+1]);
			usCmp += 1 ;
		}
			
	usCmp += 1 ;	
	}
	DevIOScreenMsg(DEVIO_SCR_GREEN,"\n %d TccExePriv Kill",G_usTccExePrivKill);
 	DevIOScreenMsg(DEVIO_SCR_WHITE,"\n <%s> - H(%lu) Server DevIO Connection %s \n",
							sDevioTrendInfo.aucInternalName,
							sDevioTrendInfo.hIEHandle,DevIOStatus2Text((e_DEVIO_Status) usError));
	if(!usError)
	{
		do{
			// on est déclaré dans le système DEVIO
			// on se place à l'écoute de demandes issues du serveur
			usError = DevIOReqWaitL((PSZ) sDevioTrendInfo.aucInternalName,
									(PSZ)pszSource,&usRid,&ulLength,&usPriority,&ulId,
									DEVIO_REQUEST_WAIT);
			if(usError == DEVIO_OK)
			{
				// on alloue la taille
				pRequest = DevIOMemAlloc((ULONG)ulLength);			
				if(pRequest)
				{
					// une requête reçue: on la lit
					usError = DevIOReqReceiveIdL((PSZ)sDevioTrendInfo.aucInternalName,
														(PSZ)pszSource,&usRid,pRequest,
														&ulLength,&usPriority,ulId);
				
					if(!usError)
					{
						// dump de la demande du serveur
						// on traite la demande.
						switch(usRid)
						{
						case DEVIO_RID_INIT_INTERFACE_EQUIPMENT :
							// initialisation de l'interface equipement
							DevIOScreenReq(DEVIO_REQUEST, usRid,pRequest);
							this->DevIOSetup(usRid,(PDEVIO_SRV_INIT_INTERFACE_EQ) pRequest);
							// l'initialisation est séquentielle : on émet le compte rendu
							DevIOReqSendL((PSZ)sDevioTrendInfo.aucServerName,usRid,pRequest,
											ulLength,usPriority);
							// dump de la réponse
							if(sDevioTrendInfo.bScreen)
								DevIOScreenReq(DEVIO_RESPONSE, usRid,pRequest);
							// à partir de la, on tient compte de la demande de trace ou non
							// on libère le service puisqu'il est acquitté
							DevIOMemFree((PCHAR)pRequest);
							bInit = true;
							break;
						case DEVIO_RID_OPEN_LOCAL_NETWORK :
							DevIOScreenMsg(DEVIO_SCR_BLACK,"\ninterface receive DEVIO_RID_OPEN_LOCAL_NETWORK");
							this->DevIOInitLocalNetWork((PDEVIO_3XTEND_CONNSTATE)pRequest);
							DevIOMemFree((PCHAR)pRequest);
							break;
						case DEVIO_RID_TIMERCALLBACK:
							DevIOScreenMsg(DEVIO_SCR_BLACK,"\ninterface receive DEVIO_RID_TIMERCALLBACK");
							this->DevIOFermeLA((PDEVIO_TREND_ANC_TIMER) pRequest );
							DevIOMemFree((PCHAR)pRequest);
							break;
						case DEVIO_RID_REPLYRCVD:
							DevIOScreenMsg(DEVIO_SCR_BLACK,"\ninterface receive DEVIO_RID_REPLYRCVD");
							this->DevIOReplyRcvd((PDEVIO_SRV_CNX) pRequest );
							DevIOMemFree((PCHAR)pRequest);
							break;
						case DEVIO_RID_NEWLOGDATA:
							DevIOScreenMsg(DEVIO_SCR_BLACK,"\ninterface receive DEVIO_RID_NEWLOGDATA");
							this->DevIONewLogData((PDEVIO_SRV_CNX) pRequest );
							DevIOMemFree((PCHAR)pRequest);
							break;
						case DEVIO_RID_TIMERLIFE:
							DevIOScreenMsg(DEVIO_SCR_BLACK,"\ninterface receive DEVIO_RID_TIMERLIFE");
							this->DevIOTimerLifeSite((PDEVIO_SRV_CNX) pRequest );
							DevIOMemFree((PCHAR)pRequest);
							break;
						case DEVIO_RID_EQUIPMENT:	// commande de connexion logique équipement
							// On émet le compte rendu en retournant la requête complète							
							// les connexion et déconnexions sont "synchrones"
							// dump de la réponse
							DevIOScreenReq(DEVIO_REQUEST, usRid,pRequest);
							{
								
								USHORT uErreur = this->DevIOReqEquipment((PSZ)pszSource,usRid,ulLength,usPriority,(PDEVIO_SRV_IOCTRL_EQUIPMENT)pRequest);
								if(  uErreur != DEVIO_OK)
								{
									if(uErreur == DEVIO_DROPPED)
									{
										if(sDevioTrendInfo.bScreen)
											DevIOScreenReq(DEVIO_DROPPED, usRid,pRequest);
									}
									else
									{
										//erreur!
										DevIOReqSendL((PSZ)sDevioTrendInfo.aucServerName,usRid,pRequest,
													ulLength,usPriority);
										// dump de la réponse
										if(sDevioTrendInfo.bScreen)
											DevIOScreenReq(DEVIO_RESPONSE, usRid,pRequest);	
									}
									DevIOMemFree((PCHAR)pRequest);
								}
							}
							break;
						case DEVIO_RID_READ :
						case DEVIO_RID_WRITE :
						case DEVIO_RID_READ_DAYTIME:
						case DEVIO_RID_WRITE_DAYTIME:
						case DEVIO_RID_FILE:
							DevIOScreenReq(DEVIO_REQUEST, usRid,pRequest);
							if( this->DevIOReqRealTime((PSZ)pszSource,usRid,ulLength,usPriority,(PDEVIO_SRV_IOCTRL_EQUIPMENT)pRequest) != DEVIO_OK)
							{
								//erreur!
								DevIOReqSendL((PSZ)sDevioTrendInfo.aucServerName,usRid,pRequest,
											ulLength,usPriority);
								// dump de la réponse
								if(sDevioTrendInfo.bScreen)
									DevIOScreenReq(DEVIO_RESPONSE, usRid,pRequest);
								DevIOMemFree((PCHAR)pRequest);
							}
							break;
						case DEVIO_RID_HISTORICAL:
							DevIOScreenReq(DEVIO_REQUEST, usRid,pRequest);
							if( this->DevIOReqHisto((PSZ)pszSource,usRid,ulLength,usPriority,(PDEVIO_SRV_HISTORICAL)pRequest) != DEVIO_OK)
							{
								//erreur!
								DevIOReqSendL((PSZ)sDevioTrendInfo.aucServerName,usRid,pRequest,
											ulLength,usPriority);
								// dump de la réponse
								if(sDevioTrendInfo.bScreen)
									DevIOScreenReq(DEVIO_RESPONSE, usRid,pRequest);
								DevIOMemFree((PCHAR)pRequest);
							}
							break ;
						case DEVIO_RID_DISCOVERY:
							DevIOScreenReq(DEVIO_REQUEST, usRid,pRequest);
							if( this->DevIOReqRealTime((PSZ)pszSource,usRid,ulLength,usPriority,(PDEVIO_SRV_IOCTRL_EQUIPMENT)pRequest) != DEVIO_OK)
							{
								//erreur!
								DevIOReqSendL((PSZ)sDevioTrendInfo.aucServerName,usRid,pRequest,
											ulLength,usPriority);
								// dump de la réponse
								if(sDevioTrendInfo.bScreen)
									DevIOScreenReq(DEVIO_RESPONSE, usRid,pRequest);
								DevIOMemFree((PCHAR)pRequest);
							}
							break;
						case DEVIO_RID_INCOMING_CALL_DESTINATION:
							//vient de IC virtual
							DevIOScreenMsg(DEVIO_SCR_GREEN,"\nReceive DEVIO_RID_INCOMING_CALL_DESTINATION");
							this->DevIOReqReInitAChannel((PSZ)pszSource,usRid,ulLength,usPriority,(PDEVIO_SRV_INCOMING_CALL_DESTINATION)pRequest);
							DevIOReqSendL((PSZ)pszSource,usRid,pRequest,
											ulLength,usPriority);
							DevIOMemFree((PCHAR)pRequest);
							break;
						case DEVIO_RID_INIT_INTERFACE_CHANNEL:
							//vient de IC virtual
							DevIOScreenMsg(DEVIO_SCR_GREEN,"\nReceive DEVIO_RID_INIT_INTERFACE_CHANNEL");
							this->DevIOReqInitAChannel((PSZ)pszSource,usRid,ulLength,usPriority,(PDEVIO_SRV_INIT_INTERFACE_CHANNEL)pRequest);
							break ;
						case DEVIO_RID_CONNECTION :
							if(sDevioTrendInfo.bScreen)
									DevIOScreenMsg(DEVIO_SCR_GREEN,"\nReceive DEVIO_RID_CONNECTION");
							if( this->DevIOReqCNX((PSZ)pszSource,usRid,ulLength,usPriority,(PDEVIO_SRV_CNX)pRequest) != DEVIO_OK)
							{
								//erreur!
								DevIOReqSendL((PSZ)pszSource,usRid,pRequest,
											ulLength,usPriority);
								// dump de la réponse
								if(sDevioTrendInfo.bScreen)
									DevIOScreenMsg(DEVIO_SCR_RED,"\nsend error DEVIO_RID_CONNECTION");
									//DevIOScreenReq(DEVIO_RESPONSE, usRid,pRequest);
								DevIOMemFree((PCHAR)pRequest);
							}
							//vient de IC virtual
							break ;
						case DEVIO_RID_DISCONNECTION :
							if(sDevioTrendInfo.bScreen)
								DevIOScreenMsg(DEVIO_SCR_GREEN,"\nReceive DEVIO_RID_DISCONNECTION");
							this->DevIOReqDCNX((PSZ)pszSource,usRid,ulLength,usPriority,(PDEVIO_SRV_CNX)pRequest); 								
							DevIOReqSendL((PSZ)pszSource,usRid,pRequest,
											ulLength,usPriority);
							// dump de la réponse			
							DevIOMemFree((PCHAR)pRequest);			
							//vient de IC virtual
							break ;
						case DEVIO_RID_UNSOLLICITED_DISCONNECTION :
							if(sDevioTrendInfo.bScreen)
								DevIOScreenMsg(DEVIO_SCR_GREEN,"\nReceive DEVIO_RID_UNSOLLICITED_DISCONNECTION");

							this->DevIOReqDCNX((PSZ)pszSource,usRid,ulLength,usPriority,(PDEVIO_SRV_CNX)pRequest); 
							
								
							DevIOReqSendL((PSZ)pszSource,usRid,pRequest,
											ulLength,usPriority);
							// dump de la réponse
						
							DevIOMemFree((PCHAR)pRequest);
							
							//vient de IC virtual
							break ;
						case DEVIO_RID_STOP :
							DevIOScreenReq(DEVIO_REQUEST, usRid,pRequest);
							// arret de l'interface
							usError = DEVIO_WAIT_INIT; 
							
							G_bStop = true;
							/*if(my_ptrAlarmReceivedEvent != nullptr)
							{
								my_TpoAlarmRichListener->AlarmReceivedEvent::remove(my_ptrAlarmReceivedEvent);
								delete my_ptrAlarmReceivedEvent;
							}*/
							my_TpoAlarmRichListener->Close();
							my_TccConnection->Close();
							// dump de la réponse
							if(sDevioTrendInfo.bScreen)
								DevIOScreenReq(DEVIO_RESPONSE, usRid,pRequest);
							
							DevIOReqSendL((PSZ) sDevioTrendInfo.aucServerName,usRid,pRequest,
											ulLength,usPriority);
							// on libère le service puisqu'il est acquitté
							DevIOMemFree((PCHAR)pRequest);
							// le temps de lire à l'écran !!
							Sleep(2000);
							break;
						default :
							// la demande est inconnue : on signale l'erreur dans le statut
							break;
						}
					}
				}
			}
		}while((usError == DEVIO_OK) || (usError == DEVIO_NO_DATA));
	}
};

DevIOTrendInterface::DevIOTrendInterface( void)
{
	bInit = false;
	my_TpoAlarmRichListener = nullptr;
	my_ptrAlarmReceivedEvent = nullptr;
	my_TccConnection = nullptr;
	my_TccConnection = gcnew Trend::TccSuite::TccServer::TCCConnection();
	my_pszChannelTCPIPInterfaceName =(PSZ) new UCHAR[DEVIO_NAME_LAYER+1];
	my_pszChannelTCPIPAddress =(PSZ) new UCHAR[DEVIO_LEN_ADDRESS+1];
	sprintf(my_pszChannelTCPIPInterfaceName,"");
	sprintf(my_pszChannelTCPIPAddress,"");
		bIHDC = false;
	my_SitesMutex = new DevIOIETrendMutex();
}

typedef struct _TASK_LIST
{
	DWORD	dwProcessId; // le PID (ID du processus)
	CHAR	achProcessName[MAX_PATH + 1]; // Nom du processus
} S_TASK_LIST, *PS_TASK_LIST;

USHORT DevioGetTaskList (PS_TASK_LIST tlist)
{
HANDLE			hProcessSnapPE;
MODULEENTRY32	me32 = {sizeof(me32)}; // structure pour les modules
PROCESSENTRY32	pe32 = {sizeof(pe32)}; // et pour les process
USHORT			usTaskCount = 0;
	hProcessSnapPE = CreateToolhelp32Snapshot (TH32CS_SNAPPROCESS, 0); // pour avoir accès au processus
	if (hProcessSnapPE != INVALID_HANDLE_VALUE)
	{
		if (Process32First (hProcessSnapPE, &pe32))
		{
			do
			{
				if (pe32.th32ProcessID) 
				{
					tlist[usTaskCount].dwProcessId = pe32.th32ProcessID; // copie le PID
					strcpy ((PSZ) tlist[usTaskCount].achProcessName, (PSZ) pe32.szExeFile); // le nom
					
					usTaskCount++;
				}
				// Execute ce traitement pour chaque processus tant qu'il est inférieur à MAX_TASKS et tant qu'il peut passer au suivant
			} while (usTaskCount < PROC_MAX && Process32Next(hProcessSnapPE, &pe32));
		}
		CloseHandle (hProcessSnapPE);
	}
return (usTaskCount); // retourne le nombre de processus
}
VOID DevioProcExtKill (PSZ pszProcExt, USHORT usTaskCount, PS_TASK_LIST psTaskList)
{
USHORT	usIndex;
PCHAR	pchToken;
CHAR	achSep[] = "|";
HANDLE	hProcess = NULL;
DWORD	dwError;
	if (strlen(pszProcExt))
	{
	   pchToken = strtok (pszProcExt, achSep);
	   while (pchToken != NULL)
	   {
			for (usIndex = 0; usIndex < usTaskCount; usIndex++)
			{
				if (!_stricmp (psTaskList[usIndex].achProcessName, pchToken))
				{
    				hProcess = OpenProcess (PROCESS_QUERY_INFORMATION | PROCESS_TERMINATE | SYNCHRONIZE,
    										FALSE,
    										psTaskList[usIndex].dwProcessId);
    				if (hProcess != NULL)
					{
						if (TerminateProcess (hProcess, 0))
						{
							// attente de la fin du massacre
							WaitForSingleObject (hProcess, INFINITE);
							// quel que soit le denouement, la suite doit etre executee
							// le process externe vient d'etre tue
							psTaskList[usIndex].achProcessName[0] = '\0';
							psTaskList[usIndex].dwProcessId = 0;
							G_usTccExePrivKill++;
						}
						else
						{
							dwError = GetLastError ();
						}
						hProcess = NULL;
					}
				}
			}
			pchToken = strtok (NULL, achSep);
		}
	}
}

void main(int argc, CHAR* argv[])
{
	USHORT	usTaskCount;
	S_TASK_LIST sTaskList[PROC_MAX]; // contient toutes les tâches
	usTaskCount = DevioGetTaskList (sTaskList);
	if(usTaskCount)
		DevioProcExtKill("TccExePriv.exe",usTaskCount,sTaskList);

	DevIOScreenSet(TRUE); // à l'init on force l'affichage mode DEBUG...
	DevIOScreenMsg(DEVIO_SCR_GREEN,"(c) TECHNILOG  DevioIETrend %s",pszVersion);
	TCCTracer ^_tracer;
	_tracer = gcnew TCCTracer();
	LevelTCCTracer::LevelTCCTracer ^LevelTCCTracer = gcnew LevelTCCTracer::LevelTCCTracer();
	USHORT usCmp = 0;
	while(usCmp < argc)
	{
		if(stricmp(argv[usCmp],"-TCCLOG")==0)
		{
			LevelTCCTracer->SetVerboseTracer(_tracer);
			break;
		}
		usCmp += 1 ;
	}

	DevIOTrendInterface ^myInterf= gcnew DevIOTrendInterface();
	try{	
		myInterf->main( argc, argv);	
		delete myInterf;
	}
	catch(Exception^ e)
	{	
		DevIOScreenMsg(DEVIO_SCR_RED,"\nMAIN BIG Exception");
		DevIOScreenMsg(DEVIO_SCR_RED,"\nMAIN Exception msg:%s",e->ToString());
		//Si ce n'est pas la TCC qui a plantée, 
		//On kill la TCC pour arreter des Thread TCC suceptible d'empecher l'arret de IE TREND
		usTaskCount = DevioGetTaskList (sTaskList);
		if(usTaskCount)
			DevioProcExtKill("TccExePriv.exe",usTaskCount,sTaskList);
	}
	
}

