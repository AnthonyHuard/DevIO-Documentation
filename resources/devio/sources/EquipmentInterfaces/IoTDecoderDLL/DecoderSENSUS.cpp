//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2021					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4244 4275 4786 4251)
#endif

#include "DecoderSENSUS.h"
#include "SENSUS.h"
#include <DevIOKitValue.h>
#include <DevIoKitMemory.h>

#include <boost/assign.hpp>

namespace DevIO { namespace IoT {

#define COPY_FIELD(f) do { if( msgData.f.validAndNewerThan(f) ) { if( !f.valid()) usDataNumber += 1; f = msgData.f ; } } while(0)
void DecoderSENSUS::MessageData::operator=(const MessageData& msgData)
{
	if( msgData.HasTimestamp && (msgData.Timestamp > Timestamp ) )
	{
		Timestamp = msgData.Timestamp;
		HasTimestamp = msgData.HasTimestamp;
	}

	// Common Data
	COPY_FIELD(SNR);
	COPY_FIELD(LinkQuality);
	COPY_FIELD(SeqNumber);
	COPY_FIELD(RSSI);
	COPY_FIELD(DownlinkAllowed);
	COPY_FIELD(SignalLevel);
	COPY_FIELD(fcnt);

	// Default Message Data
	COPY_FIELD(isEnergy);
	COPY_FIELD(isVolume);
	COPY_FIELD(isPower);
	COPY_FIELD(isFlow);
	COPY_FIELD(isForwardTemp);
	COPY_FIELD(isReturnTemp);
	COPY_FIELD(isDifferentTemp);
	COPY_FIELD(isMeterSerialNbr);
	COPY_FIELD(isErrorCode);
	COPY_FIELD(isEnergyCooling);
	COPY_FIELD(energy);
	COPY_FIELD(volume);
	COPY_FIELD(power);
	COPY_FIELD(flow);
	COPY_FIELD(forwardTemp);
	COPY_FIELD(returnTemp);
	COPY_FIELD(differentTemp);
	COPY_FIELD(meterSerialNbr);
	COPY_FIELD(errorCode);
	COPY_FIELD(energyCooling);

	// Keep Alive Message data
	COPY_FIELD(moduleSerialNbr);
	COPY_FIELD(moduleModelNbr);
	COPY_FIELD(firmwareVersion);
	COPY_FIELD(firmwareRevision);
	COPY_FIELD(resetCause);
	COPY_FIELD(batteryStatus);

	// Unknown command data
	COPY_FIELD(unknownCommand);

	// Config Response data
	COPY_FIELD(intervalTimer);
	
	// Update Config Response data
	COPY_FIELD(configurationStatus);	
} 
//////////////////////////////////////////////////////////////////////////////////////////////
DecoderSENSUS::DecoderSENSUS(IInterface *piInterface, std::string model, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName, const std::string& intf)
	: IDecoder(piInterface, model, historicalRequest, serverName, intf)
	, m_model(model)
{
}

void DecoderSENSUS::MessageData::setSnr(double aSNR,unsigned long aTime)
{
	this->SNR = makeParameter(aSNR, (long) aTime);
	this->usDataNumber++;
}

void DecoderSENSUS::MessageData::setRssi(double aRssiValue,unsigned long aTime)
{
	this->RSSI = makeParameter(aRssiValue, (long) aTime);
	this->usDataNumber++;
}

void DecoderSENSUS::MessageData::setDownlinkAllowed(std::string aDownlinkAllowedStr, unsigned long aTime)
{
	this->DownlinkAllowed = makeParameter((aDownlinkAllowedStr == "true") ? true : false, (long)aTime);
	this->usDataNumber++;
}

void DecoderSENSUS::MessageData::setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime)
{
	this->LinkQuality = makeParameter(aLnkQuality, (long) aTime, DEVIO_DATA_BYTE);
	this->usDataNumber++;
}

void DecoderSENSUS::MessageData::setSeqNumber(unsigned int aSeqNumber,unsigned long aTime)
{
	this->SeqNumber = makeParameter((unsigned long) aSeqNumber, (long) aTime);
	this->usDataNumber++;
}

void DecoderSENSUS::MessageData::setSignalLevel(BYTE aSignalLevel,unsigned long aTime)
{
	this->SignalLevel = makeParameter(aSignalLevel, (long) aTime);
	this->usDataNumber++;
}

void DecoderSENSUS::MessageData::setFcnt(unsigned int aFcntValue,unsigned long aTime)
{
	this->fcnt = makeParameter(aFcntValue, (long) aTime);
	this->usDataNumber++;
}

void DecoderSENSUS::MessageData::setPort(unsigned int aPortValue,unsigned long aTime)
{
	this->port = makeParameter(aPortValue, (long) aTime);
	//this->usDataNumber++;
}

bool DecoderSENSUS::DecodeOneMessage(const std::string& type, const std::string& payload_cleartext, time_t& timestamp, CommonMsg& commonMsg)
{
	MessageData& msgData= static_cast<MessageData&>(commonMsg); 
	if (type == "uplink" && payload_cleartext.length() > 0 && timestamp)
	{
		msgData.Timestamp = timestamp ;
		msgData.HasTimestamp = true;

		//Data
		std::vector<byte> data = HexStringToBytes(payload_cleartext);
		unsigned int port = 0;
		if(msgData.port.valid())
			port = msgData.port;
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nDecodeOneMessage: port value not founded");
			return false;
		}

		switch(port)
		{
			case 1: //Default Message
				{
					if(data.size() < 2)
						return false;

					defaultMessage(data, msgData);
				}
				break;
			case 10: //Keep Alive Message
				{
					if(data.size() < 15)
						return false;

					if(data.size() >= 16)
					{
						msgData.batteryStatus = makeParameter((BYTE)data[15], msgData.Timestamp);
						msgData.usDataNumber += 1;
					}

					msgData.moduleSerialNbr = makeParameter(messageflipForMSB(data[0], data[1], data[2], data[3]), msgData.Timestamp);
					msgData.moduleModelNbr = makeParameter(messageflipForMSB(data[4], data[5], data[6], data[7]), msgData.Timestamp);
					msgData.firmwareVersion = makeParameter(getVersion(data[8], data[9]), msgData.Timestamp);
					msgData.firmwareRevision = makeParameter(getRevision(data[10], data[11], data[12], data[13]), msgData.Timestamp);
					msgData.resetCause = makeParameter((BYTE)data[14], msgData.Timestamp);
					msgData.usDataNumber += 5;
				}
				break;
			case 55: //Unknown command
				{
					if(data.size() < 1)
						return false;

					msgData.unknownCommand = makeParameter((data[0] == 0xFF), msgData.Timestamp);
					msgData.usDataNumber += 1;
				}
				break;
			case 98: //Config Response
				{
					if(data.size() < 2)
						return false;

					msgData.intervalTimer = makeParameter((unsigned short)( data[1] * 0x100U + data[0]) , msgData.Timestamp);
					msgData.usDataNumber += 1;
				}
				break;
			case 99: //Update Config Response
				{
					if(data.size() < 1)
						return false;

					msgData.configurationStatus = makeParameter((BYTE)data[0], msgData.Timestamp);
					msgData.usDataNumber += 1;
				}
				break;
			default:
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nDecodeOneMessage: port value (%d) not supported") % port;
				return false;
		}
	}

