//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4244 4275 4786 4251)
#endif

#include "DecoderEnless.h"
#include "ENLESS.h"
#include "ATIM.h"
#include <boost/regex.hpp>
#include <DevIOKitValue.h>

namespace DevIO { namespace IoT {

void DecoderEnless::MessageData::operator=(const MessageData& msgData)
{
	sCoefA = msgData.sCoefA;
	sCoefB = msgData.sCoefB;

	if( msgData.HasTimestamp && (msgData.Timestamp > Timestamp ) )
	{
		Timestamp = msgData.Timestamp;
		HasTimestamp = msgData.HasTimestamp;
	}

	if( msgData.SNR.validAndNewerThan(SNR) )
	{
		if( !SNR.valid())
			usDataNumber += 1;

		SNR = msgData.SNR ;
	}

	if( msgData.LinkQuality.validAndNewerThan(LinkQuality) )
	{
		if( !LinkQuality.valid())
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
		if( !RSSI.valid())
			usDataNumber += 1;

		RSSI = msgData.RSSI;
	}

	if (msgData.DownlinkAllowed.validAndNewerThan(DownlinkAllowed))
	{
		if (!DownlinkAllowed.valid())
			usDataNumber += 1;

		DownlinkAllowed = msgData.DownlinkAllowed;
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

	if( msgData.Kind.validAndNewerThan(Kind) )
	{
		if( !Kind.valid())
			usDataNumber += 1;

		Kind = msgData.Kind ;
	}

	if( msgData.AlarmType.validAndNewerThan(AlarmType) )
	{
		if( !AlarmType.valid())
			usDataNumber += 1;

		AlarmType = msgData.AlarmType ;
	}

	if( msgData.Battery.validAndNewerThan(Battery) )
	{
		if( !Battery.valid() )
			usDataNumber += 1;

		Battery = msgData.Battery ;
	}

	if( msgData.FirmWareVersion.validAndNewerThan(FirmWareVersion) )
	{
		if( !FirmWareVersion.valid() )
			usDataNumber += 1;

		FirmWareVersion = msgData.FirmWareVersion ;
	}

	if( msgData.Temperature.validAndNewerThan(Temperature) )
	{
		if( !Temperature.valid() )
			usDataNumber += 1;

		Temperature = msgData.Temperature ;
	}

	if( msgData.Humidity.validAndNewerThan(Humidity) )
	{
		if( !Humidity.valid() )
			usDataNumber += 1;

		Humidity = msgData.Humidity;
	}

	if( msgData.Counter1.validAndNewerThan(Counter1) )
	{
		if( !Counter1.valid() )
			usDataNumber += 1;

		Counter1 = msgData.Counter1 ;
	}

	if( msgData.Counter2.validAndNewerThan(Counter2) )
	{
		if( !Counter2.valid() )
			usDataNumber += 1;

		Counter2 = msgData.Counter2 ;
	}

	if( msgData.Counter1C.validAndNewerThan(Counter1C) )
	{
		if( !Counter1C.valid() )
			usDataNumber += 1;

		Counter1C = msgData.Counter1C ;
	}

	if( msgData.Counter2C.validAndNewerThan(Counter2C) )
	{
		if( !Counter2C.valid() )
			usDataNumber += 1;

		Counter2C = msgData.Counter2C ;
	}

	if( msgData.Counter1Direction.validAndNewerThan(Counter1Direction))
	{
		if( !Counter1Direction.valid() )
			usDataNumber += 1;

		Counter1Direction = msgData.Counter1Direction ;
	}

	if( msgData.Counter2Direction .validAndNewerThan(Counter2Direction) )
	{
		if( !Counter2Direction.valid() )
			usDataNumber += 1;

		Counter2Direction = msgData.Counter2Direction ;
	}

	if( msgData.Counter1Tamper.validAndNewerThan(Counter1Tamper))
	{
		if( !Counter1Tamper.valid() )
			usDataNumber += 1;

		Counter1Tamper = msgData.Counter1Tamper ;
	}

	if( msgData.Counter2Tamper.validAndNewerThan(Counter2Tamper) )
	{
		if( !Counter2Tamper.valid() )
			usDataNumber += 1;

		Counter2Tamper = msgData.Counter2Tamper ;
	}

	if( msgData.Counter1Spare.validAndNewerThan(Counter1Spare))
	{
		if( !Counter1Spare.valid() )
			usDataNumber += 1;

		Counter1Spare= msgData.Counter1Spare ;
	}

	if( msgData.Counter2Spare.validAndNewerThan(Counter2Spare) )
	{
		if( !Counter2Spare.valid() )
			usDataNumber += 1;

		Counter2Spare = msgData.Counter2Spare ;
	}

	if( msgData.Counter1Contact.validAndNewerThan(Counter1Contact) )
	{
		if( !Counter1Contact.valid())
			usDataNumber += 1;

		Counter1Contact= msgData.Counter1Contact ;
	}

	if( msgData.Counter2Contact.validAndNewerThan(Counter2Contact) )
	{
		if( !Counter2Contact.valid() )
			usDataNumber += 1;

		Counter2Contact = msgData.Counter2Contact ;
	}

	if( msgData.CO2.validAndNewerThan(CO2) )
	{
		if( !CO2.valid() )
			usDataNumber += 1;

		CO2 = msgData.CO2 ;
	}

	if( msgData.Current.validAndNewerThan(Current) )
	{
		if( !Current.valid() )
			usDataNumber += 1;

		Current = msgData.Current ;
	}

	if( msgData.Voltage.validAndNewerThan(Voltage) )
	{
		if( !Voltage.valid() )
			usDataNumber += 1;

		Voltage = msgData.Voltage ;
	}

	if( msgData.MessageNumber.validAndNewerThan(MessageNumber) )
	{
		if( !MessageNumber.valid() )
			usDataNumber += 1;

		MessageNumber = msgData.MessageNumber ;
	}

	if(msgData.ModbusSlave.validAndNewerThan(ModbusSlave) )
	{
		/*if( !HasModbusSlave )
			usDataNumber += 1;*/
		ModbusSlave = msgData.ModbusSlave;
	}

	if(msgData.ModbusSlave.valid())
	{
		int slave = msgData.ModbusSlave;
		if (msgData.EnergyFields.find(slave) == msgData.EnergyFields.end())
			slave = 0;
		EFieldSlaveMap::const_iterator fsi = msgData.EnergyFields.find(slave);
		if (fsi != msgData.EnergyFields.end())
		{
			const EFieldMap& msgDataFieldMap = fsi->second;
			for (EFieldMap::const_iterator ii = msgDataFieldMap.begin(); ii != msgDataFieldMap.end(); ++ii)
			{
				EnergyField& field = EnergyFields[slave][ii->first];
				if (ii->second.doubleField.validAndNewerThan(field.doubleField))
				{
					if (!field.doubleField.valid())
						usDataNumber += 1;
					field.doubleField = ii->second.doubleField;
				}
				if (ii->second.shortField.validAndNewerThan(field.shortField))
				{
					if (!field.shortField.valid())
						usDataNumber += 1;
					field.shortField = ii->second.shortField;
				}
				else if (ii->second.longField.validAndNewerThan(field.longField))
				{
					if (!field.longField.valid())
						usDataNumber += 1;
					field.longField = ii->second.longField;
				}
				else if (ii->second.floatField.validAndNewerThan(field.floatField))
				{
					if (!field.floatField.valid())
						usDataNumber += 1;
					field.floatField = ii->second.floatField;
				}
			}
		}
	}

	if(msgData.LowTemp.validAndNewerThan(LowTemp))
	{
		if( !LowTemp.valid() )
			usDataNumber += 1;

		LowTemp = msgData.LowTemp;
	}

	if(msgData.HighTemp.validAndNewerThan(HighTemp))
	{
		if( !HighTemp.valid() )
			usDataNumber += 1;

		HighTemp = msgData.HighTemp ;
	}

	if(msgData.LowHum.validAndNewerThan(LowHum))
	{
		if( !LowHum.valid() )
			usDataNumber += 1;

		LowHum = msgData.LowHum ;
	}

	if(msgData.HigHum.validAndNewerThan(HigHum))
	{
		if( !HigHum.valid() )
			usDataNumber += 1;

		HigHum = msgData.HigHum ;
	}

	if(msgData.LowCnt.validAndNewerThan(LowCnt))
	{
		if( !LowCnt.valid() )
			usDataNumber += 1;

		LowCnt = msgData.LowCnt ;
	}

	if(msgData.HighCnt.validAndNewerThan(HighCnt))
	{
		if( !HighCnt.valid() )
			usDataNumber += 1;

		HighCnt = msgData.HighCnt ;
	}
	if(msgData.LowTempTrigger.validAndNewerThan(LowTempTrigger))
	{
		if( !LowTempTrigger.valid() )
			usDataNumber += 1;

		LowTempTrigger = msgData.LowTempTrigger ;
	}

	if(msgData.HighTempTrigger.validAndNewerThan(HighTempTrigger))
	{
		if( !HighTempTrigger.valid() )
			usDataNumber += 1;

		HighTempTrigger = msgData.HighTempTrigger ;
	}

	if(msgData.LowHumTrigger.validAndNewerThan(LowHumTrigger))
	{
		if( !LowHumTrigger.valid() )
			usDataNumber += 1;

		LowHumTrigger = msgData.LowHumTrigger ;
	}

	if(msgData.HigHumTrigger.validAndNewerThan(HigHumTrigger))
	{
		if( !HigHumTrigger.valid() )
			usDataNumber += 1;

		HigHumTrigger = msgData.HigHumTrigger ;
	}

	if(msgData.LowCntTrigger.validAndNewerThan(LowCntTrigger))
	{
		if( !LowCntTrigger.valid() )
			usDataNumber += 1;

		LowCntTrigger = msgData.LowCntTrigger ;
	}

	if(msgData.HighCntTrigger.validAndNewerThan(HighCntTrigger))
	{
		if( !HighCntTrigger.valid() )
			usDataNumber += 1;

		HighCntTrigger = msgData.HighCntTrigger ;
	}
}

//////////////////////////////////////////////////////////////////////////////////////////////
DecoderEnless::DecoderEnless(IInterface *piInterface, std::string model, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName, const std::string& intf, const std::string& parameters)
	: IDecoder(piInterface, model, historicalRequest, serverName, intf)
	, m_parameters(parameters)
{
	if (model.find(MODEL_ENLESS_ENERGY) == 0)
	{
		decodeModelEnlessEnergy(model, m_energySlaveList, m_energyFormatList, m_energyEndianness);

		GetCoeffABFromParameters(m_parameters, msgRequest.sCoefA, msgRequest.sCoefB);
	}

	if (m_historicalRequest.valid())
	{
		for (DEVIO_OBJECT_NUMBER i=0; i < m_historicalRequest->usNumberOfData; i++)
		{
			std::string blocAddress;
			std::string fullAddress;
			std::string dataAddress;
			std::string deviceId;
			if (DecodeTools::tokenizeItemAddress((PSZ)m_historicalRequest->sObject[i].aucAddress, blocAddress, fullAddress, dataAddress, deviceId))
			{
				const boost::regex SlaveRegisterFilter("Field([0-9]+)(?:_Slave([0-9]+))?(_Scaled)?");
				boost::smatch what;

				if( boost::iequals(dataAddress, ADD_SNR) )
					msgRequest.SNR.set();
				else if( boost::iequals(dataAddress, ADD_LNK_QUALITY) )
					msgRequest.LinkQuality.set();
				else if( boost::iequals(dataAddress, ADD_SEQUENCE_NUMBER) )
					msgRequest.SeqNumber.set();	
				else if( boost::iequals(dataAddress, ADD_RSSI) )
					msgRequest.RSSI.set();
				else if (boost::iequals(dataAddress, ADD_DOWNLINK_ALLOWED))
					msgRequest.DownlinkAllowed.set();
				else if( boost::iequals(dataAddress, ADD_SIGNAL_LEVEL) )
					msgRequest.SignalLevel.set();
				else if( boost::iequals(dataAddress, ADD_FCNT) )
					msgRequest.fcnt.set();
				else if( boost::iequals(dataAddress, ADD_KIND)  )
					msgRequest.Kind.set();
				else if( boost::iequals(dataAddress, ADD_ALARM_TYPE)  )
					msgRequest.AlarmType.set();
				else if( boost::iequals(dataAddress, ADD_BATTERY)  )
					msgRequest.Battery.set();
				else if( boost::iequals(dataAddress, ADD_FIRMWARE)  )
					msgRequest.FirmWareVersion.set();
				else if( boost::iequals(dataAddress, ADD_TEMP)  )
					msgRequest.Temperature.set();
				else if( boost::iequals(dataAddress, ADD_HR)  )
					msgRequest.Humidity.set();
				else if( boost::iequals(dataAddress, ADD_IDX1) )
					msgRequest.Counter1.set();
				else if( boost::iequals(dataAddress, ADD_IDX2) )
					msgRequest.Counter2.set();
				else if( boost::iequals(dataAddress, ADD_CIDX1) )
				{
					std::string sParameters((PSZ)m_historicalRequest->sObject[i].aucParameters);
					GetCoeffABFromParameters(sParameters, msgRequest.sCoefA, msgRequest.sCoefB);
					msgRequest.Counter1C.set();
				}
				else if( boost::iequals(dataAddress, ADD_CIDX2) )
				{
					std::string sParameters((PSZ)m_historicalRequest->sObject[i].aucParameters);
					GetCoeffABFromParameters(sParameters, msgRequest.sCoefA, msgRequest.sCoefB);
					msgRequest.Counter2C.set();
				}
				else if( boost::iequals(dataAddress, ADD_IDX1_DIRECTION) )
					msgRequest.Counter1Direction.set();
				else if( boost::iequals(dataAddress, ADD_IDX2_DIRECTION)  )
					msgRequest.Counter2Direction.set();
				else if( boost::iequals(dataAddress, ADD_IDX1_TAMPER)  )
					msgRequest.Counter1Tamper.set();
				else if( boost::iequals(dataAddress, ADD_IDX2_TAMPER)  )
					msgRequest.Counter2Tamper.set();
				else if( boost::iequals(dataAddress, ADD_IDX1_SPARE)  )
					msgRequest.Counter1Spare.set();
				else if( boost::iequals(dataAddress, ADD_IDX2_SPARE)  )
					msgRequest.Counter2Spare.set();
				else if( boost::iequals(dataAddress, ADD_IDX1_CONTACT) )
					msgRequest.Counter1Contact.set();
				else if( boost::iequals(dataAddress, ADD_IDX2_CONTACT)  )
					msgRequest.Counter2Contact.set();
				else if( boost::iequals(dataAddress, ADD_CO2) )
					msgRequest.CO2.set();
				else if( boost::iequals(dataAddress, ADD_CURR) )
					msgRequest.Current.set();
				else if( boost::iequals(dataAddress, ADD_VOLT) )
					msgRequest.Voltage.set();
				else if( boost::iequals(dataAddress, ADD_MSG) )
					msgRequest.MessageNumber.set();
				else if (boost::regex_search(dataAddress, what, SlaveRegisterFilter) )
				{
					size_t fieldno = atoi(what.str(1).c_str());
					size_t slaveno = 0;
					if (what.length(2) != 0)
						slaveno = atoi(what.str(2).c_str());

					bool scaled = !what.str(3).empty();

					if (scaled)
					{
						std::string sParameters((PSZ)m_historicalRequest->sObject[i].aucParameters);
						GetCoeffABFromParameters(sParameters, msgRequest.sCoefA, msgRequest.sCoefB);
					}

					size_t currentField = 1;
					for (FormatList::iterator fi = m_energyFormatList.begin(); fi != m_energyFormatList.end(); ++fi)
					{
						if (fieldno < currentField + fi->length())
						{
							if (::isupper((*fi)[fieldno - currentField]) && scaled)
								msgRequest.EnergyFields[slaveno][fieldno].doubleField.set();
							else if (::tolower((*fi)[fieldno - currentField]) == 's')
								msgRequest.EnergyFields[slaveno][fieldno].shortField.set();
							else if (::tolower((*fi)[fieldno - currentField]) == 'l')
								msgRequest.EnergyFields[slaveno][fieldno].longField.set();
							else if (::tolower((*fi)[fieldno - currentField]) == 'f')
								msgRequest.EnergyFields[slaveno][fieldno].floatField.set();

							break;
						}
						currentField += fi->length();
					}

					msgRequest.ModbusSlave.set();
				}
				else if ( boost::iequals(dataAddress, ADD_LOW_TEMP) )
					msgRequest.LowTemp.set();
				else if ( boost::iequals(dataAddress, ADD_HIGH_TEMP) )
					msgRequest.HighTemp.set();
				else if ( boost::iequals(dataAddress, ADD_LOW_HUM) )
					msgRequest.LowHum.set();
				else if ( boost::iequals(dataAddress, ADD_HIGH_HUM) )
					msgRequest.HigHum.set();
				else if ( boost::iequals(dataAddress, ADD_LOW_CNT) )
					msgRequest.LowCnt.set();
				else if ( boost::iequals(dataAddress, ADD_HIGH_CNT) )
					msgRequest.HighCnt.set();
				else if ( boost::iequals(dataAddress, ADD_LOW_TEMP_THRESHOLD) )
					msgRequest.LowTempTrigger.set();
				else if ( boost::iequals(dataAddress, ADD_HIGH_TEMP_THRESHOLD) )
					msgRequest.HighTempTrigger.set();
				else if ( boost::iequals(dataAddress, ADD_LOW_HUM_THRESHOLD) )
					msgRequest.LowHumTrigger.set();
				else if ( boost::iequals(dataAddress, ADD_HIGH_HUM_THRESHOLD) )
					msgRequest.HigHumTrigger.set();
				else if ( boost::iequals(dataAddress, ADD_LOW_COUNT_THRESHOLD) )
					msgRequest.LowCntTrigger.set();
				else if ( boost::iequals(dataAddress,ADD_HIGH_COUNT_THRESHOLD) )
					msgRequest.HighCntTrigger.set();
			}
		}
	}
}

static unsigned short convert( const std::string& endianness, byte b0, byte b1 )
{
	DEVIO_SRV_OBJECT object; object.usType = DEVIO_DATA_USHORT;
	_DEVIO_HISTO_RECORD record;
	DecodeTools::decodeShortData(object, record, b0, b1, endianness);
	return record.sValue.us;
}

static unsigned long convert( const std::string& endianness, byte b0, byte b1, byte b2, byte b3 )
{
	DEVIO_SRV_OBJECT object; object.usType = DEVIO_DATA_ULONG;
	_DEVIO_HISTO_RECORD record;
	DecodeTools::decodeLongData(object, record, b0, b1, b2, b3, endianness);
	return record.sValue.ul;
}

static float convert( const std::string& endianness, byte b0, byte b1, byte b2, byte b3, bool )
{
	DEVIO_SRV_OBJECT object; object.usType = DEVIO_DATA_FLOAT;
	_DEVIO_HISTO_RECORD record;
	DecodeTools::decodeLongData(object, record, b0, b1, b2, b3, endianness);
	return record.sValue.f;
}

bool DecoderEnless::DecodeOneMessage(const std::string& type, const std::string& payload_cleartext, time_t& timestamp, CommonMsg& commonMsg)
{
	MessageData& msgData= static_cast<MessageData&>(commonMsg); 
	if (type == "uplink" && payload_cleartext.length() > 0 && timestamp)
	{
		msgData.Timestamp = timestamp ;
		msgData.HasTimestamp = true;
		//Data
		std::vector<byte> data = HexStringToBytes(payload_cleartext);
		if (data.size() > 0)
		{
			msgData.Kind = makeParameter((MessageKind)data[0], msgData.Timestamp);
			msgData.usDataNumber += 1;
		}
		if (msgData.Kind == TemperatureSensor && data.size()>= 4)
		{
			msgData.Battery = makeParameter(GetBattery(data[1]), msgData.Timestamp);
			msgData.FirmWareVersion = makeParameter(GetFirmWareVersion(data[1]), msgData.Timestamp);
			msgData.Temperature = makeParameter(GetTemperature(data[2], data[3]), msgData.Timestamp);
			msgData.usDataNumber += 3;
		}
		else if (msgData.Kind == TemperatureHumiditySensor && data.size()>= 6)
		{
			msgData.Battery = makeParameter(GetBattery(data[1]), msgData.Timestamp);
			msgData.FirmWareVersion = makeParameter(GetFirmWareVersion(data[1]), msgData.Timestamp);
			msgData.Temperature = makeParameter(GetTemperature(data[2], data[3]), msgData.Timestamp);
			msgData.Humidity = makeParameter(GetHumidity(data[4], data[5]), msgData.Timestamp);
			msgData.usDataNumber += 4;
		}
		else if (msgData.Kind == PT100TemperatureSensor && data.size()>= 4)
		{
			msgData.Battery = makeParameter(GetBattery(data[1]), msgData.Timestamp);
			msgData.FirmWareVersion = makeParameter(GetFirmWareVersion(data[1]), msgData.Timestamp);
			msgData.Temperature = makeParameter(GetTemperature(data[2], data[3]), msgData.Timestamp);
			msgData.usDataNumber += 3;
		}
		else if (msgData.Kind == PulseTransmitter && data.size()>= 11)
		{
			msgData.Battery = makeParameter(GetBattery(data[1]), msgData.Timestamp);
			msgData.FirmWareVersion = makeParameter(GetFirmWareVersion(data[1]), msgData.Timestamp);
			msgData.Counter1 = makeParameter(data[5] * 0x1000000U + data[4] * 0x10000U + data[3] * 0x100U + data[2], msgData.Timestamp);
			msgData.Counter2 = makeParameter(data[9] * 0x1000000U + data[8] * 0x10000U + data[7] * 0x100U + data[6], msgData.Timestamp);
			msgData.Counter1Direction = makeParameter(((data[10] & 0x01) == 0x01)? true:false, msgData.Timestamp);
			msgData.Counter1Tamper = makeParameter(((data[10] & 0x02) == 0x02)? true:false, msgData.Timestamp);
			msgData.Counter1Spare = makeParameter(((data[10] & 0x04) == 0x04)? true:false, msgData.Timestamp);
			msgData.Counter2Direction = makeParameter(((data[10] & 0x10) == 0x10)? true:false, msgData.Timestamp);
			msgData.Counter2Tamper = makeParameter(((data[10] & 0x20) == 0x20)? true:false, msgData.Timestamp);
			msgData.Counter2Spare = makeParameter(((data[10] & 0x40) == 0x40)? true:false, msgData.Timestamp);
			msgData.usDataNumber += 10;
		}
		else if (msgData.Kind == ContactTransmitter && data.size()>= 11)
		{
			msgData.Battery = makeParameter(GetBattery(data[1]), msgData.Timestamp);
			msgData.FirmWareVersion = makeParameter(GetFirmWareVersion(data[1]), msgData.Timestamp);
			msgData.Counter1 = makeParameter(data[5] * 0x1000000U + data[4] * 0x10000U + data[3] * 0x100U + data[2], msgData.Timestamp);
			msgData.Counter2 = makeParameter(data[9] * 0x1000000U + data[8] * 0x10000U + data[7] * 0x100U + data[6], msgData.Timestamp);
			msgData.Counter1Direction = makeParameter(((data[10] & 0x01) == 0x01)? true:false, msgData.Timestamp);
			msgData.Counter1Tamper = makeParameter(((data[10] & 0x02) == 0x02)? true:false, msgData.Timestamp);
			msgData.Counter1Spare = makeParameter(((data[10] & 0x04) == 0x04)? true:false, msgData.Timestamp);
			msgData.Counter1Contact = makeParameter(((data[10] & 0x08) == 0x08)? true:false, msgData.Timestamp);
			msgData.Counter2Direction = makeParameter(((data[10] & 0x10) == 0x10)? true:false, msgData.Timestamp);
			msgData.Counter2Tamper = makeParameter(((data[10] & 0x20) == 0x20)? true:false, msgData.Timestamp);
			msgData.Counter2Spare = makeParameter(((data[10] & 0x40) == 0x40)? true:false, msgData.Timestamp);
			msgData.Counter2Contact = makeParameter(((data[10] & 0x80) == 0x80)? true:false, msgData.Timestamp);
			msgData.usDataNumber += 12;
		}
		else if (msgData.Kind == CO2Transmitter && data.size()>= 8)
		{
			msgData.Battery = makeParameter(GetBattery(data[1]), msgData.Timestamp);
			msgData.FirmWareVersion = makeParameter(GetFirmWareVersion(data[1]), msgData.Timestamp);
			msgData.CO2 = makeParameter(GetCO2(data[2], data[3]), msgData.Timestamp);
			msgData.Temperature = makeParameter(GetTemperature(data[4], data[5]), msgData.Timestamp);
			msgData.Humidity = makeParameter(GetHumidity(data[6], data[7]), msgData.Timestamp);
			msgData.usDataNumber += 5;
		}
		else if (msgData.Kind == Current_4_20mATransmitter && data.size()>= 4)
		{
			msgData.Battery = makeParameter(GetBattery(data[1]), msgData.Timestamp);
			msgData.FirmWareVersion = makeParameter(GetFirmWareVersion(data[1]), msgData.Timestamp);
			msgData.Current = makeParameter(GetCurrent(data[2], data[3]), msgData.Timestamp);
			msgData.usDataNumber += 3;
		}
		else if (msgData.Kind == voltage_0_5VTransmitter && data.size()>= 4)
		{
			msgData.Battery = makeParameter(GetBattery(data[1]), msgData.Timestamp);
			msgData.FirmWareVersion = makeParameter(GetFirmWareVersion(data[1]), msgData.Timestamp);
			msgData.Voltage = makeParameter(GetVoltage(data[2], data[3]), msgData.Timestamp);
			msgData.usDataNumber += 3;
		}
		else if (msgData.Kind == voltage_0_10VTransmitter && data.size()>= 4)
		{
			msgData.Battery = makeParameter(GetBattery(data[1]), msgData.Timestamp);
			msgData.FirmWareVersion =  makeParameter(GetFirmWareVersion(data[1]), msgData.Timestamp);
			msgData.Voltage = makeParameter(GetVoltage(data[2], data[3]), msgData.Timestamp);
			msgData.usDataNumber += 3;
		}
		else if (msgData.Kind == TemperatureSensorAlarm && data.size()>= 6)
		{
			msgData.Battery = makeParameter(GetBattery(data[1]), msgData.Timestamp);
			msgData.FirmWareVersion =  makeParameter(GetFirmWareVersion(data[1]), msgData.Timestamp);
			msgData.AlarmType = makeParameter((MessageAlarmType)data[2], msgData.Timestamp);
			msgData.Temperature = makeParameter(GetTemperature(data[4],data[5]), msgData.Timestamp);
			if(msgData.AlarmType == LowTempAlarm)
			{
				msgData.LowTempTrigger = makeParameter(GetTemperatureTrigger(data[3]), msgData.Timestamp);
				if(msgData.Temperature < msgData.LowTempTrigger)
					msgData.LowTemp = makeParameter(true, msgData.Timestamp);
				else
					msgData.LowTemp = makeParameter(false, msgData.Timestamp);
			}
			else if(msgData.AlarmType == HighTempAlarm)
			{
				msgData.HighTempTrigger = makeParameter(GetTemperatureTrigger(data[3]), msgData.Timestamp);
				if(msgData.Temperature > msgData.LowTempTrigger)
					msgData.HighTemp = makeParameter(true, msgData.Timestamp);
				else
					msgData.HighTemp = makeParameter(false, msgData.Timestamp);
			}
				
			msgData.usDataNumber += 6;
		}
		else if (msgData.Kind == TemperatureHumiditySensorAlarm && data.size()>= 6)
		{
			msgData.Battery = makeParameter(GetBattery(data[1]), msgData.Timestamp);
			msgData.FirmWareVersion =  makeParameter(GetFirmWareVersion(data[1]), msgData.Timestamp);
			msgData.AlarmType = makeParameter((MessageAlarmType)data[2], msgData.Timestamp);
			if(msgData.AlarmType == LowTempAlarm)
			{
				msgData.Temperature = makeParameter(GetTemperature(data[4],data[5]), msgData.Timestamp);
				msgData.LowTempTrigger = makeParameter(GetTemperatureTrigger(data[3]), msgData.Timestamp);
				msgData.LowTempTrigger = makeParameter(GetTemperatureTrigger(data[3]), msgData.Timestamp);
				if(msgData.Temperature < msgData.LowTempTrigger)
					msgData.LowTemp = makeParameter(true, msgData.Timestamp);
				else
					msgData.LowTemp = makeParameter(false, msgData.Timestamp);
			}
			else if(msgData.AlarmType == HighTempAlarm)
			{
				msgData.Temperature = makeParameter(GetTemperature(data[4],data[5]), msgData.Timestamp);
				msgData.HighTempTrigger = makeParameter(GetTemperatureTrigger(data[3]), msgData.Timestamp);
				if(msgData.Temperature > msgData.LowTempTrigger)
					msgData.HighTemp = makeParameter(true, msgData.Timestamp);
				else
					msgData.HighTemp = makeParameter(false, msgData.Timestamp);
			}
			else if(msgData.AlarmType == LowHumidityAlarm)
			{
				msgData.Humidity = makeParameter(GetHumidity(data[4], data[5]), msgData.Timestamp);
				msgData.LowHumTrigger = makeParameter((float)data[3], msgData.Timestamp);
				if(msgData.Humidity < msgData.LowHumTrigger)
					msgData.LowHum = makeParameter(true, msgData.Timestamp);
				else
					msgData.LowHum = makeParameter(false, msgData.Timestamp);
			}
			else if(msgData.AlarmType == HighHumidityAlarm)
			{
				msgData.Humidity = makeParameter(GetHumidity(data[4], data[5]), msgData.Timestamp);
				msgData.HigHumTrigger = makeParameter((float)data[3], msgData.Timestamp);
				if(msgData.Humidity > msgData.LowHumTrigger)
					msgData.HigHum = makeParameter(true, msgData.Timestamp);
				else
					msgData.HigHum = makeParameter(false, msgData.Timestamp);
			}
			msgData.usDataNumber += 6;
		}
		else if (msgData.Kind == PT100TemperatureSensorAlarm && data.size()>= 6)
		{
			msgData.Battery = makeParameter(GetBattery(data[1]), msgData.Timestamp);
			msgData.FirmWareVersion =  makeParameter(GetFirmWareVersion(data[1]), msgData.Timestamp);
			msgData.AlarmType = makeParameter((MessageAlarmType)data[2], msgData.Timestamp);
			msgData.Temperature = makeParameter(GetTemperature(data[4],data[5]), msgData.Timestamp);
			if(msgData.AlarmType == LowTempAlarm)
			{
				msgData.LowTempTrigger = makeParameter(GetTemperatureTrigger(data[3]), msgData.Timestamp);
				if(msgData.Temperature < msgData.LowTempTrigger)
					msgData.LowTemp = makeParameter(true, msgData.Timestamp);
				else
					msgData.LowTemp = makeParameter(false, msgData.Timestamp);
			}
			else if(msgData.AlarmType == HighTempAlarm)
			{
				msgData.HighTempTrigger = makeParameter(GetTemperatureTrigger(data[3]), msgData.Timestamp);
				if(msgData.Temperature > msgData.LowTempTrigger)
					msgData.HighTemp = makeParameter(true, msgData.Timestamp);
				else
					msgData.HighTemp = makeParameter(false, msgData.Timestamp);
			}
				
			msgData.usDataNumber += 6;
		}
		else if (msgData.Kind == PulseTransmitterAlarm && data.size()>= 7)
		{
			msgData.Battery = makeParameter(GetBattery(data[1]), msgData.Timestamp);
			msgData.FirmWareVersion =  makeParameter(GetFirmWareVersion(data[1]), msgData.Timestamp);
			msgData.AlarmType = makeParameter((MessageAlarmType)data[2], msgData.Timestamp);
			if(msgData.AlarmType == HighPulse1Alarm)
			{
				msgData.Counter1 = makeParameter(data[6] * 0x10000U + data[5] * 0x100U + data[4] , msgData.Timestamp);
				msgData.HighCntTrigger = makeParameter((USHORT)data[3], msgData.Timestamp);
				if(msgData.Counter1 > msgData.HighCntTrigger)
					msgData.HighCnt = makeParameter(true, msgData.Timestamp);
				else
					msgData.HighCnt = makeParameter(false, msgData.Timestamp);
			}
			else if(msgData.AlarmType == LowPulse1Alarm)
			{
				msgData.Counter1 = makeParameter((unsigned int)data[4], msgData.Timestamp);
				msgData.LowCntTrigger = makeParameter((USHORT)data[3], msgData.Timestamp);
				if(msgData.Counter1 < msgData.HighCntTrigger)
					msgData.LowCnt = makeParameter(true, msgData.Timestamp);
				else
					msgData.LowCnt = makeParameter(false, msgData.Timestamp);
			}
			else if(msgData.AlarmType == LowPulse2Alarm)
			{
				msgData.Counter2 = makeParameter((unsigned int)data[4], msgData.Timestamp);
				msgData.LowCntTrigger = makeParameter((USHORT)data[3], msgData.Timestamp);
				if(msgData.Counter2 < msgData.HighCntTrigger)
					msgData.LowCnt = makeParameter(true, msgData.Timestamp);
				else
					msgData.LowCnt = makeParameter(false, msgData.Timestamp);
			}
			else if(msgData.AlarmType == HighPulse2Alarm)
			{
				msgData.Counter2 = makeParameter(data[6] * 0x10000U + data[5] * 0x100U + data[4] , msgData.Timestamp);
				msgData.HighCntTrigger = makeParameter((USHORT)data[3], msgData.Timestamp);
				if(msgData.Counter2 > msgData.HighCntTrigger)
					msgData.HighCnt = makeParameter(true, msgData.Timestamp);
				else
					msgData.HighCnt = makeParameter(false, msgData.Timestamp);
			}
			msgData.usDataNumber += 6;
		}
		else if (msgData.Kind == ContactTransmitterAlarm && data.size()>= 3)
		{
			msgData.Battery = makeParameter(GetBattery(data[1]), msgData.Timestamp);
			msgData.FirmWareVersion =  makeParameter(GetFirmWareVersion(data[1]), msgData.Timestamp);
			msgData.AlarmType = makeParameter((MessageAlarmType)data[2], msgData.Timestamp);

			msgData.usDataNumber += 3;
		}
		else if (msgData.Kind == EnergyMeterData && data.size()>= 11)
		{
			msgData.MessageNumber = makeParameter((byte) 0, msgData.Timestamp);
			msgData.FirmWareVersion = makeParameter(GetFirmWareVersion(data[1]), msgData.Timestamp);
			msgData.Counter1 = makeParameter(data[5] * 0x1000000U + data[4] * 0x10000U + data[3] * 0x100U + data[2], msgData.Timestamp);
			msgData.Counter2 = makeParameter(data[9] * 0x1000000U + data[8] * 0x10000U + data[7] * 0x100U + data[6], msgData.Timestamp);
			msgData.Counter1Contact = makeParameter(((data[10] & 0x08) == 0x08)? true:false, msgData.Timestamp);
			msgData.Counter2Contact = makeParameter(((data[10] & 0x80) == 0x80)? true:false, msgData.Timestamp);
			msgData.usDataNumber += 6;
		}
		else if (msgData.Kind >= ModbusSlaveMsg1 && msgData.Kind <= ModbusSlaveMsgA && data.size() >= 12)
		{
			// ENLESS-ENERGY(-slaves)?-endianess(-format)+
			// slaves : 

			size_t formatNo = msgData.Kind - ModbusSlaveMsg1;
			size_t firstField = 1;
			size_t i;
			for (i = 0; i < formatNo && i < m_energyFormatList.size(); ++i)
				firstField += m_energyFormatList[i].length();

			if (i == m_energyFormatList.size())
				return false; // Message non inclu dans le format;

			std::string currentFormat = m_energyFormatList[i];
			int nbFields = currentFormat.length();

			msgData.MessageNumber = makeParameter((byte)(msgData.Kind & 0x0F), msgData.Timestamp);
			int slave = msgData.ModbusSlave = makeParameter(data[1], msgData.Timestamp);
			if (msgRequest.EnergyFields.find(slave) == msgRequest.EnergyFields.end())
				slave = 0;

			size_t byteno = 2;
			for (i = firstField; i < firstField + nbFields && byteno + (::tolower(currentFormat[i - firstField]) == 's' ? 2 : 4) < data.size(); ++i)
			{
				msgData.EnergyFields[slave][i].doubleField.reset();
				msgData.EnergyFields[slave][i].shortField.reset();
				msgData.EnergyFields[slave][i].longField.reset();
				msgData.EnergyFields[slave][i].floatField.reset();
				int nbBytes = 0;
				if (::tolower(currentFormat[i - firstField]) == 's')
				{
					msgData.EnergyFields[slave][i].shortField = makeParameter(convert(m_energyEndianness, data[byteno], data[byteno + 1]), msgData.Timestamp);
					nbBytes = 2;
					msgData.usDataNumber += 1;
				}
				else if (::tolower(currentFormat[i - firstField]) == 'l')
				{
					msgData.EnergyFields[slave][i].longField = makeParameter(convert(m_energyEndianness, data[byteno], data[byteno + 1], data[byteno + 2], data[byteno + 3]), msgData.Timestamp);
					nbBytes = 4;
					msgData.usDataNumber += 1;
				}
				else if (::tolower(currentFormat[i - firstField]) == 'f')
				{
					msgData.EnergyFields[slave][i].floatField = makeParameter(convert(m_energyEndianness, data[byteno], data[byteno + 1], data[byteno + 2], data[byteno + 3], false), msgData.Timestamp);
					nbBytes = 4;
					msgData.usDataNumber += 1;
				}

				if (::isupper(currentFormat[i - firstField]))
				{
					double value = 0.0;
					if (::tolower(currentFormat[i - firstField]) == 's')
						value = msgData.EnergyFields[slave][i].shortField;
					else if (::tolower(currentFormat[i - firstField]) == 'l')
						value = msgData.EnergyFields[slave][i].longField;
					else if (::tolower(currentFormat[i - firstField]) == 'f')
						value = msgData.EnergyFields[slave][i].floatField;

					double coefA = 0;
					double coefB = 0;
					if( msgRequest.sCoefA.length() && msgRequest.sCoefB.length() 
						&& StringToValue<double>(msgRequest.sCoefA.c_str(), coefA) 
						&& StringToValue<double>(msgRequest.sCoefB.c_str(), coefB) )
					{
						msgData.EnergyFields[slave][i].doubleField = makeParameter(value*coefA + coefB, msgData.Timestamp);
						msgData.usDataNumber += 1;
					}
				}
				byteno += nbBytes;
			}
		}
	}
	return true;
}
void DecoderEnless::MessageData::setSnr(double aSNR,unsigned long aTime)
{
	this->SNR = makeParameter(aSNR, (long) aTime);
	this->usDataNumber++;
}
void DecoderEnless::MessageData::setRssi(double aRssiValue,unsigned long aTime)
{
	this->RSSI = makeParameter(aRssiValue, (long) aTime);
	this->usDataNumber++;
}
void DecoderEnless::MessageData::setDownlinkAllowed(std::string aDownlinkAllowedStr, unsigned long aTime)
{
	this->DownlinkAllowed = makeParameter((aDownlinkAllowedStr == "true") ? true : false, (long)aTime);
	this->usDataNumber++;
}
void DecoderEnless::MessageData::setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime)
{
	this->LinkQuality = makeParameter(aLnkQuality, (long) aTime);
	this->usDataNumber++;
}
void DecoderEnless::MessageData::setSeqNumber(unsigned int aSeqNumber,unsigned long aTime)
{
	this->SeqNumber = makeParameter((unsigned long) aSeqNumber, (long) aTime);
	this->usDataNumber++;
}
void DecoderEnless::MessageData::setSignalLevel(BYTE aSignalLevel,unsigned long aTime)
{
	this->SignalLevel = makeParameter(aSignalLevel, (long) aTime);
	this->usDataNumber++;
}
void DecoderEnless::MessageData::setFcnt(unsigned int aFcntValue,unsigned long aTime)
{
	this->fcnt = makeParameter(aFcntValue, (long) aTime);
	this->usDataNumber++;
}

bool DecoderEnless::DecodeMessage(const json_spirit::mArray& dataArray)
{
	for( unsigned short i = dataArray.size(); i-- > 0; )
	{
		if( dataArray[i].type() != json_spirit::obj_type )
			return false;
		json_spirit::mObject obj = dataArray[i].get_obj();
		MessageData msgData;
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

void DecoderEnless::SendUnsollData(std::string parameter)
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
	if (lastValidMsgData.DownlinkAllowed.valid())
	{
		SET_HISTORICAL_RECORD(ADD_DOWNLINK_ALLOWED, DEVIO_DATA_BOOL, DownlinkAllowed);
	}
	if( lastValidMsgData.SignalLevel.valid())
	{
		SET_HISTORICAL_RECORD(ADD_SIGNAL_LEVEL, DEVIO_DATA_BYTE, SignalLevel);
	}
	if( lastValidMsgData.fcnt.valid())
	{
		SET_HISTORICAL_RECORD(ADD_FCNT, DEVIO_DATA_UINT, fcnt);
	}
	if( lastValidMsgData.Kind.valid())
	{
		SET_HISTORICAL_RECORD(ADD_KIND, DEVIO_DATA_USHORT, Kind);
	}
	if( lastValidMsgData.AlarmType.valid())
	{
		SET_HISTORICAL_RECORD(ADD_ALARM_TYPE, DEVIO_DATA_USHORT, AlarmType);
	}
	if( lastValidMsgData.Battery.valid())
	{
		SET_HISTORICAL_RECORD(ADD_BATTERY, DEVIO_DATA_BOOL, Battery);
	}
	if( lastValidMsgData.FirmWareVersion.valid())
	{
		SET_HISTORICAL_RECORD(ADD_FIRMWARE ,DEVIO_DATA_BYTE, FirmWareVersion);
	}
	if( lastValidMsgData.Temperature.valid())
	{
		SET_HISTORICAL_RECORD_D(ADD_TEMP, Temperature);
	}
	if( lastValidMsgData.Humidity.valid())
	{
		SET_HISTORICAL_RECORD_D(ADD_HR, Humidity);
	}
	if( lastValidMsgData.Counter1.valid())
	{
		memset( &devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD) );
		std::string itemBlocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
		itemBlocAddress.copy( (PSTR) devioHistoRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_IDX1;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_UINT;
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
		devioHistoRecord.sValue.ui = lastValidMsgData.Counter1;
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.Counter1.timestamp();
		devioHistoRecord.usState = DEVIO_OK;
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );

		memset( &devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD) );
		itemBlocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
		itemBlocAddress.copy( (PSTR) devioHistoRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);
		itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_CIDX1;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_DOUBLE;
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
		std::string sCoefA;
		std::string sCoefB;
		double coefA = 0;
		double coefB = 0;
		GetCoeffABFromParameters(parameter, sCoefA, sCoefB);
		if( sCoefA.length() && sCoefB.length() 
			&& StringToValue<double>(sCoefA.c_str(), coefA) 
			&& StringToValue<double>(sCoefB.c_str(), coefB) )
		{
			devioHistoRecord.sValue.d = (double) (lastValidMsgData.Counter1*coefA + coefB);
		}
		else
		{
			devioHistoRecord.sValue.d = (double) lastValidMsgData.Counter1;
		}
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.Counter1.timestamp();
		devioHistoRecord.usState = DEVIO_OK;
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
	}
	if( lastValidMsgData.Counter2.valid())
	{
		memset( &devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD) );
		std::string itemBlocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
		itemBlocAddress.copy( (PSTR) devioHistoRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_IDX2;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_UINT;
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
		devioHistoRecord.sValue.ui = lastValidMsgData.Counter2;
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.Counter2.timestamp();
		devioHistoRecord.usState = DEVIO_OK;
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );

