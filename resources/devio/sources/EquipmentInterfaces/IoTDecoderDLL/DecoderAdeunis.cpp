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

#include "DecoderAdeunis.h"
#include "ADEUNIS.h"
#include "ENLESS.h"
#include <DevIOKitValue.h>
#include <DevIoKitMemory.h>

#include <boost/assign.hpp>

namespace DevIO { namespace IoT {

#define COPY_FIELD(f) do { if( msgData.f.validAndNewerThan(f) ) { if( !f.valid()) usDataNumber += 1; f = msgData.f ; } } while(0)

void DecoderAdeunis::MessageData::operator=(const MessageData& msgData)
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
	COPY_FIELD(Kind);
	COPY_FIELD(HWError);
	COPY_FIELD(FrameTimestamp);
	COPY_FIELD(Config);
	COPY_FIELD(OperatingMode);
	COPY_FIELD(FrameCounter);
	COPY_FIELD(PeriodFrameLife);

	// Common Data MODEL_ADEUNIS_DRY_CONTACTS_V2 & MODEL_ADEUNIS_COMFORT_V2 & MODEL_ADEUNIS_TEMP_V4
	COPY_FIELD(DownPeriod);
	COPY_FIELD(AppVersionMaj);
	COPY_FIELD(AppVersionMin);
	COPY_FIELD(AppVersionPatch);
	COPY_FIELD(RtuVersionMaj);
	COPY_FIELD(RtuVersionMin);
	COPY_FIELD(RtuVersionPatch);
	COPY_FIELD(AlertCode);

	// Common Data  ADEUNIS_TEMP & ADEUNIS_DRY_CONTACTS & ADEUNIS_COMFORT & ADEUNIS_MODBUS
	COPY_FIELD(Battery);

	// Common Data  ADEUNIS_TEMP & ADEUNIS_DRY_CONTACTS & ADEUNIS_ANALOG & ADEUNIS_MOTION
	COPY_FIELD(PeriodSensorData);
	COPY_FIELD(RepNbr);

	// Common Data  ADEUNIS_TEMP & ADEUNIS_TIC & ADEUNIS_COMFORT
	COPY_FIELD(AcquisitionPeriod);

	// ADEUNIS_TEMP
	COPY_FIELD(IntTemp);
	COPY_FIELD(ExtTemp);
	COPY_FIELD(LowIntTemp);
	COPY_FIELD(HighIntTemp);
	COPY_FIELD(LowExtTemp);
	COPY_FIELD(HighExtTemp);
	COPY_FIELD(LowThresholdIntCapteur);
	COPY_FIELD(HighThresholdIntCapteur);
	COPY_FIELD(LowThresholdExtCapteur);
	COPY_FIELD(HighThresholdExtCapteur);
	COPY_FIELD(HysteresisLowIntSensor);
	COPY_FIELD(HysteresisHighIntSensor);
	COPY_FIELD(HysteresisLowExtSensor);
	COPY_FIELD(HysteresisHighExtSensor);
	COPY_FIELD(SSamplingFactor);
	COPY_FIELD(ExtSensorId);
	COPY_FIELD(IntSensorId);

	// TEMP V3
	COPY_FIELD(TwoChannels);
	COPY_FIELD(AlarmLowIntTemp);
	COPY_FIELD(AlarmHighIntTemp);
	COPY_FIELD(AlarmIntTemp);
	COPY_FIELD(AlarmLowExtTemp);
	COPY_FIELD(AlarmHighExtTemp);
	COPY_FIELD(AlarmExtTemp);
	COPY_FIELD(RedundantData);
	PeriodicDataInt.resize(msgData.PeriodicDataInt.size());
	bool periodicDone = false;
	for (size_t i = 0; i < msgData.PeriodicDataInt.size(); ++i)
	{
		if( msgData.PeriodicDataInt[i].first.validAndNewerThan(PeriodicDataInt[i].first) )
		{
			if( !periodicDone && !PeriodicDataInt[i].first.valid())
			{
				usDataNumber += 1;
				periodicDone = true;
			}
			PeriodicDataInt[i] = msgData.PeriodicDataInt[i];
		}
	}
	PeriodicDataExt.resize(msgData.PeriodicDataExt.size());
	periodicDone = false;
	for (size_t i = 0; i < msgData.PeriodicDataExt.size(); ++i)
	{
		if( msgData.PeriodicDataExt[i].first.validAndNewerThan(PeriodicDataExt[i].first) )
		{
			if( !periodicDone && !PeriodicDataExt[i].first.valid())
			{
				usDataNumber += 1;
				periodicDone = true;
			}
			PeriodicDataExt[i] = msgData.PeriodicDataExt[i];
		}
	}

	// ADEUNIS_DELTA_P Data
	COPY_FIELD(ScansNbr0_0);	// registre 322
	COPY_FIELD(AcquisitionPeriod0_10);	// registre 323
	COPY_FIELD(BackupNbr0_10);	// registre 324
	PeriodicDataDeltaP.resize(msgData.PeriodicDataDeltaP.size());
	periodicDone = false;
	for (size_t i = 0; i < msgData.PeriodicDataDeltaP.size(); ++i)
	{
		if( msgData.PeriodicDataDeltaP[i].first.validAndNewerThan(PeriodicDataDeltaP[i].first) )
		{
			if( !periodicDone && !PeriodicDataDeltaP[i].first.valid())
			{
				usDataNumber += 1;
				periodicDone = true;
			}
			PeriodicDataDeltaP[i] = msgData.PeriodicDataDeltaP[i];
		}
	}
	PeriodicData0_10.resize(msgData.PeriodicData0_10.size());
	periodicDone = false;
	for (size_t i = 0; i < msgData.PeriodicData0_10.size(); ++i)
	{
		if( msgData.PeriodicData0_10[i].first.validAndNewerThan(PeriodicData0_10[i].first) )
		{
			if( !periodicDone && !PeriodicData0_10[i].first.valid())
			{
				usDataNumber += 1;
				periodicDone = true;
			}
			PeriodicData0_10[i] = msgData.PeriodicData0_10[i];
		}
	}
	COPY_FIELD(AlarmHighDeltaP);
	COPY_FIELD(AlarmDeltaP);
	COPY_FIELD(AlarmHigh0_10);
	COPY_FIELD(Alarm0_10);

	// Adeunis Pulse
	COPY_FIELD(ProductMode); // s306
	COPY_FIELD(DebouncePeriod); // s322
	COPY_FIELD(FlowPeriod); // s325
	COPY_FIELD(OverflowThresholdA); // s326 
	COPY_FIELD(OverflowThresholdB); // s327
	COPY_FIELD(LeakThresholdA); // s328
	COPY_FIELD(LeakThresholdB); // s329
	COPY_FIELD(RegularFlowNbrA); // s330
	COPY_FIELD(RegularFlowNbrB); // s331
	COPY_FIELD(FraudScanPeriod1); // s332
	COPY_FIELD(FraudScanAlarmNbr1); // s333
	COPY_FIELD(FraudScanPeriod2); // s334
	COPY_FIELD(FraudScanAlarmNbr2); // s335
	COPY_FIELD(RedundantDataPulse); // s340
	COPY_FIELD(AlarmOverflowA);
	COPY_FIELD(AlarmOverflowB);
	COPY_FIELD(AlarmFraudA);
	COPY_FIELD(AlarmFraudB);
	COPY_FIELD(AlarmLeakA);
	COPY_FIELD(AlarmLeakB);
	COPY_FIELD(MaxFlowA);
	COPY_FIELD(MaxFlowB);
	COPY_FIELD(MinFlowA);
	COPY_FIELD(MinFlowB);
	COPY_FIELD(AlarmFlowA);
	COPY_FIELD(AlarmFlowB);
	PeriodicDataCounterA.resize(msgData.PeriodicDataCounterA.size());
	periodicDone = false;
	for (size_t i = 0; i < msgData.PeriodicDataCounterA.size(); ++i)
	{
		if( msgData.PeriodicDataCounterA[i].first.validAndNewerThan(PeriodicDataCounterA[i].first) )
		{
			if( !periodicDone && !PeriodicDataCounterA[i].first.valid())
			{
				usDataNumber += 1;
				periodicDone = true;
			}
			PeriodicDataCounterA[i] = msgData.PeriodicDataCounterA[i];
		}
	}
	PeriodicDataCounterB.resize(msgData.PeriodicDataCounterB.size());
	periodicDone = false;
	for (size_t i = 0; i < msgData.PeriodicDataCounterB.size(); ++i)
	{
		if( msgData.PeriodicDataCounterB[i].first.validAndNewerThan(PeriodicDataCounterB[i].first) )
		{
			if( !periodicDone && !PeriodicDataCounterB[i].first.valid())
			{
				usDataNumber += 1;
				periodicDone = true;
			}
			PeriodicDataCounterB[i] = msgData.PeriodicDataCounterB[i];
		}
	}

	// Common Data DRY_CONTACTS & ADEUNIS_COMFORT & ADEUNIS_MOTION
	COPY_FIELD(CurrentStateTOR1);
	COPY_FIELD(CurrentStateTOR2);
	COPY_FIELD(PreviousStateTOR1);
	COPY_FIELD(PreviousStateTOR2);

	// ADEUNIS_DRY_CONTACTS
	COPY_FIELD(TypeTOR1);
	COPY_FIELD(TypeTOR2);
	COPY_FIELD(TypeTOR3);
	COPY_FIELD(TypeTOR4);
	COPY_FIELD(CustodyPeriodTOR1);
	COPY_FIELD(CustodyPeriodTOR2);
	COPY_FIELD(CustodyPeriodTOR3);
	COPY_FIELD(CustodyPeriodTOR4);
	COPY_FIELD(CurrentStateTOR3);
	COPY_FIELD(CurrentStateTOR4);
	COPY_FIELD(PreviousStateTOR3);
	COPY_FIELD(PreviousStateTOR4);
	COPY_FIELD(InfosTOR1);
	COPY_FIELD(InfosTOR2);
	COPY_FIELD(InfosTOR3);
	COPY_FIELD(InfosTOR4);
	COPY_FIELD(CmdOutput);

	// Common Data ADEUNIS_TIC & ADEUNIS_COMFORT & ADEUNIS_MODBUS
	COPY_FIELD(ErrConfig);
	COPY_FIELD(Mode);
	COPY_FIELD(ADR);
	COPY_FIELD(IssuePeriod);

	// ADEUNIS_TIC Data
	COPY_FIELD(ErrTic);
	COPY_FIELD(AlarmSending);
	COPY_FIELD(AlarmLabel);
	COPY_FIELD(AlarmValue);

	// ADEUNIS_COMFORT Data
	COPY_FIELD(Temperature);
	COPY_FIELD(Humidity);
	COPY_FIELD(TemperatureAlarm);
	COPY_FIELD(HumidityAlarm);
	COPY_FIELD(GlobalCounterTOR1);
	COPY_FIELD(GlobalCounterTOR2);
	COPY_FIELD(InstantCounterTOR1);
	COPY_FIELD(InstantCounterTOR2);
	COPY_FIELD(BackupPeriod);
	COPY_FIELD(BackupNbr);
	COPY_FIELD(ScansNbr);

	// ADEUNIS_MODBUS Data
	COPY_FIELD(ErrRead);
	COPY_FIELD(ExtSupplyTime);
	COPY_FIELD(BusType);
	COPY_FIELD(StopBits);
	COPY_FIELD(Parity);
	COPY_FIELD(BaudRate);
	COPY_FIELD(DownFrameCode);
	COPY_FIELD(RequestStatus);

	// ADEUNIS_ANALOG Data
	COPY_FIELD(ConfSensorA);
	COPY_FIELD(ConfSensorB);
	COPY_FIELD(WaitingPeriodA);
	COPY_FIELD(WaitingPeriodB);
	COPY_FIELD(AlarmTORA);
	COPY_FIELD(AlarmTORB);
	COPY_FIELD(AlarmThresholdA);
	COPY_FIELD(AlarmThresholdB);
	COPY_FIELD(HighThresholdA);
	COPY_FIELD(HighThresholdB);
	COPY_FIELD(LowThresholdA);
	COPY_FIELD(LowThresholdB);
	COPY_FIELD(HighHysteresisA);
	COPY_FIELD(HighHysteresisB);
	COPY_FIELD(LowHysteresisA);
	COPY_FIELD(LowHysteresisB);
	COPY_FIELD(ValueSensorA);
	COPY_FIELD(ValueSensorB);

	// ADEUNIS_MOTION Data
	COPY_FIELD(AppFlag1);
	COPY_FIELD(InhibitionTime);
	COPY_FIELD(DebounceDurationIn1);
	COPY_FIELD(EventTypeIn1);
	COPY_FIELD(DebounceDurationIn2);
	COPY_FIELD(EventTypeIn2);
	COPY_FIELD(ThresholdIn1);
	COPY_FIELD(ThresholdIn2);
	COPY_FIELD(PresenceState);
	COPY_FIELD(AlarmDetectedPresence);
	COPY_FIELD(AlarmHighLuminosity);
	COPY_FIELD(AlarmPresence);
	COPY_FIELD(AlarmLuminosity);

	PeriodicDataPresence.resize(msgData.PeriodicDataPresence.size());
	periodicDone = false;
	for (size_t i = 0; i < msgData.PeriodicDataPresence.size(); ++i)
	{
		if( msgData.PeriodicDataPresence[i].first.validAndNewerThan(PeriodicDataPresence[i].first) )
		{
			if( !periodicDone && !PeriodicDataPresence[i].first.valid())
			{
				usDataNumber += 1;
				periodicDone = true;
			}
			PeriodicDataPresence[i] = msgData.PeriodicDataPresence[i];
		}
	}

	PeriodicDataLum.resize(msgData.PeriodicDataLum.size());
	periodicDone = false;
	for (size_t i = 0; i < msgData.PeriodicDataLum.size(); ++i)
	{
		if( msgData.PeriodicDataLum[i].first.validAndNewerThan(PeriodicDataLum[i].first) )
		{
			if( !periodicDone && !PeriodicDataLum[i].first.valid())
			{
				usDataNumber += 1;
				periodicDone = true;
			}
			PeriodicDataLum[i] = msgData.PeriodicDataLum[i];
		}
	}