	return true;
}

void DecoderSENSUS::defaultMessage(std::vector<byte>& data, MessageData& msgData)
{
	size_t pos = 2;
	// Byte 0 - Bit0 – Energy is present
	msgData.isEnergy = makeParameter((data[0] & 0x01) != 0, msgData.Timestamp);
	if(msgData.isEnergy && data.size() >= pos + 4)
	{
		msgData.energy = makeParameter(messageSigned(data[pos], data[pos + 1], data[pos + 2], data[pos + 3]), msgData.Timestamp);
		pos += 4;
		msgData.usDataNumber += 2;
	}

	// Byte 0 - Bit1 – Volume is present
	msgData.isVolume = makeParameter((data[0] & 0x02) != 0, msgData.Timestamp); 
	if(msgData.isVolume && data.size() >= pos + 4)
	{
		msgData.volume = makeParameter(messageSigned(data[pos], data[pos + 1], data[pos + 2], data[pos + 3]), msgData.Timestamp);
		pos += 4;
		msgData.usDataNumber += 2;
	}

	// Byte 0 - Bit2 – Power is present
	msgData.isPower = makeParameter((data[0] & 0x04) != 0, msgData.Timestamp); 
	if(msgData.isPower && data.size() >= pos + 4)
	{
		msgData.power = makeParameter(messageFloatIEEE754(data[pos], data[pos + 1], data[pos + 2], data[pos + 3]), msgData.Timestamp);
		pos += 4;
		msgData.usDataNumber += 2;
	}

	// Byte 0 - Bit3 – Flow is present 
	msgData.isFlow = makeParameter((data[0] & 0x08) != 0, msgData.Timestamp);
	if(msgData.isFlow && data.size() >= pos + 4)
	{
		msgData.flow = makeParameter(messageFloatIEEE754(data[pos], data[pos + 1], data[pos + 2], data[pos + 3]), msgData.Timestamp);
		pos += 4;
		msgData.usDataNumber += 2;
	}

	// Byte 0 - Bit4 – Forward temperature is present
	msgData.isForwardTemp = makeParameter((data[0] & 0x10) != 0, msgData.Timestamp);
	if(msgData.isForwardTemp && data.size() >= pos + 2)
	{
		msgData.forwardTemp = makeParameter(messageTemperature(data[pos], data[pos + 1]), msgData.Timestamp);
		pos += 2;
		msgData.usDataNumber += 2;
	}

	// Byte 0 - Bit5 – Return temperature is present 
	msgData.isReturnTemp = makeParameter((data[0] & 0x20) !=0, msgData.Timestamp);
	if(msgData.isReturnTemp && data.size() >= pos + 2)
	{
		msgData.returnTemp = makeParameter(messageTemperature(data[pos], data[pos + 1]), msgData.Timestamp);
		pos += 2;
		msgData.usDataNumber += 2;	
	}

	// Byte 0 - Bit6 – Different temperature is present 
	msgData.isDifferentTemp = makeParameter((data[0] & 0x40) != 0, msgData.Timestamp);	
	if(msgData.isDifferentTemp && data.size() >= pos + 4)
	{
		msgData.differentTemp = makeParameter(messageTemperature(data[pos], data[pos + 1], data[pos + 2], data[pos + 3]), msgData.Timestamp);
		pos += 4;
		msgData.usDataNumber += 2;
	}

	// Byte 0 - Bit7 – Meter serial number is present
	msgData.isMeterSerialNbr = makeParameter((data[0] & 0x80) !=0, msgData.Timestamp);	
	if(msgData.isMeterSerialNbr && data.size() >= pos + 4)
	{
		msgData.meterSerialNbr = makeParameter(messageflipForMSB(data[pos], data[pos + 1], data[pos + 2], data[pos + 3]), msgData.Timestamp);
		pos += 4;
		msgData.usDataNumber += 2;
	}

	// Byte 1 - Bit0 – Error code is present 
	msgData.isErrorCode = makeParameter((data[1] & 0x01) != 0, msgData.Timestamp);
	if(msgData.isErrorCode && data.size() >= pos + 2)
	{
		msgData.errorCode = makeParameter((unsigned short)(data[pos + 1] * 0x100U + data[pos]) , msgData.Timestamp);
		pos += 2;
		msgData.usDataNumber += 2;
	}

	// Byte 1 - Bit1 – Energy Cooling is present
	msgData.isEnergyCooling = makeParameter((data[1] & 0x02) != 0, msgData.Timestamp);
	if(msgData.isEnergyCooling && data.size() >= pos + 4)
	{
		msgData.energyCooling = makeParameter(messageSigned(data[pos], data[pos + 1], data[pos + 2], data[pos + 3]), msgData.Timestamp);
		pos += 4;
		msgData.usDataNumber += 2;
	}
}

