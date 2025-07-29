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
#include "TBoxIE/ActionReadData.h"
#include "TBoxIE/Equipment.h"
#include "TBoxIE/interface.h"
#include "TBoxIE/Error.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace TBoxIE {

ActionReadData::ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> ReadDataRequest)
	: Action( equipment )
	, m_ReadDataRequest( ReadDataRequest )
	, pnData(0)
	, pszValue(0)
	, bTextFunction(false)
{
}
ActionReadData::~ActionReadData()
{
	if(pnData)
		delete pnData;
	if(pszValue)
		delete pszValue;
}

std::string ActionReadData::traceName() const
{
	return "Read Data";
}

void ActionReadData::clean()
{
	m_TCommReadAbsoluteThread.wait();
	m_TCommReadTextThread.wait();
	Action::clean();
	setAllDataState( m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION );
}

Action::Result ActionReadData::start()
{
	
	//recherche ou création du alternate channel
	FileAlternateChannelId AlternateChannelId(	m_ReadDataRequest->sHeader.aucChannelInterface,
												m_ReadDataRequest->sHeader.aucChannelAddress,
												m_ReadDataRequest->aucEquipmentCallAddress);	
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
	if((m_ReadDataRequest->usNumberOfData > 1)||(strcmp((PCHAR) m_ReadDataRequest->aucBlocAddress,"") != 0))
		Address = (PCSTR) m_ReadDataRequest->aucBlocAddress;
	else
		Address = (PCSTR) m_ReadDataRequest->sObject[0].aucAddress;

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
		if(!prepareReadText())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionReadData prepareReadText fail fo Object:%s")%Address;
			setAllDataState( DEVIO_BAD_CONFIG );
			return Failed;
		}
		if(!Interface::global().findTCommRegisterInAdd(Address,(PULONG) &nAddress))
		{	
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionReadData unknown the register in:%s")%Address;
			setAllDataState( DEVIO_BAD_CONFIG );
			return Failed;
		}
		bTextFunction = true;
		m_TCommReadTextThread.start(this, &ActionReadData::processingTCommReadText);
		return StillActive;
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionReadData unknown type of register:%s")%Address;
		setAllDataState( DEVIO_NOT_SUPPORTED );
		return Failed;
	}

	if(!Interface::global().findFirstTCommRegister(m_ReadDataRequest.data(),&nAddress,DEVIO_OUTPUT)) 
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionReadData unknown the number of the register:%s")%Address;
		setAllDataState( DEVIO_BAD_CONFIG );
		return Failed;
	}
	if(!Interface::global().findLengthOfBlockTCommRegister(m_ReadDataRequest.data(),nType,nAddress,&nLength,DEVIO_OUTPUT))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionReadData :%s")%Address;
		setAllDataState( DEVIO_BAD_CONFIG );
		return Failed;
	}

	pnData = new int[nLength];

	
	m_TCommReadAbsoluteThread.start(this, &ActionReadData::processingTCommReadAbsolute);
	
	return StillActive;
}

Action::Result ActionReadData::processEvent(const EventEndFunction & event)
{

	if(!event.bRet)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\nERROR ActionReadData::processEvent=> NOT OK for[%s]\n")% m_equipment.id;	
		setAllDataState( Interface::global().ErrorTCommToDevIO(event.ErrorCode) );
		return Failed;
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionReadData::processEvent=> OK for[%s]") % m_equipment.id;
		if(bTextFunction)
			setDataWithReadText();
		else
			setAllDataWithReadValues();
		return Completed;
	}

}

