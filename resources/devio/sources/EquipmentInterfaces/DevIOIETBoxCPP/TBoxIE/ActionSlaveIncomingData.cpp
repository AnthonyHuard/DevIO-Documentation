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
   #pragma warning( disable : 4275 4786 4503 4251 )
#endif

#include "TBoxIE/ActionSlaveIncomingData.h"
#include "TBoxIE/Equipment.h"
#include "TBoxIE/interface.h"
#include "TBoxIE/Error.h"
#include "DevIOKitTrace.h"
#include "TComm.h"
#include "DevIOKitTime.h"

bool operator<(const DEVIO_SRV_READ &lhs,const DEVIO_SRV_READ &rhs)
{
	return true;
}


namespace DevIO { namespace TBoxIE {


// class ActionIdent
	ActionSlaveIncomingData::ActionSlaveIncomingData(Equipment & equipment,DWORD adwNumber,PCHAR a_pszData, std::string channelInterface )
	: Action( equipment )
{
	m_strBuffer.append(a_pszData,adwNumber);
	m_channelInterface.append(channelInterface);
}

std::string ActionSlaveIncomingData::traceName() const
{
	return "Action receive unsollicited Data";
}

Action::Result ActionSlaveIncomingData::start()
{
	m_equipment.m_UnsollBuffer.append(m_strBuffer);
	bool bFounddataStream;
	do
	{
		bFounddataStream = false;
		if(m_equipment.m_UnsollBuffer.size() >= 6)
		{
			BYTE datasize = m_equipment.m_UnsollBuffer[5];
			BYTE streamsize = datasize + 6;
			if(m_equipment.m_UnsollBuffer.size() >= streamsize)
			{
				bFounddataStream = true;
			}
			if(bFounddataStream)
			{
				AnalyseTrame(m_equipment.m_UnsollBuffer.substr(0,streamsize));
				m_equipment.m_UnsollBuffer.erase(0,streamsize);
			}
		}
	}while(bFounddataStream);

	if(!m_equipment.EqAddWhenSlave.empty())
	{
		while(!m_equipment.m_UnsollDatas.empty())
		{
			std::set <DEVIO_SRV_READ>::iterator itUnsolData;
			itUnsolData = m_equipment.m_UnsollDatas.begin();
			m_equipment.sendUnsollData(*itUnsolData);
			m_equipment.m_UnsollDatas.erase(itUnsolData);
			
		}
	}
	return Completed;
}

void ActionSlaveIncomingData::AnalyseTrame(std::string stream)
{
	DEVIO_SRV_READ UnsollData;
	std::string streamReponse;
	streamReponse.append(stream);
	memset(&UnsollData,0,sizeof(DEVIO_SRV_READ));
	UnsollData.usNumberOfData = 1;
	DevIOTime now = DevIOTime::now();
	UnsollData.sObject[0].sTime = now;

	USHORT usDataAdresse;
	usDataAdresse = (256*((CHAR)stream[8])) +((CHAR)stream[9]);
	BOOL bDataCreate = FALSE;
	switch((UCHAR)stream[7])
	{
		case 5:
			sprintf((PSZ)UnsollData.sObject[0].aucAddress,"DIG(%d)",usDataAdresse); 
			UnsollData.sObject[0].usType = DEVIO_OBJECTS_LOGICAL;
			if(((UCHAR)stream[10]) == 0xFF)
				UnsollData.sObject[0].sValue.b = TRUE;
			else
				UnsollData.sObject[0].sValue.b = FALSE;
			bDataCreate=TRUE;
		break;
		case 6:
			sprintf((PSZ)UnsollData.sObject[0].aucAddress,"ANA16(%d)",usDataAdresse); 
			UnsollData.sObject[0].usType = DEVIO_OBJECTS_INTEGER;
			    UnsollData.sObject[0].sValue.us = 256*((UCHAR)stream[10]) + ((UCHAR) stream[11]) ;
			bDataCreate=TRUE;
		break;
		case 16:
			sprintf((PSZ)UnsollData.sObject[0].aucAddress,"ANA32(%d)",usDataAdresse); 
			UnsollData.sObject[0].usType = DEVIO_OBJECTS_INTEGER;
			USHORT usLen;
			usLen = 256*stream[10] + stream[11] ;
			if(usLen == 2)
			{
				UnsollData.sObject[0].sValue.ul =  0x1000000*((UCHAR)stream[13])+0x10000*((UCHAR)stream[14])+ (0x100)*((UCHAR)stream[15]) + ((UCHAR)stream[16]) ;
				bDataCreate=TRUE;
				streamReponse.erase(12);

			}
			else
			{
				//NACK
				streamReponse[7] = (CHAR)(((UCHAR)streamReponse[7]) + 0x80);
			}
		break;
		default:
			//NACK de toute autre demande!
			streamReponse[7] = (UCHAR)(((UCHAR)streamReponse[7]) + 0x80);
		break;
	}
	if(bDataCreate)
	{
		m_equipment.m_UnsollDatas.insert(UnsollData);
	}

	BYTE* pbyData = new BYTE[streamReponse.size()];
	if(pbyData )
	{
		streamReponse.copy((PCHAR) pbyData,streamReponse.size());
		
		DevIOLnkSend(  (PSZ)m_channelInterface.c_str(),		// IC
					   (PSZ)m_equipment.id.equipmentAddress.c_str(),// canal
					   (PSZ)m_equipment.id.equipmentCallAddress.c_str(),//pCtxChannel->aucCallAddress,
					   DEVIO_RID_SEND_WITH_NO_ACK,		
					   streamReponse.size(), // longueur des data
					   pbyData, // Data a transmettre
					   0L);
		delete(pbyData);
	}
	

}

}}