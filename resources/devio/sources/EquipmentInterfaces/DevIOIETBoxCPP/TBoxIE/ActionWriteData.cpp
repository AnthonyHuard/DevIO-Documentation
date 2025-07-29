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
#include "TBoxIE/ActionWriteData.h"
#include "TBoxIE/Equipment.h"
#include "TBoxIE/interface.h"
#include "TBoxIE/Error.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace TBoxIE {

ActionWriteData::ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> WriteDataRequest)
	: Action( equipment )
	, m_WriteDataRequest( WriteDataRequest )
	, pnData(0)
	, pszValue(0)
{
}
ActionWriteData::~ActionWriteData()
{
	if(pnData)
		delete pnData;
	if(pszValue)
		delete pszValue;
}
std::string ActionWriteData::traceName() const
{
	return "Write Data";
}

void ActionWriteData::clean()
{
	m_TCommWriteTextThread.wait();
	m_TCommWriteAbsoluteThread.wait();
	Action::clean();
	setAllDataState( m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION );
}

Action::Result ActionWriteData::start()
{

	//recherche ou création du alternate channel
	FileAlternateChannelId AlternateChannelId(	m_WriteDataRequest->sHeader.aucChannelInterface,
												m_WriteDataRequest->sHeader.aucChannelAddress,
												m_WriteDataRequest->aucEquipmentCallAddress);
	FileAlternateChannelAutoErasePtr AltChannel = Interface::global().AlternateChannels.find(AlternateChannelId);
	if(!AltChannel)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionReadData not found alternateChannel for:[%s]")%AlternateChannelId;
		setAllDataState( DEVIO_SYSTEM_ERROR );
		return Failed;
	}
	if( !AltChannel->IsConnect())
		m_equipment.setConnected(false);
	if ( !checkEquipmentConnected() )
	{
		setAllDataState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	hFileInUse = AltChannel->m_hFile;

	std::string Address;
	if((m_WriteDataRequest->usNumberOfData > 1)||(strcmp((PCHAR) m_WriteDataRequest->aucBlocAddress,"") != 0))
		Address = (PCSTR) m_WriteDataRequest->aucBlocAddress;
	else
		Address = (PCSTR) m_WriteDataRequest->sObject[0].aucAddress;

	if(Address.find(Interface::global().parameters[ Interface::ParamIODigital ].key)!= std::string::npos)
	{
		nType = TCOMM_IO_DIGITAL;
	}
	else if(Address.find(Interface::global().parameters[ Interface::ParamIOAnalog16 ].key)!= std::string::npos)
	{
		nType = TCOMM_IO_ANALOG16;
	}
	else if(Address.find(Interface::global().parameters[ Interface::ParamIOAnalog32 ].key)!= std::string::npos)
	{
		nType = TCOMM_IO_ANALOG32;
	}
	else if(Address.find(Interface::global().parameters[ Interface::ParamIOText ].key)!= std::string::npos)
	{
		if(!prepareWriteText())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionWriteData prepareWriteText fail for Object:%s")%Address;
			setAllDataState( DEVIO_BAD_CONFIG );
			return Failed;
		}
		if(!Interface::global().findTCommRegisterInAdd(Address,(PULONG) &nAddress))
		{	
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionWRITE Data unknown the register in:%s")%Address;
			setAllDataState( DEVIO_BAD_CONFIG );
			return Failed;
		}
		m_TCommWriteTextThread.start(this, &ActionWriteData::processingTCommWriteText);
		return StillActive;
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionReadData unknown type of register:%s")%Address;
		setAllDataState( DEVIO_NOT_SUPPORTED );
		return Failed;
	}

	if(!Interface::global().findFirstTCommRegister(m_WriteDataRequest.data(),&nAddress,DEVIO_INPUT)) 
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nError in findFirstTCommRegister :%s")%Address;
		setAllDataState( DEVIO_BAD_CONFIG );
		return Failed;
	}
	if(!Interface::global().findLengthOfBlockTCommRegister(m_WriteDataRequest.data(),nType,nAddress,&nLength,DEVIO_INPUT))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nError in findLengthOfBlockTCommRegister :%s")%Address;
		setAllDataState( DEVIO_BAD_CONFIG );
		return Failed;
	}

	pnData = new int[nLength];
	memset(pnData,0,nLength);
	if(!setAllDataToWrite())
		return Failed;
	
	m_TCommWriteAbsoluteThread.start(this, &ActionWriteData::processingTCommWriteAbsolute);
	
	return StillActive;
}

