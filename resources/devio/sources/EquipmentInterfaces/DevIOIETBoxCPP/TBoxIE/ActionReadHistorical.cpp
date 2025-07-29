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

#include "TBoxIE/EventDownLoadDB2.h"
#include "TBoxIE/ActionReadHistorical.h"
#include "TBoxIE/Equipment.h"
#include "TBoxIE/interface.h"
#include "TBoxIE/Error.h"

#include "DevIOKitTime.h"
#include "DevIOKitTrace.h"

bool operator<(const TBOXDATARECORDMSEC &lhs,const TBOXDATARECORDMSEC &rhs)
{
	if(lhs.dwTimeStamp<rhs.dwTimeStamp)return true;
	if(lhs.dwTimeStamp>rhs.dwTimeStamp)return false;

	if(lhs.wMilliSecs<rhs.wMilliSecs)return true;
	if(lhs.wMilliSecs>rhs.wMilliSecs)return false;	

	if(lhs.nAddress<rhs.nAddress)return true;
	if(lhs.nAddress>rhs.nAddress)return false;

	if(lhs.nType<rhs.nType)return true;
	if(lhs.nType>rhs.nType)return false;

	if(lhs.ulValue < rhs.ulValue)return true;
			
	return false;
}

namespace DevIO { namespace TBoxIE {

ActionReadHistorical::ActionReadHistorical(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest)
	: Action( equipment )
	, m_historicalRequest( historicalRequest )
	, m_historicalHandle( 0 )
	, m_lastRecordTimeOk( false )
	, dwFlag(0)
	, dwTimeStamp(0)
{
	m_lastRecordTime.ulTimeT = 0;
}
ActionReadHistorical::~ActionReadHistorical()
{
	m_TBoxDataRecords.clear();
}

std::string ActionReadHistorical::traceName() const
{
	return "reading historical";
}

void ActionReadHistorical::clean()
{
	m_TCommDownLoadDB2MSecThread.wait();
	Action::clean();
	setState( m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION );
}

Action::Result ActionReadHistorical::start()
{
	//recherche ou création du alternate channel
	FileAlternateChannelId AlternateChannelId(	m_historicalRequest->sHeader.aucChannelInterface,
												m_historicalRequest->sHeader.aucChannelAddress,
												m_historicalRequest->aucEquipmentCallAddress);	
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

	std::string Address((PCHAR)m_historicalRequest->sHistorical.aucDirFileEquipment);
	if(Address.find(Interface::global().parameters[ Interface::ParamHistoChroDig ].key)!= std::string::npos)
	{
		nTable = TCOMM_DB_CHRO_DIG;
	}
	else if(Address.find(Interface::global().parameters[ Interface::ParamHistoChroAna ].key)!= std::string::npos)
	{
		nTable = TCOMM_DB_CHRO_ANA;
	}
	else if(Address.find(Interface::global().parameters[ Interface::ParamHistoSampling ].key)!= std::string::npos)
	{
		nTable = TCOMM_DB_SAMPLING + getSamplingTable(Address)-1;
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionReadHistorical unknown this type of table:%s")%Address;
		setState( DEVIO_NOT_SUPPORTED );
		return Failed;
	}

	if(!getTimeStampInCtx())
		dwFlag = TCOMM_DB_SINGLETABLE+TCOMM_DB_PARTIAL_NONE+TCOMM_DB_SYNC+TCOMM_DB_MILLISECS; //un seul type de table (nTable) + toute la table + remontée asynchrone
	else
		dwFlag = TCOMM_DB_SINGLETABLE+TCOMM_DB_PARTIAL_ABSOLUTE+TCOMM_DB_SYNC+TCOMM_DB_MILLISECS; //un seul type de table (nTable) + retour partiel à partir de dwTimeStamp + remontée asynchrone	

	m_TCommDownLoadDB2MSecThread.start(this, &ActionReadHistorical::processingTCommDownLoadDB2MSec);
	
	return StillActive;
}

Action::Result ActionReadHistorical::processEvent(const EventTCommDownloadDB2MSec & event)
{

	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN,"\nActionReadHistorical::processEvent even EventTCommDownloadDB2MSec for[%s]")% m_equipment.id;
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN,"\nRead %d records\n")% event.NumberOfRecordsRead;
	int index;
	for(index = 0;index < event.NumberOfRecordsRead;index++)
	{
		if(m_TBoxDataRecords.insert(event.pTBoxDataBuffer[index]).second == true  )
		{		
			_DEVIO_HISTO_RECORD devioHistoRecord;
			if(GetDevioHistoRecord(event.pTBoxDataBuffer[index],&devioHistoRecord ))
			{
				if(!m_historicalHandle)
					DevIOStartHistoricalRecord(m_historicalRequest.data(), &m_historicalHandle);

				DevIOSetHistoricalRecord(m_historicalHandle,devioHistoRecord);	
				
			}
			if(SetLastTimeStamp(event.pTBoxDataBuffer[index].dwTimeStamp))
				m_lastRecordTimeOk=true;
		}	
	}