// by default -> byte order Little-endian (LSB).
unsigned int DecoderSENSUS::messageflipForMSB(byte first, byte second, byte third, byte fourth) 
{
	ULONG msb = 0;
	msb  = fourth;  msb <<= 8;
	msb += third;	msb <<= 8;
	msb += second;  msb <<= 8;
	msb += first;
	return msb;
}

float DecoderSENSUS::messageTemperature(byte first, byte second)
{
	 int temp= second * 0x100U + first;
	 if (0x8000 & temp)
        temp = - (0x010000 - temp);
    return (float)temp/100;
}

float DecoderSENSUS::messageTemperature(byte first, byte second, byte third, byte fourth)
{
	int temp = fourth* 0x1000000U + third * 0x10000U + second * 0x100U +first;
	if (0x80000000 & temp)
        temp = - (0x100000000 - temp);	  
    return (float)temp/1000;
}

int DecoderSENSUS::messageSigned(byte first, byte second, byte third, byte fourth)
{
	int s = fourth* 0x1000000U + third * 0x10000U + second * 0x100U +first;
	if (0x80000000 & s)
        s = - (0x100000000 - s);	  
    return s;
}

typedef union {  
    float f; 
    struct
    { 
        unsigned int mantissa : 23; 
        unsigned int exponent : 8; 
        unsigned int sign : 1; 
    } ieee; 
} ieee754;
float DecoderSENSUS::messageFloatIEEE754(byte first, byte second, byte third, byte fourth) 
{
	ieee754 output;
    output.ieee.mantissa = (unsigned int)((third & 0x7F) * 0x10000U + second * 0x100U + first); 
    output.ieee.exponent = (unsigned int)(((fourth & 0x7F) << 1) + ((third & 0x80) >> 7)); 

	if(0x80 &fourth)
		output.ieee.sign = 1;
	else
		output.ieee.sign = 0;

	return output.f;
}

std::string DecoderSENSUS::getVersion(byte first, byte second)
{
	std::stringstream ss;
	ss << (USHORT)second << '.' << (USHORT)first;
	return ss.str();
}

std::string DecoderSENSUS::getRevision(byte first, byte second, byte third, byte fourth)
{
	std::stringstream ss;
	ss << "0x" << std::hex << std::setfill('0') << std::setw(8) << messageflipForMSB(first, second, third, fourth);
	return ss.str();
}