Action::Result ActionWriteData::processEvent(const EventEndFunction & event)
{

	if(!event.bRet)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\nERROR ActionWriteData::processEvent=> NOT OK for[%s]\n")% m_equipment.id;
		setAllDataState( Interface::global().ErrorTCommToDevIO(event.ErrorCode)  );
		return Failed;
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionWriteData::processEvent=> OK for[%s]") % m_equipment.id;
		setAllDataState( DEVIO_OK );
		return Completed;
	}

}

DWORD ActionWriteData::processingTCommWriteAbsolute(LPVOID unused)
{

	BOOL bRet=FALSE;
	ULONG ulErrorCode=0;
	try{
		bRet = TCommWriteAbsolute(hFileInUse,
							m_equipment.nStation,
							nType,
							nAddress,
							nLength,
							pnData,
							m_equipment.bPSTN);
		if(!bRet)
		{
			ulErrorCode=GetLastError();
			throw ErrorTComm( ulErrorCode, "for TCommWriteAbsolute CTX[%s]" )% m_equipment.id;
		}
	}
	catch ( Error & e )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n%s") % e;
	}
	Interface::global().eventManager.pushEvent(
		new EventEndFunction( m_equipment.id, bRet,ulErrorCode )
		); 
	DevIO::kit::ScreenMsg(DEVIO_SCR_WHITE, "\n pushEvent EventEndFunction");
	return 0;
}
DWORD ActionWriteData::processingTCommWriteText(LPVOID unused)
{

	BOOL bRet=FALSE;
	ULONG ulErrorCode=0;
	try{
		bRet = TCommWriteText(hFileInUse,
							m_equipment.nStation,
							nAddress,
							(const char*) pszValue,
							cCharsToWrite,
							m_equipment.bPSTN);
		if(!bRet)
		{
			ulErrorCode=GetLastError();
			throw ErrorTComm( ulErrorCode, "for TCommWriteText CTX[%s]" )% m_equipment.id;
		}
	}
	catch ( Error & e )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n%s") % e;
	}
	Interface::global().eventManager.pushEvent(
		new EventEndFunction( m_equipment.id, bRet ,ulErrorCode)
		);
	DevIO::kit::ScreenMsg(DEVIO_SCR_WHITE, "\n pushEvent EventEndFunction");
	return 0;
}
bool ActionWriteData::prepareWriteText(void)
{
	if(m_WriteDataRequest->sObject[0].usType == DEVIO_DATA_ARRAY)
	{
		if(	(m_WriteDataRequest->sObject[0].sValue.sBuffer.usObjectType == DEVIO_DATA_BYTE)||
			(m_WriteDataRequest->sObject[0].sValue.sBuffer.usObjectType == DEVIO_DATA_UCHAR)||
			(m_WriteDataRequest->sObject[0].sValue.sBuffer.usObjectType == DEVIO_DATA_CHAR)	)
		{
			if(m_WriteDataRequest->sObject[0].sValue.sBuffer.usLengthMax > TCOMM_IO_TEXT_MAX_LEN)
				return false;
			cCharsToWrite = m_WriteDataRequest->sObject[0].sValue.sBuffer.usLength;
			pszValue = new char[cCharsToWrite];
			memcpy(pszValue,m_WriteDataRequest->sObject[0].sValue.sBuffer.pvData,cCharsToWrite);
			return true;
		}
	}
	else if(m_WriteDataRequest->sObject[0].usType == DEVIO_DATA_STRING)
	{
		if(m_WriteDataRequest->sObject[0].sValue.sBuffer.usLengthMax/2 > TCOMM_IO_TEXT_MAX_LEN)
				return false;
		cCharsToWrite = m_WriteDataRequest->sObject[0].sValue.sBuffer.usLength/2;
		pszValue = new char[cCharsToWrite];
		PSHORT pshortValue = (PSHORT) m_WriteDataRequest->sObject[0].sValue.sBuffer.pvData;
		for(unsigned short usCmp=0;usCmp < (m_WriteDataRequest->sObject[0].sValue.sBuffer.usLength/2);usCmp++)
		{
			pszValue[usCmp] = (char) pshortValue[usCmp];
		}
		return true;

	}

	return false;
}