		memset( &devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD) );
		itemBlocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
		itemBlocAddress.copy( (PSTR) devioHistoRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);
		itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_CIDX2;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_DOUBLE;
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
		std::string sCoefA;
		std::string sCoefB;
		double coefA = 0;
		double coefB = 0;
		GetCoeffABFromParameters(parameter, sCoefA, sCoefB);
		if( sCoefA.length() && sCoefB.length() 
			&& StringToValue<double>(sCoefA.c_str(), coefA) 
			&& StringToValue<double>(sCoefB.c_str(), coefB) )
		{
			devioHistoRecord.sValue.d = (double) (lastValidMsgData.Counter2*coefA + coefB);
		}
		else
		{
			devioHistoRecord.sValue.d = (double) lastValidMsgData.Counter2;
		}
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.Counter2.timestamp();
		devioHistoRecord.usState = DEVIO_OK;
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
	}
	if( lastValidMsgData.Counter1Direction.valid())
	{
		SET_HISTORICAL_RECORD(ADD_IDX1_DIRECTION, DEVIO_DATA_BOOL, Counter1Direction);
	}
	if( lastValidMsgData.Counter2Direction.valid())
	{
		SET_HISTORICAL_RECORD(ADD_IDX2_DIRECTION, DEVIO_DATA_BOOL, Counter2Direction);
	}
	if( lastValidMsgData.Counter1Tamper.valid())
	{
		SET_HISTORICAL_RECORD(ADD_IDX1_TAMPER, DEVIO_DATA_BOOL, Counter1Tamper);
	}
	if( lastValidMsgData.Counter2Tamper.valid())
	{
		SET_HISTORICAL_RECORD(ADD_IDX2_TAMPER, DEVIO_DATA_BOOL, Counter2Tamper);
	}
	if( lastValidMsgData.Counter1Spare.valid())
	{
		SET_HISTORICAL_RECORD(ADD_IDX1_SPARE, DEVIO_DATA_BOOL, Counter1Spare);
	}
	if( lastValidMsgData.Counter2Spare.valid())
	{
		SET_HISTORICAL_RECORD(ADD_IDX2_SPARE, DEVIO_DATA_BOOL, Counter2Spare);
	}
	if( lastValidMsgData.Counter1Contact.valid())
	{
		SET_HISTORICAL_RECORD(ADD_IDX1_CONTACT, DEVIO_DATA_BOOL, Counter1Contact);
	}
	if( lastValidMsgData.Counter2Contact.valid())
	{
		SET_HISTORICAL_RECORD(ADD_IDX2_CONTACT, DEVIO_DATA_BOOL, Counter2Contact);
	}
	if( lastValidMsgData.CO2.valid())
	{
		SET_HISTORICAL_RECORD_D(ADD_CO2, CO2);
	}
	if( lastValidMsgData.Current.valid())
	{
		SET_HISTORICAL_RECORD_D(ADD_CURR, Current);
	}
	if( lastValidMsgData.Voltage.valid())
	{
		SET_HISTORICAL_RECORD_D(ADD_VOLT, Voltage);
	}	
	if( lastValidMsgData.MessageNumber.valid())
	{
		SET_HISTORICAL_RECORD(ADD_MSG,DEVIO_DATA_BYTE, MessageNumber);
	}	
	if (lastValidMsgData.ModbusSlave.valid())
	{
		bool needSlave = !m_energySlaveList.empty();
		bool ok = !needSlave;
		int slave = 0;
		if (needSlave)
		{
			slave = lastValidMsgData.ModbusSlave;
			for (SlaveList::iterator ii = m_energySlaveList.begin(); !ok && ii != m_energySlaveList.end(); ++ii)
				ok = ii->first <= lastValidMsgData.ModbusSlave && ii->second >= lastValidMsgData.ModbusSlave;
		}

		if (ok)
		{
			size_t currentField = 1;
			size_t currentFormat = 0;
			for (MessageData::EFieldMap::iterator fi = lastValidMsgData.EnergyFields[slave].begin(); fi != lastValidMsgData.EnergyFields[slave].end(); ++fi)
			{
				while (currentFormat < m_energyFormatList.size() && fi->first >= currentField + m_energyFormatList[currentFormat].length())
				{
					currentField += m_energyFormatList[currentFormat].length();
					currentFormat += 1;
				}
				if (currentFormat == m_energyFormatList.size())
					break;

				std::ostringstream oss;
				oss << deviceId << ADD_RESS_SEPARATOR << "Field" << fi->first;
				if (needSlave)
					oss << "_Slave" << lastValidMsgData.ModbusSlave;

				memset( &devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD) );
				std::string itemBlocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
				itemBlocAddress.copy( (PSTR) devioHistoRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);
				strcpy(reinterpret_cast<char*>(devioHistoRecord.aucDataAddress), oss.str().c_str());

				char ftype = m_energyFormatList[currentFormat][fi->first - currentField];
				if (::tolower(ftype) == 's')
				{
					if (!fi->second.shortField.valid())
						continue;
					devioHistoRecord.usObjectType = DEVIO_DATA_USHORT;
					devioHistoRecord.sValue.us = fi->second.shortField;
					devioHistoRecord.sTime.ulTimeT = fi->second.shortField.timestamp();
				}
				else if (::tolower(ftype) == 'l')
				{
					if (!fi->second.longField.valid())
						continue;
					devioHistoRecord.usObjectType = DEVIO_DATA_LONG;
					devioHistoRecord.sValue.ul = fi->second.longField;
					devioHistoRecord.sTime.ulTimeT = fi->second.longField.timestamp();
				}
				else if (::tolower(ftype) == 'f')
				{
					if (!fi->second.floatField.valid())
						continue;
					devioHistoRecord.usObjectType = DEVIO_DATA_FLOAT;
					devioHistoRecord.sValue.f = fi->second.floatField;
					devioHistoRecord.sTime.ulTimeT = fi->second.floatField.timestamp();
				}
				else
					break;

				devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
				devioHistoRecord.usState = DEVIO_OK;
				DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );



				if (::isupper(ftype))
				{
					oss << "_Scaled";
					memset( &devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD) );
					itemBlocAddress.copy( (PSTR) devioHistoRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);
					strcpy(reinterpret_cast<char*>(devioHistoRecord.aucDataAddress), oss.str().c_str());
					devioHistoRecord.usObjectType = DEVIO_DATA_DOUBLE;
					devioHistoRecord.sValue.d = fi->second.doubleField;
					devioHistoRecord.sTime.ulTimeT = fi->second.doubleField.timestamp();
					devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
					devioHistoRecord.usState = DEVIO_OK;
					DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
				}
			}
		}
	}
	if( lastValidMsgData.LowTemp.valid())
	{
		SET_HISTORICAL_RECORD(ADD_LOW_TEMP,DEVIO_DATA_BOOL,LowTemp);
	}
	if( lastValidMsgData.HighTemp.valid())
	{
		SET_HISTORICAL_RECORD(ADD_HIGH_TEMP,DEVIO_DATA_BOOL,HighTemp);
	}	
	if( lastValidMsgData.LowHum.valid())
	{
		SET_HISTORICAL_RECORD(ADD_LOW_HUM,DEVIO_DATA_BOOL,LowHum);
	}	
	if( lastValidMsgData.HigHum.valid())
	{
		SET_HISTORICAL_RECORD(ADD_HIGH_HUM,DEVIO_DATA_BOOL,HigHum);
	}
	if( lastValidMsgData.LowCnt.valid())
	{
		SET_HISTORICAL_RECORD(ADD_LOW_CNT,DEVIO_DATA_BOOL,LowCnt);
	}
	if( lastValidMsgData.HighCnt.valid())
	{
		SET_HISTORICAL_RECORD(ADD_HIGH_CNT,DEVIO_DATA_BOOL,HighCnt);
	}	
	if( lastValidMsgData.LowTempTrigger.valid())
	{
		SET_HISTORICAL_RECORD_F(ADD_LOW_TEMP_THRESHOLD,LowTempTrigger);
	}
	if( lastValidMsgData.HighTempTrigger.valid())
	{
		SET_HISTORICAL_RECORD_F(ADD_HIGH_TEMP_THRESHOLD,HighTempTrigger);
	}	
	if( lastValidMsgData.LowHumTrigger.valid())
	{
		SET_HISTORICAL_RECORD_F(ADD_LOW_HUM_THRESHOLD,LowHumTrigger);
	}	
	if( lastValidMsgData.HigHumTrigger.valid())
	{
		SET_HISTORICAL_RECORD_F(ADD_HIGH_HUM_THRESHOLD,HigHumTrigger);
	}
	if( lastValidMsgData.LowCntTrigger.valid())
	{
		SET_HISTORICAL_RECORD(ADD_LOW_COUNT_THRESHOLD,DEVIO_DATA_USHORT,LowCntTrigger);
	}
	if( lastValidMsgData.HighCntTrigger.valid())
	{
		SET_HISTORICAL_RECORD(ADD_HIGH_COUNT_THRESHOLD,DEVIO_DATA_USHORT,HighCntTrigger);
	}	
}

