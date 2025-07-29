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
   #pragma warning( disable : 4275 4786 )
#endif

#include "ActionReadData.h"
#include "Equipment.h"
#include "ModbusSender.h"
#include "EventModbus.h"
#include "DevIOKitTrace.h"
#include "Tex.h"

namespace DevIO { namespace TexIE {








	



ActionReadData::ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
{

}

std::string ActionReadData::traceName() const
{
	std::string msg = "reading block of Data";
	
	return msg;
}

Action::Result ActionReadData::start()
{
	if ( !checkEquipmentConnected() )
	{
		setAllDataState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if (m_readWriteRequest->aucBlocAddress[0] == '\0' ||
		m_readWriteRequest->usBlocTypeIO == DEVIO_OUTPUT ||
		m_readWriteRequest->sObject[0].usTypeIO == DEVIO_OUTPUT)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad IO Type for input")
			% m_equipment.id;
		setAllDataState( DEVIO_ILLEGAL );
		return Failed;
	}


	m_actionWriteData.reset( new ActionWriteData( m_equipment , m_readWriteRequest.data() ) );
	return startSubAction( castDevIOSharedPtr(m_actionWriteData) );
	
	

}



Action::Result ActionReadData::processEvent(const EventEndSubAction & event)
{
	if ( event.result == Failed )
	{
		if( m_actionWriteData.get () )
			m_equipment.countWriteError++;

		setAllDataState( DEVIO_NO_OK );
		return Failed;
	}

	if( m_actionWriteData.get () )
	{
		m_actionWriteData.reset();

		USHORT usIndexBit0;

		if(!m_equipment.decodeAddress(std::string((PSZ) m_readWriteRequest->aucBlocAddress),&m_startRegister,&usIndexBit0))
		{
			setAllDataState( DEVIO_BAD_CONFIG );
			return Failed;
		}

		switch(m_startRegister)
		{
			case STATION:
				m_actionGetStation.reset( new ActionGetStation( m_equipment ) );
				return startSubAction( castDevIOSharedPtr(m_actionGetStation) );
				break;
			case COMMUNICATION:
				m_actionGetCommunication.reset( new ActionGetCommunication( m_equipment ) );
				return startSubAction( castDevIOSharedPtr(m_actionGetCommunication) );
				break;
			case PRESSURE:
				m_actionGetPressureParam.reset( new ActionGetPressureParam( m_equipment ) );
				return startSubAction( castDevIOSharedPtr(m_actionGetPressureParam) );
				break;
			case UPSTREAM_PRESSURE:
			case DOWNSTREAM_PRESSURE:
				m_actionGetPressure.reset( new ActionGetPressure( m_equipment ,m_startRegister ) );
				return startSubAction( castDevIOSharedPtr(m_actionGetPressure) );
				break;
			case DIGITAL_INPUT:
				m_actionGetInputs.reset( new ActionGetInputs( m_equipment  ) );
				return startSubAction( castDevIOSharedPtr(m_actionGetInputs) );
				break;
			case DIGITAL_INPUT1_CONTROL:
			case DIGITAL_INPUT2_CONTROL:
			case DIGITAL_INPUT3_CONTROL:
			case DIGITAL_INPUT4_CONTROL:
			case DIGITAL_INPUT5_CONTROL:
			case DIGITAL_INPUT6_CONTROL:
			case DIGITAL_INPUT7_CONTROL:
			case DIGITAL_INPUT8_CONTROL:
				m_actionGetInputParam.reset( new ActionGetInputParam( m_equipment ,m_startRegister ) );
				return startSubAction( castDevIOSharedPtr(m_actionGetInputParam) );
				break;
			case COUNTING:
				m_actionGetCounter.reset( new ActionGetCounter( m_equipment  ) );
				return startSubAction( castDevIOSharedPtr(m_actionGetCounter) );
				break;
			case REBOOT_STATION:

				break;
			default:
				setAllDataState( DEVIO_NOT_SUPPORTED );
				return Failed;
				break;
		}

	}

	if ( m_actionGetStation.get() )
	{
		ActionGetStation::Ptr actionGetStation = m_actionGetStation;
		m_actionGetStation.reset();
		m_station = actionGetStation->station;
		decodeStation();
		return Completed;
	}
	else if ( m_actionGetCommunication.get() )
	{
		ActionGetCommunication::Ptr actionGetCommunication = m_actionGetCommunication;
		m_actionGetCommunication.reset();
		m_communication = actionGetCommunication->communication;
		decodeCommunication();
		return Completed;
	}
	else if ( m_actionGetPressureParam.get() )
	{
		ActionGetPressureParam::Ptr actionGetPressureParam = m_actionGetPressureParam;
		m_actionGetPressureParam.reset();
		m_pressureParam = actionGetPressureParam->pressureParam;
		decodePressureParam();
		return Completed;
	}
	else if ( m_actionGetPressure.get() )
	{
		ActionGetPressure::Ptr actionGetPressure = m_actionGetPressure;
		m_actionGetPressure.reset();
		m_pressure = actionGetPressure->pressure;
		decodePressure();
		return Completed;
	}
	else if ( m_actionGetInputs.get() )
	{
		ActionGetInputs::Ptr actionGetInputs = m_actionGetInputs;
		m_actionGetInputs.reset();
		m_inputs = actionGetInputs->inputs;
		decodeInputs();
		return Completed;
	}
	else if ( m_actionGetInputParam.get() )
	{
		ActionGetInputParam::Ptr actionGetInputParam = m_actionGetInputParam;
		m_actionGetInputParam.reset();
		m_inputParam = actionGetInputParam->inputParam;
		decodeInputParam();
		return Completed;
	}
	else if ( m_actionGetCounter.get() )
	{
		ActionGetCounter::Ptr actionGetCounter = m_actionGetCounter;
		m_actionGetCounter.reset();
		m_counting = actionGetCounter->counting;
		decodeCounter();
		return Completed;
	}

		
	return Failed;
	
}



	

void ActionReadData::decodeStation()
{
	DevIOTime now = DevIOTime::now();

	for(int i=0;i < m_readWriteRequest->usNumberOfData;i++)
	{
		PDEVIO_SRV_OBJECT pObject = &m_readWriteRequest->sObject[i];
		std::string ad = std::string((PSZ)pObject->aucAddress);
		if(	(ad.find("REFRESH") == std::string::npos)&&
			(ad.find("UPDATE")  == std::string::npos)	)
		{				
			pObject->sTime = now;
			USHORT usRegister;
			USHORT usByte;

			if(!m_equipment.decodeAddress(ad,&usRegister,&usByte))
			{
				pObject->usState = DEVIO_BAD_OBJECT;
			}
			else
			{
				bool bFound=true;
				
				std::string value;
				switch(usRegister)
				{
					case STATION_MODEL:
						value = m_station.model;
					break;
					case STATION_SERIAL_NUMBER:
						value = m_station.serialNumber;
					break;
					case STATION_POWER_TYPE:
						pObject->sValue.us = m_station.powerMode;
					break;
					case STATION_ID:
						value = m_station.identifiant;
					break;
					case STATION_FIRMWARE:
						value = m_station.firmware;
					break;
					case STATION_CALL_REASON:
						if(usByte == BIT_DISTANT_INTERROGATION)
							pObject->sValue.b = m_station.distantCall? TRUE : FALSE;
						else if(usByte == BIT_ALARM)
							pObject->sValue.b = m_station.alarmCall? TRUE : FALSE;
						else if(usByte == BIT_ACTIVE_OPERATOR)
							pObject->sValue.b = m_station.startOperatorCall? TRUE : FALSE;
						else if(usByte == BIT_INACTIVE_OPERATOR)
							pObject->sValue.b = m_station.endOperatorCall? TRUE : FALSE;
						else if(usByte == BIT_NACK_ALARM)
							pObject->sValue.b = m_station.nackalarmCall? TRUE : FALSE;
						else if(usByte == BIT_POST_ALARM)
							pObject->sValue.b = m_station.postalarmCall? TRUE : FALSE;
						else if(usByte == BIT_SMS)
							pObject->sValue.b = m_station.SMSCall? TRUE : FALSE;
						else
							bFound = false;
					break;
					case STATION_DEFAULT:
						pObject->sTime = m_equipment.getTexTime(m_station.time);
						if(usByte == BIT_MAIN_POWER_OFF)
							pObject->sValue.b = m_station.powerOff? TRUE : FALSE;
						else if(usByte == BIT_INTERNAL_FAILURE)
							pObject->sValue.b = m_station.hardwareFailure? TRUE : FALSE;
						else if(usByte == BIT_DEFAULT_PRESSURE_SENSOR_UPSTREAM)
							pObject->sValue.b = m_station.upstreamPressureFailure? TRUE : FALSE;
						else if(usByte == BIT_DEFAULT_PRESSURE_SENSOR_DOWNSTREAM)
							pObject->sValue.b = m_station.downstreamPressureFailure? TRUE : FALSE;
						else if(usByte == BIT_FAILURE_NOMINAL_DRIVER)
							pObject->sValue.b = m_station.errorNominalDriver? TRUE : FALSE;	
						else if(usByte == BIT_FAILURE_REDONDANCY_DRIVER)
							pObject->sValue.b = m_station.errorRedondancyDriver? TRUE : FALSE;
						else
							bFound = false;
					break;
					case STATION_DEFAULT_INHIBITION:
						if(usByte == BIT_MAIN_POWER_OFF)
							pObject->sValue.b = m_station.inhibPowerOff? TRUE : FALSE;
						else if(usByte == BIT_INTERNAL_FAILURE)
							pObject->sValue.b = m_station.inhibHardwareFailure? TRUE : FALSE;
						else if(usByte == BIT_DEFAULT_PRESSURE_SENSOR_UPSTREAM)
							pObject->sValue.b = m_station.inhibUpstreamPressureFailure? TRUE : FALSE;
						else if(usByte == BIT_DEFAULT_PRESSURE_SENSOR_DOWNSTREAM)
							pObject->sValue.b = m_station.inhibDownstreamPressureFailure? TRUE : FALSE;
						else if(usByte == BIT_FAILURE_NOMINAL_DRIVER)
							pObject->sValue.b = m_station.inhibErrorNominalDriver? TRUE : FALSE;	
						else if(usByte == BIT_FAILURE_REDONDANCY_DRIVER)
							pObject->sValue.b = m_station.inhibErrorRedondancyDriver? TRUE : FALSE;
						else
							bFound = false;
					break;
					case STATION_ALARMS:
						pObject->sTime = m_equipment.getTexTime(m_station.time);
						if(usByte == BIT_ALARM_HIGHT_UPSTREAM_PRESSURE)
							pObject->sValue.b = m_station.alarmMaxUpstreamPressure? TRUE : FALSE;
						else if(usByte == BIT_ALARM_LOW_UPSTREAM_PRESSURE)
							pObject->sValue.b = m_station.alarmMinUpstreamPressure? TRUE : FALSE;
						else if(usByte == BIT_ALARM_HIGHT_DOWNSTREAM_PRESSURE)
							pObject->sValue.b = m_station.alarmMaxDownstreamPressure? TRUE : FALSE;
						else if(usByte == BIT_ALARM_LOW_DOWNSTREAM_PRESSURE)
							pObject->sValue.b = m_station.alarmMinDownstreamPressure? TRUE : FALSE;
						else if(usByte == BIT_ALARM_DI_1)
							pObject->sValue.b = m_station.alarmDigitalInput1? TRUE : FALSE;	
						else if(usByte == BIT_ALARM_DI_2)
							pObject->sValue.b = m_station.alarmDigitalInput2? TRUE : FALSE;
						else if(usByte == BIT_ALARM_DI_3)
							pObject->sValue.b = m_station.alarmDigitalInput3? TRUE : FALSE;
						else if(usByte == BIT_ALARM_DI_4)
							pObject->sValue.b = m_station.alarmDigitalInput4? TRUE : FALSE;
						else if(usByte == BIT_ALARM_DI_5)
							pObject->sValue.b = m_station.alarmDigitalInput5? TRUE : FALSE;
						else if(usByte == BIT_ALARM_DI_6)
							pObject->sValue.b = m_station.alarmDigitalInput6? TRUE : FALSE;
						else if(usByte == BIT_ALARM_DI_7)
							pObject->sValue.b = m_station.alarmDigitalInput7? TRUE : FALSE;
						else if(usByte == BIT_ALARM_DI_8)
							pObject->sValue.b = m_station.alarmDigitalInput8? TRUE : FALSE;
						else if(usByte == BIT_ALARM_TIMEOUT_OPERATOR)
							pObject->sValue.b = m_station.alarmDelayOperator? TRUE : FALSE;
						else
							bFound = false;
					break;
					case STATION_ALARMS_INHIBITION:
						if(usByte == BIT_ALARM_HIGHT_UPSTREAM_PRESSURE)
							pObject->sValue.b = m_station.inhibAlarmMaxUpstreamPressure? TRUE : FALSE;
						else if(usByte == BIT_ALARM_LOW_UPSTREAM_PRESSURE)
							pObject->sValue.b = m_station.inhibAlarmMinUpstreamPressure? TRUE : FALSE;
						else if(usByte == BIT_ALARM_HIGHT_DOWNSTREAM_PRESSURE)
							pObject->sValue.b = m_station.inhibAlarmMaxDownstreamPressure? TRUE : FALSE;
						else if(usByte == BIT_ALARM_LOW_DOWNSTREAM_PRESSURE)
							pObject->sValue.b = m_station.inhibAlarmMinDownstreamPressure? TRUE : FALSE;
						else if(usByte == BIT_ALARM_DI_1)
							pObject->sValue.b = m_station.inhibAlarmDigitalInput1? TRUE : FALSE;	
						else if(usByte == BIT_ALARM_DI_2)
							pObject->sValue.b = m_station.inhibAlarmDigitalInput2? TRUE : FALSE;
						else if(usByte == BIT_ALARM_DI_3)
							pObject->sValue.b = m_station.inhibAlarmDigitalInput3? TRUE : FALSE;
						else if(usByte == BIT_ALARM_DI_4)
							pObject->sValue.b = m_station.inhibAlarmDigitalInput4? TRUE : FALSE;
						else if(usByte == BIT_ALARM_DI_5)
							pObject->sValue.b = m_station.inhibAlarmDigitalInput5? TRUE : FALSE;
						else if(usByte == BIT_ALARM_DI_6)
							pObject->sValue.b = m_station.inhibAlarmDigitalInput6? TRUE : FALSE;
						else if(usByte == BIT_ALARM_DI_7)
							pObject->sValue.b = m_station.inhibAlarmDigitalInput7? TRUE : FALSE;
						else if(usByte == BIT_ALARM_DI_8)
							pObject->sValue.b = m_station.inhibAlarmDigitalInput8? TRUE : FALSE;
						else if(usByte == BIT_ALARM_TIMEOUT_OPERATOR)
							pObject->sValue.b = m_station.inhibAlarmDelayOperator? TRUE : FALSE;
						else
							bFound = false;
					break;
					case STATION_NUMBER_OF_ATTEMPTS_ALARMS:
						pObject->sValue.us = m_station.nbAlarmsAttempts;
					break;
					case STATION_RETRY_DELAY:
						pObject->sValue.us = m_station.delayAlarmsRetry;
					break;
					case STATION_OPERATOR_DELAY:
						pObject->sValue.us = m_station.delayOperator;
					break;
					case STATION_LOCAL_ID_CONNECTION:
						value = m_station.IdOperator;
					break;
					case STATION_LOCAL_PWD_CONNECTION:
						value = m_station.pwdOperator;
					break;
					case STATION_ELECTRIC_AUTONOMY:
						pObject->sValue.us = m_station.autonomy;
					break;
					case REBOOT_STATION:
						pObject->sValue.b = pObject->sValue.b;
					break;
					
					default:
						bFound = false;
					break;
				}	
				if(bFound)
				{
					if((pObject->usType == DEVIO_DATA_ARRAY)&&(pObject->sValue.sBuffer.usObjectType == DEVIO_DATA_CHAR))
					{
						pObject->sValue.sBuffer.usLength = min(value.length(), pObject->sValue.sBuffer.usLengthMax);
						value.copy( (PSZ) pObject->sValue.sBuffer.pvData , pObject->sValue.sBuffer.usLength  );
					}
					pObject->usState = DEVIO_OK;
				}
				else
					pObject->usState = DEVIO_NOT_FOUND;
			}
		}		
	}
}

void ActionReadData::decodeCommunication()
{
	DevIOTime now = DevIOTime::now();

	for(int i=0;i < m_readWriteRequest->usNumberOfData;i++)
	{
		PDEVIO_SRV_OBJECT pObject = &m_readWriteRequest->sObject[i];
		pObject->sTime = now;
		USHORT usRegister;
		USHORT usByte;
		if(!m_equipment.decodeAddress(std::string((PSZ) pObject->aucAddress),&usRegister,&usByte))
		{
			pObject->usState = DEVIO_BAD_OBJECT;
		}
		else
		{
			bool bFound=true;
			
			std::string value;
			switch(usRegister)
			{
				case COMMUNICATION_NOMINAL_IP_ADRESS_OR_TEL:
					value = m_communication.NominalAddress;
				break;
				case COMMUNICATION_NOMINAL_IP_PORT:
					pObject->sValue.us = m_communication.Nominalport;
				break;
				case COMMUNICATION_NOMINAL_NB_RETRY:
					pObject->sValue.us = m_communication.NominalNbRetry;
				break;
				case COMMUNICATION_NOMINAL_DELAY:
					pObject->sValue.us = m_communication.NominalDelay;
				break;
				case COMMUNICATION_REDONDANCY_IP_ADRESS_OR_TEL:
					value = m_communication.SecureAddress;
				break;
				case COMMUNICATION_REDONDANCY_IP_PORT:
					pObject->sValue.us = m_communication.SecurePort;
				break;
				case COMMUNICATION_REDONDANCY_NB_RETRY:
					pObject->sValue.us = m_communication.SecureNbRetry;
				break;
				case COMMUNICATION_REDONDANCY_DELAY:
					pObject->sValue.us = m_communication.SecureDelay;
				break;
				case COMMUNICATION_PIN_CODE:
					value = m_communication.PinCode;
				break;
				case COMMUNICATION_APN_2G_3G:
					value = m_communication.apn_2G3G;
				break;
				case COMMUNICATION_USER_2G_3G:
					value = m_communication.user_2G3G;
				break;
				case COMMUNICATION_PWD_2G_3G:
					value = m_communication.pwd_2G3G;
				break;
				case COMMUNICATION_SMSC:
					value = m_communication.SMS;
				break;
				case COMMUNICATION_ONE_CALL_TEL:
					value = m_communication.oneCall;
				break;
				case UNLOCK_3G_COMMUNICATION:
					pObject->sValue.us = m_communication.unlock3G;
				break;
				case COMMUNICATION_MTU_SIZE_MAX:
					pObject->sValue.us = m_communication.mtuSize;
				break;
				default:
					bFound = false;
				break;
			}	
			if(bFound)
			{
				if((pObject->usType == DEVIO_DATA_ARRAY)&&(pObject->sValue.sBuffer.usObjectType == DEVIO_DATA_CHAR))
				{
					pObject->sValue.sBuffer.usLength = min(value.length(), pObject->sValue.sBuffer.usLengthMax);
					value.copy( (PSZ) pObject->sValue.sBuffer.pvData , pObject->sValue.sBuffer.usLength  );
				}
				pObject->usState = DEVIO_OK;
			}
			else
				pObject->usState = DEVIO_NOT_FOUND;
		}		
	}
}


void ActionReadData::decodePressure()
{
	DevIOTime now = DevIOTime::now();

	for(int i=0;i < m_readWriteRequest->usNumberOfData;i++)
	{
		PDEVIO_SRV_OBJECT pObject = &m_readWriteRequest->sObject[i];
		pObject->sTime = now;
		USHORT usRegister;
		USHORT usByte;
		if(!m_equipment.decodeAddress(std::string((PSZ) pObject->aucAddress),&usRegister,&usByte))
		{
			pObject->usState = DEVIO_BAD_OBJECT;
		}
		else
		{
			bool bFound=true;
			
			switch(usRegister - m_startRegister)
			{
				case OFFSET_PRESSURE_SENSOR_TYPE:
					pObject->sValue.us = m_pressure.sensorType;
				break;
				case OFFSET_PRESSURE_WAY_OF_MEASURE:
					pObject->sValue.us = m_pressure.way;
				break;
				case OFFSET_PRESSURE_TEMPO_ALARM_HIGH_THRESHOLD:
					pObject->sValue.us = m_pressure.tempoAlarmMax;
				break;
				case OFFSET_PRESSURE_VALUE_ALARM_HIGH_THRESHOLD:
					pObject->sValue.us = m_pressure.valueAlarmMax;
				break;
				case OFFSET_PRESSURE_TEMPO_ALARM_DOWN_THRESHOLD:
					pObject->sValue.us = m_pressure.tempoAlarmMin;
				break;
				case OFFSET_PRESSURE_VALUE_ALARM_DOWN_THRESHOLD:
					pObject->sValue.us = m_pressure.valueAlarmMin;
				break;
				/*case OFFSET_PRESSURE_NUMBER_RECORDS:
					pObject->sValue.us = m_pressure.nbRecords;
				break;
				case OFFSET_PRESSURE_NUMBER_STATISTIC_RECORDS:
					pObject->sValue.us = m_pressure.nbStatistics;
				break;*/
				case OFFSET_PRESSURE_HYSTERESYS_COEFFICIENT:
					pObject->sValue.us = m_pressure.coefHysteresys;
				break;
				case OFFSET_PRESSURE_VALUE:
					pObject->sTime = m_equipment.getTexTime(m_pressure.time);
					pObject->sValue.us = m_pressure.value;
				break;
				case OFFSET_PRESSURE_STATISTIC_MIN:
					pObject->sTime = m_equipment.getTexTime(m_pressure.timeStatic);
					pObject->sValue.us = m_pressure.valueMin;
				break;
				case OFFSET_PRESSURE_STATISTIC_MAX:
					pObject->sTime = m_equipment.getTexTime(m_pressure.timeStatic);
					pObject->sValue.us = m_pressure.valueMax;
				break;
				case OFFSET_PRESSURE_STATISTIC_MEAN:
					pObject->sTime = m_equipment.getTexTime(m_pressure.timeStatic);
					pObject->sValue.us = m_pressure.valueMean;
				break;
				
				default:
					bFound = false;
				break;
			}	
			if(bFound)
				pObject->usState = DEVIO_OK;		
			else
				pObject->usState = DEVIO_NOT_FOUND;
		}		
	}
}


void ActionReadData::decodePressureParam()
{
	DevIOTime now = DevIOTime::now();

	for(int i=0;i < m_readWriteRequest->usNumberOfData;i++)
	{
		PDEVIO_SRV_OBJECT pObject = &m_readWriteRequest->sObject[i];
		pObject->sTime = now;
		USHORT usRegister;
		USHORT usByte;
		if(!m_equipment.decodeAddress(std::string((PSZ) pObject->aucAddress),&usRegister,&usByte))
		{
			pObject->usState = DEVIO_BAD_OBJECT;
		}
		else
		{
			bool bFound=true;
			
			switch(usRegister)
			{
				case PRESSURE_ACQUISITION_PERIOD:
					pObject->sValue.us = m_pressureParam.aquisitionPeriod;
				break;
				case PRESSURE_RECORD_PERIOD:
					pObject->sValue.us = m_pressureParam.recordPeriod;
				break;
				case PRESSURE_STATISTICS_PERIOD:
					pObject->sValue.us = m_pressureParam.statisticPeriod;
				break;
				case PRESSURE_NB_RECORD_PREVIOUS_ALARM:
					pObject->sValue.us = m_pressureParam.sizeRecordsBeforAl;
				break;
				case PRESSURE_NB_RECORD_POSTERIOR_ALARM:
					pObject->sValue.us = m_pressureParam.sizeRecordsAfterAl;
				break;
				default:
					bFound = false;
				break;
			}	
			if(bFound)
				pObject->usState = DEVIO_OK;		
			else
				pObject->usState = DEVIO_NOT_FOUND;
		}		
	}
}



void ActionReadData::decodeCounter()
{
	DevIOTime now = DevIOTime::now();

	for(int i=0;i < m_readWriteRequest->usNumberOfData;i++)
	{
		PDEVIO_SRV_OBJECT pObject = &m_readWriteRequest->sObject[i];
		pObject->sTime = now;
		USHORT usRegister;
		USHORT usByte;
		if(!m_equipment.decodeAddress(std::string((PSZ) pObject->aucAddress),&usRegister,&usByte))
		{
			pObject->usState = DEVIO_BAD_OBJECT;
		}
		else
		{
			bool bFound=true;
			
			switch(usRegister)
			{
				case COUNTING_MANAGMENT:
					if(usByte == BIT_COUNTING_ACTIVE)
						pObject->sValue.b = m_counting.active? TRUE : FALSE; 
					else
						bFound = false;	
				break;
				case COUNTING_ACQUISITION_PERIOD:
					pObject->sValue.us = m_counting.aquisitionPeriod;
				break;
				case COUNTING_NB_DOWN_DEGLITCH:
					pObject->sValue.us = m_counting.nbDownDeglitch;
				break;
				case COUNTING_NB_UP_DEGLITCH:
					pObject->sValue.us = m_counting.nbUpDeglitch;
				break;
				case COUNTING_IMPULSION_DM3:
					pObject->sValue.us = m_counting.impulsionDM3;
				break;
				case VOLUME_ACQUISITION_PERIOD:
					pObject->sValue.us = m_counting.volumeAquisitionPeriod;
				break;
			/*	case COUNTING_NB_RECORDS:
					pObject->sValue.us = m_counting.nbRecords;
				break;*/
				case COUNTING_VALUE:
					pObject->sTime = m_equipment.getTexTime(m_counting.time);
					pObject->sValue.ul = m_counting.counter;
				break;
				case VOLUME_VALUE:
					pObject->sTime = m_equipment.getTexTime(m_counting.time);
					pObject->sValue.ul = m_counting.volume;
				break;
				default:
					bFound = false;
				break;
			}	
			if(bFound)
				pObject->usState = DEVIO_OK;		
			else
				pObject->usState = DEVIO_NOT_FOUND;
		}		
	}
}


void ActionReadData::decodeInputParam()
{
	DevIOTime now = DevIOTime::now();

	for(int i=0;i < m_readWriteRequest->usNumberOfData;i++)
	{
		PDEVIO_SRV_OBJECT pObject = &m_readWriteRequest->sObject[i];
		pObject->sTime = now;
		USHORT usRegister;
		USHORT usByte;
		if(!m_equipment.decodeAddress(std::string((PSZ) pObject->aucAddress),&usRegister,&usByte))
		{
			pObject->usState = DEVIO_BAD_OBJECT;
		}
		else
		{
			bool bFound=true;
			switch(usRegister - m_startRegister)
			{
				case OFFSET_DIGITAL_INPUT_MANAGMENT:
					if(usByte == BIT_ACTIVE)
						pObject->sValue.b = m_inputParam.active? TRUE : FALSE; 
					else if(usByte == BIT_POLARIZE_ENTRY)
						pObject->sValue.b = m_inputParam.poralize? TRUE : FALSE;
					else if(usByte == BIT_ALARM_STATE_ACTIVE)
						pObject->sValue.b = m_inputParam.stateAlarmActive? TRUE : FALSE;
					else
						bFound = false;	
					break;
				case OFFSET_DIGITAL_INPUT_ALARM_TEMPORISTION:
					pObject->sValue.us = m_inputParam.alarmTempo;
					break;
				
				default:
					bFound = false;
				break;
			}
			if(bFound)
				pObject->usState = DEVIO_OK;		
			else
				pObject->usState = DEVIO_NOT_FOUND;
		}
	}
}

void ActionReadData::decodeInputs()
{
	DevIOTime now = DevIOTime::now();

	for(int i=0;i < m_readWriteRequest->usNumberOfData;i++)
	{
		PDEVIO_SRV_OBJECT pObject = &m_readWriteRequest->sObject[i];
		pObject->sTime = now;
		USHORT usRegister;
		USHORT usByte;
		if(!m_equipment.decodeAddress(std::string((PSZ) pObject->aucAddress),&usRegister,&usByte))
		{
			pObject->usState = DEVIO_BAD_OBJECT;
		}
		else
		{
			bool bFound=true;
			
			switch(usRegister)
			{
				case DIGITAL_INPUT_ACQUISITION_PERIOD:
					pObject->sValue.us = m_inputs.aquisitionPeriod;
				break;
				case DIGITAL_INPUT_VALUE:
					pObject->sTime = m_equipment.getTexTime(m_inputs.time);
					if(usByte == BIT_DI_1)
						pObject->sValue.b = m_inputs.input1? TRUE : FALSE; 
					else if(usByte == BIT_DI_2)
						pObject->sValue.b = m_inputs.input2? TRUE : FALSE;
					else if(usByte == BIT_DI_3)
						pObject->sValue.b = m_inputs.input3? TRUE : FALSE;
					else if(usByte == BIT_DI_4)
						pObject->sValue.b = m_inputs.input4? TRUE : FALSE;
					else if(usByte == BIT_DI_5)
						pObject->sValue.b = m_inputs.input5? TRUE : FALSE;
					else if(usByte == BIT_DI_6)
						pObject->sValue.b = m_inputs.input6? TRUE : FALSE;
					else if(usByte == BIT_DI_7)
						pObject->sValue.b = m_inputs.input7? TRUE : FALSE;
					else if(usByte == BIT_DI_8)
						pObject->sValue.b = m_inputs.input8? TRUE : FALSE;
					else
						bFound = false;	
				break;

				default:
					bFound = false;
				break;


			}	
			if(bFound)
				pObject->usState = DEVIO_OK;		
			else
				pObject->usState = DEVIO_NOT_FOUND;
		}		
	}
}

} }