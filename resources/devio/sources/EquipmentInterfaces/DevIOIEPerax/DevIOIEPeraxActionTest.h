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

#ifndef DevIOIEPeraxActionTest_h
#define DevIOIEPeraxActionTest_h

#include "DevIOKitAutoRequest.h"
#include "DevIOIEPeraxActionReadWriteData.h"
#include "DevIOIEPeraxActionConnect.h"
//#include "DevIOIEPeraxPduValue.h"

#include "DevIOIEPeraxEvents.h"

//-----------------------------------------------------------------------------
/// CLass for testing module. This will be use when DevIOIEPerax.exe execute with simulator

class DevIOIEPeraxActionTest : public DevIOIEPeraxAction
{
	public:
		DevIOIEPeraxActionTest(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> testRequest
			,USHORT usEquipmentIndex);
		virtual VOID start(DevIOIEPeraxEquipment & equipment);   //Start of sending request for test module
		virtual VOID processEvent(DevIOIEPeraxEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pFakeReceive);   //Respond of test module
		virtual BOOL active();		
	//START Auto Generate EquipmentParameters ---------------------------------
		//Auto set modbus address to 1 if not yet define
		BOOL autoSetModbusAddress(DevIOIEPeraxEquipment & equipment	);
	//END Auto Generate EquipmentParameters ---------------------------------
	private:
		DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_testRequest;
		USHORT m_usEquipmentIndex;
		BOOL m_active;
		BOOL m_modbusLayerConnected;
		CodC m_codC;
		std::string m_cryptoKey;		

		//Enumeration of test step state
		enum TestState
		{
			e_WroteModbusAddress,
			e_WroteIdentification,
			e_WroteName,
			e_finishTest,
			e_errorTest
		};
		TestState m_state;	  //Parameter of testing curent State	
};

// Test Module ================================================
//-----------------------------------------------------------------------------
/// Event of test module
class DevIOIEPeraxEventTest : public DevIOIEPeraxEvent
{
	public:
		DevIOIEPeraxEventTest(
			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> testRequest
			);

		virtual VOID clean();
		virtual VOID process(DevIOIEPeraxEquipments & equipments);

	private:
		DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_testRequest;

};

#endif // DevIOIEPeraxActionTest_h