bool DecoderSENSUS::DecodeMessage(const json_spirit::mArray& dataArray)
{
	for( auto i = dataArray.size(); i-- > 0; )
	{
		if( dataArray[i].type() != json_spirit::obj_type )
			return false;

		MessageData msgData;
		json_spirit::mObject obj = dataArray[i].get_obj();
		
		
		m_piInterface->PrepareDecode(obj, this, msgData);

		if (msgData.usDataNumber > 0 && msgData.HasTimestamp)
		{
			lastValidMsgData = msgData; // Sauvegarder le dernier historique valide temporairement
			long lastSampleDate = 0;
			std::string sLastSampledate(m_historicalRequest->sHistorical.achIEContext); // date (TimeStamp) de l'échantillon le plus récent dans le context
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

		if(i == 0) //Dernier Echantillon
		{
			if (lastValidMsgData.usDataNumber > 0 && lastValidMsgData.HasTimestamp)
				unsolicitedSend(lastValidMsgData); //Dernier Historique ----> Envoyer unsolicitedRead du dernier historique valide
		}
	}
	return true;
}

void DecoderSENSUS::setRecord(MessageData& msgData)
{
	_DEVIO_HISTO_RECORD sRecord;
	memset(&sRecord,0,sizeof(sRecord));
	sRecord.usState = DEVIO_OK;
	sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;			
	sRecord.sTime.ulTimeT = (ULONG)msgData.Timestamp;

	for(int i=0; i < m_historicalRequest->usNumberOfData; i++)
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
	
			if( boost::iequals(dataAddress, ADD_SNR) && msgData.SNR.valid())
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
			else if (boost::iequals(dataAddress, ADD_DOWNLINK_ALLOWED) && msgData.DownlinkAllowed.valid())
			{
				sRecord.usState = devioValue << msgData.DownlinkAllowed;
			}
			else if( boost::iequals(dataAddress, ADD_SIGNAL_LEVEL) && msgData.SignalLevel.valid())
			{
				sRecord.usState = devioValue << msgData.SignalLevel;
			}
			else if( boost::iequals(dataAddress, ADD_FCNT) && msgData.fcnt.valid())
			{
				sRecord.usState = devioValue << msgData.fcnt;
			}
			else if( boost::iequals(dataAddress, ADD_IS_ENERGY) && msgData.isEnergy.valid()) // -----Default Message -----
			{
				sRecord.usState = devioValue << msgData.isEnergy;
			}
			else if( boost::iequals(dataAddress, ADD_IS_VOLUME) && msgData.isVolume.valid())
			{
				sRecord.usState = devioValue << msgData.isVolume;
			}
			else if( boost::iequals(dataAddress, ADD_IS_POWER) && msgData.isPower.valid())
			{
				sRecord.usState = devioValue << msgData.isPower;
			}
			else if( boost::iequals(dataAddress, ADD_IS_FLOW) && msgData.isFlow.valid())
			{
				sRecord.usState = devioValue << msgData.isFlow;
			}
			else if( boost::iequals(dataAddress, ADD_IS_FORWARD_TEMP) && msgData.isForwardTemp.valid())
			{
				sRecord.usState = devioValue << msgData.isForwardTemp;
			}
			else if( boost::iequals(dataAddress, ADD_IS_RETURN_TEMP) && msgData.isReturnTemp.valid())
			{
				sRecord.usState = devioValue << msgData.isReturnTemp;
			}
			else if( boost::iequals(dataAddress, ADD_IS_DIFFERENT_TEMP) && msgData.isDifferentTemp.valid())
			{
				sRecord.usState = devioValue << msgData.isDifferentTemp;
			}
			else if( boost::iequals(dataAddress, ADD_IS_METER_SERIAL_NBR) && msgData.isMeterSerialNbr.valid())
			{
				sRecord.usState = devioValue << msgData.isMeterSerialNbr;
			}
			else if( boost::iequals(dataAddress, ADD_IS_ERROR_CODE) && msgData.isErrorCode.valid())
			{
				sRecord.usState = devioValue << msgData.isErrorCode;
			}
			else if( boost::iequals(dataAddress, ADD_IS_ENERGY_COOLING) && msgData.isEnergyCooling.valid())
			{
				sRecord.usState = devioValue << msgData.isEnergyCooling;
			}
			else if( boost::iequals(dataAddress, ADD_ENERGY) && msgData.energy.valid())
			{
				sRecord.usState = devioValue << msgData.energy;
			}
			else if( boost::iequals(dataAddress, ADD_VOLUME) && msgData.volume.valid())
			{
				sRecord.usState = devioValue << msgData.volume;
			}
			else if( boost::iequals(dataAddress, ADD_POWER) && msgData.power.valid())
			{
				sRecord.usState = devioValue << msgData.power;
			}
			else if( boost::iequals(dataAddress, ADD_FLOW) && msgData.flow.valid())
			{
				sRecord.usState = devioValue << msgData.flow;
			}
			else if( boost::iequals(dataAddress, ADD_FORWARD_TEMP) && msgData.forwardTemp.valid())
			{
				sRecord.usState = devioValue << msgData.forwardTemp;
			}
			else if( boost::iequals(dataAddress, ADD_RETURN_TEMP) && msgData.returnTemp.valid())
			{
				sRecord.usState = devioValue << msgData.returnTemp;
			}
			else if( boost::iequals(dataAddress, ADD_DIFFERENT_TEMP) && msgData.differentTemp.valid())
			{
				sRecord.usState = devioValue << msgData.differentTemp;
			}
			else if( boost::iequals(dataAddress, ADD_IS_METER_SERIAL_NBR) && msgData.meterSerialNbr.valid())
			{
				sRecord.usState = devioValue << msgData.meterSerialNbr;
			}
			else if( boost::iequals(dataAddress, ADD_ERROR_CODE) && msgData.errorCode.valid())
			{
				sRecord.usState = devioValue << msgData.errorCode;
			}
			else if( boost::iequals(dataAddress, ADD_ENERGY_COOLING) && msgData.energyCooling.valid())
			{
				sRecord.usState = devioValue << msgData.energyCooling;
			}
			else if( boost::iequals(dataAddress, ADD_MODULE_SERIAL_NBR) && msgData.moduleSerialNbr.valid()) // ----- Keep Alive Message -----
			{
				sRecord.usState = devioValue << msgData.moduleSerialNbr;
			}
			else if( boost::iequals(dataAddress, ADD_MODULE_MODEL_NBR) && msgData.moduleModelNbr.valid())
			{
				sRecord.usState = devioValue << msgData.moduleModelNbr;
			}
			else if( boost::iequals(dataAddress, ADD_FIRMWARE_VERSION) && msgData.firmwareVersion.valid())
			{
				sRecord.usState = devioValue << msgData.firmwareVersion;
			}
			else if( boost::iequals(dataAddress, ADD_FIRMWARE_REVISION) && msgData.firmwareRevision.valid())
			{
				sRecord.usState = devioValue << msgData.firmwareRevision;
			}
			else if( boost::iequals(dataAddress, ADD_RESET_CAUSE) && msgData.resetCause.valid())
			{
				sRecord.usState = devioValue << msgData.resetCause;
			}
			else if( boost::iequals(dataAddress, ADD_BATTERY_STATUS) && msgData.batteryStatus.valid())
			{
				sRecord.usState = devioValue << msgData.batteryStatus;
			}
			else if( boost::iequals(dataAddress, ADD_UNKNOWN_COMMAND) && msgData.unknownCommand.valid()) // ----- Unknown command -----
			{
				sRecord.usState = devioValue << msgData.unknownCommand;
			}
			else if( boost::iequals(dataAddress, ADD_INTERVAL_TIMER) && msgData.intervalTimer.valid()) // ----- Config Response -----
			{
				sRecord.usState = devioValue << msgData.intervalTimer;
			}
			else if( boost::iequals(dataAddress, ADD_CONF_STATUS) && msgData.configurationStatus.valid()) // ----- Update Config Response -----
			{
				sRecord.usState = devioValue << msgData.configurationStatus;
			}

			if (sRecord.usState == DEVIO_OK)
			{
				sRecord.sValue = devioValue.value();
				DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
			}
		}
	}
}

