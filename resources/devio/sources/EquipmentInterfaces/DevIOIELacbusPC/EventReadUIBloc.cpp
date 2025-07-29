//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//						 Copyright (C) TECHNILOG 2015						  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
#include "stdafx.h"
#include "Interface.h"

namespace DevIO { namespace LacbusPCIE
{

EventReadUIBloc::EventReadUIBloc(USHORT numRTU,LacbusPCMsg::ProtocoleSousJacent protocol,UIParser::BlockPtr &block,char UItype,DevIOTime &now)
	:	m_numRTU( numRTU ),
		m_protocolSousJacent( protocol ),
		m_block(block),
		m_typeUI(UItype),
		m_now(now)
{
}

void EventReadUIBloc::clean()
{
}

void EventReadUIBloc::DecodeBlockLacbusBlocB()
{
	UIParser::Block_BL* blockBL = static_cast<UIParser::Block_BL*>(m_block.get());
	DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n processing DecodeBlockLacbusBlocB");
	ULONG ulLen = sizeof(DEVIO_SRV_READ) + (blockBL->m_data.size()-1) * sizeof( DEVIO_SRV_OBJECT );
	PDEVIO_SRV_READ pSrvRead = (PDEVIO_SRV_READ)DevIOMemAlloc(ulLen);
	memset(pSrvRead,0,ulLen);
			
	pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
	pSrvRead->hEquipmentHandle						= DEVIO_NO_HANDLE;
	pSrvRead->hBlocHandle							= DEVIO_NO_HANDLE;
	pSrvRead->sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
	pSrvRead->usBlocTypeIO							= DEVIO_INPUT_OUTPUT;
	pSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;
	pSrvRead->usNumberOfData = 0;
	strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress),AD_BLOC_REALTIME);
	std::ostringstream ossRTU;
	ossRTU << m_numRTU;
	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress),ossRTU.str().c_str());
	for( int i = 0; i<blockBL->m_data.size(); i++)
	{
		std::ostringstream ossDataAddr;
		if(blockBL->m_data[i].analog)
		{
			pSrvRead->sObject[pSrvRead->usNumberOfData].usType = DEVIO_DATA_DOUBLE;
			pSrvRead->sObject[pSrvRead->usNumberOfData].sValue.d = blockBL->m_data[i].value;
			ossDataAddr << 'A';
		}
		else
		{
			pSrvRead->sObject[pSrvRead->usNumberOfData].usType = DEVIO_DATA_BOOL;
			pSrvRead->sObject[pSrvRead->usNumberOfData].sValue.b = (blockBL->m_data[i].value==0)? FALSE:TRUE;
			ossDataAddr << 'D';
		}
		if(blockBL->m_data[i].output)
		{
			pSrvRead->sObject[pSrvRead->usNumberOfData].usTypeIO = DEVIO_INPUT_OUTPUT;
			ossDataAddr << 'O';
		}
		else
		{
			pSrvRead->sObject[pSrvRead->usNumberOfData].usTypeIO = blockBL->m_data[i].analog ? DEVIO_INPUT_OUTPUT : DEVIO_INPUT;
			ossDataAddr << 'I';
		}
		pSrvRead->sObject[pSrvRead->usNumberOfData].sTime = m_now;
		pSrvRead->sObject[pSrvRead->usNumberOfData].usState = DEVIO_OK;
		ossDataAddr  << blockBL->m_data[i].number ;
		strcpy(reinterpret_cast<char*>(pSrvRead->sObject[pSrvRead->usNumberOfData].aucAddress), ossDataAddr.str().c_str());
		pSrvRead->usNumberOfData++;
	}
	if(pSrvRead->usNumberOfData)
	{
		DevIOReqSendL( (PSZ) Interface::global().serverName().c_str(),
				DEVIO_RID_UNSOLLICITED_READ,
				pSrvRead,
				ulLen,
				DEVIO_PRIORITY_MIDLE_HIGHT);

		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead);
	}
	DevIOMemFree((PCHAR)pSrvRead);
}
void EventReadUIBloc::DecodeBlockLacbusBlocE()
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n processing DecodeBlockLacbusBlocE");
	DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest = DevIOAutoRequestGeneric::createEmptyRequest(DEVIO_RID_HISTORICAL, sizeof(DEVIO_SRV_HISTORICAL));
	memset( historicalRequest.data(), 0, sizeof(historicalRequest) );
	historicalRequest->hEquipmentHandle = DEVIO_NO_HANDLE;
	std::ostringstream ossRTU;
	ossRTU << m_numRTU;
	strcpy(reinterpret_cast<char*>(historicalRequest->aucEquipmentAddress),ossRTU.str().c_str());
	strcpy(reinterpret_cast<char*>(historicalRequest->sHistorical.aucDirFileEquipment),AD_HISTO_DEVICE);
	historicalRequest->hHandle = DEVIO_NO_HANDLE;
	HANDLE historicalHandle;
	DevIOStartHistoricalRecord(historicalRequest.data(), &historicalHandle);
	UIParser::Block_EL* blockEL = static_cast<UIParser::Block_EL*>(m_block.get());
	for( int i=0; i<blockEL->m_data.size(); i++ )
	{
		_DEVIO_HISTO_RECORD devioHistoRecord;
		memset( &devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD) );
		std::ostringstream ossDataAddr;
		if(!Interface::global().ihdc())
			strcpy(reinterpret_cast<char*>(devioHistoRecord.aucBlocAddress),AD_BLOC_REALTIME);
		else
			strcpy(reinterpret_cast<char*>(devioHistoRecord.aucBlocAddress),AD_BLOC_HISTO);
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
		devioHistoRecord.sTime.ulTimeT = (ULONG) Interface::global().filetime_to_timet(blockEL->m_data[i].time);
		devioHistoRecord.usState = DEVIO_OK;
		if(blockEL->m_data[i].analog)
		{
			ossDataAddr << 'A';
			devioHistoRecord.usObjectType = DEVIO_DATA_DOUBLE;
			devioHistoRecord.sValue.d = blockEL->m_data[i].d;
		}
		else
		{
			ossDataAddr << 'D';
			devioHistoRecord.usObjectType = DEVIO_DATA_BOOL;
			devioHistoRecord.sValue.b = blockEL->m_data[i].b ? TRUE:FALSE;
		}
		if(blockEL->m_data[i].output)
			ossDataAddr << 'O';
		else
			ossDataAddr << 'I';
		ossDataAddr  << blockEL->m_data[i].number ;
		strcpy(reinterpret_cast<char*>(devioHistoRecord.aucDataAddress), ossDataAddr.str().c_str());
		DevIOSetHistoricalRecord( historicalHandle, devioHistoRecord );		
	}
	DevIOStopHistoricalRecord(historicalHandle, DEVIO_OK);
	
}
void EventReadUIBloc::DecodeBlockLacbusBlocF()
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n processing DecodeBlockLacbusBlocF");
	DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest = DevIOAutoRequestGeneric::createEmptyRequest(DEVIO_RID_HISTORICAL, sizeof(DEVIO_SRV_HISTORICAL));
	memset( historicalRequest.data(), 0, sizeof(historicalRequest) );
	historicalRequest->hEquipmentHandle = DEVIO_NO_HANDLE;
	std::ostringstream ossRTU;
	ossRTU << m_numRTU;
	strcpy(reinterpret_cast<char*>(historicalRequest->aucEquipmentAddress),ossRTU.str().c_str());
	strcpy(reinterpret_cast<char*>(historicalRequest->sHistorical.aucDirFileEquipment),AD_HISTO_DEVICE);
	historicalRequest->hHandle = DEVIO_NO_HANDLE;
	HANDLE historicalHandle;
	DevIOStartHistoricalRecord(historicalRequest.data(), &historicalHandle);
	UIParser::Block_FL* blockFL= static_cast<UIParser::Block_FL*>(m_block.get());
	for (int i = 0; i < blockFL->m_data.size(); i++)
	{
		_DEVIO_HISTO_RECORD devioHistoRecord;
		memset(&devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD));
		std::ostringstream ossDataAddr;
		if (!Interface::global().ihdc())
			strcpy(reinterpret_cast<char*>(devioHistoRecord.aucBlocAddress), AD_BLOC_REALTIME);
		else
			strcpy(reinterpret_cast<char*>(devioHistoRecord.aucBlocAddress), AD_BLOC_HISTO);
		devioHistoRecord.usRecordType = blockFL->hasAlarm() ? HISTO_RECORD_TYPE_ALARM : HISTO_RECORD_TYPE_MEASURE_STATE;
		devioHistoRecord.sTime.ulTimeT = (ULONG)Interface::global().filetime_to_timet(blockFL->m_data[i].time);
		devioHistoRecord.usState = DEVIO_OK;
		devioHistoRecord.usObjectType = DEVIO_DATA_BOOL;
		ossDataAddr << blockFL->variableAddress(i, blockFL->hasAlarm());
		if (blockFL->hasNumber(i))
		{
			ossDataAddr << blockFL->number(i) << std::ends;
			blockFL->value(i, devioHistoRecord.sValue);
			strcpy(reinterpret_cast<char*>(devioHistoRecord.aucDataAddress), ossDataAddr.str().c_str());
			DevIOSetHistoricalRecord(historicalHandle, devioHistoRecord);
		}
	}
	DevIOStopHistoricalRecord(historicalHandle, DEVIO_OK);
}
void EventReadUIBloc::DecodeBlockSofbusUII()
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n DecodeBlockSofbusUII");
	UIParser::Block_M* blockM=0;
	UIParser::Block_L* blockL=0;
	UIParser::Block_S* blockS=0;
	int datasize=0;

	switch ( m_block->type() )
	{
		case 'M': 
			blockM = static_cast<UIParser::Block_M*>(m_block.get());
			datasize = blockM->m_data.size();
		break;
		case 'L': 
			blockL = static_cast<UIParser::Block_L*>(m_block.get());
			datasize = blockL->m_data.size();
		break;
		case 'S': //UI BOOL
			blockS = static_cast<UIParser::Block_S*>(m_block.get());
			datasize = blockS->m_data.size();
		break;
		default:
			DevIO::kit::ScreenMsg( DEVIO_SCR_RED,"\n DecodeBlockSofbusUII unknown bloc %c ") % m_block->type();
			return;
		break;
	}
	
	ULONG ulLen = sizeof(DEVIO_SRV_READ) + (datasize-1) * sizeof( DEVIO_SRV_OBJECT );
	PDEVIO_SRV_READ pSrvRead = (PDEVIO_SRV_READ)DevIOMemAlloc(ulLen);
	memset(pSrvRead,0,ulLen);
			
	pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
	pSrvRead->hEquipmentHandle						= DEVIO_NO_HANDLE;
	pSrvRead->hBlocHandle							= DEVIO_NO_HANDLE;
	pSrvRead->sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
	pSrvRead->usBlocTypeIO							= DEVIO_INPUT_OUTPUT;
	pSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;
	pSrvRead->usNumberOfData = 0;
	strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress),AD_BLOC_REALTIME);
	std::ostringstream ossRTU;
	ossRTU << m_numRTU;
	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress),ossRTU.str().c_str());
	if(blockM)
	{
		for( int i = 0; i<blockM->m_data.size(); i++)
		{
			std::ostringstream ossDataAddr;
			ossDataAddr << AD_TM  << (i+1) ;
			strcpy(reinterpret_cast<char*>(pSrvRead->sObject[pSrvRead->usNumberOfData].aucAddress), ossDataAddr.str().c_str());
			pSrvRead->sObject[pSrvRead->usNumberOfData].usType = DEVIO_DATA_USHORT;
			pSrvRead->sObject[pSrvRead->usNumberOfData].usTypeIO = DEVIO_INPUT;
			pSrvRead->sObject[pSrvRead->usNumberOfData].sTime = m_now;
			pSrvRead->sObject[pSrvRead->usNumberOfData].sValue.us = blockM->m_data[i];
			pSrvRead->usNumberOfData++;
		}
	}
	else if(blockL)
	{
		for( int i = 0; i<blockL->m_data.size(); i++)
		{
			std::ostringstream ossDataAddr;
			ossDataAddr << AD_TL  << (i+1) ;
			strcpy(reinterpret_cast<char*>(pSrvRead->sObject[pSrvRead->usNumberOfData].aucAddress), ossDataAddr.str().c_str());
			pSrvRead->sObject[pSrvRead->usNumberOfData].usType = DEVIO_DATA_ULONG;
			pSrvRead->sObject[pSrvRead->usNumberOfData].usTypeIO = DEVIO_INPUT_OUTPUT;
			pSrvRead->sObject[pSrvRead->usNumberOfData].sTime = m_now;
			pSrvRead->sObject[pSrvRead->usNumberOfData].sValue.ul = blockL->m_data[i];
			pSrvRead->usNumberOfData++;
		}
	}
	else if(blockS)
	{
		for( int i = 0; i<blockS->m_data.size(); i++)
		{
			std::ostringstream ossDataAddr;
			ossDataAddr << AD_TS  << (i+1) ;
			strcpy(reinterpret_cast<char*>(pSrvRead->sObject[pSrvRead->usNumberOfData].aucAddress), ossDataAddr.str().c_str());
			pSrvRead->sObject[pSrvRead->usNumberOfData].usType = DEVIO_DATA_BOOL;
			pSrvRead->sObject[pSrvRead->usNumberOfData].usTypeIO = DEVIO_INPUT;
			pSrvRead->sObject[pSrvRead->usNumberOfData].sTime = m_now;
			pSrvRead->sObject[pSrvRead->usNumberOfData].sValue.b = blockS->m_data[i]? TRUE:FALSE;
			pSrvRead->usNumberOfData++;
		}
	}
	
	if(pSrvRead->usNumberOfData)
	{
		DevIOReqSendL( (PSZ) Interface::global().serverName().c_str(),
				DEVIO_RID_UNSOLLICITED_READ,
				pSrvRead,
				ulLen,
				DEVIO_PRIORITY_MIDLE_HIGHT);

		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead);
	}
	DevIOMemFree((PCHAR)pSrvRead);
}
void EventReadUIBloc::DecodeBlockSofbusUIH()
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n processing DecodeBlockSofbusUIH");
	DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest = DevIOAutoRequestGeneric::createEmptyRequest(DEVIO_RID_HISTORICAL, sizeof(DEVIO_SRV_HISTORICAL));
	memset( historicalRequest.data(), 0, sizeof(historicalRequest) );
	historicalRequest->hEquipmentHandle = DEVIO_NO_HANDLE;
	std::ostringstream ossRTU;
	ossRTU << m_numRTU;
	strcpy(reinterpret_cast<char*>(historicalRequest->aucEquipmentAddress),ossRTU.str().c_str());
	strcpy(reinterpret_cast<char*>(historicalRequest->sHistorical.aucDirFileEquipment),AD_HISTO_DEVICE);
	historicalRequest->hHandle = DEVIO_NO_HANDLE;
	HANDLE historicalHandle;
	DevIOStartHistoricalRecord(historicalRequest.data(), &historicalHandle);
	
	UIParser::Block_AH *ba=0;
	UIParser::Block_BHS *bb=0;
	switch ( m_block->type() )
	{
		case 'A': 
			ba = static_cast<UIParser::Block_AH*>( m_block.get() );
			
		break;
		case 'B':
		case 'C': 
			bb = static_cast<UIParser::Block_BHS*>(m_block.get());		
		break;
		default:
			DevIO::kit::ScreenMsg( DEVIO_SCR_RED,"\n DecodeBlockSofbusUIH unknown bloc %c ") % m_block->type();
			return;
		break;
	}
	if(ba)
	{
		for (int i = 0; i < ba->m_data.size(); i++)
		{
			_DEVIO_HISTO_RECORD devioHistoRecord;
			memset(&devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD));
			std::ostringstream ossDataAddr;
			if (!Interface::global().ihdc())
				strcpy(reinterpret_cast<char*>(devioHistoRecord.aucBlocAddress), AD_BLOC_REALTIME);
			else
				strcpy(reinterpret_cast<char*>(devioHistoRecord.aucBlocAddress), AD_BLOC_HISTO);
			devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			devioHistoRecord.sTime.ulTimeT = (ULONG)Interface::global().filetime_to_timet(ba->m_data[i].time);
			devioHistoRecord.usState = DEVIO_OK;
			if (ba->m_data[i].word)
			{
				ossDataAddr << "TM";
				devioHistoRecord.usObjectType = DEVIO_DATA_USHORT;
				devioHistoRecord.sValue.us = (USHORT)ba->m_data[i].value;
			}
			else
			{
				ossDataAddr << "TL";
				devioHistoRecord.usObjectType = DEVIO_DATA_ULONG;
				devioHistoRecord.sValue.ul = ba->m_data[i].value;
			}

			ossDataAddr << ba->m_data[i].number;
			strcpy(reinterpret_cast<char*>(devioHistoRecord.aucDataAddress), ossDataAddr.str().c_str());
			DevIOSetHistoricalRecord(historicalHandle, devioHistoRecord);
		}
	}
	else if (bb)
	{
		for (int i = 0; i < bb->m_data.size(); i++)
		{
			_DEVIO_HISTO_RECORD devioHistoRecord;
			memset(&devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD));
			std::ostringstream ossDataAddr;
			if (!Interface::global().ihdc())
				strcpy(reinterpret_cast<char*>(devioHistoRecord.aucBlocAddress), AD_BLOC_REALTIME);
			else
				strcpy(reinterpret_cast<char*>(devioHistoRecord.aucBlocAddress), AD_BLOC_HISTO);
			devioHistoRecord.usRecordType = bb->hasAlarm() ? HISTO_RECORD_TYPE_ALARM : HISTO_RECORD_TYPE_MEASURE_STATE;
			devioHistoRecord.sTime.ulTimeT = (ULONG)Interface::global().filetime_to_timet(bb->m_data[i].time);
			devioHistoRecord.usState = DEVIO_OK;
			devioHistoRecord.usObjectType = DEVIO_DATA_BOOL;
			ossDataAddr << bb->variableAddress(i, bb->hasAlarm());
			if (bb->hasNumber(i))
			{
				ossDataAddr << bb->number(i) << std::ends;
				bb->value(i, devioHistoRecord.sValue);
				strcpy(reinterpret_cast<char*>(devioHistoRecord.aucDataAddress), ossDataAddr.str().c_str());
				DevIOSetHistoricalRecord(historicalHandle, devioHistoRecord);
			}

		}
	}
	DevIOStopHistoricalRecord(historicalHandle, DEVIO_OK);
}
void EventReadUIBloc::DecodeBlockSofbusUIB()
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n processing DecodeBlockSofbusUIB");
	DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest = DevIOAutoRequestGeneric::createEmptyRequest(DEVIO_RID_HISTORICAL, sizeof(DEVIO_SRV_HISTORICAL));
	memset( historicalRequest.data(), 0, sizeof(historicalRequest) );
	historicalRequest->hEquipmentHandle = DEVIO_NO_HANDLE;
	std::ostringstream ossRTU;
	ossRTU << m_numRTU;
	strcpy(reinterpret_cast<char*>(historicalRequest->aucEquipmentAddress),ossRTU.str().c_str());
	strcpy(reinterpret_cast<char*>(historicalRequest->sHistorical.aucDirFileEquipment),AD_HISTO_DEVICE);
	historicalRequest->hHandle = DEVIO_NO_HANDLE;
	HANDLE historicalHandle;
	DevIOStartHistoricalRecord(historicalRequest.data(), &historicalHandle);
	
	UIParser::Block_AB* blockABC=0;
	UIParser::Block_DS* blockDEFGIJ=0;
	std::ostringstream prefix;
	switch ( m_block->type() )
	{
		case 'A': 
			prefix << AD_HTMAverage;
			blockABC = static_cast<UIParser::Block_AB*>( m_block.get() );
			break;
		case 'B':
			prefix << AD_HTMMax;
			blockABC = static_cast<UIParser::Block_AB*>( m_block.get() );
			break;
		case 'C': 
			prefix << AD_HTMMin;
			blockABC = static_cast<UIParser::Block_AB*>( m_block.get() );
			break;
		case 'D': 
			prefix << AD_HTLIndex;
			blockDEFGIJ = static_cast<UIParser::Block_DS*>( m_block.get() );
			break;
		case 'E':
			prefix << AD_HTLP1;
			blockDEFGIJ = static_cast<UIParser::Block_DS*>( m_block.get() );
			break;
		case 'F': 
			prefix << AD_HTLP2;
			blockDEFGIJ = static_cast<UIParser::Block_DS*>( m_block.get() );
			break;
		case 'G': 
			prefix << AD_HTLP3;
			blockDEFGIJ = static_cast<UIParser::Block_DS*>( m_block.get() );
			break;
		case 'I': 
			prefix << AD_HTSCounter;
			blockDEFGIJ = static_cast<UIParser::Block_DS*>( m_block.get() );
			break;
		case 'J': 
			prefix << AD_HTSDuration;
			blockDEFGIJ = static_cast<UIParser::Block_DS*>( m_block.get() );
			break;
		default:
			DevIO::kit::ScreenMsg( DEVIO_SCR_RED,"\n DecodeBlockSofbusUIB unknown bloc %c ") % m_block->type();
			return;
		break;
	}
	if(blockABC)
	{
		for( int i=0; i<blockABC->m_data.size(); i++ )
		{
			_DEVIO_HISTO_RECORD devioHistoRecord;
			memset( &devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD) );
			devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			devioHistoRecord.sTime = m_now;
			devioHistoRecord.usState = DEVIO_OK;
			devioHistoRecord.usObjectType = DEVIO_DATA_USHORT;
			devioHistoRecord.sValue.us =  blockABC->m_data[i].value;	
			std::ostringstream ossDataAddr;
			ossDataAddr << prefix.str().c_str() << blockABC->m_data[i].number;
			strcpy(reinterpret_cast<char*>(devioHistoRecord.aucDataAddress), ossDataAddr.str().c_str());
			DevIOSetHistoricalRecord( historicalHandle, devioHistoRecord );		
		}
	}
	else if(blockDEFGIJ)
	{
		for( int i=0; i<blockDEFGIJ->m_data.size(); i++ )
		{
			_DEVIO_HISTO_RECORD devioHistoRecord;
			memset( &devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD) );
			devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			devioHistoRecord.sTime = m_now;
			devioHistoRecord.usState = DEVIO_OK;
			devioHistoRecord.usObjectType = DEVIO_DATA_ULONG;
			devioHistoRecord.sValue.ul =  blockDEFGIJ->m_data[i].value;	
			std::ostringstream ossDataAddr;
			ossDataAddr << prefix.str().c_str() << blockDEFGIJ->m_data[i].number;
			strcpy(reinterpret_cast<char*>(devioHistoRecord.aucDataAddress), ossDataAddr.str().c_str());
			DevIOSetHistoricalRecord( historicalHandle, devioHistoRecord );		
		}

	}
	DevIOStopHistoricalRecord(historicalHandle, DEVIO_OK);
}

