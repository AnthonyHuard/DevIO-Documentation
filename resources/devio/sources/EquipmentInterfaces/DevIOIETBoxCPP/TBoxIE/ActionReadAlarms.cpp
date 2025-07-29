//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251)
#endif

#include "TBoxIE/EventEndFunction.h"
#include "TBoxIE/EventAlerts.h"
#include "TBoxIE/ActionReadAlarms.h"
#include "TBoxIE/Equipment.h"
#include "TBoxIE/interface.h"
#include "TBoxIE/Error.h"

#include "DevIOKitTime.h"
#include "DevIOKitTrace.h"




bool operator<(const _DEVIO_HISTO_RECORD &lhs,const _DEVIO_HISTO_RECORD &rhs)
{
	if(lhs.sTime.ulTimeT<rhs.sTime.ulTimeT)return true;
	if(lhs.sTime.ulTimeT>rhs.sTime.ulTimeT)return false;

	if(lhs.sTime.usMs<rhs.sTime.usMs)return true;
	if(lhs.sTime.usMs>rhs.sTime.usMs)return false;	

	int compare = strcmp((PSZ)lhs.aucDataAddress,(PSZ)rhs.aucDataAddress);
	if ( compare < 0 ) return true;
	if ( compare > 0 ) return false;


	if(lhs.sValue.b < rhs.sValue.b )return true;
			
	return false;
}



namespace DevIO { namespace TBoxIE {

extern const char * TypeOfRtuToText(int aTypeOfRtu);

ActionReadAlarms::ActionReadAlarms(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> AlarmsRequest)
	: Action( equipment )
	, m_AlarmsRequest( AlarmsRequest )
	, m_AlarmsHandle( 0 )
	, m_lastRecordTimeOk( false )
	, m_AlertIndex(TCOMM_FIRSTALERT)
{
	m_lastRecordTime.ulTimeT = 0;
}
ActionReadAlarms::~ActionReadAlarms()
{
	m_TBoxEventRecords.clear();
	m_iAckVals.clear();
}

std::string ActionReadAlarms::traceName() const
{
	return "reading Alarms";
}

void ActionReadAlarms::clean()
{
	m_TCommReadMultipleAlertsThread.wait();
	m_TCommWriteAbsoluteThread.wait();
	m_TCommDownLoadAlertsThread.wait();
	Action::clean();
	setState( m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION );
}

Action::Result ActionReadAlarms::start()
{
	//recherche ou création du alternate channel
	FileAlternateChannelId AlternateChannelId(	m_AlarmsRequest->sHeader.aucChannelInterface,
												m_AlarmsRequest->sHeader.aucChannelAddress,
												m_AlarmsRequest->aucEquipmentCallAddress);	
	FileAlternateChannelAutoErasePtr AltChannel = Interface::global().AlternateChannels.find(AlternateChannelId);
	if(!AltChannel)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionReadData not found alternateChannel for:[%s]")%AlternateChannelId;
		setState( DEVIO_SYSTEM_ERROR );
		return Failed;
	}
	if( !AltChannel->IsConnect())
		m_equipment.setConnected(false);
	if ( !checkEquipmentConnected() )
	{
		setState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	hFileInUse = AltChannel->m_hFile;

	m_Ackstate = e_Nothing;
	ULONG ulRegister;
	ULONG ulVal;
	if(Interface::global().parameters[ Interface::ParamIeAckByAla_On ]
		.in( m_equipment.equipmentParameters().c_str() )
		.getValue( ulRegister))
	{
		m_iAckType = TCOMM_IO_DIGITAL;
		m_iAckRegister = (int) ulRegister;
		m_Ackstate = e_Global;
		m_iAckVals.insert(FALSE);
	}
	else if(Interface::global().parameters[ Interface::ParamIeAckByAlaCur ]
		.in( m_equipment.equipmentParameters().c_str() )
		.getValue( ulRegister))
	{
		m_iAckType = TCOMM_IO_ANALOG16;
		m_iAckRegister = (int) ulRegister;
		m_Ackstate = e_Current;
	}
	else if((Interface::global().parameters[ Interface::ParamIeAckByAlaRec ]
		.in( m_equipment.equipmentParameters().c_str() )
		.getValue( ulRegister)) && 
		(Interface::global().parameters[ Interface::ParamIeAckDestNumber ]
		.in( m_equipment.equipmentParameters().c_str() )
		.getValue( ulVal))	)
	{
		m_iAckType = TCOMM_IO_ANALOG16;
		m_iAckRegister = (int) ulRegister;
		m_iAckVals.insert((int) ulVal);
		m_Ackstate = e_Dest;
	}

	if(m_equipment.TboxINFO.nType == TCOMMDEV_TBOX)
	{
		m_TCommReadMultipleAlertsThread.start(this, &ActionReadAlarms::processingTCommReadMultipleAlerts);
		return StillActive;
	}

		
	m_TCommDownLoadAlertsThread.start(this, &ActionReadAlarms::processingTCommDownLoadAlerts);
	
	return StillActive;
}
Action::Result ActionReadAlarms::processEvent(const EventTCommReadMultipleAlerts & event)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN,"\nActionReadAlarms::processEvent even EventTCommReadMultipleAlerts for[%s]")% m_equipment.id;
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN,"\nRead %d records\n")% event.cRecords;
	int index;
	for(index = 0;index < event.cRecords;index++)
	{	
		GetDevioHistoRecord(event.pTBoxAlert[index]);			
	}

	if(!event.bRet)
	{
		setState( Interface::global().ErrorTCommToDevIO(event.ErrorCode) );
		return Failed;
	}

	if((m_Ackstate == e_Nothing)||(event.cRecords == 0))
	{	
		setState( DEVIO_OK );
		return Completed;
	}
	else if(m_iAckVals.empty())
	{		
		setState( DEVIO_OK );
		return Completed;
	}
	else 
	{
		std::set <int>::iterator AckVal_Iter;

		AckVal_Iter = m_iAckVals.end();
		--AckVal_Iter;
		m_iAckVal = *AckVal_Iter;
		m_iAckVals.erase(AckVal_Iter);
		m_TCommWriteAbsoluteThread.start(this, &ActionReadAlarms::processingTCommWriteAbsolute); 
		return StillActive;
	}

}