void DecoderSENSUS::unsolicitedSend(MessageData& msgData, bool realunsoll)
{
	ULONG ulStrLen = 0;
	if(msgData.firmwareVersion.valid() )
		ulStrLen += std::string(msgData.firmwareVersion).size() * sizeof(USHORT);

	if(msgData.firmwareRevision.valid() )
		ulStrLen += std::string(msgData.firmwareRevision).size() * sizeof(USHORT);

	ULONG usLen = sizeof(DEVIO_SRV_READ) + (msgData.usDataNumber-1) * sizeof( DEVIO_SRV_OBJECT ) + ulStrLen;
	DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead( (PDEVIO_SRV_READ)DevIOMemAlloc(usLen) );
	memset(pSrvRead.get(), 0, usLen);

	PCHAR pvData = ((PCHAR)pSrvRead.get()) + sizeof(DEVIO_SRV_READ) + (msgData.usDataNumber-1) * sizeof( DEVIO_SRV_OBJECT );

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
			return;
	}
	else
	{
		std::string Address((PSZ)m_historicalRequest->sHistorical.aucDirFileEquipment);
		size_t found = Address.find(ADD_RESS_SEPARATOR);
		if( found == std::string::npos )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nunsolicitedSend Invalid address:%s ") % Address;
			return;
		}
		deviceId = Address.substr(0,found);
		blocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
	}

	if (blocAddress.length())
	{
		strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), blocAddress.c_str());

		for(int usCmp=0; usCmp < msgData.usDataNumber; usCmp++)
		{
			DEVIO_SRV_OBJECT& object = pSrvRead->sObject[usCmp];
			std::string aucAddress= deviceId + ((deviceId != "")?ADD_RESS_SEPARATOR:"");
			object.usTypeIO = DEVIO_INPUT;
			object.usState = DEVIO_OK;
			
			if( msgData.SNR.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.SNR;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.SNR.timestamp();
				aucAddress += ADD_SNR;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.SNR.reset();
				continue;
			}
			if( msgData.LinkQuality.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.LinkQuality;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.LinkQuality.timestamp();
				aucAddress += ADD_LNK_QUALITY;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.LinkQuality.reset();
				continue;
			}
			if( msgData.SeqNumber.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_ULONG;
				pSrvRead->sObject[usCmp].sValue.ul = msgData.SeqNumber;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.SeqNumber.timestamp();
				aucAddress += ADD_SEQUENCE_NUMBER;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.SeqNumber.reset();
				continue;
			}
			if( msgData.RSSI.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.RSSI;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.RSSI.timestamp();
				aucAddress += ADD_RSSI;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.RSSI.reset();
				continue;
			}
			if (msgData.DownlinkAllowed.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.DownlinkAllowed;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.DownlinkAllowed.timestamp();
				aucAddress += ADD_DOWNLINK_ALLOWED;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.DownlinkAllowed.reset();
				continue;
			}
			if( msgData.SignalLevel.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.SignalLevel;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.SignalLevel.timestamp();
				aucAddress += ADD_SIGNAL_LEVEL;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.SignalLevel.reset();
				continue;
			}
			if( msgData.fcnt.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_UINT;
				pSrvRead->sObject[usCmp].sValue.ui = msgData.fcnt;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.fcnt.timestamp();
				aucAddress += ADD_FCNT;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.fcnt.reset();
				continue;
			}
			if( msgData.isEnergy.valid() )
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.isEnergy;
				object.sTime.ulTimeT = msgData.isEnergy.timestamp();
				aucAddress += ADD_IS_ENERGY;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.isEnergy.reset();
				continue;
			}
			if( msgData.isVolume.valid() )
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.isVolume;
				object.sTime.ulTimeT = msgData.isVolume.timestamp();
				aucAddress += ADD_IS_VOLUME;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.isVolume.reset();
				continue;
			}
			if( msgData.isPower.valid() )
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.isPower;
				object.sTime.ulTimeT = msgData.isPower.timestamp();
				aucAddress += ADD_IS_POWER;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.isPower.reset();
				continue;
			}
			if( msgData.isFlow.valid() )
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.isFlow;
				object.sTime.ulTimeT = msgData.isFlow.timestamp();
				aucAddress += ADD_IS_FLOW;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.isFlow.reset();
				continue;
			}
			if( msgData.isForwardTemp.valid() )
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.isForwardTemp;
				object.sTime.ulTimeT = msgData.isForwardTemp.timestamp();
				aucAddress += ADD_IS_FORWARD_TEMP;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.isForwardTemp.reset();
				continue;
			}
			if( msgData.isReturnTemp.valid() )
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.isReturnTemp;
				object.sTime.ulTimeT = msgData.isReturnTemp.timestamp();
				aucAddress += ADD_IS_RETURN_TEMP;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.isReturnTemp.reset();
				continue;
			}
			if( msgData.isDifferentTemp.valid() )
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.isDifferentTemp;
				object.sTime.ulTimeT = msgData.isDifferentTemp.timestamp();
				aucAddress += ADD_IS_DIFFERENT_TEMP;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.isDifferentTemp.reset();
				continue;
			}
			if( msgData.isMeterSerialNbr.valid() )
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.isMeterSerialNbr;
				object.sTime.ulTimeT = msgData.isMeterSerialNbr.timestamp();
				aucAddress += ADD_IS_METER_SERIAL_NBR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.isMeterSerialNbr.reset();
				continue;
			}
			if( msgData.isErrorCode.valid() )
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.isErrorCode;
				object.sTime.ulTimeT = msgData.isErrorCode.timestamp();
				aucAddress += ADD_IS_ERROR_CODE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.isErrorCode.reset();
				continue;
			}
			if( msgData.isEnergyCooling.valid() )
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.isEnergyCooling;
				object.sTime.ulTimeT = msgData.isEnergyCooling.timestamp();
				aucAddress += ADD_IS_ENERGY_COOLING;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.isEnergyCooling.reset();
				continue;
			}
			if( msgData.energy.valid() )
			{
				object.usType = DEVIO_DATA_INT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.energy;
				object.sTime.ulTimeT = msgData.energy.timestamp();
				aucAddress += ADD_ENERGY;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.energy.reset();
				continue;
			}
			if( msgData.volume.valid() )
			{
				object.usType = DEVIO_DATA_INT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.volume;
				object.sTime.ulTimeT = msgData.volume.timestamp();
				aucAddress += ADD_VOLUME;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.volume.reset();
				continue;
			}
			if( msgData.power.valid() )
			{
				object.usType = DEVIO_DATA_FLOAT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.power;
				object.sTime.ulTimeT = msgData.power.timestamp();
				aucAddress += ADD_POWER;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.power.reset();
				continue;
			}
			if( msgData.flow.valid() )
			{
				object.usType = DEVIO_DATA_FLOAT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.flow;
				object.sTime.ulTimeT = msgData.flow.timestamp();
				aucAddress += ADD_FLOW;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.flow.reset();
				continue;
			}
			if( msgData.forwardTemp.valid() )
			{
				object.usType = DEVIO_DATA_FLOAT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.forwardTemp;
				object.sTime.ulTimeT = msgData.forwardTemp.timestamp();
				aucAddress += ADD_FORWARD_TEMP;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.forwardTemp.reset();
				continue;
			}
			if( msgData.returnTemp.valid() )
			{
				object.usType = DEVIO_DATA_FLOAT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.returnTemp;
				object.sTime.ulTimeT = msgData.returnTemp.timestamp();
				aucAddress += ADD_RETURN_TEMP;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.returnTemp.reset();
				continue;
			}
			if( msgData.differentTemp.valid() )
			{
				object.usType = DEVIO_DATA_FLOAT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.differentTemp;
				object.sTime.ulTimeT = msgData.differentTemp.timestamp();
				aucAddress += ADD_DIFFERENT_TEMP;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.differentTemp.reset();
				continue;
			}
			if( msgData.meterSerialNbr.valid() )
			{
				object.usType = DEVIO_DATA_UINT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.meterSerialNbr;
				object.sTime.ulTimeT = msgData.meterSerialNbr.timestamp();
				aucAddress += ADD_METER_SERIAL_NBR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.meterSerialNbr.reset();
				continue;
			}
			if( msgData.errorCode.valid() )
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.errorCode;
				object.sTime.ulTimeT = msgData.errorCode.timestamp();
				aucAddress += ADD_ERROR_CODE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.errorCode.reset();
				continue;
			}
			if( msgData.energyCooling.valid() )
			{
				object.usType = DEVIO_DATA_INT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.energyCooling;
				object.sTime.ulTimeT = msgData.energyCooling.timestamp();
				aucAddress += ADD_ENERGY_COOLING;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.energyCooling.reset();
				continue;
			}
			if( msgData.meterSerialNbr.valid() )
			{
				object.usType = DEVIO_DATA_UINT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.meterSerialNbr;
				object.sTime.ulTimeT = msgData.meterSerialNbr.timestamp();
				aucAddress += ADD_MODULE_SERIAL_NBR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.meterSerialNbr.reset();
				continue;
			}
			if( msgData.moduleSerialNbr.valid() )
			{
				object.usType = DEVIO_DATA_UINT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.moduleSerialNbr;
				object.sTime.ulTimeT = msgData.moduleSerialNbr.timestamp();
				aucAddress += ADD_MODULE_SERIAL_NBR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.moduleSerialNbr.reset();
				continue;
			}
			if( msgData.moduleModelNbr.valid() )
			{
				object.usType = DEVIO_DATA_UINT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.moduleModelNbr;
				object.sTime.ulTimeT = msgData.moduleModelNbr.timestamp();
				aucAddress += ADD_MODULE_MODEL_NBR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.moduleModelNbr.reset();
				continue;
			}
			if( msgData.firmwareVersion.valid())
			{
				object.usType = DEVIO_DATA_STRING;
				std::string firmwareVersion = msgData.firmwareVersion;
				
				object.sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
				object.sValue.sBuffer.usLengthMax = firmwareVersion.size() *sizeof(USHORT);
				object.sValue.sBuffer.usLength = firmwareVersion.size() *sizeof(USHORT);
				object.sValue.sBuffer.pvData = pvData;
				pvData += object.sValue.sBuffer.usLengthMax;

				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << firmwareVersion;
				object.sTime.ulTimeT = msgData.firmwareVersion.timestamp();
				aucAddress += ADD_FIRMWARE_VERSION;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.firmwareVersion.reset();
				continue;
			}
			if( msgData.firmwareRevision.valid())
			{
				object.usType = DEVIO_DATA_STRING;
				std::string firmwareRevision = msgData.firmwareRevision;
				
				object.sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
				object.sValue.sBuffer.usLengthMax = firmwareRevision.size() *sizeof(USHORT);
				object.sValue.sBuffer.usLength = firmwareRevision.size() *sizeof(USHORT);
				object.sValue.sBuffer.pvData = pvData;
				pvData += object.sValue.sBuffer.usLengthMax;

				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << firmwareRevision;
				object.sTime.ulTimeT = msgData.firmwareRevision.timestamp();
				aucAddress += ADD_FIRMWARE_REVISION;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.firmwareRevision.reset();
				continue;
			}
			if( msgData.resetCause.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.resetCause;
				object.sTime.ulTimeT = msgData.resetCause.timestamp();
				aucAddress += ADD_RESET_CAUSE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.resetCause.reset();
				continue;
			}
			if( msgData.batteryStatus.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.batteryStatus;
				object.sTime.ulTimeT = msgData.batteryStatus.timestamp();
				aucAddress += ADD_BATTERY_STATUS;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.batteryStatus.reset();
				continue;
			}
			if( msgData.unknownCommand.valid() )
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.unknownCommand;
				object.sTime.ulTimeT = msgData.unknownCommand.timestamp();
				aucAddress += ADD_UNKNOWN_COMMAND;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.unknownCommand.reset();
				continue;
			}
			if( msgData.intervalTimer.valid() )
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.intervalTimer;
				object.sTime.ulTimeT = msgData.intervalTimer.timestamp();
				aucAddress += ADD_INTERVAL_TIMER;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.intervalTimer.reset();
				continue;
			}
			if( msgData.configurationStatus.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.configurationStatus;
				object.sTime.ulTimeT = msgData.configurationStatus.timestamp();
				aucAddress += ADD_CONF_STATUS;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.configurationStatus.reset();
				continue;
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
// Send Unsollicited History
void DecoderSENSUS::SendUnsollData(std::string parameter)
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

#define SET_HISTORICAL_RECORD_S(address, param)						\
	do { \
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) ); \
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + address; \
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);\
		devioHistoRecord.usObjectType = DEVIO_DATA_STRING; \
		DevIO::kit::AutoValue devioValue(static_cast<e_DEVIO_Objects>(devioHistoRecord.usObjectType), devioHistoRecord.sValue); \
		devioHistoRecord.usState = devioValue << lastValidMsgData.param; \
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.param.timestamp(); \
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord ); \
	} while(0)

	// Common Data
	if(lastValidMsgData.SNR.valid()){ SET_HISTORICAL_RECORD_D(ADD_SNR, SNR);}
	if(lastValidMsgData.LinkQuality.valid()){ SET_HISTORICAL_RECORD(ADD_LNK_QUALITY, DEVIO_DATA_BYTE, LinkQuality);}
	if(lastValidMsgData.SeqNumber.valid()){ SET_HISTORICAL_RECORD(ADD_SEQUENCE_NUMBER, DEVIO_DATA_ULONG, SeqNumber);}
	if(lastValidMsgData.RSSI.valid()){ SET_HISTORICAL_RECORD_D(ADD_RSSI, RSSI);}
	if (lastValidMsgData.DownlinkAllowed.valid()) { SET_HISTORICAL_RECORD(ADD_DOWNLINK_ALLOWED, DEVIO_DATA_BOOL, DownlinkAllowed); }
	if(lastValidMsgData.SignalLevel.valid()){ SET_HISTORICAL_RECORD(ADD_SIGNAL_LEVEL, DEVIO_DATA_BYTE, SignalLevel);}
	if(lastValidMsgData.fcnt.valid()){ SET_HISTORICAL_RECORD(ADD_FCNT, DEVIO_DATA_UINT, fcnt);}
	// Default Message
	if (lastValidMsgData.isEnergy.valid()) { SET_HISTORICAL_RECORD(ADD_IS_ENERGY, DEVIO_DATA_BOOL, isEnergy); }
	if (lastValidMsgData.isVolume.valid()) { SET_HISTORICAL_RECORD(ADD_IS_VOLUME, DEVIO_DATA_BOOL, isVolume); }
	if (lastValidMsgData.isPower.valid()) { SET_HISTORICAL_RECORD(ADD_IS_POWER, DEVIO_DATA_BOOL, isPower); }
	if (lastValidMsgData.isFlow.valid()) { SET_HISTORICAL_RECORD(ADD_IS_FLOW, DEVIO_DATA_BOOL, isFlow); }
	if (lastValidMsgData.isForwardTemp.valid()) { SET_HISTORICAL_RECORD(ADD_IS_FORWARD_TEMP, DEVIO_DATA_BOOL, isForwardTemp); }
	if (lastValidMsgData.isReturnTemp.valid()) { SET_HISTORICAL_RECORD(ADD_IS_RETURN_TEMP, DEVIO_DATA_BOOL, isReturnTemp); }
	if (lastValidMsgData.isDifferentTemp.valid()) { SET_HISTORICAL_RECORD(ADD_IS_DIFFERENT_TEMP, DEVIO_DATA_BOOL, isDifferentTemp); }
	if (lastValidMsgData.isMeterSerialNbr.valid()) { SET_HISTORICAL_RECORD(ADD_IS_METER_SERIAL_NBR, DEVIO_DATA_BOOL, isMeterSerialNbr); }
	if (lastValidMsgData.isErrorCode.valid()) { SET_HISTORICAL_RECORD(ADD_IS_ERROR_CODE, DEVIO_DATA_BOOL, isErrorCode); }
	if (lastValidMsgData.isEnergyCooling.valid()) { SET_HISTORICAL_RECORD(ADD_IS_ENERGY_COOLING, DEVIO_DATA_BOOL, isEnergyCooling); }
	if (lastValidMsgData.energy.valid()) { SET_HISTORICAL_RECORD(ADD_ENERGY, DEVIO_DATA_INT, energy); }
	if (lastValidMsgData.volume.valid()) { SET_HISTORICAL_RECORD(ADD_VOLUME, DEVIO_DATA_INT, volume); }
	if (lastValidMsgData.power.valid()) { SET_HISTORICAL_RECORD_F(ADD_POWER, power); }
	if (lastValidMsgData.flow.valid()) { SET_HISTORICAL_RECORD_F(ADD_FLOW, flow); }
	if (lastValidMsgData.forwardTemp.valid()) { SET_HISTORICAL_RECORD_F(ADD_FORWARD_TEMP, forwardTemp); }
	if (lastValidMsgData.returnTemp.valid()) { SET_HISTORICAL_RECORD_F(ADD_RETURN_TEMP, returnTemp); }
	if (lastValidMsgData.differentTemp.valid()) { SET_HISTORICAL_RECORD_D(ADD_DIFFERENT_TEMP, differentTemp); }
	if (lastValidMsgData.meterSerialNbr.valid()) { SET_HISTORICAL_RECORD(ADD_METER_SERIAL_NBR, DEVIO_DATA_UINT, meterSerialNbr); }
	if (lastValidMsgData.errorCode.valid()) { SET_HISTORICAL_RECORD(ADD_ERROR_CODE, DEVIO_DATA_USHORT, errorCode); }
	if (lastValidMsgData.energyCooling.valid()) { SET_HISTORICAL_RECORD(ADD_ENERGY_COOLING, DEVIO_DATA_INT, energyCooling); }
	// Keep Alive Message
	if (lastValidMsgData.moduleSerialNbr.valid()) { SET_HISTORICAL_RECORD(ADD_MODULE_SERIAL_NBR, DEVIO_DATA_UINT, moduleSerialNbr); }
	if (lastValidMsgData.moduleModelNbr.valid()) { SET_HISTORICAL_RECORD(ADD_MODULE_MODEL_NBR, DEVIO_DATA_UINT, moduleModelNbr); }
	if (lastValidMsgData.firmwareVersion.valid()) { SET_HISTORICAL_RECORD_S(ADD_FIRMWARE_VERSION, firmwareVersion); }
	if (lastValidMsgData.firmwareRevision.valid()) { SET_HISTORICAL_RECORD_S(ADD_FIRMWARE_REVISION, firmwareRevision); }
	if (lastValidMsgData.resetCause.valid()) { SET_HISTORICAL_RECORD(ADD_RESET_CAUSE, DEVIO_DATA_BYTE, resetCause); }
	if (lastValidMsgData.batteryStatus.valid()) { SET_HISTORICAL_RECORD(ADD_BATTERY_STATUS, DEVIO_DATA_BYTE, batteryStatus); }
	// Unknown command
	if (lastValidMsgData.unknownCommand.valid()) { SET_HISTORICAL_RECORD(ADD_UNKNOWN_COMMAND, DEVIO_DATA_BOOL, unknownCommand); }
	// Config Response
	if (lastValidMsgData.intervalTimer.valid()) { SET_HISTORICAL_RECORD(ADD_INTERVAL_TIMER, DEVIO_DATA_USHORT, intervalTimer); }
	// Update Config Response
	if (lastValidMsgData.configurationStatus.valid()) { SET_HISTORICAL_RECORD(ADD_CONF_STATUS, DEVIO_DATA_BYTE, configurationStatus); }

}