void DecoderEnless::setRecord(MessageData& msgData)
{
	_DEVIO_HISTO_RECORD sRecord;
	memset(&sRecord,0,sizeof(sRecord));
	sRecord.usState = DEVIO_OK;
	sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;			
	sRecord.sTime.ulTimeT = (ULONG)msgData.Timestamp;

	const boost::regex SlaveRegisterFilter("Field([0-9]+)(?:_Slave([0-9]+))?(_Scaled)?");
	boost::smatch what;

	for (DEVIO_OBJECT_NUMBER i = 0; i < m_historicalRequest->usNumberOfData; i++)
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

			if( boost::iequals(dataAddress, ADD_SNR) && msgData.SNR.valid() && msgRequest.SNR.valid() )
			{
				sRecord.usState = devioValue << msgData.SNR;
			}
			else if(  boost::iequals(dataAddress, ADD_LNK_QUALITY) && msgData.LinkQuality.valid() && msgRequest.LinkQuality.valid() )
			{
				sRecord.usState = devioValue << msgData.LinkQuality;
			}
			else if( boost::iequals(dataAddress, ADD_SEQUENCE_NUMBER) && msgData.SeqNumber.valid() && msgRequest.SeqNumber.valid())
			{
				sRecord.usState = devioValue <<  msgData.SeqNumber;
			}
			else if( boost::iequals(dataAddress, ADD_RSSI) && msgData.RSSI.valid() && msgRequest.RSSI.valid() )
			{
				sRecord.usState = devioValue << msgData.RSSI;
			}
			else if (boost::iequals(dataAddress, ADD_DOWNLINK_ALLOWED) && msgData.DownlinkAllowed.valid() && msgRequest.DownlinkAllowed.valid())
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
			else if( boost::iequals(dataAddress, ADD_KIND) && msgData.Kind.valid() && msgRequest.Kind.valid()  )
			{
				sRecord.usState = devioValue << msgData.Kind;
			}
			else if( boost::iequals(dataAddress, ADD_ALARM_TYPE) && msgData.AlarmType.valid() && msgRequest.AlarmType.valid()  )
			{
				sRecord.usState = devioValue << msgData.AlarmType;
			}
			else if( boost::iequals(dataAddress, ADD_BATTERY) && msgData.Battery.valid() && msgRequest.Battery.valid()  )
			{
				sRecord.usState = devioValue << msgData.Battery;
			}
			else if( boost::iequals(dataAddress, ADD_FIRMWARE) && msgData.FirmWareVersion.valid() && msgRequest.FirmWareVersion.valid()  )
			{
				sRecord.usState = devioValue << msgData.FirmWareVersion;
			}
			else if(boost::iequals(dataAddress, ADD_TEMP) &&  msgData.Temperature.valid() && msgRequest.Temperature.valid()  )
			{
				sRecord.usState = devioValue << msgData.Temperature;
			}
			else if( boost::iequals(dataAddress, ADD_HR) && msgData.Humidity.valid() && msgRequest.Humidity.valid()  )
			{
				sRecord.usState = devioValue << msgData.Humidity;
			}
			else if( boost::iequals(dataAddress, ADD_IDX1) && msgData.Counter1.valid() && msgRequest.Counter1.valid() )
			{
				sRecord.usState = devioValue << msgData.Counter1;
			}
			else if( boost::iequals(dataAddress, ADD_IDX2) && msgData.Counter2.valid() && msgRequest.Counter2.valid())
			{
				sRecord.usState = devioValue << msgData.Counter2;
			}
			else if( boost::iequals(dataAddress, ADD_CIDX1) && msgData.Counter1.valid() && msgRequest.Counter1C.valid() )
			{
				msgData.usDataNumber += 1;
				double coefA = 0;
				double coefB = 0;
				if( msgRequest.sCoefA.length() && msgRequest.sCoefB.length() 
					&& StringToValue<double>(msgRequest.sCoefA.c_str(), coefA) 
					&& StringToValue<double>(msgRequest.sCoefB.c_str(), coefB) )
				{
					msgData.Counter1C = makeParameter(msgData.Counter1*coefA + coefB, msgData.Timestamp);
					sRecord.usState = devioValue << makeParameter(msgData.Counter1*coefA + coefB, msgData.Timestamp);
				}
				else
				{
					msgData.Counter1C = makeParameter( (double)msgData.Counter1, msgData.Timestamp);
					sRecord.usState = devioValue << makeParameter( (double)msgData.Counter1, msgData.Timestamp);
				}
			}
			else if( boost::iequals(dataAddress, ADD_CIDX2) && msgData.Counter2.valid()  && msgRequest.Counter2C.valid() )
			{
				msgData.usDataNumber += 1;
				double coefA = 0;
				double coefB = 0;
				if( msgRequest.sCoefA.length() && msgRequest.sCoefB.length() 
					&& StringToValue<double>(msgRequest.sCoefA.c_str(), coefA) 
					&& StringToValue<double>(msgRequest.sCoefB.c_str(), coefB) )
				{
					msgData.Counter2C = makeParameter(msgData.Counter2*coefA + coefB, msgData.Timestamp);
					sRecord.usState = devioValue << makeParameter(msgData.Counter2*coefA + coefB, msgData.Timestamp);
				}
				else
				{
					msgData.Counter2C = makeParameter((double)msgData.Counter2, msgData.Timestamp);
					sRecord.usState = devioValue << makeParameter((double)msgData.Counter2, msgData.Timestamp);
				}
			}
			else if( boost::iequals(dataAddress, ADD_IDX1_DIRECTION) && msgData.Counter1Direction.valid() && msgRequest.Counter1Direction.valid() )
			{
				sRecord.usState = devioValue << msgData.Counter1Direction;
			}
			else if( boost::iequals(dataAddress, ADD_IDX2_DIRECTION) && msgData.Counter2Direction.valid() && msgRequest.Counter2Direction.valid()  )
			{
				sRecord.usState = devioValue << msgData.Counter2Direction;
			}
			else if( boost::iequals(dataAddress, ADD_IDX1_TAMPER) && msgData.Counter1Tamper.valid() && msgRequest.Counter1Tamper.valid() )
			{
				sRecord.usState = devioValue << msgData.Counter1Tamper;
			}
			else if(boost::iequals(dataAddress, ADD_IDX2_TAMPER) &&  msgData.Counter2Tamper.valid() && msgRequest.Counter2Tamper.valid()  )
			{
				sRecord.usState = devioValue << msgData.Counter2Tamper;
			}
			else if( boost::iequals(dataAddress, ADD_IDX1_SPARE) && msgData.Counter1Spare.valid() && msgRequest.Counter1Spare.valid() )
			{
				sRecord.usState = devioValue << msgData.Counter1Spare;
			}
			else if( boost::iequals(dataAddress, ADD_IDX2_SPARE) && msgData.Counter2Spare.valid() && msgRequest.Counter2Spare.valid()  )
			{
				sRecord.usState = devioValue << msgData.Counter2Spare;
			}
			else if( boost::iequals(dataAddress, ADD_IDX1_CONTACT) && msgData.Counter1Contact.valid() && msgRequest.Counter1Contact.valid() )
			{
				sRecord.usState = devioValue << msgData.Counter1Contact;
			}
			else if( boost::iequals(dataAddress, ADD_IDX2_CONTACT) && msgData.Counter2Contact.valid() && msgRequest.Counter2Contact.valid())
			{
				sRecord.usState = devioValue << msgData.Counter2Contact;
			}
			else if( boost::iequals(dataAddress, ADD_CO2) && msgData.CO2.valid() && msgRequest.CO2.valid() )
			{
				sRecord.usState = devioValue << msgData.CO2;
			}
			else if( boost::iequals(dataAddress, ADD_CURR) && msgData.Current.valid() && msgRequest.Current.valid())
			{
				sRecord.usState = devioValue << msgData.Current;
			}
			else if( boost::iequals(dataAddress, ADD_VOLT) && msgData.Voltage.valid() && msgRequest.Voltage.valid() )
			{
				sRecord.usState = devioValue << msgData.Voltage;
			}
			else if( boost::iequals(dataAddress, ADD_MSG) && msgData.MessageNumber.valid() && msgRequest.MessageNumber.valid() )
			{
				sRecord.usState = devioValue << msgData.MessageNumber;
			}
			else if( boost::iequals(dataAddress, ADD_LOW_TEMP) && msgData.LowTemp.valid() && msgRequest.LowTemp.valid() )
			{
				sRecord.usState = devioValue << msgData.LowTemp;
			}
			else if( boost::iequals(dataAddress, ADD_HIGH_TEMP) && msgData.HighTemp.valid() && msgRequest.HighTemp.valid() )
			{
				sRecord.usState = devioValue << msgData.HighTemp;
			}
			else if( boost::iequals(dataAddress, ADD_LOW_HUM) && msgData.LowHum.valid() && msgRequest.LowHum.valid() )
			{
				sRecord.usState = devioValue << msgData.LowHum;
			}
			else if( boost::iequals(dataAddress, ADD_HIGH_HUM) && msgData.HigHum.valid() && msgRequest.HigHum.valid() )
			{
				sRecord.usState = devioValue << msgData.HigHum;
			}
			else if( boost::iequals(dataAddress, ADD_LOW_CNT) && msgData.LowCnt.valid() && msgRequest.LowCnt.valid() )
			{
				sRecord.usState = devioValue << msgData.LowCnt;
			}
			else if( boost::iequals(dataAddress, ADD_HIGH_CNT) && msgData.HighCnt.valid() && msgRequest.HighCnt.valid() )
			{
				sRecord.usState = devioValue << msgData.HighCnt;
			}
			else if( boost::iequals(dataAddress, ADD_HIGH_TEMP_THRESHOLD) && msgData.HighTempTrigger.valid() && msgRequest.HighTempTrigger.valid() )
			{
				sRecord.usState = devioValue << msgData.HighTempTrigger;
			}
			else if( boost::iequals(dataAddress, ADD_LOW_TEMP_THRESHOLD) && msgData.LowTempTrigger.valid() && msgRequest.LowTempTrigger.valid() )
			{
				sRecord.usState = devioValue << msgData.LowTempTrigger;
			}
			else if( boost::iequals(dataAddress, ADD_HIGH_HUM_THRESHOLD) && msgData.HigHumTrigger.valid() && msgRequest.HigHumTrigger.valid() )
			{
				sRecord.usState = devioValue << msgData.HigHumTrigger;
			}
			else if( boost::iequals(dataAddress, ADD_LOW_HUM_THRESHOLD) && msgData.LowHumTrigger.valid() && msgRequest.LowHumTrigger.valid() )
			{
				sRecord.usState = devioValue << msgData.LowHumTrigger;
			}
			else if( boost::iequals(dataAddress, ADD_LOW_COUNT_THRESHOLD) && msgData.LowCntTrigger.valid() && msgRequest.LowCntTrigger.valid() )
			{
				sRecord.usState = devioValue << msgData.LowCntTrigger;
			}
			else if( boost::iequals(dataAddress, ADD_HIGH_COUNT_THRESHOLD) && msgData.HighCntTrigger.valid() && msgRequest.HighCntTrigger.valid() )
			{
				sRecord.usState = devioValue << msgData.HighCntTrigger;
			}
			else if( boost::regex_search(dataAddress, what, SlaveRegisterFilter) && msgData.ModbusSlave.valid() && msgRequest.ModbusSlave.valid() )
			{
				bool hasSlave = !what.str(2).empty();
				bool needSlave = !m_energySlaveList.empty();
				if (hasSlave != needSlave)
					continue; // Incohérence modèle et adresse

				if (hasSlave && msgRequest.ModbusSlave != atoi(what.str(2).c_str()))
					continue; // Pas le bon esclave

				int slave = 0;
				if (hasSlave)
					slave = atoi(what.str(2).c_str());
				size_t fieldno = atoi(what.str(1).c_str());
				bool scaled = !what.str(3).empty();

				size_t currentFormat = 0;
				size_t currentField = 1;
				while (currentFormat < m_energyFormatList.size() && fieldno >= m_energyFormatList[currentFormat].length() + currentField)
				{
					currentFormat += 1;
					currentField += m_energyFormatList[currentFormat].length();
				}

				if (currentFormat == m_energyFormatList.size())
					continue;

				char ftype = m_energyFormatList[currentFormat][fieldno - currentField];
				char ftypel = ::tolower(ftype);

				if (scaled && ::isupper(ftype) && msgData.EnergyFields[slave][fieldno].doubleField.valid() && msgRequest.EnergyFields[slave][fieldno].doubleField.valid())
				{
					sRecord.usState = devioValue << msgData.EnergyFields[slave][fieldno].doubleField;
				}
				else if (ftypel == 's' && msgData.EnergyFields[slave][fieldno].shortField.valid() && msgRequest.EnergyFields[slave][fieldno].shortField.valid())
				{
					sRecord.usState = devioValue << msgData.EnergyFields[slave][fieldno].shortField;
				}
				else if (ftypel == 'l' && msgData.EnergyFields[slave][fieldno].longField.valid() && msgRequest.EnergyFields[slave][fieldno].longField.valid())
				{
					sRecord.usState = devioValue << msgData.EnergyFields[slave][fieldno].longField;
				}
				else if (ftypel == 'f' && msgData.EnergyFields[slave][fieldno].floatField.valid() && msgRequest.EnergyFields[slave][fieldno].floatField.valid())
				{
					sRecord.usState = devioValue << msgData.EnergyFields[slave][fieldno].floatField;
				}
				else
					continue;
			}

			if (sRecord.usState == DEVIO_OK)
			{
				sRecord.sValue = devioValue.value();
				DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
			}
		}
	}
}

