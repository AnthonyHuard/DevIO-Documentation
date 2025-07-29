#ifdef _MSC_VER
   #pragma warning( disable : 4786 4251 4275)
#endif

#include "DevIOIEPeraxIdentification.h"
#include "DevIOIEPeraxEquipments.h"
#include "DevIOIEPeraxInterface.h"
#include <time.h> 


//-----------------------------------------------------------------------------
// class DevIOIEPeraxIdentification
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------
// Constructure
DevIOIEPeraxIdentification::DevIOIEPeraxIdentification()
:	m_active( FALSE )
{
}

BOOL DevIOIEPeraxIdentification::active()
{
	return m_active;
}

//-----------------------------------------------------------------------------------------
// Send Perax signal for 0x93 for 10 times
VOID DevIOIEPeraxIdentification::sendPeraxSignal( DevIOIEPeraxEquipment & equipment ) {

	DEVIOIEDLLSENDRECEIVE sSend;
	setReqHeader( equipment, sSend );

	//Add a delay time : 1s between connection and beginning of identification sequence
	Sleep(1000);

	sSend.byModbusAddress = equipment.modbusAddress();			    
	sSend.byModbusFunction = 0;

	memset( sSend.abyPDU, 0x93, 10 );
	sSend.usPDULen = 10;

	DevIOScreenMsg(DEVIO_SCR_BLUE, "\n Sending Perax identification signal (10 times $93)");
	m_state = e_WaitingModbusAddress;					
	//send request
	USHORT usErreur = DevIOIEPeraxInterface::global().getModbusDll( (PSZ) equipment.channelInterface().c_str() ).modbusDllFctSend( &sSend );
	//Verify that the same is successful sent
	if( usErreur != DEVIO_OK ){
		m_state = e_ErrorIdentification;
	}	
}

VOID DevIOIEPeraxIdentification::checkModbusAddress( DevIOIEPeraxEquipment &equipment, PDEVIOIEDLLSENDRECEIVE psReceive ) {
	///////////////////////////////////////////////////////////////////////////
	//verify that there are 10 identical char in psReceive->abyPDU ( psReceive->usPDULen == 10 )	
	//verify that the first char is identical to the equipement modbus address ( if available, not during incoming call )			
	///////////////////////////////////////////////////////////////////////////
	m_state = e_ErrorIdentification;
	if ( psReceive->sStatus.usChannel == DEVIO_OK )
	{
		if ( psReceive->sStatus.usEquipment == DEVIO_OK )
		{
			if ( psReceive->usPDULen >= 10 ) {
				for ( int i = 1; i < psReceive->usPDULen; ++i ) {
					if ( psReceive->abyPDU[i] != psReceive->abyPDU[0] ) {
						m_state = e_ErrorIdentification;
						return;
					}
				}
				if ( equipment.modbusAddress() == 0 ) {
					equipment.modbusAddress( psReceive->abyPDU[0] );
					DevIOScreenMsg( DEVIO_SCR_BLUE, "\n Modbus address read from station : %u\n",equipment.modbusAddress() );
				}
				if ( psReceive->abyPDU[0] != psReceive->abyPDU[0] ) {
					DevIOScreenMsg( DEVIO_SCR_RED, "\n Modbus address read from station (%u) doesn't match config (%d)\n",psReceive->abyPDU[0], equipment.modbusAddress() );
					return;
				}
			} else {
				DevIOScreenMsg( DEVIO_SCR_RED, "\n PDU length not correct. 10 expected, %u received", psReceive->usPDULen );
				return;
			}

			DevIOScreenMsg(DEVIO_SCR_WHITE, "\n Now waiting for identification" );
			m_state = e_WaitingIdentification;
		}
	}
}