Action::Result ActionReadAlarms::processEvent(const EventTCommDownloadAlerts & event)
{

	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN,"\nActionReadAlarms::processEvent even EventTCommDownloadAlerts for[%s]")% m_equipment.id;
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN,"\nRead %d records\n")% event.cRecords;
	int index;
	for(index = 0;index < event.cRecords;index++)
	{	
		GetDevioHistoRecord(event.pTBoxEventBuffer[index]);			
	}

	if(!event.bRet)
	{
		setState( Interface::global().ErrorTCommToDevIO(event.ErrorCode) );
		return Failed;
	}

	if((m_Ackstate == e_Nothing)||(event.cRecords == 0))
	{	
		setState( DEVIO_OK );
		return Completed;
	}
	else if(m_iAckVals.empty())
	{		
		setState( DEVIO_OK );
		return Completed;
	}
	else 
	{
		std::set <int>::iterator AckVal_Iter;

		AckVal_Iter = m_iAckVals.end();
		--AckVal_Iter;
		m_iAckVal = *AckVal_Iter;
		m_iAckVals.erase(AckVal_Iter);
		m_TCommWriteAbsoluteThread.start(this, &ActionReadAlarms::processingTCommWriteAbsolute); 
		return StillActive;
	}
}
Action::Result ActionReadAlarms::processEvent(const EventEndFunction & event)
{

	if(!event.bRet)
	{
		setState( Interface::global().ErrorTCommToDevIO(event.ErrorCode) );
		return Failed;
	}
	else
	{
		if(m_iAckVals.empty())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionReadAlarms::processEvent=> ACK OK for[%s]") % m_equipment.id;
			setState( DEVIO_OK );
			return Completed;
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionReadAlarms::processEvent=> ACK IN PROGRESS for[%s]") % m_equipment.id;
			std::set <int>::iterator AckVal_Iter;
			AckVal_Iter = m_iAckVals.end();
			--AckVal_Iter;
			m_iAckVal = *AckVal_Iter;
			m_iAckVals.erase(AckVal_Iter);
			m_TCommWriteAbsoluteThread.start(this, &ActionReadAlarms::processingTCommWriteAbsolute); 
			return StillActive;
		}
	}

}
int ActionReadAlarms::GetIndexInCtx()
{
	int iReturn = TCOMM_FIRSTALERT;
	std::string s(m_AlarmsRequest->sHistorical.achIEContext);
	std::istringstream iss(s);
	if( !(iss >> iReturn)) 
		iReturn = TCOMM_FIRSTALERT;

	return iReturn;
}
DWORD ActionReadAlarms::processingTCommReadMultipleAlerts(LPVOID unused)
{

	PTBOXALERT pData = NULL;
	int cRecords=0;
	BOOL bRet=FALSE;
	ULONG ulErrorCode=0;
	try{
		 bRet = TCommReadMultipleAlerts(hFileInUse,
						 m_equipment.TboxINFO.nType,
						 m_equipment.nStation,
						 (GetIndexInCtx()+1)%256,
						 TCOMM_LASTALERT,
						 &pData,&cRecords, 
						 m_equipment.bPSTN);
		if(!bRet)
		{
			ulErrorCode = GetLastError();
			throw ErrorTComm( ulErrorCode, "for TCommDownloadalerts CTX[%s]" )% m_equipment.id;
		}
	}
	catch ( Error & e )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n%s") % e;
	}
	Interface::global().eventManager.pushEvent(
		new EventTCommReadMultipleAlerts( m_equipment.id, bRet,ulErrorCode,cRecords,pData,0)
		);
	DevIO::kit::ScreenMsg(DEVIO_SCR_WHITE, "\n pushEvent EventTCommReadMultipleAlerts");
	if(cRecords)
		TCommFree(pData);

	return 0;
}

