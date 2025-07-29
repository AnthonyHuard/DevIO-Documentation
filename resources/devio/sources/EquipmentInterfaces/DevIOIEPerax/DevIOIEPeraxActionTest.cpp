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

#include "DevIOIEPeraxActionTest.h"
#include "DevIOIEPeraxEquipments.h"
#include "DevIOIEPeraxInterface.h"
#include "DevIOIEPeraxAddressMap.h"
//#include "DevIOIEPeraxDeviceInfo.h"
#include "iostream"
#include "math.h"

//-----------------------------------------------------------------------------
// DevIOIEPeraxActionConnect class
//-----------------------------------------------------------------------------
DevIOIEPeraxActionTest::DevIOIEPeraxActionTest(
	DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> testRequest,
	USHORT usEquipmentIndex
	)
	: m_testRequest(testRequest)
	, m_usEquipmentIndex(usEquipmentIndex)
	, m_active(FALSE)
	, m_modbusLayerConnected(FALSE)
	, m_codC(ConnectionPending)
{	
}

BOOL DevIOIEPeraxActionTest::active()
{
	return m_active;	
}

VOID DevIOIEPeraxActionTest::start(DevIOIEPeraxEquipment & equipment)
{
	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n ============DevIOIEPeraxActionTest::start=================");
	// Check if the connection is already connected	
	if ( equipment.connected() && !equipment.incomingConnection() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n ============= Equipment already connected before this DevIOIEPeraxActionTest===============");
		m_testRequest->sEquipment[m_usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		return;
	}	
	if ( equipment.stopping() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment interface stopping, connection refused");
		m_testRequest->sEquipment[m_usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return;
	}

	// Update equipment parameters
	if ( !equipment.equipmentParameters( m_testRequest->sEquipment[m_usEquipmentIndex].aucParameters ) )
	{
	//START Auto Generate EquipmentParameters ---------------------------------
		//The modbus address in not yet defined
		// generate "-MOD 1 -TYPE ..." to equipment parameter
		DevIOScreenMsg(DEVIO_SCR_YELLOW, "\n\n Warning: EquipmentParameters is missing -MOD or -TYPE.");
		if(!autoSetModbusAddress(equipment)){					
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Error: EquipmentParameters generating is failed.\n");
			m_testRequest->sEquipment[m_usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
			return;  //error occur during the generation modbus address
		}
		else{
			DevIOScreenMsg(DEVIO_SCR_BLUE, "\n EquipmentParameters is successfully generated in test module.\n");
		}
	//END Auto Generate EquipmentParameters ---------------------------------
		
	}	

	equipment.setTimeout( m_testRequest->sEquipment[m_usEquipmentIndex].ulTimeOut );

	// Connect to modbus lower layer
	DEVIOIEDLLCNX sCnx;		
	sCnx.psEqCnx = m_testRequest.data();
	//Check that the connection is already connected
	USHORT usErreur = DevIOIEPeraxInterface::global().m_modbusDllFctCnxDcnx(DEVIO_CNX, &sCnx);	
	if ( usErreur != DEVIO_OK ) return;	

	//Write 8words of Identification
	DEVIOIEDLLSENDRECEIVE sSend;
	sSend.byModbusAddress = equipment.modbusAddress();	
	setReqHeader(equipment, sSend);
	sSend.byModbusFunction = 16;
	//$8000 as starting address
	*(PUSHORT)&sSend.abyPDU[0] = 0x8000;
	std::swap( sSend.abyPDU[0], sSend.abyPDU[1] );
	// Quantity
	*(PUSHORT)&sSend.abyPDU[2] =8;
	std::swap( sSend.abyPDU[2], sSend.abyPDU[3] );  
	//Byte count
	sSend.abyPDU[4] = 16; 
//Len of PDU = 5 elements of header + 16 of bytes count = 22
	sSend.usPDULen= 5 + 8*2;	
//Write 8 words to address $8000 

//These words contain the following information: 
// 	Words at address $8000 to $8003: software version. String of 8 ASCII characters. 	
	int fakeVersionType = 1;
	switch(fakeVersionType){
		case 0:
			//'000N ' for a standard version, 			
			//***Case of standard version
			//word 1
			sSend.abyPDU[5] = '0';
			sSend.abyPDU[6] = '0'; 
			//word 2
			sSend.abyPDU[7] = '0';
			sSend.abyPDU[8] = 'N'; 
			//word 3
			sSend.abyPDU[9] = ' ';
			sSend.abyPDU[10] = 0;
			//word 4
			sSend.abyPDU[11] = 0;
			sSend.abyPDU[12] = 0;
			break;
		case 1:
			//'VPR 000N' for a beta test, ... 
			//***Case of beta test version
			//word 1
			sSend.abyPDU[5] = 'V';
			sSend.abyPDU[6] = 'P'; 
			//word 2
			sSend.abyPDU[7] = 'R';
			sSend.abyPDU[8] = ' '; 
			//word 3
			sSend.abyPDU[9] = '0';
			sSend.abyPDU[10] = '0';
			//word 4
			sSend.abyPDU[11] = '0';
			sSend.abyPDU[12] = 'N';
			break;
	}

//Address word $8004: Major software version of satellite. String of 2 ASCII characters. 
//'6.' for a P400XI,
//'5.' for a P200X,
//'4.' for a P200V4,
//'1.' for a P16XT 
	//word 5
	USHORT PERAXType = equipment.peraxDeviceType(); //Retreive device type
	sSend.abyPDU[13] = (BYTE) PERAXType;
	sSend.abyPDU[14] = '.'; 
	
//Address word $8005: Minor software version of satellite. 2 ASCII characters 
	//word 6
	sSend.abyPDU[15] = 0;   //unknow description
	sSend.abyPDU[16] = 0;   //unknow description
	
//Address word $8006: 2 ASCII characters ' ' 
	//word 7
	sSend.abyPDU[17] = 0;   //unknow description
	sSend.abyPDU[18] = 0;   //unknow description 
	
//Address word $8007: Type of satellite. 1 ASCII character (the other characters are not used)
	//word 8
	sSend.abyPDU[19] = 0;
	sSend.abyPDU[20] = PERAXType==P400XI ? 
						'D' :			//'D' for a P400XI
						PERAXType==P200XM ?
							'A' :		//'A' for a P200X (M), 
							PERAXType==P16XT ?
								'C' :	//'C' for a P16XT; 
							    0;   //Unknow device type set to 0
	
	//send request
	m_state = e_WroteIdentification;
	usErreur = DevIOIEPeraxInterface::global().m_modbusDllFctSend(&sSend);	
	//check the send frame
	if ( usErreur != DEVIO_OK ) return;	

	equipment.connected(TRUE);
	m_active = TRUE;
	
	if ( equipment.incomingConnection() && equipment.connected() )
	{	
		m_testRequest->sEquipment[m_usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		equipment.connected(TRUE);
		return;
	}
}

VOID DevIOIEPeraxActionTest::processEvent(DevIOIEPeraxEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pFakeReceive)
{	
	USHORT PERAXType = equipment.peraxDeviceType(); //Retrieve device type
	switch(m_state){
		case e_WroteModbusAddress:

			m_state = e_WroteIdentification;
			//DevIOIEPeraxActionTest::isTest(TRUE);   //Tell device, not delete the equipment from the queque yet
			break;
		case e_WroteIdentification:			

			if(pFakeReceive->byModbusFunction!=16   //16 is function code return with no error Write respond
				&& pFakeReceive->abyPDU[0]!=16   //16 bytes = 8words is word count
			){			
				//Error write data on test module				
				DevIOScreenMsg(DEVIO_SCR_RED, "\n ====Write Device Identification has been fail.=====");							
				m_state = e_errorTest; //error occur
			}
			else
			{
				DevIOScreenMsg(DEVIO_SCR_BLUE, "\n ====Write Device Identification has been Successful=====");						
				
				//only P400XI and P200XM which has station name
				if(PERAXType == P400XI || PERAXType == P200XM){	
					DEVIOIEDLLSENDRECEIVE sSend;
					sSend.byModbusAddress = equipment.modbusAddress();	
					setReqHeader(equipment, sSend);
					sSend.byModbusFunction = 16;

					//$2D00 as starting address
					*(PUSHORT)&sSend.abyPDU[0] = 0x2D00;					
					std::swap( sSend.abyPDU[0], sSend.abyPDU[1] );
					//Number Words to write = 8					
					*(PUSHORT)&sSend.abyPDU[2] = 8; 	
					std::swap( sSend.abyPDU[2], sSend.abyPDU[3] );
					
					switch(PERAXType){
						case P400XI:    //Device P400XI
							//Byte count  
							sSend.abyPDU[4] = 12*2;  // 12words = 24bytes
							//PDU len
							sSend.usPDULen = 5 + 12*2;     // 5 bytes of header and 12*2 of data
							break;
						case P200XM:    //Device P200XM
							//Byte count  
							sSend.abyPDU[4] = 11*2;  // 11words = 22bytes
							//Pdu len
							sSend.usPDULen = 5 + 11*2;    // 5 bytes of header and 11*2 of data
							break;
					}				
					
					//Make a fake station name which is matched with the name that server request
					strcpy((CHAR *)sSend.abyPDU+5,equipment.equipmentAddress().c_str());				
					DevIOIEPeraxInterface::global().m_modbusDllFctSend(&sSend);	
					
					m_active = TRUE;
					m_state = e_WroteName;			
				}			
				else if(PERAXType == P16XT){					
					DevIOScreenMsg(DEVIO_SCR_BLUE, "\n ====StationName has been written=====");						
					DevIOScreenMsg(DEVIO_SCR_BLUE, "\n ====Test Module is completely planned =====");						
					m_state = e_finishTest;
				}
			}
			break;

		case e_WroteName:
			if(pFakeReceive->byModbusFunction != 16
				&& pFakeReceive->abyPDU[0] != 16 //wrong!!!!!!!!!!!!!!!!!
			){
				DevIOScreenMsg(DEVIO_SCR_RED, "\n ====StationName has not been written successfully=====");
				DevIOScreenMsg(DEVIO_SCR_RED, "\n ====Test Module is fail. =====");									
				m_state = e_errorTest; //error occur

			}
			else{
				DevIOScreenMsg(DEVIO_SCR_BLUE, "\n ====StationName has been written=====");						
				DevIOScreenMsg(DEVIO_SCR_BLUE, "\n ====Test Module is completely planned =====");						
				m_state = e_finishTest;
			}						
			break;	
	}	
	if(m_state == e_errorTest || m_state ==e_finishTest ){
		//modbusLayerCleaner is in charge to deconnect the modbus lower layer in case of error
		DevIOIEPeraxScopedModbusLayerCleaner modbusLayerCleaner(m_active, equipment);	
		m_testRequest->sEquipment[m_usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		equipment.connected(FALSE);
		m_active = FALSE;
		DevIOScreenMsg(DEVIO_SCR_WHITE, "\n__________________________________________________________________________________________________________________________________________________\n");	
	}
}

//----------------------------------------------------------
//START Auto Generate EquipmentParameters ---------------------------------
BOOL DevIOIEPeraxActionTest::autoSetModbusAddress(	DevIOIEPeraxEquipment & equipment){		
	std::string m_equipmentParameter = "";
	///////////////////////////////////////////
	//Write modbus address to DevioExploitation
	///////////////////////////////////////////
	m_equipmentParameter.append("-MOD 1 ");
	
	//Append Device type parameter "-TYPE ..." from the provided exploitation parameter to m_equipmentParameter
	m_equipmentParameter.append(equipment.equipmentParameters());	

	//Process of return information to devio exploitation
	if(!equipment.equipmentParameters((PUCHAR)m_equipmentParameter.c_str())){
		return FALSE;  //Error occur
	}		

	//TODO: return station name to Server or devio Exploitation
	//equipment.equipmentAddress() m_stationName;

	return TRUE;
}
//END Auto Generate EquipmentParameters ---------------------------------
//--------------------------------------------------------------------------------

// Test Module ================================================
//-----------------------------------------------------------------------------
// class DevIOIEPeraxEventTest
//-----------------------------------------------------------------------------
DevIOIEPeraxEventTest::DevIOIEPeraxEventTest(
	DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> testRequest
	)
	: m_testRequest(testRequest)
{
}

VOID DevIOIEPeraxEventTest::clean()
{
	for ( USHORT usEquipmentIndex = 0; usEquipmentIndex < m_testRequest->usNumberOfEquipment; usEquipmentIndex++ )
	{
		m_testRequest->sEquipment[usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	}
}

VOID DevIOIEPeraxEventTest::process(DevIOIEPeraxEquipments & equipments)
{
	for ( USHORT usEquipmentIndex = 0; usEquipmentIndex < m_testRequest->usNumberOfEquipment; usEquipmentIndex++ )
	{
		switch ( m_testRequest->sIoCtrl.usClass )
		{
			case DEVIO_CNX:
			{							
				// Obtenir l'équipement
				DevIOIEPeraxEquipments::GetEquipmentResult getResult = equipments.get(
					m_testRequest->sHeader.aucChannelInterface,
					m_testRequest->sHeader.aucChannelAddress,
					m_testRequest->sEquipment[usEquipmentIndex].aucAddress,
					m_testRequest->sEquipment[usEquipmentIndex].aucEquipmentCallAddress
					);

				DevIOIEPeraxEquipments::EquipmentIterator equipmentIt = getResult.first;			
				if ( !getResult.second && equipmentIt->incomingConnection() )
				{
					// Si l'equipement est un équipement entrant en attente, on met à jour sa CallAddress
					equipmentIt->updateEquipmentAddress(m_testRequest->sEquipment[usEquipmentIndex].aucAddress);
				}

				equipmentIt->setHandle( m_testRequest->sEquipment[usEquipmentIndex].hHandle );
				// Start a connection
				equipmentIt->startAction( new DevIOIEPeraxActionTest(m_testRequest, usEquipmentIndex) );			
				break;
			} 
		}
	}
}

// Test Module ================================================
// Push a test module process to process queque
VOID DevIOIEPeraxEquipments::pushTestEvent(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> testRequest) volatile
{
	// Verify that the request is connection request
	if(testRequest->sIoCtrl.usClass == DEVIO_CNX)
		pushEvent( new DevIOIEPeraxEventTest(testRequest) );	
}