void DecoderSENSUS::DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink, bool isFr, 
	bool &isblocDownlink, std::string Model, bool isPayLoad, std::string deviceID, bool OneDevice, std::string coeff, std::set<byte> Slaves)
{
	// Default Message
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_IS_ENERGY,			DEVIO_DATA_BOOL,isFr? "Energie presente":"Energy is present","",Model,deviceID, "","1=present 0=not",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_IS_VOLUME,			DEVIO_DATA_BOOL,isFr? "Volume present":"Volume is present","",Model,deviceID, "","1=present 0=not",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_IS_POWER,			DEVIO_DATA_BOOL,isFr? "Puissance presente":"Power is present","",Model,deviceID, "","1=present 0=not",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_IS_FLOW,				DEVIO_DATA_BOOL,isFr? "Debit present":"Flow is present","",Model,deviceID, "","1=present 0=not",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_IS_FORWARD_TEMP,		DEVIO_DATA_BOOL,isFr? "Temp direct presente":"Forward temp is present","",Model,deviceID, "","1=present 0=not",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_IS_RETURN_TEMP,		DEVIO_DATA_BOOL,isFr? "Temp de retour presente":"Return temp is present","",Model,deviceID, "","1=present 0=not",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_IS_DIFFERENT_TEMP,	DEVIO_DATA_BOOL,isFr? "Difference de temp presente":"Different temp is present","",Model,deviceID, "","1=present 0=not",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_IS_METER_SERIAL_NBR,	DEVIO_DATA_BOOL,isFr? "Num serie compteur present":"Meter serial number is present","",Model,deviceID, "","1=present 0=not",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_IS_ERROR_CODE,		DEVIO_DATA_BOOL,isFr? "Code erreur present":"Error code is present","",Model,deviceID, "","1=present 0=not",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_IS_ENERGY_COOLING,	DEVIO_DATA_BOOL,isFr? "Energie de refroidissement presente":"Energy Cooling is present","",Model,deviceID, "","1=present 0=not",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ENERGY,				DEVIO_DATA_INT,isFr? "Energie":"Energy","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_VOLUME,				DEVIO_DATA_INT,isFr? "Volume":"Volume","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_POWER,				DEVIO_DATA_FLOAT,isFr? "Puissance":"Power","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_FLOW,				DEVIO_DATA_FLOAT,isFr? "Debit":"Flow","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_FORWARD_TEMP,		DEVIO_DATA_FLOAT,isFr? "Temp direct":"Forward temp","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_RETURN_TEMP,			DEVIO_DATA_FLOAT,isFr? "Temp de retour":"Return temp","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_DIFFERENT_TEMP,		DEVIO_DATA_FLOAT,isFr? "Difference de temp":"Different temp","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_METER_SERIAL_NBR,	DEVIO_DATA_UINT,isFr? "Num serie compteur":"Meter serial nbr","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ERROR_CODE,			DEVIO_DATA_USHORT,isFr? "Code erreur":"Error code","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ENERGY_COOLING,		DEVIO_DATA_INT,isFr? "Energie de refroidissement":"Energy Cooling","",Model,deviceID, "","",OneDevice);
	// Keep Alive Message
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_MODULE_SERIAL_NBR,	DEVIO_DATA_UINT,isFr? "Num serie du module":"Module serial nbr","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_MODULE_MODEL_NBR,	DEVIO_DATA_UINT,isFr? "Num modele du module":"Module model nbr","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_FIRMWARE_VERSION,	DEVIO_DATA_STRING,isFr? "Version firmware":"Firmware version","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_FIRMWARE_REVISION,	DEVIO_DATA_STRING, isFr? "Revision firmware":"Firmware revision","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_RESET_CAUSE,			DEVIO_DATA_BYTE,isFr? "Reinitialiser la cause":"Reset cause","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_BATTERY_STATUS,		DEVIO_DATA_BYTE,isFr? "Etat batterie":"Battery status","",Model,deviceID, "","",OneDevice);
	// Unknown command
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_UNKNOWN_COMMAND,		DEVIO_DATA_BOOL,isFr? "Commande inconnue":"Unknown command","",Model,deviceID, "","",OneDevice);
	// Config Response
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_INTERVAL_TIMER,		DEVIO_DATA_USHORT,isFr? "Minuterie intervalle":"Interval timer","",Model,deviceID, "","",OneDevice);
	// Update Config Response
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CONF_STATUS,			DEVIO_DATA_BYTE,isFr? "Etat conf":"Conf status","",Model,deviceID, "","",OneDevice);
}
}}