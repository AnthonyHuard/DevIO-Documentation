//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2018					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4244 4275 4786 4251)
#endif

#include "DecoderElsys.h"
#include "ELSYS.h"
#include <DevIOKitValue.h>
#include <DevIoKitMemory.h>
namespace DevIO { namespace IoT {

void DecoderElsys::MessageData::operator=(const MessageData& msgData)
{
	if( msgData.HasTimestamp && (msgData.Timestamp > Timestamp ) )
	{
		Timestamp = msgData.Timestamp;
		HasTimestamp = msgData.HasTimestamp;
	}

	if( msgData.SNR.validAndNewerThan(SNR) )
	{
		if( !SNR.valid() )
			usDataNumber += 1;

		SNR = msgData.SNR ;
	}

	if( msgData.LinkQuality.validAndNewerThan(LinkQuality) )
	{
		if( !LinkQuality.valid() )
			usDataNumber += 1;

		LinkQuality = msgData.LinkQuality ;
	}

	if( msgData.SeqNumber.validAndNewerThan(SeqNumber) )
	{
		if( !SeqNumber.valid())
			usDataNumber += 1;

		SeqNumber = msgData.SeqNumber ;
	}

	if( msgData.RSSI.validAndNewerThan(RSSI) )
	{
		if( !RSSI.valid() )
			usDataNumber += 1;

		RSSI = msgData.RSSI ;
	}

	if( msgData.SignalLevel.validAndNewerThan(SignalLevel))
	{
		if( !SignalLevel.valid())
			usDataNumber += 1;

		SignalLevel = msgData.SignalLevel ;
	}

	if( msgData.fcnt.validAndNewerThan(fcnt))
	{
		if( !fcnt.valid())
			usDataNumber += 1;

		fcnt = msgData.fcnt ;
	}

	if( msgData.Temperature.validAndNewerThan(Temperature) )
	{
		if( !Temperature.valid())
			usDataNumber += 1;

		Temperature = msgData.Temperature ;
	}

	if( msgData.ExtTemp1.validAndNewerThan(ExtTemp1) )
	{
		if( !ExtTemp1.valid())
			usDataNumber += 1;

		ExtTemp1 = msgData.ExtTemp1 ;
	}

	if( msgData.ExtTemp2.validAndNewerThan(ExtTemp2) )
	{
		if( !ExtTemp2.valid())
			usDataNumber += 1;

		ExtTemp2 = msgData.ExtTemp2 ;
	}

	if( msgData.ExtTemperature.validAndNewerThan(ExtTemperature) )
	{
		if( !ExtTemperature.valid())
			usDataNumber += 1;

		ExtTemperature = msgData.ExtTemperature ;
	}

	if( msgData.IntTemperature.validAndNewerThan(IntTemperature) )
	{
		if( !IntTemperature.valid())
			usDataNumber += 1;

		IntTemperature = msgData.IntTemperature ;
	}

	if( msgData.Humidity.validAndNewerThan(Humidity) )
	{
		if( !Humidity.valid())
			usDataNumber += 1;

		Humidity = msgData.Humidity ;
	}

	if( msgData.Luminosity.validAndNewerThan(Luminosity) )
	{
		if( !Luminosity.valid())
			usDataNumber += 1;

		Luminosity = msgData.Luminosity ;
	}

	if( msgData.CO2.validAndNewerThan(CO2) )
	{
		if( !CO2.valid())
			usDataNumber += 1;

		CO2 = msgData.CO2 ;
	}

	if( msgData.Sound.validAndNewerThan(Sound) )
	{
		if( !Sound.valid() )
			usDataNumber += 1;

		Sound = msgData.Sound ;
	}

	if( msgData.Pressure.validAndNewerThan(Pressure) )
	{
		if( !Pressure.valid() )
			usDataNumber += 1;

		Pressure = msgData.Pressure ;
	}

	if( msgData.Motion.validAndNewerThan(Motion) )
	{
		if( !Motion.valid() )
			usDataNumber += 1;

		Motion = msgData.Motion ;
	}

	if( msgData.AccMotion.validAndNewerThan(AccMotion) )
	{
		if( !AccMotion.valid() )
			usDataNumber += 1;

		AccMotion = msgData.AccMotion ;
	}

	if( msgData.ExtWaterLeak.validAndNewerThan(ExtWaterLeak) )
	{
		if( !ExtWaterLeak.valid() )
			usDataNumber += 1;

		ExtWaterLeak = msgData.ExtWaterLeak ;
	}

	if( msgData.Battery.validAndNewerThan(Battery) )
	{
		if( !Battery.valid() )
			usDataNumber += 1;

		Battery = msgData.Battery ;
	}

	if( msgData.Analog1.validAndNewerThan(Analog1) )
	{
		if( !Analog1.valid() )
			usDataNumber += 1;

		Analog1 = msgData.Analog1 ;
	}

	if( msgData.Analog2.validAndNewerThan(Analog2) )
	{
		if( !Analog2.valid() )
			usDataNumber += 1;

		Analog2 = msgData.Analog2 ;
	}

	if( msgData.Pulse1.validAndNewerThan(Pulse1) )
	{
		if( !Pulse1.valid() )
			usDataNumber += 1;

		Pulse1 = msgData.Pulse1 ;
	}

	if( msgData.Pulse2.validAndNewerThan(Pulse2) )
	{
		if( !Pulse2.valid() )
			usDataNumber += 1;

		Pulse2 = msgData.Pulse2 ;
	}

	if( msgData.ExtDistance.validAndNewerThan(ExtDistance) )
	{
		if( !ExtDistance.valid() )
			usDataNumber += 1;

		ExtDistance = msgData.ExtDistance ;
	}

	if( msgData.Pulse1ABS.validAndNewerThan(Pulse1ABS) )
	{
		if( !Pulse1ABS.valid() )
			usDataNumber += 1;

		Pulse1ABS = msgData.Pulse1ABS ;
	}

	if( msgData.Pulse2ABS.validAndNewerThan(Pulse2ABS) )
	{
		if( !Pulse2ABS.valid() )
			usDataNumber += 1;

		Pulse2ABS = msgData.Pulse2ABS ;
	}

	if( msgData.Occupancy.validAndNewerThan(Occupancy) )
	{
		if( !Occupancy.valid() )
			usDataNumber += 1;

		Occupancy = msgData.Occupancy ;
	}

	if( msgData.Lat.validAndNewerThan(Lat) )
	{
		if( !Lat.valid() )
			usDataNumber += 1;

		Lat = msgData.Lat ;
	}

	if( msgData.Long.validAndNewerThan(Long) )
	{
		if( !Long.valid() )
			usDataNumber += 1;

		Long = msgData.Long ;
	}

	if( msgData.ExtDigital.validAndNewerThan(ExtDigital) )
	{
		if( !ExtDigital.valid() )
			usDataNumber += 1;

		ExtDigital = msgData.ExtDigital ;
	}

	if( msgData.AccelerationX.validAndNewerThan(AccelerationX) )
	{
		if( !AccelerationX.valid() )
			usDataNumber += 1;

		AccelerationX = msgData.AccelerationX ;
	}

	if( msgData.AccelerationY.validAndNewerThan(AccelerationY) )
	{
		if( !AccelerationY.valid() )
			usDataNumber += 1;

		AccelerationY = msgData.AccelerationY ;
	}

	if( msgData.AccelerationZ.validAndNewerThan(AccelerationZ) )
	{
		if( !AccelerationZ.valid() )
			usDataNumber += 1;

		AccelerationZ = msgData.AccelerationZ ;
	}
}
	//////////////////////////////////////////////////////////////////////////////////////////////
DecoderElsys::DecoderElsys(IInterface *piInterface,std::string model,DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName,const std::string& intf)
	: IDecoder(piInterface,model,historicalRequest,serverName,intf)
{
}
//Decoder le message
void DecoderElsys::MessageData::setSnr(double aSNR,unsigned long aTime)
{
	this->SNR = makeParameter(aSNR, (long) aTime);
	this->usDataNumber++;
}
void DecoderElsys::MessageData::setRssi(double aRssiValue,unsigned long aTime)
{
	this->RSSI = makeParameter(aRssiValue, (long) aTime);
	this->usDataNumber++;
}
void DecoderElsys::MessageData::setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime)
{
	this->LinkQuality = makeParameter(aLnkQuality, (long) aTime);
	this->usDataNumber++;
}
void DecoderElsys::MessageData::setSeqNumber(unsigned int aSeqNumber,unsigned long aTime)
{
	this->SeqNumber = makeParameter((unsigned long) aSeqNumber, (long) aTime);
	this->usDataNumber++;
}
void DecoderElsys::MessageData::setSignalLevel(BYTE aSignalLevel,unsigned long aTime)
{
	this->SignalLevel = makeParameter(aSignalLevel, (long) aTime);
	this->usDataNumber++;
}
void DecoderElsys::MessageData::setFcnt(unsigned int aFcntValue,unsigned long aTime)
{
	this->fcnt = makeParameter(aFcntValue, (long) aTime);
	this->usDataNumber++;
}
bool DecoderElsys::DecodeOneMessage(const std::string& type,const std::string& payload_cleartext,time_t& timestamp,CommonMsg& commonMsg)
{
	MessageData& msgData= static_cast<MessageData&>(commonMsg); 
	if (type == "uplink" && payload_cleartext.length() > 0 && timestamp)
	{
		msgData.Timestamp = timestamp ;
		msgData.HasTimestamp = true;
		//Data
		std::vector<byte> data = HexStringToBytes(payload_cleartext);
		for(size_t pos=0;pos<data.size();pos++)
		{
			switch((SType)data[pos])
			{
				case TYPE_TEMP: //Temperature
					{
						msgData.Temperature = makeParameter( GetTemperature(data[pos+1], data[pos+2]), msgData.Timestamp);
						pos+=2;
						msgData.usDataNumber+=1;
					}
				break;
				case TYPE_IR_TEMP: //IR temperature
					{
						msgData.ExtTemperature = makeParameter( GetTemperature(data[pos+1], data[pos+2]), msgData.Timestamp);
						msgData.IntTemperature = makeParameter( GetTemperature(data[pos+3], data[pos+4]), msgData.Timestamp);
						pos+=4;
						msgData.usDataNumber+=2;
					}
				break;
				case TYPE_EXT_TEMP2: //External temp 2
					{
						msgData.ExtTemp2 = makeParameter( GetTemperature(data[pos+1], data[pos+2]), msgData.Timestamp);
						pos+=2;
						msgData.usDataNumber+=1;
					}
				break;
				case TYPE_EXT_TEMP1: //External temp
					{
						msgData.ExtTemp1 = makeParameter( GetTemperature(data[pos+1], data[pos+2]), msgData.Timestamp);
						pos+=2;
						msgData.usDataNumber+=1;
					}
				break;
				case TYPE_RH: //Humidity
					{
						msgData.Humidity = makeParameter( (USHORT)data[pos+1], msgData.Timestamp);
						pos+=1;
						msgData.usDataNumber+=1;
					}
				break;
				case TYPE_ACC: //Acceleration
					{
						msgData.AccelerationX = makeParameter( GetAcceleration(data[pos+1]), msgData.Timestamp);
						msgData.AccelerationX = makeParameter( GetAcceleration(data[pos+2]), msgData.Timestamp);
						msgData.AccelerationX = makeParameter( GetAcceleration(data[pos+3]), msgData.Timestamp);
						pos+=3;
						msgData.usDataNumber+=3;
					}
				break;
				case TYPE_LIGHT: //Light
					{
						msgData.Luminosity= makeParameter( GetUshortVar(data[pos+1], data[pos+2]), msgData.Timestamp);
						pos+=2;
						msgData.usDataNumber+=1;
					}
				break;
				case TYPE_MOTION: //Motion sensor(PIR)
					{
						msgData.Motion = makeParameter( (USHORT)data[pos+1], msgData.Timestamp);
						pos+=1;
						msgData.usDataNumber+=1;
					}
				break;
				case TYPE_CO2: //CO2
					{
						msgData.CO2= makeParameter( GetUshortVar(data[pos+1], data[pos+2]), msgData.Timestamp);
						pos+=2;
						msgData.usDataNumber+=1;
					}
				break;
				case TYPE_VDD: //Battery level
					{
						msgData.Battery= makeParameter( GetUshortVar(data[pos+1], data[pos+2]), msgData.Timestamp);
						pos+=2;
						msgData.usDataNumber+=1;
					}
				break;
				case TYPE_ANALOG1: //Analog input 1
					{
						msgData.Analog1= makeParameter( GetUshortVar(data[pos+1], data[pos+2]), msgData.Timestamp);
						pos+=2;
						msgData.usDataNumber+=1;
					}
				break;
				case TYPE_GPS: //gps
					{
						msgData.Lat = makeParameter( (UINT)((data[pos+1]<<16)|(data[pos+2]<<8)|data[pos+3]), msgData.Timestamp);
						msgData.Long= makeParameter( (UINT)((data[pos+4]<<16)|(data[pos+5]<<8)|data[pos+6]), msgData.Timestamp);
						pos+=6;
						msgData.usDataNumber+=2;
					}
				break;
				case TYPE_PULSE1: //Pulse input 1
					{
						msgData.Pulse1= makeParameter( GetUshortVar(data[pos+1], data[pos+2]), msgData.Timestamp);
						pos+=2;
						msgData.usDataNumber+=1;
					}
				break;
				case TYPE_PULSE1_ABS: //Pulse input 1 absolute value
					{
						msgData.Pulse1ABS= makeParameter( (UINT)((data[pos+1]<<24)|(data[pos+2]<<16)|(data[pos+3]<<8)|(data[pos+4])), msgData.Timestamp);
						pos+=4;
						msgData.usDataNumber+=1;
					}
				break;
				case TYPE_EXT_DIGITAL: //Digital input
					{
						msgData.ExtDigital= makeParameter((data[pos+1] == 1)?false:true, msgData.Timestamp);
						pos+=1;
						msgData.usDataNumber+=1;
					}
				break;
				case TYPE_EXT_DISTANCE: //Distance sensor input 
					{
						msgData.ExtDistance= makeParameter( GetUshortVar(data[pos+1], data[pos+2]), msgData.Timestamp);
						pos+=2;
						msgData.usDataNumber+=1;
					}
				break;
				case TYPE_ACC_MOTION: //Acc motion
					{
						msgData.AccMotion= makeParameter( (USHORT)data[pos+1], msgData.Timestamp);
						pos+=1;
						msgData.usDataNumber+=1;
					}
				break;
				case TYPE_OCCUPANCY: //Body occupancy
					{
						msgData.Occupancy = makeParameter( data[pos+1], msgData.Timestamp);
						pos+=1;
						msgData.usDataNumber+=1;
					}
				break;
				case TYPE_WATERLEAK: //Water leak
					{
						msgData.ExtWaterLeak = makeParameter( (USHORT)data[pos+1], msgData.Timestamp);
						pos+=1;
						msgData.usDataNumber+=1;
					}
				break;
				case TYPE_GRIDEYE: //Grideye data
					pos+=65;
				break;
				case TYPE_PRESSURE: //External Pressure
					{
						msgData.Pressure = makeParameter( GetPressure(data[pos+1] ,data[pos+2] ,data[pos+3] ,data[pos+4]), msgData.Timestamp);
						pos+=4;
						msgData.usDataNumber+=1;
					}
				break;
				case TYPE_SOUND: //Sound
					{
						msgData.Sound =  makeParameter( (double)(data[pos+1]/data[pos+2]), msgData.Timestamp);
						pos+=2;
						msgData.usDataNumber+=1;
					}
				break;
				case TYPE_PULSE2: //Pulse 2
					{
						msgData.Pulse2= makeParameter( GetUshortVar(data[pos+1], data[pos+2]), msgData.Timestamp);
						pos+=2;
						msgData.usDataNumber+=1;
					}
				break;
				case TYPE_PULSE2_ABS: //Pulse input 2 absolute value
					{
						msgData.Pulse2ABS= makeParameter( (UINT)((data[pos+1]<<24)|(data[pos+2]<<16)|(data[pos+3]<<8)|(data[pos+4])), msgData.Timestamp);
						pos+=4;
						msgData.usDataNumber+=1;
					}
				break;
				case TYPE_ANALOG2: //Analog input 2
					{
						msgData.Analog2= makeParameter( GetUshortVar(data[pos+1], data[pos+2]), msgData.Timestamp);
						pos+=2;
						msgData.usDataNumber+=1;
					}
				break;
				default:
					pos=data.size();
				 break;
			}
		}
	}
return true;
}

bool DecoderElsys::DecodeMessage(const json_spirit::mArray& dataArray)
{
	for( size_t i = dataArray.size(); i-- > 0; )
	{
		if( dataArray[i].type() != json_spirit::obj_type )
			return false;
		MessageData msgData;
		json_spirit::mObject obj = dataArray[i].get_obj();	
		m_piInterface->PrepareDecode(obj,this,msgData);

		if (msgData.usDataNumber > 0 && msgData.HasTimestamp)
		{
			lastValidMsgData = msgData; // Sauvegarder le dernier historique valide temporairement
			long lastSampleDate = 0;
			std::string sLastSampledate(m_historicalRequest->sHistorical.achIEContext); // date (TimeStamp) de l'échantillion le plus récent dans le context

			if (StringToValue<long>(m_historicalRequest->sHistorical.achIEContext, lastSampleDate))
			{
				if (lastSampleDate < msgData.Timestamp)
				{
					strcpy(m_historicalRequest->sHistorical.achIEContext, ValueToString<long>(msgData.Timestamp).c_str());
					setRecord(msgData);
				}
			}
			else
			{
				strcpy(m_historicalRequest->sHistorical.achIEContext, ValueToString<long>(msgData.Timestamp).c_str());
				setRecord(msgData);
			}
		}

		if (i == 0) //Dernier Echantillon
		{
			if (lastValidMsgData.usDataNumber > 0 && lastValidMsgData.HasTimestamp)
				unsolicitedSend(lastValidMsgData); //Dernier Historique ----> Envoyer unsolicitedRead du dernier historique valide
		}
	}
	return true;
}

void DecoderElsys::setRecord(MessageData& msgData)
{
	_DEVIO_HISTO_RECORD sRecord;
	memset(&sRecord,0,sizeof(sRecord));
	sRecord.usState = DEVIO_OK;
	sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;			
	sRecord.sTime.ulTimeT = (ULONG)msgData.Timestamp;

	for(DEVIO_OBJECT_NUMBER i=0; i < m_historicalRequest->usNumberOfData; i++)
	{
		DEVIO_SRV_OBJECT& object = m_historicalRequest->sObject[i];
		std::string blocAddress;
		std::string fullAddress;
		std::string dataAddress;
		std::string deviceId;

		if( DecodeTools::tokenizeItemAddress((PSZ)object.aucAddress, blocAddress, fullAddress, dataAddress, deviceId) )
		{
			DevIO::kit::AutoValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);

			strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), blocAddress.c_str());
			strcpy( reinterpret_cast<char*>(sRecord.aucDataAddress), fullAddress.c_str());
			sRecord.usObjectType = object.usType;
			sRecord.usState = DEVIO_NO_OK;