	for (EFieldMap::const_iterator ii = msgData.TicFields.begin(); ii != msgData.TicFields.end(); ++ii)
	{
		TICField& field = TicFields[ii->first];
		if (ii->second.stringField.validAndNewerThan(field.stringField))
		{
			if (!field.stringField.valid())
				usDataNumber += 1;
			field.stringField = ii->second.stringField;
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

//////////////////////////////////////////////////////////////////////////////////////////////
DecoderAdeunis::DecoderAdeunis(IInterface *piInterface, std::string model, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName, const std::string& intf)
	: IDecoder(piInterface, model, historicalRequest, serverName, intf)
	, m_model(model)
{
	if (model.find(MODEL_ADEUNIS_TIC) == 0)
		decodeModelAdeunisTic(model, m_ticFormatList, m_ticEndianness);
}

static unsigned short convert(const std::string& endianness, byte b0, byte b1)
{
	DEVIO_SRV_OBJECT object; object.usType = DEVIO_DATA_USHORT;
	_DEVIO_HISTO_RECORD record;
	DecodeTools::decodeShortData(object, record, b0, b1, endianness);
	return record.sValue.us;
}

static unsigned long convert(const std::string& endianness, byte b0, byte b1, byte b2, byte b3)
{
	DEVIO_SRV_OBJECT object; object.usType = DEVIO_DATA_ULONG;
	_DEVIO_HISTO_RECORD record;
	DecodeTools::decodeLongData(object, record, b0, b1, b2, b3, endianness);
	return record.sValue.ul;
}

static float convert(const std::string& endianness, byte b0, byte b1, byte b2, byte b3, bool)
{
	DEVIO_SRV_OBJECT object; object.usType = DEVIO_DATA_FLOAT;
	_DEVIO_HISTO_RECORD record;
	DecodeTools::decodeLongData(object, record, b0, b1, b2, b3, endianness);
	return record.sValue.f;
}

void DecoderAdeunis::MessageData::setSnr(double aSNR,unsigned long aTime)
{
	this->SNR = makeParameter(aSNR, (long) aTime);
	this->usDataNumber++;
}

void DecoderAdeunis::MessageData::setRssi(double aRssiValue,unsigned long aTime)
{
	this->RSSI = makeParameter(aRssiValue, (long) aTime);
	this->usDataNumber++;
}

void DecoderAdeunis::MessageData::setDownlinkAllowed(std::string aDownlinkAllowedStr, unsigned long aTime)
{
	this->DownlinkAllowed = makeParameter((aDownlinkAllowedStr == "true") ? true : false, (long)aTime);
	this->usDataNumber++;
}

void DecoderAdeunis::MessageData::setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime)
{
	this->LinkQuality = makeParameter(aLnkQuality, (long) aTime, DEVIO_DATA_BYTE);
	this->usDataNumber++;
}

void DecoderAdeunis::MessageData::setSeqNumber(unsigned int aSeqNumber,unsigned long aTime)
{
	this->SeqNumber = makeParameter((unsigned long) aSeqNumber, (long) aTime);
	this->usDataNumber++;
}

void DecoderAdeunis::MessageData::setSignalLevel(BYTE aSignalLevel,unsigned long aTime)
{
	this->SignalLevel = makeParameter(aSignalLevel, (long) aTime);
	this->usDataNumber++;
}

void DecoderAdeunis::MessageData::setFcnt(unsigned int aFcntValue,unsigned long aTime)
{
	this->fcnt = makeParameter(aFcntValue, (long) aTime);
	this->usDataNumber++;
}

bool DecoderAdeunis::DecodeOneMessage(const std::string& type, const std::string& payload_cleartext, time_t& timestamp, CommonMsg& commonMsg)
{
	MessageData& msgData= static_cast<MessageData&>(commonMsg); 
	if (type == "uplink" && payload_cleartext.length() > 0 && timestamp)
	{
		msgData.Timestamp = timestamp ;
		msgData.HasTimestamp = true;
		//Data
		std::vector<byte> data = HexStringToBytes(payload_cleartext);
		if (data.size() > 1) //-- les deux premiers octets (code de la trame/kind & le statut)
		{
			msgData.Kind	= makeParameter((MessageKind)data[0], msgData.Timestamp, DEVIO_DATA_USHORT);
			msgData.Config	= makeParameter((data[1] & 0x01) != 0, msgData.Timestamp); // bit 0
			msgData.FrameCounter = makeParameter(GetFrameCounter(data[1]), msgData.Timestamp); // bit 5-7
			if(boost::iequals(m_model, MODEL_ADEUNIS_TEMP_V4) || boost::iequals(m_model, MODEL_ADEUNIS_COMFORT_V2)
				|| boost::iequals(m_model, MODEL_ADEUNIS_DRY_CONTACTS_V2))
				msgData.FrameTimestamp = makeParameter((data[1] & 0x04) != 0, msgData.Timestamp); // bit 2
			else
				msgData.HWError = makeParameter((data[1] & 0x04) != 0, msgData.Timestamp); // bit 2

			msgData.usDataNumber += 4;
			if(boost::iequals(m_model, MODEL_ADEUNIS_TEMP) || boost::iequals(m_model, MODEL_ADEUNIS_ANALOG)) // bit 3 & 4 Réservé
			{
				msgData.Battery		= makeParameter((data[1] & 0x02) != 0, msgData.Timestamp); // bit 1
				msgData.usDataNumber += 1;
			}
			else if(boost::iequals(m_model, MODEL_ADEUNIS_TEMP_V3) || boost::iequals(m_model, MODEL_ADEUNIS_TEMP_V4))
			{
				msgData.Battery		= makeParameter((data[1] & 0x02) != 0, msgData.Timestamp); // bit 1
				msgData.ErrConfig	= makeParameter((data[1] & 0x08) != 0, msgData.Timestamp); // bit 3
				msgData.TwoChannels	= makeParameter((data[1] & 0x10) != 0, msgData.Timestamp); // bit 4
				msgData.usDataNumber += 3;
			}
			else if(boost::iequals(m_model, MODEL_ADEUNIS_DELTA_P))
			{
				msgData.Battery		= makeParameter((data[1] & 0x02) != 0, msgData.Timestamp); // bit 1
				msgData.usDataNumber += 1;
			}
			else if(boost::iequals(m_model, MODEL_ADEUNIS_PULSE))
			{
				msgData.Battery		= makeParameter((data[1] & 0x02) != 0, msgData.Timestamp); // bit 1
				msgData.ErrConfig	= makeParameter((data[1] & 0x08) != 0, msgData.Timestamp); // bit 3
				msgData.usDataNumber += 1;
			}
			else if(boost::iequals(m_model, MODEL_ADEUNIS_DRY_CONTACTS)) // bit 4 Réservé
			{
				msgData.Battery		= makeParameter((data[1] & 0x02) != 0, msgData.Timestamp); // bit 1
				msgData.CmdOutput	= makeParameter((data[1] & 0x08) != 0, msgData.Timestamp); // bit 3 
				msgData.usDataNumber += 2;
			}
			else if(boost::iequals(m_model, MODEL_ADEUNIS_DRY_CONTACTS_V2)) // bit 3 & 4 Réservés
			{
				msgData.Battery		= makeParameter((data[1] & 0x02) != 0, msgData.Timestamp); // bit 1
				msgData.usDataNumber += 1;
			}
			else if(boost::iequals(m_model, MODEL_ADEUNIS_TIC)) // bit 1 Réservé
			{
				msgData.ErrTic		= makeParameter((data[1] & 0x10) != 0, msgData.Timestamp); // bit 4
				msgData.ErrConfig	= makeParameter((data[1] & 0x08) != 0, msgData.Timestamp); // bit 3
				msgData.usDataNumber += 2;
			}
			else if(boost::iequals(m_model, MODEL_ADEUNIS_COMFORT) || boost::iequals(m_model, MODEL_ADEUNIS_COMFORT_V2)) // bit 4 Réservé
			{
				msgData.Battery		= makeParameter((data[1] & 0x02) != 0, msgData.Timestamp); // bit 1
				msgData.ErrConfig	= makeParameter((data[1] & 0x08) != 0, msgData.Timestamp); // bit 3
				msgData.usDataNumber += 2;
			}
			else if(boost::iequals(m_model, MODEL_ADEUNIS_MODBUS))
			{
				msgData.Battery		= makeParameter((data[1] & 0x02) != 0, msgData.Timestamp); // bit 1
				msgData.ErrConfig	= makeParameter((data[1] & 0x08) != 0, msgData.Timestamp); // bit 3
				msgData.ErrRead	= makeParameter((data[1] & 0x10) != 0, msgData.Timestamp); // bit 4
				msgData.usDataNumber += 3;
			}
			else if(boost::iequals(m_model, MODEL_ADEUNIS_MOTION))
			{
				msgData.Battery		= makeParameter((data[1] & 0x02) != 0, msgData.Timestamp); // bit 1
				msgData.AppFlag1	= makeParameter((data[1] & 0x08) != 0, msgData.Timestamp); // bit 3
				msgData.usDataNumber += 2;
			}
		}

		// Erase Timestamp - 4 octets
		if( msgData.FrameTimestamp && (boost::iequals(m_model, MODEL_ADEUNIS_TEMP_V4) || 
			boost::iequals(m_model, MODEL_ADEUNIS_COMFORT_V2) || 
			boost::iequals(m_model, MODEL_ADEUNIS_DRY_CONTACTS_V2)))
		{
			data.resize(data.size() - 4);
		}

		if(msgData.Kind == ConfFrame1) // la configuration applicative du produit
			return productConfigurationx10(data, msgData); 
		else if (msgData.Kind == ConfFrame2)
			return productConfigurationx11(data, msgData); 
		else if(msgData.Kind == ConfFrame3)
			return productConfigurationx12(data, msgData); 
		else if(msgData.Kind == ConfFrame4)
			return productConfigurationx13(data, msgData); 
		else if(msgData.Kind == ConfFrame5)
			return productConfigurationx14(data, msgData); 
		else if(msgData.Kind == DigitalInConfFrame  && data.size() >= 6)	
		{
			msgData.EventTypeIn1		= makeParameter((byte)(data[2] & 0x0F), msgData.Timestamp);       // bites 0-3
			msgData.DebounceDurationIn1	= makeParameter((byte)((data[2] >> 4) &0x0F), msgData.Timestamp); // bites 4-7
			msgData.ThresholdIn1		= makeParameter(unsigned short(data[3] * 0x100U + data[4]), msgData.Timestamp);
			msgData.EventTypeIn2		= makeParameter((byte)(data[5] & 0x0F), msgData.Timestamp);       // bites 0-3
			msgData.DebounceDurationIn2	= makeParameter((byte)((data[5] >> 4) &0x0F), msgData.Timestamp); // bites 4-7
			msgData.ThresholdIn2		= makeParameter(unsigned short(data[6] * 0x100U + data[7]), msgData.Timestamp);
			msgData.usDataNumber += 6;
		}
		else if(msgData.Kind == NetworkConfFrame) // la configuration réseau du produit
			networkConfiguration(data, msgData);
		else if(msgData.Kind == FrameLife && boost::iequals(m_model, MODEL_ADEUNIS_TEMP) && data.size() >= 8) // trame de vie(Adeunis Temp)
		{
			// pour Adeunis Dry Contacts & Tic & Comfort & Modbus la trame de vie contient uniquement la valeur de l’octet de statut (status byte)!!.
			msgData.IntSensorId = makeParameter(GetSensorId(data[2]), msgData.Timestamp);
			msgData.IntTemp = makeParameter(GetThreshold(data[3],data[4]), msgData.Timestamp);
			msgData.ExtSensorId = makeParameter(GetSensorId(data[5]), msgData.Timestamp);
			msgData.ExtTemp = makeParameter(GetThreshold(data[6],data[7]), msgData.Timestamp);
			msgData.usDataNumber += 4;
		}
		else if(msgData.Kind == FrameLife && (boost::iequals(m_model, MODEL_ADEUNIS_TEMP_V3) || boost::iequals(m_model, MODEL_ADEUNIS_TEMP_V4)) && data.size() >= 6) // trame de vie(Adeunis Temp) 2 channels activated
		{
			msgData.IntTemp = makeParameter(GetThreshold(data[2],data[3]), msgData.Timestamp);
			msgData.ExtTemp = makeParameter(GetThreshold(data[4],data[5]), msgData.Timestamp);
			msgData.usDataNumber += 2;
		}
		else if(msgData.Kind == FrameLife && (boost::iequals(m_model, MODEL_ADEUNIS_TEMP_V3) || boost::iequals(m_model, MODEL_ADEUNIS_TEMP_V4)) && data.size() >= 4) // trame de vie(Adeunis Temp) 1 channel activated
		{
			msgData.IntTemp = makeParameter(GetThreshold(data[2],data[3]), msgData.Timestamp);
			msgData.usDataNumber += 1;
		}
		else if(msgData.Kind == FrameLife && boost::iequals(m_model, MODEL_ADEUNIS_PULSE) && data.size() > 10) // trame de vie(Adeunis Pulse)
		{
			msgData.AlarmOverflowA = makeParameter((data[2] & 0x01) != 0, msgData.Timestamp);
			msgData.AlarmOverflowB = makeParameter((data[2] & 0x02) != 0, msgData.Timestamp);
			msgData.AlarmFraudA = makeParameter((data[2] & 0x04) != 0, msgData.Timestamp);
			msgData.AlarmFraudB = makeParameter((data[2] & 0x08) != 0, msgData.Timestamp);
			msgData.AlarmLeakA = makeParameter((data[2] & 0x10) != 0, msgData.Timestamp);
			msgData.AlarmLeakB = makeParameter((data[2] & 0x20) != 0, msgData.Timestamp);
			msgData.usDataNumber += 6;

			msgData.MaxFlowA	= makeParameter(unsigned short(data[3] * 0x100U + data[4]), msgData.Timestamp);
			msgData.MaxFlowB	= makeParameter(unsigned short(data[5] * 0x100U + data[6]), msgData.Timestamp);
			msgData.MinFlowA	= makeParameter(unsigned short(data[7] * 0x100U + data[8]), msgData.Timestamp);
			msgData.MinFlowB	= makeParameter(unsigned short(data[9] * 0x100U + data[10]), msgData.Timestamp);
			msgData.usDataNumber += 4;
		}
		else if(msgData.Kind == FrameLife && boost::iequals(m_model, MODEL_ADEUNIS_DRY_CONTACTS_V2) && data.size() > 10) // trame de vie(Adeunis DRY CONTACTS)
		{
			msgData.CurrentStateTOR1 = makeParameter((data[10] & 0x01) != 0, msgData.Timestamp);
			msgData.CurrentStateTOR2 = makeParameter((data[10] & 0x02) != 0, msgData.Timestamp);
			msgData.CurrentStateTOR3 = makeParameter((data[10] & 0x04) != 0, msgData.Timestamp);
			msgData.CurrentStateTOR4 = makeParameter((data[10] & 0x08) != 0, msgData.Timestamp);
			msgData.InfosTOR1 = makeParameter( (unsigned int)( data[2] * 0x100U + data[3]) , msgData.Timestamp);
			msgData.InfosTOR2 = makeParameter( (unsigned int)( data[4] * 0x100U + data[5]) , msgData.Timestamp);
			msgData.InfosTOR3 = makeParameter( (unsigned int)( data[6] * 0x100U + data[7]) , msgData.Timestamp);
			msgData.InfosTOR4 = makeParameter( (unsigned int)( data[8] * 0x100U + data[9]) , msgData.Timestamp);
			msgData.usDataNumber += 8;
		}
		else if(msgData.Kind == PeriodicPulseSingle && data.size() > 9) // (Adeunis Pulse)
		{
			msgData.PeriodicDataCounterA.push_back(std::make_pair(makeParameter(unsigned int(data[2] * 0x1000000U + data[3] * 0x10000U + data[4] * 0x100U + data[5]), msgData.Timestamp), 0));
			msgData.PeriodicDataCounterB.push_back(std::make_pair(makeParameter(unsigned int(data[6] * 0x1000000U + data[7] * 0x10000U + data[8] * 0x100U + data[9]), msgData.Timestamp), 0));
			msgData.usDataNumber += 2;
		}
		else if(msgData.Kind == AlarmPulse && data.size() > 5) // (Adeunis Pulse)
		{
			msgData.AlarmFlowA = makeParameter(unsigned short(data[2] * 0x100U + data[3]), msgData.Timestamp);
			msgData.AlarmFlowB = makeParameter(unsigned short(data[4] * 0x100U + data[5]), msgData.Timestamp);
			msgData.usDataNumber += 2;
		}
		else if((msgData.Kind == PeriodicPulseA || msgData.Kind == PeriodicPulseB) && data.size() > 5) // (Adeunis Pulse)
		{
			PeriodicDataVectorUInt& periodicData = (msgData.Kind == PeriodicPulseA ? msgData.PeriodicDataCounterA : msgData.PeriodicDataCounterB);
			PeriodicDataVectorUInt temp;

			size_t nbData = (data.size() - 4) / 2;
			size_t k = 2;
			unsigned int value = 0;
			for (size_t i = 0; i < nbData; ++i)
			{
				if (i == 0)
				{
					msgData.usDataNumber += 1;
					value = data[k] * 0x1000000U + data[k+1] * 0x10000U + data[k+2] * 0x100U + data[k+3];
					k += 4;
				}
				else
				{
					value -= short(data[k] * 0x100U + data[k+1]);
					k += 2;
				}
				temp.push_back(std::make_pair(makeParameter(value, msgData.Timestamp), i));
			}
			for (PeriodicDataVectorUInt::reverse_iterator ii = temp.rbegin(); ii != temp.rend(); ++ii)
				periodicData.push_back(*ii);
		}
		else if(msgData.Kind == DryContactsDataFrame && data.size()>= 11) // Trame de données (Adeunis Dry Contacts)
		{
			msgData.CurrentStateTOR1 = makeParameter((data[10] & 0x01) != 0, msgData.Timestamp);
			msgData.PreviousStateTOR1 = makeParameter((data[10] & 0x02) != 0, msgData.Timestamp);
			msgData.CurrentStateTOR2 = makeParameter((data[10] & 0x04) != 0, msgData.Timestamp);
			msgData.PreviousStateTOR2 = makeParameter((data[10] & 0x08) != 0, msgData.Timestamp);
			msgData.CurrentStateTOR3 = makeParameter((data[10] & 0x10) != 0, msgData.Timestamp);
			msgData.PreviousStateTOR3 = makeParameter((data[10] & 0x20) !=0, msgData.Timestamp);
			msgData.CurrentStateTOR4 = makeParameter((data[10] & 0x40) != 0, msgData.Timestamp);
			msgData.PreviousStateTOR4 = makeParameter((data[10] & 0x80) !=0, msgData.Timestamp);
			msgData.InfosTOR1 = makeParameter( (unsigned int)( data[2] * 0x100U + data[3]) , msgData.Timestamp);
			msgData.InfosTOR2 = makeParameter( (unsigned int)( data[4] * 0x100U + data[5]) , msgData.Timestamp);
			msgData.InfosTOR3 = makeParameter( (unsigned int)( data[6] * 0x100U + data[7]) , msgData.Timestamp);
			msgData.InfosTOR4 = makeParameter( (unsigned int)( data[8] * 0x100U + data[9]) , msgData.Timestamp);
			msgData.usDataNumber += 12;
		}
		else if((msgData.Kind == AnalogDataFrame || msgData.Kind == FrameLife) && data.size()>= 8) // Trame de données & Trame de vie (Adeunis Analog )
		{
			msgData.ValueSensorA = makeParameter(GetAnalogValue(data[3], data[4], data[5], (byte)data[2]), msgData.Timestamp);
			msgData.ValueSensorB = makeParameter(GetAnalogValue(data[7], data[8], data[9], (byte)data[6]), msgData.Timestamp);
			msgData.usDataNumber += 2;
		}
		else if(msgData.Kind == DataFrame && data.size()>= 8) // Trame de données (Adeunis Temp)
		{
			msgData.IntSensorId = makeParameter(GetSensorId(data[2]), msgData.Timestamp);
			msgData.IntTemp = makeParameter(GetThreshold(data[3],data[4]), msgData.Timestamp);
			msgData.ExtSensorId = makeParameter(GetSensorId(data[5]), msgData.Timestamp);
			msgData.ExtTemp = makeParameter(GetThreshold(data[6],data[7]), msgData.Timestamp);
			msgData.usDataNumber += 4;
		}	
		else if((msgData.Kind == AlarmTic)  && 
			(data.size()>= 12)) // Trame d'alarme (Adeunis Tic)
		{
			//Byte 2 - 11
			std::stringstream ss;
			for (size_t i = 2; i < 12; ++i)
			{
				ss << data[i];
			}
			msgData.AlarmLabel = makeParameter(ss.str(), msgData.Timestamp);
			//Byte 12
			msgData.AlarmSending = makeParameter(byte(data[12]), msgData.Timestamp);
			//Byte 13 - 50
			std::stringstream ssValue;
			for (size_t i = 13; i < data.size(); ++i)
			{
				ssValue << data[i];
			}
			msgData.AlarmValue = makeParameter(ssValue.str(), msgData.Timestamp);
			msgData.usDataNumber += 3;
		}
		else if((msgData.Kind == AlarmTempHum) && 
			(data.size()>= 6)) // Trame d'alarme Température et Humidité(Adeunis Comfort)
		{
			msgData.TemperatureAlarm	= makeParameter((data[2] & 0x10) != 0, msgData.Timestamp); // bit 4
			msgData.HumidityAlarm		= makeParameter((data[2] & 0x01) != 0, msgData.Timestamp); // bit 0
			msgData.Temperature			= makeParameter((double (data[3] * 0x100U + data[4]))/10, msgData.Timestamp);
			msgData.Humidity			= makeParameter((double)data[5], msgData.Timestamp);
			msgData.usDataNumber += 4;
		}
		else if(msgData.Kind == AlarmTOR1 && data.size()>= 9) // Trame d'alarme TOR 1(Adeunis Comfort, Adeunis Motion)
		{
			msgData.CurrentStateTOR1 = makeParameter((data[2] & 0x01) != 0, msgData.Timestamp); // bit 0
			msgData.PreviousStateTOR1 = makeParameter((data[2] & 0x02) != 0, msgData.Timestamp); // bit 1
			//Byte 3 - 6
			msgData.GlobalCounterTOR1 = makeParameter(data[3] * 0x1000000U + data[4] * 0x10000U + data[5] * 0x100U + data[6], msgData.Timestamp);
			//Byte 7 - 8
			msgData.InstantCounterTOR1 = makeParameter((unsigned int)(data[7] * 0x100U + data[8]), msgData.Timestamp);
			msgData.usDataNumber += 4;
		}
		else if(msgData.Kind == AlarmTOR2 && data.size()>= 9) // Trame d'alarme TOR 2(Adeunis Comfort, Adeunis Motion)
		{
			msgData.CurrentStateTOR2 = makeParameter((data[2] & 0x01) != 0, msgData.Timestamp); // bit 0
			msgData.PreviousStateTOR2 = makeParameter((data[2] & 0x02) != 0, msgData.Timestamp); // bit 1
			//Byte 3 - 6
			msgData.GlobalCounterTOR2 = makeParameter(data[3] * 0x1000000U + data[4] * 0x10000U + data[5] * 0x100U + data[6], msgData.Timestamp);
			//Byte 7 - 8
			msgData.InstantCounterTOR2 = makeParameter((unsigned int)(data[7] * 0x100U + data[8]), msgData.Timestamp);
			msgData.usDataNumber += 4;
		}
		else if(msgData.Kind == PeriodicDataDeltaP && data.size() >= 2)
		{
			// The measure frequency is defined by: S321 * S320
			// The sending frequency is defined by: S321 * S320 * S301
			// The number of samples per channel is defined by: (S301 + S323)
			size_t nbData = (data.size() - 2) / 2;
			for (size_t i = 0; i < nbData; ++i)
			{
				size_t k = (nbData - i) * 2;

				float value = data[k] * 256. + data[k+1];
				msgData.PeriodicDataDeltaP.push_back(std::make_pair(makeParameter(value, msgData.Timestamp), nbData - i - 1));

				if (i == 0)
					msgData.usDataNumber += 1;
			}
		}
		else if(msgData.Kind == AlarmDeltaP && data.size()>= 5) // Trame d'alarme température V3
		{
			msgData.AlarmHighDeltaP = makeParameter(data[2] == 1, msgData.Timestamp);
			msgData.AlarmDeltaP = makeParameter(float(data[3] * 0x100U + data[4]), msgData.Timestamp);
			msgData.usDataNumber += 2;
		}
		else if(msgData.Kind == PeriodicData0_10 && data.size() >= 2)
		{
			size_t nbData = (data.size() - 2) / 2;
			for (size_t i = 0; i < nbData; ++i)
			{
				size_t k = (nbData - i) * 2;

				unsigned short v = data[k] * 256 + data[k+1];
				float value = (short)v / 1000.0;
				msgData.PeriodicData0_10.push_back(std::make_pair(makeParameter(value, msgData.Timestamp), nbData - i - 1));

				if (i == 0)
					msgData.usDataNumber += 1;
			}
		}
		else if(msgData.Kind == Alarm0_10 && data.size()>= 5) // Trame d'alarme température V3
		{
			msgData.AlarmHigh0_10 = makeParameter(data[2] == 1, msgData.Timestamp);
			msgData.Alarm0_10 = makeParameter(float(data[3] * 0x100U + data[4]) / 1000.f, msgData.Timestamp);
			msgData.usDataNumber += 3;
		}
		else if(msgData.Kind == PeriodicDataTempV3 && data.size() >= 2) 
		{
			// The measure frequency is defined by: S321 * S320
			// The sending frequency is defined by: S321 * S320 * S301
			// The number of samples per channel is defined by: (S301 + S323)
			bool twoSensors = (data[1] & 0x10) == 0x10;
			size_t nbData = (data.size() - 2) / 2;
			if (twoSensors)
			{
				nbData /= 2;
				for (size_t i = 0; i < nbData; ++i)
				{
					size_t k = (nbData - i - 1) * 4 + 2;

					unsigned short v = data[k] * 256 + data[k+1];
					float value = (short)v / 10.0;
					msgData.PeriodicDataInt.push_back(std::make_pair(makeParameter(value, msgData.Timestamp), nbData - i - 1));
					v = data[k+2] * 256 + data[k+3];
					value = (short)v / 10.0;
					msgData.PeriodicDataExt.push_back(std::make_pair(makeParameter(value, msgData.Timestamp), nbData - i - 1));

					if (i == 0)
						msgData.usDataNumber += 2;
				}
			}
			else
			{
				for (size_t i = 0; i < nbData; ++i)
				{
					size_t k = (nbData - i) * 2;

					unsigned short v = data[k] * 256 + data[k+1];
					float value = (short)v / 10.0;
					msgData.PeriodicDataInt.push_back(std::make_pair(makeParameter(value, msgData.Timestamp), nbData - i - 1));

					if (i == 0)
						msgData.usDataNumber += 1;
				}
			}
		}
		else if(msgData.Kind == AlarmTemp && data.size()>= 5) // Trame d'alarme température V3 & V4
		{
			msgData.AlarmHighIntTemp = makeParameter(data[2] == 1, msgData.Timestamp);
			msgData.AlarmLowIntTemp = makeParameter(data[2] == 2, msgData.Timestamp);
			msgData.AlarmIntTemp = makeParameter(float(data[3] * 0x100U + data[4]) / 10.f, msgData.Timestamp);
			msgData.usDataNumber += 3;

			if (data.size()>= 8)
			{
				msgData.AlarmHighExtTemp = makeParameter(data[5] == 1, msgData.Timestamp);
				msgData.AlarmLowExtTemp = makeParameter(data[5] == 2, msgData.Timestamp);
				msgData.AlarmExtTemp = makeParameter(float(data[6] * 0x100U + data[7]) / 10.f, msgData.Timestamp);
				msgData.usDataNumber += 3;
			}
		}
		else if(msgData.Kind == PeriodicDataComfort) // Trame de données périodique(Adeunis Comfort)
		{
			// période = S321*S320*S301	 
			// S321 = Période d'acquisition(scrutations), S320 = Nombre de scrutations à effectuer avant sauvegarde dans l'historique,
			// S301 = Nombre de sauvegarde à faire avant d'émettre une trame.
			time_t time = timestamp;
			getPeriodConfig();

			size_t index = 2;
			while(index < data.size() && (data.size() - index >= 3))
			{
				if(index != 2)
				{
					time_t period =  m_scansNbr * m_acPeriod; // m_acPeriod(seconde)
					time = time - period; 
				}

				msgData.TemperatureMap[time] = (double (data[index] * 0x100U + data[index+1]))/10;
				msgData.HumidityMap[time] = (double)data[index+2];
				index += 3;
			}
		}
		else if((msgData.Kind == PeriodicDataTic && boost::iequals(m_model, MODEL_ADEUNIS_TIC)) || (msgData.Kind == PeriodicDataModbus) || (msgData.Kind == PeriodicDataModbus) ||
			(msgData.Kind == PeriodicDataModbus2) || (msgData.Kind == PeriodicDataModbus3)|| (msgData.Kind == PeriodicDataModbus4) ||
			(msgData.Kind == PeriodicDataModbus5) || (msgData.Kind == PeriodicDataModbus6)|| (msgData.Kind == FrameReadResponse)) // Trame de données périodique(Adeunis TIC & Adeunis MODBUS)
		{
			//(Err TIC) pourrait également être mis à 1 si une étiquette demandée dans la configuration (registres 330 à 353) n’est pas présente dans le flux de données transmis par le compteur. 
			if((msgData.Kind == PeriodicDataTic) && msgData.ErrTic)
				return true;

			// octets 2-49 taille maximale pour TIC.
			// octets 2-50 taille maximale pour MODBUS.
			std::vector<byte>::iterator it = data.begin();
			std::advance(it, 2); // Avancer l'itérateur de 2 positions,
			for(; it!=data.end(); it++)
			{
				msgData.regs.push_back(makeParameter(*it, msgData.Timestamp));
			}
		}
		else if (msgData.Kind == PeriodicDataTic && m_ticFormatList.size())
		{
			// octets 2-49 taille maximale pour TIC.
			size_t byteno = 2;
			size_t i = 0;
			for (FormatList::iterator fli = m_ticFormatList.begin(); fli != m_ticFormatList.end(); ++fli, ++i)
			{
				std::string format = (*fli).format;
				unsigned short asciiLength = (*fli).asciiLength;
				for (size_t fi = 0; fi < format.size(); ++fi)
				{
					char ftype = tolower(format[fi]);
					unsigned short totalLength = byteno;
					if (ftype == 's') totalLength += 2;
					else if(ftype == 'l' || ftype == 'f') totalLength += 4;
					else
						totalLength += asciiLength;

					if (totalLength > data.size()) break;

					msgData.TicFields[i].stringField.reset();
					msgData.TicFields[i].shortField.reset();
					msgData.TicFields[i].longField.reset();
					msgData.TicFields[i].floatField.reset();
					int nbBytes = 0;
					if (ftype == 's')
					{
						msgData.TicFields[i].shortField = makeParameter(convert(m_ticEndianness, data[byteno], data[byteno + 1]), msgData.Timestamp);
						nbBytes += 2;
						msgData.usDataNumber += 1;
					}
					else if (ftype == 'l')
					{
						msgData.TicFields[i].longField = makeParameter(convert(m_ticEndianness, data[byteno], data[byteno + 1], data[byteno + 2], data[byteno + 3]), msgData.Timestamp);
						nbBytes += 4;
						msgData.usDataNumber += 1;
					}
					else if (ftype == 'f')
					{
						msgData.TicFields[i].floatField = makeParameter(convert(m_ticEndianness, data[byteno], data[byteno + 1], data[byteno + 2], data[byteno + 3], false), msgData.Timestamp);
						nbBytes += 4;
						msgData.usDataNumber += 1;
					}
					else if (ftype == 't')
					{
						std::stringstream ss;
						for (size_t ii = byteno; ii <= (byteno + asciiLength - 1); ++ii)
						{
							ss << data[ii];
						}
						msgData.TicFields[i].stringField = makeParameter(ss.str(), msgData.Timestamp);
						nbBytes += asciiLength;
						msgData.usDataNumber += 1;
					}
					else if (ftype == 'h') // The timestamp consists of six hexadecimal octets
					{
						// 020B17081301 -> 1ère étiquette, DATE = 2023-11-02T08:19:01	
						struct tm pTm;
						memset(&pTm, 0, sizeof(tm));

						byte year = data[byteno + 2];
						if (year >= 70)
							pTm.tm_year = (year + 1900) - 1900;
						else
							pTm.tm_year = (year + 2000) - 1900;

						pTm.tm_mon = (byte)data[byteno + 1] - 1;
						pTm.tm_mday = (byte)data[byteno];
						pTm.tm_hour = (byte)data[byteno + 3];
						pTm.tm_min = (byte)data[byteno + 4];
						pTm.tm_sec = (byte)data[byteno + 5];
						pTm.tm_isdst = -1;

						time_t timeT = mktime(&pTm);
						msgData.TicFields[i].longField = makeParameter((unsigned long)(timeT), msgData.Timestamp);
						nbBytes += asciiLength;
						msgData.usDataNumber += 1;
					}
					byteno += nbBytes;
				}
			}
		}
		else if(msgData.Kind == PeriodicDataMotion && data.size() >= 3)
		{
			msgData.PresenceState	= makeParameter((data[2] == 0x01)? true:false, msgData.Timestamp);
			msgData.usDataNumber += 1;

			// The acquisition period is defined by: S321 * S320
			// The sending frequency is defined by: S321 * S320 * S301
			// The number of samples per channel is defined by: S301
			size_t nbData = (data.size() - 3) / 2;
			for (size_t i = 0; i < nbData; ++i)
			{
				size_t k = ((nbData - i) * 2) + 1;

				unsigned short presence	= data[k];
				unsigned short lum		= data[k+1];
				msgData.PeriodicDataPresence.push_back(std::make_pair(makeParameter(presence, msgData.Timestamp), nbData - i - 1));
				msgData.PeriodicDataLum.push_back(std::make_pair(makeParameter(lum, msgData.Timestamp), nbData - i - 1));
				
				if (i == 0)
					msgData.usDataNumber += 2;
			}
		}
		else if(msgData.Kind == AlarmTemp && data.size()>= 5) // Trame d'alarme température V3
		{
			msgData.AlarmHighIntTemp = makeParameter(data[2] == 1, msgData.Timestamp);
			msgData.AlarmLowIntTemp = makeParameter(data[2] == 2, msgData.Timestamp);
			msgData.AlarmIntTemp = makeParameter(float(data[3] * 0x100U + data[4]) / 10.f, msgData.Timestamp);
			msgData.usDataNumber += 3;

			if (data.size()>= 8)
			{
				msgData.AlarmHighExtTemp = makeParameter(data[5] == 1, msgData.Timestamp);
				msgData.AlarmLowExtTemp = makeParameter(data[5] == 2, msgData.Timestamp);
				msgData.AlarmExtTemp = makeParameter(float(data[6] * 0x100U + data[7]) / 10.f, msgData.Timestamp);
				msgData.usDataNumber += 3;
			}
		}
		else if(msgData.Kind == AlarmPresence && data.size()>= 4) // Trame d'alarme Motion
		{
			msgData.AlarmDetectedPresence = makeParameter(data[2] == 1, msgData.Timestamp);
			msgData.AlarmPresence = makeParameter((unsigned short)data[3], msgData.Timestamp);
			msgData.usDataNumber += 2;
		}
		else if(msgData.Kind == AlarmLuminosity && data.size()>= 4) // Trame d'alarme Luminosity
		{
			msgData.AlarmHighLuminosity = makeParameter(data[2] == 1, msgData.Timestamp);
			msgData.AlarmLuminosity = makeParameter((unsigned short)data[3], msgData.Timestamp);
			msgData.usDataNumber += 2;
		}
		else if(msgData.Kind == FrameWriteAck && data.size()>= 4)
		{	// Trame d'acquittement de 'Write MODBUS registers' (Adeunis Modbus)
			// MODEL_ADEUNIS_DRY_CONTACTS_V2 & MODEL_ADEUNIS_COMFORT_V2 & MODEL_ADEUNIS_TEMP_V4
			msgData.DownFrameCode = makeParameter(data[2], msgData.Timestamp);
			msgData.RequestStatus = makeParameter(data[3], msgData.Timestamp);
			msgData.usDataNumber += 2;
		}
		else if(msgData.Kind == SoftwareVersion && data.size()>= 8)
		{ // Cette trame est envoyée au démarrage du produit uniquement si KARE+ est activé
		  // APP version
			msgData.AppVersionMaj = makeParameter(data[2], msgData.Timestamp);
			msgData.AppVersionMin = makeParameter(data[3], msgData.Timestamp);
			msgData.AppVersionPatch = makeParameter(data[4], msgData.Timestamp);
		  // RTU version
			msgData.RtuVersionMaj = makeParameter(data[5], msgData.Timestamp);
			msgData.RtuVersionMin = makeParameter(data[6], msgData.Timestamp);
			msgData.RtuVersionPatch = makeParameter(data[7], msgData.Timestamp);
			msgData.usDataNumber += 6;
		}
		else if(msgData.Kind == LoraAlertessage && data.size()>= 3)
		{
			msgData.AlertCode = makeParameter((data[2]== 0x01)? true:false, msgData.Timestamp);
			msgData.usDataNumber += 1;
		}
	}
	return true;
}

bool DecoderAdeunis::productConfigurationx10(std::vector<byte>& data, MessageData& msgData)
{
	if(boost::iequals(m_model, MODEL_ADEUNIS_TEMP) && (data.size()>= 11))
	{
		msgData.PeriodFrameLife		= makeParameter(GetTransmitPeriod(data[2], data[8]), msgData.Timestamp);
		msgData.PeriodSensorData	= makeParameter(GetTransmitPeriod(data[3], data[8]), msgData.Timestamp);
		msgData.OperatingMode		= makeParameter(data[8], msgData.Timestamp);
		msgData.IntSensorId			= makeParameter(GetSensorId(data[4]), msgData.Timestamp);
		msgData.LowIntTemp			= makeParameter(GetLowTemp(data[5]), msgData.Timestamp);
		msgData.HighIntTemp			= makeParameter(GetHighTemp(data[5]), msgData.Timestamp);
		msgData.ExtSensorId			= makeParameter(GetSensorId(data[6]), msgData.Timestamp);
		msgData.LowExtTemp			= makeParameter(GetLowTemp(data[7]), msgData.Timestamp);
		msgData.HighExtTemp			= makeParameter(GetHighTemp(data[7]), msgData.Timestamp);
		msgData.AcquisitionPeriod	= makeParameter(GetAcquisitionPeriodTemp(data[10], data[8]), msgData.Timestamp);
		msgData.usDataNumber += 10;
	}
	else if((boost::iequals(m_model, MODEL_ADEUNIS_TEMP_V3) || boost::iequals(m_model, MODEL_ADEUNIS_TEMP_V4)) && data.size()>= 11)
	{
		msgData.PeriodFrameLife		= makeParameter((data[2] * 0x100U + data[3]) * 10, msgData.Timestamp);
		msgData.BackupNbr			= makeParameter(unsigned short(data[4] * 0x100U + data[5]), msgData.Timestamp);
		msgData.ScansNbr			= makeParameter(unsigned short(data[6] * 0x100U + data[7]), msgData.Timestamp);
		msgData.AcquisitionPeriod	= makeParameter((data[8] *0x100U + data[9]) * 2, msgData.Timestamp); // s321
		msgData.RedundantData		= makeParameter<unsigned short>(data[10], msgData.Timestamp);
		msgData.usDataNumber += 5;

		if (m_piInterface->canStoreStates())
		{
			json_spirit::mValue states = m_piInterface->retrieveStates(m_device);
			if (states.type() != json_spirit::obj_type)
				states = json_spirit::mObject();
			states.get_obj()["config"] = int(msgData.ScansNbr * msgData.AcquisitionPeriod);
			states.get_obj()["S300"] = int(msgData.PeriodFrameLife);
			states.get_obj()["S301"] = int(msgData.BackupNbr);
			states.get_obj()["S320"] = int(msgData.ScansNbr);
			states.get_obj()["S321"] = int(msgData.AcquisitionPeriod);
			states.get_obj()["S323"] = int(msgData.RedundantData);

			m_piInterface->storeStates(m_device, states);
		}
	}
	else if(boost::iequals(m_model, MODEL_ADEUNIS_DELTA_P) && data.size()>= 10)
	{
		msgData.PeriodFrameLife		= makeParameter((data[2] * 0x100U + data[3]) * 10, msgData.Timestamp);
		msgData.BackupNbr			= makeParameter(unsigned short(data[4] * 0x100U + data[5]), msgData.Timestamp);
		msgData.ScansNbr			= makeParameter(unsigned short(data[6] * 0x100U + data[7]), msgData.Timestamp);
		msgData.AcquisitionPeriod	= makeParameter((data[8] * 0x100U + data[9]) * 2, msgData.Timestamp);
		msgData.usDataNumber += 4;

		if (m_piInterface->canStoreStates())
		{
			json_spirit::mValue states = m_piInterface->retrieveStates(m_device);
			if (states.type() != json_spirit::obj_type)
				states = json_spirit::mObject();

			states.get_obj()["deltaPconfig"] = int(msgData.ScansNbr * msgData.AcquisitionPeriod);
			states.get_obj()["S300"] = int(msgData.PeriodFrameLife);
			states.get_obj()["S301"] = int(msgData.BackupNbr);
			states.get_obj()["S320"] = int(msgData.ScansNbr);
			states.get_obj()["S321"] = int(msgData.AcquisitionPeriod);

			m_piInterface->storeStates(m_device, states);
		}
	}
	else if(boost::iequals(m_model, MODEL_ADEUNIS_PULSE) && (data.size() > 10))
	{
		msgData.ProductMode			= makeParameter(byte(data[2]), msgData.Timestamp); // s306
		msgData.BackupNbr			= makeParameter((unsigned short)(data[3] *0x100U + data[4] ), msgData.Timestamp); // s301
		msgData.ScansNbr			= makeParameter((unsigned short)(data[5] ), msgData.Timestamp); // s320
		msgData.AcquisitionPeriod	= makeParameter((data[6] * 0x100U + data[7]) * 2, msgData.Timestamp); // s321
		msgData.DebouncePeriod		= makeParameter(byte(data[8]), msgData.Timestamp); // s322
		msgData.FlowPeriod			= makeParameter(unsigned short(data[9] * 0x100U + data[10]), msgData.Timestamp); // s325
		msgData.usDataNumber += 6;

		if (m_piInterface->canStoreStates())
		{
			json_spirit::mValue states = m_piInterface->retrieveStates(m_device);
			if (states.type() != json_spirit::obj_type)
				states = json_spirit::mObject();

			states.get_obj()["config"] = int(msgData.ScansNbr * msgData.AcquisitionPeriod);
			states.get_obj()["S306"] = int(msgData.ProductMode);
			states.get_obj()["S301"] = int(msgData.BackupNbr);
			states.get_obj()["S320"] = int(msgData.ScansNbr);
			states.get_obj()["S321"] = int(msgData.AcquisitionPeriod);
			states.get_obj()["S322"] = int(msgData.DebouncePeriod);
			states.get_obj()["S325"] = int(msgData.FlowPeriod);

			m_piInterface->storeStates(m_device, states);
		}
	}
	else if(boost::iequals(m_model, MODEL_ADEUNIS_DRY_CONTACTS) && (data.size()>= 9))
	{
		msgData.PeriodFrameLife		= makeParameter(GetTransmitPeriod(data[2], data[8]), msgData.Timestamp);
		msgData.PeriodSensorData	= makeParameter(GetTransmitPeriod(data[3], data[8]), msgData.Timestamp);
		msgData.OperatingMode		= makeParameter(data[8], msgData.Timestamp);
		msgData.TypeTOR1			= makeParameter(GetTypeTOR(data[4]), msgData.Timestamp);
		msgData.CustodyPeriodTOR1	= makeParameter(GetPeriodeGarde(data[4]), msgData.Timestamp);
		msgData.TypeTOR2			= makeParameter(GetTypeTOR(data[5]), msgData.Timestamp);
		msgData.CustodyPeriodTOR2	= makeParameter(GetPeriodeGarde(data[5]), msgData.Timestamp);
		msgData.TypeTOR3			= makeParameter(GetTypeTOR(data[6]), msgData.Timestamp);
		msgData.CustodyPeriodTOR3	= makeParameter(GetPeriodeGarde(data[6]), msgData.Timestamp);
		msgData.TypeTOR4			= makeParameter(GetTypeTOR(data[7]), msgData.Timestamp);
		msgData.CustodyPeriodTOR4	= makeParameter(GetPeriodeGarde(data[7]), msgData.Timestamp);
		msgData.usDataNumber += 11;
	}
	else if(boost::iequals(m_model, MODEL_ADEUNIS_DRY_CONTACTS_V2) && (data.size()>= 10))
	{
		msgData.PeriodFrameLife		= makeParameter((unsigned int)(data[2]*0x100U + data[3]) * 10, msgData.Timestamp); // second
		msgData.PeriodSensorData	= makeParameter((unsigned int)(data[4]*0x100U + data[5]) * 10, msgData.Timestamp); // second
		msgData.TypeTOR1			= makeParameter(GetTypeTOR(data[6]), msgData.Timestamp);
		msgData.CustodyPeriodTOR1	= makeParameter(GetPeriodeGarde(data[6]), msgData.Timestamp);
		msgData.TypeTOR2			= makeParameter(GetTypeTOR(data[7]), msgData.Timestamp);
		msgData.CustodyPeriodTOR2	= makeParameter(GetPeriodeGarde(data[7]), msgData.Timestamp);
		msgData.TypeTOR3			= makeParameter(GetTypeTOR(data[8]), msgData.Timestamp);
		msgData.CustodyPeriodTOR3	= makeParameter(GetPeriodeGarde(data[8]), msgData.Timestamp);
		msgData.TypeTOR4			= makeParameter(GetTypeTOR(data[9]), msgData.Timestamp);
		msgData.CustodyPeriodTOR4	= makeParameter(GetPeriodeGarde(data[9]), msgData.Timestamp);
		msgData.usDataNumber += 10;
	}
	else if(boost::iequals(m_model, MODEL_ADEUNIS_TIC) && (data.size()>= 8))
	{
		msgData.PeriodFrameLife		= makeParameter(GetTransmitPeriod(data[2], data[5]), msgData.Timestamp);
		msgData.IssuePeriod			= makeParameter(GetIssuePeriod(data[3], data[4], data[6], data[7]), msgData.Timestamp);
		msgData.OperatingMode		= makeParameter(data[5], msgData.Timestamp);
		msgData.AcquisitionPeriod	= makeParameter(GetAcquisitionPeriodTic(data[6], data[7], data[5]), msgData.Timestamp);
		msgData.usDataNumber += 4;
	}
	else if((boost::iequals(m_model, MODEL_ADEUNIS_COMFORT) || boost::iequals(m_model, MODEL_ADEUNIS_COMFORT_V2)) && (data.size()>= 10))
	{
		msgData.PeriodFrameLife		= makeParameter(GetTransmitPeriodComfort(data[2], data[3]), msgData.Timestamp); // s300
		msgData.BackupNbr			= makeParameter((unsigned short)(data[4] *0x100U + data[5] ), msgData.Timestamp); // s301
		msgData.ScansNbr			= makeParameter((unsigned short)(data[6] *0x100U + data[7] ), msgData.Timestamp); // s320
		msgData.AcquisitionPeriod	= makeParameter((data[8] * 0x100U + data[9]) * 2, msgData.Timestamp); // s321
		msgData.BackupPeriod		= makeParameter(unsigned int(msgData.BackupNbr * msgData.AcquisitionPeriod), msgData.Timestamp);
		msgData.IssuePeriod			= makeParameter(msgData.ScansNbr * msgData.BackupPeriod, msgData.Timestamp);
		msgData.usDataNumber += 6;
	}
	else if(boost::iequals(m_model, MODEL_ADEUNIS_MODBUS) && (data.size()>= 10))
	{
		msgData.PeriodFrameLife		= makeParameter(GetTransmitPeriod(data[2], data[5]), msgData.Timestamp);
		msgData.IssuePeriod			= makeParameter(GetPeriodModbus(data[3], data[4]), msgData.Timestamp);
		msgData.OperatingMode		= makeParameter(data[5], msgData.Timestamp);
		msgData.AcquisitionPeriod	= makeParameter(GetPeriodModbus(data[6], data[7]), msgData.Timestamp);
		msgData.BusType				= makeParameter((byte)(data[8] & 0x01), msgData.Timestamp); // bit 0
		msgData.StopBits			= makeParameter((byte)(data[8] & 0x02), msgData.Timestamp); // bit 1
		msgData.Parity				= makeParameter((byte)((data[8] >> 2) &0x03), msgData.Timestamp); // bites 2-3
		msgData.BaudRate			= makeParameter((byte)((data[8] >> 4) &0x0F), msgData.Timestamp); // bites 4-7
		msgData.ExtSupplyTime		= makeParameter((unsigned int)((unsigned short)data[9] * 100), msgData.Timestamp); // x 100ms (registre 322) 
		msgData.usDataNumber += 9;
	}
	else if(boost::iequals(m_model, MODEL_ADEUNIS_ANALOG) && (data.size()>= 9))
	{
		msgData.PeriodFrameLife		= makeParameter(GetTransmitPeriod(data[2], data[8]), msgData.Timestamp);
		msgData.PeriodSensorData	= makeParameter(GetTransmitPeriod(data[3], data[8]), msgData.Timestamp);
		msgData.OperatingMode		= makeParameter(data[8], msgData.Timestamp);
		msgData.ConfSensorA		= makeParameter(data[4], msgData.Timestamp);
		msgData.ConfSensorB		= makeParameter(data[6], msgData.Timestamp);
		//Bits 0 to 1 : Threshold triggering 
		if((data[5] &0x03) != 0)
		{
			msgData.AlarmThresholdA	= makeParameter(byte(data[5] &0x03), msgData.Timestamp);
			msgData.usDataNumber += 1;	
		}

		if((data[7] &0x03) != 0)
		{
			msgData.AlarmThresholdB	= makeParameter(byte(data[7] &0x03), msgData.Timestamp);
			msgData.usDataNumber += 1;
		}

		//Bits 2 to 3: Trigger by digital input
		msgData.AlarmTORA			= makeParameter((byte)((data[5] >> 2) &0x03), msgData.Timestamp);
		msgData.AlarmTORB			= makeParameter((byte)((data[7] >> 2) &0x03), msgData.Timestamp);	
		//Bits 4 to 7: Duration of the waiting period
		msgData.WaitingPeriodA		= makeParameter((byte)((data[5] >> 4) &0x0F), msgData.Timestamp);
		msgData.WaitingPeriodB		= makeParameter((byte)((data[7] >> 4) &0x0F), msgData.Timestamp);
		msgData.usDataNumber += 9;
	}
	else if(boost::iequals(m_model, MODEL_ADEUNIS_MOTION) && (data.size()>= 10))
	{
		msgData.PeriodFrameLife		= makeParameter((data[2] *0x100U + data[3])*10, msgData.Timestamp);   // x10 seconds
		msgData.PeriodSensorData	= makeParameter((data[4] *0x100U + data[5]), msgData.Timestamp);
		msgData.ScansNbr			= makeParameter(unsigned short(data[6] *0x100U + data[7]), msgData.Timestamp);
		msgData.AcquisitionPeriod	= makeParameter((data[8] *0x100U + data[9])*2, msgData.Timestamp);    // x2 seconds (registre 321)
		msgData.InhibitionTime		= makeParameter((data[10] *0x100U + data[11])*10, msgData.Timestamp); // x10 seconds(registre 322)
		msgData.usDataNumber += 5;

		if (m_piInterface->canStoreStates())
		{
			json_spirit::mValue states = m_piInterface->retrieveStates(m_device);
			if (states.type() != json_spirit::obj_type)
				states = json_spirit::mObject();

			states.get_obj()["motionConfig"] = int(msgData.ScansNbr * msgData.AcquisitionPeriod);
			states.get_obj()["S300"] = int(msgData.PeriodFrameLife);
			states.get_obj()["S301"] = int(msgData.BackupNbr);
			states.get_obj()["S320"] = int(msgData.ScansNbr);
			states.get_obj()["S321"] = int(msgData.AcquisitionPeriod);

			m_piInterface->storeStates(m_device, states);
		}
	}

	return true;
}

bool DecoderAdeunis::productConfigurationx11(std::vector<byte>& data, MessageData& msgData)
{
	if (boost::iequals(m_model, MODEL_ADEUNIS_DELTA_P) && data.size()>= 8)
	{
		msgData.ScansNbr0_0				= makeParameter(unsigned short(data[2] * 0x100U + data[3]), msgData.Timestamp);
		msgData.AcquisitionPeriod0_10	= makeParameter((data[4] * 0x100U + data[5]) * 2, msgData.Timestamp);
		msgData.BackupNbr0_10			= makeParameter(unsigned short(data[6] * 0x100U + data[7]), msgData.Timestamp);
		msgData.usDataNumber += 3;

		if (m_piInterface->canStoreStates())
		{
			json_spirit::mValue states = m_piInterface->retrieveStates(m_device);
			if (states.type() != json_spirit::obj_type)
				states = json_spirit::mObject();

			states.get_obj()["0_10config"] = int(msgData.ScansNbr0_0 * msgData.AcquisitionPeriod0_10);
			states.get_obj()["S322"] = int(msgData.ScansNbr0_0);
			states.get_obj()["S323"] = int(msgData.AcquisitionPeriod0_10);
			states.get_obj()["S324"] = int(msgData.BackupNbr0_10);

			m_piInterface->storeStates(m_device, states);
		}
	}
	else if (boost::iequals(m_model, MODEL_ADEUNIS_PULSE) && data.size() > 9)
	{
		msgData.OverflowThresholdA	= makeParameter(unsigned short(data[2] * 0x100U + data[3]), msgData.Timestamp); // s326 
		msgData.OverflowThresholdB	= makeParameter(unsigned short(data[4] * 0x100U + data[5]), msgData.Timestamp); // s327
		msgData.LeakThresholdA		= makeParameter(unsigned short(data[6] * 0x100U + data[7]), msgData.Timestamp); // s328
		msgData.LeakThresholdB		= makeParameter(unsigned short(data[8] * 0x100U + data[9]), msgData.Timestamp); // s329
		msgData.usDataNumber += 4;

		if (m_piInterface->canStoreStates())
		{
			json_spirit::mValue states = m_piInterface->retrieveStates(m_device);
			if (states.type() != json_spirit::obj_type)
				states = json_spirit::mObject();

			states.get_obj()["S326"] = int(msgData.OverflowThresholdA);
			states.get_obj()["S327"] = int(msgData.OverflowThresholdB);
			states.get_obj()["S328"] = int(msgData.LeakThresholdA);
			states.get_obj()["S329"] = int(msgData.LeakThresholdB);

			m_piInterface->storeStates(m_device, states);
		}
	}
	else if (boost::iequals(m_model, MODEL_ADEUNIS_ANALOG) && data.size() > 6)
	{
		getAnalogConfig();
		if(m_configSensorA != 0)
		{
			msgData.HighThresholdA = makeParameter(GetAnalogValue(data[2], data[3], data[4], m_configSensorA), msgData.Timestamp);
			msgData.HighHysteresisA = makeParameter(GetAnalogValue(data[5], data[6], data[7], m_configSensorA), msgData.Timestamp);
			msgData.usDataNumber += 2;
		}
	}
	else if (data.size()>= 9) // la configuration applicative du produit(Adeunis Temp)
	{
		msgData.HighThresholdIntCapteur = makeParameter(GetThreshold(data[2],data[3]), msgData.Timestamp);
		msgData.HysteresisHighIntSensor = makeParameter(GetHysteresis(data[4]), msgData.Timestamp);
		msgData.LowThresholdIntCapteur	= makeParameter(GetThreshold(data[5],data[6]), msgData.Timestamp);
		msgData.HysteresisLowIntSensor	= makeParameter(GetHysteresis(data[7]), msgData.Timestamp);
		msgData.SSamplingFactor	= makeParameter(data[8], msgData.Timestamp);
		msgData.usDataNumber += 5;
	}

	return true;
}

bool DecoderAdeunis::productConfigurationx12(std::vector<byte>& data, MessageData& msgData)
{
	if (boost::iequals(m_model, MODEL_ADEUNIS_PULSE) && data.size() > 10)
	{
		msgData.RegularFlowNbrA	= makeParameter(unsigned short(data[2] * 0x100U + data[3]), msgData.Timestamp); // s330
		msgData.RegularFlowNbrB	= makeParameter(unsigned short(data[4] * 0x100U + data[5]), msgData.Timestamp); // s331
		msgData.FraudScanPeriod1	= makeParameter(data[6], msgData.Timestamp); // s332
		msgData.FraudScanAlarmNbr1	= makeParameter(data[7], msgData.Timestamp); // s333
		msgData.FraudScanPeriod2	= makeParameter(data[8], msgData.Timestamp); // s334
		msgData.FraudScanAlarmNbr2	= makeParameter(data[9], msgData.Timestamp); // s335
		msgData.RedundantDataPulse	= makeParameter(data[10], msgData.Timestamp); // s340
		msgData.usDataNumber += 7;

		if (m_piInterface->canStoreStates())
		{
			json_spirit::mValue states = m_piInterface->retrieveStates(m_device);
			if (states.type() != json_spirit::obj_type)
				states = json_spirit::mObject();

			states.get_obj()["S330"] = int(msgData.RegularFlowNbrA);
			states.get_obj()["S331"] = int(msgData.RegularFlowNbrB);
			states.get_obj()["S332"] = int(msgData.FraudScanPeriod1);
			states.get_obj()["S333"] = int(msgData.FraudScanAlarmNbr1);
			states.get_obj()["S334"] = int(msgData.FraudScanPeriod1);
			states.get_obj()["S335"] = int(msgData.FraudScanAlarmNbr1);
			states.get_obj()["S340"] = int(msgData.FraudScanAlarmNbr1);

			m_piInterface->storeStates(m_device, states);
		}
	}
	else if (boost::iequals(m_model, MODEL_ADEUNIS_ANALOG) && data.size() > 6)
	{
		getAnalogConfig();
		if(m_configSensorA != 0)
		{
			msgData.LowThresholdA = makeParameter(GetAnalogValue(data[2], data[3], data[4], m_configSensorA), msgData.Timestamp);
			msgData.LowHysteresisA = makeParameter(GetAnalogValue(data[5], data[6], data[7], m_configSensorA), msgData.Timestamp);
			msgData.usDataNumber += 2;
		}
	}
	else if (data.size()>= 8) // la configuration applicative du produit(Adeunis Temp)
	{
		msgData.HighThresholdExtCapteur = makeParameter(GetThreshold(data[2],data[3]), msgData.Timestamp);
		msgData.HysteresisHighExtSensor = makeParameter(GetHysteresis(data[4]), msgData.Timestamp);
		msgData.LowThresholdExtCapteur	= makeParameter(GetThreshold(data[5],data[6]), msgData.Timestamp);
		msgData.HysteresisLowExtSensor	= makeParameter(GetHysteresis(data[7]), msgData.Timestamp);
		msgData.usDataNumber += 4;
	}

	return true;
}

bool DecoderAdeunis::productConfigurationx13(std::vector<byte>& data, MessageData& msgData)
{
	if (boost::iequals(m_model, MODEL_ADEUNIS_ANALOG) && data.size() > 6)
	{
		getAnalogConfig();
		if(m_configSensorB != 0)
		{
			msgData.HighThresholdB = makeParameter(GetAnalogValue(data[2], data[3], data[4], m_configSensorB), msgData.Timestamp);
			msgData.HighHysteresisB = makeParameter(GetAnalogValue(data[5], data[6], data[7], m_configSensorB), msgData.Timestamp);
			msgData.usDataNumber += 2;
		}
	}

	return true;
}

bool DecoderAdeunis::productConfigurationx14(std::vector<byte>& data, MessageData& msgData)
{
	if (boost::iequals(m_model, MODEL_ADEUNIS_ANALOG) && data.size() > 6)
	{
		getAnalogConfig();
		if(m_configSensorB != 0)
		{
			msgData.LowThresholdB = makeParameter(GetAnalogValue(data[2], data[3], data[4], m_configSensorB), msgData.Timestamp);
			msgData.LowHysteresisB = makeParameter(GetAnalogValue(data[5], data[6], data[7], m_configSensorB), msgData.Timestamp);
			msgData.usDataNumber += 2;
		}
	}

	return true;
}

bool DecoderAdeunis::networkConfiguration(std::vector<byte>& data, MessageData& msgData)
{
	if((boost::iequals(m_model, MODEL_ADEUNIS_TEMP) || boost::iequals(m_model, MODEL_ADEUNIS_DRY_CONTACTS)) 
		&& data.size()>= 3)
	{
		msgData.RepNbr = makeParameter(data[2], msgData.Timestamp);
		msgData.usDataNumber += 1;
	}
	else if(boost::iequals(m_model, MODEL_ADEUNIS_TEMP_V3) || boost::iequals(m_model, MODEL_ADEUNIS_ANALOG))
	{
		if (m_interface == "sigfox" && data.size()>= 3)
		{
			msgData.RepNbr = makeParameter(data[2], msgData.Timestamp);
			msgData.usDataNumber += 1;
		}
		else if (data.size() >= 4)
		{
			// mode de connexion : ABP (valeur = 0) ou OTAA (valeur = 1) - 221 Mode of activation
			msgData.Mode = makeParameter((data[3] == 0x01)? true:false, msgData.Timestamp);
			// activation de l’Adaptative Data Rate : ON (valeur = 1) ou OFF (valeur = 0) - 220 LoRaWAN Options
			msgData.ADR = makeParameter((data[2] == 0x01)? true:false, msgData.Timestamp);
			msgData.usDataNumber += 2;
		}
	}
	else if(boost::iequals(m_model, MODEL_ADEUNIS_TIC) && data.size()>= 4)
	{
		// mode de connexion : ABP (valeur = 0) ou OTAA (valeur = 1)
		msgData.Mode = makeParameter((data[3] == 0x01)? true:false, msgData.Timestamp);
		// activation de l’Adaptative Data Rate : ON (valeur = 1) ou OFF (valeur = 0)
		msgData.ADR = makeParameter((data[2] == 0x01)? true:false, msgData.Timestamp);
		msgData.usDataNumber += 2;
	}
	else if(boost::iequals(m_model, MODEL_ADEUNIS_COMFORT) && data.size()>= 4)
	{
		// mode de connexion : ABP (valeur = 0) ou OTAA (valeur = 1)
		msgData.Mode = makeParameter((data[3] & 0x01) != 0, msgData.Timestamp);
		// activation de l’Adaptative Data Rate : ON (valeur = 1) ou OFF (valeur = 0)
		msgData.ADR = makeParameter((data[2] == 0x01)? true:false, msgData.Timestamp);
		msgData.usDataNumber += 2;
	}
	else if(boost::iequals(m_model, MODEL_ADEUNIS_MOTION) || boost::iequals(m_model, MODEL_ADEUNIS_MODBUS))
	{
		if (m_interface == "sigfox" && data.size()>= 3)
		{
			msgData.RepNbr = makeParameter(data[2], msgData.Timestamp);
			msgData.usDataNumber += 1;
		}
		else if (data.size() >= 4)
		{
			// mode de connexion : ABP (valeur = 0) ou OTAA (valeur = 1)
			msgData.Mode = makeParameter((data[3] & 0x01) != 0, msgData.Timestamp);
			// activation de l’Adaptative Data Rate : ON (valeur = 1) ou OFF (valeur = 0)
			msgData.ADR = makeParameter((data[2] == 0x01)? true:false, msgData.Timestamp);
			msgData.usDataNumber += 2;
		}
	}
	else if((boost::iequals(m_model, MODEL_ADEUNIS_DRY_CONTACTS_V2) || boost::iequals(m_model, MODEL_ADEUNIS_TEMP_V4)
		|| boost::iequals(m_model, MODEL_ADEUNIS_COMFORT_V2)) && data.size()>= 4)
	{
		if (m_interface == "sigfox" && data.size()>= 4)
		{
			// 202 Nombre de répétitions dans le cas d’une trame montante
			msgData.RepNbr = makeParameter(data[2], msgData.Timestamp);
			// 307 Sigfox Downlink period - Period: 1 min to 45 days
			msgData.DownPeriod = makeParameter(unsigned int(data[3] * 0x100U + data[4]), msgData.Timestamp);
			msgData.usDataNumber += 2;
		}
		else if (data.size() >= 4)
		{
			// activation de l’Adaptative Data Rate : ON (valeur = 1) ou OFF (valeur = 0) - 220 LoRaWAN Options
			msgData.ADR = makeParameter((data[2] == 0x01)? true:false, msgData.Timestamp);
			// 221 Mode of activation
			msgData.Mode = makeParameter((data[3] == 0x01)? true:false, msgData.Timestamp);	
			msgData.usDataNumber += 2;
		}
	}
	
	return true;
}

unsigned short DecoderAdeunis::GetFrameCounter(byte first)
{
	return(unsigned short((first >> 5) &0x07)); 
}

 // registre 300, 301 pour ADEUNIS_TEMP et ADEUNIS_DRY_CONTACTS.
//	registre 300 pour ADEUNIS_TIC.
//	registre 300 pour ADEUNIS_MODBUS.
unsigned int DecoderAdeunis::GetTransmitPeriod(byte first, byte second)
{	
	if(second == 0x01) // x 10min si registre S306=1
		return ((unsigned int)first *600);
	else if(second == 0x02) // x 20s si registre S306=2
		return ((unsigned int)first *20);
	else
		return((unsigned int)first);
}
// --- ADEUNIS_TEMP--------------------------------------------------------------------------
//	registre 332 
unsigned int DecoderAdeunis::GetAcquisitionPeriodTemp(byte first, byte second)
{	 
	if(second == 0x01) // x 1 min si registre S306=1
		return ((unsigned short)first *60);
	else if(second == 0x02) // x 10s si registre S306=2
		return ((unsigned short)first *10);
	else
		return ((unsigned short)first);
}
// --- ADEUNIS_COMFORT-----------------------------------------------------------------------
// registre 300
unsigned int DecoderAdeunis::GetTransmitPeriodComfort(byte first, byte second)
{	
	unsigned int s300 = (unsigned int)(first *0x100U + second );
	return((unsigned int)s300 * 10);  // x 10s
}
// --- ADEUNIS_TIC-----------------------------------------------------------------------
//	registre 301
unsigned int DecoderAdeunis::GetIssuePeriod(byte first, byte second, byte third, byte fourth)
{	
	unsigned int s320 = (unsigned int)(third *0x100U + fourth );

	if(s320 != 0) // si S320 !=0, la période d'émission = S301*S320 minutes
		return ((unsigned int)((first * 0x100U  + second ) *s320));
	else // S301 exprime le nombre de minutes entre chaque émission.
		return ((unsigned int)(first * 0x100U  + second)); 
}
//	registre 320
unsigned int DecoderAdeunis::GetAcquisitionPeriodTic(byte first, byte second, byte third)
{	
	if(third == 0x01) // x 1 min si registre S306=1
		return ((unsigned short)((first * 0x100U  + second) *60));
	else if(third == 0x02) // x 20s si registre S306=2
		return ((unsigned short)((first * 0x100U  + second) *20));
	else
		return ((unsigned short)(first * 0x100U  + second));
}

// --- ADEUNIS_MODBUS-----------------------------------------------------------------------
//	registre 301
//	registre 320
unsigned int DecoderAdeunis::GetPeriodModbus(byte first, byte second)
{
	unsigned int period = (unsigned int)(first *0x100U + second );
	return (unsigned int(period * 20)); // x 20 seconde.
}

float DecoderAdeunis::GetHysteresis(byte first)
{
	return ((float (first))/ 10);
}

float DecoderAdeunis::GetThreshold(byte first, byte second)
{
	if((first & 0x80)== 0x80)
		return(	-((float (65536-(first * 0x100U + second)))/10));
	else
		return(	(float(first * 0x100U + second))/10);
}
// --- ADEUNIS_ANALOG-----------------------------------------------------------------------
//  register 325 & 324 
unsigned int DecoderAdeunis::GetAnalogValue(byte first, byte second, byte third, byte configChannel)
{
	unsigned int value = first * 0x10000U + second * 0x100U + third;
	if(configChannel == 2)  //  4-20 mA -> Unité : x 10nA
		value = value * 10;

	return value;
}

unsigned short DecoderAdeunis::GetSensorId(byte first)
{
	return (unsigned short((first >> 4) &0xF));
}

bool DecoderAdeunis::GetLowTemp(byte first)
{
	return(((first &0x01) == 0x01) || ((first &0x03) == 0x03));
}

bool DecoderAdeunis::GetHighTemp(byte first)
{
	return(((first &0x02) == 0x02) || ((first &0x03) == 0x03));
}

byte DecoderAdeunis::GetTypeTOR(byte first)
{
	return(byte(first &0xF));
}

byte DecoderAdeunis::GetPeriodeGarde(byte first)
{
	return(byte((first >> 4) &0xF));
}

bool DecoderAdeunis::DecodeMessage(const json_spirit::mArray& dataArray)
{
	for(size_t i = dataArray.size(); i-- > 0; )
	{
		if( dataArray[i].type() != json_spirit::obj_type )
			return false;

		MessageData msgData;
		json_spirit::mObject obj = dataArray[i].get_obj();
		if (m_interface == "sigfox")
		{
			json_spirit::mObject::iterator it = obj.find("device");
			if (it == obj.end())
				return false;

			json_spirit::mObject device;
			if(it->second.type() == json_spirit::str_type)
				m_device = it->second.get_str();
			else if(it->second.type() == json_spirit::obj_type)
				device = it->second.get_obj();

			if(!device.empty())
			{
				it = device.find("id");
				if(it->second.type() != json_spirit::str_type)
					return false;

				m_device = it->second.get_str();
			}
		}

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

void DecoderAdeunis::setRecord(MessageData& msgData)
{
	_DEVIO_HISTO_RECORD sRecord;
	memset(&sRecord,0,sizeof(sRecord));
	sRecord.usState = DEVIO_OK;	
	sRecord.sTime.ulTimeT = (ULONG)msgData.Timestamp;

	const boost::regex TICFilter("LABEL-([0-9]+)");
	boost::smatch what;

	size_t lastOctet = msgData.regs.size()? (msgData.regs.size()-1):0;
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
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;

			do {
				// ----- Common Data-----
				if( boost::iequals(dataAddress, ADD_SNR) && msgData.SNR.valid()) { sRecord.usState = devioValue << msgData.SNR; break; }
				if( boost::iequals(dataAddress, ADD_LNK_QUALITY) && msgData.LinkQuality.valid()) { sRecord.usState = devioValue <<  msgData.LinkQuality; break; }
				if( boost::iequals(dataAddress, ADD_SEQUENCE_NUMBER) && msgData.SeqNumber.valid()) { sRecord.usState = devioValue <<  msgData.SeqNumber; break; }
				if( boost::iequals(dataAddress, ADD_RSSI) && msgData.RSSI.valid()) { sRecord.usState = devioValue << msgData.RSSI; break; }
				if (boost::iequals(dataAddress, ADD_DOWNLINK_ALLOWED) && msgData.DownlinkAllowed.valid()) { sRecord.usState = devioValue << msgData.DownlinkAllowed; break; }
				if( boost::iequals(dataAddress, ADD_SIGNAL_LEVEL) && msgData.SignalLevel.valid()) { sRecord.usState = devioValue << msgData.SignalLevel; break; }
				if( boost::iequals(dataAddress, ADD_FCNT) && msgData.fcnt.valid()) { sRecord.usState = devioValue << msgData.fcnt; break; }
				if( boost::iequals(dataAddress, ADD_KIND) &&  msgData.Kind.valid()) { sRecord.usState = devioValue << msgData.Kind; break; }
				if( boost::iequals(dataAddress, ADD_CONFIG) &&  msgData.Config.valid()) { sRecord.usState = devioValue << msgData.Config; break; }
				if( boost::iequals(dataAddress, ADD_HW_ERROR) &&  msgData.HWError.valid()) { sRecord.usState = devioValue << msgData.HWError; break; }
				if( boost::iequals(dataAddress, ADD_FRAME_TIMESTAMP) &&  msgData.FrameTimestamp.valid()) { sRecord.usState = devioValue << msgData.FrameTimestamp; break; }
				if( boost::iequals(dataAddress, ADD_FRAME_COUNTER) &&  msgData.FrameCounter.valid()) { sRecord.usState = devioValue << msgData.FrameCounter; break; }
				if( boost::iequals(dataAddress, ADD_KEEP_ALIVE) &&  msgData.PeriodFrameLife.valid()) { sRecord.usState = devioValue << msgData.PeriodFrameLife; break; }
				if( boost::iequals(dataAddress, ADD_OPERATING_MODE) &&  msgData.OperatingMode.valid()) { sRecord.usState = devioValue << msgData.OperatingMode; break; }
				// ----- Adeunis Temp V4 & Dry Contacts v2 & Comfort V2 -----
				if( boost::iequals(dataAddress, ADD_DOWN_PERIOD) &&  msgData.DownPeriod.valid()) { sRecord.usState = devioValue << msgData.DownPeriod; break; }
				if( boost::iequals(dataAddress, ADD_APP_VERSION_MAJ) &&  msgData.AppVersionMaj.valid()) { sRecord.usState = devioValue << msgData.AppVersionMaj; break; }
				if( boost::iequals(dataAddress, ADD_APP_VERSION_MIN) &&  msgData.AppVersionMin.valid()) { sRecord.usState = devioValue << msgData.AppVersionMin; break; }
				if( boost::iequals(dataAddress, ADD_APP_VERSION_PATCH) &&  msgData.AppVersionPatch.valid()) { sRecord.usState = devioValue << msgData.AppVersionPatch; break; }
				if( boost::iequals(dataAddress, ADD_RTU_VERSION_MAJ) &&  msgData.RtuVersionMaj.valid()) { sRecord.usState = devioValue << msgData.RtuVersionMaj; break; }
				if( boost::iequals(dataAddress, ADD_RTU_VERSION_MIN) &&  msgData.RtuVersionMin.valid()) { sRecord.usState = devioValue << msgData.RtuVersionMin; break; }
				if( boost::iequals(dataAddress, ADD_RTU_VERSION_PATCH) &&  msgData.RtuVersionPatch.valid()) { sRecord.usState = devioValue << msgData.RtuVersionPatch; break; }
				if( boost::iequals(dataAddress, ADD_ALERT_CODE) &&  msgData.AlertCode.valid()) { sRecord.usState = devioValue << msgData.AlertCode; sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM; break; }
				// ----- Adeunis Temp & Dry Contacts & Comfort & Modbus & Analog & Motion-----
				if( boost::iequals(dataAddress, ADD_BATTERY) &&  msgData.Battery.valid()) { sRecord.usState = devioValue << msgData.Battery; break; }
				// ----- Adeunis Temp & Dry Contacts & Analog & Motion-----
				if( boost::iequals(dataAddress, ADD_PERIOD_SENSOR_DATA) &&  msgData.PeriodSensorData.valid()) { sRecord.usState = devioValue << msgData.PeriodSensorData; break; }

				// ----- Adeunis Temp V3-----
				if( boost::iequals(dataAddress, ADD_REDUNDANT_DATA) &&  msgData.RedundantData.valid()) { sRecord.usState = devioValue << msgData.RedundantData; break; }


				// ----- Adeunis Tic & Temp & Comfort & Modbus & Motion-----
				if( boost::iequals(dataAddress, ADD_REPETITIONS_NBR) &&  msgData.RepNbr.valid()) { sRecord.usState = devioValue << msgData.RepNbr; break; }
				if( boost::iequals(dataAddress, ADD_ACQUISITION_PERIOD) &&  msgData.AcquisitionPeriod.valid()) { sRecord.usState = devioValue << msgData.AcquisitionPeriod; break; }
				// ----- Adeunis Dry Contacts & Comfort & Motion-----
				if( boost::iequals(dataAddress, ADD_CURRENT_STATE_TOR1) &&  msgData.CurrentStateTOR1.valid()) { sRecord.usState = devioValue << msgData.CurrentStateTOR1; sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM; break; }
				if( boost::iequals(dataAddress, ADD_CURRENT_STATE_TOR2) &&  msgData.CurrentStateTOR2.valid()) { sRecord.usState = devioValue << msgData.CurrentStateTOR2; sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM; break; }
				if( boost::iequals(dataAddress, ADD_PREVIOUS_STATE_TOR1) &&  msgData.PreviousStateTOR1.valid()) { sRecord.usState = devioValue << msgData.PreviousStateTOR1; break; }
				if( boost::iequals(dataAddress, ADD_PREVIOUS_STATE_TOR2) &&  msgData.PreviousStateTOR2.valid()) { sRecord.usState = devioValue << msgData.PreviousStateTOR2; break; }
				// ----- Adeunis Temp -----
				if( boost::iequals(dataAddress, ADD_INT_SENSOR_ID) &&  msgData.IntSensorId.valid()) { sRecord.usState = devioValue << msgData.IntSensorId; break; }
				if( boost::iequals(dataAddress, ADD_EXT_SENSOR_ID) &&  msgData.ExtSensorId.valid()) { sRecord.usState = devioValue << msgData.ExtSensorId; break; }
				if( boost::iequals(dataAddress, ADD_INT_TEMP) &&  msgData.IntTemp.valid()) { sRecord.usState = devioValue << msgData.IntTemp; break; }
				if( boost::iequals(dataAddress, ADD_INT_TEMP_V3))
				{
					int period = 0;
					PeriodicDataVectorFloat::iterator ii;
					for (ii = msgData.PeriodicDataInt.begin(); ii != msgData.PeriodicDataInt.end(); ++ii)
					{
						if (ii->first.valid())
						{
							if (period == 0 && m_piInterface->canStoreStates())
							{
								json_spirit::mObject::iterator ii;
								json_spirit::mValue states = m_piInterface->retrieveStates(deviceId);
								if (states.type() == json_spirit::obj_type && (ii = states.get_obj().find("config")) != states.get_obj().end())
									period = ii->second.get_int();
							}
							else if (period == 0)
							{
								getPeriodConfig();
								period = m_scansNbr * m_acPeriod;
							}

							time_t ts = ii->first.timestamp() - ii->second * period;

							if (ii->first > -273.0)
							{
								sRecord.sTime.ulTimeT = ts;
								sRecord.usState = devioValue << ii->first;
								if (sRecord.usState == DEVIO_OK)
								{
									sRecord.sValue = devioValue.value();
									DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
								}

								sRecord.usState = DEVIO_NO_OK;
							}
						}
					}
					break;
				}
				if( boost::iequals(dataAddress, ADD_EXT_TEMP) &&  msgData.ExtTemp.valid()) { sRecord.usState = devioValue << msgData.ExtTemp; break; }
				if( boost::iequals(dataAddress, ADD_EXT_TEMP_V3))
				{
					int period = 0;
					PeriodicDataVectorFloat::iterator ii;
					for (ii = msgData.PeriodicDataExt.begin(); ii != msgData.PeriodicDataExt.end(); ++ii)
					{
						if (ii->first.valid())
						{
							if (period == 0 && m_piInterface->canStoreStates())
							{
								json_spirit::mObject::iterator ii;
								json_spirit::mValue states = m_piInterface->retrieveStates(deviceId);
								if (states.type() == json_spirit::obj_type && (ii = states.get_obj().find("config")) != states.get_obj().end())
									period = ii->second.get_int();
							}
							else if (period == 0)
							{
								getPeriodConfig();
								period = m_scansNbr * m_acPeriod;
							}

							time_t ts = ii->first.timestamp() - ii->second * period;

							if (ii->first > -273.0)
							{
								sRecord.sTime.ulTimeT = ts;
								sRecord.usState = devioValue << ii->first;
								if (sRecord.usState == DEVIO_OK)
								{
									sRecord.sValue = devioValue.value();
									DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
								}

								sRecord.usState = DEVIO_NO_OK;
							}
						}
					}
					break;
				}
				if( boost::iequals(dataAddress, ADD_DELTA_P))
				{
					int period = 0;
					PeriodicDataVectorFloat::iterator ii;
					for (ii = msgData.PeriodicDataDeltaP.begin(); ii != msgData.PeriodicDataDeltaP.end(); ++ii)
					{
						if (ii->first.valid())
						{
							if (period == 0 && m_piInterface->canStoreStates())
							{
								json_spirit::mObject::iterator ii;
								json_spirit::mValue states = m_piInterface->retrieveStates(deviceId);
								if (states.type() == json_spirit::obj_type && (ii = states.get_obj().find("deltaPconfig")) != states.get_obj().end())
									period = ii->second.get_int();
							}
							else if (period == 0)
							{
								getPeriodConfig();
								period = m_scansNbr * m_acPeriod;
							}

							time_t ts = ii->first.timestamp() - ii->second * period;

							sRecord.sTime.ulTimeT = ts;
							sRecord.usState = devioValue << ii->first;
							if (sRecord.usState == DEVIO_OK)
							{
								sRecord.sValue = devioValue.value();
								DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
							}

							sRecord.usState = DEVIO_NO_OK;
						}
					}
					break;
				}
				if( boost::iequals(dataAddress, ADD_0_10))
				{
					int period = 0;
					PeriodicDataVectorFloat::iterator ii;
					for (ii = msgData.PeriodicDataInt.begin(); ii != msgData.PeriodicDataInt.end(); ++ii)
					{
						if (ii->first.valid())
						{
							if (period == 0 && m_piInterface->canStoreStates())
							{
								json_spirit::mObject::iterator ii;
								json_spirit::mValue states = m_piInterface->retrieveStates(deviceId);
								if (states.type() == json_spirit::obj_type && (ii = states.get_obj().find("0_10config")) != states.get_obj().end())
									period = ii->second.get_int();
							}
							else if (period == 0)
							{
								getPeriodConfig();
								period = m_scansNbr0_10 * m_acPeriod0_10;
							}

							time_t ts = ii->first.timestamp() - ii->second * period;

							sRecord.sTime.ulTimeT = ts;
							sRecord.usState = devioValue << ii->first;
							if (sRecord.usState == DEVIO_OK)
							{
								sRecord.sValue = devioValue.value();
								DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
							}

							sRecord.usState = DEVIO_NO_OK;
						}
					}
					break;
				}
				if( boost::iequals(dataAddress, ADD_ACQUISITION_PERIOD_0_10) &&  msgData.AcquisitionPeriod0_10.valid()) { sRecord.usState = devioValue << msgData.AcquisitionPeriod0_10; break; }
				if( boost::iequals(dataAddress, ADD_BACKUP_NBR_0_10) &&  msgData.BackupNbr0_10.valid()) { sRecord.usState = devioValue << msgData.BackupNbr0_10; break; }
				if( boost::iequals(dataAddress, ADD_SCAN_NBR_0_10) &&  msgData.ScansNbr0_0.valid()) { sRecord.usState = devioValue << msgData.ScansNbr0_0; break; }
				if( boost::iequals(dataAddress, ADD_ALARM_HIGH_DELTA_P	) &&  msgData.AlarmHighDeltaP.valid()) { sRecord.usState = devioValue << msgData.AlarmHighDeltaP; break; }
				if( boost::iequals(dataAddress, ADD_ALARM_DELTA_P	) &&  msgData.AlarmDeltaP.valid()) { sRecord.usState = devioValue << msgData.AlarmDeltaP; break; }
				if( boost::iequals(dataAddress, ADD_ALARM_HIGH_0_10) &&  msgData.AlarmHigh0_10.valid()) { sRecord.usState = devioValue << msgData.AlarmHigh0_10; break; }
				if( boost::iequals(dataAddress, ADD_ALARM_0_10) &&  msgData.Alarm0_10.valid()) { sRecord.usState = devioValue << msgData.Alarm0_10; break; }

				if( boost::iequals(dataAddress, ADD_OverflowThresholdA) &&  msgData.OverflowThresholdA.valid()) { sRecord.usState = devioValue << msgData.OverflowThresholdA; break; }
				if( boost::iequals(dataAddress, ADD_OverflowThresholdB) &&  msgData.OverflowThresholdB.valid()) { sRecord.usState = devioValue << msgData.OverflowThresholdB; break; }
				if( boost::iequals(dataAddress, ADD_LeakThresholdA) &&  msgData.LeakThresholdA.valid()) { sRecord.usState = devioValue << msgData.LeakThresholdA; break; }
				if( boost::iequals(dataAddress, ADD_LeakThresholdB) &&  msgData.LeakThresholdB.valid()) { sRecord.usState = devioValue << msgData.LeakThresholdB; break; }
				if( boost::iequals(dataAddress, ADD_RegularFlowNbrA) &&  msgData.RegularFlowNbrA.valid()) { sRecord.usState = devioValue << msgData.RegularFlowNbrA; break; }
				if( boost::iequals(dataAddress, ADD_RegularFlowNbrB) &&  msgData.RegularFlowNbrB.valid()) { sRecord.usState = devioValue << msgData.RegularFlowNbrB; break; }
				if( boost::iequals(dataAddress, ADD_FraudScanPeriod1) &&  msgData.FraudScanPeriod1.valid()) { sRecord.usState = devioValue << msgData.FraudScanPeriod1; break; }
				if( boost::iequals(dataAddress, ADD_FraudScanAlarmNbr1) &&  msgData.FraudScanAlarmNbr1.valid()) { sRecord.usState = devioValue << msgData.FraudScanAlarmNbr1; break; }
				if( boost::iequals(dataAddress, ADD_FraudScanPeriod2) &&  msgData.FraudScanPeriod2.valid()) { sRecord.usState = devioValue << msgData.FraudScanPeriod2; break; }
				if( boost::iequals(dataAddress, ADD_FraudScanAlarmNbr2) &&  msgData.FraudScanAlarmNbr2.valid()) { sRecord.usState = devioValue << msgData.FraudScanAlarmNbr2; break; }
				if( boost::iequals(dataAddress, ADD_RedundantDataPulse) &&  msgData.RedundantDataPulse.valid()) { sRecord.usState = devioValue << msgData.RedundantDataPulse; break; }
				if( boost::iequals(dataAddress, ADD_AlarmOverflowA) &&  msgData.AlarmOverflowA.valid()) { sRecord.usState = devioValue << msgData.AlarmOverflowA; break; }
				if( boost::iequals(dataAddress, ADD_AlarmOverflowB) &&  msgData.AlarmOverflowB.valid()) { sRecord.usState = devioValue << msgData.AlarmOverflowB; break; }
				if( boost::iequals(dataAddress, ADD_AlarmFraudA) &&  msgData.AlarmFraudA.valid()) { sRecord.usState = devioValue << msgData.AlarmFraudA; break; }
				if( boost::iequals(dataAddress, ADD_AlarmFraudB) &&  msgData.AlarmFraudB.valid()) { sRecord.usState = devioValue << msgData.AlarmFraudB; break; }
				if( boost::iequals(dataAddress, ADD_AlarmLeakA) &&  msgData.AlarmLeakA.valid()) { sRecord.usState = devioValue << msgData.AlarmLeakA; break; }
				if( boost::iequals(dataAddress, ADD_AlarmLeakB) &&  msgData.AlarmLeakB.valid()) { sRecord.usState = devioValue << msgData.AlarmLeakB; break; }
				if( boost::iequals(dataAddress, ADD_MaxFlowA) &&  msgData.MaxFlowA.valid()) { sRecord.usState = devioValue << msgData.MaxFlowA; break; }
				if( boost::iequals(dataAddress, ADD_MaxFlowB) &&  msgData.MaxFlowB.valid()) { sRecord.usState = devioValue << msgData.MaxFlowB; break; }
				if( boost::iequals(dataAddress, ADD_MinFlowA) &&  msgData.MinFlowA.valid()) { sRecord.usState = devioValue << msgData.MinFlowA; break; }
				if( boost::iequals(dataAddress, ADD_MinFlowB) &&  msgData.MinFlowB.valid()) { sRecord.usState = devioValue << msgData.MinFlowB; break; }
				if( boost::iequals(dataAddress, ADD_AlarmFlowA) &&  msgData.AlarmFlowA.valid()) { sRecord.usState = devioValue << msgData.AlarmFlowA; break; }
				if( boost::iequals(dataAddress, ADD_AlarmFlowB) &&  msgData.AlarmFlowB.valid()) { sRecord.usState = devioValue << msgData.AlarmFlowB; break; }
				if( boost::iequals(dataAddress, ADD_PeriodicDataCounterA))
				{
					int period = 0;
					PeriodicDataVectorUInt::iterator ii;
					for (ii = msgData.PeriodicDataCounterA.begin(); ii != msgData.PeriodicDataCounterA.end(); ++ii)
					{
						if (ii->first.valid())
						{
							if (period == 0 && m_piInterface->canStoreStates())
							{
								json_spirit::mObject::iterator ii;
								json_spirit::mValue states = m_piInterface->retrieveStates(deviceId);
								if (states.type() == json_spirit::obj_type && (ii = states.get_obj().find("config")) != states.get_obj().end())
									period = ii->second.get_int();
							}
							else if (period == 0)
							{
								getPeriodConfig();
								period = m_scansNbr * m_acPeriod;
							}

							time_t ts = ii->first.timestamp() - ii->second * period;

							sRecord.sTime.ulTimeT = ts;
							sRecord.usState = devioValue << ii->first;
							if (sRecord.usState == DEVIO_OK)
							{
								sRecord.sValue = devioValue.value();
								DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
							}

							sRecord.usState = DEVIO_NO_OK;
						}
					}
					break;
				}
				if( boost::iequals(dataAddress, ADD_PeriodicDataCounterB))
				{
					int period = 0;
					PeriodicDataVectorUInt::iterator ii;
					for (ii = msgData.PeriodicDataCounterB.begin(); ii != msgData.PeriodicDataCounterB.end(); ++ii)
					{
						if (ii->first.valid())
						{
							if (period == 0 && m_piInterface->canStoreStates())
							{
								json_spirit::mObject::iterator ii;
								json_spirit::mValue states = m_piInterface->retrieveStates(deviceId);
								if (states.type() == json_spirit::obj_type && (ii = states.get_obj().find("config")) != states.get_obj().end())
									period = ii->second.get_int();
							}
							else if (period == 0)
							{
								getPeriodConfig();
								period = m_scansNbr * m_acPeriod;
							}

							time_t ts = ii->first.timestamp() - ii->second * period;

							sRecord.sTime.ulTimeT = ts;
							sRecord.usState = devioValue << ii->first;
							if (sRecord.usState == DEVIO_OK)
							{
								sRecord.sValue = devioValue.value();
								DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
							}

							sRecord.usState = DEVIO_NO_OK;
						}
					}
					break;
				}
				if( boost::iequals(dataAddress, ADD_LOW_INT_TEMP) &&  msgData.LowIntTemp.valid()) { sRecord.usState = devioValue << msgData.LowIntTemp; break; }
				if( boost::iequals(dataAddress, ADD_LOW_EXT_TEMP) &&  msgData.LowExtTemp.valid()) { sRecord.usState = devioValue << msgData.LowExtTemp; break; }
				if( boost::iequals(dataAddress, ADD_HIGH_INT_TEMP) &&  msgData.HighIntTemp.valid()) { sRecord.usState = devioValue << msgData.HighIntTemp; break; }
				if( boost::iequals(dataAddress, ADD_HIGH_EXT_TEMP) &&  msgData.HighExtTemp.valid()) { sRecord.usState = devioValue << msgData.HighExtTemp; break; }
				if( boost::iequals(dataAddress, ADD_LOW_THRESHOLD_INT_SENSOR) &&  msgData.LowThresholdIntCapteur.valid()) { sRecord.usState = devioValue << msgData.LowThresholdIntCapteur; break; }
				if( boost::iequals(dataAddress, ADD_HIGH_THRESHOLD_INT_SENSOR) &&  msgData.HighThresholdIntCapteur.valid()) { sRecord.usState = devioValue << msgData.HighThresholdIntCapteur; break; }
				if( boost::iequals(dataAddress, ADD_LOW_THRESHOLD_EXT_SENSOR) &&  msgData.LowThresholdExtCapteur.valid()) { sRecord.usState = devioValue << msgData.LowThresholdExtCapteur; break; }
				if( boost::iequals(dataAddress, ADD_HIGH_THRESHOLD_EXT_SENSOR) &&  msgData.HighThresholdExtCapteur.valid()) { sRecord.usState = devioValue << msgData.HighThresholdExtCapteur; break; }
				if( boost::iequals(dataAddress, ADD_HYSTERESIS_LOW_INT_SENSOR) &&  msgData.HysteresisLowIntSensor.valid()) { sRecord.usState = devioValue << msgData.HysteresisLowIntSensor; break; }
				if( boost::iequals(dataAddress, ADD_HYSTERESIS_HIGH_INT_SENSOR) &&  msgData.HysteresisHighIntSensor.valid()) { sRecord.usState = devioValue << msgData.HysteresisHighIntSensor; break; }
				if( boost::iequals(dataAddress, ADD_HYSTERESIS_LOW_EXT_SENSOR) &&  msgData.HysteresisLowExtSensor.valid()) { sRecord.usState = devioValue << msgData.HysteresisLowExtSensor; break; }
				if( boost::iequals(dataAddress, ADD_HYSTERESIS_HIGH_EXT_SENSOR) &&  msgData.HysteresisHighExtSensor.valid()) { sRecord.usState = devioValue << msgData.HysteresisHighExtSensor; break; }
				if( boost::iequals(dataAddress, ADD_SUPERSAMPLING_FACTOR) &&  msgData.SSamplingFactor.valid()) { sRecord.usState = devioValue << msgData.SSamplingFactor; break; }
				if( boost::iequals(dataAddress, ADD_ALARM_LOW_INT_TEMP	) &&  msgData.AlarmLowIntTemp.valid()) { sRecord.usState = devioValue << msgData.AlarmLowIntTemp; break; }
				if( boost::iequals(dataAddress, ADD_ALARM_HIGH_INT_TEMP) &&  msgData.AlarmHighIntTemp.valid()) { sRecord.usState = devioValue << msgData.AlarmHighIntTemp; break; }
				if( boost::iequals(dataAddress, ADD_ALARM_INT_TEMP	) &&  msgData.AlarmIntTemp.valid()) { sRecord.usState = devioValue << msgData.AlarmIntTemp; break; }
				if( boost::iequals(dataAddress, ADD_ALARM_LOW_EXT_TEMP	) &&  msgData.AlarmLowExtTemp.valid()) { sRecord.usState = devioValue << msgData.AlarmLowExtTemp; break; }
				if( boost::iequals(dataAddress, ADD_ALARM_HIGH_EXT_TEMP) &&  msgData.AlarmHighExtTemp.valid()) { sRecord.usState = devioValue << msgData.AlarmHighExtTemp; break; }
				if( boost::iequals(dataAddress, ADD_ALARM_EXT_TEMP	) &&  msgData.AlarmExtTemp.valid()) { sRecord.usState = devioValue << msgData.AlarmExtTemp; break; }
				// ----- Adeunis Dry Contacts -----
				if( boost::iequals(dataAddress, ADD_CMD_OUTPUT) &&  msgData.CmdOutput.valid()) { sRecord.usState = devioValue << msgData.CmdOutput; break; }
				if( boost::iequals(dataAddress, ADD_TYPE_TOR1) &&  msgData.TypeTOR1.valid()) { sRecord.usState = devioValue << msgData.TypeTOR1; break; }
				if( boost::iequals(dataAddress, ADD_TYPE_TOR2) &&  msgData.TypeTOR2.valid()) { sRecord.usState = devioValue << msgData.TypeTOR2; break; }
				if( boost::iequals(dataAddress, ADD_TYPE_TOR3) &&  msgData.TypeTOR3.valid()) { sRecord.usState = devioValue << msgData.TypeTOR3; break; }
				if( boost::iequals(dataAddress, ADD_TYPE_TOR4) &&  msgData.TypeTOR4.valid()) { sRecord.usState = devioValue << msgData.TypeTOR4; break; }
				if( boost::iequals(dataAddress, ADD_CURRENT_STATE_TOR3) &&  msgData.CurrentStateTOR3.valid()) { sRecord.usState = devioValue << msgData.CurrentStateTOR3; break; }
				if( boost::iequals(dataAddress, ADD_CURRENT_STATE_TOR4) &&  msgData.CurrentStateTOR4.valid()) { sRecord.usState = devioValue << msgData.CurrentStateTOR4; break; }
				if( boost::iequals(dataAddress, ADD_PREVIOUS_STATE_TOR3) &&  msgData.PreviousStateTOR3.valid()) { sRecord.usState = devioValue << msgData.PreviousStateTOR3; break; }
				if( boost::iequals(dataAddress, ADD_PREVIOUS_STATE_TOR4) &&  msgData.PreviousStateTOR4.valid()) { sRecord.usState = devioValue << msgData.PreviousStateTOR4; break; }
				if( boost::iequals(dataAddress, ADD_CUSTODY_PERIOD_TOR1) &&  msgData.CustodyPeriodTOR1.valid()) { sRecord.usState = devioValue << msgData.CustodyPeriodTOR1; break; }
				if( boost::iequals(dataAddress, ADD_CUSTODY_PERIOD_TOR2) &&  msgData.CustodyPeriodTOR2.valid()) { sRecord.usState = devioValue << msgData.CustodyPeriodTOR2; break; }
				if( boost::iequals(dataAddress, ADD_CUSTODY_PERIOD_TOR3) &&  msgData.CustodyPeriodTOR3.valid()) { sRecord.usState = devioValue << msgData.CustodyPeriodTOR3; break; }
				if( boost::iequals(dataAddress, ADD_CUSTODY_PERIOD_TOR4) &&  msgData.CustodyPeriodTOR4.valid()) { sRecord.usState = devioValue << msgData.CustodyPeriodTOR4; break; }
				if( boost::iequals(dataAddress, ADD_INFOS_TOR1) &&  msgData.InfosTOR1.valid()) { sRecord.usState = devioValue << msgData.InfosTOR1; break; }
				if( boost::iequals(dataAddress, ADD_INFOS_TOR2) &&  msgData.InfosTOR2.valid()) { sRecord.usState = devioValue << msgData.InfosTOR2; break; }
				if( boost::iequals(dataAddress, ADD_INFOS_TOR3) &&  msgData.InfosTOR3.valid()) { sRecord.usState = devioValue << msgData.InfosTOR3; break; }
				if( boost::iequals(dataAddress, ADD_INFOS_TOR4) &&  msgData.InfosTOR4.valid()) { sRecord.usState = devioValue << msgData.InfosTOR4; break; }
				// ----- Adeunis Tic & Temp V3 & Comfort & Modbus-----
				if( boost::iequals(dataAddress, ADD_ERR_CONFIG) &&  msgData.ErrConfig.valid()) { sRecord.usState = devioValue << msgData.ErrConfig; break; }
				// ----- Adeunis Temp V3-----
				if( boost::iequals(dataAddress, ADD_TWO_CHANNELS) &&  msgData.TwoChannels.valid()) { sRecord.usState = devioValue << msgData.TwoChannels; break; } 
				if( boost::iequals(dataAddress, ADD_ADR) &&  msgData.ADR.valid()) { sRecord.usState = devioValue << msgData.ADR; break; }
				if( boost::iequals(dataAddress, ADD_CNX_MODE) &&  msgData.Mode.valid()) { sRecord.usState = devioValue << msgData.Mode; break; }
				if( boost::iequals(dataAddress, ADD_ISSUE_PERIOD) &&  msgData.IssuePeriod.valid()) { sRecord.usState = devioValue << msgData.IssuePeriod; break; }
				// ----- Adeunis Tic -----
				if( boost::iequals(dataAddress, ADD_ERR_TIC) &&  msgData.ErrTic.valid()) { sRecord.usState = devioValue << msgData.ErrTic; break; }
				if( boost::iequals(dataAddress, ADD_ALARM_SENDING) &&  msgData.AlarmSending.valid()) { sRecord.usState = devioValue << msgData.AlarmSending; break; }
				if( boost::iequals(dataAddress, ADD_ALARM_LABEL) &&  msgData.AlarmLabel.valid()) { sRecord.usState = devioValue << msgData.AlarmLabel; break; }
				if( boost::iequals(dataAddress, ADD_ALARM_VALUE) &&  msgData.AlarmValue.valid()) { sRecord.usState = devioValue << msgData.AlarmValue; break; }
				// ----- Adeunis Comfort -----
				if( boost::iequals(dataAddress, ADD_TEMP) &&  (msgData.Temperature.valid() || msgData.TemperatureMap.size()))
				{
					if(msgData.Temperature.valid())
						sRecord.usState = devioValue << msgData.Temperature;
					else
					{
						for (std::map<time_t, double>::iterator it = msgData.TemperatureMap.begin(); it != msgData.TemperatureMap.end(); ++it)
						{
							sRecord.sTime.ulTimeT = it->first;
							sRecord.usState = devioValue << it->second;
							if (sRecord.usState == DEVIO_OK)
							{
								sRecord.sValue = devioValue.value();
								DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
							}

							sRecord.usState = DEVIO_NO_OK;
						}
					}	
					break;
				}
				if( boost::iequals(dataAddress, ADD_HUM) &&  (msgData.Humidity.valid() || msgData.HumidityMap.size()))
				{
					if(msgData.Humidity.valid())
						sRecord.usState = devioValue << msgData.Humidity;
					else
					{
						for (std::map<time_t, double>::iterator it = msgData.HumidityMap.begin(); it != msgData.HumidityMap.end(); ++it)
						{
							sRecord.sTime.ulTimeT = it->first;
							sRecord.usState = devioValue << it->second;
							if (sRecord.usState == DEVIO_OK)
							{
								sRecord.sValue = devioValue.value();
								DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
							}

							sRecord.usState = DEVIO_NO_OK;
						}
					}
					break;
				}
				if( boost::iequals(dataAddress, ADD_HIGH_TEMP) &&  msgData.TemperatureAlarm.valid()) { sRecord.usState = devioValue << msgData.TemperatureAlarm; break; }
				if( boost::iequals(dataAddress, ADD_HIGH_HUM) &&  msgData.HumidityAlarm.valid()) { sRecord.usState = devioValue << msgData.HumidityAlarm; break; }
				if( boost::iequals(dataAddress, ADD_GLOBAL_COUNTER_TOR1) &&  msgData.GlobalCounterTOR1.valid()) { sRecord.usState = devioValue << msgData.GlobalCounterTOR1; break; }
				if( boost::iequals(dataAddress, ADD_GLOBAL_COUNTER_TOR2) &&  msgData.GlobalCounterTOR2.valid()) { sRecord.usState = devioValue << msgData.GlobalCounterTOR2; break; }
				if( boost::iequals(dataAddress, ADD_INSTANT_COUNTER_TOR1) &&  msgData.InstantCounterTOR1.valid()) { sRecord.usState = devioValue << msgData.InstantCounterTOR1; break; }
				if( boost::iequals(dataAddress, ADD_INSTANT_COUNTER_TOR2) &&  msgData.InstantCounterTOR2.valid()) { sRecord.usState = devioValue << msgData.InstantCounterTOR2; break; }
				if( boost::iequals(dataAddress, ADD_BACKUP_PERIOD) &&  msgData.BackupPeriod.valid()) { sRecord.usState = devioValue << msgData.BackupPeriod; break; }
				if( boost::iequals(dataAddress, ADD_BACKUP_NBR) &&  msgData.BackupNbr.valid()) { sRecord.usState = devioValue << msgData.BackupNbr; break; }
				if( boost::iequals(dataAddress, ADD_SCAN_NBR) &&  msgData.ScansNbr.valid()) { sRecord.usState = devioValue << msgData.ScansNbr; break; }
				// ----- Adeunis Analog -----
				if( boost::iequals(dataAddress, ADD_ALARM_THRESHOLD_A) &&  msgData.AlarmThresholdA.valid()) { sRecord.usState = devioValue << msgData.AlarmThresholdA; break; }
				if( boost::iequals(dataAddress, ADD_ALARM_THRESHOLD_B) &&  msgData.AlarmThresholdB.valid()) { sRecord.usState = devioValue << msgData.AlarmThresholdB; break; }
				if( boost::iequals(dataAddress, ADD_ALARM_TOR_A) &&  msgData.AlarmTORA.valid()) { sRecord.usState = devioValue << msgData.AlarmTORA; break; }
				if( boost::iequals(dataAddress, ADD_ALARM_TOR_B) &&  msgData.AlarmTORB.valid()) { sRecord.usState = devioValue << msgData.AlarmTORB; break; }
				if( boost::iequals(dataAddress, ADD_HIGH_THRESHOLD_A) &&  msgData.HighThresholdA.valid()) { sRecord.usState = devioValue << msgData.HighThresholdA; break; }
				if( boost::iequals(dataAddress, ADD_HIGH_THRESHOLD_B) &&  msgData.HighThresholdB.valid()) { sRecord.usState = devioValue << msgData.HighThresholdB; break; }
				if( boost::iequals(dataAddress, ADD_LOW_THRESHOLD_A) &&  msgData.LowThresholdA.valid()) { sRecord.usState = devioValue << msgData.LowThresholdA; break; }
				if( boost::iequals(dataAddress, ADD_LOW_THRESHOLD_B) &&  msgData.LowThresholdB.valid()) { sRecord.usState = devioValue << msgData.LowThresholdB; break; }
				if( boost::iequals(dataAddress, ADD_HIGH_HYSTERESIS_A) &&  msgData.HighHysteresisA.valid()) { sRecord.usState = devioValue << msgData.HighHysteresisA; break; }
				if( boost::iequals(dataAddress, ADD_HIGH_HYSTERESIS_B) &&  msgData.HighHysteresisB.valid()) { sRecord.usState = devioValue << msgData.HighHysteresisB; break; }
				if( boost::iequals(dataAddress, ADD_LOW_HYSTERESIS_A) &&  msgData.LowHysteresisA.valid()) { sRecord.usState = devioValue << msgData.LowHysteresisA; break; }
				if( boost::iequals(dataAddress, ADD_LOW_HYSTERESIS_B) &&  msgData.LowHysteresisB.valid()) { sRecord.usState = devioValue << msgData.LowHysteresisB; break; }
				if( boost::iequals(dataAddress, ADD_WAITING_PERIOD_A) &&  msgData.WaitingPeriodA.valid()) { sRecord.usState = devioValue << msgData.WaitingPeriodA; break; }
				if( boost::iequals(dataAddress, ADD_WAITING_PERIOD_B) &&  msgData.WaitingPeriodB.valid()) { sRecord.usState = devioValue << msgData.WaitingPeriodB; break; }
				if( boost::iequals(dataAddress, ADD_CONF_SENSOR_A) &&  msgData.ConfSensorA.valid()) { sRecord.usState = devioValue << msgData.ConfSensorA; break; }
				if( boost::iequals(dataAddress, ADD_CONF_SENSOR_B) &&  msgData.ConfSensorB.valid()) { sRecord.usState = devioValue << msgData.ConfSensorB; break; }
				if( boost::iequals(dataAddress, ADD_VALUE_SENSOR_A) &&  msgData.ValueSensorA.valid()) { sRecord.usState = devioValue << msgData.ValueSensorA; break; }
				if( boost::iequals(dataAddress, ADD_VALUE_SENSOR_B) &&  msgData.ValueSensorB.valid()) { sRecord.usState = devioValue << msgData.ValueSensorB; break; }
				// ----- Adeunis Motion -----
				if( boost::iequals(dataAddress, ADD_APP_FLAG_1) &&  msgData.AppFlag1.valid()) { sRecord.usState = devioValue << msgData.AppFlag1; break; }
				if( boost::iequals(dataAddress, ADD_INHIBITION_TIME) &&  msgData.InhibitionTime.valid()) { sRecord.usState = devioValue << msgData.InhibitionTime; break; }
				if( boost::iequals(dataAddress, ADD_DEBOUNCE_DURATION_TOR_1) &&  msgData.DebounceDurationIn1.valid()) { sRecord.usState = devioValue << msgData.DebounceDurationIn1; break; }
				if( boost::iequals(dataAddress, ADD_EVENT_TYPE_TOR_1) &&  msgData.EventTypeIn1.valid()) { sRecord.usState = devioValue << msgData.EventTypeIn1; break; }
				if( boost::iequals(dataAddress, ADD_DEBOUNCE_DURATION_TOR_2) &&  msgData.DebounceDurationIn2.valid()) { sRecord.usState = devioValue << msgData.DebounceDurationIn2; break; }
				if( boost::iequals(dataAddress, ADD_EVENT_TYPE_TOR_2) &&  msgData.EventTypeIn2.valid()) { sRecord.usState = devioValue << msgData.EventTypeIn2; break; }
				if( boost::iequals(dataAddress, ADD_THRESHOLD_TOR_1) &&  msgData.ThresholdIn1.valid()) { sRecord.usState = devioValue << msgData.ThresholdIn1; break; }
				if( boost::iequals(dataAddress, ADD_THRESHOLD_TOR_2) &&  msgData.ThresholdIn2.valid()) { sRecord.usState = devioValue << msgData.ThresholdIn2; break; }
				if( boost::iequals(dataAddress, ADD_PRESENCE_STATE) &&  msgData.PresenceState.valid()) { sRecord.usState = devioValue << msgData.PresenceState; break; }
				if( boost::iequals(dataAddress, ADD_ALARM_DETECTED_PRESENCE) &&  msgData.AlarmDetectedPresence.valid()) { sRecord.usState = devioValue << msgData.AlarmDetectedPresence; break; }
				if( boost::iequals(dataAddress, ADD_ALARM_PRESENCE) &&  msgData.AlarmPresence.valid()) { sRecord.usState = devioValue << msgData.AlarmPresence; break; }
				if( boost::iequals(dataAddress, ADD_ALARM_HIGH_LUM) &&  msgData.AlarmHighLuminosity.valid()) { sRecord.usState = devioValue << msgData.AlarmHighLuminosity; break; }
				if( boost::iequals(dataAddress, ADD_ALARM_LUM) &&  msgData.AlarmLuminosity.valid()) { sRecord.usState = devioValue << msgData.AlarmLuminosity; break; }
				if( boost::iequals(dataAddress, ADD_LUM))
				{
					int period = 0;
					PeriodicDataVectorUShort::iterator ii;
					for (ii = msgData.PeriodicDataLum.begin(); ii != msgData.PeriodicDataLum.end(); ++ii)
					{
						if (ii->first.valid())
						{
							if (period == 0 && m_piInterface->canStoreStates())
							{
								json_spirit::mObject::iterator ii;
								json_spirit::mValue states = m_piInterface->retrieveStates(deviceId);
								if (states.type() == json_spirit::obj_type && (ii = states.get_obj().find("motionConfig")) != states.get_obj().end())
									period = ii->second.get_int();
							}
							else if (period == 0)
							{
								getPeriodConfig();
								period = m_scansNbr * m_acPeriod;
							}

							time_t ts = ii->first.timestamp() - ii->second * period;

							sRecord.sTime.ulTimeT = ts;
							sRecord.usState = devioValue << ii->first;
							if (sRecord.usState == DEVIO_OK)
							{
								sRecord.sValue = devioValue.value();
								DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
							}

							sRecord.usState = DEVIO_NO_OK;
						}
					}
					break;
				}

				if( boost::iequals(dataAddress, ADD_PRESENCE))
				{
					int period = 0;
					PeriodicDataVectorUShort::iterator ii;
					for (ii = msgData.PeriodicDataPresence.begin(); ii != msgData.PeriodicDataPresence.end(); ++ii)
					{
						if (ii->first.valid())
						{
							if (period == 0 && m_piInterface->canStoreStates())
							{
								json_spirit::mObject::iterator ii;
								json_spirit::mValue states = m_piInterface->retrieveStates(deviceId);
								if (states.type() == json_spirit::obj_type && (ii = states.get_obj().find("motionConfig")) != states.get_obj().end())
									period = ii->second.get_int();
							}
							else if (period == 0)
							{
								getPeriodConfig();
								period = m_scansNbr * m_acPeriod;
							}

							time_t ts = ii->first.timestamp() - ii->second * period;

							sRecord.sTime.ulTimeT = ts;
							sRecord.usState = devioValue << ii->first;
							if (sRecord.usState == DEVIO_OK)
							{
								sRecord.sValue = devioValue.value();
								DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
							}

							sRecord.usState = DEVIO_NO_OK;
						}
					}
					break;
				}
				// ----- Adeunis Modbus -----
				if( boost::iequals(dataAddress, ADD_ERR_READ) &&  msgData.ErrRead.valid()) { sRecord.usState = devioValue << msgData.ErrRead; break; }
				if( boost::iequals(dataAddress, ADD_EXT_SUPPLY_TIME) &&  msgData.ExtSupplyTime.valid()) { sRecord.usState = devioValue << msgData.ExtSupplyTime; break; }
				if( boost::iequals(dataAddress, ADD_BUS_TYPE) &&  msgData.BusType.valid()) { sRecord.usState = devioValue << msgData.BusType; break; }
				if( boost::iequals(dataAddress, ADD_STOP_BITES) &&  msgData.StopBits.valid()) { sRecord.usState = devioValue << msgData.StopBits; break; }
				if( boost::iequals(dataAddress, ADD_PARITY) &&  msgData.Parity.valid()) { sRecord.usState = devioValue << msgData.Parity; break; }
				if( boost::iequals(dataAddress, ADD_BAUD_RATE) &&  msgData.BaudRate.valid()) { sRecord.usState = devioValue << msgData.BaudRate; break; }
				if( boost::iequals(dataAddress, ADD_DOWN_FRAME_CODE) &&  msgData.DownFrameCode.valid()) { sRecord.usState = devioValue << msgData.DownFrameCode; break; }
				if (boost::iequals(dataAddress, ADD_REQUEST_STATUS) && msgData.RequestStatus.valid()) { sRecord.usState = devioValue << msgData.RequestStatus; break; }
				else if (msgData.TicFields.size() && boost::regex_search(dataAddress, what, TICFilter)) // données périodiques (Adeunis Tic)
				{
					size_t fieldno = atoi(what.str(1).c_str());
					DevIO::IoT::DecoderAdeunis::MessageData::TICField& field = msgData.TicFields[fieldno - 1];
					std::string format = m_ticFormatList[fieldno - 1].format;

					for (size_t fi = 0; fi < format.size(); ++fi)
					{
						char ftype = tolower(format[fi]);
						if (ftype == 's' && field.shortField.valid())
						{
							sRecord.usState = devioValue << field.shortField;
						}
						else if ((ftype == 'l' || ftype == 'h') && field.longField.valid())
						{
							sRecord.usState = devioValue << field.longField;
						}
						else if (ftype == 'f' && field.floatField.valid())
						{
							sRecord.usState = devioValue << field.floatField;
						}
						else if (ftype == 't' && field.stringField.valid())
						{
							sRecord.usState = devioValue << field.stringField;
						}
					}
					break;
				}
			} while (false);

			if (sRecord.usState == DEVIO_OK)
			{
				sRecord.sValue = devioValue.value();
				DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
				continue;
			}

			USHORT byteNumber = 0;
			MessageKind kind = PeriodicDataModbus;
			if(msgData.regs.size() && decodAddress(dataAddress, byteNumber, kind)) // données périodiques (Adeunis Modbus & Tic)
			{
				if(!boost::iequals(m_model, MODEL_ADEUNIS_TIC) && msgData.Kind != kind)
					continue;

				// Les adresses acceptées sont : ObyteNumber
				std::string decodDataType = "";
				if((object.usType != DEVIO_DATA_BYTE) && (object.usType != DEVIO_DATA_BOOL))
				{
					std::string sParameters((PSZ)object.aucParameters);
					DecodeTools::getDataTypeFromParameters(sParameters, decodDataType);
				}

				if(object.usType == DEVIO_DATA_BYTE && lastOctet >= (unsigned int)byteNumber)
				{
					sRecord.usState = devioValue << msgData.regs[byteNumber];
					if (sRecord.usState == DEVIO_OK)
						sRecord.sValue = devioValue.value();
				}
				else if(((object.usType == DEVIO_DATA_SHORT || 
					object.usType == DEVIO_DATA_USHORT) && lastOctet >= (unsigned int)byteNumber+1))
				{
					DecodeTools::decodeShortData(object, sRecord, msgData.regs[byteNumber], msgData.regs[byteNumber+1], decodDataType);

				}
				else if((object.usType == DEVIO_DATA_LONG || object.usType == DEVIO_DATA_ULONG ||
						object.usType == DEVIO_DATA_FLOAT || object.usType == DEVIO_DATA_DOUBLE||
						object.usType == DEVIO_DATA_INT || object.usType == DEVIO_DATA_UINT) && lastOctet >= (unsigned int)byteNumber+3)
				{
					DecodeTools::decodeLongData(object, sRecord, msgData.regs[byteNumber], msgData.regs[byteNumber+1], 
						msgData.regs[byteNumber+2], msgData.regs[byteNumber+3], decodDataType);
				}
				else if((object.usType == DEVIO_DATA_STRING) && lastOctet >= (unsigned int)byteNumber+(object.sValue.sBuffer.usLengthMax/2)-1)
				{
					//byteNumber - (byteNumber + (object.sValue.sBuffer.usLengthMax/2) -1)
					std::stringstream ss;
					size_t length = (unsigned int)(byteNumber + (object.sValue.sBuffer.usLengthMax/2));
					for (size_t i = byteNumber; i < length; ++i)
					{
						ss << msgData.regs[i];
					}
				
					sRecord.usState = devioValue << ss.str();
					if (sRecord.usState == DEVIO_OK)
						sRecord.sValue = devioValue.value();
				}

				if (sRecord.usState == DEVIO_OK)
					DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
			}
		}
	}
}

bool DecoderAdeunis::decodeModelAdeunisTic(const std::string& model, FormatList& formatList, std::string& endianness)
{
	boost::regex reModel(MODEL_ADEUNIS_TIC
		"(?:-(LE|MLE|MBE|BE))"	// Endianness
		"((?:-(?:[sSlLfF])|-(?:[t|h][0-9]+))+)"	// Msg format
	);
	boost::smatch result;
	if (!boost::regex_match(model, result, reModel))
		return false;

	endianness = result.str(1);
	std::string msgFormat = result.str(2).substr(1);

	while (!msgFormat.empty())
	{
		std::string format;
		size_t p = msgFormat.find('-');
		if (p == std::string::npos)
		{
			format = msgFormat;
			msgFormat = "";
		}
		else
		{
			format = msgFormat.substr(0, p);
			msgFormat.erase(0, p + 1);
		}

		boost::regex reText("t([0-9]+)"), reDate("h([0-9]+)");
		boost::smatch sResult;

		unsigned short asciiLength = 0;
		if (boost::regex_match(format, sResult, reText))
		{
			std::string sLength = sResult.str(1);
			asciiLength = boost::lexical_cast<unsigned short>(sLength);
			format = "t";
		}
		else if (boost::regex_match(format, sResult, reDate))
		{
			std::string sLength = sResult.str(1);
			asciiLength = boost::lexical_cast<unsigned short>(sLength);
			format = "h";
		}

		formatList.push_back(TICFormat(format, asciiLength));
	}

	return true;
}

void DecoderAdeunis::unsolicitedSend(MessageData& msgData, bool realunsoll)
{
	ULONG ulStrLen = 0;
	if(msgData.AlarmLabel.valid() )
		ulStrLen += (ULONG)(std::string(msgData.AlarmLabel).size() * sizeof(USHORT));

	if(msgData.AlarmValue.valid() )
		ulStrLen += (ULONG)(std::string(msgData.AlarmValue).size() * sizeof(USHORT));

	// ADEUNIS TIC
	for (auto it = msgData.TicFields.begin(); it != msgData.TicFields.end(); ++it)
	{
		DevIO::IoT::DecoderAdeunis::MessageData::TICField& field = it->second;
		if (field.stringField.valid())
		{
			std::string sValue = field.stringField;
			ulStrLen += (ULONG)(sValue.size() * sizeof(USHORT));
		}
	}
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
			
			if( msgData.SNR.valid()) // ----- Common Data-----
			{
				object.usType = DEVIO_DATA_DOUBLE;
				object.sValue.d = msgData.SNR;
				object.sTime.ulTimeT = msgData.SNR.timestamp();
				aucAddress += ADD_SNR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.SNR.reset();
				continue;
			}
			if( msgData.LinkQuality.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.LinkQuality;
				object.sTime.ulTimeT = msgData.LinkQuality.timestamp();
				aucAddress += ADD_LNK_QUALITY;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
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
				object.usType = DEVIO_DATA_DOUBLE;
				object.sValue.d = msgData.RSSI;
				object.sTime.ulTimeT = msgData.RSSI.timestamp();
				aucAddress += ADD_RSSI;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.RSSI.reset();
				continue;
			}
			if (msgData.DownlinkAllowed.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.DownlinkAllowed;
				object.sTime.ulTimeT = msgData.DownlinkAllowed.timestamp();
				aucAddress += ADD_DOWNLINK_ALLOWED;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.DownlinkAllowed.reset();
				continue;
			}
			if( msgData.SignalLevel.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.SignalLevel;
				object.sTime.ulTimeT = msgData.SignalLevel.timestamp();
				aucAddress += ADD_SIGNAL_LEVEL;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.SignalLevel.reset();
				continue;
			}
			if( msgData.fcnt.valid())
			{
				object.usType = DEVIO_DATA_UINT;
				object.sValue.ui = msgData.fcnt;
				object.sTime.ulTimeT = msgData.fcnt.timestamp();
				aucAddress += ADD_FCNT;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.fcnt.reset();
				continue;
			}
			if (msgData.Kind.toObject(object, aucAddress, ADD_KIND)) continue;
			if( msgData.HWError.toObject(object, aucAddress, ADD_HW_ERROR)) continue;
			if( msgData.FrameTimestamp.toObject(object, aucAddress, ADD_FRAME_TIMESTAMP)) continue;
			if( msgData.Config.toObject(object, aucAddress, ADD_CONFIG)) continue;
			if( msgData.OperatingMode.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.OperatingMode;
				object.sTime.ulTimeT = msgData.OperatingMode.timestamp();
				aucAddress += ADD_OPERATING_MODE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.OperatingMode.reset();
				continue;
			}
			if( msgData.FrameCounter.valid() )
			{
				object.usType = DEVIO_DATA_USHORT;
				object.sValue.us = msgData.FrameCounter;
				object.sTime.ulTimeT = msgData.FrameCounter.timestamp();
				aucAddress += ADD_FRAME_COUNTER;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.FrameCounter.reset();
				continue;
			}
			if( msgData.PeriodFrameLife.valid() )
			{
				object.usType = DEVIO_DATA_UINT;
				object.sValue.ui = msgData.PeriodFrameLife;
				object.sTime.ulTimeT = msgData.PeriodFrameLife.timestamp();
				aucAddress += ADD_KEEP_ALIVE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.PeriodFrameLife.reset();
				continue;
			}
			if( msgData.DownPeriod.valid() )
			{
				object.usType = DEVIO_DATA_UINT;
				object.sValue.ui = msgData.DownPeriod;
				object.sTime.ulTimeT = msgData.DownPeriod.timestamp();
				aucAddress += ADD_DOWN_PERIOD;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.DownPeriod.reset();
				continue;
			}
			if( msgData.AppVersionMaj.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.AppVersionMaj;
				object.sTime.ulTimeT = msgData.AppVersionMaj.timestamp();
				aucAddress += ADD_APP_VERSION_MAJ;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.AppVersionMaj.reset();
				continue;
			}
			if( msgData.AppVersionMin.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.AppVersionMin;
				object.sTime.ulTimeT = msgData.AppVersionMin.timestamp();
				aucAddress += ADD_APP_VERSION_MIN;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.AppVersionMin.reset();
				continue;
			}
			if( msgData.AppVersionPatch.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.AppVersionPatch;
				object.sTime.ulTimeT = msgData.AppVersionPatch.timestamp();
				aucAddress += ADD_APP_VERSION_PATCH;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.AppVersionPatch.reset();
				continue;
			}
			if( msgData.RtuVersionMaj.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.RtuVersionMaj;
				object.sTime.ulTimeT = msgData.RtuVersionMaj.timestamp();
				aucAddress += ADD_RTU_VERSION_MAJ;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.RtuVersionMaj.reset();
				continue;
			}
			if( msgData.RtuVersionMin.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.RtuVersionMin;
				object.sTime.ulTimeT = msgData.RtuVersionMin.timestamp();
				aucAddress += ADD_RTU_VERSION_MIN;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.RtuVersionMin.reset();
				continue;
			}
			if( msgData.RtuVersionPatch.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.RtuVersionPatch;
				object.sTime.ulTimeT = msgData.RtuVersionPatch.timestamp();
				aucAddress += ADD_RTU_VERSION_PATCH;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.RtuVersionPatch.reset();
				continue;
			}
			if( msgData.AlertCode.valid() )
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.AlertCode;
				object.sTime.ulTimeT = msgData.AlertCode.timestamp();
				aucAddress += ADD_ALERT_CODE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.AlertCode.reset();
				continue;
			}
			if( msgData.Battery.valid())  // ----- Adeunis Temp & Dry Contacts & Comfort & Modbus & Analog & Motion-----
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.Battery;
				object.sTime.ulTimeT = msgData.Battery.timestamp();
				aucAddress += ADD_BATTERY;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Battery.reset();
				continue;
			}
			if( msgData.PeriodSensorData.valid() ) // ----- Adeunis Temp & Dry Contacts & Analog & Motion-----
			{
				object.usType = DEVIO_DATA_UINT;
				object.sValue.ui = msgData.PeriodSensorData;
				object.sTime.ulTimeT = msgData.PeriodSensorData.timestamp();
				aucAddress += ADD_PERIOD_SENSOR_DATA;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.PeriodSensorData.reset();
				continue;
			}
			if( msgData.RedundantData.valid() ) // ----- Adeunis Temp V3-----
			{
				object.usType = DEVIO_DATA_USHORT;
				object.sValue.us = msgData.RedundantData;
				object.sTime.ulTimeT = msgData.RedundantData.timestamp();
				aucAddress += ADD_REDUNDANT_DATA;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.RedundantData.reset();
				continue;
			}
			if( msgData.RepNbr.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.RepNbr;
				object.sTime.ulTimeT = msgData.RepNbr.timestamp();
				aucAddress += ADD_REPETITIONS_NBR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.RepNbr.reset();
				continue;
			}
			if( msgData.AcquisitionPeriod.valid() ) // ----- Adeunis Tic & Temp & Comfort-----
			{
				object.usType = DEVIO_DATA_USHORT;
				object.sValue.us = msgData.AcquisitionPeriod;
				object.sTime.ulTimeT = msgData.AcquisitionPeriod.timestamp();
				aucAddress += ADD_ACQUISITION_PERIOD;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.AcquisitionPeriod.reset();
				continue;
			}
			if( msgData.CurrentStateTOR1.valid()) // ----- Adeunis Dry Contacts & Comfort & Motion-----
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.CurrentStateTOR1;
				object.sTime.ulTimeT = msgData.CurrentStateTOR1.timestamp();
				aucAddress += ADD_CURRENT_STATE_TOR1;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.CurrentStateTOR1.reset();
				continue;
			}
			if( msgData.CurrentStateTOR2.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.CurrentStateTOR2;
				object.sTime.ulTimeT = msgData.CurrentStateTOR2.timestamp();
				aucAddress += ADD_CURRENT_STATE_TOR2;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.CurrentStateTOR2.reset();
				continue;
			}
			if( msgData.PreviousStateTOR1.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.PreviousStateTOR1;
				object.sTime.ulTimeT = msgData.PreviousStateTOR1.timestamp();
				aucAddress += ADD_PREVIOUS_STATE_TOR1;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.PreviousStateTOR1.reset();
				continue;
			}
			if( msgData.PreviousStateTOR2.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.PreviousStateTOR2;
				object.sTime.ulTimeT = msgData.PreviousStateTOR2.timestamp();
				aucAddress += ADD_PREVIOUS_STATE_TOR2;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.PreviousStateTOR2.reset();
				continue;
			}
			if( msgData.HighExtTemp.valid()) // ----- Adeunis Temp -----
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.HighExtTemp;
				object.sTime.ulTimeT = msgData.HighExtTemp.timestamp();
				aucAddress += ADD_HIGH_EXT_TEMP;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.HighExtTemp.reset();
				continue;
			}
			if( msgData.LowExtTemp.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.LowExtTemp;
				object.sTime.ulTimeT = msgData.LowExtTemp.timestamp();
				aucAddress += ADD_LOW_EXT_TEMP;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.LowExtTemp.reset();
				continue;
			}
			if( msgData.HighIntTemp.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.HighIntTemp;
				object.sTime.ulTimeT = msgData.HighIntTemp.timestamp();
				aucAddress += ADD_HIGH_INT_TEMP;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.HighIntTemp.reset();
				continue;
			}
			if( msgData.LowIntTemp.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.LowIntTemp;
				object.sTime.ulTimeT = msgData.LowIntTemp.timestamp();
				aucAddress += ADD_LOW_INT_TEMP;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.LowIntTemp.reset();
				continue;
			}
			if( msgData.IntSensorId.valid() )
			{
				object.usType = DEVIO_DATA_USHORT;
				object.sValue.us = msgData.IntSensorId;
				object.sTime.ulTimeT = msgData.IntSensorId.timestamp();
				aucAddress += ADD_INT_SENSOR_ID;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.IntSensorId.reset();
				continue;
			}
			if( msgData.ExtSensorId.valid() )
			{
				object.usType = DEVIO_DATA_USHORT;
				object.sValue.us = msgData.ExtSensorId;
				object.sTime.ulTimeT = msgData.ExtSensorId.timestamp();
				aucAddress += ADD_EXT_SENSOR_ID;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.ExtSensorId.reset();
				continue;
			}
			if( msgData.IntTemp.valid() )
			{
				object.usType = DEVIO_DATA_FLOAT;
				object.sValue.f = msgData.IntTemp;
				object.sTime.ulTimeT = msgData.IntTemp.timestamp();
				aucAddress += ADD_INT_TEMP;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.IntTemp.reset();
				continue;
			}
			if( msgData.ExtTemp.valid() )
			{
				object.usType = DEVIO_DATA_FLOAT;
				object.sValue.f = msgData.ExtTemp;
				object.sTime.ulTimeT = msgData.ExtTemp.timestamp();
				aucAddress += ADD_EXT_TEMP;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.ExtTemp.reset();
				continue;
			}
			
			if( msgData.HysteresisLowIntSensor.valid() )
			{
				object.usType = DEVIO_DATA_FLOAT;
				object.sValue.f = msgData.HysteresisLowIntSensor;
				object.sTime.ulTimeT = msgData.HysteresisLowIntSensor.timestamp();
				aucAddress += ADD_HYSTERESIS_LOW_INT_SENSOR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.HysteresisLowIntSensor.reset();
				continue;
			}
			if( msgData.HysteresisHighIntSensor.valid() )
			{
				object.usType = DEVIO_DATA_FLOAT;
				object.sValue.f = msgData.HysteresisHighIntSensor;
				object.sTime.ulTimeT = msgData.HysteresisHighIntSensor.timestamp();
				aucAddress += ADD_HYSTERESIS_HIGH_INT_SENSOR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.HysteresisHighIntSensor.reset();
				continue;
			}
			if( msgData.HysteresisLowExtSensor.valid() )
			{
				object.usType = DEVIO_DATA_FLOAT;
				object.sValue.f = msgData.HysteresisLowExtSensor;
				object.sTime.ulTimeT = msgData.HysteresisLowExtSensor.timestamp();
				aucAddress += ADD_HYSTERESIS_LOW_EXT_SENSOR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.HysteresisLowExtSensor.reset();
				continue;
			}
			if( msgData.HysteresisHighExtSensor.valid() )
			{
				object.usType = DEVIO_DATA_FLOAT;
				object.sValue.f = msgData.HysteresisHighExtSensor;
				object.sTime.ulTimeT = msgData.HysteresisHighExtSensor.timestamp();
				aucAddress += ADD_HYSTERESIS_HIGH_EXT_SENSOR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.HysteresisHighExtSensor.reset();
				continue;
			}
			if( msgData.LowThresholdIntCapteur.valid() )
			{
				object.usType = DEVIO_DATA_FLOAT;
				object.sValue.f = msgData.LowThresholdIntCapteur;
				object.sTime.ulTimeT = msgData.LowThresholdIntCapteur.timestamp();
				aucAddress += ADD_LOW_THRESHOLD_INT_SENSOR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.LowThresholdIntCapteur.reset();
				continue;
			}
			if( msgData.HighThresholdIntCapteur.valid() )
			{
				object.usType = DEVIO_DATA_FLOAT;
				object.sValue.f = msgData.HighThresholdIntCapteur;
				object.sTime.ulTimeT = msgData.HighThresholdIntCapteur.timestamp();
				aucAddress += ADD_HIGH_THRESHOLD_INT_SENSOR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.HighThresholdIntCapteur.reset();
				continue;
			}
			if( msgData.LowThresholdExtCapteur.valid() )
			{
				object.usType = DEVIO_DATA_FLOAT;
				object.sValue.f = msgData.LowThresholdExtCapteur;
				object.sTime.ulTimeT = msgData.LowThresholdExtCapteur.timestamp();
				aucAddress += ADD_LOW_THRESHOLD_EXT_SENSOR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.LowThresholdExtCapteur.reset();
				continue;
			}
			if( msgData.HighThresholdExtCapteur.valid() )
			{
				object.usType = DEVIO_DATA_FLOAT;
				object.sValue.f = msgData.HighThresholdExtCapteur;
				object.sTime.ulTimeT = msgData.HighThresholdExtCapteur.timestamp();
				aucAddress += ADD_HIGH_THRESHOLD_EXT_SENSOR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.HighThresholdExtCapteur.reset();
				continue;
			}
			if( msgData.SSamplingFactor.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by= msgData.SSamplingFactor;
				object.sTime.ulTimeT = msgData.SSamplingFactor.timestamp();
				aucAddress += ADD_SUPERSAMPLING_FACTOR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.SSamplingFactor.reset();
				continue;
			}
			if( msgData.CmdOutput.valid()) // ----- Adeunis Dry Contacts -----
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.CmdOutput;
				object.sTime.ulTimeT = msgData.CmdOutput.timestamp();
				aucAddress += ADD_CMD_OUTPUT;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.CmdOutput.reset();
				continue;
			}
			if( msgData.TypeTOR1.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by= msgData.TypeTOR1;
				object.sTime.ulTimeT = msgData.TypeTOR1.timestamp();
				aucAddress += ADD_TYPE_TOR1;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.TypeTOR1.reset();
				continue;
			}
			if( msgData.TypeTOR2.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by= msgData.TypeTOR2;
				object.sTime.ulTimeT = msgData.TypeTOR2.timestamp();
				aucAddress += ADD_TYPE_TOR2;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.TypeTOR2.reset();
				continue;
			}
			if( msgData.TypeTOR3.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by= msgData.TypeTOR3;
				object.sTime.ulTimeT = msgData.TypeTOR3.timestamp();
				aucAddress += ADD_TYPE_TOR3;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.TypeTOR3.reset();
				continue;
			}
			if( msgData.TypeTOR4.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by= msgData.TypeTOR4;
				object.sTime.ulTimeT = msgData.TypeTOR4.timestamp();
				aucAddress += ADD_TYPE_TOR4;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.TypeTOR4.reset();
				continue;
			}
			if( msgData.CustodyPeriodTOR1.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by= msgData.CustodyPeriodTOR1;
				object.sTime.ulTimeT = msgData.CustodyPeriodTOR1.timestamp();
				aucAddress += ADD_CUSTODY_PERIOD_TOR1;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.CustodyPeriodTOR1.reset();
				continue;
			}
			if( msgData.CustodyPeriodTOR2.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by= msgData.CustodyPeriodTOR2;
				object.sTime.ulTimeT = msgData.CustodyPeriodTOR2.timestamp();
				aucAddress += ADD_CUSTODY_PERIOD_TOR2;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.CustodyPeriodTOR2.reset();
				continue;
			}
			if( msgData.CustodyPeriodTOR3.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by= msgData.CustodyPeriodTOR3;
				object.sTime.ulTimeT = msgData.CustodyPeriodTOR3.timestamp();
				aucAddress += ADD_CUSTODY_PERIOD_TOR3;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.CustodyPeriodTOR3.reset();
				continue;
			}
			if( msgData.CustodyPeriodTOR4.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by= msgData.CustodyPeriodTOR4;
				object.sTime.ulTimeT = msgData.CustodyPeriodTOR4.timestamp();
				aucAddress += ADD_CUSTODY_PERIOD_TOR4;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.CustodyPeriodTOR4.reset();
				continue;
			}
			if( msgData.CurrentStateTOR3.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.CurrentStateTOR3;
				object.sTime.ulTimeT = msgData.CurrentStateTOR3.timestamp();
				aucAddress += ADD_CURRENT_STATE_TOR3;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.CurrentStateTOR3.reset();
				continue;
			}
			if( msgData.CurrentStateTOR4.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.CurrentStateTOR4;
				object.sTime.ulTimeT = msgData.CurrentStateTOR4.timestamp();
				aucAddress += ADD_CURRENT_STATE_TOR4;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.CurrentStateTOR4.reset();
				continue;
			}
			if( msgData.PreviousStateTOR3.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.PreviousStateTOR3;
				object.sTime.ulTimeT = msgData.PreviousStateTOR3.timestamp();
				aucAddress += ADD_PREVIOUS_STATE_TOR3;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.PreviousStateTOR3.reset();
				continue;
			}
			if( msgData.PreviousStateTOR4.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.PreviousStateTOR4;
				object.sTime.ulTimeT = msgData.PreviousStateTOR4.timestamp();
				aucAddress += ADD_PREVIOUS_STATE_TOR4;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.PreviousStateTOR4.reset();
				continue;
			}
			if( msgData.InfosTOR1.valid())
			{
				object.usType = DEVIO_DATA_UINT;
				object.sValue.ui = msgData.InfosTOR1;
				object.sTime.ulTimeT = msgData.InfosTOR1.timestamp();
				aucAddress += ADD_INFOS_TOR1;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.InfosTOR1.reset();
				continue;
			}
			if( msgData.InfosTOR2.valid())
			{
				object.usType = DEVIO_DATA_UINT;
				object.sValue.ui = msgData.InfosTOR2;
				object.sTime.ulTimeT = msgData.InfosTOR2.timestamp();
				aucAddress += ADD_INFOS_TOR2;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.InfosTOR2.reset();
				continue;
			}
			if( msgData.InfosTOR3.valid())
			{
				object.usType = DEVIO_DATA_UINT;
				object.sValue.ui = msgData.InfosTOR3;
				object.sTime.ulTimeT = msgData.InfosTOR3.timestamp();
				aucAddress += ADD_INFOS_TOR3;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.InfosTOR3.reset();
				continue;
			}
			if( msgData.InfosTOR4.valid())
			{
				object.usType = DEVIO_DATA_UINT;
				object.sValue.ui = msgData.InfosTOR4;
				object.sTime.ulTimeT = msgData.InfosTOR4.timestamp();
				aucAddress += ADD_INFOS_TOR4;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.InfosTOR4.reset();
				continue;
			}
			if( msgData.ErrConfig.valid()) // ----- Adeunis Tic & Temp V3 & Comfort & Modbus-----
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.ErrConfig;
				object.sTime.ulTimeT = msgData.ErrConfig.timestamp();
				aucAddress += ADD_ERR_CONFIG;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.ErrConfig.reset();
				continue;
			}
			if( msgData.TwoChannels.toObject(object, aucAddress, ADD_TWO_CHANNELS)) // ----- Adeunis Temp V3-----
				continue;
			if( msgData.Mode.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.Mode;
				object.sTime.ulTimeT = msgData.Mode.timestamp();
				aucAddress += ADD_CNX_MODE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Mode.reset();
				continue;
			}
			if( msgData.ADR.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.ADR;
				object.sTime.ulTimeT = msgData.ADR.timestamp();
				aucAddress += ADD_ADR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.ADR.reset();
				continue;
			}
			if( msgData.IssuePeriod.valid())
			{
				object.usType = DEVIO_DATA_UINT;
				object.sValue.ui = msgData.IssuePeriod;
				object.sTime.ulTimeT = msgData.IssuePeriod.timestamp();
				aucAddress += ADD_ISSUE_PERIOD;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.IssuePeriod.reset();
				continue;
			}
			if( msgData.ErrTic.valid()) // ----- Adeunis Tic -----
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.ErrTic;
				object.sTime.ulTimeT = msgData.ErrTic.timestamp();
				aucAddress += ADD_ERR_TIC;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.ErrTic.reset();
				continue;
			}
			if( msgData.AlarmSending.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.AlarmSending;
				object.sTime.ulTimeT = msgData.AlarmSending.timestamp();
				aucAddress += ADD_ALARM_SENDING;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.AlarmSending.reset();
				continue;
			}
			if( msgData.AlarmLabel.valid())
			{
				object.usType = DEVIO_DATA_STRING;
				std::string label = msgData.AlarmLabel;

				object.sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
				object.sValue.sBuffer.usLengthMax = (USHORT)(label.size() *sizeof(USHORT));
				object.sValue.sBuffer.usLength = (USHORT)(label.size() *sizeof(USHORT));
				object.sValue.sBuffer.pvData = pvData;
				pvData += object.sValue.sBuffer.usLengthMax;

				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << label;
				object.sTime.ulTimeT = msgData.AlarmLabel.timestamp();
				aucAddress += ADD_ALARM_LABEL;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.AlarmLabel.reset();
				continue;
			}
			if( msgData.AlarmValue.valid())
			{
				object.usType = DEVIO_DATA_STRING;
				std::string labelValue = msgData.AlarmValue;

				object.sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
				object.sValue.sBuffer.usLengthMax = (USHORT)(labelValue.size() *sizeof(USHORT));
				object.sValue.sBuffer.usLength = (USHORT)(labelValue.size() *sizeof(USHORT));
				object.sValue.sBuffer.pvData = pvData;
				pvData += object.sValue.sBuffer.usLengthMax;

				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << labelValue;
				object.sTime.ulTimeT = msgData.AlarmValue.timestamp();
				aucAddress += ADD_ALARM_VALUE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.AlarmValue.reset();
				continue;
			}
			if( msgData.Temperature.valid()) // ----- Adeunis Comfort -----
			{
				object.usType = DEVIO_DATA_DOUBLE;
				object.sValue.d = msgData.Temperature;
				object.sTime.ulTimeT = msgData.Temperature.timestamp();
				aucAddress += ADD_TEMP;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Temperature.reset();
				continue;
			}
			if( msgData.Humidity.valid())
			{
				object.usType = DEVIO_DATA_DOUBLE;
				object.sValue.d = msgData.Humidity;
				object.sTime.ulTimeT = msgData.Humidity.timestamp();
				aucAddress += ADD_HUM;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Humidity.reset();
				continue;
			}
			if( msgData.TemperatureAlarm.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.TemperatureAlarm;
				object.sTime.ulTimeT = msgData.TemperatureAlarm.timestamp();
				aucAddress += ADD_HIGH_TEMP;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.TemperatureAlarm.reset();
				continue;
			}
			if( msgData.HumidityAlarm.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.HumidityAlarm;
				object.sTime.ulTimeT = msgData.HumidityAlarm.timestamp();
				aucAddress += ADD_HIGH_HUM;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.HumidityAlarm.reset();
				continue;
			}
			if( msgData.GlobalCounterTOR1.valid() )
			{
				object.usType = DEVIO_DATA_UINT;
				object.sValue.ui = msgData.GlobalCounterTOR1;
				object.sTime.ulTimeT = msgData.GlobalCounterTOR1.timestamp();
				aucAddress += ADD_GLOBAL_COUNTER_TOR1;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.GlobalCounterTOR1.reset();
				continue;
			}
			if( msgData.GlobalCounterTOR2.valid() )
			{
				object.usType = DEVIO_DATA_UINT;
				object.sValue.ui = msgData.GlobalCounterTOR2;
				object.sTime.ulTimeT = msgData.GlobalCounterTOR2.timestamp();
				aucAddress += ADD_GLOBAL_COUNTER_TOR2;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.GlobalCounterTOR2.reset();
				continue;
			}
			if( msgData.InstantCounterTOR1.valid() )
			{
				object.usType = DEVIO_DATA_UINT;
				object.sValue.ui = msgData.InstantCounterTOR1;
				object.sTime.ulTimeT = msgData.InstantCounterTOR1.timestamp();
				aucAddress += ADD_INSTANT_COUNTER_TOR1;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.InstantCounterTOR1.reset();
				continue;
			}
			if( msgData.InstantCounterTOR2.valid() )
			{
				object.usType = DEVIO_DATA_UINT;
				object.sValue.ui = msgData.InstantCounterTOR2;
				object.sTime.ulTimeT = msgData.InstantCounterTOR2.timestamp();
				aucAddress += ADD_INSTANT_COUNTER_TOR2;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.InstantCounterTOR2.reset();
				continue;
			}
			if( msgData.BackupPeriod.valid())
			{
				object.usType = DEVIO_DATA_UINT;
				object.sValue.ui = msgData.BackupPeriod;
				object.sTime.ulTimeT = msgData.BackupPeriod.timestamp();
				aucAddress += ADD_BACKUP_PERIOD;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.BackupPeriod.reset();
				continue;
			}
			if( msgData.BackupNbr.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				object.sValue.us = msgData.BackupNbr;
				object.sTime.ulTimeT = msgData.BackupNbr.timestamp();
				aucAddress += ADD_BACKUP_NBR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.BackupNbr.reset();
				continue;
			}
			if( msgData.ScansNbr.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				object.sValue.us = msgData.ScansNbr;
				object.sTime.ulTimeT = msgData.ScansNbr.timestamp();
				aucAddress += ADD_SCAN_NBR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.ScansNbr.reset();
				continue;
			}
			if( msgData.ErrRead.valid()) // ----- Adeunis Modbus -----
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.ErrRead;
				object.sTime.ulTimeT = msgData.ErrRead.timestamp();
				aucAddress += ADD_ERR_READ;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.ErrRead.reset();
				continue;
			}
			if( msgData.ExtSupplyTime.valid())
			{
				object.usType = DEVIO_DATA_UINT;
				object.sValue.ui = msgData.ExtSupplyTime;
				object.sTime.ulTimeT = msgData.ExtSupplyTime.timestamp();
				aucAddress += ADD_EXT_SUPPLY_TIME;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.ExtSupplyTime.reset();
				continue;
			}
			if( msgData.BusType.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by= msgData.BusType;
				object.sTime.ulTimeT = msgData.BusType.timestamp();
				aucAddress += ADD_BUS_TYPE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.BusType.reset();
				continue;
			}
			if( msgData.StopBits.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by= msgData.StopBits;
				object.sTime.ulTimeT = msgData.StopBits.timestamp();
				aucAddress += ADD_STOP_BITES;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.StopBits.reset();
				continue;
			}
			if( msgData.Parity.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by= msgData.Parity;
				object.sTime.ulTimeT = msgData.Parity.timestamp();
				aucAddress += ADD_PARITY;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Parity.reset();
				continue;
			}
			if( msgData.BaudRate.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by= msgData.BaudRate;
				object.sTime.ulTimeT = msgData.BaudRate.timestamp();
				aucAddress += ADD_BAUD_RATE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.BaudRate.reset();
				continue;
			}
			if( msgData.DownFrameCode.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by= msgData.DownFrameCode;
				object.sTime.ulTimeT = msgData.DownFrameCode.timestamp();
				aucAddress += ADD_DOWN_FRAME_CODE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.DownFrameCode.reset();
				continue;
			}
			if( msgData.RequestStatus.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by= msgData.RequestStatus;
				object.sTime.ulTimeT = msgData.RequestStatus.timestamp();
				aucAddress += ADD_REQUEST_STATUS;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.RequestStatus.reset();
				continue;
			}

			bool ok = false;
			// Temp v3: PeriodicDataInt
			PeriodicDataVectorFloat::reverse_iterator ii;
			for (ii = msgData.PeriodicDataInt.rbegin(); ii != msgData.PeriodicDataInt.rend(); ++ii)
			{
				if (ii->second != 0 || !ii->first.valid())
					continue;

				object.usType = DEVIO_DATA_FLOAT;
				object.sValue.f = ii->first;
				object.sTime.ulTimeT = ii->first.timestamp();
				aucAddress += ADD_INT_TEMP_V3;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				ok = true;
				break;
			}
			if (ok)
			{
				msgData.PeriodicDataInt.clear();
				continue;
			}

			ok = false;
			for (ii = msgData.PeriodicDataExt.rbegin(); ii != msgData.PeriodicDataExt.rend(); ++ii)
			{
				if (ii->second != 0 || !ii->first.valid())
					continue;

				object.usType = DEVIO_DATA_FLOAT;
				object.sValue.f = ii->first;
				object.sTime.ulTimeT = ii->first.timestamp();
				aucAddress += ADD_EXT_TEMP_V3;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				ok = true;
				break;
			}
			if (ok)
			{
				msgData.PeriodicDataExt.clear();
				continue;
			}

			if (msgData.AlarmHighIntTemp.toObject(object, aucAddress, ADD_ALARM_HIGH_INT_TEMP)) continue;
			if (msgData.AlarmLowIntTemp.toObject(object, aucAddress, ADD_ALARM_LOW_INT_TEMP)) continue;
			if (msgData.AlarmIntTemp.toObject(object, aucAddress, ADD_ALARM_INT_TEMP)) continue;
			if (msgData.AlarmHighExtTemp.toObject(object, aucAddress, ADD_ALARM_HIGH_EXT_TEMP)) continue;
			if (msgData.AlarmLowExtTemp.toObject(object, aucAddress, ADD_ALARM_LOW_EXT_TEMP)) continue;
			if (msgData.AlarmExtTemp.toObject(object, aucAddress, ADD_ALARM_EXT_TEMP)) continue;

			ok = false;
			for (ii = msgData.PeriodicDataDeltaP.rbegin(); ii != msgData.PeriodicDataDeltaP.rend(); ++ii)
			{
				if (ii->second != 0 || !ii->first.valid())
					continue;

				object.usType = DEVIO_DATA_FLOAT;
				object.sValue.f = ii->first;
				object.sTime.ulTimeT = ii->first.timestamp();
				aucAddress += ADD_DELTA_P;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				ok = true;
				break;
			}
			if (ok)
			{
				msgData.PeriodicDataDeltaP.clear();
				continue;
			}

			ok = false;
			for (ii = msgData.PeriodicData0_10.rbegin(); ii != msgData.PeriodicData0_10.rend(); ++ii)
			{
				if (ii->second != 0 || !ii->first.valid())
					continue;

				object.usType = DEVIO_DATA_FLOAT;
				object.sValue.f = ii->first;
				object.sTime.ulTimeT = ii->first.timestamp();
				aucAddress += ADD_0_10;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				ok = true;
				break;
			}
			if (ok)
			{
				msgData.PeriodicData0_10.clear();
				continue;
			}

			if (msgData.AlarmHighDeltaP.toObject(object, aucAddress, ADD_ALARM_HIGH_DELTA_P)) continue;
			if (msgData.AlarmDeltaP.toObject(object, aucAddress, ADD_ALARM_DELTA_P)) continue;
			if (msgData.AlarmHigh0_10.toObject(object, aucAddress, ADD_ALARM_HIGH_0_10)) continue;
			if (msgData.Alarm0_10.toObject(object, aucAddress, ADD_ALARM_0_10)) continue;

			if (msgData.OverflowThresholdA.toObject(object, aucAddress, ADD_OverflowThresholdA)) continue;
			if (msgData.OverflowThresholdB.toObject(object, aucAddress, ADD_OverflowThresholdB)) continue;
			if (msgData.LeakThresholdA.toObject(object, aucAddress, ADD_LeakThresholdA)) continue;
			if (msgData.LeakThresholdB.toObject(object, aucAddress, ADD_LeakThresholdB)) continue;
			if (msgData.RegularFlowNbrA.toObject(object, aucAddress, ADD_RegularFlowNbrA)) continue;
			if (msgData.RegularFlowNbrB.toObject(object, aucAddress, ADD_RegularFlowNbrB)) continue;
			if (msgData.FraudScanPeriod1.toObject(object, aucAddress, ADD_FraudScanPeriod1)) continue;
			if (msgData.FraudScanAlarmNbr1.toObject(object, aucAddress, ADD_FraudScanAlarmNbr1)) continue;
			if (msgData.FraudScanPeriod2.toObject(object, aucAddress, ADD_FraudScanPeriod2)) continue;
			if (msgData.FraudScanAlarmNbr2.toObject(object, aucAddress, ADD_FraudScanAlarmNbr2)) continue;
			if (msgData.RedundantDataPulse.toObject(object, aucAddress, ADD_RedundantDataPulse)) continue;
			if (msgData.AlarmOverflowA.toObject(object, aucAddress, ADD_AlarmOverflowA)) continue;
			if (msgData.AlarmOverflowB.toObject(object, aucAddress, ADD_AlarmOverflowB)) continue;
			if (msgData.AlarmFraudA.toObject(object, aucAddress, ADD_AlarmFraudA)) continue;
			if (msgData.AlarmFraudB.toObject(object, aucAddress, ADD_AlarmFraudB)) continue;
			if (msgData.AlarmLeakA.toObject(object, aucAddress, ADD_AlarmLeakA)) continue;
			if (msgData.AlarmLeakB.toObject(object, aucAddress, ADD_AlarmLeakB)) continue;
			if (msgData.MaxFlowA.toObject(object, aucAddress, ADD_MaxFlowA)) continue;
			if (msgData.MaxFlowB.toObject(object, aucAddress, ADD_MaxFlowB)) continue;
			if (msgData.MinFlowA.toObject(object, aucAddress, ADD_MinFlowA)) continue;
			if (msgData.MinFlowB.toObject(object, aucAddress, ADD_MinFlowB)) continue;
			if (msgData.AlarmFlowA.toObject(object, aucAddress, ADD_AlarmFlowA)) continue;
			if (msgData.AlarmFlowB.toObject(object, aucAddress, ADD_AlarmFlowB)) continue;

			ok = false;
			PeriodicDataVectorUInt::reverse_iterator ii2;
			for (ii2 = msgData.PeriodicDataCounterA.rbegin(); ii2 != msgData.PeriodicDataCounterA.rend(); ++ii2)
			{
				if (ii2->second != 0 || !ii2->first.valid())
					continue;

				object.usType = DEVIO_DATA_UINT;
				object.sValue.ui = ii2->first;
				object.sTime.ulTimeT = ii2->first.timestamp();
				aucAddress += ADD_PeriodicDataCounterA;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				ok = true;
				break;
			}
			if (ok)
			{
				msgData.PeriodicDataCounterA.clear();
				continue;
			}

			ok = false;
			for (ii2 = msgData.PeriodicDataCounterB.rbegin(); ii2 != msgData.PeriodicDataCounterB.rend(); ++ii2)
			{
				if (ii2->second != 0 || !ii2->first.valid())
					continue;

				object.usType = DEVIO_DATA_UINT;
				object.sValue.ui = ii2->first;
				object.sTime.ulTimeT = ii2->first.timestamp();
				aucAddress += ADD_PeriodicDataCounterB;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				ok = true;
				break;
			}
			if (ok)
			{
				msgData.PeriodicDataCounterB.clear();
				continue;
			}

			if( msgData.ConfSensorA.valid())  // ----- Adeunis Analog-----
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.ConfSensorA;
				object.sTime.ulTimeT = msgData.ConfSensorA.timestamp();
				aucAddress += ADD_CONF_SENSOR_A;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.ConfSensorA.reset();
				continue;
			}
			if( msgData.ConfSensorB.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.ConfSensorB;
				object.sTime.ulTimeT = msgData.ConfSensorB.timestamp();
				aucAddress += ADD_CONF_SENSOR_B;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.ConfSensorB.reset();
				continue;
			}
			if( msgData.WaitingPeriodA.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.WaitingPeriodA;
				object.sTime.ulTimeT = msgData.WaitingPeriodA.timestamp();
				aucAddress += ADD_WAITING_PERIOD_A;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.WaitingPeriodA.reset();
				continue;
			}
			if( msgData.WaitingPeriodB.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.WaitingPeriodB;
				object.sTime.ulTimeT = msgData.WaitingPeriodB.timestamp();
				aucAddress += ADD_WAITING_PERIOD_B;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.WaitingPeriodB.reset();
				continue;
			}
			if( msgData.AlarmTORA.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.AlarmTORA;
				object.sTime.ulTimeT = msgData.AlarmTORA.timestamp();
				aucAddress += ADD_ALARM_TOR_A;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.AlarmTORA.reset();
				continue;
			}
			if( msgData.AlarmTORB.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.AlarmTORB;
				object.sTime.ulTimeT = msgData.AlarmTORB.timestamp();
				aucAddress += ADD_ALARM_TOR_B;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.AlarmTORB.reset();
				continue;
			}
			if( msgData.AlarmThresholdA.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.AlarmThresholdA;
				object.sTime.ulTimeT = msgData.AlarmThresholdA.timestamp();
				aucAddress += ADD_ALARM_THRESHOLD_A;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.AlarmThresholdA.reset();
				continue;
			}
			if( msgData.AlarmThresholdB.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.AlarmThresholdB;
				object.sTime.ulTimeT = msgData.AlarmThresholdB.timestamp();
				aucAddress += ADD_ALARM_THRESHOLD_B;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.AlarmThresholdB.reset();
				continue;
			}
			if( msgData.HighThresholdA.valid())
			{
				object.usType = DEVIO_DATA_UINT;
				object.sValue.ui = msgData.HighThresholdA;
				object.sTime.ulTimeT = msgData.HighThresholdA.timestamp();
				aucAddress += ADD_HIGH_THRESHOLD_A;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.HighThresholdA.reset();
				continue;
			}
			if( msgData.HighThresholdB.valid())
			{
				object.usType = DEVIO_DATA_UINT;
				object.sValue.ui = msgData.HighThresholdB;
				object.sTime.ulTimeT = msgData.HighThresholdB.timestamp();
				aucAddress += ADD_HIGH_THRESHOLD_B;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.HighThresholdB.reset();
				continue;
			}
			if( msgData.LowThresholdA.valid())
			{
				object.usType = DEVIO_DATA_UINT;
				object.sValue.ui = msgData.LowThresholdA;
				object.sTime.ulTimeT = msgData.LowThresholdA.timestamp();
				aucAddress += ADD_LOW_THRESHOLD_A;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.LowThresholdA.reset();
				continue;
			}
			if( msgData.LowThresholdB.valid())
			{
				object.usType = DEVIO_DATA_UINT;
				object.sValue.ui = msgData.LowThresholdB;
				object.sTime.ulTimeT = msgData.LowThresholdB.timestamp();
				aucAddress += ADD_LOW_THRESHOLD_B;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.LowThresholdB.reset();
				continue;
			}
			if( msgData.HighHysteresisA.valid())
			{
				object.usType = DEVIO_DATA_UINT;
				object.sValue.ui = msgData.HighHysteresisA;
				object.sTime.ulTimeT = msgData.HighHysteresisA.timestamp();
				aucAddress += ADD_HIGH_HYSTERESIS_A;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.HighHysteresisA.reset();
				continue;
			}
			if( msgData.HighHysteresisB.valid())
			{
				object.usType = DEVIO_DATA_UINT;
				object.sValue.ui = msgData.HighHysteresisB;
				object.sTime.ulTimeT = msgData.HighHysteresisB.timestamp();
				aucAddress += ADD_HIGH_HYSTERESIS_B;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.HighHysteresisB.reset();
				continue;
			}
			if( msgData.LowHysteresisA.valid())
			{
				object.usType = DEVIO_DATA_UINT;
				object.sValue.ui = msgData.LowHysteresisA;
				object.sTime.ulTimeT = msgData.LowHysteresisA.timestamp();
				aucAddress += ADD_LOW_HYSTERESIS_A;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.LowHysteresisA.reset();
				continue;
			}
			if( msgData.LowHysteresisB.valid())
			{
				object.usType = DEVIO_DATA_UINT;
				object.sValue.ui = msgData.LowHysteresisB;
				object.sTime.ulTimeT = msgData.LowHysteresisB.timestamp();
				aucAddress += ADD_LOW_HYSTERESIS_B;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.LowHysteresisB.reset();
				continue;
			}
			if( msgData.ValueSensorA.valid())
			{
				object.usType = DEVIO_DATA_UINT;
				object.sValue.ui = msgData.ValueSensorA;
				object.sTime.ulTimeT = msgData.ValueSensorA.timestamp();
				aucAddress += ADD_VALUE_SENSOR_A;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.ValueSensorA.reset();
				continue;
			}
			if( msgData.ValueSensorB.valid())
			{
				object.usType = DEVIO_DATA_UINT;
				object.sValue.ui = msgData.ValueSensorB;
				object.sTime.ulTimeT = msgData.ValueSensorB.timestamp();
				aucAddress += ADD_VALUE_SENSOR_B;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.ValueSensorB.reset();
				continue;
			}
			if( msgData.AppFlag1.valid()) // ----- Adeunis Motion-----
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.AppFlag1;
				object.sTime.ulTimeT = msgData.AppFlag1.timestamp();
				aucAddress += ADD_APP_FLAG_1;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.AppFlag1.reset();
				continue;
			}
			if( msgData.PresenceState.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.PresenceState;
				object.sTime.ulTimeT = msgData.PresenceState.timestamp();
				aucAddress += ADD_PRESENCE_STATE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.PresenceState.reset();
				continue;
			}
			if( msgData.AlarmDetectedPresence.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.AlarmDetectedPresence;
				object.sTime.ulTimeT = msgData.AlarmDetectedPresence.timestamp();
				aucAddress += ADD_ALARM_DETECTED_PRESENCE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.AlarmDetectedPresence.reset();
				continue;
			}
			if( msgData.AlarmHighLuminosity.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.AlarmHighLuminosity;
				object.sTime.ulTimeT = msgData.AlarmHighLuminosity.timestamp();
				aucAddress += ADD_ALARM_HIGH_LUM;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.AlarmHighLuminosity.reset();
				continue;
			}

			if( msgData.InhibitionTime.valid())
			{
				object.usType = DEVIO_DATA_UINT;
				object.sValue.ui = msgData.InhibitionTime;
				object.sTime.ulTimeT = msgData.InhibitionTime.timestamp();
				aucAddress += ADD_INHIBITION_TIME;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.InhibitionTime.reset();
				continue;
			}
			if( msgData.DebounceDurationIn1.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.DebounceDurationIn1;
				object.sTime.ulTimeT = msgData.DebounceDurationIn1.timestamp();
				aucAddress += ADD_DEBOUNCE_DURATION_TOR_1;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.DebounceDurationIn1.reset();
				continue;
			}
			if( msgData.EventTypeIn1.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.EventTypeIn1;
				object.sTime.ulTimeT = msgData.EventTypeIn1.timestamp();
				aucAddress += ADD_EVENT_TYPE_TOR_1;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.EventTypeIn1.reset();
				continue;
			}
			if( msgData.DebounceDurationIn2.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.DebounceDurationIn2;
				object.sTime.ulTimeT = msgData.DebounceDurationIn2.timestamp();
				aucAddress += ADD_DEBOUNCE_DURATION_TOR_2;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.DebounceDurationIn2.reset();
				continue;
			}
			if( msgData.EventTypeIn2.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.EventTypeIn2;
				object.sTime.ulTimeT = msgData.EventTypeIn1.timestamp();
				aucAddress += ADD_EVENT_TYPE_TOR_2;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.EventTypeIn2.reset();
				continue;
			}
			if( msgData.ThresholdIn1.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				object.sValue.us = msgData.ThresholdIn1;
				object.sTime.ulTimeT = msgData.ThresholdIn1.timestamp();
				aucAddress += ADD_THRESHOLD_TOR_1;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.ThresholdIn1.reset();
				continue;
			}
			if( msgData.ThresholdIn2.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				object.sValue.us = msgData.ThresholdIn2;
				object.sTime.ulTimeT = msgData.ThresholdIn2.timestamp();
				aucAddress += ADD_THRESHOLD_TOR_2;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.ThresholdIn2.reset();
				continue;
			}
			if( msgData.AlarmPresence.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				object.sValue.us = msgData.AlarmPresence;
				object.sTime.ulTimeT = msgData.AlarmPresence.timestamp();
				aucAddress += ADD_ALARM_PRESENCE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.AlarmPresence.reset();
				continue;
			}
			if( msgData.AlarmLuminosity.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				object.sValue.us = msgData.AlarmLuminosity;
				object.sTime.ulTimeT = msgData.AlarmLuminosity.timestamp();
				aucAddress += ADD_ALARM_LUM;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.AlarmLuminosity.reset();
				continue;
			}
			ok = false;
			PeriodicDataVectorUShort::reverse_iterator ii3;
			for (ii3 = msgData.PeriodicDataPresence.rbegin(); ii3 != msgData.PeriodicDataPresence.rend(); ++ii3)
			{
				if (ii3->second != 0 || !ii3->first.valid())
					continue;

				object.usType = DEVIO_DATA_USHORT;
				object.sValue.us = ii3->first;
				object.sTime.ulTimeT = ii3->first.timestamp();
				aucAddress += ADD_PRESENCE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				ok = true;
				break;
			}
			if (ok)
			{
				msgData.PeriodicDataPresence.clear();
				continue;
			}

			for (ii3 = msgData.PeriodicDataLum.rbegin(); ii3 != msgData.PeriodicDataLum.rend(); ++ii3)
			{
				if (ii3->second != 0 || !ii3->first.valid())
					continue;

				object.usType = DEVIO_DATA_USHORT;
				object.sValue.us = ii3->first;
				object.sTime.ulTimeT = ii3->first.timestamp();
				aucAddress += ADD_LUM;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				ok = true;
				break;
			}
			if (ok)
			{
				msgData.PeriodicDataLum.clear();
				continue;
			}

			// ADEUNIS TIC
			for (auto ii4 = msgData.TicFields.begin(); ii4 != msgData.TicFields.end(); ++ii4)
			{
				DevIO::IoT::DecoderAdeunis::MessageData::TICField& field = ii4->second;
				std::string ftype = m_ticFormatList[ii4->first].format;

				std::ostringstream oss;
				oss << aucAddress << "LABEL-" << ii4->first + 1;

				if (ftype == "f" && field.floatField.valid())
				{
					pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT;
					pSrvRead->sObject[usCmp].usState = DEVIO_OK;
					pSrvRead->sObject[usCmp].usType = DEVIO_DATA_FLOAT;
					pSrvRead->sObject[usCmp].sValue.f = field.floatField;
					pSrvRead->sObject[usCmp].sTime.ulTimeT = field.floatField.timestamp();
					field.floatField.reset();
					strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), oss.str().c_str());
				}
				else if ((ftype == "l" || ftype == "h" )&& field.longField.valid())
				{
					pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT;
					pSrvRead->sObject[usCmp].usState = DEVIO_OK;
					pSrvRead->sObject[usCmp].usType = DEVIO_DATA_LONG;
					pSrvRead->sObject[usCmp].sValue.l = field.longField;
					pSrvRead->sObject[usCmp].sTime.ulTimeT = field.longField.timestamp();
					field.longField.reset();
					strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), oss.str().c_str());
				}
				else if (ftype == "s" && field.shortField.valid())
				{
					pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT;
					pSrvRead->sObject[usCmp].usState = DEVIO_OK;
					pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
					pSrvRead->sObject[usCmp].sValue.us = field.shortField;
					pSrvRead->sObject[usCmp].sTime.ulTimeT = field.shortField.timestamp();
					field.shortField.reset();
					strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), oss.str().c_str());
				}
				else if (ftype == "t" && field.stringField.valid())
				{
					pSrvRead->sObject[usCmp].usType = DEVIO_DATA_STRING;
					std::string sValue = field.stringField;

					pSrvRead->sObject[usCmp].sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
					pSrvRead->sObject[usCmp].sValue.sBuffer.usLengthMax = (USHORT)(sValue.size() * sizeof(USHORT));
					pSrvRead->sObject[usCmp].sValue.sBuffer.usLength = (USHORT)(sValue.size() * sizeof(USHORT));
					pSrvRead->sObject[usCmp].sValue.sBuffer.pvData = pvData;
					pvData += pSrvRead->sObject[usCmp].sValue.sBuffer.usLengthMax;

					DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(pSrvRead->sObject[usCmp].usType), pSrvRead->sObject[usCmp].sValue);
					pSrvRead->sObject[usCmp].usState = devioValue << sValue;
					pSrvRead->sObject[usCmp].sTime.ulTimeT = field.stringField.timestamp();
					strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), oss.str().c_str());
				}
				++usCmp;
				ok = true;
			}
			if (ok)
			{
				msgData.TicFields.clear();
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
void DecoderAdeunis::SendUnsollData(std::string parameter)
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

#define SET_HISTORICAL_RECORD_ALARM(address, type, param)						\
	do { \
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) ); \
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + address; \
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);\
		devioHistoRecord.usObjectType = type; \
		devioHistoRecord.sValue.ui = (UINT)lastValidMsgData.param; \
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.param.timestamp(); \
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_ALARM; \
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord ); \
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE; \
	} while(0)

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

	// ----- Common Data-----
	if( lastValidMsgData.SNR.valid()) SET_HISTORICAL_RECORD_D(ADD_SNR, SNR);
	if( lastValidMsgData.LinkQuality.valid()) SET_HISTORICAL_RECORD(ADD_LNK_QUALITY, DEVIO_DATA_BYTE, LinkQuality);
	if( lastValidMsgData.SeqNumber.valid()) SET_HISTORICAL_RECORD(ADD_SEQUENCE_NUMBER, DEVIO_DATA_ULONG, SeqNumber);
	if( lastValidMsgData.RSSI.valid()) SET_HISTORICAL_RECORD_D(ADD_RSSI, RSSI);
	if( lastValidMsgData.DownlinkAllowed.valid()) SET_HISTORICAL_RECORD(ADD_DOWNLINK_ALLOWED, DEVIO_DATA_BOOL, DownlinkAllowed);
	if( lastValidMsgData.SignalLevel.valid()) SET_HISTORICAL_RECORD(ADD_SIGNAL_LEVEL, DEVIO_DATA_BYTE, SignalLevel);
	if( lastValidMsgData.fcnt.valid()) SET_HISTORICAL_RECORD(ADD_FCNT, DEVIO_DATA_UINT, fcnt);
	if( lastValidMsgData.Kind.valid()) SET_HISTORICAL_RECORD(ADD_KIND, DEVIO_DATA_USHORT, Kind);
	if( lastValidMsgData.HWError.valid()) SET_HISTORICAL_RECORD(ADD_HW_ERROR, DEVIO_DATA_BOOL, HWError);
	if( lastValidMsgData.FrameTimestamp.valid()) SET_HISTORICAL_RECORD(ADD_FRAME_TIMESTAMP, DEVIO_DATA_BOOL, FrameTimestamp);
	if( lastValidMsgData.Config.valid()) SET_HISTORICAL_RECORD(ADD_CONFIG, DEVIO_DATA_BOOL, Config);
	if( lastValidMsgData.PeriodFrameLife.valid()) SET_HISTORICAL_RECORD(ADD_KEEP_ALIVE, DEVIO_DATA_UINT, PeriodFrameLife);
	if( lastValidMsgData.OperatingMode.valid()) SET_HISTORICAL_RECORD(ADD_OPERATING_MODE, DEVIO_DATA_USHORT, OperatingMode);
	if( lastValidMsgData.FrameCounter.valid()) SET_HISTORICAL_RECORD(ADD_FRAME_COUNTER, DEVIO_DATA_USHORT, FrameCounter);
	// ----- Adeunis Temp V4 & Dry Contacts v2 & Comfort V2 -----
	if( lastValidMsgData.DownPeriod.valid()) SET_HISTORICAL_RECORD(ADD_DOWN_PERIOD, DEVIO_DATA_UINT, DownPeriod);
	if( lastValidMsgData.AppVersionMaj.valid()) SET_HISTORICAL_RECORD(ADD_APP_VERSION_MAJ, DEVIO_DATA_BYTE, AppVersionMaj);
	if( lastValidMsgData.AppVersionMin.valid()) SET_HISTORICAL_RECORD(ADD_APP_VERSION_MIN, DEVIO_DATA_BYTE, AppVersionMin);
	if( lastValidMsgData.AppVersionPatch.valid()) SET_HISTORICAL_RECORD(ADD_APP_VERSION_PATCH, DEVIO_DATA_BYTE, AppVersionPatch);
	if( lastValidMsgData.RtuVersionMaj.valid()) SET_HISTORICAL_RECORD(ADD_RTU_VERSION_MAJ, DEVIO_DATA_BYTE, RtuVersionMaj);
	if( lastValidMsgData.RtuVersionMin.valid()) SET_HISTORICAL_RECORD(ADD_RTU_VERSION_MIN, DEVIO_DATA_BYTE, RtuVersionMin);
	if( lastValidMsgData.RtuVersionPatch.valid()) SET_HISTORICAL_RECORD(ADD_RTU_VERSION_PATCH, DEVIO_DATA_BYTE, RtuVersionPatch);
	if( lastValidMsgData.AlertCode.valid()) SET_HISTORICAL_RECORD(ADD_ALERT_CODE, DEVIO_DATA_BOOL, AlertCode);
	// ----- Adeunis Temp & Dry Contacts & Comfort & Modbus & Analog & Motion-----
	if( lastValidMsgData.Battery.valid()) SET_HISTORICAL_RECORD(ADD_BATTERY, DEVIO_DATA_BOOL, Battery);
	// ----- Adeunis Temp & Dry Contacts & Analog & Motion-----
	if( lastValidMsgData.PeriodSensorData.valid()) SET_HISTORICAL_RECORD(ADD_PERIOD_SENSOR_DATA, DEVIO_DATA_UINT, PeriodSensorData);
	if( lastValidMsgData.RepNbr.valid()) SET_HISTORICAL_RECORD(ADD_REPETITIONS_NBR, DEVIO_DATA_BYTE, RepNbr);
	// ----- Adeunis Temp V3-----
	if( lastValidMsgData.RedundantData.valid()) SET_HISTORICAL_RECORD(ADD_REDUNDANT_DATA, DEVIO_DATA_USHORT, RedundantData);
	if( lastValidMsgData.AlarmHighIntTemp.valid()) SET_HISTORICAL_RECORD(ADD_ALARM_HIGH_INT_TEMP, DEVIO_DATA_BOOL, AlarmHighIntTemp);
	if( lastValidMsgData.AlarmLowIntTemp.valid()) SET_HISTORICAL_RECORD(ADD_ALARM_LOW_INT_TEMP, DEVIO_DATA_BOOL, AlarmLowIntTemp);
	if( lastValidMsgData.AlarmIntTemp.valid()) SET_HISTORICAL_RECORD_F(ADD_ALARM_INT_TEMP, AlarmIntTemp);
	if( lastValidMsgData.AlarmHighExtTemp.valid()) SET_HISTORICAL_RECORD(ADD_ALARM_HIGH_EXT_TEMP, DEVIO_DATA_BOOL, AlarmHighExtTemp);
	if( lastValidMsgData.AlarmLowExtTemp.valid()) SET_HISTORICAL_RECORD(ADD_ALARM_LOW_EXT_TEMP, DEVIO_DATA_BOOL, AlarmLowExtTemp);
	if( lastValidMsgData.AlarmExtTemp.valid()) SET_HISTORICAL_RECORD_F(ADD_ALARM_EXT_TEMP, AlarmExtTemp);

	int period = 0;
	PeriodicDataVectorFloat::iterator ii;
	for (ii = lastValidMsgData.PeriodicDataInt.begin(); ii != lastValidMsgData.PeriodicDataInt.end(); ++ii)
	{
		if (ii->first.valid())
		{
			if (period == 0 && m_piInterface->canStoreStates())
			{
				json_spirit::mObject::iterator ii;
				json_spirit::mValue states = m_piInterface->retrieveStates(deviceId);
				if (states.type() == json_spirit::obj_type && (ii = states.get_obj().find("config")) != states.get_obj().end())
					period = ii->second.get_int();
			}
			else if (period == 0)
			{
				getPeriodConfig();
				period = m_scansNbr * m_acPeriod;
			}

			time_t ts = ii->first.timestamp() - ii->second * period;

			memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) );
			std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_INT_TEMP_V3;
			itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			devioHistoRecord.usObjectType = DEVIO_DATA_FLOAT;
			if (ii->first > -273.0)
				devioHistoRecord.sValue.f = ii->first;
			else
			{
				devioHistoRecord.sValue.f = 0.0;
				devioHistoRecord.usState = DEVIO_NO_OK;
			}
			devioHistoRecord.sTime.ulTimeT = ts;
			DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
			devioHistoRecord.usState = DEVIO_OK;
		}
	}
	for (ii = lastValidMsgData.PeriodicDataExt.begin(); ii != lastValidMsgData.PeriodicDataExt.end(); ++ii)
	{
		if (ii->first.valid())
		{
			if (period == 0 && m_piInterface->canStoreStates())
			{
				json_spirit::mObject::iterator ii;
				json_spirit::mValue states = m_piInterface->retrieveStates(deviceId);
				if (states.type() == json_spirit::obj_type && (ii = states.get_obj().find("config")) != states.get_obj().end())
					period = ii->second.get_int();
			}
			else if (period == 0)
			{
				getPeriodConfig();
				period = m_scansNbr * m_acPeriod;
			}

			time_t ts = ii->first.timestamp() - ii->second * period;

			memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) );
			std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_EXT_TEMP_V3;
			itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			devioHistoRecord.usObjectType = DEVIO_DATA_FLOAT;
			if (ii->first > -273.0)
				devioHistoRecord.sValue.f = ii->first;
			else
			{
				devioHistoRecord.sValue.f = 0.0;
				devioHistoRecord.usState = DEVIO_NO_OK;
			}
			devioHistoRecord.sTime.ulTimeT = ts;
			DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
			devioHistoRecord.usState = DEVIO_OK;
		}
	}
	int periodDeltaP = 0, period0_10 = 0;
	for (ii = lastValidMsgData.PeriodicDataDeltaP.begin(); ii != lastValidMsgData.PeriodicDataDeltaP.end(); ++ii)
	{
		if (ii->first.valid())
		{
			if (periodDeltaP == 0 && m_piInterface->canStoreStates())
			{
				json_spirit::mObject::iterator ii;
				json_spirit::mValue states = m_piInterface->retrieveStates(deviceId);
				if (states.type() == json_spirit::obj_type && (ii = states.get_obj().find("deltaPconfig")) != states.get_obj().end())
					periodDeltaP = ii->second.get_int();
				if (states.type() == json_spirit::obj_type && (ii = states.get_obj().find("0_10config")) != states.get_obj().end())
					period0_10 = ii->second.get_int();
			}
			else if (periodDeltaP == 0)
			{
				getPeriodConfig();
				period0_10 = m_scansNbr0_10 * m_acPeriod0_10;
				periodDeltaP = m_scansNbr * m_acPeriod;
			}

			time_t ts = ii->first.timestamp() - ii->second * periodDeltaP;

			memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) );
			std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_DELTA_P;
			itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			devioHistoRecord.usObjectType = DEVIO_DATA_FLOAT;
			devioHistoRecord.sValue.f = ii->first;
			devioHistoRecord.sTime.ulTimeT = ts;
			DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
		}
	}
	for (ii = lastValidMsgData.PeriodicData0_10.begin(); ii != lastValidMsgData.PeriodicData0_10.end(); ++ii)
	{
		if (ii->first.valid())
		{
			if (period0_10 == 0 && m_piInterface->canStoreStates())
			{
				json_spirit::mObject::iterator ii;
				json_spirit::mValue states = m_piInterface->retrieveStates(deviceId);
				if (states.type() == json_spirit::obj_type && (ii = states.get_obj().find("deltaPconfig")) != states.get_obj().end())
					periodDeltaP = ii->second.get_int();
				if (states.type() == json_spirit::obj_type && (ii = states.get_obj().find("0_10config")) != states.get_obj().end())
					period0_10 = ii->second.get_int();
			}
			else if (period0_10 == 0)
			{
				getPeriodConfig();
				period0_10 = m_scansNbr0_10 * m_acPeriod0_10;
				periodDeltaP = m_scansNbr * m_acPeriod;
			}

			time_t ts = ii->first.timestamp() - ii->second * period0_10;

			memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) );
			std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_0_10;
			itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			devioHistoRecord.usObjectType = DEVIO_DATA_FLOAT;
			devioHistoRecord.sValue.f = ii->first;
			devioHistoRecord.sTime.ulTimeT = ts;
			DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
		}
	}

	if( lastValidMsgData.AlarmHighDeltaP.valid()) SET_HISTORICAL_RECORD(ADD_ALARM_HIGH_DELTA_P, DEVIO_DATA_BOOL, AlarmHighDeltaP);
	if( lastValidMsgData.AlarmDeltaP.valid()) SET_HISTORICAL_RECORD_F(ADD_ALARM_DELTA_P, AlarmDeltaP);
	if( lastValidMsgData.AlarmHigh0_10.valid()) SET_HISTORICAL_RECORD(ADD_ALARM_HIGH_0_10, DEVIO_DATA_BOOL, AlarmHigh0_10);
	if( lastValidMsgData.Alarm0_10.valid()) SET_HISTORICAL_RECORD_F(ADD_ALARM_0_10, Alarm0_10);
	if( lastValidMsgData.ProductMode.valid()) { SET_HISTORICAL_RECORD(ADD_PRODUCT_MODE, DEVIO_DATA_BYTE, ProductMode); }
	if( lastValidMsgData.DebouncePeriod.valid()) { SET_HISTORICAL_RECORD(ADD_DEBOUNCE_PERIOD, DEVIO_DATA_BYTE, DebouncePeriod); }
	if( lastValidMsgData.FlowPeriod.valid()) { SET_HISTORICAL_RECORD(ADD_FLOW_PERIOD, DEVIO_DATA_USHORT, FlowPeriod); }
	if( lastValidMsgData.OverflowThresholdA.valid()) { SET_HISTORICAL_RECORD(ADD_OverflowThresholdA, DEVIO_DATA_USHORT, OverflowThresholdA); }
	if( lastValidMsgData.OverflowThresholdB.valid()) { SET_HISTORICAL_RECORD(ADD_OverflowThresholdB, DEVIO_DATA_USHORT, OverflowThresholdB); }
	if( lastValidMsgData.LeakThresholdA.valid()) { SET_HISTORICAL_RECORD(ADD_LeakThresholdA, DEVIO_DATA_USHORT, LeakThresholdA); }
	if( lastValidMsgData.LeakThresholdB.valid()) { SET_HISTORICAL_RECORD(ADD_LeakThresholdB, DEVIO_DATA_USHORT, LeakThresholdB); }
	if( lastValidMsgData.RegularFlowNbrA.valid()) { SET_HISTORICAL_RECORD(ADD_RegularFlowNbrA, DEVIO_DATA_USHORT, RegularFlowNbrA); }
	if( lastValidMsgData.RegularFlowNbrB.valid()) { SET_HISTORICAL_RECORD(ADD_RegularFlowNbrB, DEVIO_DATA_USHORT, RegularFlowNbrB); }
	if( lastValidMsgData.FraudScanPeriod1.valid()) { SET_HISTORICAL_RECORD(ADD_FraudScanPeriod1, DEVIO_DATA_BYTE, FraudScanPeriod1); }
	if( lastValidMsgData.FraudScanAlarmNbr1.valid()) { SET_HISTORICAL_RECORD(ADD_FraudScanAlarmNbr1, DEVIO_DATA_BYTE, FraudScanAlarmNbr1); }
	if( lastValidMsgData.FraudScanPeriod2.valid()) { SET_HISTORICAL_RECORD(ADD_FraudScanPeriod2, DEVIO_DATA_BYTE, FraudScanPeriod2); }
	if( lastValidMsgData.FraudScanAlarmNbr2.valid()) { SET_HISTORICAL_RECORD(ADD_FraudScanAlarmNbr2, DEVIO_DATA_BYTE, FraudScanAlarmNbr2); }
	if( lastValidMsgData.RedundantDataPulse.valid()) { SET_HISTORICAL_RECORD(ADD_RedundantDataPulse, DEVIO_DATA_BYTE, RedundantDataPulse); }
	if( lastValidMsgData.AlarmOverflowA.valid()) { SET_HISTORICAL_RECORD(ADD_AlarmOverflowA, DEVIO_DATA_BOOL, AlarmOverflowA); }
	if( lastValidMsgData.AlarmOverflowB.valid()) { SET_HISTORICAL_RECORD(ADD_AlarmOverflowB, DEVIO_DATA_BOOL, AlarmOverflowB); }
	if( lastValidMsgData.AlarmFraudA.valid()) { SET_HISTORICAL_RECORD(ADD_AlarmFraudA, DEVIO_DATA_BOOL, AlarmFraudA); }
	if( lastValidMsgData.AlarmFraudB.valid()) { SET_HISTORICAL_RECORD(ADD_AlarmFraudB, DEVIO_DATA_BOOL, AlarmFraudB); }
	if( lastValidMsgData.AlarmLeakA.valid()) { SET_HISTORICAL_RECORD(ADD_AlarmLeakA, DEVIO_DATA_BOOL, AlarmLeakA); }
	if( lastValidMsgData.AlarmLeakB.valid()) { SET_HISTORICAL_RECORD(ADD_AlarmLeakB, DEVIO_DATA_BOOL, AlarmLeakB); }
	if( lastValidMsgData.MaxFlowA.valid()) { SET_HISTORICAL_RECORD(ADD_MaxFlowA, DEVIO_DATA_USHORT, MaxFlowA); }
	if( lastValidMsgData.MaxFlowB.valid()) { SET_HISTORICAL_RECORD(ADD_MaxFlowB, DEVIO_DATA_USHORT, MaxFlowB); }
	if( lastValidMsgData.MinFlowA.valid()) { SET_HISTORICAL_RECORD(ADD_MinFlowA, DEVIO_DATA_USHORT, MinFlowA); }
	if( lastValidMsgData.MinFlowB.valid()) { SET_HISTORICAL_RECORD(ADD_MinFlowB, DEVIO_DATA_USHORT, MinFlowB); }
	if( lastValidMsgData.AlarmFlowA.valid()) { SET_HISTORICAL_RECORD(ADD_AlarmFlowA, DEVIO_DATA_USHORT, AlarmFlowA); }
	if( lastValidMsgData.AlarmFlowB.valid()) { SET_HISTORICAL_RECORD(ADD_AlarmFlowB, DEVIO_DATA_USHORT, AlarmFlowB); }
	PeriodicDataVectorUInt::iterator ii2;
	for (ii2 = lastValidMsgData.PeriodicDataCounterA.begin(); ii2 != lastValidMsgData.PeriodicDataCounterA.end(); ++ii2)
	{
		if (ii2->first.valid())
		{
			if (period == 0 && m_piInterface->canStoreStates())
			{
				json_spirit::mObject::iterator ii;
				json_spirit::mValue states = m_piInterface->retrieveStates(deviceId);
				if (states.type() == json_spirit::obj_type && (ii = states.get_obj().find("config")) != states.get_obj().end())
					period = ii->second.get_int();
			}
			else if (period == 0)
			{
				getPeriodConfig();
				period = m_scansNbr * m_acPeriod;
			}

			time_t ts = ii2->first.timestamp() - ii2->second * period;

			memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) );
			std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_PeriodicDataCounterA;
			itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			devioHistoRecord.usObjectType = DEVIO_DATA_UINT;
			devioHistoRecord.sValue.ui = ii2->first;
			devioHistoRecord.sTime.ulTimeT = ts;
			DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
			devioHistoRecord.usState = DEVIO_OK;
		}
	}
	for (ii2 = lastValidMsgData.PeriodicDataCounterB.begin(); ii2 != lastValidMsgData.PeriodicDataCounterB.end(); ++ii2)
	{
		if (ii2->first.valid())
		{
			if (period == 0 && m_piInterface->canStoreStates())
			{
				json_spirit::mObject::iterator ii;
				json_spirit::mValue states = m_piInterface->retrieveStates(deviceId);
				if (states.type() == json_spirit::obj_type && (ii = states.get_obj().find("config")) != states.get_obj().end())
					period = ii->second.get_int();
			}
			else if (period == 0)
			{
				getPeriodConfig();
				period = m_scansNbr * m_acPeriod;
			}

			time_t ts = ii2->first.timestamp() - ii2->second * period;

			memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) );
			std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_PeriodicDataCounterB;
			itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			devioHistoRecord.usObjectType = DEVIO_DATA_UINT;
			devioHistoRecord.sValue.ui = ii2->first;
			devioHistoRecord.sTime.ulTimeT = ts;
			DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
			devioHistoRecord.usState = DEVIO_OK;
		}
	}


	// ----- Adeunis Tic & Temp & Comfort-----
	if( lastValidMsgData.AcquisitionPeriod.valid()) SET_HISTORICAL_RECORD(ADD_ACQUISITION_PERIOD, DEVIO_DATA_USHORT, AcquisitionPeriod);
	// ----- Adeunis Dry Contacts & Comfort-----
	if( lastValidMsgData.CurrentStateTOR1.valid()) SET_HISTORICAL_RECORD_ALARM(ADD_CURRENT_STATE_TOR1, DEVIO_DATA_BOOL, CurrentStateTOR1);
	if( lastValidMsgData.CurrentStateTOR2.valid()) SET_HISTORICAL_RECORD_ALARM(ADD_CURRENT_STATE_TOR2, DEVIO_DATA_BOOL, CurrentStateTOR2);
	if( lastValidMsgData.PreviousStateTOR1.valid()) SET_HISTORICAL_RECORD(ADD_PREVIOUS_STATE_TOR1, DEVIO_DATA_BOOL, PreviousStateTOR1);
	if( lastValidMsgData.PreviousStateTOR2.valid()) SET_HISTORICAL_RECORD(ADD_PREVIOUS_STATE_TOR2, DEVIO_DATA_BOOL, PreviousStateTOR2);
	// ----- Adeunis Temp -----
	if( lastValidMsgData.IntTemp.valid()) SET_HISTORICAL_RECORD_F(ADD_INT_TEMP,IntTemp);
	if( lastValidMsgData.ExtTemp.valid()) SET_HISTORICAL_RECORD_F(ADD_EXT_TEMP,ExtTemp);
	if( lastValidMsgData.LowIntTemp.valid()) SET_HISTORICAL_RECORD(ADD_LOW_INT_TEMP, DEVIO_DATA_BOOL, LowIntTemp);
	if( lastValidMsgData.HighIntTemp.valid()) SET_HISTORICAL_RECORD(ADD_HIGH_INT_TEMP, DEVIO_DATA_BOOL, HighIntTemp);
	if( lastValidMsgData.LowExtTemp.valid()) SET_HISTORICAL_RECORD(ADD_LOW_EXT_TEMP, DEVIO_DATA_BOOL, LowExtTemp);
	if( lastValidMsgData.HighExtTemp.valid()) SET_HISTORICAL_RECORD(ADD_HIGH_EXT_TEMP, DEVIO_DATA_BOOL, HighExtTemp);
	if( lastValidMsgData.LowThresholdIntCapteur.valid()) SET_HISTORICAL_RECORD_F(ADD_LOW_THRESHOLD_INT_SENSOR,LowThresholdIntCapteur);
	if( lastValidMsgData.HighThresholdIntCapteur.valid()) SET_HISTORICAL_RECORD_F(ADD_HIGH_THRESHOLD_INT_SENSOR,HighThresholdIntCapteur);
	if( lastValidMsgData.LowThresholdExtCapteur.valid()) SET_HISTORICAL_RECORD_F(ADD_LOW_THRESHOLD_EXT_SENSOR,LowThresholdExtCapteur);
	if( lastValidMsgData.HighThresholdExtCapteur.valid()) SET_HISTORICAL_RECORD_F(ADD_HIGH_THRESHOLD_EXT_SENSOR, HighThresholdExtCapteur);
	if( lastValidMsgData.HysteresisLowIntSensor.valid()) SET_HISTORICAL_RECORD_F(ADD_HYSTERESIS_LOW_INT_SENSOR, HysteresisLowIntSensor);
	if( lastValidMsgData.HysteresisHighIntSensor.valid()) SET_HISTORICAL_RECORD_F(ADD_HYSTERESIS_HIGH_INT_SENSOR, HysteresisHighIntSensor);
	if( lastValidMsgData.HysteresisLowExtSensor.valid()) SET_HISTORICAL_RECORD_F(ADD_HYSTERESIS_LOW_EXT_SENSOR,HysteresisLowExtSensor);
	if( lastValidMsgData.HysteresisHighExtSensor.valid()) SET_HISTORICAL_RECORD_F(ADD_HYSTERESIS_HIGH_EXT_SENSOR, HysteresisHighExtSensor);
	if( lastValidMsgData.IntSensorId.valid()) SET_HISTORICAL_RECORD(ADD_INT_SENSOR_ID, DEVIO_DATA_USHORT, IntSensorId);
	if( lastValidMsgData.ExtSensorId.valid()) SET_HISTORICAL_RECORD(ADD_EXT_SENSOR_ID, DEVIO_DATA_USHORT, ExtSensorId);
	if( lastValidMsgData.SSamplingFactor.valid()) SET_HISTORICAL_RECORD(ADD_SUPERSAMPLING_FACTOR, DEVIO_DATA_BYTE, SSamplingFactor);
	// ----- Adeunis Dry Contacts -----
	if( lastValidMsgData.CurrentStateTOR3.valid()) SET_HISTORICAL_RECORD(ADD_CURRENT_STATE_TOR3, DEVIO_DATA_BOOL, CurrentStateTOR3);
	if( lastValidMsgData.CurrentStateTOR4.valid()) SET_HISTORICAL_RECORD(ADD_CURRENT_STATE_TOR4, DEVIO_DATA_BOOL, CurrentStateTOR4);
	if( lastValidMsgData.PreviousStateTOR3.valid()) SET_HISTORICAL_RECORD(ADD_PREVIOUS_STATE_TOR3, DEVIO_DATA_BOOL, PreviousStateTOR3);
	if( lastValidMsgData.PreviousStateTOR4.valid()) SET_HISTORICAL_RECORD(ADD_PREVIOUS_STATE_TOR4, DEVIO_DATA_BOOL, PreviousStateTOR4);
	if( lastValidMsgData.InfosTOR1.valid()) SET_HISTORICAL_RECORD(ADD_INFOS_TOR1, DEVIO_DATA_UINT, InfosTOR1);
	if( lastValidMsgData.InfosTOR2.valid()) SET_HISTORICAL_RECORD(ADD_INFOS_TOR2, DEVIO_DATA_UINT, InfosTOR2);
	if( lastValidMsgData.InfosTOR3.valid()) SET_HISTORICAL_RECORD(ADD_INFOS_TOR3, DEVIO_DATA_UINT, InfosTOR3);
	if( lastValidMsgData.InfosTOR4.valid()) SET_HISTORICAL_RECORD(ADD_INFOS_TOR4, DEVIO_DATA_UINT, InfosTOR4);
	if( lastValidMsgData.CustodyPeriodTOR1.valid()) SET_HISTORICAL_RECORD(ADD_CUSTODY_PERIOD_TOR1, DEVIO_DATA_BYTE, CustodyPeriodTOR1);
	if( lastValidMsgData.CustodyPeriodTOR2.valid()) SET_HISTORICAL_RECORD(ADD_CUSTODY_PERIOD_TOR2, DEVIO_DATA_BYTE, CustodyPeriodTOR2);
	if( lastValidMsgData.CustodyPeriodTOR3.valid()) SET_HISTORICAL_RECORD(ADD_CUSTODY_PERIOD_TOR3, DEVIO_DATA_BYTE, CustodyPeriodTOR3);
	if( lastValidMsgData.CustodyPeriodTOR4.valid()) SET_HISTORICAL_RECORD(ADD_CUSTODY_PERIOD_TOR4, DEVIO_DATA_BYTE, CustodyPeriodTOR4);
	if( lastValidMsgData.TypeTOR1.valid()) SET_HISTORICAL_RECORD(ADD_TYPE_TOR2, DEVIO_DATA_BYTE, TypeTOR1);
	if( lastValidMsgData.TypeTOR2.valid()) SET_HISTORICAL_RECORD(ADD_TYPE_TOR2, DEVIO_DATA_BYTE, TypeTOR2);
	if( lastValidMsgData.TypeTOR3.valid()) SET_HISTORICAL_RECORD(ADD_TYPE_TOR3, DEVIO_DATA_BYTE, TypeTOR3);
	if( lastValidMsgData.TypeTOR4.valid()) SET_HISTORICAL_RECORD(ADD_TYPE_TOR4, DEVIO_DATA_BYTE, TypeTOR4);
	if( lastValidMsgData.CmdOutput.valid()) SET_HISTORICAL_RECORD(ADD_CMD_OUTPUT, DEVIO_DATA_BOOL, CmdOutput);
	// ----- Adeunis Tic & Comfort & Modbus-----
	if( lastValidMsgData.ErrConfig.valid()) SET_HISTORICAL_RECORD(ADD_ERR_CONFIG, DEVIO_DATA_BOOL, ErrConfig);
	if( lastValidMsgData.TwoChannels.valid()) SET_HISTORICAL_RECORD(ADD_TWO_CHANNELS, DEVIO_DATA_BOOL, TwoChannels);
	if( lastValidMsgData.Mode.valid()) SET_HISTORICAL_RECORD(ADD_CNX_MODE, DEVIO_DATA_BOOL, Mode);
	if( lastValidMsgData.ADR.valid()) SET_HISTORICAL_RECORD(ADD_ADR, DEVIO_DATA_BOOL, ADR);
	if( lastValidMsgData.IssuePeriod.valid()) SET_HISTORICAL_RECORD(ADD_ISSUE_PERIOD, DEVIO_DATA_UINT, IssuePeriod);
	// ----- Adeunis Tic -----
	if( lastValidMsgData.ErrTic.valid()) SET_HISTORICAL_RECORD(ADD_ERR_TIC, DEVIO_DATA_BOOL, ErrTic);
	if( lastValidMsgData.AlarmSending.valid()) SET_HISTORICAL_RECORD(ADD_ALARM_SENDING, DEVIO_DATA_BYTE, AlarmSending);
	if( lastValidMsgData.AlarmLabel.valid()) SET_HISTORICAL_RECORD_S(ADD_ALARM_LABEL, AlarmLabel);
	if( lastValidMsgData.AlarmValue.valid()) SET_HISTORICAL_RECORD_S(ADD_ALARM_VALUE, AlarmValue);
	// ----- Adeunis Comfort -----

	if( lastValidMsgData.Temperature.valid())SET_HISTORICAL_RECORD_D(ADD_TEMP, Temperature);
	if( lastValidMsgData.Humidity.valid()) SET_HISTORICAL_RECORD_D(ADD_HUM, Humidity);
	if( lastValidMsgData.TemperatureAlarm.valid()) SET_HISTORICAL_RECORD(ADD_HIGH_TEMP, DEVIO_DATA_BOOL, TemperatureAlarm);
	if( lastValidMsgData.HumidityAlarm.valid()) SET_HISTORICAL_RECORD(ADD_HIGH_HUM, DEVIO_DATA_BOOL, HumidityAlarm);
	if( lastValidMsgData.GlobalCounterTOR1.valid()) SET_HISTORICAL_RECORD(ADD_GLOBAL_COUNTER_TOR1, DEVIO_DATA_UINT, GlobalCounterTOR1);
	if( lastValidMsgData.GlobalCounterTOR2.valid()) SET_HISTORICAL_RECORD(ADD_GLOBAL_COUNTER_TOR2, DEVIO_DATA_UINT, GlobalCounterTOR2);
	if( lastValidMsgData.InstantCounterTOR1.valid()) SET_HISTORICAL_RECORD(ADD_INSTANT_COUNTER_TOR1, DEVIO_DATA_UINT, InstantCounterTOR1);
	if( lastValidMsgData.InstantCounterTOR2.valid()) SET_HISTORICAL_RECORD(ADD_INSTANT_COUNTER_TOR2, DEVIO_DATA_UINT, InstantCounterTOR2);
	if( lastValidMsgData.BackupPeriod.valid()) SET_HISTORICAL_RECORD(ADD_BACKUP_PERIOD, DEVIO_DATA_UINT, BackupPeriod);
	if( lastValidMsgData.BackupNbr.valid()) SET_HISTORICAL_RECORD(ADD_BACKUP_NBR, DEVIO_DATA_USHORT, BackupNbr);
	if( lastValidMsgData.ScansNbr.valid()) SET_HISTORICAL_RECORD(ADD_SCAN_NBR, DEVIO_DATA_USHORT, ScansNbr);
	// ----- Adeunis Modbus -----
	if( lastValidMsgData.ErrRead.valid()) SET_HISTORICAL_RECORD(ADD_ERR_READ, DEVIO_DATA_BOOL, ErrRead);
	if( lastValidMsgData.ExtSupplyTime.valid()) SET_HISTORICAL_RECORD(ADD_EXT_SUPPLY_TIME, DEVIO_DATA_UINT, ExtSupplyTime);
	if( lastValidMsgData.BusType.valid()) SET_HISTORICAL_RECORD(ADD_BUS_TYPE, DEVIO_DATA_BYTE, BusType);
	if( lastValidMsgData.StopBits.valid()) SET_HISTORICAL_RECORD(ADD_STOP_BITES, DEVIO_DATA_BYTE, StopBits);
	if( lastValidMsgData.Parity.valid()) SET_HISTORICAL_RECORD(ADD_PARITY, DEVIO_DATA_BYTE, Parity);
	if( lastValidMsgData.BaudRate.valid()) SET_HISTORICAL_RECORD(ADD_BAUD_RATE, DEVIO_DATA_BYTE, BaudRate);
	if( lastValidMsgData.DownFrameCode.valid()) SET_HISTORICAL_RECORD(ADD_DOWN_FRAME_CODE, DEVIO_DATA_BYTE, DownFrameCode);
	if( lastValidMsgData.RequestStatus.valid()) SET_HISTORICAL_RECORD(ADD_REQUEST_STATUS, DEVIO_DATA_BYTE, RequestStatus);
	// ----- Adeunis Analog -----
	if( lastValidMsgData.ConfSensorA.valid()){SET_HISTORICAL_RECORD(ADD_CONF_SENSOR_A, DEVIO_DATA_BYTE, ConfSensorA);}
	if( lastValidMsgData.ConfSensorB.valid()){SET_HISTORICAL_RECORD(ADD_CONF_SENSOR_B, DEVIO_DATA_BYTE, ConfSensorB);}
	if( lastValidMsgData.WaitingPeriodA.valid()){SET_HISTORICAL_RECORD(ADD_WAITING_PERIOD_A, DEVIO_DATA_BYTE, WaitingPeriodA);}
	if( lastValidMsgData.WaitingPeriodB.valid()){SET_HISTORICAL_RECORD(ADD_WAITING_PERIOD_B, DEVIO_DATA_BYTE, WaitingPeriodB);}
	if( lastValidMsgData.AlarmTORA.valid()){SET_HISTORICAL_RECORD(ADD_ALARM_TOR_A, DEVIO_DATA_BYTE, AlarmTORA);}
	if( lastValidMsgData.AlarmTORB.valid()){SET_HISTORICAL_RECORD(ADD_ALARM_TOR_B, DEVIO_DATA_BYTE, AlarmTORB);}
	if( lastValidMsgData.AlarmThresholdA.valid()){SET_HISTORICAL_RECORD(ADD_ALARM_THRESHOLD_A, DEVIO_DATA_BYTE, AlarmThresholdA);}
	if( lastValidMsgData.AlarmThresholdB.valid()){SET_HISTORICAL_RECORD(ADD_ALARM_THRESHOLD_B, DEVIO_DATA_BYTE, AlarmThresholdB);}
	if( lastValidMsgData.HighThresholdA.valid()){SET_HISTORICAL_RECORD(ADD_HIGH_THRESHOLD_A, DEVIO_DATA_UINT, HighThresholdA);}
	if( lastValidMsgData.HighThresholdB.valid()){SET_HISTORICAL_RECORD(ADD_HIGH_THRESHOLD_B, DEVIO_DATA_UINT, HighThresholdB);}
	if( lastValidMsgData.HighHysteresisA.valid()){SET_HISTORICAL_RECORD(ADD_HIGH_HYSTERESIS_A, DEVIO_DATA_UINT, HighHysteresisA);}
	if( lastValidMsgData.HighHysteresisB.valid()){SET_HISTORICAL_RECORD(ADD_HIGH_HYSTERESIS_B, DEVIO_DATA_UINT, HighHysteresisB);}
	if( lastValidMsgData.LowThresholdA.valid()){SET_HISTORICAL_RECORD(ADD_LOW_THRESHOLD_A, DEVIO_DATA_UINT, LowThresholdA);}
	if( lastValidMsgData.LowThresholdB.valid()){SET_HISTORICAL_RECORD(ADD_LOW_THRESHOLD_B, DEVIO_DATA_UINT, LowThresholdB);}
	if( lastValidMsgData.LowHysteresisA.valid()){SET_HISTORICAL_RECORD(ADD_LOW_HYSTERESIS_A, DEVIO_DATA_UINT, LowHysteresisA);}
	if( lastValidMsgData.LowHysteresisB.valid()){SET_HISTORICAL_RECORD(ADD_LOW_HYSTERESIS_B, DEVIO_DATA_UINT, LowHysteresisB);}
	if( lastValidMsgData.ValueSensorA.valid()){SET_HISTORICAL_RECORD(ADD_VALUE_SENSOR_A, DEVIO_DATA_UINT, ValueSensorA);}
	if( lastValidMsgData.ValueSensorB.valid()){SET_HISTORICAL_RECORD(ADD_VALUE_SENSOR_B, DEVIO_DATA_UINT, ValueSensorB);}

	// ----- Adeunis Motion -----
	if( lastValidMsgData.AppFlag1.valid()){SET_HISTORICAL_RECORD(ADD_APP_FLAG_1, DEVIO_DATA_BOOL, AppFlag1);}
	if( lastValidMsgData.PresenceState.valid()){SET_HISTORICAL_RECORD(ADD_PRESENCE_STATE, DEVIO_DATA_BOOL, PresenceState);}
	if( lastValidMsgData.AlarmDetectedPresence.valid()){SET_HISTORICAL_RECORD(ADD_ALARM_DETECTED_PRESENCE, DEVIO_DATA_BOOL, AlarmDetectedPresence);}
	if( lastValidMsgData.AlarmHighLuminosity.valid()){SET_HISTORICAL_RECORD(ADD_ALARM_HIGH_LUM, DEVIO_DATA_BOOL, AlarmHighLuminosity);}
	if( lastValidMsgData.InhibitionTime.valid()){SET_HISTORICAL_RECORD(ADD_INHIBITION_TIME, DEVIO_DATA_UINT, InhibitionTime);}
	if( lastValidMsgData.DebounceDurationIn1.valid()){SET_HISTORICAL_RECORD(ADD_DEBOUNCE_DURATION_TOR_1, DEVIO_DATA_BYTE, DebounceDurationIn1);}
	if( lastValidMsgData.DebounceDurationIn2.valid()){SET_HISTORICAL_RECORD(ADD_DEBOUNCE_DURATION_TOR_2, DEVIO_DATA_BYTE, DebounceDurationIn2);}
	if( lastValidMsgData.EventTypeIn1.valid()){SET_HISTORICAL_RECORD(ADD_EVENT_TYPE_TOR_1, DEVIO_DATA_BYTE, EventTypeIn1);}
	if( lastValidMsgData.EventTypeIn2.valid()){SET_HISTORICAL_RECORD(ADD_EVENT_TYPE_TOR_2, DEVIO_DATA_BYTE, EventTypeIn2);}
	if( lastValidMsgData.ThresholdIn1.valid()){SET_HISTORICAL_RECORD(ADD_THRESHOLD_TOR_1, DEVIO_DATA_USHORT, ThresholdIn1);}
	if( lastValidMsgData.ThresholdIn2.valid()){SET_HISTORICAL_RECORD(ADD_THRESHOLD_TOR_2, DEVIO_DATA_USHORT, ThresholdIn2);}
	if( lastValidMsgData.AlarmPresence.valid()){SET_HISTORICAL_RECORD(ADD_ALARM_PRESENCE, DEVIO_DATA_USHORT, AlarmPresence);}
	if( lastValidMsgData.AlarmLuminosity.valid()){SET_HISTORICAL_RECORD(ADD_ALARM_LUM, DEVIO_DATA_USHORT, AlarmLuminosity);}
	PeriodicDataVectorUShort::iterator ii3;
	for (ii3 = lastValidMsgData.PeriodicDataPresence.begin(); ii3 != lastValidMsgData.PeriodicDataPresence.end(); ++ii3)
	{
		if (ii3->first.valid())
		{
			if (period == 0 && m_piInterface->canStoreStates())
			{
				json_spirit::mObject::iterator ii;
				json_spirit::mValue states = m_piInterface->retrieveStates(deviceId);
				if (states.type() == json_spirit::obj_type && (ii = states.get_obj().find("motionConfig")) != states.get_obj().end())
					period = ii->second.get_int();
			}
			else if (period == 0)
			{
				getPeriodConfig();
				period = m_scansNbr * m_acPeriod;
			}

			time_t ts = ii3->first.timestamp() - ii3->second * period;

			memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) );
			std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_PRESENCE;
			itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			devioHistoRecord.usObjectType = DEVIO_DATA_SHORT;
			devioHistoRecord.sValue.us = ii3->first;
			devioHistoRecord.sTime.ulTimeT = ts;
			DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
			devioHistoRecord.usState = DEVIO_OK;
		}
	}
	for (ii3 = lastValidMsgData.PeriodicDataLum.begin(); ii3 != lastValidMsgData.PeriodicDataLum.end(); ++ii3)
	{
		if (ii3->first.valid())
		{
			if (period == 0 && m_piInterface->canStoreStates())
			{
				json_spirit::mObject::iterator ii;
				json_spirit::mValue states = m_piInterface->retrieveStates(deviceId);
				if (states.type() == json_spirit::obj_type && (ii = states.get_obj().find("motionConfig")) != states.get_obj().end())
					period = ii->second.get_int();
			}
			else if (period == 0)
			{
				getPeriodConfig();
				period = m_scansNbr * m_acPeriod;
			}

			time_t ts = ii3->first.timestamp() - ii3->second * period;

			memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) );
			std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_LUM;
			itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			devioHistoRecord.usObjectType = DEVIO_DATA_SHORT;
			devioHistoRecord.sValue.us = ii3->first;
			devioHistoRecord.sTime.ulTimeT = ts;
			DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
			devioHistoRecord.usState = DEVIO_OK;
		}
	}
	// ADEUNIS TIC
	for (auto ii4 = lastValidMsgData.TicFields.begin(); ii4 != lastValidMsgData.TicFields.end(); ++ii4)
	{
		DevIO::IoT::DecoderAdeunis::MessageData::TICField& field = ii4->second;
		std::string ftype = m_ticFormatList[ii4->first].format;

		std::ostringstream oss;
		oss <<deviceId << ADD_RESS_SEPARATOR << "LABEL-" << ii4->first + 1;

		memset(&devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD));
		std::string itemBlocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
		itemBlocAddress.copy((PSTR)devioHistoRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);
		strcpy(reinterpret_cast<char*>(devioHistoRecord.aucDataAddress), oss.str().c_str());

		if (ftype == "f" && field.floatField.valid())
		{
			devioHistoRecord.usObjectType = DEVIO_DATA_FLOAT;
			devioHistoRecord.sValue.f = field.floatField;
			devioHistoRecord.sTime.ulTimeT = field.floatField.timestamp();
		}
		else if ((ftype == "l" || ftype == "h") && field.longField.valid())
		{
			devioHistoRecord.usObjectType = DEVIO_DATA_LONG;
			devioHistoRecord.sValue.ul = field.longField;
			devioHistoRecord.sTime.ulTimeT = field.longField.timestamp();
		}
		else if (ftype == "s" && field.shortField.valid())
		{
			devioHistoRecord.usObjectType = DEVIO_DATA_USHORT;
			devioHistoRecord.sValue.us = field.shortField;
			devioHistoRecord.sTime.ulTimeT = field.shortField.timestamp();
		}
		else if (ftype == "t" && field.stringField.valid())
		{
			devioHistoRecord.usObjectType = DEVIO_DATA_STRING; 
			DevIO::kit::AutoValue devioValue(static_cast<e_DEVIO_Objects>(devioHistoRecord.usObjectType), devioHistoRecord.sValue);
			devioHistoRecord.usState = devioValue << field.stringField;
			devioHistoRecord.sTime.ulTimeT = field.stringField.timestamp();
		}
		devioHistoRecord.usState = DEVIO_OK;
		DevIOSetHistoricalRecord(m_historicalHandle, devioHistoRecord);
	}
}