void EventReadUIBloc::process()
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n processing EventReadUIBloc ");
	std::ostringstream ossRTU;
	ossRTU << m_numRTU;
	Interface::global().SendLastCommunicationTime(ossRTU.str(),m_now);
	switch( m_protocolSousJacent )
	{
		case LacbusPCMsg::LACBUS_RTU:
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN,"\n Read LACBUS-RTU Block(%c) in RTU<%d>") %m_block->type() % m_numRTU;
				
			switch ( m_block->type() )
			{
				case 'B': 
					DecodeBlockLacbusBlocB();
					break;
				case 'E':
					DecodeBlockLacbusBlocE();
					break;
				case 'F':
					DecodeBlockLacbusBlocF();
					break;
				default:
				break;
			}
		}
		break;
		case LacbusPCMsg::ProtocoleSousJacent::SOFBUS_PL:
		{
			
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN,"\n Read SOFBUS-PL Block(%c) in RTU<%d>") %m_block->type() % m_numRTU;
			switch ( m_typeUI )
			{
			case 'I':
				DecodeBlockSofbusUII();
				break;

			case 'B':
				DecodeBlockSofbusUIB();
				break;

			case 'H':
				DecodeBlockSofbusUIH();
				break;

			default:
				break;
			}
		}
		break;
		default:
			break;
	}

}

}}