			if( boost::iequals(dataAddress, ADD_TEMP) && msgData.Temperature.valid())
			{
				sRecord.usState = devioValue << msgData.Temperature;
			}
			else if( boost::iequals(dataAddress, ADD_IR_EXT_TEMP) && msgData.ExtTemperature.valid())
			{
				sRecord.usState = devioValue << msgData.ExtTemperature;
			}
			else if( boost::iequals(dataAddress, ADD_IR_INT_TEMP) && msgData.IntTemperature.valid())
			{
				sRecord.usState = devioValue << msgData.IntTemperature;
			}
			else if( boost::iequals(dataAddress, ADD_EXT_TEMP1) && msgData.ExtTemp1.valid())
			{
				sRecord.usState = devioValue << msgData.ExtTemp1;
			}
			else if( boost::iequals(dataAddress, ADD_EXT_TEMP2) && msgData.ExtTemp2.valid())
			{
				sRecord.usState = devioValue << msgData.ExtTemp2;
			}
			else if( boost::iequals(dataAddress, ADD_HR) && msgData.Humidity.valid())
			{
				sRecord.usState = devioValue << msgData.Humidity;
			}
			else if( boost::iequals(dataAddress, ADD_ACC_X) && msgData.AccelerationX.valid())
			{
				sRecord.usState = devioValue << msgData.AccelerationX;
			}
			else if( boost::iequals(dataAddress, ADD_ACC_Y) && msgData.AccelerationY.valid())
			{
				sRecord.usState = devioValue << msgData.AccelerationY;
			}
			else if( boost::iequals(dataAddress, ADD_ACC_Z) && msgData.AccelerationZ.valid())
			{
				sRecord.usState = devioValue << msgData.AccelerationZ;
			}
			else if( boost::iequals(dataAddress, ADD_LUM) && msgData.Luminosity.valid())
			{
				sRecord.usState = devioValue << msgData.Luminosity;
			}
			else if( boost::iequals(dataAddress, ADD_CO2) && msgData.CO2.valid())
			{
				sRecord.usState = devioValue <<  msgData.CO2;
			}
			else if( boost::iequals(dataAddress, ADD_MOTION) &&  msgData.Motion.valid())
			{
				sRecord.usState = devioValue << msgData.Motion;
			}
			else if( boost::iequals(dataAddress, ADD_ACC_MOTION) &&  msgData.AccMotion.valid())
			{
				sRecord.usState = devioValue << msgData.AccMotion;
			}
			else if( boost::iequals(dataAddress, ADD_VDD) && msgData.Battery.valid())
			{
				sRecord.usState = devioValue << msgData.Battery;
			}
			else if( boost::iequals(dataAddress, ADD_ANALOG1) && msgData.Analog1.valid())
			{
				sRecord.usState = devioValue << msgData.Analog1;
			}
			else if( boost::iequals(dataAddress, ADD_ANALOG2) && msgData.Analog2.valid())
			{
				sRecord.usState = devioValue << msgData.Analog2;
			}
			else if( boost::iequals(dataAddress, ADD_LAT) && msgData.Lat.valid())
			{
				sRecord.usState = devioValue << msgData.Lat;
			}
			else if( boost::iequals(dataAddress, ADD_LONG) && msgData.Long.valid())
			{
				sRecord.usState = devioValue << msgData.Long;
			}
			else if( boost::iequals(dataAddress, ADD_PULSE1) && msgData.Pulse1.valid())
			{
				sRecord.usState = devioValue << msgData.Pulse1;
			}
			else if( boost::iequals(dataAddress, ADD_PULSE2) && msgData.Pulse2.valid())
			{
				sRecord.usState = devioValue << msgData.Pulse2;
			}
			else if( boost::iequals(dataAddress, ADD_PULSE1_ABS) && msgData.Pulse1ABS.valid())
			{
				sRecord.usState = devioValue << msgData.Pulse1ABS;
			}
			else if( boost::iequals(dataAddress, ADD_PULSE2_ABS) && msgData.Pulse2ABS.valid())
			{
				sRecord.usState = devioValue << msgData.Pulse2ABS;
			}
			else if( boost::iequals(dataAddress, ADD_EXT_DIGITAL) && msgData.ExtDigital.valid())
			{
				sRecord.usState = devioValue << msgData.ExtDigital;
			}
			else if( boost::iequals(dataAddress, ADD_EXT_DISTANCE) && msgData.ExtDistance.valid())
			{
				sRecord.usState = devioValue << msgData.ExtDistance;
			}
			else if( boost::iequals(dataAddress, ADD_OCCUPANCY) && msgData.Occupancy.valid())
			{
				sRecord.usState = devioValue << msgData.Occupancy;
			}
			else if( boost::iequals(dataAddress, ADD_WATERLEAK) && msgData.ExtWaterLeak.valid())
			{
				sRecord.usState = devioValue << msgData.ExtWaterLeak;
			}
			else if( boost::iequals(dataAddress, ADD_PRESSURE) && msgData.Pressure.valid())
			{
				sRecord.usState = devioValue << msgData.Pressure;
			}
			else if( boost::iequals(dataAddress, ADD_SOUND) && msgData.Sound.valid())
			{
				sRecord.usState = devioValue << msgData.Sound;
			}
			else if( boost::iequals(dataAddress, ADD_SNR) && msgData.SNR.valid())
			{
				sRecord.usState = devioValue << msgData.SNR;
			}
			else if( boost::iequals(dataAddress, ADD_LNK_QUALITY) && msgData.LinkQuality.valid())
			{
				sRecord.usState = devioValue << msgData.LinkQuality;
			}
			else if( boost::iequals(dataAddress, ADD_SEQUENCE_NUMBER) && msgData.SeqNumber.valid())
			{
				sRecord.usState = devioValue <<  msgData.SeqNumber;
			}
			else if( boost::iequals(dataAddress, ADD_RSSI) && msgData.RSSI.valid())
			{
				sRecord.usState = devioValue << msgData.RSSI;
			}
			else if( boost::iequals(dataAddress, ADD_SIGNAL_LEVEL) && msgData.SignalLevel.valid())
			{
				sRecord.usState = devioValue << msgData.SignalLevel;
			}
			else if( boost::iequals(dataAddress, ADD_FCNT) && msgData.fcnt.valid())
			{
				sRecord.usState = devioValue << msgData.fcnt;
			}

