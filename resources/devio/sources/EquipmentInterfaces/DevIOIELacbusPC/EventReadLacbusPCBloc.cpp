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

EventReadLacbusPCBloc::EventReadLacbusPCBloc(USHORT numRTU,LacbusPCParser::BlockPtr &block,DevIOTime &now)
	:	m_numRTU( numRTU ),
		m_block(block),
		m_now(now)
{
}


void EventReadLacbusPCBloc::clean()
{
}

void EventReadLacbusPCBloc::process()
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n processing EventReadLacbusPCBloc ");
	PDEVIO_SRV_READ pSrvReadFr1000;
	ULONG usLenFr1000 = 0;

	usLenFr1000 = sizeof(DEVIO_SRV_READ) + (14-1) * sizeof( DEVIO_SRV_OBJECT );

	pSrvReadFr1000 = (PDEVIO_SRV_READ)DevIOMemAlloc(usLenFr1000);
	
	memset(pSrvReadFr1000,0,sizeof(usLenFr1000));
			
	pSrvReadFr1000->sHeader.usAcces						= DEVIO_ASYNCHRONE;
	pSrvReadFr1000->sHeader.sStatus.usEquipment			= DEVIO_OK;
	pSrvReadFr1000->hEquipmentHandle						= DEVIO_NO_HANDLE;
	pSrvReadFr1000->hBlocHandle							= DEVIO_NO_HANDLE;
	pSrvReadFr1000->sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
	pSrvReadFr1000->usBlocTypeIO							= DEVIO_INPUT_OUTPUT;
	pSrvReadFr1000->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;
	pSrvReadFr1000->usNumberOfData = 0;
	strcpy(reinterpret_cast<char*>(pSrvReadFr1000->aucBlocAddress),AD_DEVICE_STATE);
	strcpy(reinterpret_cast<char*>(pSrvReadFr1000->aucEquipmentAddress),"0");

	if( m_block->type() == 'B' )
	{
		LacbusPCParser::Block_B* blockB = static_cast<LacbusPCParser::Block_B*>(m_block.get());
		for( int i = 0; i<blockB->m_data.size(); i++)
		{
			if(( blockB->m_data[i].usNumData <= 28 )&&(blockB->m_data[i].byDataType == 1))
			{
				switch(blockB->m_data[i].usNumData)
				{
						case 1:
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usTypeIO = DEVIO_INPUT;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usState = DEVIO_OK;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usType = DEVIO_DATA_BOOL;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].sValue.b = blockB->m_data[i].value.b? TRUE:FALSE;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].sTime = m_now;
							strcpy(reinterpret_cast<char*>(pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].aucAddress), AD_Overflow);
							pSrvReadFr1000->usNumberOfData++;
							break;
						case 2:
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usTypeIO = DEVIO_INPUT;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usState = DEVIO_OK;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usType = DEVIO_DATA_BOOL;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].sValue.b = blockB->m_data[i].value.b? TRUE:FALSE;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].sTime = m_now;
							strcpy(reinterpret_cast<char*>(pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].aucAddress), AD_S500Default);
							pSrvReadFr1000->usNumberOfData++;
							break;
						case 11:
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usTypeIO = DEVIO_INPUT;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usState = DEVIO_OK;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usType = DEVIO_DATA_BOOL;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].sValue.b = blockB->m_data[i].value.b? TRUE:FALSE;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].sTime = m_now;
							strcpy(reinterpret_cast<char*>(pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].aucAddress), AD_Scada1Fault);
							pSrvReadFr1000->usNumberOfData++;
							break;
						case 12:
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usTypeIO = DEVIO_INPUT;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usState = DEVIO_OK;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usType = DEVIO_DATA_BOOL;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].sValue.b = blockB->m_data[i].value.b? TRUE:FALSE;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].sTime = m_now;
							strcpy(reinterpret_cast<char*>(pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].aucAddress), AD_Scada2Fault);
							pSrvReadFr1000->usNumberOfData++;
							break;
						case 13:
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usTypeIO = DEVIO_INPUT;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usState = DEVIO_OK;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usType = DEVIO_DATA_BOOL;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].sValue.b = blockB->m_data[i].value.b? TRUE:FALSE;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].sTime = m_now;
							strcpy(reinterpret_cast<char*>(pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].aucAddress), AD_Scada3Fault);
							pSrvReadFr1000->usNumberOfData++;
							break;
						case 14:
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usTypeIO = DEVIO_INPUT;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usState = DEVIO_OK;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usType = DEVIO_DATA_BOOL;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].sValue.b = blockB->m_data[i].value.b? TRUE:FALSE;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].sTime = m_now;
							strcpy(reinterpret_cast<char*>(pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].aucAddress), AD_Scada4Fault);
							pSrvReadFr1000->usNumberOfData++;
							break;
						case 21:
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usTypeIO = DEVIO_INPUT;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usState = DEVIO_OK;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usType = DEVIO_DATA_BOOL;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].sValue.b = blockB->m_data[i].value.b? TRUE:FALSE;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].sTime = m_now;
							strcpy(reinterpret_cast<char*>(pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].aucAddress), AD_Com1Fault);
							pSrvReadFr1000->usNumberOfData++;
							break;
						case 22:
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usTypeIO = DEVIO_INPUT;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usState = DEVIO_OK;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usType = DEVIO_DATA_BOOL;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].sValue.b = blockB->m_data[i].value.b? TRUE:FALSE;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].sTime = m_now;
							strcpy(reinterpret_cast<char*>(pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].aucAddress), AD_Com2Fault);
							pSrvReadFr1000->usNumberOfData++;
							break;
						case 23:
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usTypeIO = DEVIO_INPUT;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usState = DEVIO_OK;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usType = DEVIO_DATA_BOOL;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].sValue.b = blockB->m_data[i].value.b? TRUE:FALSE;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].sTime = m_now;
							strcpy(reinterpret_cast<char*>(pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].aucAddress), AD_Com3Fault);
							pSrvReadFr1000->usNumberOfData++;
							break;
						case 24:
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usTypeIO = DEVIO_INPUT;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usState = DEVIO_OK;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usType = DEVIO_DATA_BOOL;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].sValue.b = blockB->m_data[i].value.b? TRUE:FALSE;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].sTime = m_now;
							strcpy(reinterpret_cast<char*>(pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].aucAddress), AD_Com4Fault);
							pSrvReadFr1000->usNumberOfData++;
							break;
						case 25:
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usTypeIO = DEVIO_INPUT;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usState = DEVIO_OK;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usType = DEVIO_DATA_BOOL;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].sValue.b = blockB->m_data[i].value.b? TRUE:FALSE;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].sTime = m_now;
							strcpy(reinterpret_cast<char*>(pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].aucAddress), AD_Com5Fault);
							pSrvReadFr1000->usNumberOfData++;
							break;
						case 26:
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usTypeIO = DEVIO_INPUT;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usState = DEVIO_OK;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usType = DEVIO_DATA_BOOL;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].sValue.b = blockB->m_data[i].value.b? TRUE:FALSE;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].sTime = m_now;
							strcpy(reinterpret_cast<char*>(pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].aucAddress), AD_Com6Fault);
							pSrvReadFr1000->usNumberOfData++;
							break;
						case 27:
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usTypeIO = DEVIO_INPUT;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usState = DEVIO_OK;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usType = DEVIO_DATA_BOOL;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].sValue.b = blockB->m_data[i].value.b? TRUE:FALSE;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].sTime = m_now;
							strcpy(reinterpret_cast<char*>(pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].aucAddress), AD_Com7Fault);
							pSrvReadFr1000->usNumberOfData++;
							break;
						case 28:
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usTypeIO = DEVIO_INPUT;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usState = DEVIO_OK;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].usType = DEVIO_DATA_BOOL;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].sValue.b = blockB->m_data[i].value.b? TRUE:FALSE;
							pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].sTime = m_now;
							strcpy(reinterpret_cast<char*>(pSrvReadFr1000->sObject[pSrvReadFr1000->usNumberOfData].aucAddress), AD_Com8Fault);
							pSrvReadFr1000->usNumberOfData++;
							break;		
						break;
					default:
						break;
				}
			}
			else if( blockB->m_data[i].usNumData  >= 1000 && blockB->m_data[i].usNumData < 2000 && blockB->m_data[i].byDataType == 1)
			{
				USHORT numRtu =  blockB->m_data[i].usNumData - 1000;
				DEVIO_SRV_READ SrvRead;
				ULONG usLen = sizeof(DEVIO_SRV_READ);
				memset(&SrvRead,0,sizeof(DEVIO_SRV_READ));
			
				SrvRead.sHeader.usAcces						= DEVIO_ASYNCHRONE;
				SrvRead.sHeader.sStatus.usEquipment			= DEVIO_OK;
				SrvRead.hEquipmentHandle						= DEVIO_NO_HANDLE;
				SrvRead.hBlocHandle							= DEVIO_NO_HANDLE;
				SrvRead.sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
				SrvRead.usBlocTypeIO							= DEVIO_INPUT_OUTPUT;
				SrvRead.sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;
				SrvRead.usNumberOfData = 1;
				strcpy(reinterpret_cast<char*>(SrvRead.aucBlocAddress),AD_DEVICE_STATE);
				std::ostringstream oss;
				oss << numRtu;
				strcpy(reinterpret_cast<char*>(SrvRead.aucEquipmentAddress),oss.str().c_str());
				strcpy(reinterpret_cast<char*>(SrvRead.sObject[0].aucAddress),AD_Default);
				SrvRead.sObject[0].usTypeIO = DEVIO_INPUT;
				SrvRead.sObject[0].usState = DEVIO_OK;
				SrvRead.sObject[0].usType = DEVIO_DATA_BOOL;
				SrvRead.sObject[0].sValue.b = blockB->m_data[i].value.b? TRUE:FALSE;
				SrvRead.sObject[0].sTime = m_now;

				DevIOReqSendL( (PSZ) Interface::global().serverName().c_str(),
				DEVIO_RID_UNSOLLICITED_READ,
				&SrvRead,
				usLen,
				DEVIO_PRIORITY_MIDLE_HIGHT);

				DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, &SrvRead);
				
			}
			else if( blockB->m_data[i].usNumData  >= 2000 && blockB->m_data[i].usNumData < 3000 && blockB->m_data[i].byDataType == 1)
			{
				USHORT numRtu =  blockB->m_data[i].usNumData - 2000;
				DEVIO_SRV_READ SrvRead;
				ULONG usLen = sizeof(DEVIO_SRV_READ);
				memset(&SrvRead,0,sizeof(DEVIO_SRV_READ));
			
				SrvRead.sHeader.usAcces						= DEVIO_ASYNCHRONE;
				SrvRead.sHeader.sStatus.usEquipment			= DEVIO_OK;
				SrvRead.hEquipmentHandle						= DEVIO_NO_HANDLE;
				SrvRead.hBlocHandle							= DEVIO_NO_HANDLE;
				SrvRead.sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
				SrvRead.usBlocTypeIO							= DEVIO_INPUT_OUTPUT;
				SrvRead.sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;
				SrvRead.usNumberOfData = 1;
				strcpy(reinterpret_cast<char*>(SrvRead.aucBlocAddress),AD_DEVICE_STATE);
				std::ostringstream oss;
				oss << numRtu;
				strcpy(reinterpret_cast<char*>(SrvRead.aucEquipmentAddress),oss.str().c_str());
				strcpy(reinterpret_cast<char*>(SrvRead.sObject[0].aucAddress),AD_PrimaryLinkFault);
				SrvRead.sObject[0].usTypeIO = DEVIO_INPUT;
				SrvRead.sObject[0].usState = DEVIO_OK;
				SrvRead.sObject[0].usType = DEVIO_DATA_BOOL;
				SrvRead.sObject[0].sValue.b = blockB->m_data[i].value.b? TRUE:FALSE;
				SrvRead.sObject[0].sTime = m_now;

				DevIOReqSendL( (PSZ) Interface::global().serverName().c_str(),
				DEVIO_RID_UNSOLLICITED_READ,
				&SrvRead,
				usLen,
				DEVIO_PRIORITY_MIDLE_HIGHT);

				DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, &SrvRead);
				
			}
			else if( blockB->m_data[i].usNumData  >= 3000 && blockB->m_data[i].usNumData < 4000 && blockB->m_data[i].byDataType == 1)
			{
				USHORT numRtu =  blockB->m_data[i].usNumData - 3000;
				DEVIO_SRV_READ SrvRead;
				ULONG usLen = sizeof(DEVIO_SRV_READ);
				memset(&SrvRead,0,sizeof(DEVIO_SRV_READ));
			
				SrvRead.sHeader.usAcces						= DEVIO_ASYNCHRONE;
				SrvRead.sHeader.sStatus.usEquipment			= DEVIO_OK;
				SrvRead.hEquipmentHandle						= DEVIO_NO_HANDLE;
				SrvRead.hBlocHandle							= DEVIO_NO_HANDLE;
				SrvRead.sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
				SrvRead.usBlocTypeIO							= DEVIO_INPUT_OUTPUT;
				SrvRead.sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;
				SrvRead.usNumberOfData = 1;
				strcpy(reinterpret_cast<char*>(SrvRead.aucBlocAddress),AD_DEVICE_STATE);
				std::ostringstream oss;
				oss << numRtu;
				strcpy(reinterpret_cast<char*>(SrvRead.aucEquipmentAddress),oss.str().c_str());
				strcpy(reinterpret_cast<char*>(SrvRead.sObject[0].aucAddress),AD_UnacknowledgedAlarm);
				SrvRead.sObject[0].usTypeIO = DEVIO_INPUT;
				SrvRead.sObject[0].usState = DEVIO_OK;
				SrvRead.sObject[0].usType = DEVIO_DATA_BOOL;
				SrvRead.sObject[0].sValue.b = blockB->m_data[i].value.b? TRUE:FALSE;
				SrvRead.sObject[0].sTime = m_now;

				DevIOReqSendL( (PSZ) Interface::global().serverName().c_str(),
				DEVIO_RID_UNSOLLICITED_READ,
				&SrvRead,
				usLen,
				DEVIO_PRIORITY_MIDLE_HIGHT);

				DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, &SrvRead);
				
			}
			else if( blockB->m_data[i].usNumData  >= 4000 && blockB->m_data[i].usNumData < 5000 && blockB->m_data[i].byDataType == 1)
			{
				USHORT numRtu =  blockB->m_data[i].usNumData - 4000;
				std::ostringstream oss;
				oss << numRtu;
				if(!Interface::global().bNoUnsollCnx())
					DevIOReqUnsollicitedCall(
						(PSZ) Interface::global().serverName().c_str(),
						blockB->m_data[i].value.b? DEVIO_RID_UNSOLLICITED_CONNECTION : DEVIO_RID_UNSOLLICITED_DISCONNECTION,
						"",
						"",
						(PSZ) oss.str().c_str(),
						""
						);
			}
			else if( blockB->m_data[i].usNumData  >= 5000 && blockB->m_data[i].usNumData < 6000 && blockB->m_data[i].byDataType == 1)
			{
				USHORT numRtu =  blockB->m_data[i].usNumData - 5000;
				DEVIO_SRV_READ SrvRead;
				ULONG usLen = sizeof(DEVIO_SRV_READ);
				memset(&SrvRead,0,sizeof(DEVIO_SRV_READ));
			
				SrvRead.sHeader.usAcces						= DEVIO_ASYNCHRONE;
				SrvRead.sHeader.sStatus.usEquipment			= DEVIO_OK;
				SrvRead.hEquipmentHandle						= DEVIO_NO_HANDLE;
				SrvRead.hBlocHandle							= DEVIO_NO_HANDLE;
				SrvRead.sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
				SrvRead.usBlocTypeIO							= DEVIO_INPUT_OUTPUT;
				SrvRead.sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;
				SrvRead.usNumberOfData = 1;
				strcpy(reinterpret_cast<char*>(SrvRead.aucBlocAddress),AD_DEVICE_STATE);
				std::ostringstream oss;
				oss << numRtu;
				strcpy(reinterpret_cast<char*>(SrvRead.aucEquipmentAddress),oss.str().c_str());
				strcpy(reinterpret_cast<char*>(SrvRead.sObject[0].aucAddress),AD_SecondaryLinkFault);
				SrvRead.sObject[0].usTypeIO = DEVIO_INPUT;
				SrvRead.sObject[0].usState = DEVIO_OK;
				SrvRead.sObject[0].usType = DEVIO_DATA_BOOL;
				SrvRead.sObject[0].sValue.b = blockB->m_data[i].value.b? TRUE:FALSE;
				SrvRead.sObject[0].sTime = m_now;

				DevIOReqSendL( (PSZ) Interface::global().serverName().c_str(),
				DEVIO_RID_UNSOLLICITED_READ,
				&SrvRead,
				usLen,
				DEVIO_PRIORITY_MIDLE_HIGHT);

				DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, &SrvRead);
				
			}
		}
	}

	if(pSrvReadFr1000->usNumberOfData)
	{
		DevIOReqSendL( (PSZ) Interface::global().serverName().c_str(),
				DEVIO_RID_UNSOLLICITED_READ,
				pSrvReadFr1000,
				usLenFr1000,
				DEVIO_PRIORITY_MIDLE_HIGHT);

		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvReadFr1000);
	}

	DevIOMemFree((PCHAR)pSrvReadFr1000);
}

}}