DWORD ActionReadData::processingTCommReadAbsolute(LPVOID unused)
{

	BOOL bRet=FALSE;
	ULONG ulErrorCode=0;
	try{
		bRet = TCommReadAbsolute(hFileInUse,
							m_equipment.nStation,
							nType,
							nAddress,
							nLength,
							pnData,
							m_equipment.bPSTN);
		if(!bRet)
		{
			ulErrorCode = GetLastError();
			throw ErrorTComm( ulErrorCode, "for TCommReadAbsolute CTX[%s]" )% m_equipment.id;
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
DWORD ActionReadData::processingTCommReadText(LPVOID unused)
{

	BOOL bRet=FALSE;
	ULONG ulErrorCode=0;
	try{
		bRet = TCommReadText(hFileInUse,
							m_equipment.nStation,
							nAddress,
							pszValue,
							cCharsToRead,
							m_equipment.bPSTN);
		if(!bRet)
		{
			ulErrorCode = GetLastError();
			throw ErrorTComm( GetLastError(), "for TCommReadText CTX[%s]" )% m_equipment.id;
		}
	}
	catch ( Error & e )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n%s") % e;
	}
	Interface::global().eventManager.pushEvent(
		new EventEndFunction( m_equipment.id, bRet,ulErrorCode)
		);
	DevIO::kit::ScreenMsg(DEVIO_SCR_WHITE, "\n pushEvent EventEndFunction");
	return 0;
}

bool ActionReadData::prepareReadText(void)
{
	if(m_ReadDataRequest->sObject[0].usType == DEVIO_DATA_ARRAY)
	{
		if(	(m_ReadDataRequest->sObject[0].sValue.sBuffer.usObjectType == DEVIO_DATA_BYTE)||
			(m_ReadDataRequest->sObject[0].sValue.sBuffer.usObjectType == DEVIO_DATA_UCHAR)||
			(m_ReadDataRequest->sObject[0].sValue.sBuffer.usObjectType == DEVIO_DATA_CHAR)	)
		{
			if(m_ReadDataRequest->sObject[0].sValue.sBuffer.usLengthMax > TCOMM_IO_TEXT_MAX_LEN)
				return false;
			cCharsToRead = m_ReadDataRequest->sObject[0].sValue.sBuffer.usLengthMax;
			pszValue = new char[cCharsToRead];
			return true;
		}
	}
	else if(m_ReadDataRequest->sObject[0].usType == DEVIO_DATA_STRING)
	{
		if(m_ReadDataRequest->sObject[0].sValue.sBuffer.usLengthMax/2 > TCOMM_IO_TEXT_MAX_LEN)
			return false;
		cCharsToRead = m_ReadDataRequest->sObject[0].sValue.sBuffer.usLengthMax/2;
		pszValue = new char[cCharsToRead];
		return true;
		
	}
	return false;
}

void ActionReadData::setAllDataState(USHORT usState)
{
	DevIOTime now = DevIOTime::now();

	for ( USHORT usDataIndex = 0; usDataIndex < m_ReadDataRequest->usNumberOfData; usDataIndex++ )
	{
		m_ReadDataRequest->sObject[usDataIndex].usState = usState;
		m_ReadDataRequest->sObject[usDataIndex].sTime = now;
	}
}
void ActionReadData::setDataWithReadText(void)
{
	DevIOTime now = DevIOTime::now();
	m_ReadDataRequest->sObject[0].sTime = now;
	m_ReadDataRequest->sObject[0].usState = DEVIO_OK;
	if(m_ReadDataRequest->sObject[0].usType != DEVIO_DATA_STRING)
	{
		m_ReadDataRequest->sObject[0].sValue.sBuffer.usLength = static_cast<USHORT>(min(strlen(pszValue),m_ReadDataRequest->sObject[0].sValue.sBuffer.usLengthMax));
		memcpy(m_ReadDataRequest->sObject[0].sValue.sBuffer.pvData,pszValue,m_ReadDataRequest->sObject[0].sValue.sBuffer.usLength);
	}
	else
	{
		m_ReadDataRequest->sObject[0].sValue.sBuffer.usLength = static_cast<USHORT>(min((strlen(pszValue)*2),m_ReadDataRequest->sObject[0].sValue.sBuffer.usLengthMax));
		PSHORT pshortValue = (PSHORT) m_ReadDataRequest->sObject[0].sValue.sBuffer.pvData;
		for(unsigned short usCmp=0;usCmp < (m_ReadDataRequest->sObject[0].sValue.sBuffer.usLength/2);usCmp++)
		{
			pshortValue[usCmp] = (USHORT) pszValue[usCmp];
		}

	}
}
void ActionReadData::setAllDataWithReadValues(void)
{
	DevIOTime now = DevIOTime::now();
	ULONG ulStart= (ULONG) nAddress;
	ULONG ulFin = (ULONG) nLength;

	for ( USHORT usDataIndex = 0; usDataIndex < m_ReadDataRequest->usNumberOfData; usDataIndex++ )
	{
		if(m_ReadDataRequest->sObject[usDataIndex].usTypeIO != DEVIO_OUTPUT)
		{
			m_ReadDataRequest->sObject[usDataIndex].sTime = now;
			ULONG ulRegister;
			if(!Interface::global().findTCommRegisterInAdd(std::string((PCHAR )m_ReadDataRequest->sObject[usDataIndex].aucAddress),&ulRegister))
			{
				m_ReadDataRequest->sObject[usDataIndex].usState = DEVIO_BAD_OBJECT;
			}
			else
			{
				
				if(ulRegister < ulStart)
				{
					m_ReadDataRequest->sObject[usDataIndex].usState = DEVIO_TOO_SMALL;
				}
				else
				{
					ULONG ulOffSet= (ulRegister - ulStart);
					if(nType == TCOMM_IO_ANALOG32)
						ulOffSet = ulOffSet/2;
					if(ulOffSet > ulFin)
						m_ReadDataRequest->sObject[usDataIndex].usState = DEVIO_TOO_SMALL;
					else
					{
						m_ReadDataRequest->sObject[usDataIndex].sValue.i = pnData[ulOffSet]; //on profite de notre union
						m_ReadDataRequest->sObject[usDataIndex].usState = DEVIO_OK;
					}
				}
			}
			
		}

	}

}

} }