			if (sRecord.usState == DEVIO_OK)
			{
				sRecord.sValue = devioValue.value();
				DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
			}
		}
	}
}
void DecoderElsys::unsolicitedSend(MessageData& msgData,bool realunsoll)
{
	ULONG usLen = sizeof(DEVIO_SRV_READ) + (msgData.usDataNumber-1) * sizeof( DEVIO_SRV_OBJECT );
	DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead( (PDEVIO_SRV_READ)DevIOMemAlloc(usLen) );
	memset(pSrvRead.get(), 0, usLen);

	pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
	pSrvRead->hEquipmentHandle						= DEVIO_NO_HANDLE;
	pSrvRead->hBlocHandle							= DEVIO_NO_HANDLE;
	pSrvRead->sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
	pSrvRead->usBlocTypeIO							= DEVIO_INPUT;
	pSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;

	pSrvRead->usNumberOfData = msgData.usDataNumber;

	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), reinterpret_cast<char*>(m_historicalRequest->aucEquipmentAddress));
	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentCallAddress), reinterpret_cast<char*>(m_historicalRequest->aucEquipmentCallAddress));

	std::string blocAddress;
	std::string fullAddress;
	std::string dataAddress;
	std::string deviceId;

	if(!realunsoll)
	{
		if( !DecodeTools::tokenizeItemAddress((PSZ)m_historicalRequest->sObject[0].aucAddress, blocAddress, fullAddress, dataAddress, deviceId) )
		{
			return;
		}
	}
	else
	{
		std::string Address((PSZ)m_historicalRequest->sHistorical.aucDirFileEquipment);
		size_t found = Address.find(ADD_RESS_SEPARATOR);
		if( found == std::string::npos )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nunsolicitedSend Invalid address:%s ") % Address;
			return ;
		}
		deviceId = Address.substr(0,found);
		blocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
	}
	if(blocAddress.length())
	{
		strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), blocAddress.c_str());
		for(int usCmp=0; usCmp < msgData.usDataNumber; usCmp++)
		{
			DEVIO_SRV_OBJECT& object = pSrvRead->sObject[usCmp];
			std::string aucAddress= deviceId + ((deviceId != "")?ADD_RESS_SEPARATOR:"");
			object.usTypeIO = DEVIO_INPUT;
			object.usState = DEVIO_OK;

			if( msgData.Temperature.valid() )
			{
				object.usType = DEVIO_DATA_DOUBLE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Temperature;
				object.sTime.ulTimeT = msgData.Temperature.timestamp();
				aucAddress += ADD_TEMP;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Temperature.reset();
			}
			else if( msgData.ExtTemperature.valid() )
			{
				object.usType = DEVIO_DATA_DOUBLE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.ExtTemperature;
				object.sTime.ulTimeT = msgData.ExtTemperature.timestamp();
				aucAddress += ADD_IR_EXT_TEMP;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.ExtTemperature.reset();
			}
			else if( msgData.IntTemperature.valid() )
			{
				object.usType = DEVIO_DATA_DOUBLE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.IntTemperature;
				object.sTime.ulTimeT = msgData.IntTemperature.timestamp();
				aucAddress += ADD_IR_INT_TEMP;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.IntTemperature.reset();
			}
			else if( msgData.ExtTemp1.valid() )
			{
				object.usType = DEVIO_DATA_DOUBLE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.ExtTemp1;
				object.sTime.ulTimeT = msgData.ExtTemp1.timestamp();
				aucAddress += ADD_EXT_TEMP1;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.ExtTemp1.reset();
			}
			else if( msgData.ExtTemp2.valid() )
			{
				object.usType = DEVIO_DATA_DOUBLE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.ExtTemp2;
				object.sTime.ulTimeT = msgData.ExtTemp2.timestamp();
				aucAddress += ADD_EXT_TEMP2;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.ExtTemp2.reset();
			}
			else if( msgData.Sound.valid() )
			{
				object.usType = DEVIO_DATA_DOUBLE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Sound;
				object.sTime.ulTimeT = msgData.Sound.timestamp();
				aucAddress += ADD_SOUND;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Sound.reset();
			}
			else if( msgData.Pressure.valid() )
			{
				object.usType = DEVIO_DATA_DOUBLE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Pressure;
				object.sTime.ulTimeT = msgData.Pressure.timestamp();
				aucAddress += ADD_PRESSURE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Pressure.reset();
			}
			else if( msgData.Humidity.valid() )
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Humidity;
				object.sTime.ulTimeT = msgData.Humidity.timestamp();
				aucAddress += ADD_HR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Humidity.reset();
			}
			else if( msgData.AccelerationX.valid() )
			{
				object.usType = DEVIO_DATA_SHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.AccelerationX;
				object.sTime.ulTimeT = msgData.AccelerationX.timestamp();
				aucAddress += ADD_ACC_X;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.AccelerationX.reset();
			}
			else if( msgData.AccelerationY.valid() )
			{
				object.usType = DEVIO_DATA_SHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.AccelerationY;
				object.sTime.ulTimeT = msgData.AccelerationY.timestamp();
				aucAddress += ADD_ACC_Y;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.AccelerationY.reset();
			}
			else if( msgData.AccelerationZ.valid() )
			{
				object.usType = DEVIO_DATA_SHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.AccelerationZ;
				object.sTime.ulTimeT = msgData.AccelerationZ.timestamp();
				aucAddress += ADD_ACC_Z;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.AccelerationZ.reset();
			}
			else if( msgData.Luminosity.valid() )
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Luminosity;
				object.sTime.ulTimeT = msgData.Luminosity.timestamp();
				aucAddress += ADD_LUM;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Luminosity.reset();
			}
			else if( msgData.Motion.valid() )
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Motion;
				object.sTime.ulTimeT = msgData.Motion.timestamp();
				aucAddress += ADD_MOTION;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Motion.reset();
			}
			else if( msgData.AccMotion.valid() )
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Luminosity;
				object.sTime.ulTimeT = msgData.Luminosity.timestamp();
				aucAddress += ADD_ACC_MOTION;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Luminosity.reset();
			}
			else if( msgData.CO2.valid() )
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.CO2;
				object.sTime.ulTimeT = msgData.CO2.timestamp();
				aucAddress += ADD_CO2;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.CO2.reset();
			}
			else if( msgData.Battery.valid() )
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Battery;
				object.sTime.ulTimeT = msgData.Battery.timestamp();
				aucAddress += ADD_VDD;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Battery.reset();
			}
			else if( msgData.Analog1.valid() )
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Analog1;
				object.sTime.ulTimeT = msgData.Analog1.timestamp();
				aucAddress += ADD_ANALOG1;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Analog1.reset();
			}
			else if( msgData.Analog2.valid() )
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Analog2;
				object.sTime.ulTimeT = msgData.Analog2.timestamp();
				aucAddress += ADD_ANALOG2;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Analog2.reset();
			}
			else if( msgData.Lat.valid() )
			{
				object.usType = DEVIO_DATA_UINT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Lat;
				object.sTime.ulTimeT = msgData.Lat.timestamp();
				aucAddress += ADD_LAT;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Lat.reset();
			}
			else if( msgData.Long.valid() )
			{
				object.usType = DEVIO_DATA_UINT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Long;
				object.sTime.ulTimeT = msgData.Long.timestamp();
				aucAddress += ADD_LONG;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Long.reset();
			}
			else if( msgData.Pulse1.valid() )
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Pulse1;
				object.sTime.ulTimeT = msgData.Pulse1.timestamp();
				aucAddress += ADD_PULSE1;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Pulse1.reset();
			}
			else if( msgData.Pulse2.valid() )
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Pulse2;
				object.sTime.ulTimeT = msgData.Pulse2.timestamp();
				aucAddress += ADD_PULSE2;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Pulse2.reset();
			}
			else if( msgData.Pulse1ABS.valid() )
			{
				object.usType = DEVIO_DATA_UINT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Pulse1ABS;
				object.sTime.ulTimeT = msgData.Pulse1ABS.timestamp();
				aucAddress += ADD_PULSE1_ABS;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Pulse1ABS.reset();
			}
			else if( msgData.Pulse2ABS.valid() )
			{
				object.usType = DEVIO_DATA_UINT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Pulse2ABS;
				object.sTime.ulTimeT = msgData.Pulse2ABS.timestamp();
				aucAddress += ADD_PULSE2_ABS;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Pulse2ABS.reset();
			}
			else if( msgData.ExtDigital.valid() )
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.ExtDigital;
				object.sTime.ulTimeT = msgData.ExtDigital.timestamp();
				aucAddress += ADD_EXT_DIGITAL;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.ExtDigital.reset();
			}
			else if( msgData.ExtDistance.valid() )
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.ExtDistance;
				object.sTime.ulTimeT = msgData.ExtDistance.timestamp();
				aucAddress += ADD_EXT_DISTANCE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.ExtDistance.reset();
			}
			else if( msgData.ExtWaterLeak.valid() )
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.ExtWaterLeak;
				object.sTime.ulTimeT = msgData.ExtWaterLeak.timestamp();
				aucAddress += ADD_WATERLEAK;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.ExtWaterLeak.reset();
			}
			else if( msgData.Occupancy.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Occupancy;
				object.sTime.ulTimeT = msgData.Occupancy.timestamp();
				aucAddress += ADD_OCCUPANCY;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Occupancy.reset();
			}
			else if( msgData.SNR.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.SNR;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.SNR.timestamp();
				aucAddress += ADD_SNR;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.SNR.reset();
			}
			else if( msgData.LinkQuality.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.LinkQuality;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.LinkQuality.timestamp();
				aucAddress += ADD_LNK_QUALITY;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.LinkQuality.reset();
			}
			else if( msgData.SeqNumber.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_ULONG;
				pSrvRead->sObject[usCmp].sValue.ul = msgData.SeqNumber;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.SeqNumber.timestamp();
				aucAddress += ADD_SEQUENCE_NUMBER;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.SeqNumber.reset();
			}
			else if( msgData.RSSI.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.RSSI;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.RSSI.timestamp();
				aucAddress += ADD_RSSI;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.RSSI.reset();
			}
			else if( msgData.SignalLevel.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.SignalLevel;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.SignalLevel.timestamp();
				aucAddress += ADD_SIGNAL_LEVEL;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.SignalLevel.reset();
			}
			else if( msgData.fcnt.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_UINT;
				pSrvRead->sObject[usCmp].sValue.ui = msgData.fcnt;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.fcnt.timestamp();
				aucAddress += ADD_FCNT;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.fcnt.reset();
			}
			
		}

		DevIOReqSendL( (char*)m_serverName.c_str(),
				DEVIO_RID_UNSOLLICITED_READ,
				pSrvRead.get(),
				usLen,
				DEVIO_PRIORITY_MIDLE_HIGHT);

		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());
	}
}
double DecoderElsys::GetTemperature(byte first, byte second)
{
	 int temp= ((first<<8)|second) &0xFFFF;
	 if (0x8000 & temp)
        temp = - (0x010000 - temp);
    return (double)temp/10;
}
double DecoderElsys::GetPressure(byte first ,byte second ,byte third ,byte fourth)
{
	unsigned int pres= (first<<24)|(second<<16)|(third<<8)|fourth;
	 
    return (double)pres/1000;
}
SHORT DecoderElsys::GetAcceleration(byte first)
{
	byte byAcc = first &0xFF;
    if (0x80 & byAcc) 
        byAcc = - (0x0100 - byAcc);
	 return (SHORT)byAcc;
}