void DecoderAdeunis::getAnalogConfig()
{
	m_configSensorA = 0; 
	m_configSensorB = 0; 

	for (USHORT i = 0; i < m_historicalRequest->usNumberOfData; i++)
	{
		DEVIO_SRV_OBJECT& object = m_historicalRequest->sObject[i];
		std::string blocAddress;
		std::string fullAddress;
		std::string dataAddress;
		std::string deviceId;

		if (DecodeTools::tokenizeItemAddress((PSZ)object.aucAddress, blocAddress, fullAddress, dataAddress, deviceId))
		{
			if (boost::iequals(dataAddress, ADD_CONF_SENSOR_A))
			{
				m_configSensorA = object.sValue.by;
			}
			else if (boost::iequals(dataAddress, ADD_CONF_SENSOR_B))
			{
				m_configSensorB = object.sValue.by;
			}
		}
	}
}

void DecoderAdeunis::getPeriodConfig()
{
	m_acPeriod = 0; 
	m_backupNbr = 0;
	m_scansNbr = 1;
	m_acPeriod0_10 = 0; 
	m_backupNbr0_10 = 0;
	m_scansNbr0_10 = 1;

	for (USHORT i = 0; i < m_historicalRequest->usNumberOfData; i++)
	{
		DEVIO_SRV_OBJECT& object = m_historicalRequest->sObject[i];
		std::string blocAddress;
		std::string fullAddress;
		std::string dataAddress;
		std::string deviceId;

		if (DecodeTools::tokenizeItemAddress((PSZ)object.aucAddress, blocAddress, fullAddress, dataAddress, deviceId))
		{
			if (boost::iequals(dataAddress, ADD_ACQUISITION_PERIOD))
			{
				m_acPeriod = object.sValue.ui;
			}
			else if(boost::iequals(dataAddress, ADD_BACKUP_NBR))
			{
				m_backupNbr = object.sValue.us;
			}
			else if(boost::iequals(dataAddress, ADD_SCAN_NBR))
			{
				m_scansNbr = object.sValue.us;
			}
			else if (boost::iequals(dataAddress, ADD_ACQUISITION_PERIOD_0_10))
			{
				m_acPeriod0_10 = object.sValue.ui;
			}
			else if(boost::iequals(dataAddress, ADD_BACKUP_NBR_0_10))
			{
				m_backupNbr0_10 = object.sValue.us;
			}
			else if(boost::iequals(dataAddress, ADD_SCAN_NBR_0_10))
			{
				m_scansNbr0_10 = object.sValue.us;
			}
		}
	}
}

