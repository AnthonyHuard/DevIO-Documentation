
#ifndef DevIOIEPeraxIdentification_h
#define DevIOIEPeraxIdentification_h

#include "DevIOIEPeraxAction.h"

//-----------------------------------------------------------------------------
/// Station Identification
class DevIOIEPeraxIdentification : public DevIOIEPeraxAction
{	
	public:

		//Enumeration of station Identitication
		enum ConnectState {
			e_WaitingModbusAddress,
			e_WaitingIdentification,
			e_WaitingName,
			e_IdentificationDone,
			e_ErrorIdentification
		};

		enum MissingParam {
			e_MissingDeviceType,
			e_MissingModbusAddress,
			e_NoMissingParam
		};

		enum StationIdentAddrSize {
			e_P200XM_IDENTIFICATION_SIZE = 12,
			e_P400XI_IDENTIFICATION_SIZE = 11 
		};

		DevIOIEPeraxIdentification();
		virtual BOOL active();

		VOID checkModbusAddress( DevIOIEPeraxEquipment &equipment, PDEVIOIEDLLSENDRECEIVE psReceive );
		VOID checkIdentification( DevIOIEPeraxEquipment &equipment, PDEVIOIEDLLSENDRECEIVE psReceive );
		VOID checkStationName( DevIOIEPeraxEquipment &equipment, PDEVIOIEDLLSENDRECEIVE psReceive, bool scadaCall);
		VOID sendPeraxSignal( DevIOIEPeraxEquipment &equipment );
		VOID sendIdentificationRequest( DevIOIEPeraxEquipment & equipment );			
		VOID sendStationNameRequest( DevIOIEPeraxEquipment & equipment );

	protected:
		ConnectState m_state; // Current state of Identification
		BOOL m_active;

};

#endif // DevIOIEPeraxIdentification_h