USHORT DecoderElsys::GetUshortVar(byte first ,byte second)
{
	USHORT value= (USHORT)((first<<8)|second);
	 
    return value;
}
void DecoderElsys::SendUnsollData(std::string parameter)
{
	_DEVIO_HISTO_RECORD devioHistoRecord;
	std::string Address((PSZ)m_historicalRequest->sHistorical.aucDirFileEquipment);
	size_t found = Address.find(ADD_RESS_SEPARATOR);
	if( found == std::string::npos )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nSendUnsollData Invalid address:%s ") % Address;
		return ;
	}
	std::string deviceId = Address.substr(0,found);

	memset( &devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD) );
	std::string itemBlocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
	itemBlocAddress.copy( (PSTR) devioHistoRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);
	devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
	devioHistoRecord.usState = DEVIO_OK;

#define SET_HISTORICAL_RECORD(address, type, param)						\
	do { \
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) ); \
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + address; \
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);\
		devioHistoRecord.usObjectType = type; \
		devioHistoRecord.sValue.ui = (UINT)lastValidMsgData.param; \
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.param.timestamp(); \
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord ); \
	} while(0)

#define SET_HISTORICAL_RECORD_SHORT(address, param)						\
	do { \
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) ); \
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + address; \
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);\
		devioHistoRecord.usObjectType = DEVIO_DATA_SHORT; \
		devioHistoRecord.sValue.s = lastValidMsgData.param; \
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.param.timestamp(); \
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord ); \
	} while(0)