void ActionWriteData::setAllDataState(USHORT usState)
{
	DevIOTime now = DevIOTime::now();

	for ( USHORT usDataIndex = 0; usDataIndex < m_WriteDataRequest->usNumberOfData; usDataIndex++ )
	{
		m_WriteDataRequest->sObject[usDataIndex].usState = usState;
		m_WriteDataRequest->sObject[usDataIndex].sTime = now;
	}
}

BOOL ActionWriteData::setAllDataToWrite(void)
{
	DevIOTime now = DevIOTime::now();
	ULONG ulStart= (ULONG) nAddress;
	ULONG ulFin = (ULONG) nLength;

	for ( USHORT usDataIndex = 0; usDataIndex < m_WriteDataRequest->usNumberOfData; usDataIndex++ )
	{
		if(m_WriteDataRequest->sObject[usDataIndex].usTypeIO != DEVIO_INPUT)
		{
			m_WriteDataRequest->sObject[usDataIndex].sTime = now;
			ULONG ulRegister;
			if(!Interface::global().findTCommRegisterInAdd(std::string((PCHAR )m_WriteDataRequest->sObject[usDataIndex].aucAddress),&ulRegister))
			{
				m_WriteDataRequest->sObject[usDataIndex].usState = DEVIO_BAD_OBJECT;
				m_WriteDataRequest->sObject[usDataIndex].sTime = now;
				return FALSE;
			}
			else
			{
				
				if(ulRegister < ulStart)
				{
					m_WriteDataRequest->sObject[usDataIndex].usState = DEVIO_TOO_SMALL;
					m_WriteDataRequest->sObject[usDataIndex].sTime = now;
					return FALSE;
				}
				else
				{
					ULONG ulOffSet= (ulRegister - ulStart);
					if(nType == TCOMM_IO_ANALOG32)
						ulOffSet = ulOffSet/2;
					if(ulOffSet > ulFin)
					{
						m_WriteDataRequest->sObject[usDataIndex].usState = DEVIO_TOO_SMALL;
						m_WriteDataRequest->sObject[usDataIndex].sTime = now;
						return FALSE;
					}
					else
					{
						switch(m_WriteDataRequest->sObject[usDataIndex].usType)
						{
							case	DEVIO_DATA_BOOL:		
							case	DEVIO_DATA_BYTE:
							case	DEVIO_DATA_UCHAR:
							case	DEVIO_DATA_CHAR:
							case	DEVIO_DATA_USHORT:
							case	DEVIO_DATA_SHORT:
							case	DEVIO_DATA_UINT:
							case	DEVIO_DATA_INT:
							case	DEVIO_DATA_ULONG:
							case	DEVIO_DATA_LONG:
							case	DEVIO_DATA_FLOAT:
							case	DEVIO_DATA_DOUBLE:
								pnData[ulOffSet] = m_WriteDataRequest->sObject[usDataIndex].sValue.i;  //on profite de notre union
							break;
							default:
								m_WriteDataRequest->sObject[usDataIndex].usState = DEVIO_NOT_SUPPORTED;
								m_WriteDataRequest->sObject[usDataIndex].sTime = now;
							return FALSE;
						}
						
					}
				}
			}
			
		}

	}
	return TRUE;
}

} }