	if(!event.bRet)
	{
		setState( Interface::global().ErrorTCommToDevIO(event.ErrorCode) );
		return Failed;
	}
	
	setState( DEVIO_OK );

	return Completed;
}

DWORD ActionReadHistorical::processingTCommDownLoadDB2MSec(LPVOID unused)
{

	PTBOXDATARECORDMSEC pTBoxDataBuffer;
	int NumberOfRecordsRead=0;
	BOOL bRet=FALSE;
	ULONG ulErrorCode=0;
	try{
		 bRet = TCommDownloadDB2MSec(hFileInUse,
						 m_equipment.TboxINFO.nType,
						 m_equipment.nStation,
						 m_equipment.TboxINFO.nSubAddress,
						 nTable,
						 m_equipment.TboxINFO.nSoftwareVersion,
						 dwFlag,
						 dwTimeStamp,
						 NULL,
						 NULL,
						 &pTBoxDataBuffer,&NumberOfRecordsRead, //non-utilisés
						 m_equipment.bPSTN,0);
		if(!bRet)
		{
			ulErrorCode = GetLastError();
			throw ErrorTComm( ulErrorCode, "for TCommDownloadDB2MSec CTX[%s]" )% m_equipment.id;
		}
	}
	catch ( Error & e )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n%s") % e;
	}
	Interface::global().eventManager.pushEvent(
		new EventTCommDownloadDB2MSec( m_equipment.id, bRet,ulErrorCode,NumberOfRecordsRead,pTBoxDataBuffer )
		);
	DevIO::kit::ScreenMsg(DEVIO_SCR_WHITE, "\n pushEvent EventTCommDownloadDB2MSec");
	if(NumberOfRecordsRead)
		TCommFree(pTBoxDataBuffer);

	return 0;
}