//-----------------------------------------------------------------------------------------
// Send request to read 8 words at address 0x8000
VOID DevIOIEPeraxIdentification::sendIdentificationRequest( DevIOIEPeraxEquipment &equipment ) {

	DEVIOIEDLLSENDRECEIVE sSend;
	setReqHeader( equipment, sSend );

	// Delay Time 
	Sleep(1000);

   //send a read request for 8 words, beginning at $8000
	sSend.byModbusAddress = equipment.modbusAddress();		
	sSend.byModbusFunction = 3;	
    
	// Starting Address
	*(PUSHORT)&sSend.abyPDU[0] = 0x8000;
	std::swap( sSend.abyPDU[0], sSend.abyPDU[1] );
	// Quantity
	*(PUSHORT)&sSend.abyPDU[2] = 8;
	std::swap( sSend.abyPDU[2], sSend.abyPDU[3] );
	sSend.usPDULen = 4; 	
	//send request
	USHORT usErreur = DevIOIEPeraxInterface::global().getModbusDll( (PSZ) equipment.channelInterface().c_str() ).modbusDllFctSend( &sSend );
	DevIOScreenMsg(DEVIO_SCR_BLUE, "\n\n Sending request for 8 words, beginning at $8000\n");

	m_state = e_WaitingIdentification;
	if ( usErreur != DEVIO_OK ) {
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Cannot read data at address $8000");
		m_state = e_ErrorIdentification;
	}
}

VOID DevIOIEPeraxIdentification::checkIdentification( DevIOIEPeraxEquipment &equipment, PDEVIOIEDLLSENDRECEIVE psReceive ) {
	//verify the model type is the same than the one configured in the equipment ( if available, not during incoming call )		
	//Calculate type of satellite at address 0x8007
	//Word 8
	m_state = e_ErrorIdentification;
	if ( psReceive->sStatus.usChannel == DEVIO_OK )
	{
		if ( psReceive->sStatus.usEquipment == DEVIO_OK )
		{
			DevIOIEPeraxEquipment::PeraxDeviceType deviceType = DevIOIEPeraxEquipment::e_Unknown;
			UCHAR eqConnectedTo = psReceive->abyPDU[16];
			switch ( eqConnectedTo ) {
				case '4':
					deviceType = DevIOIEPeraxEquipment::e_P200V4;
					DevIOScreenMsg(DEVIO_SCR_BLUE, "\n Identifying P200V4");
					break;
				case 'A':
					deviceType = DevIOIEPeraxEquipment::e_P200XM;
					DevIOScreenMsg(DEVIO_SCR_BLUE, "\n Identifying P200XM");
					break;
				case 'C':
					deviceType = DevIOIEPeraxEquipment::e_P16XT;
					DevIOScreenMsg(DEVIO_SCR_BLUE, "\n Identifying P16XT");
					break;
				case 'D':
					deviceType = DevIOIEPeraxEquipment::e_P400XI;
					DevIOScreenMsg(DEVIO_SCR_BLUE, "\n Identifying P400XI");
					break;
				default:
					DevIOScreenMsg(DEVIO_SCR_RED, "\n Unknown device type %c",eqConnectedTo);
					return;
			}
			if ( equipment.peraxDeviceType() != DevIOIEPeraxEquipment::e_Unknown && equipment.peraxDeviceType() != deviceType ) {
				DevIOScreenMsg( DEVIO_SCR_RED, "\n Device type (%c) does not match config", eqConnectedTo );
				m_state = e_ErrorIdentification;
				return;
			}

			equipment.peraxDeviceType( deviceType );
			m_state = e_WaitingName;
		}
	}
}