void DecoderEnless::unsolicitedSend(MessageData& msgData,bool realunsoll)
{
	PDEVIO_SRV_READ pSrvRead;
	ULONG usLen = 0;

	usLen = sizeof(DEVIO_SRV_READ) + (msgData.usDataNumber-1) * sizeof( DEVIO_SRV_OBJECT );

	pSrvRead = (PDEVIO_SRV_READ)DevIOMemAlloc(usLen);
	memset(pSrvRead,0,usLen);
			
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
			DevIOMemFree( (PCHAR)pSrvRead );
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
			DevIOMemFree( (PCHAR)pSrvRead );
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
			std::string aucAddress= deviceId + ((deviceId != "")?ADD_RESS_SEPARATOR:"");
			pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT;
			pSrvRead->sObject[usCmp].usState = DEVIO_OK;

			if( msgData.SNR.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.SNR;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.SNR.timestamp();
				aucAddress += ADD_SNR;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.SNR.reset();
			}
			else if( msgData.LinkQuality.valid() )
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
			else if( msgData.RSSI.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.RSSI;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.RSSI.timestamp();
				aucAddress += ADD_RSSI;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.RSSI.reset();
			}
			else if (msgData.DownlinkAllowed.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.DownlinkAllowed;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.DownlinkAllowed.timestamp();
				aucAddress += ADD_DOWNLINK_ALLOWED;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.DownlinkAllowed.reset();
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
			else if( msgData.Kind.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
				pSrvRead->sObject[usCmp].sValue.us = msgData.Kind;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Kind.timestamp();
				aucAddress += ADD_KIND;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Kind.reset();
			}
			else if( msgData.AlarmType.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
				pSrvRead->sObject[usCmp].sValue.us = msgData.AlarmType;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.AlarmType.timestamp();
				aucAddress += ADD_ALARM_TYPE;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.AlarmType.reset();
			}
			else if( msgData.Battery.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.Battery;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Battery.timestamp();
				aucAddress += ADD_BATTERY;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Battery.reset();
			}
			else if( msgData.FirmWareVersion.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.FirmWareVersion;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.FirmWareVersion.timestamp();
				aucAddress += ADD_FIRMWARE;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.FirmWareVersion.reset();
			}
			else if( msgData.Temperature.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.Temperature;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Temperature.timestamp();
				aucAddress += ADD_TEMP;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Temperature.reset();
			}
			else if( msgData.Humidity.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.Humidity;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Humidity.timestamp();
				aucAddress += ADD_HR;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Humidity.reset();
			}
			else if( msgData.Counter1.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_UINT;
				pSrvRead->sObject[usCmp].sValue.ui = msgData.Counter1;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Counter1.timestamp();
				aucAddress += ADD_IDX1;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Counter1.reset();
			}
			else if( msgData.Counter2.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_UINT;
				pSrvRead->sObject[usCmp].sValue.ui = msgData.Counter2;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Counter2.timestamp();
				aucAddress += ADD_IDX2;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Counter2.reset();
			}
			else if( msgData.Counter1C.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.Counter1C;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Counter1C.timestamp();
				aucAddress += ADD_CIDX1;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Counter1C.reset();
			}
			else if(msgData.Counter2C.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.Counter2C;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Counter2C.timestamp();
				aucAddress += ADD_CIDX2;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Counter2C.reset();
			}
			else if( msgData.Counter1Direction.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.Counter1Direction;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Counter1Direction.timestamp();
				aucAddress += ADD_IDX1_DIRECTION;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Counter1Direction.reset();
			}
			else if( msgData.Counter2Direction.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.Counter2Direction;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Counter2Direction.timestamp();
				aucAddress += ADD_IDX2_DIRECTION;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Counter2Direction.reset();
			}
			else if( msgData.Counter1Tamper.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.Counter1Tamper;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Counter1Tamper.timestamp();
				aucAddress += ADD_IDX1_TAMPER;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Counter1Tamper.reset();
			}
			else if( msgData.Counter2Tamper.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.Counter2Tamper;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Counter2Tamper.timestamp();
				aucAddress += ADD_IDX2_TAMPER;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Counter2Tamper.reset();
			}
			else if( msgData.Counter1Spare.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.Counter1Spare;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Counter1Spare.timestamp();
				aucAddress += ADD_IDX1_SPARE;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Counter1Spare.reset();
			}
			else if( msgData.Counter2Spare.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.Counter2Spare;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Counter2Spare.timestamp();
				aucAddress += ADD_IDX2_SPARE;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Counter2Spare.reset();
			}
			else if( msgData.Counter1Contact.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.Counter1Contact;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Counter1Contact.timestamp();
				aucAddress += ADD_IDX1_CONTACT;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Counter1Contact.reset();
			}
			else if( msgData.Counter2Contact.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.Counter2Contact;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Counter2Contact.timestamp();
				aucAddress += ADD_IDX2_CONTACT;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Counter2Contact.reset();
			}
			else if( msgData.CO2.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.CO2;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.CO2.timestamp();
				aucAddress += ADD_CO2;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.CO2.reset();
			}
			else if( msgData.Current.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.Current;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Current.timestamp();
				aucAddress += ADD_CURR;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Current.reset();
			}
			else if( msgData.Voltage.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.Voltage;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Voltage.timestamp();
				aucAddress += ADD_VOLT;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Voltage.reset();
			}
			else if( msgData.MessageNumber.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.MessageNumber;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.MessageNumber.timestamp();
				aucAddress += ADD_MSG;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.MessageNumber.reset();
			}
			else if( msgData.HighTemp.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b= msgData.HighTemp;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.HighTemp.timestamp();
				aucAddress += ADD_HIGH_TEMP;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.HighTemp.reset();
			}
			else if( msgData.LowTemp.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.LowTemp;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.LowTemp.timestamp();
				aucAddress += ADD_LOW_TEMP;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.LowTemp.reset();
			}
			else if( msgData.HigHum.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.HigHum;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.HigHum.timestamp();
				aucAddress += ADD_HIGH_HUM;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.HigHum.reset();
			}
			else if( msgData.LowHum.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.LowHum;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.LowHum.timestamp();
				aucAddress += ADD_LOW_HUM;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.LowHum.reset();
			}
			else if( msgData.HighCnt.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b= msgData.HighCnt;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.HighCnt.timestamp();
				aucAddress += ADD_HIGH_CNT;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.HighCnt.reset();
			}
			else if( msgData.LowCnt.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.LowCnt;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.LowCnt.timestamp();
				aucAddress += ADD_LOW_CNT;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.LowCnt.reset();
			}
			else if( msgData.HighTempTrigger.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_FLOAT;
				pSrvRead->sObject[usCmp].sValue.f= msgData.HighTempTrigger;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.HighTempTrigger.timestamp();
				aucAddress += ADD_HIGH_TEMP_THRESHOLD;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.HighTempTrigger.reset();
			}
			else if( msgData.LowTempTrigger.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_FLOAT;
				pSrvRead->sObject[usCmp].sValue.f = msgData.LowTempTrigger;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.LowTempTrigger.timestamp();
				aucAddress += ADD_LOW_TEMP_THRESHOLD;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.LowTempTrigger.reset();
			}
			else if( msgData.HigHumTrigger.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_FLOAT;
				pSrvRead->sObject[usCmp].sValue.f= msgData.HigHumTrigger;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.HigHumTrigger.timestamp();
				aucAddress += ADD_HIGH_HUM_THRESHOLD;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.HigHumTrigger.reset();
			}
			else if( msgData.LowHumTrigger.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_FLOAT;
				pSrvRead->sObject[usCmp].sValue.f = msgData.LowHumTrigger;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.LowHumTrigger.timestamp();
				aucAddress += ADD_LOW_HUM_THRESHOLD;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.LowHumTrigger.reset();
			}
			else if( msgData.HighCntTrigger.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
				pSrvRead->sObject[usCmp].sValue.us= msgData.HighCntTrigger;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.HighCntTrigger.timestamp();
				aucAddress += ADD_HIGH_COUNT_THRESHOLD;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.HighCntTrigger.reset();
			}
			else if( msgData.LowCntTrigger.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
				pSrvRead->sObject[usCmp].sValue.us = msgData.LowCntTrigger;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.LowCntTrigger.timestamp();
				aucAddress += ADD_LOW_COUNT_THRESHOLD;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.LowCntTrigger.reset();
			}
			else if(msgData.ModbusSlave.valid())
			{
				bool bfound = false;
				bool needSlave = !m_energySlaveList.empty();
				MessageData::EFieldSlaveMap::iterator ii = msgData.EnergyFields.begin();
				for (; ii != msgData.EnergyFields.end(); ++ii)
				{
					size_t currentField = 1;
					size_t currentFormat = 0;
					for (MessageData::EFieldMap::iterator ii2 = ii->second.begin(); ii2 != ii->second.end(); ++ii2)
					{
						while (currentFormat < m_energyFormatList.size() && ii2->first >= currentField + m_energyFormatList[currentFormat].length())
						{
							currentField += m_energyFormatList[currentFormat].length();
							currentFormat += 1;
						}
						if (currentFormat == m_energyFormatList.size())
							break;

						std::ostringstream oss;
						oss << deviceId << ADD_RESS_SEPARATOR << "Field" << ii2->first;
						if (needSlave)
							oss << "_Slave" << ii->first;

						char ftype = m_energyFormatList[currentFormat][ii2->first - currentField];
						char ftypel = tolower(ftype);
						if (ftypel == 's' && ii2->second.shortField.valid())
						{
							pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT;
							pSrvRead->sObject[usCmp].usState = DEVIO_OK;
							pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
							pSrvRead->sObject[usCmp].sValue.us = ii2->second.shortField;
							pSrvRead->sObject[usCmp].sTime.ulTimeT = ii2->second.shortField.timestamp();
							ii2->second.shortField.reset();
							strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), oss.str().c_str());
							bfound = true;
							usCmp++;
						}
						else if (ftypel == 'l' && ii2->second.longField.valid())
						{
							pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT;
							pSrvRead->sObject[usCmp].usState = DEVIO_OK;
							pSrvRead->sObject[usCmp].usType = DEVIO_DATA_ULONG;
							pSrvRead->sObject[usCmp].sValue.ul = ii2->second.longField;
							pSrvRead->sObject[usCmp].sTime.ulTimeT = ii2->second.longField.timestamp();
							ii2->second.longField.reset();
							strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), oss.str().c_str());
							bfound = true;
							usCmp++;
						}
						else if (ftypel == 'f' && ii2->second.floatField.valid())
						{
							pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT;
							pSrvRead->sObject[usCmp].usState = DEVIO_OK;
							pSrvRead->sObject[usCmp].usType = DEVIO_DATA_FLOAT;
							pSrvRead->sObject[usCmp].sValue.f = ii2->second.floatField;
							pSrvRead->sObject[usCmp].sTime.ulTimeT = ii2->second.floatField.timestamp();
							ii2->second.floatField.reset();
							strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), oss.str().c_str());
							bfound = true;
							usCmp++;
						}
						if (::isupper(ftype) && ii2->second.doubleField.valid())
						{
							oss << "_Scaled";
							pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT;
							pSrvRead->sObject[usCmp].usState = DEVIO_OK;
							pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
							pSrvRead->sObject[usCmp].sValue.d = ii2->second.doubleField;
							pSrvRead->sObject[usCmp].sTime.ulTimeT = ii2->second.doubleField.timestamp();
							ii2->second.doubleField.reset();
							strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), oss.str().c_str());
							bfound = true;
							usCmp++;
						}
					}

					if (!needSlave)
						break;
				}

				if(bfound)
					usCmp--;
				msgData.ModbusSlave.reset();
			}
		}

		DevIOReqSendL( (char*)m_serverName.c_str(),
				DEVIO_RID_UNSOLLICITED_READ,
				pSrvRead,
				usLen,
				DEVIO_PRIORITY_MIDLE_HIGHT);

		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead);
	}
	DevIOMemFree( (PCHAR)pSrvRead );
}
bool DecoderEnless::GetBattery(byte first)
{
	return((first & 0x01) == 0x01); 
}
byte DecoderEnless::GetFirmWareVersion(byte first)
{
	return(	first >> 4	);
}
double DecoderEnless::GetHumidity(byte low, byte High)
{
	return(	(double (High * 0x100U + low))/10	);
}
double DecoderEnless::GetTemperature(byte low, byte High)
{
	if((High & 0x80)== 0x80)
		return(	-((double (65536-(High * 0x100U + low)))/10)	);
	else
		return(	(double (High * 0x100U + low))/10	);
}
float DecoderEnless::GetTemperatureTrigger(byte low)
{
	if((low & 0x80)== 0x80)
		return(	-(float (low & 0x7F)));
	else
		return(	float (low));
}
double DecoderEnless::GetCO2(byte low, byte High)
{
	return(	double (High * 0x100U + low)	);
}
double DecoderEnless::GetCurrent(byte low, byte High)
{
	return(	(double (High * 0x100U + low))/100	);
}
double DecoderEnless::GetVoltage(byte low, byte High)
{
	return(	(double (High * 0x100U + low))/100	);
}