DWORD ActionReadAlarms::processingTCommDownLoadAlerts(LPVOID unused)
{

	PTCOMMEVENTRECORD pData;
	int cRecords=0;
	BOOL bRet=FALSE;
	ULONG ulErrorCode=0;
	try{
		 bRet = TCommDownloadAlerts(hFileInUse,
						 m_equipment.TboxINFO.nType,
						 m_equipment.nStation,
						 0,
						 0,
						 NULL,
						 NULL,
						 NULL,
						 NULL,
						 &pData,&cRecords, 
						 m_equipment.bPSTN);
		if(!bRet)
		{
			ulErrorCode = GetLastError();
			throw ErrorTComm( ulErrorCode, "for TCommDownloadalerts CTX[%s]" )% m_equipment.id;
		}
	}
	catch ( Error & e )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n%s") % e;
	}
	Interface::global().eventManager.pushEvent(
		new EventTCommDownloadAlerts( m_equipment.id, bRet,ulErrorCode,cRecords,pData,0)
		); 
	DevIO::kit::ScreenMsg(DEVIO_SCR_WHITE, "\n pushEvent EventTCommDownloadAlerts");
	if(cRecords)
		TCommFree(pData);

	return 0;
}
DWORD ActionReadAlarms::processingTCommWriteAbsolute(LPVOID unused)
{

	BOOL bRet=FALSE;
	ULONG ulErrorCode=0;
	try{
		bRet = TCommWriteAbsolute(hFileInUse,
							m_equipment.nStation,
							m_iAckType,
							m_iAckRegister,
							1,
							&m_iAckVal,
							m_equipment.bPSTN);
		if(!bRet)
		{
			ulErrorCode = GetLastError();
			throw ErrorTComm( ulErrorCode, "for TCommWriteAbsolute CTX[%s]" )% m_equipment.id;
		}
	}
	catch ( Error & e )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n%s") % e;
	}
	Interface::global().eventManager.pushEvent(
		new EventEndFunction( m_equipment.id, bRet, ulErrorCode )
		);
	DevIO::kit::ScreenMsg(DEVIO_SCR_WHITE, "\n pushEvent EventEndFunction");
	return 0;
}