//-----------------------------------------------------------------------------------------
// Send Request to read 12 or 11 for Station name depend on device type
VOID DevIOIEPeraxIdentification::sendStationNameRequest( DevIOIEPeraxEquipment &equipment ) {

	DEVIOIEDLLSENDRECEIVE sSend;
	setReqHeader( equipment, sSend );

	m_state = e_WaitingName;	

	if ( equipment.peraxDeviceType() == DevIOIEPeraxEquipment::e_P400XI ||
		equipment.peraxDeviceType() == DevIOIEPeraxEquipment::e_P200XM ) { 
		//depending on the model Type, end a read request for n words at $2d00 ( n = 12 for p400, n = 11 for p200, no name for p16 )		
		sSend.byModbusAddress = equipment.modbusAddress();		
		sSend.byModbusFunction = 3;	
	    
		// Starting Address
	   *(PUSHORT)&sSend.abyPDU[0] = 0x2D00;
		std::swap( sSend.abyPDU[0], sSend.abyPDU[1] );			
		
		// Quantity
		switch( equipment.peraxDeviceType() ) {
			case DevIOIEPeraxEquipment::e_P400XI:
				*(PUSHORT)&sSend.abyPDU[2] = 12;
				std::swap( sSend.abyPDU[2], sSend.abyPDU[3] );
				break;
			case DevIOIEPeraxEquipment::e_P200V4:
			case DevIOIEPeraxEquipment::e_P200XM:
				*(PUSHORT)&sSend.abyPDU[2] = 11;
				std::swap( sSend.abyPDU[2], sSend.abyPDU[3] );
				break;
		}			
		sSend.usPDULen = 4; 	
		//send request
		USHORT usErreur = DevIOIEPeraxInterface::global().getModbusDll( (PSZ) equipment.channelInterface().c_str() ).modbusDllFctSend( &sSend );
		if ( usErreur != DEVIO_OK ) {
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Cannot read data at address $2D00");
			m_state = e_ErrorIdentification;
		}
	}
	else if ( equipment.peraxDeviceType() == DevIOIEPeraxEquipment::e_P16XT ||
		equipment.peraxDeviceType() == DevIOIEPeraxEquipment::e_P200V4 ) {
		m_state = e_IdentificationDone;
	}
	else {
		m_state = e_ErrorIdentification;
	}
}

//-----------------------------------------------------------------------------------------
//Check the station name and make sure that Identification sequence is successful
VOID DevIOIEPeraxIdentification::checkStationName( DevIOIEPeraxEquipment &equipment, PDEVIOIEDLLSENDRECEIVE psReceive, bool scadaCall ) {

	m_state = e_ErrorIdentification;
	if ( psReceive->sStatus.usChannel == DEVIO_OK )
	{
		if ( psReceive->sStatus.usEquipment == DEVIO_OK )
		{
			m_state = e_IdentificationDone;
			switch ( equipment.peraxDeviceType() ) {
				case DevIOIEPeraxEquipment::e_P400XI:
					if (!scadaCall) {
						//compare pModbusEvent->abyPDU[1] to abyPDU[12*2 + 1] with equipment.equipmentAddress()
						//verify that the name is the same as the equipement address
						if (psReceive->usPDULen == (12 * 2 + 1)) {
							char receivedName[12 * 2 + 1];
							memcpy(receivedName, (CHAR*)(1 + psReceive->abyPDU), 12 * 2);
							receivedName[12 * 2] = 0;
							std::string sStationNameRequest = equipment.equipmentAddress(); //Station Name request from Devio

							if (!sStationNameRequest.compare(receivedName)) {
								DevIOScreenMsg(DEVIO_SCR_BLUE, "\n P400XI Station Name match");
							}
							else {
								DevIOScreenMsg(DEVIO_SCR_RED, "\n P400XI Station Name(%s) does not match config (%s)", receivedName, sStationNameRequest.c_str());
								m_state = e_ErrorIdentification; //Error Occur
							}
						}
						else {
							m_state = e_ErrorIdentification; //Error Occur
						}
					}
					else {

					}
					break;

				case DevIOIEPeraxEquipment::e_P200V4:					
				case DevIOIEPeraxEquipment::e_P200XM:					
				//compare pModbusEvent->abyPDU[1] to abyPDU[11*2 + 1] with equipment.equipmentAddress()						
					//verify that the name is the same as equipment address
					if ( psReceive->usPDULen == (11*2 + 1) ) {		
						char receivedName[11*2+1];
						memcpy(receivedName, (CHAR *)(1+ psReceive->abyPDU), 11*2);
						receivedName[11*2] = 0;
						std::string sStationNameRequest = equipment.equipmentAddress(); //Station Name request from Devio						
						
						if ( !sStationNameRequest.compare( receivedName ) ) {
							DevIOScreenMsg(DEVIO_SCR_BLUE, "\n P200XM Station Name match");					
						}
						else{					
							DevIOScreenMsg(DEVIO_SCR_RED, "\n P200XM Station Name (%s) does not match config (%s)", receivedName, sStationNameRequest.c_str());
							m_state = e_ErrorIdentification; //Error Occur
						}
					}
					else{
						m_state = e_ErrorIdentification; //Error Occur
					}			
					break;
				default:
					m_state = e_ErrorIdentification; //Error Occur
					break;
			}
		}
	}
}

//--------------------------------------------------------------------------------