BOOL ActionReadHistorical::GetDevioHistoRecord(TBOXDATARECORDMSEC TboxDataRecord,_PDEVIO_HISTO_RECORD pDevioHistoRecord)
{
	USHORT usIndex;
	BOOL bFoundInRequest=FALSE;
	for(usIndex = 0;usIndex < m_historicalRequest->usNumberOfData; usIndex++)
	{
		std::string str((PCHAR) m_historicalRequest->sObject[usIndex].aucAddress);

		if(nTable >= TCOMM_DB_SAMPLING)
		{
			if((TboxDataRecord.nType&TCOMM_RECTYPE_TYPE_MASK) == TCOMM_RECTYPE_MEAN)
			{
				if(str.find(Interface::global().parameters[ Interface::ParamRecTypeMean ].key)!= std::string::npos)
				{
					bFoundInRequest = TRUE;
					break;
				}
			}
			else if((TboxDataRecord.nType&TCOMM_RECTYPE_TYPE_MASK) == TCOMM_RECTYPE_MAX)
			{
				if(str.find(Interface::global().parameters[ Interface::ParamRecTypeMax ].key)!= std::string::npos)
				{
					bFoundInRequest = TRUE;
					break;
				}
			}
			else if((TboxDataRecord.nType&TCOMM_RECTYPE_TYPE_MASK) == TCOMM_RECTYPE_MIN)
			{
				if(str.find(Interface::global().parameters[ Interface::ParamRecTypeMin ].key)!= std::string::npos)
				{
					bFoundInRequest = TRUE;
					break;
				}
			}
			else if((TboxDataRecord.nType&TCOMM_RECTYPE_TYPE_MASK) == TCOMM_RECTYPE_INST)
			{
				if(str.find(Interface::global().parameters[ Interface::ParamRecTypeInst ].key)!= std::string::npos)
				{
					bFoundInRequest = TRUE;
					break;
				}
			}
			else if((TboxDataRecord.nType&TCOMM_RECTYPE_TYPE_MASK) == TCOMM_RECTYPE_INCREMENTAL)
			{
				if(str.find(Interface::global().parameters[ Interface::ParamRecTypeIncr ].key)!= std::string::npos)
				{
					bFoundInRequest = TRUE;
					break;
				}
			}
		}
		else if((nTable == TCOMM_DB_CHRO_DIG)||(nTable == TCOMM_DB_CHRO_ANA))
		{
			USHORT  usAddress;
			if(getAddressRecord(str,&usAddress) )
			{
				if(usAddress == TboxDataRecord.nAddress)
				{
					bFoundInRequest = TRUE;
					break;
				}
				else if(TboxDataRecord.nAddress > 0x8000)
				{
					if((TboxDataRecord.nAddress-0x8000) == usAddress)
					{
						bFoundInRequest = TRUE;
						break;
					}			
				}
			}
		}
	}
	if(!bFoundInRequest)
		return FALSE;

	std::string str((PCHAR) m_historicalRequest->sObject[usIndex].aucAddress);
	std::string str2((PCHAR) m_historicalRequest->sObject[usIndex].aucAddress);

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
	memset((PCHAR) pDevioHistoRecord->aucBlocAddress, 0,DEVIO_LEN_ADDRESS+1);
	memset((PCHAR) pDevioHistoRecord->aucDataAddress, 0,DEVIO_LEN_ADDRESS+1);
	if(str.size())
		str.copy((PCHAR) pDevioHistoRecord->aucDataAddress, min(DEVIO_LEN_ADDRESS+1, str.size()));
	if(str2.size())
		str2.copy((PCHAR) pDevioHistoRecord->aucBlocAddress,min(DEVIO_LEN_ADDRESS+1, str2.size()) );
	pDevioHistoRecord->usObjectType = m_historicalRequest->sObject[usIndex].usType;
	pDevioHistoRecord->usState = DEVIO_OK;
	pDevioHistoRecord->usFreeState = DEVIO_OK;
	pDevioHistoRecord->sTime.ulTimeT = TboxDataRecord.dwTimeStamp;
	pDevioHistoRecord->sTime.usMs = TboxDataRecord.wMilliSecs;
	pDevioHistoRecord->usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;

	if((TboxDataRecord.nType&TCOMM_RECTYPE_FORMAT_MASK) == TCOMM_RECTYPE_ULONG)
		pDevioHistoRecord->sValue.ul = TboxDataRecord.ulValue;
	else if((TboxDataRecord.nType&TCOMM_RECTYPE_FORMAT_MASK) == TCOMM_RECTYPE_LONG)
		pDevioHistoRecord->sValue.l = TboxDataRecord.lValue;
	else if((TboxDataRecord.nType&TCOMM_RECTYPE_FORMAT_MASK) == TCOMM_RECTYPE_FLOAT)
		pDevioHistoRecord->sValue.f = TboxDataRecord.fValue;
	return TRUE;




}
BOOL ActionReadHistorical::SetLastTimeStamp(ULONG ulTime)
{
	if(ulTime <= m_lastRecordTime.ulTimeT )
		return FALSE;

	m_lastRecordTime.ulTimeT = ulTime; 
	return TRUE;
}
BOOL ActionReadHistorical::getTimeStampInCtx(void)
{
	std::string s(m_historicalRequest->sHistorical.achIEContext);
	std::istringstream iss(s);
	if( !(iss >> dwTimeStamp)) 
		return FALSE;
	if(!dwTimeStamp)
		return FALSE;
	return TRUE;
}

BOOL ActionReadHistorical::getAddressRecord(std::string aAddress,PUSHORT pusAddress)
{
	

	if((aAddress.find("(")!= std::string::npos)&&(aAddress.find(")")!= std::string::npos)) 
	{	
		std::string s = aAddress.substr((aAddress.find("(")+1), ((aAddress.find(")")-1)- aAddress.find("(")));
		std::istringstream iss(s);
		if( !(iss >> *pusAddress)) 
			return FALSE;		//on a une donnée avec une adresse invalide

		return TRUE;
	}
	else
		return FALSE;
}

int ActionReadHistorical::getSamplingTable(std::string aAddress)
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

void ActionReadHistorical::setState(USHORT usState)
{
	m_historicalRequest->usState = usState;
	m_historicalRequest->sTime = DevIOTime::now();

	if ( m_historicalHandle )
	{
		DevIOStopHistoricalRecord(m_historicalHandle, usState);

		if ( m_lastRecordTimeOk )
		{
			// Ecrire la date du dernier enregistrement
			std::ostringstream dateStream;
			dateStream << m_lastRecordTime.ulTimeT;
			memset(m_historicalRequest->sHistorical.achIEContext,0,DEVIO_LEN_PARAMETERS);
			dateStream.str().copy( m_historicalRequest->sHistorical.achIEContext, min(dateStream.str().size(),DEVIO_LEN_PARAMETERS ));
		}
	}
}



} }