#define SET_HISTORICAL_RECORD_D(address, param)						\
	do { \
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) ); \
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + address; \
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);\
		devioHistoRecord.usObjectType = DEVIO_DATA_DOUBLE; \
		devioHistoRecord.sValue.d = lastValidMsgData.param; \
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.param.timestamp(); \
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord ); \
	} while(0)

#define SET_HISTORICAL_RECORD_F(address, param)						\
	do { \
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) ); \
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + address; \
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);\
		devioHistoRecord.usObjectType = DEVIO_DATA_FLOAT; \
		devioHistoRecord.sValue.f = lastValidMsgData.param; \
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.param.timestamp(); \
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord ); \
	} while(0)

	if( lastValidMsgData.SNR.valid())
	{
		SET_HISTORICAL_RECORD_D(ADD_SNR, SNR);
	}
	if( lastValidMsgData.LinkQuality.valid())
	{
		SET_HISTORICAL_RECORD(ADD_LNK_QUALITY, DEVIO_DATA_BYTE, LinkQuality);
	}
	if(  lastValidMsgData.SeqNumber.valid())
	{
		SET_HISTORICAL_RECORD(ADD_SEQUENCE_NUMBER, DEVIO_DATA_ULONG, SeqNumber);
	}
	if( lastValidMsgData.RSSI.valid())
	{
		SET_HISTORICAL_RECORD_D(ADD_RSSI, RSSI);
	}
	if( lastValidMsgData.SignalLevel.valid())
	{
		SET_HISTORICAL_RECORD(ADD_SIGNAL_LEVEL, DEVIO_DATA_BYTE, SignalLevel);
	}
	if( lastValidMsgData.fcnt.valid())
	{
		SET_HISTORICAL_RECORD(ADD_FCNT, DEVIO_DATA_UINT, fcnt);
	}	
	if( lastValidMsgData.Temperature.valid())
	{
		SET_HISTORICAL_RECORD_D(ADD_TEMP, Temperature);
	}	
	if( lastValidMsgData.ExtTemperature.valid())
	{
		SET_HISTORICAL_RECORD_D(ADD_IR_EXT_TEMP, ExtTemperature);
	}	
	if( lastValidMsgData.IntTemperature.valid())
	{
		SET_HISTORICAL_RECORD_D(ADD_IR_INT_TEMP, IntTemperature);
	}	
	if( lastValidMsgData.ExtTemp1.valid())
	{
		SET_HISTORICAL_RECORD_D(ADD_EXT_TEMP1, ExtTemp1);
	}	
	if( lastValidMsgData.ExtTemp2.valid())
	{
		SET_HISTORICAL_RECORD_D(ADD_EXT_TEMP2, ExtTemp2);
	}	
	if( lastValidMsgData.Sound.valid())
	{
		SET_HISTORICAL_RECORD_D(ADD_SOUND, Sound);
	}	
	if( lastValidMsgData.Pressure.valid())
	{
		SET_HISTORICAL_RECORD_D(ADD_PRESSURE, Pressure);
	}	
	if( lastValidMsgData.Humidity.valid())
	{
		SET_HISTORICAL_RECORD(ADD_HR, DEVIO_DATA_USHORT, Humidity);
	}
	if( lastValidMsgData.AccelerationX.valid())
	{
		SET_HISTORICAL_RECORD_SHORT(ADD_ACC_X, AccelerationX);
	}
	if( lastValidMsgData.AccelerationY.valid())
	{
		SET_HISTORICAL_RECORD_SHORT(ADD_ACC_Y, AccelerationY);
	}
	if( lastValidMsgData.AccelerationZ.valid())
	{
		SET_HISTORICAL_RECORD_SHORT(ADD_ACC_Z, AccelerationZ);
	}
	if( lastValidMsgData.Luminosity.valid())
	{
		SET_HISTORICAL_RECORD(ADD_LUM, DEVIO_DATA_USHORT, Luminosity);
	}
	if( lastValidMsgData.Motion.valid())
	{
		SET_HISTORICAL_RECORD(ADD_MOTION, DEVIO_DATA_USHORT, Motion);
	}
	if( lastValidMsgData.AccMotion.valid())
	{
		SET_HISTORICAL_RECORD(ADD_ACC_MOTION, DEVIO_DATA_USHORT, AccMotion);
	}
	if( lastValidMsgData.CO2.valid())
	{
		SET_HISTORICAL_RECORD(ADD_CO2, DEVIO_DATA_USHORT, CO2);
	}
	if( lastValidMsgData.Battery.valid())
	{
		SET_HISTORICAL_RECORD(ADD_VDD, DEVIO_DATA_USHORT, Battery);
	}
	if( lastValidMsgData.Analog1.valid())
	{
		SET_HISTORICAL_RECORD(ADD_ANALOG1, DEVIO_DATA_USHORT, Analog1);
	}
	if( lastValidMsgData.Analog2.valid())
	{
		SET_HISTORICAL_RECORD(ADD_ANALOG2, DEVIO_DATA_USHORT, Analog2);
	}
	if( lastValidMsgData.Lat.valid())
	{
		SET_HISTORICAL_RECORD(ADD_LAT, DEVIO_DATA_UINT, Lat);
	}
	if( lastValidMsgData.Long.valid())
	{
		SET_HISTORICAL_RECORD(ADD_LONG, DEVIO_DATA_UINT, Long);
	}
	if( lastValidMsgData.Pulse1.valid())
	{
		SET_HISTORICAL_RECORD(ADD_PULSE1, DEVIO_DATA_USHORT, Pulse1);
	}
	if( lastValidMsgData.Pulse2.valid())
	{
		SET_HISTORICAL_RECORD(ADD_PULSE2, DEVIO_DATA_USHORT, Pulse2);
	}
	if( lastValidMsgData.Pulse1ABS.valid())
	{
		SET_HISTORICAL_RECORD(ADD_PULSE1_ABS, DEVIO_DATA_UINT, Pulse1ABS);
	}
	if( lastValidMsgData.Pulse2ABS.valid())
	{
		SET_HISTORICAL_RECORD(ADD_PULSE2_ABS, DEVIO_DATA_UINT, Pulse2ABS);
	}
	if( lastValidMsgData.ExtDigital.valid())
	{
		SET_HISTORICAL_RECORD(ADD_EXT_DIGITAL, DEVIO_DATA_BOOL, ExtDigital);
	}
	if( lastValidMsgData.ExtDistance.valid())
	{
		SET_HISTORICAL_RECORD(ADD_EXT_DISTANCE, DEVIO_DATA_USHORT, ExtDistance);
	}
	if( lastValidMsgData.ExtWaterLeak.valid())
	{
		SET_HISTORICAL_RECORD(ADD_WATERLEAK, DEVIO_DATA_USHORT, ExtWaterLeak);
	}
	if( lastValidMsgData.Occupancy.valid())
	{
		SET_HISTORICAL_RECORD(ADD_OCCUPANCY, DEVIO_DATA_BYTE, Occupancy);
	}
}
void DecoderElsys::DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink,std::string Model,bool isPayLoad,std::string deviceID,bool OneDevice,std::string coeff,std::set<byte> Slaves)
{
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TEMP,		DEVIO_DATA_DOUBLE,"Temperature","",Model,deviceID, "","Temperature",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_IR_EXT_TEMP,	DEVIO_DATA_DOUBLE,isFr? "Temperature IR externe":"IR External temperature","",Model,deviceID, "","Temperature",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_IR_INT_TEMP,	DEVIO_DATA_DOUBLE,isFr? "Temperature IR interne":"IR Intternal temperature","",Model,deviceID, "","Temperature",OneDevice);
	
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HR,			DEVIO_DATA_USHORT,isFr? "Humidite":"Humidity","",Model,deviceID, "","Humidite",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_VDD,			DEVIO_DATA_USHORT,isFr? "Niveau de batterie":"Battery Level", "",Model,deviceID, "","mV",OneDevice);

	if (Model == MODEL_ELSYS_ERS || Model == MODEL_ELSYS_ERS_LITE)
	{
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_LUM,			DEVIO_DATA_USHORT,isFr? "Luminosite ":"luminosity","",Model,deviceID, "","lux",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_MOTION,		DEVIO_DATA_USHORT,isFr? "Nbr mouvement":"Nbr motion", "",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CO2,			DEVIO_DATA_USHORT,"Co2","",Model,deviceID, "","ppm",OneDevice);
	}
	else if (Model == MODEL_ELSYS_ESM_5K)
	{
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_LUM,			DEVIO_DATA_USHORT,isFr? "Luminosite ":"luminosity","",Model,deviceID, "","lux",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_MOTION,		DEVIO_DATA_USHORT,isFr? "Nbr mouvement":"Nbr motion", "",Model,deviceID, "","",OneDevice);

		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ACC_X,		DEVIO_DATA_SHORT,"Acceleration X", "",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ACC_Y,		DEVIO_DATA_SHORT,"Acceleration Y", "",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ACC_Z,		DEVIO_DATA_SHORT,"Acceleration Z", "",Model,deviceID, "","",OneDevice);
	}
	else if (Model == MODEL_ELSYS_ERS_DESK || Model == MODEL_ELSYS_ERS_EYE)
	{	
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_LUM,			DEVIO_DATA_USHORT,isFr? "Luminosite ":"luminosity","",Model,deviceID, "","lux",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_MOTION,		DEVIO_DATA_USHORT,isFr? "Nbr mouvement":"Nbr motion", "",Model,deviceID, "","",OneDevice);

		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_OCCUPANCY,	DEVIO_DATA_BYTE,isFr? "Occupation":"Occupancy", "",Model,deviceID, "","",OneDevice);
	}
	else if (Model == MODEL_ELSYS_ELT_1 || Model == MODEL_ELSYS_ELT_2_HP)
	{
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_EXT_TEMP1,	DEVIO_DATA_DOUBLE,isFr? "Temp1 externe":"External temp1","",Model,deviceID, "","Temperature",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_EXT_TEMP2,	DEVIO_DATA_DOUBLE,isFr? "Temp2 externe":"External temp2","",Model,deviceID, "","Temperature",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_PRESSURE,	DEVIO_DATA_DOUBLE,isFr? "Pression":"Pressure", "",Model,deviceID, "","hPa",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_SOUND,		DEVIO_DATA_DOUBLE,isFr? "Niveau de bruit":"Noise Level", "",Model,deviceID, "","dB",OneDevice);

		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ANALOG1,		DEVIO_DATA_USHORT,"Analog1","",Model,deviceID, "","mV",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ANALOG2,		DEVIO_DATA_USHORT,"Analog2","",Model,deviceID, "","mV",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_PULSE1,		DEVIO_DATA_USHORT,isFr? "Nbr d'impulsion 1":"Pulse count 1","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_PULSE2,		DEVIO_DATA_USHORT,isFr? "Nbr d'impulsion 2":"Pulse count 2","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_WATERLEAK,	DEVIO_DATA_USHORT,isFr? "Fuite d'eau externe":"External water leak", "",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_EXT_DISTANCE,DEVIO_DATA_USHORT,isFr? "Distence externe":"External distance", "",Model,deviceID, "","mm",OneDevice);
		
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_PULSE1_ABS,	DEVIO_DATA_UINT,isFr? "Valeur ABS d'impulsion 1":"Absolute value Pulse 1","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_PULSE2_ABS,	DEVIO_DATA_UINT,isFr? "Valeur ABS d'impulsion 2":"Absolute value Pulse 2","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_LAT,			DEVIO_DATA_UINT,"Latitude ","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_LONG,		DEVIO_DATA_UINT,"Longitude","",Model,deviceID, "","",OneDevice);

		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ACC_X,		DEVIO_DATA_SHORT,"Acceleration X", "",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ACC_Y,		DEVIO_DATA_SHORT,"Acceleration Y", "",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ACC_Z,		DEVIO_DATA_SHORT,"Acceleration Z", "",Model,deviceID, "","",OneDevice);

		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_EXT_DIGITAL,	DEVIO_DATA_BOOL,isFr? "Bouton externe":"External Button", "",Model,deviceID, "",isFr? "on/off":"down/upp",OneDevice);		
	}







	


	

	

}
}}