void DecoderEnless::GetCoeffABFromParameters(const std::string &parameters, std::string &coeffA, std::string &coeffB)
{
	coeffA = "";
	coeffB = "";

	std::string A("-coeffA ");
	std::string B("-coeffB ");
	size_t foundA = parameters.find(A);
	size_t foundB = parameters.find(B);

	if( foundA != std::string::npos && foundB != std::string::npos )
	{
		if( foundA + A.length() < foundB )
		{
			coeffA = parameters.substr(foundA + A.length(), foundB - A.length());
			coeffB = parameters.substr(foundB + B.length());
		}
		else if( foundB + coeffB.length() < foundA )
		{
			coeffA = parameters.substr(foundA + A.length());
			coeffB = parameters.substr(foundB + B.length(), foundA - B.length());
		}
		//Remplacer les "," par des "."
		std::replace( coeffA.begin(), coeffA.end(), ',', '.');
		std::replace( coeffB.begin(), coeffB.end(), ',', '.');
		//Supprimer les espaces en trop
		boost::algorithm::trim(coeffA);
		boost::algorithm::trim(coeffB);
	}
}

bool DecoderEnless::decodeModelEnlessEnergy(const std::string& model, SlaveList& slaveList, FormatList& formatList, std::string& endianness)
{
	boost::regex reModel(MODEL_ENLESS_ENERGY 
					"(?:-((?:(?:[0-9]+)|(?:[0-9]+):(?:[0-9]+))(?:,(?:(?:[0-9]+)|(?:[0-9]+):(?:[0-9]+)))*))?" // Slaves
					"(?:-(LE|MLE|MBE|BE))"	// Endianness
					"((?:-(?:[sSlLfF]+))+)"	// Msg format
					);
	boost::smatch result;
	if (!boost::regex_match(model, result, reModel))
		return false;

	std::string slaves = result.str(1),
				msg_format = result.str(3).substr(1);
	endianness = result.str(2);

	while (!slaves.empty())
	{
		std::string segment;
		size_t p = slaves.find(',');
		if (p == std::string::npos)
		{
			segment = slaves;
			slaves = "";
		}
		else
		{
			segment = slaves.substr(0, p);
			slaves.erase(0, p + 1);
		}

		if ((p = segment.find(':')) == std::string::npos)
		{
			byte f = atoi(segment.c_str());
			slaveList.push_back(std::make_pair(f, f));
		}
		else
		{
			byte f = atoi(segment.substr(0, p).c_str());
			byte s = atoi(segment.substr(p + 1).c_str());
			slaveList.push_back(std::make_pair(f, s));
		}
	}

	while (!msg_format.empty())
	{
		std::string segment;
		size_t p = msg_format.find('-');
		if (p == std::string::npos)
		{
			segment = msg_format;
			msg_format = "";
		}
		else
		{
			segment = msg_format.substr(0, p);
			msg_format.erase(0, p + 1);
		}
		formatList.push_back(segment);
	}

	return true;
}