bool DecoderAdeunis::decodAddress(const std::string& dataAddress, USHORT& byteNumber, MessageKind& kind)
{
	const boost::regex addressFilter("([a-zA-Z0-9]+)?/?O([0-9]+)");
	boost::smatch what;
	if( boost::regex_search(dataAddress, what, addressFilter ))
	{
		if(!what[1].str().empty())
			kind = (MessageKind)atoi(what[1].str().c_str());

		byteNumber = atoi(what[2].str().c_str());
		return true;
	}

	return false;
}
void DecoderAdeunis::DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink, bool isFr, 
	bool &isblocDownlink, std::string Model, bool isPayLoad, std::string deviceID, bool OneDevice, std::string coeff, std::set<byte> Slaves)
{
	if(Model == MODEL_ADEUNIS_TEMP_V4 || Model == MODEL_ADEUNIS_COMFORT_V2)
	{
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_APP_VERSION_MAJ,		DEVIO_DATA_BYTE,isFr? "MajVersionApp":"AppVersionMaj","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_APP_VERSION_MIN,		DEVIO_DATA_BYTE,isFr? "MinVersionApp":"AppVersionMin","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_APP_VERSION_PATCH,	DEVIO_DATA_BYTE,isFr? "PatchVersionApp":"AppVersionPatch","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_RTU_VERSION_MAJ,		DEVIO_DATA_BYTE,isFr? "MajVersionRtu":"RtuVersionMaj","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_RTU_VERSION_MIN,		DEVIO_DATA_BYTE,isFr? "MinVersionRtu":"RtuVersionMin","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_RTU_VERSION_PATCH,	DEVIO_DATA_BYTE,isFr? "PatchVersionRtu":"RtuVersionPatch","",Model,deviceID, "","",OneDevice);
	}

	if(Model == MODEL_ADEUNIS_TEMP_V4 || Model == MODEL_ADEUNIS_DRY_CONTACTS_V2 || Model == MODEL_ADEUNIS_COMFORT_V2)
	{
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_FRAME_TIMESTAMP,	DEVIO_DATA_BOOL,"HAS_TIMESTAMP","",Model,deviceID, "","0=timestamping disabled 1=timestamping enabled",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CNX_MODE,		DEVIO_DATA_BOOL,"CNX_MODE","",Model,deviceID, "","0=ABP 1=OTAA",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_DOWN_PERIOD,		DEVIO_DATA_UINT,isFr? "PeriodeDownlink":"DownlinkPeriod","",Model,deviceID, "","",OneDevice);	
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_DOWN_FRAME_CODE,	DEVIO_DATA_BYTE,"DOWN_FRAME_CODE","",Model,deviceID, "","",OneDevice);
	}
	else
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HW_ERROR,		DEVIO_DATA_BOOL,"HW_ERROR","",Model,deviceID, "","0=No Error 1=Error",OneDevice);

	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_KIND,				DEVIO_DATA_USHORT,isFr? "TypeMessage":"MessageKind","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_FRAME_COUNTER,		DEVIO_DATA_USHORT,isFr? "CompteurDeTrame":"FrameCounter","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_KEEP_ALIVE,			DEVIO_DATA_UINT,isFr? "PeriodeTrameVie":"KeepAlive","",Model,deviceID, "","Seconde",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_OPERATING_MODE,		DEVIO_DATA_BYTE,isFr? "ModeFonctionnement":"OperatingMode","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CONFIG,				DEVIO_DATA_BOOL,"CONFIG","",Model,deviceID, "","",OneDevice);

	if(Model == MODEL_ADEUNIS_TEMP)
	{
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_BATTERY,				DEVIO_DATA_BOOL,isFr? "Batterie":"Battery","",Model,deviceID, "","1=faible 0=OK",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_LOW_INT_TEMP,		DEVIO_DATA_BOOL,isFr? "TemperatureBasseInt":"LowIntTemperature","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HIGH_INT_TEMP,		DEVIO_DATA_BOOL,isFr? "TemperatureHauteInt":"HighIntTemperature","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_LOW_EXT_TEMP,		DEVIO_DATA_BOOL,isFr? "TemperatureBasseExt":"LowExtTemperature","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HIGH_EXT_TEMP,		DEVIO_DATA_BOOL,isFr? "TemperatureHauteExt":"HighExtTemperature","",Model,deviceID, "","",OneDevice);

		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_INT_SENSOR_ID,		DEVIO_DATA_USHORT,isFr? "IdCapteurInterne":"InternalSensorId","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_EXT_SENSOR_ID,		DEVIO_DATA_USHORT,isFr? "IdCapteurExterne":"ExternalSensorId","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ACQUISITION_PERIOD,	DEVIO_DATA_USHORT,isFr? "PeriodAcquisition":"AcquisitionPeriod","",Model,deviceID, "","Seconde",OneDevice);

		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_LOW_THRESHOLD_INT_SENSOR,	DEVIO_DATA_FLOAT,isFr? "SEUIL_BAS_CAPTEUR_INT":"LOW_THRESHOLD_INT_SENSOR","",Model,deviceID, "","Temperature",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HIGH_THRESHOLD_INT_SENSOR,	DEVIO_DATA_FLOAT,isFr? "SEUIL_HAUT_CAPTEUR_INT":"HIGH_THRESHOLD_INT_SENSOR","",Model,deviceID, "","Temperature",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_LOW_THRESHOLD_EXT_SENSOR,	DEVIO_DATA_FLOAT,isFr? "SEUIL_BAS_CAPTEUR_EXT":"LOW_THRESHOLD_EXT_SENSOR","",Model,deviceID, "","Temperature",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HIGH_THRESHOLD_EXT_SENSOR,	DEVIO_DATA_FLOAT,isFr? "SEUIL_HAUT_CAPTEUR_EXT":"HIGH_THRESHOLD_EXT_SENSOR","",Model,deviceID, "","Temperature",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_INT_TEMP,					DEVIO_DATA_FLOAT,isFr? "TEMP_CAPTEUR_INT":"INT_SENSOR_TEMP","",Model,deviceID, "","Temperature",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_EXT_TEMP,					DEVIO_DATA_FLOAT,isFr? "TEMP_CAPTEUR_EXT":"EXT_SENSOR_TEMP","",Model,deviceID, "","Temperature",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HYSTERESIS_LOW_INT_SENSOR,	DEVIO_DATA_FLOAT,isFr? "HYSTERESIS_BAS_CAPTEUR_INT":"HYSTERESIS_LOW_INT_SENSOR","",Model,deviceID, "","Temperature",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HYSTERESIS_HIGH_INT_SENSOR,	DEVIO_DATA_FLOAT,isFr? "HYSTERESIS_HAUT_CAPTEUR_INT":"HYSTERESIS_HIGH_INT_SENSOR","",Model,deviceID, "","Temperature",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HYSTERESIS_LOW_EXT_SENSOR,	DEVIO_DATA_FLOAT,isFr? "HYSTERESIS_BAS_CAPTEUR_EXT":"HYSTERESIS_LOW_EXT_SENSOR","",Model,deviceID, "","Temperature",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HYSTERESIS_HIGH_EXT_SENSOR,	DEVIO_DATA_FLOAT,isFr? "HYSTERESIS_HAUT_CAPTEUR_EXT":"HYSTERESIS_HIGH_EXT_SENSOR","",Model,deviceID, "","Temperature",OneDevice);
	
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_SUPERSAMPLING_FACTOR,		DEVIO_DATA_BYTE,isFr? "FacteurSurEchantillonnage":"SuperSamplingFactor","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_REPETITIONS_NBR,				DEVIO_DATA_BYTE,isFr? "NombreRepititions":"RepetitionsNumber","",Model,deviceID, "","",OneDevice);

		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_PERIOD_SENSOR_DATA,			DEVIO_DATA_UINT,isFr? "PeriodeDonneesCapteur":"PeriodDataSensor","",Model,deviceID, "","Seconde",OneDevice);
	}
	else if(Model == MODEL_ADEUNIS_TEMP_V3 || Model == MODEL_ADEUNIS_TEMP_V4)
	{
		if(Model == MODEL_ADEUNIS_TEMP_V4) 
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ALERT_CODE,	DEVIO_DATA_BOOL,isFr? "CodeAlert":"AlertCode","",Model,deviceID, "","0=Normal 1=forbidden",OneDevice);

		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_BATTERY,						DEVIO_DATA_BOOL,isFr? "Batterie":"Battery","",Model,deviceID, "","1=faible 0=OK",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_INT_TEMP_V3,					DEVIO_DATA_FLOAT,isFr? "TEMP_CAPTEUR_INT":"INT_SENSOR_TEMP","",Model,deviceID, "","Temperature",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_EXT_TEMP_V3,					DEVIO_DATA_FLOAT,isFr? "TEMP_CAPTEUR_EXT":"EXT_SENSOR_TEMP","",Model,deviceID, "","Temperature",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ERR_CONFIG,					DEVIO_DATA_BOOL,"ERR_CONFIG","",Model,deviceID, "","0=No Error 1=Error",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TWO_CHANNELS,				DEVIO_DATA_BOOL,isFr? "DeuxCanaux":"TwoChannels","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ALARM_LOW_INT_TEMP,			DEVIO_DATA_BOOL,isFr? "AlarmeBasseTempInt":"IntTempLowAlarm","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ALARM_HIGH_INT_TEMP,			DEVIO_DATA_BOOL,isFr? "AlarmeHauteTempInt":"IntTempHighAlarm","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ALARM_INT_TEMP,				DEVIO_DATA_FLOAT,isFr? "ValeurAlarmeTempInt":"IntTempAlarmValue","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ALARM_LOW_EXT_TEMP,			DEVIO_DATA_BOOL,isFr? "AlarmeBasseTempExt":"ExtTempLowAlarm","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ALARM_HIGH_EXT_TEMP,			DEVIO_DATA_BOOL,isFr? "AlarmeHauteTempExt":"ExtTempHighAlarm","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ALARM_EXT_TEMP,				DEVIO_DATA_FLOAT,isFr? "ValeurAlarmeTempExt":"ExtTempAlarmValue","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_REDUNDANT_DATA,				DEVIO_DATA_USHORT,isFr? "DonneesRedondantes":"RedundantData","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ACQUISITION_PERIOD,			DEVIO_DATA_USHORT,isFr? "PeriodAcquisition":"AcquisitionPeriod","",Model,deviceID, "","Seconde",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_BACKUP_NBR,					DEVIO_DATA_USHORT,isFr? "NbrSauvegarde":"BackupNbr","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_SCAN_NBR,					DEVIO_DATA_USHORT,isFr? "NbrScrutations":"ScanNbr","",Model,deviceID, "","",OneDevice);
	}
	else if(Model == MODEL_ADEUNIS_DELTA_P)
	{
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_BATTERY,						DEVIO_DATA_BOOL,isFr? "Batterie":"Battery","",Model,deviceID, "","1=faible 0=OK",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ERR_CONFIG,					DEVIO_DATA_BOOL,"ERR_CONFIG","",Model,deviceID, "","0=No Error 1=Error",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ALARM_HIGH_DELTA_P,			DEVIO_DATA_BOOL,isFr? "ALARM_HIGH_DELTA_P":"ALARM_HIGH_DELTA_P","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ALARM_DELTA_P,				DEVIO_DATA_FLOAT,isFr? "ALARM_DELTA_P":"ALARM_DELTA_P","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ALARM_HIGH_0_10,				DEVIO_DATA_BOOL,isFr? "ALARM_HIGH_0_10":"ALARM_HIGH_0_10","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ALARM_0_10,					DEVIO_DATA_FLOAT,isFr? "ALARM_0_10":"ALARM_0_10","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_DELTA_P,						DEVIO_DATA_FLOAT,isFr? "DELTA_P":"DELTA_P","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_0_10,						DEVIO_DATA_FLOAT,isFr? "0_10":"0_10","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ACQUISITION_PERIOD,			DEVIO_DATA_USHORT,isFr? "PeriodAcquisition":"AcquisitionPeriod","",Model,deviceID, "","Seconde",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_BACKUP_NBR,					DEVIO_DATA_USHORT,isFr? "NbrSauvegarde":"BackupNbr","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_SCAN_NBR,					DEVIO_DATA_USHORT,isFr? "NbrScrutations":"ScanNbr","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ACQUISITION_PERIOD_0_10,		DEVIO_DATA_USHORT,isFr? "PeriodAcquisition_0_10":"AcquisitionPeriod_0_10","",Model,deviceID, "","Seconde",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_BACKUP_NBR_0_10,				DEVIO_DATA_USHORT,isFr? "NbrSauvegarde_0_10":"BackupNbr_0_10","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_SCAN_NBR_0_10,				DEVIO_DATA_USHORT,isFr? "NbrScrutations_0_10":"ScanesNbr_0_10","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CURRENT_STATE_TOR1,			DEVIO_DATA_BOOL,isFr? "EtatCourantTOR1":"CurrentStateTOR1","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CURRENT_STATE_TOR2,			DEVIO_DATA_BOOL,isFr? "EtatCourantTOR2":"CurrentStateTOR2","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_PREVIOUS_STATE_TOR1,			DEVIO_DATA_BOOL,isFr? "EtatPrecedenteTOR1":"PreviousStateTOR1","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_PREVIOUS_STATE_TOR2,			DEVIO_DATA_BOOL,isFr? "EtatPrecedenteTOR2":"PreviousStateTOR2","",Model,deviceID, "","",OneDevice);

		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_GLOBAL_COUNTER_TOR1,			DEVIO_DATA_UINT,isFr?"CompteurGlobalTOR1":"GlobalCounterTOR1","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_GLOBAL_COUNTER_TOR2,			DEVIO_DATA_UINT,isFr?"CompteurGlobalTOR2":"GlobalCounterTOR2","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_INSTANT_COUNTER_TOR1,		DEVIO_DATA_UINT,isFr?"CompteurInstantaneTOR1":"InstantCounterTOR1","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_INSTANT_COUNTER_TOR2,		DEVIO_DATA_UINT,isFr?"CompteurInstantaneTOR2":"InstantCounterTOR2","",Model,deviceID, "","",OneDevice);
	}
	else if(Model == MODEL_ADEUNIS_PULSE)
	{
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_BATTERY,						DEVIO_DATA_BOOL,isFr? "Batterie":"Battery","",Model,deviceID, "","1=faible 0=OK",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ERR_CONFIG,					DEVIO_DATA_BOOL,"ERR_CONFIG","",Model,deviceID, "","0=No Error 1=Error",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_PRODUCT_MODE,				DEVIO_DATA_BYTE, isFr? "ModeProduit":"ProductMode","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_DEBOUNCE_PERIOD,				DEVIO_DATA_BYTE, isFr? "PeriodeFiltrage":"DebouncePeriod","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_FLOW_PERIOD,					DEVIO_DATA_USHORT, isFr? "PeriodeDebit":"FlowPeriod","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_OverflowThresholdA,			DEVIO_DATA_USHORT, isFr? "SeuilSurdebitA":"OverflowThresholdA","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_OverflowThresholdB,			DEVIO_DATA_USHORT, isFr? "SeuilSurdebitB":"OverflowThresholdB","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_LeakThresholdA,				DEVIO_DATA_USHORT, isFr? "SeuilFuiteA":"LeakThresholdA","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_LeakThresholdB,				DEVIO_DATA_USHORT, isFr? "SeuilFuiteB":"LeakThresholdB","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_RegularFlowNbrA,				DEVIO_DATA_USHORT, isFr? "NbrDebitNormalA":"RegularFlowNbrA","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_RegularFlowNbrB,				DEVIO_DATA_USHORT, isFr? "NbrDebitNormalB":"RegularFlowNbrB","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_FraudScanPeriod1,			DEVIO_DATA_BYTE, isFr? "PeriodeAcqFraudeA":"FraudScanPeriodA","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_FraudScanAlarmNbr1,			DEVIO_DATA_BYTE, isFr? "NbrAcqAlarmeFraudeA":"FraudScanAlarmNbrA","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_FraudScanPeriod2,			DEVIO_DATA_BYTE, isFr? "PeriodeAcqFraudeB":"FraudScanPeriodB","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_FraudScanAlarmNbr2,			DEVIO_DATA_BYTE, isFr? "NbrAcqAlarmeFraudeB":"FraudScanAlarmNbrB","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_RedundantDataPulse,			DEVIO_DATA_BYTE, isFr? "NbrDonneesRedondantes":"RedundantDataNbr","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_AlarmOverflowA,				DEVIO_DATA_BOOL, isFr? "AlarmeSurdebitA":"AlarmOverflowA","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_AlarmOverflowB,				DEVIO_DATA_BOOL, isFr? "AlarmeSurdebitB":"AlarmOverflowB","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_AlarmFraudA,					DEVIO_DATA_BOOL, isFr? "AlarmeFraudeA":"AlarmFraudA","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_AlarmFraudB,					DEVIO_DATA_BOOL, isFr? "AlarmeFraudeB":"AlarmFraudB","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_AlarmLeakA,					DEVIO_DATA_BOOL, isFr? "AlarmFuiteA":"AlarmLeakA","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_AlarmLeakB,					DEVIO_DATA_BOOL, isFr? "AlarmFuiteB":"AlarmLeakB","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_MaxFlowA,					DEVIO_DATA_USHORT, isFr? "DebitMaxA":"MaxFlowA","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_MaxFlowB,					DEVIO_DATA_USHORT, isFr? "DebitMaxB":"MaxFlowB","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_MinFlowA,					DEVIO_DATA_USHORT, isFr? "DebitMinA":"MinFlowA","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_MinFlowB,					DEVIO_DATA_USHORT, isFr? "DebitMinB":"MinFlowB","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_AlarmFlowA,					DEVIO_DATA_USHORT, isFr? "ValeurAlarmeDebitA":"AlarmFlowValueA","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_AlarmFlowB,					DEVIO_DATA_USHORT, isFr? "ValeurAlarmeDebitB":"AlarmFlowValueB","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_PeriodicDataCounterA,		DEVIO_DATA_UINT, isFr? "CompteurA":"CounterA","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_PeriodicDataCounterB,		DEVIO_DATA_UINT, isFr? "CompteurB":"CounterB","",Model,deviceID, "","",OneDevice);
	}
	else if(Model == MODEL_ADEUNIS_DRY_CONTACTS || Model == MODEL_ADEUNIS_DRY_CONTACTS_V2)
	{
		if(Model == MODEL_ADEUNIS_DRY_CONTACTS) 
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CMD_OUTPUT, DEVIO_DATA_BOOL,"CommandOutput","",Model,deviceID, "","",OneDevice);

		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_BATTERY,						DEVIO_DATA_BOOL,isFr? "Batterie":"Battery","",Model,deviceID, "","1=faible 0=OK",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CURRENT_STATE_TOR1,			DEVIO_DATA_BOOL,isFr? "EtatCourantTOR1":"CurrentStateTOR1","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CURRENT_STATE_TOR2,			DEVIO_DATA_BOOL,isFr? "EtatCourantTOR2":"CurrentStateTOR2","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CURRENT_STATE_TOR3,			DEVIO_DATA_BOOL,isFr? "EtatCourantTOR3":"CurrentStateTOR3","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CURRENT_STATE_TOR4,			DEVIO_DATA_BOOL,isFr? "EtatCourantTOR4":"CurrentStateTOR4","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_PREVIOUS_STATE_TOR1,			DEVIO_DATA_BOOL,isFr? "EtatPrecedenteTOR1":"PreviousStateTOR1","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_PREVIOUS_STATE_TOR2,			DEVIO_DATA_BOOL,isFr? "EtatPrecedenteTOR2":"PreviousStateTOR2","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_PREVIOUS_STATE_TOR3,			DEVIO_DATA_BOOL,isFr? "EtatPrecedenteTOR3":"PreviousStateTOR3","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_PREVIOUS_STATE_TOR4,			DEVIO_DATA_BOOL,isFr? "EtatPrecedenteTOR4":"PreviousStateTOR4","",Model,deviceID, "","",OneDevice);

		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TYPE_TOR1,					DEVIO_DATA_BYTE,"TYPE_TOR1","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TYPE_TOR2,					DEVIO_DATA_BYTE,"TYPE_TOR2","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TYPE_TOR3,					DEVIO_DATA_BYTE,"TYPE_TOR3","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TYPE_TOR4,					DEVIO_DATA_BYTE,"TYPE_TOR4","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CUSTODY_PERIOD_TOR1,			DEVIO_DATA_BYTE,isFr? "PeriodeDeGardeTOR1":"CustodyPeriodTOR1","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CUSTODY_PERIOD_TOR2,			DEVIO_DATA_BYTE,isFr? "PeriodeDeGardeTOR2":"CustodyPeriodTOR2","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CUSTODY_PERIOD_TOR3,			DEVIO_DATA_BYTE,isFr? "PeriodeDeGardeTOR3":"CustodyPeriodTOR3","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CUSTODY_PERIOD_TOR4,			DEVIO_DATA_BYTE,isFr? "PeriodeDeGardeTOR4":"CustodyPeriodTOR4","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_REPETITIONS_NBR,				DEVIO_DATA_BYTE,isFr? "NombreRepititions":"RepetitionsNumber","",Model,deviceID, "","",OneDevice);

		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_INFOS_TOR1,					DEVIO_DATA_UINT,"INFOS_TOR1","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_INFOS_TOR2,					DEVIO_DATA_UINT,"INFOS_TOR2","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_INFOS_TOR3,					DEVIO_DATA_UINT,"INFOS_TOR3","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_INFOS_TOR4,					DEVIO_DATA_UINT,"INFOS_TOR4","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_PERIOD_SENSOR_DATA,			DEVIO_DATA_UINT,isFr? "PeriodeDonneesCapteur":"PeriodDataSensor","",Model,deviceID, "","Seconde",OneDevice);
	}
	else if (Model.find(MODEL_ADEUNIS_TIC) == 0)
	{
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ERR_CONFIG,					DEVIO_DATA_BOOL,"ERR_CONFIG","",Model,deviceID, "","0=No Error 1=Error",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ERR_TIC,						DEVIO_DATA_BOOL,"ERR_TIC","",Model,deviceID, "","0=No Error 1=Error",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CNX_MODE,					DEVIO_DATA_BOOL,"CNX_MODE","",Model,deviceID, "","0=ABP 1=OTAA",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ADR,							DEVIO_DATA_BOOL,"ADR","",Model,deviceID, "","0=OFF 1=ON",OneDevice);

		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ALARM_SENDING,				DEVIO_DATA_BYTE,isFr? "Cause envoie":"cause sending","",Model,deviceID, "","",OneDevice);

		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ACQUISITION_PERIOD,			DEVIO_DATA_USHORT,isFr? "PeriodAcquisition":"AcquisitionPeriod","",Model,deviceID, "","Seconde",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ISSUE_PERIOD,				DEVIO_DATA_UINT,isFr? "PeriodEmission":"IssuePeriod","",Model,deviceID, "","Minute",OneDevice);
			
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ALARM_LABEL,					DEVIO_DATA_STRING,isFr?"EtiquetteAlarme":"AlarmLabel","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ALARM_VALUE,					DEVIO_DATA_STRING,isFr?"ValeurAlarme":"AlarmValue","",Model,deviceID, "","",OneDevice);

		int fieldno = 1;
		for (FormatList::iterator fli = m_ticFormatList.begin(); fli != m_ticFormatList.end(); ++fli)
		{
			std::string format = (*fli).format;
			for (size_t fi = 0; fi < format.size(); ++fi)
			{
				e_DEVIO_Objects type = DEVIO_DATA_LONG;
				char ftype = tolower(format[fi]);
				if (ftype == 's')
					type = DEVIO_DATA_USHORT;
				else if (ftype == 'f')
					type = DEVIO_DATA_FLOAT;
				else if (ftype == 't')
					type = DEVIO_DATA_STRING;

				std::ostringstream ossName, ossFrName, ossAddress;
				ossAddress << "LABEL-" << fieldno;
				ossFrName << "Etiquette" << fieldno;
				ossName << "Label" << fieldno;

				DecodeTools::insertBlocData(m_interface, bloc, histo, ossAddress.str(), type,
					isFr ? ossFrName.str() : ossName.str(),"",
					Model, deviceID, "", "", OneDevice);

				fieldno++;
			}
		}
	}
	else if(Model == MODEL_ADEUNIS_COMFORT || Model == MODEL_ADEUNIS_COMFORT_V2)
	{
		if(Model == MODEL_ADEUNIS_COMFORT) 
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CNX_MODE,				DEVIO_DATA_BOOL,"CNX_MODE","",Model,deviceID, "","0=ABP 1=OTAA",OneDevice);

		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_BATTERY,						DEVIO_DATA_BOOL,isFr? "Batterie":"Battery","",Model,deviceID, "","1=faible 0=OK",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ERR_CONFIG,					DEVIO_DATA_BOOL,"ERR_CONFIG","",Model,deviceID, "","0=No Error 1=Error",OneDevice);	
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ADR,							DEVIO_DATA_BOOL,"ADR","",Model,deviceID, "","0=OFF 1=ON",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HIGH_TEMP,					DEVIO_DATA_BOOL,isFr?"TemperatureHaute":"HighTemperature","",Model,deviceID, "","0=inactive alarm 1=active alarm",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HIGH_HUM,					DEVIO_DATA_BOOL,isFr?"HumiditeHaute":"HighHumidity","",Model,deviceID, "","0=inactive alarm 1=active alarm",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CURRENT_STATE_TOR1,			DEVIO_DATA_BOOL,isFr? "EtatCourantTOR1":"CurrentStateTOR1","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CURRENT_STATE_TOR2,			DEVIO_DATA_BOOL,isFr? "EtatCourantTOR2":"CurrentStateTOR2","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_PREVIOUS_STATE_TOR1,			DEVIO_DATA_BOOL,isFr? "EtatPrecedenteTOR1":"PreviousStateTOR1","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_PREVIOUS_STATE_TOR2,			DEVIO_DATA_BOOL,isFr? "EtatPrecedenteTOR2":"PreviousStateTOR2","",Model,deviceID, "","",OneDevice);

		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_GLOBAL_COUNTER_TOR1,			DEVIO_DATA_UINT,isFr?"CompteurGlobalTOR1":"GlobalCounterTOR1","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_GLOBAL_COUNTER_TOR2,			DEVIO_DATA_UINT,isFr?"CompteurGlobalTOR2":"GlobalCounterTOR2","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_INSTANT_COUNTER_TOR1,		DEVIO_DATA_UINT,isFr?"CompteurInstantaneTOR1":"InstantCounterTOR1","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_INSTANT_COUNTER_TOR2,		DEVIO_DATA_UINT,isFr?"CompteurInstantaneTOR2":"InstantCounterTOR2","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ISSUE_PERIOD,				DEVIO_DATA_UINT,isFr? "PeriodEmission":"IssuePeriod","",Model,deviceID, "","Seconde",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_BACKUP_PERIOD,				DEVIO_DATA_UINT,isFr? "PeriodSauvegarde":"BackupPeriod","",Model,deviceID, "","Seconde",OneDevice);

		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TEMP,						DEVIO_DATA_DOUBLE,"Temperature","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HUM,							DEVIO_DATA_DOUBLE,isFr? "Humidite":"Humidity","",Model,deviceID, "","",OneDevice);

		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ACQUISITION_PERIOD,			DEVIO_DATA_USHORT,isFr? "PeriodAcquisition":"AcquisitionPeriod","",Model,deviceID, "","Seconde",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_BACKUP_NBR,					DEVIO_DATA_USHORT,isFr? "NbrSauvegarde":"BackupNbr","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_SCAN_NBR,					DEVIO_DATA_USHORT,isFr? "NbrScrutations":"ScanesNbr","",Model,deviceID, "","",OneDevice);
	}
	else if(Model == MODEL_ADEUNIS_MODBUS)
	{
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_BATTERY,						DEVIO_DATA_BOOL,isFr? "Batterie":"Battery","",Model,deviceID, "","1=faible 0=OK",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ERR_CONFIG,					DEVIO_DATA_BOOL,"ERR_CONFIG","",Model,deviceID, "","0=No Error 1=Error",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ERR_READ,					DEVIO_DATA_BOOL,"ERR_READ","",Model,deviceID, "","0=No Error 1=Error",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CNX_MODE,					DEVIO_DATA_BOOL,"CNX_MODE","",Model,deviceID, "","0=ABP 1=OTAA",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ADR,							DEVIO_DATA_BOOL,"ADR","",Model,deviceID, "","0=OFF 1=ON",OneDevice);

		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_BUS_TYPE,					DEVIO_DATA_BYTE,isFr? "TypeDeBus":"BusType","",Model,deviceID, "","0= RS485 1= RS232",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_STOP_BITES,					DEVIO_DATA_BYTE,isFr? "BitesDeStop":"StopBites","",Model,deviceID, "","0= 1bit 1= 2bits",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_PARITY,						DEVIO_DATA_BYTE,isFr? "Parite":"Parity","",Model,deviceID, "","0= aucune 1= paire 2= impaire",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_BAUD_RATE,					DEVIO_DATA_BYTE,isFr? " DebitEnBauds":"BaudRate","",Model,deviceID, "","",OneDevice);

		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_DOWN_FRAME_CODE,				DEVIO_DATA_BYTE,"DOWN_FRAME_CODE","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_REQUEST_STATUS,				DEVIO_DATA_BYTE,isFr? "StatutDeLaDemande":"RequestStatus","",Model,deviceID, "","1= success 2= generic 3= invalidRequest",OneDevice);

		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ISSUE_PERIOD,				DEVIO_DATA_UINT,isFr? "PeriodEmission":"IssuePeriod","",Model,deviceID, "","Seconde",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_EXT_SUPPLY_TIME,				DEVIO_DATA_UINT,isFr? "tempsalimentationExt":"ExternalSupplyTime","",Model,deviceID, "","Seconde",OneDevice);

		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ACQUISITION_PERIOD,			DEVIO_DATA_USHORT,isFr? "PeriodAcquisition":"AcquisitionPeriod","",Model,deviceID, "","Seconde",OneDevice);
		
		if(m_interface =="sigfox")
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_REPETITIONS_NBR,			DEVIO_DATA_BYTE,isFr? "NombreRepititions":"RepetitionsNumber","",Model,deviceID, "","",OneDevice);
	}
	else if(Model == MODEL_ADEUNIS_ANALOG)
	{
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_BATTERY,						DEVIO_DATA_BOOL,isFr? "Batterie":"Battery","",Model,deviceID, "","1=faible 0=OK",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CNX_MODE,					DEVIO_DATA_BOOL,"CNX_MODE","",Model,deviceID, "","0=ABP 1=OTAA",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ADR,							DEVIO_DATA_BOOL,"ADR","",Model,deviceID, "","0=OFF 1=ON",OneDevice);

		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_PERIOD_SENSOR_DATA,			DEVIO_DATA_UINT,isFr? "PeriodeDonneesCapteur":"PeriodDataSensor","",Model,deviceID, "","Seconde",OneDevice);

		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ALARM_THRESHOLD_A,			DEVIO_DATA_BYTE,isFr? "AlarmSeuil_A":"AlarmThreshold_A","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ALARM_THRESHOLD_B,			DEVIO_DATA_BYTE,isFr? "AlarmSeuil_B":"AlarmThreshold_B","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ALARM_TOR_A,					DEVIO_DATA_BYTE,isFr? "AlarmTOR_A":"AlarmTOR_A","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ALARM_TOR_B,					DEVIO_DATA_BYTE,isFr? "AlarmTOR_B":"AlarmTOR_B","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_WAITING_PERIOD_A,			DEVIO_DATA_BYTE,isFr? "PeriodeAttente_A":"WaittingPeriod_A","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_WAITING_PERIOD_A,			DEVIO_DATA_BYTE,isFr? "PeriodeAttente_B":"WaittingPeriod_B","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CONF_SENSOR_A,				DEVIO_DATA_BYTE,isFr? "ConfCapteur_A":"ConfSensor_A","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CONF_SENSOR_B,				DEVIO_DATA_BYTE,isFr? "ConfCapteur_B":"ConfSensor_B","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_REPETITIONS_NBR,				DEVIO_DATA_BYTE,isFr? "NombreRepititions":"RepetitionsNumber","",Model,deviceID, "","",OneDevice);

		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HIGH_THRESHOLD_A,			DEVIO_DATA_UINT,isFr? "SeuilHaut_A":"HighThreshold_A","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HIGH_THRESHOLD_B,			DEVIO_DATA_UINT,isFr? "SeuilHaut_B":"HighThreshold_B","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_LOW_THRESHOLD_A,				DEVIO_DATA_UINT,isFr? "SeuilBas_A":"LowThreshold_A","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_LOW_THRESHOLD_B,				DEVIO_DATA_UINT,isFr? "SeuilBas_B":"LowThreshold_B","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HIGH_HYSTERESIS_A,			DEVIO_DATA_UINT,isFr? "HysterSeuilHaut_A":"HighThresholdHyster_A","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HIGH_HYSTERESIS_B,			DEVIO_DATA_UINT,isFr? "HysterSeuilHaut_B":"HighThresholdHyster_B","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_LOW_HYSTERESIS_A,			DEVIO_DATA_UINT,isFr? "HysterSeuilBas_A":"LowThresholdHyster_A","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_LOW_HYSTERESIS_B,			DEVIO_DATA_UINT,isFr? "HysterSeuilBas_B":"LowThresholdHyster_B","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_VALUE_SENSOR_A,				DEVIO_DATA_UINT,isFr? "ValeurCapteur_A":"ValueSensor_A","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_VALUE_SENSOR_B,				DEVIO_DATA_UINT,isFr? "ValeurCapteur_B":"ValueSensor_B","",Model,deviceID, "","",OneDevice);
	}
	else if(Model == MODEL_ADEUNIS_MOTION)
	{
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_BATTERY,						DEVIO_DATA_BOOL,isFr? "Batterie":"Battery","",Model,deviceID, "","1=faible 0=OK",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_APP_FLAG_1,					DEVIO_DATA_BOOL,"APP_FLAG_1","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CNX_MODE,					DEVIO_DATA_BOOL,"CNX_MODE","",Model,deviceID, "","0=ABP 1=OTAA",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ADR,							DEVIO_DATA_BOOL,"ADR","",Model,deviceID, "","0=OFF 1=ON",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CURRENT_STATE_TOR1,			DEVIO_DATA_BOOL,isFr? "EtatCourantTOR1":"CurrentStateTOR1","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CURRENT_STATE_TOR2,			DEVIO_DATA_BOOL,isFr? "EtatCourantTOR2":"CurrentStateTOR2","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_PREVIOUS_STATE_TOR1,			DEVIO_DATA_BOOL,isFr? "EtatPrecedenteTOR1":"PreviousStateTOR1","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_PREVIOUS_STATE_TOR2,			DEVIO_DATA_BOOL,isFr? "EtatPrecedenteTOR2":"PreviousStateTOR2","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ALARM_HIGH_LUM,				DEVIO_DATA_BOOL,isFr? "AlarmeHauteLuminosite":"AlarmHighLuminosity","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ALARM_DETECTED_PRESENCE,		DEVIO_DATA_BOOL,isFr? "AlarmePresenceDetectee":"AlarmDetectedPresence","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_PRESENCE_STATE,				DEVIO_DATA_BOOL,isFr? "EtatPresence":"PresenceState","",Model,deviceID, "","",OneDevice);

		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_REPETITIONS_NBR,				DEVIO_DATA_BYTE,isFr? "NombreRepititions":"RepetitionsNumber","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_DEBOUNCE_DURATION_TOR_1,		DEVIO_DATA_BYTE,isFr? "DureeAntiRebondTOR1":"DebounceDurationTOR1","",Model,deviceID, "","ms",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_EVENT_TYPE_TOR_1,			DEVIO_DATA_BYTE,isFr? "EvenementTOR1":"EventTOR1","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_DEBOUNCE_DURATION_TOR_2,		DEVIO_DATA_BYTE,isFr? "DureeAntiRebondTOR2":"DebounceDurationTOR2","",Model,deviceID, "","ms",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_EVENT_TYPE_TOR_2,			DEVIO_DATA_BYTE,isFr? "EvenementTOR2":"EventTOR2","",Model,deviceID, "","",OneDevice);


		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ACQUISITION_PERIOD,			DEVIO_DATA_USHORT,isFr? "PeriodAcquisition":"AcquisitionPeriod","",Model,deviceID, "","Seconde",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_PRESENCE,					DEVIO_DATA_USHORT,"Presence","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_LUM,							DEVIO_DATA_USHORT,isFr? "Luminosite":"Luminosity","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_THRESHOLD_TOR_1,				DEVIO_DATA_USHORT,isFr? "SeuilTOR1":"ThresholdTOR1","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_THRESHOLD_TOR_2,				DEVIO_DATA_USHORT,isFr? "SeuilTOR2":"ThresholdTOR2","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ALARM_PRESENCE,				DEVIO_DATA_USHORT,isFr? "AlarmePresence":"PresenceAlarm","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ALARM_LUM,					DEVIO_DATA_USHORT,isFr? "AlarmeLuminosite":"LuminosityAlarm","",Model,deviceID, "","",OneDevice);		
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_SCAN_NBR,					DEVIO_DATA_USHORT,isFr? "NbrScrutations":"ScanNbr","",Model,deviceID, "","",OneDevice);

		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_INHIBITION_TIME,				DEVIO_DATA_UINT,isFr?"TempsInhibition":"InhibitionTime","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_GLOBAL_COUNTER_TOR1,			DEVIO_DATA_UINT,isFr?"CompteurGlobalTOR1":"GlobalCounterTOR1","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_GLOBAL_COUNTER_TOR2,			DEVIO_DATA_UINT,isFr?"CompteurGlobalTOR2":"GlobalCounterTOR2","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_INSTANT_COUNTER_TOR1,		DEVIO_DATA_UINT,isFr?"CompteurInstantaneTOR1":"InstantCounterTOR1","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_INSTANT_COUNTER_TOR2,		DEVIO_DATA_UINT,isFr?"CompteurInstantaneTOR2":"InstantCounterTOR2","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_PERIOD_SENSOR_DATA,			DEVIO_DATA_UINT,isFr? "PeriodeDonneesCapteur":"PeriodDataSensor","",Model,deviceID, "","",OneDevice);
	}
}
}}
