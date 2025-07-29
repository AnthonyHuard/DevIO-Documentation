//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _focas_ActionReadWriteData_h_
#define _focas_ActionReadWriteData_h_

#include "ActionFocas.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace Focas
{

	class ActionReadWriteData : public ActionFocas
	{
	public :
			static bool decodeCuttingDataGroup16_18_i(PUCHAR address, int& index, int& bit);
			static bool decodeCuttingDataGroup30_31_i(PUCHAR address, int& index, int& bit);

			static bool	decodeDataGroupPowerControl(PUCHAR address, int& index, int& bit);

			
			static bool decodePiercingData30_31_i(PUCHAR address, int& index, int& bit);
			static bool decodePiercingData16_18_i(PUCHAR address, int& index, int& bit);
		protected:
			ActionReadWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

			virtual void clean();
			virtual Result processEvent(const EventTimerEquipment & event);

			bool setup();
			void setAllDataState(USHORT usState);

			DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;

			static short addressType(char kind);
			static bool decodeAddressPMC(PUCHAR address, short& addressType, short& dataType, short& start, short& end);
			static bool decodeAddressPMC(DEVIO_SRV_OBJECT& object, short& addressType, short& dataType, short& start, short& end, short& bit);
			static bool decodeAddressMacro(DEVIO_SRV_OBJECT& object, short& number);
			static bool decodeAddressProgram(DEVIO_SRV_OBJECT& object, bool& name);
			static bool decodeAddressSeqNum(DEVIO_SRV_OBJECT& object);
			static bool decodeAddressToolOffset(DEVIO_SRV_OBJECT& object, short& number, short& type);
			static bool decodeAddressWorkZeroOffset(DEVIO_SRV_OBJECT& object, short& number, short& axis);

			static bool decodeAddressProgramBloc(PUCHAR address);
			static bool decodeAddressStatinfoBloc(PUCHAR address);
			static bool decodeAddressStatinfoField(PUCHAR address, int& index);
			static bool decodeAddressStatinfoFS15BField(PUCHAR address, int& index);

			static bool decodeAddressSerialSpindleLoad(DEVIO_SRV_OBJECT& object, short& number);
			static bool decodeAddressAbsolutePosition(DEVIO_SRV_OBJECT& object, short& axis);
			static bool decodeActualRotationSpeed(DEVIO_SRV_OBJECT& object);
			static bool decodeAddressRelativePosition(DEVIO_SRV_OBJECT& object, short& axis);  
			static bool decodeActualFeedRate(DEVIO_SRV_OBJECT& object); 
			static bool decodeMachinePosition(DEVIO_SRV_OBJECT& object, short& axis); 
			static bool decodeAccelerationDecelerationDelay(DEVIO_SRV_OBJECT& object, short& axis);
			static bool decodeToolGroupNum(DEVIO_SRV_OBJECT& object, short& number);  
			static bool decodeAlarmStatus(DEVIO_SRV_OBJECT& object); 
			static bool decodeOperatorMessage(DEVIO_SRV_OBJECT& object, short& type);
			static bool decodeOperatorMessageNum(DEVIO_SRV_OBJECT& object, short& type);
			static bool decodeServoAdjustmentLoopGain(DEVIO_SRV_OBJECT& object, short& axis); 
			static bool decodeServoAdjustmentRealCurrent(DEVIO_SRV_OBJECT& object, short& axis); 
			static bool decodeServoAdjustmentRealSpeed(DEVIO_SRV_OBJECT& object, short& axis); 
			static bool decodeNumberOfSpindle(DEVIO_SRV_OBJECT& object);
			static bool decodeSpindleAjustementOperationMode(DEVIO_SRV_OBJECT& object, short& spindle);
			static bool decodeSpindlePositionDeflection(DEVIO_SRV_OBJECT& object, short& spindle);
			static bool decodeSpindlePositionDeflectionS1S2(DEVIO_SRV_OBJECT& object);
			static bool decodeSpindlePositionDeflectionZ(DEVIO_SRV_OBJECT& object);
			static bool decodeSpindlePositionAdjustmentErrorSynMode(DEVIO_SRV_OBJECT& object);
			static bool decodeSpindlePositionAdjustmentErrorRigidTappingMode(DEVIO_SRV_OBJECT& object);
			static bool decodeSpindleAlarmNumber(DEVIO_SRV_OBJECT& object, short& spindle);
			static bool decodeSpindleInputSignalName(const char* address, short& index);
			static bool decodeSpindleInputSignal(DEVIO_SRV_OBJECT& object, short& spindle, short& bit);
			static bool decodeSpindleOutputSignalName(const char* address, short& index);
			static bool decodeSpindleOutputSignal(DEVIO_SRV_OBJECT& object, short& spindle, short& bit);
			static bool decodeSpindleLoadAndSpeedMeterBloc(PUCHAR address,short& type, short& number); 
			static bool decodeSpindleLoadMeterBloc(PUCHAR address); 
			static bool decodeSpindleSpeedMeterBloc(PUCHAR address); 
			static bool decodeSpindleLoadMeterAndSpeedMeter(PUCHAR address,int& index);
			static bool decodeAxisDataPosValue(PUCHAR address);
			static bool decodeAxisSpindle(PUCHAR address);
			static bool decodeAxisSelectedSpindle(PUCHAR address);
			static bool decodeAxisSpeed(PUCHAR address);
			static bool decodeAxisServo(PUCHAR address);
			static bool decodePosition(PUCHAR address, int& index);
            static bool decodeServo(PUCHAR address, int& index);
			static bool decodeSpindle(PUCHAR address, int& index);
			static bool decodeSpeed(PUCHAR address, int& index);
			static bool decodeToolTipAbsPos(DEVIO_SRV_OBJECT& object, short& index);
			static bool decodeToolNumber(DEVIO_SRV_OBJECT& object, short &group, short& number);
			static bool decodePeriodicMaintenanceMachineItem(DEVIO_SRV_OBJECT& object, short& number);
			static bool decodeParameter(DEVIO_SRV_OBJECT& object, short& dataType, short& start, short& end, short& bit, short& axis);
			static bool decodeServoID(PUCHAR address, short& axis);
			static bool decodeServoIDField(PUCHAR address, short& pos);
			static bool decodeSpindleID(PUCHAR address, short& spindle);
			static bool decodeSpindleIDField(PUCHAR address, short& pos);
			static bool decodeDiagnosis(DEVIO_SRV_OBJECT& object,short& dataType,short& number,short& bit, short& axis);
	
			static bool decodeActiveCutting(DEVIO_SRV_OBJECT& object);
			static bool decodeActivePiercing(DEVIO_SRV_OBJECT& object);
			static bool decodeActiveSlope(DEVIO_SRV_OBJECT& object);

			static bool decodeCuttingData(PUCHAR address,short& sno);
			
		
			
			static bool	decodeSettingScreenItem(PUCHAR address,short& sno);
		

			static bool decodePiercingData(PUCHAR address,short& sno);

            static short returnMaxDataSizeOfBloc(DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest);
			static short returnDataSizeOfEachBlocMember( s_SrvDevioObject  dataType);
			
			 
	};
	

} }

#endif // _focas_ActionReadWriteData_h_