void ActionReadAlarms::GetDevioHistoRecord(TBOXALERT TBoxEvent)
{
	USHORT usIndex;
	BOOL bFoundInRequest=FALSE;


	SetLastIndex(TBoxEvent.nIndex);

	if(m_Ackstate == e_Current) //Acquittement unitaire selon le cas
	{
		//on stocke l'Id de l'alarme
		m_iAckVals.insert((int) TBoxEvent.nIndex);
		
	}

	for(usIndex = 0;usIndex < m_AlarmsRequest->usNumberOfData; usIndex++)
	{
		std::string str((PCHAR) m_AlarmsRequest->sObject[usIndex].aucAddress);
		size_t p = str.rfind( "[" );
		if( p != std::string::npos)
		{
			str.erase( 0, p + 1 );
			if( str.length() )
			{
				str.erase( str.length() - 1 );
			}
		}
		std::string strMsg((PSZ)TBoxEvent.szMessage);
		if(strMsg.find(str)!= std::string::npos)
		{
			bFoundInRequest = TRUE;
			break;
		}		

	}
	if(bFoundInRequest)
	{

		std::string str((PCHAR) m_AlarmsRequest->sObject[usIndex].aucAddress);
		std::string str2((PCHAR) m_AlarmsRequest->sObject[usIndex].aucAddress);

		size_t p2 = str2.find( "[" );
		if(p2 != std::string::npos)
		{
			str2.erase( 0, p2 + 1 );
			str2.erase(str2.find("]"));
		}

		size_t p = str.rfind( "[" );
		if( p != std::string::npos)
		{
			str.erase( 0, p + 1 );
			if( str.length() )
			{
				str.erase( str.length() - 1 );
			}
		}
		_DEVIO_HISTO_RECORD DevioHistoRecord;
		memset(&DevioHistoRecord,0,sizeof(_DEVIO_HISTO_RECORD));
		if(str.size())
			str.copy((PCHAR) DevioHistoRecord.aucDataAddress, min(DEVIO_LEN_ADDRESS+1, str.size()));
		if(str2.size())
			str2.copy((PCHAR) DevioHistoRecord.aucBlocAddress,min(DEVIO_LEN_ADDRESS+1, str2.size()) );
		DevioHistoRecord.usObjectType = m_AlarmsRequest->sObject[usIndex].usType;
		DevioHistoRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
		DevioHistoRecord.sValue.b = TRUE;
		DevioHistoRecord.sTime.ulTimeT = TBoxEvent.dwTimeStamp;
		DevioHistoRecord.sTime.usMs = 0;
	}


	
}