void DecoderEnless::DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink,std::string Model,bool isPayLoad,std::string deviceID,bool OneDevice,std::string coeff,std::set<byte> Slaves)
{

	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_KIND,				DEVIO_DATA_USHORT,isFr? "TypeMessage":"MessageKind","",Model,deviceID, "","",OneDevice);

	if((Model == MODEL_ENLESS_TEMP_HUM)||(Model == MODEL_ENLESS_TEMP_HUM_HP)||(Model == MODEL_ENLESS_TEMP_HUM_V2))
	{
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_BATTERY,			DEVIO_DATA_BOOL,isFr? "Batterie":"Battery","",Model,deviceID, "","0=faible 1=OK",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_FIRMWARE,		DEVIO_DATA_BYTE,"Version","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TEMP,			DEVIO_DATA_DOUBLE,"Temperature","",Model,deviceID, "","Temperature",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HR,				DEVIO_DATA_DOUBLE,isFr? "Humidite":"Humidity","",Model,deviceID, "","Humidite",OneDevice);

		if(Model == MODEL_ENLESS_TEMP_HUM_V2)
		{
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_LOW_TEMP,			DEVIO_DATA_BOOL,isFr? "TemperatureBasse":"LowTemperature","",Model,deviceID, "","Temperature",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HIGH_TEMP,			DEVIO_DATA_BOOL,isFr? "TemperatureHaute":"HighTemperature","",Model,deviceID, "","Temperature",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_LOW_HUM,				DEVIO_DATA_BOOL,isFr? "HumiditeBasse":"LowHumidity","",Model,deviceID, "","Humidite",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HIGH_HUM,			DEVIO_DATA_BOOL,isFr? "HumiditeHaute":"HighHumidity","",Model,deviceID, "","Humidite",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_LOW_TEMP_THRESHOLD,	DEVIO_DATA_FLOAT, isFr ?"SEUIL_TEMP_BASSE":"LOW_TEMP_THRESHOLD","",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HIGH_TEMP_THRESHOLD,	DEVIO_DATA_FLOAT, isFr ?"SEUIL_TEMP_HAUTE":"HIGH_TEMP_THRESHOLD","",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_LOW_HUM_THRESHOLD,	DEVIO_DATA_FLOAT, isFr ?"SEUIL_HUM_BASSE":"LOW_HUM_THRESHOLD","",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HIGH_HUM_THRESHOLD,	DEVIO_DATA_FLOAT, isFr ?"SEUIL_HUM_HAUTE":"HIGH_HUM_THRESHOLD","",Model,deviceID, "","",OneDevice);
		}
	}
	else if((Model == MODEL_ENLESS_TEMP)||(Model == MODEL_ENLESS_TEMP_HP)||(Model == MODEL_ENLESS_TEMP_V2)||(Model == MODEL_ENLESS_TEMP_PT100)||(Model == MODEL_ENLESS_TEMP_PT100_HP)||(Model == MODEL_ENLESS_TEMP_PT100_V2))
	{
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_BATTERY,			DEVIO_DATA_BOOL,isFr? "Batterie":"Battery","",Model,deviceID, "","0=faible 1=OK",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_FIRMWARE,		DEVIO_DATA_BYTE,"Version","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TEMP,			DEVIO_DATA_DOUBLE,"Temperature","",Model,deviceID, "","Temperature",OneDevice);

		if((Model == MODEL_ENLESS_TEMP_V2)||(Model == MODEL_ENLESS_TEMP_PT100_V2))
		{
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_LOW_TEMP,			DEVIO_DATA_BOOL,isFr? "TemperatureBasse":"LowTemperature","",Model,deviceID, "","Temperature",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HIGH_TEMP,			DEVIO_DATA_BOOL,isFr? "TemperatureHaute":"HighTemperature","",Model,deviceID, "","Temperature",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_LOW_TEMP_THRESHOLD,	DEVIO_DATA_FLOAT, isFr ?"SEUIL_TEMP_BASSE":"LOWER_TEMP_THRESHOLD","",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HIGH_TEMP_THRESHOLD,	DEVIO_DATA_FLOAT, isFr ?"SEUIL_TEMP_HAUTE":"HIGH_TEMP_THRESHOLD","",Model,deviceID, "","",OneDevice);
		}
	}
	else if((Model == MODEL_ENLESS_PULSE)||(Model == MODEL_ENLESS_PULSE_HP)||
			(Model == MODEL_ENLESS_PULSE_V2)||(Model == MODEL_ENLESS_PULSE_BIS)||(Model == MODEL_ENLESS_PULSE_BIS_HP)||
			(Model == MODEL_ENLESS_CONTACT) ||(Model == MODEL_ENLESS_CONTACT_V2))
	{
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_BATTERY,			DEVIO_DATA_BOOL,isFr? "Batterie":"Battery","",Model,deviceID, "","0=faible 1=OK",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_FIRMWARE,		DEVIO_DATA_BYTE,"Version","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_IDX1,			DEVIO_DATA_UINT,"Index1","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_IDX2,			DEVIO_DATA_UINT,"Index2","",Model,deviceID, "","",OneDevice);
		if(m_interface=="sigfox")
		{
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CIDX1,		DEVIO_DATA_DOUBLE,"Index1Calcul","",Model,deviceID, coeff, "", OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CIDX2,		DEVIO_DATA_DOUBLE,"Index2Calcul","",Model,deviceID, coeff, "", OneDevice);
		}
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_IDX1_DIRECTION,	DEVIO_DATA_BOOL,"Index1Direction","",Model,deviceID, "","0=bas 1=Haut",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_IDX2_DIRECTION,	DEVIO_DATA_BOOL,"Index2Direction","",Model,deviceID, "","0=bas 1=Haut",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_IDX1_TAMPER,		DEVIO_DATA_BOOL,"Index1Tamper","",Model,deviceID, "","0=bas 1=Haut",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_IDX2_TAMPER,		DEVIO_DATA_BOOL,"Index2Tamper","",Model,deviceID, "","0=bas 1=Haut",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_IDX1_SPARE,		DEVIO_DATA_BOOL,"Index1Spare","",Model,deviceID, "","0=bas 1=Haut",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_IDX2_SPARE,		DEVIO_DATA_BOOL,"Index2Spare","",Model,deviceID, "","0=bas 1=Haut",OneDevice);

		if((Model == MODEL_ENLESS_CONTACT) || (Model == MODEL_ENLESS_CONTACT_V2))
		{
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_IDX1_CONTACT,DEVIO_DATA_BOOL,"Index1Contact","",Model,deviceID, "","0=Fermer 1=Ouvert",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_IDX2_CONTACT,DEVIO_DATA_BOOL,"Index2Contact","",Model,deviceID, "","0=Fermer 1=Ouvert",OneDevice);
		}
		else if(Model == MODEL_ENLESS_PULSE_V2)
		{
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_LOW_CNT,					DEVIO_DATA_BOOL,"LowCnt","",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HIGH_CNT,				DEVIO_DATA_BOOL,"HighCnt","",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_LOW_COUNT_THRESHOLD,		DEVIO_DATA_USHORT, isFr ?"SEUIL_PULSE_BASSE":"LOWER_PULSE_THRESHOLD","",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HIGH_COUNT_THRESHOLD,	DEVIO_DATA_USHORT, isFr ?"SEUIL_PULSE_HAUTE":"HIGH_PULSE_THRESHOLD","",Model,deviceID, "","",OneDevice);
		}
	}
	else if(Model == MODEL_ENLESS_CO2)
	{
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_BATTERY,			DEVIO_DATA_BOOL,isFr? "Batterie":"Battery","",Model,deviceID, "","0=faible 1=OK",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_FIRMWARE,		DEVIO_DATA_BYTE,"Version","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CO2,				DEVIO_DATA_DOUBLE,"Co2","",Model,deviceID, "","ppm",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TEMP,			DEVIO_DATA_DOUBLE,"Temperature","",Model,deviceID, "","Temperature",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HR,				DEVIO_DATA_DOUBLE,isFr? "Humidite":"Humidity","",Model,deviceID, "","Humidite",OneDevice);
	}
	else if(Model == MODEL_ENLESS_4_20_MA)
	{
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_BATTERY,			DEVIO_DATA_BOOL,isFr? "Batterie":"Battery","",Model,deviceID, "","0=faible 1=OK",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_FIRMWARE,		DEVIO_DATA_BYTE,"Version","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CURR,			DEVIO_DATA_DOUBLE,isFr? "Courant":"Current","",Model,deviceID, "","0mA",OneDevice);
	}
	else if (Model == MODEL_ENLESS_0_5_V || Model == MODEL_ENLESS_0_10_V)
	{
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_BATTERY,			DEVIO_DATA_BOOL,isFr? "Batterie":"Battery","",Model,deviceID, "","0=faible 1=OK",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_FIRMWARE,		DEVIO_DATA_BYTE,"Version","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_VOLT,			DEVIO_DATA_DOUBLE,isFr?"Tension":"Voltage","",Model,deviceID, "","Volt",OneDevice);
	}
	else if (Model.find(MODEL_ENLESS_ENERGY)==0)
	{
		SlaveList::iterator sli = m_energySlaveList.begin();
		bool simplified = sli == m_energySlaveList.end();
		SlaveList::value_type currentSlaves = std::make_pair(1,1);
		do {
			if (!simplified)
				currentSlaves = *sli;

			for (int si = currentSlaves.first; si <= currentSlaves.second; ++si)
			{
				int fieldno = 1;
				for (FormatList::iterator fli = m_energyFormatList.begin(); fli != m_energyFormatList.end(); ++fli)
				{
					std::string format = *fli;
					for (size_t fi = 0; fi < format.size(); ++fi)
					{
						e_DEVIO_Objects type = DEVIO_DATA_FLOAT;
						char ftype = tolower(format[fi]);
						if (ftype == 's')
							type = DEVIO_DATA_USHORT;
						else if (ftype == 'l')
							type = DEVIO_DATA_UINT;
						std::ostringstream ossName, ossAddress;
						ossName << "Champ" << fieldno;
						if (!simplified)
							ossName << "_Esclave" << si;
						ossAddress << "Field" << fieldno;
						if (!simplified)
							ossAddress << "_Slave" << si;

						DecodeTools::insertBlocData(m_interface, bloc, histo, ossAddress.str(), type, 
													isFr ? ossName.str() : ossAddress.str(),
													isFr ? ossName.str() : ossAddress.str(),
													Model, deviceID, "", "", OneDevice);

						if (/*m_interface=="sigfox" && */ isupper(format[fi]))
						{
							ossName << "_Calcul";
							ossAddress << "_Scaled";
							DecodeTools::insertBlocData(m_interface, bloc, histo, ossAddress.str(), type, 
														isFr ? ossName.str() : ossAddress.str(),
														isFr ? ossName.str() : ossAddress.str(),
														Model, deviceID, coeff, "", OneDevice);
						}

						fieldno += 1;
					}
				}
			}

			if (simplified)
				break;
		} while (++sli != m_energySlaveList.end());







		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_MSG,				DEVIO_DATA_BYTE,"Message","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_FIRMWARE,		DEVIO_DATA_BYTE,"Version","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_IDX1,			DEVIO_DATA_UINT,"Index1","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_IDX2,			DEVIO_DATA_UINT,"Index2","",Model,deviceID, "","",OneDevice);
		//if(m_interface=="sigfox")
		//{
		//	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CIDX1,		DEVIO_DATA_DOUBLE,"Index1Calcul","",Model,deviceID, coeff, "", OneDevice);
		//	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CIDX2,		DEVIO_DATA_DOUBLE,"Index2Calcul","",Model,deviceID, coeff, "", OneDevice);
		//}
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_IDX1_CONTACT,	DEVIO_DATA_BOOL,"Index1Contact","",Model,deviceID, "","0=Fermer 1=Ouvert",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_IDX2_CONTACT,	DEVIO_DATA_BOOL,"Index2Contact","",Model,deviceID, "","0=Fermer 1=Ouvert",OneDevice);

		//for(std::set<byte>::iterator it = Slaves.begin(); it != Slaves.end();it++)
		//{
		//	int slave = (int) *it;
		//	for(int i = 1; i <=5 ;i++)
		//	{
		//		std::stringstream ssAd;
		//		std::stringstream ssName;
		//		ssAd << ADD_SLAVE << ADD_RESS_SEPARATOR << slave << ADD_RESS_SEPARATOR << ADD_REGISTER << ADD_RESS_SEPARATOR << i;
		//		ssName << "Esclave" << slave << "Registre" << i;
		//		DecodeTools::insertBlocData(m_interface,bloc,histo,ssAd.str(),	DEVIO_DATA_USHORT,ssName.str(),"",Model,deviceID, "","",OneDevice);
		//	}
		//}
	}
}
}}