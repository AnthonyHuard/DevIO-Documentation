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
   #pragma warning( disable : 4786 4275 4251)
#endif

#include "DevIOIEPeraxInterface.h"
#include "DevIOIEPeraxActionReadTime.h"
#include <sstream>
#include <time.h>

//-----------------------------------------------------------------------------
// class DevIOIEPeraxActionReadTime
//-----------------------------------------------------------------------------
DevIOIEPeraxActionReadTime::DevIOIEPeraxActionReadTime(
	DevIOAutoRequest<DEVIO_SRV_TIME> timeRequest
	)
	: m_timeRequest(timeRequest)
	, m_active(FALSE)
{
}

std::string DevIOIEPeraxActionReadTime::traceName() const
{
	return "reading time";
}

BOOL DevIOIEPeraxActionReadTime::active()
{
	return m_active;
}

VOID DevIOIEPeraxActionReadTime::clean()
{
	setState( DEVIO_EQUIPMENT_DISCONNECTION );
}


VOID DevIOIEPeraxActionReadTime::start(DevIOIEPeraxEquipment & equipment)
{
	//Verify that the equipment is connected to make transaction
	// Verifier que les conditions de lecture sont remplies
	if ( !equipment.connected() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment not connected");
		setState( DEVIO_EQUIPMENT_DISCONNECTION );
		return;
	}

	if (m_timeRequest->usTypeIO != DEVIO_INPUT &&
		m_timeRequest->usTypeIO != DEVIO_INPUT_OUTPUT)
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad IO Type for input");
		setState( DEVIO_ILLEGAL );
		return;
	}

	//TODO: Format request
	DEVIOIEDLLSENDRECEIVE sSend;
	setReqHeader(equipment, sSend);	
	//Modbus address for Read Time at modbus address			

	//sSend.byModbusAddress = 1;	//static
	sSend.byModbusAddress = equipment.modbusAddress();	//Dynamic

	sSend.byModbusFunction = 3;		//Inface function code here should be 0x4 					
	
	//Starting address =1 , and quantity = 4
	*(PUSHORT)&sSend.abyPDU[0] = 0x1;   //Starting Address always 0x1
	std::swap( sSend.abyPDU[0], sSend.abyPDU[1] );

	*(PUSHORT)&sSend.abyPDU[2] = 4;   //Quality is always 0x4 
	std::swap( sSend.abyPDU[2], sSend.abyPDU[3] );

	sSend.usPDULen = 4;


	// Envoyer la trame de lecture de l'heure
	USHORT usErreur = DevIOIEPeraxInterface::global().getModbusDll( (PSZ) equipment.channelInterface().c_str() ).modbusDllFctSend( &sSend );
	if ( usErreur != DEVIO_OK )
	{
		setState( usErreur );
		return;
	}

	// Indiquer que l'action n'est pas terminée
	m_active = TRUE;
}

VOID DevIOIEPeraxActionReadTime::processEvent(DevIOIEPeraxEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent)
{
	// Indiquer que l'action est terminée
	m_active = FALSE;

	// Erreur dans la couche basse modbus (déja tracée)
	if ( pModbusEvent->sStatus.usEquipment != DEVIO_OK )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n ========Error in the lower layer modbus (already drawn) = %d ============",pModbusEvent->sStatus.usEquipment);
		setState( pModbusEvent->sStatus.usEquipment );
		return;
	}

	// Erreur dans l'équipement distant
	if ( pModbusEvent->byModbusFunction & MODBUS_ERROR_ON_FCT )
	{
		traceModbusError(pModbusEvent);
		setState( DEVIO_NO_OK );
		return;
	}
	
	//m_readWriteRequest->sObject[0].sValue.us =	256 * pModbusEvent->abyPDU[ 1 ] + pModbusEvent->abyPDU[ 2 ];
	
	DEVIO_SRV_TIME *rt = m_timeRequest.data();	
	//Verify that Byte count return Must be 8, so It will read 4 words back
	if(pModbusEvent->abyPDU[0] == 8) {

		//Return the respond data to Devio Studio Exploitation
		//Word1
		rt->sDayTime.usDay = pModbusEvent->abyPDU[ 1 ];		
		rt->sDayTime.usMonth = pModbusEvent->abyPDU[ 2 ];   

		//Word2
		rt->sDayTime.usYear = pModbusEvent->abyPDU[ 3 ] + 2000;   //Formular of + 2000
		rt->sDayTime.usHour = pModbusEvent->abyPDU[ 4 ];

		//Word3
		rt->sDayTime.usMinute = pModbusEvent->abyPDU[ 5 ];
		rt->sDayTime.usSecond = pModbusEvent->abyPDU[ 6 ];

		//Word4
		rt->sDayTime.usNumDayInWeek = pModbusEvent->abyPDU[ 7 ];
		rt->sDayTime.usNumWeekInYear = 0;

		struct tm horoDate;
		horoDate.tm_year = rt->sDayTime.usYear - 1900;
		horoDate.tm_mon = rt->sDayTime.usMonth - 1;
		horoDate.tm_mday = rt->sDayTime.usDay;
		horoDate.tm_hour = rt->sDayTime.usHour;
		horoDate.tm_min = rt->sDayTime.usMinute;
		horoDate.tm_sec = rt->sDayTime.usSecond;
		horoDate.tm_wday = rt->sDayTime.usNumDayInWeek;
		horoDate.tm_isdst = -1;
		rt->sTime.usMs = 0;
		rt->sTime.ulTimeT = (ULONG)mktime(&horoDate);
	}
	else{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Invalid data in respond");
		setState( DEVIO_NO_OK );
		return;
	}

	setState( DEVIO_OK );
}

VOID DevIOIEPeraxActionReadTime::setState(USHORT usState)
{
	m_timeRequest->usState = usState;
	DevIOGetTime( &m_timeRequest->sTime );
}