void ActionReadAlarms::GetDevioHistoRecord(TCOMMEVENTRECORD TBoxEvent)
{
	USHORT usIndex;
	BOOL bFoundInRequest=FALSE;

	DWORD dwTimeCtx;
	getTimeStampInCtx(&dwTimeCtx); //on lit le contexte de l'historique (date/heure) 

	if(m_Ackstate == e_Current) //Acquittement unitaire selon le cas
	{
		bool bAckThat = false;
		if(!TBoxEvent.bStartAutoAcked) //debut NON auto-acquitté
		{
			if(!TBoxEvent.bStartAcked) //debut NON acquittée 
			{
				bAckThat = true;	
			}
		}
		if((!TBoxEvent.bActive)&&(!TBoxEvent.bEndAutoAcked)) //plus active et fin NON auto-acquitté
		{
			if(TBoxEvent.bEndAcked == false) // fin non acquitté
			{
				bAckThat = true;
			}
		}
		if(bAckThat)
		{
			//on stocke l'Id de l'alarme
			m_iAckVals.insert((int) TBoxEvent.wId);
		}
	}

	if(TBoxEvent.bActive)
	{
		if(SetLastTimeStamp(TBoxEvent.dwStartTime))
			m_lastRecordTimeOk=true;
	}
	else
	{
		if(SetLastTimeStamp(TBoxEvent.dwEndTime))
			m_lastRecordTimeOk=true;
	}

	for(usIndex = 0;usIndex < m_AlarmsRequest->usNumberOfData; usIndex++)
	{
		
		std::string str((PCHAR) m_AlarmsRequest->sObject[usIndex].aucAddress);
		size_t p = str.rfind( "[" );
		if( p != std::string::npos)
		{
			str.erase( 0, p + 1 );
			if( str.length() )
			{
				str.erase( str.length() - 1 );
			}
		}
		if(TBoxEvent.nType == TCOMMEVENT_TYPE_POWER_UP)
		{
			if(str.find(Interface::global().parameters[ Interface::ParamAlertPowerUp ].key)!= std::string::npos)
			{
				bFoundInRequest = TRUE;
				break;
			}
		}
		else if(TBoxEvent.nType == TCOMMEVENT_TYPE_RESET)
		{
			if(str.find(Interface::global().parameters[ Interface::ParamAlertReset ].key)!= std::string::npos)
			{
				bFoundInRequest = TRUE;
				break;
			}
		}
		else if(TBoxEvent.nType == TCOMMEVENT_TYPE_POWERFAIL)
		{
			if(str.find(Interface::global().parameters[ Interface::ParamAlertPowerFail ].key)!= std::string::npos)
			{
				bFoundInRequest = TRUE;
				break;
			}
		}
		else if(TBoxEvent.nType == TCOMMEVENT_TYPE_BATTERY_FAIL)
		{
			if(str.find(Interface::global().parameters[ Interface::ParamAlertBatteryFail ].key)!= std::string::npos)
			{
				bFoundInRequest = TRUE;
				break;
			}
		}	
		else if(TBoxEvent.nType == TCOMMEVENT_TYPE_LADDER_ALARM)
		{
			if(str.find(Interface::global().parameters[ Interface::ParamAlertLadderAlarm ].key)!= std::string::npos)
			{
				bFoundInRequest = TRUE;
				break;
			}
		}
		else if(TBoxEvent.nType == TCOMMEVENT_TYPE_DEBUG)
		{
			if(str.find(Interface::global().parameters[ Interface::ParamAlertDebug ].key)!= std::string::npos)
			{
				bFoundInRequest = TRUE;
				break;
			}
		}
		else if(TBoxEvent.nType == TCOMMEVENT_TYPE_LOGON)
		{
			if(str.find(Interface::global().parameters[ Interface::ParamAlertLogon ].key)!= std::string::npos)
			{
				bFoundInRequest = TRUE;
				break;
			}
		}
		else if(TBoxEvent.nType == TCOMMEVENT_TYPE_LOGOFF)
		{
			if(str.find(Interface::global().parameters[ Interface::ParamAlertLogoff ].key)!= std::string::npos)
			{
				bFoundInRequest = TRUE;
				break;
			}
		}	
		else if(TBoxEvent.nType == TCOMMEVENT_TYPE_NEW_PROGRAM)
		{
			if(str.find(Interface::global().parameters[ Interface::ParamAlertNewProgram ].key)!= std::string::npos)
			{
				bFoundInRequest = TRUE;
				break;
			}
		}
		else if(TBoxEvent.nType == TCOMMEVENT_TYPE_AI_POWER_FAILURE)
		{
			if(str.find(Interface::global().parameters[ Interface::ParamAlertAIPowerFailure ].key)!= std::string::npos)
			{
				bFoundInRequest = TRUE;
				break;
			}
		}
		else if(TBoxEvent.nType == TCOMMEVENT_TYPE_BLACKLIST_NUMBER)
		{
			if(str.find(Interface::global().parameters[ Interface::ParamAlertBlacklistNumber ].key)!= std::string::npos)
			{
				bFoundInRequest = TRUE;
				break;
			}
		}
		else if(TBoxEvent.nType == TCOMMEVENT_TYPE_ALARM)
		{
			std::string strMsg((PSZ)TBoxEvent.szMessage);
			if(strMsg.find(str)!= std::string::npos)
			{
				bFoundInRequest = TRUE;
				break;
			}		
		}
		
	}
	if(bFoundInRequest)
	{

		std::string str((PCHAR) m_AlarmsRequest->sObject[usIndex].aucAddress);
		std::string str2((PCHAR) m_AlarmsRequest->sObject[usIndex].aucAddress);

		size_t p2 = str2.find( "[" );
		if(p2 != std::string::npos)
		{
			str2.erase( 0, p2 + 1 );
			str2.erase(str2.find("]"));
		}

		size_t p = str.rfind( "[" );
		if( p != std::string::npos)
		{
			str.erase( 0, p + 1 );
			if( str.length() )
			{
				str.erase( str.length() - 1 );
			}
		}
		_DEVIO_HISTO_RECORD DevioHistoRecord;
		memset(&DevioHistoRecord,0,sizeof(_DEVIO_HISTO_RECORD));
		if(str.size())
			str.copy((PCHAR) DevioHistoRecord.aucDataAddress, min(DEVIO_LEN_ADDRESS+1, str.size()));
		if(str2.size())
			str2.copy((PCHAR) DevioHistoRecord.aucBlocAddress,min(DEVIO_LEN_ADDRESS+1, str2.size()) );
		DevioHistoRecord.usObjectType = m_AlarmsRequest->sObject[usIndex].usType;
		DevioHistoRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
		if(TBoxEvent.nType != TCOMMEVENT_TYPE_ALARM)
		{
			if( TBoxEvent.dwStartTime > dwTimeCtx )
			{
				DevioHistoRecord.sValue.b = TRUE;
				DevioHistoRecord.sTime.ulTimeT = TBoxEvent.dwStartTime;
				DevioHistoRecord.sTime.usMs = TBoxEvent.wStartMilliseconds;
				if(m_TBoxEventRecords.insert(DevioHistoRecord).second == true  )
				{		
					if(!m_AlarmsHandle)
						DevIOStartHistoricalRecord(m_AlarmsRequest.data(), &m_AlarmsHandle);

						DevIOSetHistoricalRecord(m_AlarmsHandle,DevioHistoRecord);	
				
				}
			}
		}
		else if(TBoxEvent.bActive == true)
		{	
			if( TBoxEvent.dwStartTime > dwTimeCtx )
			{
				DevioHistoRecord.sValue.b = TRUE;
				DevioHistoRecord.sTime.ulTimeT = TBoxEvent.dwStartTime;
				DevioHistoRecord.sTime.usMs = TBoxEvent.wStartMilliseconds;
				if(m_TBoxEventRecords.insert(DevioHistoRecord).second == true  )
				{		
					if(!m_AlarmsHandle)
						DevIOStartHistoricalRecord(m_AlarmsRequest.data(), &m_AlarmsHandle);

						DevIOSetHistoricalRecord(m_AlarmsHandle,DevioHistoRecord);	
				
				}
			}
		}
		else
		{
			
			if( TBoxEvent.dwStartTime > dwTimeCtx )
			{
				//On a jamais lu l'etat present de cette alarme
				DevioHistoRecord.sValue.b = TRUE;
				DevioHistoRecord.sTime.ulTimeT = TBoxEvent.dwStartTime;
				DevioHistoRecord.sTime.usMs = TBoxEvent.wStartMilliseconds;
				if(m_TBoxEventRecords.insert(DevioHistoRecord).second == true  )
				{		
					if(!m_AlarmsHandle)
						DevIOStartHistoricalRecord(m_AlarmsRequest.data(), &m_AlarmsHandle);

						DevIOSetHistoricalRecord(m_AlarmsHandle,DevioHistoRecord);	
				
				}
			} 
			if( TBoxEvent.dwEndTime > dwTimeCtx )
			{
				DevioHistoRecord.sValue.b = FALSE;
				DevioHistoRecord.sTime.ulTimeT = TBoxEvent.dwEndTime;
				DevioHistoRecord.sTime.usMs = TBoxEvent.wEndMilliseconds;
				if(m_TBoxEventRecords.insert(DevioHistoRecord).second == true  )
				{		
					if(!m_AlarmsHandle)
						DevIOStartHistoricalRecord(m_AlarmsRequest.data(), &m_AlarmsHandle);

						DevIOSetHistoricalRecord(m_AlarmsHandle,DevioHistoRecord);	
				
				}
			}
		}
	}

}
void ActionReadAlarms::SetLastIndex(int iIndex)
{
	 
	if(iIndex > m_AlertIndex)
		m_AlertIndex = iIndex;
	else if(iIndex == ((m_AlertIndex+1)%256))
		m_AlertIndex = iIndex;

}
BOOL ActionReadAlarms::SetLastTimeStamp(ULONG ulTime)
{
	if(ulTime <= m_lastRecordTime.ulTimeT )
		return FALSE;

	m_lastRecordTime.ulTimeT = ulTime; 
	return TRUE;
}
void ActionReadAlarms::getTimeStampInCtx(DWORD* pdwFrom)
{
	std::string s(m_AlarmsRequest->sHistorical.achIEContext);
	std::istringstream iss(s);
	if( !(iss >> *pdwFrom)) 
		*pdwFrom = 0;
}

