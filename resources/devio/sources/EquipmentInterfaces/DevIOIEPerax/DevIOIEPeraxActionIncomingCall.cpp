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
   #pragma warning( disable : 4786 4251 4275)
#endif

#include "DevIOIEPeraxActionIncomingCall.h"
#include "DevIOIEPeraxActionReadWriteData.h"
#include "DevIOIEPeraxInterface.h"
#include "DevIOIEPeraxEquipments.h"
#include "DevIOIEPeraxEvents.h"


#include <sstream>

//-----------------------------------------------------------------------------
// class DevIOIEPeraxActionIncomingCall
//-----------------------------------------------------------------------------
DevIOIEPeraxActionIncomingCall::DevIOIEPeraxActionIncomingCall()
{
}

std::string DevIOIEPeraxActionIncomingCall::traceName() const
{
	return "incoming call";
}

VOID DevIOIEPeraxActionIncomingCall::start(DevIOIEPeraxEquipment & equipment)
{
	// Connect to modbus lower layer
	DEVIO_SRV_IOCTRL_EQUIPMENT sCnxUnsollicited;
	memset( &sCnxUnsollicited, 0, sizeof sCnxUnsollicited );

	// un équipement concerné..
	sCnxUnsollicited.usNumberOfEquipment = 1 ;
	sCnxUnsollicited.sHeader.ulTimeOut = 3000 ; // par défaut trois secondes
	sCnxUnsollicited.sHeader.usNumberOfRetry = 2 ;
	strcpy((PCHAR) sCnxUnsollicited.sEquipment[0].aucAddress,equipment.equipmentAddress().c_str());
	strcpy((PCHAR)sCnxUnsollicited.sEquipment[0].aucParameters,equipment.equipmentParameters().c_str());
	strcpy((PCHAR)sCnxUnsollicited.sEquipment[0].aucEquipmentCallAddress,equipment.equipmentCallAddress().c_str());
	// identification du canal
	strcpy((PCHAR)sCnxUnsollicited.sHeader.aucChannelInterface,equipment.channelInterface().c_str());
	strcpy((PCHAR)sCnxUnsollicited.sHeader.aucChannelAddress,equipment.channelAddress().c_str());			

	sCnxUnsollicited.sEquipment[0].ulTimeOut = 3000 ; // trois secondes par défaut
	sCnxUnsollicited.sEquipment[0].usMaxRetry = 2 ; // deux reprises par défaut

	sCnxUnsollicited.sIoCtrl.usClass = DEVIO_CNX  ;
	sCnxUnsollicited.sIoCtrl.usFunction = DEVIO_CNX_UNSOLLICITED;

	DEVIOIEDLLCNX sCnxDllLiaisonSofbus;
	memset(&sCnxDllLiaisonSofbus,0,sizeof(sCnxDllLiaisonSofbus));
	sCnxDllLiaisonSofbus.ulSocket = equipment.socket();
	sCnxDllLiaisonSofbus.psEqCnx = &sCnxUnsollicited ;

	//Check that the connection is already connected
	USHORT usErreur = DevIOIEPeraxInterface::global().getModbusDll( (PSZ) equipment.channelInterface().c_str() ).modbusDllFctCnxDcnx( DEVIO_CNX,&sCnxDllLiaisonSofbus);

	sendPeraxSignal( equipment );
	//Add a delay time : 1s between connection and beginning of identification sequence

	if ( m_state == e_ErrorIdentification ) {		
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Wrong state : should be waiting_address");
		return;   // Request to read station Identitication has been fail
	}	

	m_active = TRUE;
}

VOID DevIOIEPeraxActionIncomingCall::processEvent(DevIOIEPeraxEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent)
{
DevIOScreenMsg(DEVIO_SCR_RED, "\n > DevIOIEPeraxActionIncomingCall::processEvent %d", m_state);
	std::string stationName, equipmentParameters;
	// Action stage
	switch ( m_state ) {
		case e_WaitingModbusAddress:
			checkModbusAddress( equipment, pModbusEvent );
			sendIdentificationRequest( equipment );
			break;
		case e_WaitingIdentification:
			checkIdentification( equipment, pModbusEvent );
			sendStationNameRequest( equipment );
			break;
		case e_WaitingName:
			if ( ( equipment.peraxDeviceType() == DevIOIEPeraxEquipment::e_P400XI && pModbusEvent->usPDULen == (12*2 + 1) ) ||
				 ( equipment.peraxDeviceType() == DevIOIEPeraxEquipment::e_P200XM && pModbusEvent->usPDULen == (11*2 + 1) ) )
			{
				stationName.append((CHAR *)(1+ pModbusEvent->abyPDU));
				m_state = e_IdentificationDone;
			}
			else if ( equipment.peraxDeviceType() != DevIOIEPeraxEquipment::e_P16XT )
			{
				m_state = e_ErrorIdentification;
			}
			else
			{
				DevIOScreenMsg(DEVIO_SCR_RED, "\n Unknown device type");
				m_state = e_IdentificationDone;
			}
			equipment.connected(TRUE);	
			break;
		case e_IdentificationDone:
			equipment.connected(TRUE);	
			break;
		case e_ErrorIdentification:
			// Pb
			break;
	}

	 // In case of error during Connection Identification sequence
	if ( m_state == e_ErrorIdentification ){  
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Error IncomingCall on Identification Sequence ");		
		m_active = FALSE;
	// IncommingCall Identification successful
	} else if ( m_state == e_IdentificationDone ) {

		//Screen message on devio Perax.exe
		DevIOScreenMsg(DEVIO_SCR_BLUE, "\n IncomingCall Identification is successful!!!!!!!!!!!");		

		//Update equipment address
		USHORT usErreur = DevIOIEPeraxInterface::global().getModbusDll( (PSZ) equipment.channelInterface().c_str() ).modbusDllFctUpdateEqAdd(       
			                                    (PSZ) equipment.channelInterface().c_str(),
												(PSZ) equipment.channelAddress().c_str(),
												(PSZ) equipment.equipmentCallAddress().c_str(),
												(PSZ) equipment.equipmentAddress().c_str(),
												(PSZ) stationName.c_str()
																	  );
		
		equipment.incomingConnection( stationName, TRUE );

		usErreur = DevIOReqUnsollicitedCall(
			(PSZ) DevIOIEPeraxInterface::global().serverName().c_str(),
			DEVIO_RID_UNSOLLICITED_CONNECTION, 
			(PSZ) equipment.channelInterface().c_str(),
			(PSZ) equipment.channelAddress().c_str(),
			(PSZ) equipment.equipmentAddress().c_str(),
			"" );

		//Old code from process Event action incomming call
		m_active = FALSE;
	}
DevIOScreenMsg(DEVIO_SCR_RED, "\n < DevIOIEPeraxActionIncomingCall::processEvent %d", m_state);
}