BOOL ActionReadAlarms::getAddressAlert(std::string aAddress,PWORD pwAddress)
{
	

	if((aAddress.find("(")!= std::string::npos)&&(aAddress.find(")")!= std::string::npos)) 
	{	
		std::string s = aAddress.substr((aAddress.find("(")+1), ((aAddress.find(")")-1)- aAddress.find("(")));
		std::istringstream iss(s);
		if( !(iss >> *pwAddress)) 
			return FALSE;		//on a une donnée avec une adresse invalide

		return TRUE;
	}
	else
		return FALSE;
}

int ActionReadAlarms::getSamplingTable(std::string aAddress)
{
	int i=1;

	if((aAddress.find("(")!= std::string::npos)&&(aAddress.find(")")!= std::string::npos)) 
	{	
		std::string s = aAddress.substr((aAddress.find("(")+1), ((aAddress.find(")")-1)- aAddress.find("(")));
		std::istringstream iss(s);
		if( !(iss >> i)) 
			return i;		//on a une donnée avec une adresse invalide

		return i;
	}
	else
		return i;
}

void ActionReadAlarms::setState(USHORT usState)
{
	m_AlarmsRequest->usState = usState;
	m_AlarmsRequest->sTime = DevIOTime::now();

	if ( m_AlarmsHandle )
	{
		DevIOStopHistoricalRecord(m_AlarmsHandle, usState);

		if ( m_lastRecordTimeOk )
		{
			// Ecrire la date du dernier enregistrement
			std::ostringstream dateStream;
			dateStream << m_lastRecordTime.ulTimeT;
			memset(m_AlarmsRequest->sHistorical.achIEContext,0,DEVIO_LEN_PARAMETERS);
			dateStream.str().copy( m_AlarmsRequest->sHistorical.achIEContext, min(dateStream.str().size(),DEVIO_LEN_PARAMETERS ));
		}
		else if(m_AlertIndex != TCOMM_FIRSTALERT)
		{
			// Ecrire de l'index du dernier enregistrement
			std::ostringstream dateStream;
			dateStream << m_AlertIndex;
			memset(m_AlarmsRequest->sHistorical.achIEContext,0,DEVIO_LEN_PARAMETERS);
			dateStream.str().copy( m_AlarmsRequest->sHistorical.achIEContext, min(dateStream.str().size(),DEVIO_LEN_PARAMETERS ));

		}

	}
}



} }