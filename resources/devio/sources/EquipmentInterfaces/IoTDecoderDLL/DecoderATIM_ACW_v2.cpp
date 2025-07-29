//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4244 4275 4786 4251)
#endif

#include "DecoderATIM_ACW_v2.h"
#include "ATIM.h"
#include <DevIOKitValue.h>

namespace DevIO { namespace IoT {

void DecoderATIM_ACW_v2::MessageData::operator=(const MessageData& msgData)
{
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

		RSSI = msgData.RSSI ;
	}

	if (msgData.DownlinkAllowed.validAndNewerThan(DownlinkAllowed))
	{
		if (!DownlinkAllowed.valid())
			usDataNumber += 1;

		DownlinkAllowed = msgData.DownlinkAllowed;
	}

	if( msgData.Kind.validAndNewerThan(Kind) )
	{
		if( !Kind.valid())
			usDataNumber += 1;

		Kind = msgData.Kind ;
	}

	if( msgData.Test.validAndNewerThan(Test) )
	{
		if( !Test.valid())
			usDataNumber += 1;

		Test = msgData.Test ;
	}

	if( msgData.Di1.validAndNewerThan(Di1) )
	{
		if( !Di1.valid())
			usDataNumber += 1;

		Di1 = msgData.Di1 ;
	}

	if( msgData.Di2.validAndNewerThan(Di2) )
	{
		if( !Di2.valid())
			usDataNumber += 1;

		Di2 = msgData.Di2 ;
	}

	if( msgData.Di3.validAndNewerThan(Di3) )
	{
		if( !Di3.valid())
			usDataNumber += 1;

		Di3 = msgData.Di3 ;
	}

	if( msgData.Di4 .validAndNewerThan(Di4))
	{
		if( !Di4.valid())
			usDataNumber += 1;

		Di4 = msgData.Di4 ;
	}

	if( msgData.AlarmDi1.validAndNewerThan(AlarmDi1) )
	{
		if( !AlarmDi1.valid())
			usDataNumber += 1;

		AlarmDi1 = msgData.AlarmDi1 ;
	}

	if( msgData.AlarmDi2.validAndNewerThan(AlarmDi2) )
	{
		if( !AlarmDi2.valid())
			usDataNumber += 1;

		AlarmDi2 = msgData.AlarmDi2 ;
	}

	if( msgData.AlarmDi3.validAndNewerThan(AlarmDi3) )
	{
		if( !AlarmDi3.valid())
			usDataNumber += 1;

		AlarmDi3 = msgData.AlarmDi3 ;
	}

	if( msgData.AlarmDi4 .validAndNewerThan(AlarmDi4))
	{
		if( !AlarmDi4.valid())
			usDataNumber += 1;

		AlarmDi4 = msgData.AlarmDi4 ;
	}

	if( msgData.Temperature.validAndNewerThan(Temperature) )
	{
		if( !Temperature.valid())
			usDataNumber += 1;

		Temperature = msgData.Temperature ;
	}

	if( msgData.Temperature2.validAndNewerThan(Temperature2) )
	{
		if( !Temperature2.valid())
			usDataNumber += 1;

		Temperature2 = msgData.Temperature2 ;
	}

	if( msgData.Humidity.validAndNewerThan(Humidity) )
	{
		if( !Humidity.valid())
			usDataNumber += 1;

		Humidity = msgData.Humidity;
	}

	if( msgData.Voltage.validAndNewerThan(Voltage) )
	{
		if( !Voltage.valid())
			usDataNumber += 1;

		Voltage = msgData.Voltage ;
	}

	if( msgData.Current.validAndNewerThan(Current) )
	{
		if( !Current.valid())
			usDataNumber += 1;

		Current = msgData.Current ;
	}

	if( msgData.LowTemp.validAndNewerThan(LowTemp))
	{
		if( !LowTemp.valid())
			usDataNumber += 1;

		LowTemp = msgData.LowTemp ;
	}

	if( msgData.HighTemp.validAndNewerThan(HighTemp) )
	{
		if( !HighTemp.valid())
			usDataNumber += 1;

		HighTemp = msgData.HighTemp ;
	}

	if( msgData.LowTemp2.validAndNewerThan(LowTemp2) )
	{
		if( !LowTemp2.valid())
			usDataNumber += 1;

		LowTemp2 = msgData.LowTemp2 ;
	}

	if( msgData.HighTemp2.validAndNewerThan(HighTemp2) )
	{
		if( !HighTemp2.valid())
			usDataNumber += 1;

		HighTemp2 = msgData.HighTemp2 ;
	}

	if( msgData.LowVolt.validAndNewerThan(LowVolt) )
	{
		if( !LowVolt.valid())
			usDataNumber += 1;

		LowVolt = msgData.LowVolt ;
	}

	if( msgData.HighVolt.validAndNewerThan(HighVolt) )
	{
		if( !HighVolt.valid())
			usDataNumber += 1;

		HighVolt = msgData.HighVolt ;
	}

	if( msgData.LowCurr.validAndNewerThan(LowCurr) )
	{
		if( !LowCurr.valid())
			usDataNumber += 1;

		LowCurr = msgData.LowCurr ;
	}

	if( msgData.HighCurr.validAndNewerThan(HighCurr) )
	{
		if( !HighCurr.valid())
			usDataNumber += 1;

		HighCurr = msgData.HighCurr ;
	}

	if( msgData.Cut.validAndNewerThan(Cut) )
	{
		if( !Cut.valid())
			usDataNumber += 1;

		Cut = msgData.Cut ;
	}

	if( msgData.Index1.validAndNewerThan(Index1) )
	{
		if( !Index1.valid())
			usDataNumber += 1;

		Index1 = msgData.Index1 ;
	}

	if( msgData.Index2.validAndNewerThan(Index2) )
	{
		if( !Index2.valid())
			usDataNumber += 1;

		Index2 = msgData.Index2 ;
	}

	if( msgData.IndexC1.validAndNewerThan(IndexC1) )
	{
		if( !IndexC1.valid())
			usDataNumber += 1;

		IndexC1 = msgData.IndexC1 ;
	}

	if( msgData.IndexC2.validAndNewerThan(IndexC2))
	{
		if( !IndexC2.valid())
			usDataNumber += 1;

		IndexC2 = msgData.IndexC2 ;
	}

	if( msgData.VoltageIdle.validAndNewerThan(VoltageIdle) )
	{
		if( !VoltageIdle.valid())
			usDataNumber += 1;

		VoltageIdle = msgData.VoltageIdle ;
	}

	if( msgData.VoltageTx.validAndNewerThan(VoltageTx) )
	{
		if( !VoltageTx.valid())
			usDataNumber += 1;

		VoltageTx = msgData.VoltageTx ;
	}

	if( msgData.Counter.validAndNewerThan(Counter))
	{
		if( !Counter.valid())
			usDataNumber += 1;

		Counter = msgData.Counter ;
	}

	if( msgData.WaterLevel.validAndNewerThan(WaterLevel) )
	{
		if( !WaterLevel.valid())
			usDataNumber += 1;

		WaterLevel = msgData.WaterLevel ;
	}

	if( msgData.WaterLevelAlarm.validAndNewerThan(WaterLevelAlarm) )
	{
		if( !WaterLevelAlarm.valid())
			usDataNumber += 1;

		WaterLevelAlarm = msgData.WaterLevelAlarm ;
	}
	

	if( msgData.PirPresence.validAndNewerThan(PirPresence) )
	{
		if( !PirPresence.valid())
			usDataNumber += 1;

		PirPresence = msgData.PirPresence ;
	}

	if( msgData.BtnOnOff.validAndNewerThan(BtnOnOff) )
	{
		if( !BtnOnOff.valid())
			usDataNumber += 1;

		BtnOnOff = msgData.BtnOnOff ;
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

	if( msgData.iRespParam.validAndNewerThan(iRespParam))
	{
		if( !iRespParam.valid())
			usResponseNumber += 1;
		iRespParam = msgData.iRespParam ;
	}
	if( msgData.iRespDefaultSetting.validAndNewerThan(iRespDefaultSetting))
	{
		if( !iRespDefaultSetting.valid())
			usResponseNumber += 1;
		iRespDefaultSetting = msgData.iRespDefaultSetting ;
	}
	if( msgData.iRespWrongFrame.validAndNewerThan(iRespWrongFrame))
	{
		if( !iRespWrongFrame.valid())
			usResponseNumber += 1;
		iRespWrongFrame = msgData.iRespWrongFrame ;
	}
	if( msgData.byRespACWType.validAndNewerThan(byRespACWType))
	{
		if( !byRespACWType.valid())
			usResponseNumber += 1;
		byRespACWType = msgData.byRespACWType ;
	}
	if( msgData.byRespARMType.validAndNewerThan(byRespARMType))
	{
		if( !byRespARMType.valid())
			usResponseNumber += 1;
		byRespARMType = msgData.byRespARMType ;
	}
	if( msgData.usRespACWVersion.validAndNewerThan(usRespACWVersion))
	{
		if( !usRespACWVersion.valid())
			usResponseNumber += 1;
		usRespACWVersion = msgData.usRespACWVersion ;
	}
	if( msgData.usRespARMVersion.validAndNewerThan(usRespARMVersion))
	{
		if( !usRespARMVersion.valid())
			usResponseNumber += 1;
		usRespARMVersion = msgData.usRespARMVersion ;
	}
	if( msgData.ulRespARMID.validAndNewerThan(ulRespARMID))
	{
		if( !ulRespARMID.valid())
			usResponseNumber += 1;
		ulRespARMID = msgData.ulRespARMID ;
	}
	if( msgData.ulParamDate.validAndNewerThan(ulParamDate))
	{
		if( !ulParamDate.valid())
			usResponseNumber += 1;
		ulParamDate = msgData.ulParamDate ;
	}
	if( msgData.byParamKeepAlive.validAndNewerThan(byParamKeepAlive))
	{
		if( !byParamKeepAlive.valid())
			usResponseNumber += 1;
		byParamKeepAlive = msgData.byParamKeepAlive ;
	}
	if( msgData.fParamDelta.validAndNewerThan(fParamDelta))
	{
		if( !fParamDelta.valid())
			usResponseNumber += 1;
		fParamDelta = msgData.fParamDelta ;
	}
	if( msgData.fParamDelta2.validAndNewerThan(fParamDelta2))
	{
		if( !fParamDelta2.valid())
			usResponseNumber += 1;
		fParamDelta2 = msgData.fParamDelta2 ;
	}
	if( msgData.bParamMode.validAndNewerThan(bParamMode))
	{
		if( !bParamMode.valid())
			usResponseNumber += 1;
		bParamMode = msgData.bParamMode ;
	}
	if( msgData.fParamLowTemp.validAndNewerThan(fParamLowTemp))
	{
		if( !fParamLowTemp.valid())
			usResponseNumber += 1;
		fParamLowTemp = msgData.fParamLowTemp ;
	}
	if( msgData.fParamLowTemp2.validAndNewerThan(fParamLowTemp2))
	{
		if( !fParamLowTemp2.valid())
			usResponseNumber += 1;
		fParamLowTemp2 = msgData.fParamLowTemp2 ;
	}
	if( msgData.fParamHighTemp.validAndNewerThan(fParamHighTemp))
	{
		if( !fParamHighTemp.valid())
			usResponseNumber += 1;
		fParamHighTemp = msgData.fParamHighTemp ;
	}
	if( msgData.fParamHighTemp2.validAndNewerThan(fParamHighTemp2))
	{
		if( !fParamHighTemp2.valid())
			usResponseNumber += 1;
		fParamHighTemp2 = msgData.fParamHighTemp2 ;
	}
	if( msgData.byParamMinuteIssuePeriod.validAndNewerThan(byParamMinuteIssuePeriod))
	{
		if( !byParamMinuteIssuePeriod.valid())
			usResponseNumber += 1;
		byParamMinuteIssuePeriod = msgData.byParamMinuteIssuePeriod ;
	}
	if( msgData.usParamIssuePeriod.validAndNewerThan(usParamIssuePeriod))
	{
		if( !usParamIssuePeriod.valid())
			usResponseNumber += 1;
		usParamIssuePeriod = msgData.usParamIssuePeriod ;
	}
	if( msgData.byParamHourIssuePeriod.validAndNewerThan(byParamHourIssuePeriod))
	{
		if( !byParamHourIssuePeriod.valid())
			usResponseNumber += 1;
		byParamHourIssuePeriod = msgData.byParamHourIssuePeriod ;
	}
	if( msgData.byParamMinuteMeasurePeriod.validAndNewerThan(byParamMinuteMeasurePeriod))
	{
		if( !byParamMinuteMeasurePeriod.valid())
			usResponseNumber += 1;
		byParamMinuteMeasurePeriod = msgData.byParamMinuteMeasurePeriod ;
	}
	if( msgData.usParamMeasurePeriod.validAndNewerThan(usParamMeasurePeriod))
	{
		if( !usParamMeasurePeriod.valid())
			usResponseNumber += 1;
		usParamMeasurePeriod = msgData.usParamMeasurePeriod ;
	}
	if( msgData.byParamHourMeasurePeriod.validAndNewerThan(byParamHourMeasurePeriod))
	{
		if( !byParamHourMeasurePeriod.valid())
			usResponseNumber += 1;
		byParamHourMeasurePeriod = msgData.byParamHourMeasurePeriod ;
	}
	if( msgData.fParamTempOffset.validAndNewerThan(fParamTempOffset))
	{
		if( !fParamTempOffset.valid())
			usResponseNumber += 1;
		fParamTempOffset = msgData.fParamTempOffset ;
	}
	if( msgData.fParamTempOffset2.validAndNewerThan(fParamTempOffset2))
	{
		if( !fParamTempOffset2.valid())
			usResponseNumber += 1;
		fParamTempOffset2 = msgData.fParamTempOffset2 ;
	}
	if( msgData.bParamLoRaWAN.validAndNewerThan(bParamLoRaWAN))
	{
		if( !bParamLoRaWAN.valid())
			usResponseNumber += 1;
		bParamLoRaWAN = msgData.bParamLoRaWAN ;
	}
} 

//////////////////////////////////////////////////////////////////////////////////////////////
DecoderATIM_ACW_v2::DecoderATIM_ACW_v2(IInterface *piInterface,std::string model,DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName,const std::string& intf)
	: IDecoder(piInterface,model,historicalRequest,serverName,intf)
{
}
//Decoder le message
void DecoderATIM_ACW_v2::MessageData::setSnr(double aSNR,unsigned long aTime)
{
	this->SNR = makeParameter(aSNR, (long) aTime);
	this->usDataNumber++;
}
void DecoderATIM_ACW_v2::MessageData::setRssi(double aRssiValue,unsigned long aTime)
{
	this->RSSI = makeParameter(aRssiValue, (long) aTime);
	this->usDataNumber++;
}
void DecoderATIM_ACW_v2::MessageData::setDownlinkAllowed(std::string aDownlinkAllowedStr, unsigned long aTime)
{
	this->DownlinkAllowed = makeParameter((aDownlinkAllowedStr=="true") ? true:false, (long)aTime);
	this->usDataNumber++;
}
void DecoderATIM_ACW_v2::MessageData::setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime)
{
	this->LinkQuality = makeParameter(aLnkQuality, (long) aTime);
	this->usDataNumber++;
}
void DecoderATIM_ACW_v2::MessageData::setSeqNumber(unsigned int aSeqNumber,unsigned long aTime)
{
	this->SeqNumber = makeParameter((unsigned long) aSeqNumber, (long) aTime);
	this->usDataNumber++;
}
void DecoderATIM_ACW_v2::MessageData::setSignalLevel(BYTE aSignalLevel,unsigned long aTime)
{
	this->SignalLevel = makeParameter(aSignalLevel, (long) aTime);
	this->usDataNumber++;
}
void DecoderATIM_ACW_v2::MessageData::setFcnt(unsigned int aFcntValue,unsigned long aTime)
{
	this->fcnt = makeParameter(aFcntValue, (long) aTime);
	this->usDataNumber++;
}

bool DecoderATIM_ACW_v2::DecodeOneMessage(const std::string& type,const std::string& payload_cleartext,time_t& timestamp,CommonMsg& commonMsg)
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
		if (msgData.Kind == KeepAlive && data.size()>= 6)
		{
			msgData.VoltageIdle = makeParameter(SupplyVoltage(data[1], data[2]), msgData.Timestamp);
			msgData.VoltageTx = makeParameter(SupplyVoltage(data[3], data[4]), msgData.Timestamp);
			msgData.usDataNumber += 2;
		}
		else if (msgData.Kind == Test && data.size() >= 2)
		{
			msgData.Test = makeParameter((unsigned short)data[1], msgData.Timestamp);
			msgData.usDataNumber += 1;
		}
		else if (msgData.Kind == InterruptAlert2 && data.size() >= 3)
		{
			// Logique inversée
			msgData.Di1 = makeParameter((data[2] & 0x01) == 0, msgData.Timestamp);
			msgData.Di2 = makeParameter((data[2] & 0x02) == 0, msgData.Timestamp);
			msgData.Cut = makeParameter((data[2] & 0x04) == 0, msgData.Timestamp);
			msgData.usDataNumber += 3;

			if (boost::iequals(m_model, MODEL_ACW_V2_MR2) || boost::iequals(m_model, MODEL_ACW_V2_MR2_EX))
			{
				msgData.AlarmDi1 = makeParameter((data[2] & 0x01) == 0, msgData.Timestamp);
				msgData.AlarmDi2 = makeParameter((data[2] & 0x02) == 0, msgData.Timestamp);
				msgData.usDataNumber += 2; // Les alarmes 1 & 2
			}
		}
		else if (msgData.Kind == InterruptAlert && data.size() >= 2)
		{
			msgData.Di1 = makeParameter((data[1] & 0x04) != 0, msgData.Timestamp);
			msgData.Di2 = makeParameter((data[1] & 0x08) != 0, msgData.Timestamp);
			msgData.Di3 = makeParameter((data[1] & 0x20) != 0, msgData.Timestamp);
			msgData.Di4 = makeParameter((data[1] & 0x80) != 0, msgData.Timestamp);
			msgData.usDataNumber += 4;

			if(boost::iequals(m_model, MODEL_ACW_V2_DI4))
			{
				msgData.AlarmDi3 = makeParameter((data[1] & 0x20) != 0, msgData.Timestamp);
				msgData.AlarmDi4 = makeParameter((data[1] & 0x80) != 0, msgData.Timestamp);
				msgData.usDataNumber += 2; // Les alarmes 3 & 4
			}
		}
		else if (msgData.Kind == LowTempThresholdBegin && data.size() >= 3)
		{
			msgData.Temperature = makeParameter(TemperaturePT100(data[1], data[2]), msgData.Timestamp);
			msgData.LowTemp = makeParameter(true, msgData.Timestamp);
			msgData.usDataNumber += 2;
		}
		else if (msgData.Kind == LowTempThresholdEnd && data.size() >= 3)
		{
			msgData.Temperature = makeParameter( TemperaturePT100(data[1], data[2]), msgData.Timestamp);
			msgData.LowTemp = makeParameter( false, msgData.Timestamp);
			msgData.usDataNumber += 2;
		}
		else if (msgData.Kind == HighTempThresholdBegin && data.size() >= 3)
		{
			msgData.Temperature = makeParameter(TemperaturePT100(data[1], data[2]), msgData.Timestamp);
			msgData.HighTemp = makeParameter(true, msgData.Timestamp);
			msgData.usDataNumber += 2;
		}
		else if (msgData.Kind == HighTempThresholdEnd && data.size() >= 3)
		{
			msgData.Temperature = makeParameter( TemperaturePT100(data[1], data[2]), msgData.Timestamp);
			msgData.HighTemp = makeParameter( false, msgData.Timestamp);
			msgData.usDataNumber += 2;
		}
		else if (msgData.Kind == LowTempHumThresholdBegin && data.size() >= 5)
		{
			msgData.Temperature = makeParameter(TemperatureNum(data[1], data[2]), msgData.Timestamp);
			msgData.Humidity = makeParameter(HumidityNum(data[3], data[4]), msgData.Timestamp);
			msgData.LowTemp = makeParameter(true, msgData.Timestamp);
			msgData.usDataNumber += 3;
		}
		else if (msgData.Kind == LowTempHumThresholdEnd && data.size() >= 5)
		{
			msgData.Temperature = makeParameter( TemperatureNum(data[1], data[2]), msgData.Timestamp);
			msgData.Humidity = makeParameter( HumidityNum(data[3], data[4]), msgData.Timestamp);
			msgData.LowTemp = makeParameter( false, msgData.Timestamp);
			msgData.usDataNumber += 3;
		}
		else if (msgData.Kind == HighTempHumThresholdBegin && data.size() >= 5)
		{
			msgData.Temperature = makeParameter(TemperatureNum(data[1], data[2]), msgData.Timestamp);
			msgData.Humidity = makeParameter(HumidityNum(data[3], data[4]), msgData.Timestamp);
			msgData.HighTemp = makeParameter(true, msgData.Timestamp);
			msgData.usDataNumber += 3;
		}
		else if (msgData.Kind == HighTempHumThresholdEnd && data.size() >= 5)
		{
			msgData.Temperature = makeParameter( TemperatureNum(data[1], data[2]), msgData.Timestamp);
			msgData.Humidity = makeParameter( HumidityNum(data[3], data[4]), msgData.Timestamp);
			msgData.HighTemp = makeParameter( false, msgData.Timestamp);
			msgData.usDataNumber += 3;
		}
		else if (msgData.Kind == WaterLeakDetection && data.size() >= 3)
		{
			msgData.Counter = makeParameter(data[1], msgData.Timestamp);
			msgData.WaterLevel = makeParameter(data[2], msgData.Timestamp);
			msgData.usDataNumber += 2;
			if(boost::iequals(m_model, MODEL_ACW_V2_WL))
			{
				msgData.WaterLevelAlarm = makeParameter((msgData.WaterLevel == 0)?false:true, msgData.Timestamp);
				msgData.usDataNumber += 1; // L'alarme Presence eau
			}
		}
		else if (msgData.Kind == TemperatureReading && data.size() >= 3)
		{
			msgData.Temperature = makeParameter(TemperaturePT100(data[1], data[2]), msgData.Timestamp);
			msgData.usDataNumber += 1;
		}
		else if (msgData.Kind == MeterDigitalReading && data.size() >= 11)
		{
			msgData.Di1 = makeParameter((data[1] & 0x04) != 0, msgData.Timestamp);
			msgData.Di2 = makeParameter((data[1] & 0x08) != 0, msgData.Timestamp);
			msgData.Di3 = makeParameter((data[1] & 0x20) != 0, msgData.Timestamp);
			msgData.Di4 = makeParameter((data[1] & 0x80) != 0, msgData.Timestamp);
			msgData.Cut = makeParameter( data[2] != 0, msgData.Timestamp);
			msgData.Index1 = makeParameter(data[3] * 0x1000000U + data[4] * 0x10000U + data[5] * 0x100U + data[6], msgData.Timestamp);
			msgData.Index2 =  makeParameter(data[7] * 0x1000000U + data[8] * 0x10000U + data[9] * 0x100U + data[10], msgData.Timestamp);
			msgData.usDataNumber += 7;

			if (boost::iequals(m_model, MODEL_ACW_V2_DI4) )
			{
				msgData.AlarmDi3 = makeParameter((data[1] & 0x20) != 0, msgData.Timestamp);
				msgData.AlarmDi4 = makeParameter((data[1] & 0x80) != 0, msgData.Timestamp);
				msgData.usDataNumber += 2; // Les alarmes 3 & 4
			}
		}
		else if (msgData.Kind == TempHumidityReading && data.size() >= 5)
		{
			msgData.Temperature = makeParameter(TemperatureNum(data[1], data[2]), msgData.Timestamp);
			msgData.Humidity = makeParameter(HumidityNum(data[3], data[4]), msgData.Timestamp);
			msgData.usDataNumber += 2;
		}
		else if (msgData.Kind == VoltageReading && data.size() >= 3)
		{
			// Format à confirmer
			msgData.Voltage = makeParameter(Voltage(data[1], data[2]), msgData.Timestamp);
			msgData.usDataNumber += 1;
		}
		else if (msgData.Kind == CurrentReading && data.size() >= 3)
		{
			// Format à confirmer
			msgData.Current = makeParameter(Current(data[1], data[2]), msgData.Timestamp);
			msgData.usDataNumber += 1;
		}
		else if (msgData.Kind == TemperatureReading2D && data.size() >= 5)
		{
			msgData.Temperature = makeParameter(Temperature1D(data[1], data[2]), msgData.Timestamp);
			msgData.Temperature2 = makeParameter(Temperature1D(data[3], data[4]), msgData.Timestamp);
			msgData.usDataNumber += 2;
		}
		else if (msgData.Kind == TemperatureReading1D && data.size() >= 3)
		{
			msgData.Temperature = makeParameter(Temperature1D(data[1], data[2]), msgData.Timestamp);
			msgData.usDataNumber += 1;
			if(boost::iequals(m_model, MODEL_ACW_V2_TM1DV5))
			{
				msgData.LowTemp = makeParameter( false, msgData.Timestamp);
				msgData.HighTemp = makeParameter(false, msgData.Timestamp);
				msgData.usDataNumber += 2;
			}
		}
		else if (msgData.Kind == LowVoltageThresholdBegin && data.size() >= 3)
		{
			msgData.Voltage = makeParameter(Voltage(data[1], data[2]), msgData.Timestamp);
			msgData.LowVolt = makeParameter(true, msgData.Timestamp);
			msgData.usDataNumber += 2;
		}
		else if (msgData.Kind == LowVoltageThresholdEnd && data.size() >= 3)
		{
			msgData.Voltage = makeParameter( Voltage(data[1], data[2]), msgData.Timestamp);
			msgData.LowVolt = makeParameter( false, msgData.Timestamp);
			msgData.usDataNumber += 2;
		}
		else if (msgData.Kind == HighVoltageThresholdBegin && data.size() >= 3)
		{
			msgData.Voltage = makeParameter(Voltage(data[1], data[2]), msgData.Timestamp);
			msgData.HighVolt = makeParameter(true, msgData.Timestamp);
			msgData.usDataNumber += 2;
		}
		else if (msgData.Kind == HighVoltageThresholdEnd && data.size() >= 3)
		{
			msgData.Voltage = makeParameter( Voltage(data[1], data[2]), msgData.Timestamp);
			msgData.HighVolt = makeParameter( false, msgData.Timestamp);
			msgData.usDataNumber += 2;
		}
		else if (msgData.Kind == LowCurrentThresholdBegin && data.size() >= 3)
		{
			msgData.Current = makeParameter(Current(data[1], data[2]), msgData.Timestamp);
			msgData.LowCurr = makeParameter(true, msgData.Timestamp);
			msgData.usDataNumber += 2;
		}
		else if (msgData.Kind == LowCurrentThresholdEnd && data.size() >= 3)
		{
			msgData.Current = makeParameter( Current(data[1], data[2]), msgData.Timestamp);
			msgData.LowCurr = makeParameter( false, msgData.Timestamp);
			msgData.usDataNumber += 2;
		}
		else if (msgData.Kind == HighCurrentThresholdBegin && data.size() >= 3)
		{
			msgData.Current = makeParameter(Current(data[1], data[2]), msgData.Timestamp);
			msgData.HighCurr = makeParameter(true, msgData.Timestamp);
			msgData.usDataNumber += 2;
		}
		else if (msgData.Kind == HighCurrentThresholdEnd && data.size() >= 3)
		{
			msgData.Current = makeParameter( Current(data[1], data[2]), msgData.Timestamp);
			msgData.HighCurr = makeParameter( false, msgData.Timestamp);
			msgData.usDataNumber += 2;
		}
		else if (msgData.Kind == LowTempThresholdBegin2D && data.size() >= 5)
		{
			msgData.Temperature = makeParameter(Temperature1D(data[1], data[2]), msgData.Timestamp);
			msgData.Temperature2 = makeParameter(Temperature1D(data[3], data[4]), msgData.Timestamp);
			msgData.LowTemp2 = makeParameter(true, msgData.Timestamp);
			msgData.usDataNumber += 3;
		}
		else if (msgData.Kind == LowTempThresholdEnd2D && data.size() >= 5)
		{
			msgData.Temperature = makeParameter( Temperature1D(data[1], data[2]), msgData.Timestamp);
			msgData.Temperature2 = makeParameter( Temperature1D(data[3], data[4]), msgData.Timestamp);
			msgData.LowTemp2 = makeParameter( false, msgData.Timestamp);
			msgData.usDataNumber += 3;
		}
		else if (msgData.Kind == HighTempThresholdBegin2D && data.size() >= 5)
		{
			msgData.Temperature = makeParameter(Temperature1D(data[1], data[2]), msgData.Timestamp);
			msgData.Temperature2 = makeParameter(Temperature1D(data[3], data[4]), msgData.Timestamp);
			msgData.HighTemp2 = makeParameter(true, msgData.Timestamp);
			msgData.usDataNumber += 3;
		}
		else if (msgData.Kind == HighTempThresholdEnd2D && data.size() >= 5)
		{
			msgData.Temperature = makeParameter( Temperature1D(data[1], data[2]), msgData.Timestamp);
			msgData.Temperature2 = makeParameter( Temperature1D(data[3], data[4]), msgData.Timestamp);
			msgData.HighTemp2 = makeParameter( false, msgData.Timestamp);
			msgData.usDataNumber += 3;
		}
		else if (msgData.Kind == LowTempThresholdBegin1D && data.size() >= 3)
		{
			msgData.Temperature = makeParameter( Temperature1D(data[1], data[2]), msgData.Timestamp);
			msgData.LowTemp = makeParameter( true, msgData.Timestamp);
			msgData.usDataNumber += 2;
			if(boost::iequals(m_model, MODEL_ACW_V2_TM1DV5))
			{
				msgData.HighTemp = makeParameter(false, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
		}
		else if (msgData.Kind == LowTempThresholdEnd1D && data.size() >= 3)
		{
			msgData.Temperature = makeParameter( Temperature1D(data[1], data[2]), msgData.Timestamp);
			msgData.LowTemp = makeParameter( false, msgData.Timestamp);
			msgData.usDataNumber += 2;
		}
		else if (msgData.Kind == HighTempThresholdBegin1D && data.size() >= 3)
		{
			msgData.Temperature = makeParameter( Temperature1D(data[1], data[2]), msgData.Timestamp);
			msgData.HighTemp = makeParameter( true, msgData.Timestamp);
			msgData.usDataNumber += 2;
			if(boost::iequals(m_model, MODEL_ACW_V2_TM1DV5))
			{
				msgData.LowTemp = makeParameter( false, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
		}
		else if (msgData.Kind == HighTempThresholdEnd1D && data.size() >= 3)
		{
			msgData.Temperature = makeParameter(Temperature1D(data[1], data[2]), msgData.Timestamp);
			msgData.HighTemp = makeParameter(false, msgData.Timestamp);
			msgData.usDataNumber += 2;
		}
		else if (msgData.Kind == KeyappFrame && data.size() >= 3)
		{
			msgData.Test = makeParameter((unsigned short)data[1], msgData.Timestamp);
			msgData.usDataNumber += 1;
		}
		else if ((msgData.Kind == MeterReading || msgData.Kind == MeterReading2) && data.size() >= 10)
		{
			msgData.Cut = makeParameter(data[1] != 0, msgData.Timestamp);
			msgData.Index1 = makeParameter(data[2] * 0x1000000U + data[3] * 0x10000U + data[4] * 0x100U + data[5], msgData.Timestamp);
			msgData.Index2 = makeParameter(data[6] * 0x1000000U + data[7] * 0x10000U + data[8] * 0x100U + data[9], msgData.Timestamp);
			msgData.usDataNumber += 3;
		}
		else if (msgData.Kind == PirPresence && data.size() >= 5)
		{
			msgData.PirPresence = makeParameter(true, msgData.Timestamp);
			msgData.usDataNumber += 1;
		}
		else if (msgData.Kind == PirAbsence && data.size() >= 7)
		{
			msgData.PirPresence = makeParameter(false, msgData.Timestamp);
			msgData.usDataNumber += 1;
		}
		else if (msgData.Kind == BoutonOnOff && data.size() >= 17)
		{
			msgData.BtnOnOff = makeParameter(true, msgData.Timestamp);
			msgData.usDataNumber += 1;
		}
		else if (msgData.Kind == TM2D_S1Low_S2Low && data.size() >= 5)
		{
			msgData.Temperature = makeParameter(Temperature1D(data[1], data[2]), msgData.Timestamp);
			msgData.Temperature2 = makeParameter(Temperature1D(data[3], data[4]), msgData.Timestamp);
			msgData.LowTemp = makeParameter(true, msgData.Timestamp);
			msgData.HighTemp = makeParameter(false, msgData.Timestamp);
			msgData.LowTemp2 = makeParameter(true, msgData.Timestamp);
			msgData.HighTemp2 = makeParameter(false, msgData.Timestamp);
			msgData.usDataNumber += 6;
		}
		else if (msgData.Kind == TM2D_S1Low_S2Ok && data.size() >= 5)
		{
			msgData.Temperature = makeParameter(Temperature1D(data[1], data[2]), msgData.Timestamp);
			msgData.Temperature2 = makeParameter(Temperature1D(data[3], data[4]), msgData.Timestamp);
			msgData.LowTemp = makeParameter(true, msgData.Timestamp);
			msgData.HighTemp = makeParameter(false, msgData.Timestamp);
			msgData.LowTemp2 = makeParameter(false, msgData.Timestamp);
			msgData.HighTemp2 = makeParameter(false, msgData.Timestamp);
			msgData.usDataNumber += 6;
		}
		else if (msgData.Kind == TM2D_S1Low_S2High && data.size() >= 5)
		{
			msgData.Temperature = makeParameter(Temperature1D(data[1], data[2]), msgData.Timestamp);
			msgData.Temperature2 = makeParameter(Temperature1D(data[3], data[4]), msgData.Timestamp);
			msgData.LowTemp = makeParameter(true, msgData.Timestamp);
			msgData.HighTemp = makeParameter(false, msgData.Timestamp);
			msgData.LowTemp2 = makeParameter(false, msgData.Timestamp);
			msgData.HighTemp2 = makeParameter(true, msgData.Timestamp);
			msgData.usDataNumber += 6;
		}
		else if (msgData.Kind == TM2D_S1Ok_S2Low && data.size() >= 5)
		{
			msgData.Temperature = makeParameter(Temperature1D(data[1], data[2]), msgData.Timestamp);
			msgData.Temperature2 = makeParameter(Temperature1D(data[3], data[4]), msgData.Timestamp);
			msgData.LowTemp = makeParameter(false, msgData.Timestamp);
			msgData.HighTemp = makeParameter(false, msgData.Timestamp);
			msgData.LowTemp2 = makeParameter(true, msgData.Timestamp);
			msgData.HighTemp2 = makeParameter(false, msgData.Timestamp);
			msgData.usDataNumber += 6;
		}
		else if (msgData.Kind == TM2D_S1Ok_S2Ok && data.size() >= 5)
		{
			msgData.Temperature = makeParameter(Temperature1D(data[1], data[2]), msgData.Timestamp);
			msgData.Temperature2 = makeParameter(Temperature1D(data[3], data[4]), msgData.Timestamp);
			msgData.LowTemp = makeParameter(false, msgData.Timestamp);
			msgData.HighTemp = makeParameter(false, msgData.Timestamp);
			msgData.LowTemp2 = makeParameter(false, msgData.Timestamp);
			msgData.HighTemp2 = makeParameter(false, msgData.Timestamp);
			msgData.usDataNumber += 6;
		}
		else if (msgData.Kind == TM2D_S1Ok_S2High && data.size() >= 5)
		{
			msgData.Temperature = makeParameter(Temperature1D(data[1], data[2]), msgData.Timestamp);
			msgData.Temperature2 = makeParameter(Temperature1D(data[3], data[4]), msgData.Timestamp);
			msgData.LowTemp = makeParameter(false, msgData.Timestamp);
			msgData.HighTemp = makeParameter(false, msgData.Timestamp);
			msgData.LowTemp2 = makeParameter(false, msgData.Timestamp);
			msgData.HighTemp2 = makeParameter(true, msgData.Timestamp);
			msgData.usDataNumber += 6;
		}
		else if (msgData.Kind == TM2D_S1High_S2Low && data.size() >= 5)
		{
			msgData.Temperature = makeParameter(Temperature1D(data[1], data[2]), msgData.Timestamp);
			msgData.Temperature2 = makeParameter(Temperature1D(data[3], data[4]), msgData.Timestamp);
			msgData.LowTemp = makeParameter(false, msgData.Timestamp);
			msgData.HighTemp = makeParameter(true, msgData.Timestamp);
			msgData.LowTemp2 = makeParameter(true, msgData.Timestamp);
			msgData.HighTemp2 = makeParameter(false, msgData.Timestamp);
			msgData.usDataNumber += 6;
		}
		else if (msgData.Kind == TM2D_S1High_S2Ok && data.size() >= 5)
		{
			msgData.Temperature = makeParameter(Temperature1D(data[1], data[2]), msgData.Timestamp);
			msgData.Temperature2 = makeParameter(Temperature1D(data[3], data[4]), msgData.Timestamp);
			msgData.LowTemp = makeParameter(false, msgData.Timestamp);
			msgData.HighTemp = makeParameter(true, msgData.Timestamp);
			msgData.LowTemp2 = makeParameter(false, msgData.Timestamp);
			msgData.HighTemp2 = makeParameter(false, msgData.Timestamp);
			msgData.usDataNumber += 6;
		}
		else if (msgData.Kind == TM2D_S1High_S2High && data.size() >= 5)
		{
			msgData.Temperature = makeParameter(Temperature1D(data[1], data[2]), msgData.Timestamp);
			msgData.Temperature2 = makeParameter(Temperature1D(data[3], data[4]), msgData.Timestamp);
			msgData.LowTemp = makeParameter(false, msgData.Timestamp);
			msgData.HighTemp = makeParameter(true, msgData.Timestamp);
			msgData.LowTemp2 = makeParameter(false, msgData.Timestamp);
			msgData.HighTemp2 = makeParameter(true, msgData.Timestamp);
			msgData.usDataNumber += 6;
		}
		else if (msgData.Kind == ResponseParam && data.size() >= 2)
		{
			msgData.iRespParam = makeParameter((int) data[1], msgData.Timestamp);
			msgData.usResponseNumber += 1;
		}
		else if (msgData.Kind == WrongFrame && data.size() >= 2)
		{
			msgData.iRespWrongFrame = makeParameter((int) data[1], msgData.Timestamp);
			msgData.usResponseNumber += 1;
		}
		else if (msgData.Kind == ResponseCmd && data.size() >= 2)
		{
			if((data[1] == 0x02)&&(data.size() >= 12))
			{
				msgData.byRespACWType = makeParameter( data[2], msgData.Timestamp);
				msgData.usResponseNumber += 1;
				msgData.usRespACWVersion = makeParameter( (unsigned short)( data[4] * 0x100U + data[3]) , msgData.Timestamp);
				msgData.usResponseNumber += 1;
				msgData.byRespARMType = makeParameter( data[5], msgData.Timestamp);
				msgData.usResponseNumber += 1;
				msgData.usRespARMVersion = makeParameter( (unsigned short)( data[7] * 0x100U + data[6]) , msgData.Timestamp);
				msgData.usResponseNumber += 1;
				msgData.ulRespARMID = makeParameter( (unsigned long)( data[8] * 0x1000000U + data[9] * 0x10000U + data[10] * 0x100U + data[11]) , msgData.Timestamp);
				msgData.usResponseNumber += 1;
			}
			else if((data[1] == 0x03)&&(data.size() >= 3))
			{
				msgData.iRespDefaultSetting = makeParameter( (int) data[2], msgData.Timestamp);
				msgData.usResponseNumber += 1;
			}
			else if((data[1] == 0x04)&&(data.size() >= 4))
			{
				unsigned int currentOctet = 2;
				while(currentOctet < data.size())
				{
					if(( data[currentOctet] == 0x03)&&( (currentOctet +1) < data.size()))
					{
						msgData.byParamKeepAlive = makeParameter( data[currentOctet+1], msgData.Timestamp);
						msgData.usResponseNumber += 1;
						currentOctet += 2;
					}
					else if(( data[currentOctet] == 0x82)&&( (currentOctet +4) < data.size()))
					{
						msgData.ulParamDate = makeParameter( (unsigned long) (data[currentOctet+4] * 0x1000000U + data[currentOctet+3] * 0x10000U + data[currentOctet+2] * 0x100U + data[currentOctet+1])/10, msgData.Timestamp);
						msgData.usResponseNumber += 1;
						currentOctet += 5;
					}
					else if((m_model == MODEL_ACW_V2_TH)&&( data[currentOctet] == 0x06)&&( (currentOctet +1) < data.size()))
					{
						msgData.fParamDelta = makeParameter( (float) ( (float) data[currentOctet+1])/10, msgData.Timestamp);
						msgData.usResponseNumber += 1;
						currentOctet += 2;
					}
					else if((m_model == MODEL_ACW_V2_TH)&&( data[currentOctet] == 0x07)&&( (currentOctet +1) < data.size()))
					{
						msgData.bParamMode = makeParameter( (data[currentOctet+1] == 0x01), msgData.Timestamp);
						msgData.usResponseNumber += 1;
						currentOctet += 2;
					}
					else if((m_model == MODEL_ACW_V2_TH)&&( data[currentOctet] == 0x48)&&( (currentOctet +2) < data.size()))
					{
						msgData.fParamLowTemp = makeParameter( Seuil(data[currentOctet+1],data[currentOctet+2]), msgData.Timestamp);
						msgData.usResponseNumber += 1;
						currentOctet += 3;
					}
					else if((m_model == MODEL_ACW_V2_TH)&&( data[currentOctet] == 0x49)&&( (currentOctet +2) < data.size()))
					{
						msgData.fParamHighTemp = makeParameter( Seuil(data[currentOctet+1],data[currentOctet+2]), msgData.Timestamp);
						msgData.usResponseNumber += 1;
						currentOctet += 3;
					}
					else if((m_model == MODEL_ACW_V2_TH)&&( data[currentOctet] == 0x0A)&&( (currentOctet +1) < data.size()))
					{
						msgData.byParamHourIssuePeriod = makeParameter( data[currentOctet+1], msgData.Timestamp);
						msgData.usResponseNumber += 1;
						currentOctet += 2;
					}
					else if((m_model == MODEL_ACW_V2_TH)&&( data[currentOctet] == 0x0B)&&( (currentOctet +1) < data.size()))
					{
						msgData.byParamMinuteIssuePeriod = makeParameter( data[currentOctet+1], msgData.Timestamp);
						msgData.usResponseNumber += 1;
						currentOctet += 2;
					}
					else if((m_model == MODEL_ACW_V2_TH)&&( data[currentOctet] == 0x0C)&&( (currentOctet +1) < data.size()))
					{
						msgData.byParamHourMeasurePeriod = makeParameter( data[currentOctet+1], msgData.Timestamp);
						msgData.usResponseNumber += 1;
						currentOctet += 2;
					}
					else if((m_model == MODEL_ACW_V2_TH)&&( data[currentOctet] == 0x0D)&&( (currentOctet +1) < data.size()))
					{
						msgData.byParamMinuteMeasurePeriod = makeParameter( data[currentOctet+1], msgData.Timestamp);
						msgData.usResponseNumber += 1;
						currentOctet += 2;
					}
					else if(( data[currentOctet] == 0x0E)&&( (currentOctet +1) < data.size()))
					{
						union {
							char c;
							unsigned char uc;			
						} u;
						u.uc = data[currentOctet+1];
						msgData.fParamTempOffset = makeParameter( (float) ( (float) u.c)/10, msgData.Timestamp);
						msgData.usResponseNumber += 1;
						currentOctet += 2;
					}
					else if(( data[currentOctet] == 0x0F)&&( (currentOctet +1) < data.size()))
					{
						msgData.bParamLoRaWAN = makeParameter( (data[currentOctet+1] == 0x01), msgData.Timestamp);
						msgData.usResponseNumber += 1;
						currentOctet += 2;
					}
					else if(((m_model == MODEL_ACW_V2_TM1)||(m_model == MODEL_ACW_V2_TM1DV5)||(m_model == MODEL_ACW_V2_TM2))&&( data[currentOctet] == 0x0A)&&( (currentOctet +1) < data.size()))
					{
						msgData.bParamMode = makeParameter( (data[currentOctet+1] == 0x01), msgData.Timestamp);
						msgData.usResponseNumber += 1;
						currentOctet += 2;
					}
					else if(((m_model == MODEL_ACW_V2_TM1)||(m_model == MODEL_ACW_V2_TM1DV5)||(m_model == MODEL_ACW_V2_TM2))&&( data[currentOctet] == 0x4B)&&( (currentOctet +2) < data.size()))
					{
						msgData.fParamLowTemp = makeParameter( SeuilTM(data[currentOctet+1],data[currentOctet+2]), msgData.Timestamp);
						msgData.usResponseNumber += 1;
						currentOctet += 3;
					}
					else if(((m_model == MODEL_ACW_V2_TM1)||(m_model == MODEL_ACW_V2_TM1DV5)||(m_model == MODEL_ACW_V2_TM2))&&( data[currentOctet] == 0x4C)&&( (currentOctet +2) < data.size()))
					{
						msgData.fParamHighTemp = makeParameter( SeuilTM(data[currentOctet+1],data[currentOctet+2]), msgData.Timestamp);
						msgData.usResponseNumber += 1;
						currentOctet += 3;
					}
					else if(((m_model == MODEL_ACW_V2_TM1)||(m_model == MODEL_ACW_V2_TM1DV5)||(m_model == MODEL_ACW_V2_TM2))&&( data[currentOctet] == 0x4D)&&( (currentOctet +2) < data.size()))
					{
						unsigned short minutes = data[currentOctet+1] + data[currentOctet+2]*0x100;
						msgData.usParamMeasurePeriod = makeParameter( minutes , msgData.Timestamp);
						msgData.usResponseNumber += 1;
						currentOctet += 3;
					}
					else if(((m_model == MODEL_ACW_V2_TM1)||(m_model == MODEL_ACW_V2_TM1DV5)||(m_model == MODEL_ACW_V2_TM2))&&( data[currentOctet] == 0x10)&&( (currentOctet +1) < data.size()))
					{
						msgData.fParamDelta = makeParameter( (float) ( (float) data[currentOctet+1])/10, msgData.Timestamp);
						msgData.usResponseNumber += 1;
						currentOctet += 2;
					}
					else if(((m_model == MODEL_ACW_V2_TM1)||(m_model == MODEL_ACW_V2_TM1DV5)||(m_model == MODEL_ACW_V2_TM2))&&( data[currentOctet] == 0x51)&&( (currentOctet +2) < data.size()))
					{
						unsigned short minutes = data[currentOctet+1] + data[currentOctet+2]*0x100;
						msgData.usParamIssuePeriod = makeParameter( minutes , msgData.Timestamp);
						msgData.usResponseNumber += 1;
						currentOctet += 3;
					}
					else if((m_model == MODEL_ACW_V2_TM2)&&( data[currentOctet] == 0x53)&&( (currentOctet +2) < data.size()))
					{
						msgData.fParamLowTemp2 = makeParameter( SeuilTM(data[currentOctet+1],data[currentOctet+2]), msgData.Timestamp);
						msgData.usResponseNumber += 1;
						currentOctet += 3;
					}
					else if((m_model == MODEL_ACW_V2_TM2)&&( data[currentOctet] == 0x54)&&( (currentOctet +2) < data.size()))
					{
						msgData.fParamHighTemp2 = makeParameter( SeuilTM(data[currentOctet+1],data[currentOctet+2]), msgData.Timestamp);
						msgData.usResponseNumber += 1;
						currentOctet += 3;
					}
					else if((m_model == MODEL_ACW_V2_TM2)&&( data[currentOctet] == 0x15)&&( (currentOctet +1) < data.size()))
					{
						union {
							char c;
							unsigned char uc;			
						} u;
						u.uc = data[currentOctet+1];
						msgData.fParamTempOffset2 = makeParameter( (float) ( (float) u.c)/10, msgData.Timestamp);
						msgData.usResponseNumber += 1;
						currentOctet += 2;
					}
					else if((m_model == MODEL_ACW_V2_TM2)&&( data[currentOctet] == 0x16)&&( (currentOctet +1) < data.size()))
					{
						msgData.fParamDelta2 = makeParameter( (float) ( (float) data[currentOctet+1])/10, msgData.Timestamp);
						msgData.usResponseNumber += 1;
						currentOctet += 2;
					}
					else if(( (data[currentOctet] & 0x80) == 0x80)&&( (currentOctet +4) < data.size()))
					{
						currentOctet += 5;
					}
					else if(( (data[currentOctet] & 0x40) == 0x40)&&( (currentOctet +2) < data.size()))
					{
						currentOctet += 3;
					}
					else if( (currentOctet +1) < data.size())
					{
						currentOctet += 2;
					}
					else
						break;
				}
			}
		}
	}
	return true;
}
bool DecoderATIM_ACW_v2::DecodeMessage(const json_spirit::mArray& dataArray)
{
	
	for(size_t i = dataArray.size(); i-- > 0; )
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

void DecoderATIM_ACW_v2::setRecord(MessageData& msgData)
{
	_DEVIO_HISTO_RECORD sRecord;
	memset(&sRecord,0,sizeof(sRecord));
	sRecord.usState = DEVIO_OK;	
	sRecord.sTime.ulTimeT = (ULONG)msgData.Timestamp;

	for(DEVIO_OBJECT_NUMBER i=0; i < m_historicalRequest->usNumberOfData; i++)
	{
		sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;		
		DEVIO_SRV_OBJECT& object = m_historicalRequest->sObject[i];
		std::string blocAddress;
		std::string fullAddress;
		std::string dataAddress;
		std::string deviceId;
		bool ok = false;
		int RecordNumber = 0;

		if( DecodeTools::tokenizeItemAddress((PSZ)object.aucAddress, blocAddress, fullAddress, dataAddress, deviceId) )
		{
			DevIO::kit::AutoValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);

			strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), blocAddress.c_str());
			strcpy( reinterpret_cast<char*>(sRecord.aucDataAddress), fullAddress.c_str());
			sRecord.usObjectType = object.usType;
			sRecord.usState = DEVIO_NO_OK;

			if( boost::iequals(dataAddress, ADD_DI1) && msgData.Di1.valid())
			{
				sRecord.usState = devioValue << msgData.Di1;
			}
			else if( boost::iequals(dataAddress, ADD_DI2) && msgData.Di2.valid())
			{
				sRecord.usState = devioValue << msgData.Di2;
			}
			else if( boost::iequals(dataAddress, ADD_DI3) && msgData.Di3.valid())
			{
				sRecord.usState = devioValue << msgData.Di3;
			}
			else if( boost::iequals(dataAddress, ADD_DI4) && msgData.Di4.valid())
			{
				sRecord.usState = devioValue << msgData.Di4;
			}
			else if( boost::iequals(dataAddress, ADD_ALARME1) && msgData.AlarmDi1.valid() )
			{
				sRecord.usState = devioValue << msgData.AlarmDi1;
				sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
			}
			else if( boost::iequals(dataAddress, ADD_ALARME2) && msgData.AlarmDi2.valid() )
			{
				sRecord.usState = devioValue << msgData.AlarmDi2;
				sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
			}
			else if( boost::iequals(dataAddress, ADD_ALARME3) && msgData.AlarmDi3.valid() )
			{
				sRecord.usState = devioValue << msgData.AlarmDi3;
				sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
			}
			else if( boost::iequals(dataAddress, ADD_ALARME4) && msgData.AlarmDi4.valid() )
			{
				sRecord.usState = devioValue << msgData.AlarmDi4;
				sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
			}
			else if( boost::iequals(dataAddress, ADD_SNR) && msgData.SNR.valid())
			{
				sRecord.usState = devioValue << msgData.SNR;
			}
			else if( boost::iequals(dataAddress, ADD_LNK_QUALITY) && msgData.LinkQuality.valid())
			{
				sRecord.usState = devioValue <<  msgData.LinkQuality;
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
			else if( boost::iequals(dataAddress, ADD_KIND) &&  msgData.Kind.valid())
			{
				sRecord.usState = devioValue << msgData.Kind;
			}
			else if( boost::iequals(dataAddress, ADD_TEST) && msgData.Test.valid())
			{
				sRecord.usState = devioValue << msgData.Test;
			}
			else if( boost::iequals(dataAddress, ADD_VIDLE) && msgData.VoltageIdle.valid())
			{
				sRecord.usState = devioValue << msgData.VoltageIdle;
			}
			else if( boost::iequals(dataAddress, ADD_VTX) && msgData.VoltageTx.valid())
			{
				sRecord.usState = devioValue << msgData.VoltageTx;
			}
			else if( boost::iequals(dataAddress, ADD_CUT) && msgData.Cut.valid())
			{
				sRecord.usState = devioValue << msgData.Cut;
			}
			else if( boost::iequals(dataAddress, ADD_IDX1) && msgData.Index1.valid() )
			{
				sRecord.usState = devioValue << msgData.Index1;
			}
			else if( boost::iequals(dataAddress, ADD_IDX2) && msgData.Index2.valid())
			{
				sRecord.usState = devioValue << msgData.Index2;
			}
			else if( boost::iequals(dataAddress, ADD_CIDX1) && msgData.Index1.valid())
			{
				std::string sParameters((PSZ)m_historicalRequest->sObject[i].aucParameters);
				std::string sCoefA;
				std::string sCoefB;
				double coefA = 0;
				double coefB = 0;

				GetCoeffABFromParameters(sParameters, sCoefA, sCoefB);
				msgData.usDataNumber += 1;

				if( sCoefA.length() && sCoefB.length() 
					&& StringToValue<double>(sCoefA.c_str(), coefA) 
					&& StringToValue<double>(sCoefB.c_str(), coefB) )
				{
					msgData.IndexC1 = makeParameter(msgData.Index1*coefA + coefB, msgData.Timestamp);
					sRecord.usState = devioValue << msgData.Index1*coefA + coefB;
				}
				else
				{
					msgData.IndexC1 = makeParameter((double)msgData.Index1, msgData.Timestamp);
					sRecord.usState = devioValue << msgData.Index1;
				}
			}
			else if( boost::iequals(dataAddress, ADD_CIDX2) && msgData.Index2.valid())
			{
				std::string sParameters((PSZ)m_historicalRequest->sObject[i].aucParameters);
				std::string sCoefA;
				std::string sCoefB;
				double coefA = 0;
				double coefB = 0;

				GetCoeffABFromParameters(sParameters, sCoefA, sCoefB);
				msgData.usDataNumber += 1;

				if (sCoefA.length() && sCoefB.length()
					&& StringToValue<double>(sCoefA.c_str(), coefA)
					&& StringToValue<double>(sCoefB.c_str(), coefB))
				{
					msgData.IndexC2 = makeParameter(msgData.Index2*coefA + coefB, msgData.Timestamp);
					sRecord.usState = devioValue << msgData.Index2*coefA + coefB;
				}
				else
				{
					msgData.IndexC2 = makeParameter((double)msgData.Index2, msgData.Timestamp);
					sRecord.usState = devioValue << msgData.Index2;
				}
			}
			else if( boost::iequals(dataAddress, ADD_TEMP) && msgData.Temperature.valid() )
			{
				sRecord.usState = devioValue << msgData.Temperature;
			}
			else if( boost::iequals(dataAddress, ADD_TEMP2) && msgData.Temperature2.valid())
			{
				sRecord.usState = devioValue << msgData.Temperature2;
			}
			else if( boost::iequals(dataAddress, ADD_LOW) && msgData.LowTemp.valid())
			{
				sRecord.usState = devioValue << msgData.LowTemp;
			}
			else if( boost::iequals(dataAddress, ADD_HIGH) && msgData.HighTemp.valid())
			{
				sRecord.usState = devioValue << msgData.HighTemp;
			}
			else if( boost::iequals(dataAddress, ADD_LOW2) && msgData.LowTemp2.valid())
			{
				sRecord.usState = devioValue << msgData.LowTemp2;
			}
			else if( boost::iequals(dataAddress, ADD_HIGH2) && msgData.HighTemp2.valid())
			{
				sRecord.usState = devioValue << msgData.HighTemp2;
			}
			else if( boost::iequals(dataAddress, ADD_VOLT) && msgData.Voltage.valid())
			{
				sRecord.usState = devioValue << msgData.Voltage;
			}
			else if( boost::iequals(dataAddress, ADD_LOWV) && msgData.LowVolt.valid())
			{
				sRecord.usState = devioValue << msgData.LowVolt;
			}
			else if( boost::iequals(dataAddress, ADD_HIGHV) && msgData.HighVolt.valid())
			{
				sRecord.usState = devioValue << msgData.HighVolt;
			}
			else if( boost::iequals(dataAddress, ADD_CURR) && msgData.Current.valid())
			{
				sRecord.usState = devioValue << msgData.Current;
			}
			else if( boost::iequals(dataAddress, ADD_LOWC) && msgData.LowCurr.valid())
			{
				sRecord.usState = devioValue << msgData.LowCurr;
			}
			else if( boost::iequals(dataAddress, ADD_HIGHC) && msgData.HighCurr.valid())
			{
				sRecord.usState = devioValue << msgData.HighCurr;
			}
			else if( boost::iequals(dataAddress, ADD_HR) && msgData.Humidity.valid())
			{
				sRecord.usState = devioValue << msgData.Humidity;
			}
			else if( boost::iequals(dataAddress, ADD_COUNTEUR) && msgData.Counter.valid())
			{
				sRecord.usState = devioValue << msgData.Counter;
			}
			else if( boost::iequals(dataAddress, ADD_WLEVEL) && msgData.WaterLevel.valid())
			{
				sRecord.usState = devioValue << msgData.WaterLevel;
			}
			else if( boost::iequals(dataAddress, ADD_ALARME) && msgData.WaterLevelAlarm.valid())
			{
				sRecord.usState = devioValue << msgData.WaterLevelAlarm;
				sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
			}
			else if( boost::iequals(dataAddress, ADD_PRESENCE) && msgData.PirPresence.valid())
			{
				sRecord.usState = devioValue << msgData.PirPresence;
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

			if( boost::iequals(dataAddress, ADD_ON) && msgData.BtnOnOff.valid())
			{
				while(!ok)
				{
					if(RecordNumber==0)
					{
						sRecord.usState = devioValue << msgData.BtnOnOff;
						RecordNumber++;
					}
					else if(RecordNumber==1)
					{
						sRecord.usState = devioValue << false;
						sRecord.sTime.usMs = 500;
						ok = true;
					}
					if (sRecord.usState == DEVIO_OK)
					{
						sRecord.sValue = devioValue.value();
						DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
					}
				}
			}
		}
	}
}
void DecoderATIM_ACW_v2::unsolicitedSend(MessageData& msgData,bool realunsoll)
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
			bool ok = false;
			int DataNumber = 0;

			std::string aucAddress= deviceId + ((deviceId != "")?ADD_RESS_SEPARATOR:"");
			pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT;
			pSrvRead->sObject[usCmp].usState = DEVIO_OK;

			if( msgData.Di1.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.Di1;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Di1.timestamp();
				aucAddress += ADD_DI1;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Di1.reset();
			}
			else if( msgData.AlarmDi1.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.AlarmDi1;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.AlarmDi1.timestamp();
				aucAddress += ADD_ALARME1;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.AlarmDi1.reset();
			}
			else if( msgData.Di2.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.Di2;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Di2.timestamp();
				aucAddress += ADD_DI2;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Di2.reset();
			}
			else if( msgData.AlarmDi2.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.AlarmDi2;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.AlarmDi2.timestamp();
				aucAddress += ADD_ALARME2;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.AlarmDi2.reset();
			}
			else if( msgData.Di3.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.Di3;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Di3.timestamp();
				aucAddress += ADD_DI3;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Di3.reset();
			}
			else if( msgData.AlarmDi3.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.AlarmDi3;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.AlarmDi3.timestamp();
				aucAddress += ADD_ALARME3;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.AlarmDi3.reset();
			}
			else if( msgData.Di4.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.Di4;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Di4.timestamp();
				aucAddress += ADD_DI4;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Di4.reset();
			}
			else if( msgData.AlarmDi4.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.AlarmDi4;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.AlarmDi4.timestamp();
				aucAddress += ADD_ALARME4;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.AlarmDi4.reset();
			}
			else if( msgData.Kind.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
				pSrvRead->sObject[usCmp].sValue.us = msgData.Kind;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Kind.timestamp();
				aucAddress += ADD_KIND;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Kind.reset();
			}
			else if( msgData.Test.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
				pSrvRead->sObject[usCmp].sValue.us = msgData.Test;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Test.timestamp();
				aucAddress += ADD_TEST;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Test.reset();
			}
			else if( msgData.VoltageIdle.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
				pSrvRead->sObject[usCmp].sValue.us = msgData.VoltageIdle;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.VoltageIdle.timestamp();
				aucAddress += ADD_VIDLE;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.VoltageIdle.reset();
			}
			else if( msgData.VoltageTx.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
				pSrvRead->sObject[usCmp].sValue.us = msgData.VoltageTx;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.VoltageTx.timestamp();
				aucAddress += ADD_VTX;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.VoltageTx.reset();
			}
			else if( msgData.Cut.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.Cut;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Cut.timestamp();
				aucAddress += ADD_CUT;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Cut.reset();
			}
			else if( msgData.Index1.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_UINT;
				pSrvRead->sObject[usCmp].sValue.ui = msgData.Index1;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Index1.timestamp();
				aucAddress += ADD_IDX1;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Index1.reset();
			}
			else if( msgData.Index2.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_UINT;
				pSrvRead->sObject[usCmp].sValue.ui = msgData.Index2;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Index2.timestamp();
				aucAddress += ADD_IDX2;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Index2.reset();
			}
			else if( msgData.IndexC1.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.IndexC1;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.IndexC1.timestamp();
				aucAddress += ADD_CIDX1;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.IndexC1.reset();
			}
			else if(msgData.IndexC2.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.IndexC2;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.IndexC2.timestamp();
				aucAddress += ADD_CIDX2;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.IndexC2.reset();
			}
			else if( msgData.Temperature.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.Temperature;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Temperature.timestamp();
				aucAddress += ADD_TEMP;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Temperature.reset();
			}
			else if( msgData.Temperature2.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.Temperature2;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Temperature2.timestamp();
				aucAddress += ADD_TEMP2;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Temperature2.reset();
			}
			else if( msgData.LowTemp.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.LowTemp;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.LowTemp.timestamp();
				aucAddress += ADD_LOW;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.LowTemp.reset();
			}
			else if( msgData.HighTemp.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.HighTemp;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.HighTemp.timestamp();
				aucAddress += ADD_HIGH;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.HighTemp.reset();
			}
			else if( msgData.LowTemp2.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.LowTemp2;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.LowTemp2.timestamp();
				aucAddress += ADD_LOW2;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.LowTemp2.reset();
			}
			else if( msgData.HighTemp2.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.HighTemp2;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.HighTemp2.timestamp();
				aucAddress += ADD_HIGH2;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.HighTemp2.reset();
			}
			else if( msgData.Voltage.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.Voltage;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Voltage.timestamp();
				aucAddress += ADD_VOLT;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Voltage.reset();
			}
			else if( msgData.LowVolt.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.LowVolt;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.LowVolt.timestamp();
				aucAddress += ADD_LOWV;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.LowVolt.reset();
			}
			else if( msgData.HighVolt.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.HighVolt;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.HighVolt.timestamp();
				aucAddress += ADD_HIGHV;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.HighVolt.reset();
			}
			else if( msgData.Current.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.Current;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Current.timestamp();
				aucAddress += ADD_CURR;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Current.reset();
			}
			else if( msgData.LowCurr.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.LowCurr;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.LowCurr.timestamp();
				aucAddress += ADD_LOWC;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.LowCurr.reset();
			}
			else if( msgData.HighCurr.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.HighCurr;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.HighCurr.timestamp();
				aucAddress += ADD_HIGHC;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.HighCurr.reset();
			}
			else if( msgData.Humidity.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.Humidity;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Humidity.timestamp();
				aucAddress += ADD_HR;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Humidity.reset();
			}
			else if( msgData.Counter.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
				pSrvRead->sObject[usCmp].sValue.us = msgData.Counter;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Counter.timestamp();
				aucAddress += ADD_COUNTEUR;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Counter.reset();
			}
			else if( msgData.WaterLevel.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
				pSrvRead->sObject[usCmp].sValue.us = msgData.WaterLevel;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.WaterLevel.timestamp();
				aucAddress += ADD_WLEVEL;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.WaterLevel.reset();
			}
			else if( msgData.WaterLevelAlarm.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.WaterLevelAlarm?TRUE:FALSE;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.WaterLevelAlarm.timestamp();
				aucAddress += ADD_ALARME;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.WaterLevelAlarm.reset();
			}
			else if( msgData.PirPresence.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.PirPresence;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.PirPresence.timestamp();
				aucAddress += ADD_PRESENCE;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.PirPresence.reset();
			}
			else if( msgData.BtnOnOff.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.BtnOnOff.timestamp();
				aucAddress += ADD_ON;
				while(!ok)
				{
					if(DataNumber==0)
					{
						pSrvRead->sObject[usCmp].sValue.b = msgData.BtnOnOff;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						DataNumber++;
					}
					else if(DataNumber==1)
					{
						pSrvRead->sObject[usCmp].sValue.b  = false;
						pSrvRead->sObject[usCmp].sTime.usMs = 500;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.BtnOnOff.reset();
						ok = true;
					}
				}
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
		}
		DevIOReqSendL( (char*)m_serverName.c_str(),
				DEVIO_RID_UNSOLLICITED_READ,
				pSrvRead,
				usLen,
				DEVIO_PRIORITY_MIDLE_HIGHT);

		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead);
	}
	DevIOMemFree( (PCHAR)pSrvRead );
	if(msgData.usResponseNumber)
		unsolicitedRespDownlinkSend(msgData);
}
void DecoderATIM_ACW_v2::unsolicitedRespDownlinkSend(MessageData& msgData)
{
	PDEVIO_SRV_READ pSrvRead;
	ULONG usLen = 0;

	usLen = sizeof(DEVIO_SRV_READ) + (msgData.usResponseNumber-1) * sizeof( DEVIO_SRV_OBJECT );

	pSrvRead = (PDEVIO_SRV_READ)DevIOMemAlloc(usLen);
	memset(pSrvRead,0,usLen);
			
	pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
	pSrvRead->hEquipmentHandle						= DEVIO_NO_HANDLE;
	pSrvRead->hBlocHandle							= DEVIO_NO_HANDLE;
	pSrvRead->sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
	pSrvRead->usBlocTypeIO							= DEVIO_INPUT_OUTPUT;
	pSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;

	pSrvRead->usNumberOfData = msgData.usResponseNumber;

	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), reinterpret_cast<char*>(m_historicalRequest->aucEquipmentAddress));
	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentCallAddress), reinterpret_cast<char*>(m_historicalRequest->aucEquipmentCallAddress));

	std::string blocAddress;
	std::string fullAddress;
	std::string dataAddress;
	std::string deviceId;

	
	std::string Address((PSZ)m_historicalRequest->sHistorical.aucDirFileEquipment);
	size_t found = Address.find(ADD_RESS_SEPARATOR);
	if( found == std::string::npos )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nunsolicitedRespDownlinkSend Invalid address:%s ") % Address;
		DevIOMemFree( (PCHAR)pSrvRead );
		return ;
	}
	deviceId = Address.substr(0,found);
	blocAddress = deviceId + ADD_RESS_SEPARATOR + "DOWNLINK";

	if(blocAddress.length())
	{
		strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), blocAddress.c_str());

		for(int usCmp=0; usCmp < msgData.usResponseNumber; usCmp++)
		{
			bool ok = false;
			int DataNumber = 0;

			std::string aucAddress = deviceId + ADD_RESS_SEPARATOR;
			pSrvRead->sObject[usCmp].usState = DEVIO_OK;

			if( msgData.iRespParam.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_INT;
				pSrvRead->sObject[usCmp].sValue.i = msgData.iRespParam;
				pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.iRespParam.timestamp();
				aucAddress += ADD_RESPONSE_PARAM;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.iRespParam.reset();
			}
			else if( msgData.iRespDefaultSetting.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_INT;
				pSrvRead->sObject[usCmp].sValue.i = msgData.iRespDefaultSetting;
				pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.iRespDefaultSetting.timestamp();
				aucAddress += ADD_RESP_DEFAULT_SETTING;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.iRespDefaultSetting.reset();
			}
			else if( msgData.iRespWrongFrame.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_INT;
				pSrvRead->sObject[usCmp].sValue.i = msgData.iRespWrongFrame;
				pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.iRespWrongFrame.timestamp();
				aucAddress += ADD_WRONG_FRAME;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.iRespWrongFrame.reset();
			}
			else if( msgData.byRespACWType.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.byRespACWType;
				pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.byRespACWType.timestamp();
				aucAddress += ADD_ACW_TYPE;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.byRespACWType.reset();
			}
			else if( msgData.byRespARMType.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.byRespARMType;
				pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.byRespARMType.timestamp();
				aucAddress += ADD_ARM_TYPE;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.byRespARMType.reset();
			}
			else if( msgData.usRespACWVersion.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
				pSrvRead->sObject[usCmp].sValue.us = msgData.usRespACWVersion;
				pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.usRespACWVersion.timestamp();
				aucAddress += ADD_ACW_REV;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.usRespACWVersion.reset();
			}
			else if( msgData.usRespARMVersion.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
				pSrvRead->sObject[usCmp].sValue.us = msgData.usRespARMVersion;
				pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.usRespARMVersion.timestamp();
				aucAddress += ADD_ARM_REV;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.usRespARMVersion.reset();
			}
			else if( msgData.ulRespARMID.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_ULONG;
				pSrvRead->sObject[usCmp].sValue.ul = msgData.ulRespARMID;
				pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.ulRespARMID.timestamp();
				aucAddress += ADD_ARM_ID;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.ulRespARMID.reset();
			}
			else if( msgData.ulParamDate.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_ULONG;
				pSrvRead->sObject[usCmp].sValue.ul = msgData.ulParamDate;
				pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT_OUTPUT;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.ulParamDate.timestamp();
				aucAddress += ADD_PARAM_DATE;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.ulParamDate.reset();
			}
			else if( msgData.byParamKeepAlive.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.byParamKeepAlive;
				pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT_OUTPUT;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.byParamKeepAlive.timestamp();
				aucAddress += ADD_PARAM_KEEPALIVE;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.byParamKeepAlive.reset();
			}
			else if( msgData.fParamDelta.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_FLOAT;
				pSrvRead->sObject[usCmp].sValue.f = msgData.fParamDelta;
				pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT_OUTPUT;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.fParamDelta.timestamp();
				aucAddress += ADD_PARAM_DELTA;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.fParamDelta.reset();
			}
			else if( msgData.fParamDelta2.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_FLOAT;
				pSrvRead->sObject[usCmp].sValue.f = msgData.fParamDelta2;
				pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT_OUTPUT;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.fParamDelta2.timestamp();
				aucAddress += ADD_PARAM_DELTA_2;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.fParamDelta2.reset();
			}
			else if( msgData.bParamMode.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.bParamMode;
				pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT_OUTPUT;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.bParamMode.timestamp();
				aucAddress += ADD_PARAM_MODE;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.bParamMode.reset();
			}
			else if( msgData.fParamLowTemp.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_FLOAT;
				pSrvRead->sObject[usCmp].sValue.f = msgData.fParamLowTemp;
				pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT_OUTPUT;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.fParamLowTemp.timestamp();
				aucAddress += ADD_PARAM_LOW_THRESHOLD;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.fParamLowTemp.reset();
			}
			else if( msgData.fParamLowTemp2.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_FLOAT;
				pSrvRead->sObject[usCmp].sValue.f = msgData.fParamLowTemp2;
				pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT_OUTPUT;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.fParamLowTemp2.timestamp();
				aucAddress += ADD_PARAM_LOW_THRESHOLD_2;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.fParamLowTemp2.reset();
			}
			else if( msgData.fParamHighTemp.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_FLOAT;
				pSrvRead->sObject[usCmp].sValue.f = msgData.fParamHighTemp;
				pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT_OUTPUT;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.fParamHighTemp.timestamp();
				aucAddress += ADD_PARAM_HIGH_THRESHOLD;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.fParamHighTemp.reset();
			}
			else if( msgData.fParamHighTemp2.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_FLOAT;
				pSrvRead->sObject[usCmp].sValue.f = msgData.fParamHighTemp2;
				pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT_OUTPUT;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.fParamHighTemp2.timestamp();
				aucAddress += ADD_PARAM_HIGH_THRESHOLD_2;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.fParamHighTemp2.reset();
			}
			else if( msgData.byParamHourIssuePeriod.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.byParamHourIssuePeriod;
				pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT_OUTPUT;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.byParamHourIssuePeriod.timestamp();
				aucAddress += ADD_PARAM_HOUR_ISSUE_PERIOD;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.byParamHourIssuePeriod.reset();
			}
			else if( msgData.usParamIssuePeriod.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
				pSrvRead->sObject[usCmp].sValue.us = msgData.usParamIssuePeriod;
				pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT_OUTPUT;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.usParamIssuePeriod.timestamp();
				aucAddress += ADD_PARAM_ISSUE_PERIOD;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.usParamIssuePeriod.reset();
			}
			else if( msgData.byParamMinuteIssuePeriod.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.byParamMinuteIssuePeriod;
				pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT_OUTPUT;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.byParamMinuteIssuePeriod.timestamp();
				aucAddress += ADD_PARAM_MINUTE_ISSUE_PERIOD;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.byParamMinuteIssuePeriod.reset();
			}
			else if( msgData.byParamHourMeasurePeriod.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.byParamHourMeasurePeriod;
				pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT_OUTPUT;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.byParamHourMeasurePeriod.timestamp();
				aucAddress += ADD_PARAM_HOUR_MEASUR_PERIOD;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.byParamHourMeasurePeriod.reset();
			}
			else if( msgData.byParamMinuteMeasurePeriod.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.byParamMinuteMeasurePeriod;
				pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT_OUTPUT;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.byParamMinuteMeasurePeriod.timestamp();
				aucAddress += ADD_PARAM_MINUTE_MEASUR_PERIOD;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.byParamMinuteMeasurePeriod.reset();
			}
			else if( msgData.usParamMeasurePeriod.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
				pSrvRead->sObject[usCmp].sValue.us = msgData.usParamMeasurePeriod;
				pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT_OUTPUT;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.usParamMeasurePeriod.timestamp();
				aucAddress += ADD_PARAM_MEASUR_PERIOD;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.usParamMeasurePeriod.reset();
			}
			else if( msgData.fParamTempOffset.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_FLOAT;
				pSrvRead->sObject[usCmp].sValue.f = msgData.fParamTempOffset;
				pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT_OUTPUT;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.fParamTempOffset.timestamp();
				aucAddress += ADD_PARAM_TEMP_OFFSET;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.fParamTempOffset.reset();
			}
			else if( msgData.fParamTempOffset2.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_FLOAT;
				pSrvRead->sObject[usCmp].sValue.f = msgData.fParamTempOffset2;
				pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT_OUTPUT;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.fParamTempOffset2.timestamp();
				aucAddress += ADD_PARAM_TEMP_OFFSET_2;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.fParamTempOffset2.reset();
			}
			else if( msgData.bParamLoRaWAN.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.bParamLoRaWAN;
				pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT_OUTPUT;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.bParamLoRaWAN.timestamp();
				aucAddress += ADD_PARAM_LORAWAN;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.bParamLoRaWAN.reset();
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
double DecoderATIM_ACW_v2::TemperaturePT100(byte first, byte second)
{
	return ((first * 0x100U + second) - 33184.0) / 128.0;
}

double DecoderATIM_ACW_v2::TemperatureNum(byte first, byte second)
{
	return ((first * 0x100U + second) * 175.72 / 65536) - 46.85;
}

double DecoderATIM_ACW_v2::Temperature1D(byte first, byte second)
{
	return ((short) (first * 0x100U + second)) * 0.0625;
}

double DecoderATIM_ACW_v2::HumidityNum(byte first, byte second)
{
	return ((first * 0x100U+ second) * 125 / 65536) - 6;
}

unsigned short DecoderATIM_ACW_v2::SupplyVoltage(byte first, byte second)
{
	return (unsigned short)(first * 0x100U + second);
}

double DecoderATIM_ACW_v2::Voltage(byte first, byte second)
{
	return (first * 0x100U + second) * ((10 - 0) / 64240);
}

double DecoderATIM_ACW_v2::Current(byte first, byte second)
{
	return (first * 0x100U + second) * (20 - 4) / 47584;
}
float DecoderATIM_ACW_v2::Seuil(byte lowByte, byte  HighByte)
{
	double dSeuil;
	dSeuil = HighByte * 0x100U + lowByte;
	dSeuil = ((dSeuil/65536)*175.72)-46.85;
	return (float) dSeuil;
}
float DecoderATIM_ACW_v2::SeuilTM(byte lowByte, byte  HighByte)
{
	union {
		short s;
		unsigned short us;	
	} u;
	double dSeuil;
	u.us = HighByte * 0x100U + lowByte;
	dSeuil =  ((double) u.s/10000)*625;
	return (float) dSeuil;
}

void DecoderATIM_ACW_v2::GetCoeffABFromParameters(const std::string &parameters, std::string &coeffA, std::string &coeffB)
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
void DecoderATIM_ACW_v2::SendUnsollData(std::string parameter)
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

#define SET_HISTORICAL_RECORD_DV(address, value, timestamp)						\
	do { \
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) ); \
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + address; \
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);\
		devioHistoRecord.usObjectType = DEVIO_DATA_DOUBLE; \
		devioHistoRecord.sValue.d = value; \
		devioHistoRecord.sTime.ulTimeT = timestamp; \
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord ); \
	} while(0)

	if( lastValidMsgData.Di1.valid())
	{		
		SET_HISTORICAL_RECORD(ADD_DI1, DEVIO_DATA_BOOL, Di1);
	}
	if( lastValidMsgData.AlarmDi1.valid())
	{	
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
		SET_HISTORICAL_RECORD(ADD_ALARME1, DEVIO_DATA_BOOL, AlarmDi1);
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
	}
	if( lastValidMsgData.Di2.valid())
	{
		SET_HISTORICAL_RECORD(ADD_DI2, DEVIO_DATA_BOOL, Di2);
	}
	if( lastValidMsgData.AlarmDi2.valid())
	{	
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
		SET_HISTORICAL_RECORD(ADD_ALARME2, DEVIO_DATA_BOOL, AlarmDi2);
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
	}
	if( lastValidMsgData.Di3.valid())
	{
		SET_HISTORICAL_RECORD(ADD_DI3, DEVIO_DATA_BOOL, Di3);
	}
	if( lastValidMsgData.AlarmDi3.valid())
	{	
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
		SET_HISTORICAL_RECORD(ADD_ALARME3, DEVIO_DATA_BOOL, AlarmDi3);
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
	}
	if( lastValidMsgData.Di4.valid())
	{
		SET_HISTORICAL_RECORD(ADD_DI4, DEVIO_DATA_BOOL, Di4);
	}
	if( lastValidMsgData.AlarmDi4.valid())
	{	
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
		SET_HISTORICAL_RECORD(ADD_ALARME4, DEVIO_DATA_BOOL, AlarmDi4);
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
	}
	if( lastValidMsgData.Kind.valid())
	{
		SET_HISTORICAL_RECORD(ADD_KIND, DEVIO_DATA_USHORT, Kind);
	}
	if( lastValidMsgData.Test.valid())
	{
		SET_HISTORICAL_RECORD(ADD_TEST, DEVIO_DATA_USHORT, Test);
	}
	if( lastValidMsgData.VoltageIdle.valid())
	{
		SET_HISTORICAL_RECORD(ADD_VIDLE, DEVIO_DATA_USHORT, VoltageIdle);
	}
	if( lastValidMsgData.VoltageTx.valid())
	{
		SET_HISTORICAL_RECORD(ADD_VTX, DEVIO_DATA_USHORT, VoltageTx);
	}
	if( lastValidMsgData.Cut.valid())
	{
		SET_HISTORICAL_RECORD(ADD_CUT, DEVIO_DATA_BOOL, Cut);
	}
	if( lastValidMsgData.Index1.valid())
	{
		SET_HISTORICAL_RECORD(ADD_IDX1, DEVIO_DATA_UINT, Index1);

		std::string sCoefA;
		std::string sCoefB;
		double coefA = 0.0, coefB = 0.0, value;
		GetCoeffABFromParameters(parameter, sCoefA, sCoefB);
		if( sCoefA.length() && sCoefB.length() 
			&& StringToValue<double>(sCoefA.c_str(), coefA) 
			&& StringToValue<double>(sCoefB.c_str(), coefB) )
		{
			value = (double) (lastValidMsgData.Index1*coefA + coefB);
			
		}
		else
		{
			value = (double) lastValidMsgData.Index1;
		}
		SET_HISTORICAL_RECORD_DV(ADD_CIDX1, value, lastValidMsgData.Index1.timestamp());
	}
	if( lastValidMsgData.Index2.valid())
	{
		SET_HISTORICAL_RECORD(ADD_IDX2, DEVIO_DATA_UINT, Index2);

		std::string sCoefA;
		std::string sCoefB;
		double coefA = 0.0, coefB = 0.0, value;
		GetCoeffABFromParameters(parameter, sCoefA, sCoefB);
		if( sCoefA.length() && sCoefB.length() 
			&& StringToValue<double>(sCoefA.c_str(), coefA) 
			&& StringToValue<double>(sCoefB.c_str(), coefB) )
		{
			value = (double) (lastValidMsgData.Index2*coefA + coefB);
		}
		else
		{
			value = (double) lastValidMsgData.Index2;
		}
		SET_HISTORICAL_RECORD_DV(ADD_CIDX2, value, lastValidMsgData.Index2.timestamp());
	}
	if( lastValidMsgData.Temperature.valid())
	{
		SET_HISTORICAL_RECORD_D(ADD_TEMP, Temperature);
	}
	if( lastValidMsgData.Temperature2.valid())
	{
		SET_HISTORICAL_RECORD_D(ADD_TEMP2, Temperature2);
	}
	if( lastValidMsgData.LowTemp.valid())
	{
		SET_HISTORICAL_RECORD(ADD_LOW, DEVIO_DATA_BOOL, LowTemp);
	}
	if( lastValidMsgData.HighTemp.valid())
	{
		SET_HISTORICAL_RECORD(ADD_HIGH, DEVIO_DATA_BOOL, HighTemp);
	}
	if( lastValidMsgData.LowTemp2.valid())
	{
		SET_HISTORICAL_RECORD(ADD_LOW2, DEVIO_DATA_BOOL, LowTemp2);
	}
	if( lastValidMsgData.HighTemp2.valid())
	{
		SET_HISTORICAL_RECORD(ADD_HIGH2, DEVIO_DATA_BOOL, HighTemp2);
	}
	if( lastValidMsgData.Voltage.valid())
	{
		SET_HISTORICAL_RECORD_D(ADD_VOLT, Voltage);
	}
	if( lastValidMsgData.LowVolt.valid())
	{
		SET_HISTORICAL_RECORD(ADD_LOWV, DEVIO_DATA_BOOL, LowVolt);
	}
	if( lastValidMsgData.HighVolt.valid())
	{
		SET_HISTORICAL_RECORD(ADD_HIGHV, DEVIO_DATA_BOOL, HighVolt);
	}
	if( lastValidMsgData.Current.valid())
	{
		SET_HISTORICAL_RECORD_D(ADD_CURR, Current);
	}
	if( lastValidMsgData.LowCurr.valid())
	{
		SET_HISTORICAL_RECORD(ADD_LOWC, DEVIO_DATA_BOOL, LowCurr);
	}
	if( lastValidMsgData.HighCurr.valid())
	{
		SET_HISTORICAL_RECORD(ADD_HIGHC, DEVIO_DATA_BOOL, HighCurr);
	}
	if( lastValidMsgData.Humidity.valid())
	{
		SET_HISTORICAL_RECORD_D(ADD_HR, Humidity);
	}
	if( lastValidMsgData.Counter.valid())
	{
		SET_HISTORICAL_RECORD(ADD_COUNTEUR, DEVIO_DATA_USHORT, Counter);
	}
	if( lastValidMsgData.WaterLevel.valid())
	{
		SET_HISTORICAL_RECORD(ADD_WLEVEL, DEVIO_DATA_USHORT, WaterLevel);
	}
	if( lastValidMsgData.WaterLevelAlarm.valid())
	{
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;		
		SET_HISTORICAL_RECORD(ADD_ALARME, DEVIO_DATA_BOOL, WaterLevelAlarm);
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
	}
	if( lastValidMsgData.PirPresence.valid())
	{
		SET_HISTORICAL_RECORD(ADD_PRESENCE, DEVIO_DATA_BOOL, PirPresence);
	}
	if( lastValidMsgData.BtnOnOff.valid())
	{
		bool ok = false;
		int DataNumber = 0;

		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) );
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_ON;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_BOOL;
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.BtnOnOff.timestamp();
		while(!ok)
		{
			if(DataNumber==0)
			{
				devioHistoRecord.sValue.b= lastValidMsgData.BtnOnOff;
				DataNumber++;
			}
			else if(DataNumber==1)
			{
				devioHistoRecord.sValue.b= false;
				devioHistoRecord.sTime.usMs += 500;
				if (devioHistoRecord.sTime.usMs >= 1000)
				{
					devioHistoRecord.sTime.usMs -= 1000;
					devioHistoRecord.sTime.ulTimeT += 1;
				}
				ok = true;
			}
			DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
		}	
	}
	if(  lastValidMsgData.SNR.valid())
	{
		SET_HISTORICAL_RECORD_D(ADD_SNR, SNR);
	}
	if(  lastValidMsgData.LinkQuality.valid())
	{
		SET_HISTORICAL_RECORD(ADD_LNK_QUALITY, DEVIO_DATA_BYTE, LinkQuality);
	}
	if(  lastValidMsgData.SeqNumber.valid())
	{
		SET_HISTORICAL_RECORD(ADD_SEQUENCE_NUMBER, DEVIO_DATA_ULONG, SeqNumber);
	}
	if(  lastValidMsgData.RSSI.valid())
	{
		SET_HISTORICAL_RECORD_D(ADD_RSSI, RSSI);
	}
	if (lastValidMsgData.DownlinkAllowed.valid())
	{
		SET_HISTORICAL_RECORD(ADD_DOWNLINK_ALLOWED, DEVIO_DATA_BOOL, DownlinkAllowed);
	}
	if(  lastValidMsgData.SignalLevel.valid())
	{
		SET_HISTORICAL_RECORD(ADD_SIGNAL_LEVEL, DEVIO_DATA_BYTE, SignalLevel);
	}
	if(  lastValidMsgData.fcnt.valid())
	{
		SET_HISTORICAL_RECORD(ADD_FCNT, DEVIO_DATA_UINT, fcnt);
	}
}

void DecoderATIM_ACW_v2::DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink,std::string Model,bool isPayLoad,std::string deviceID,bool OneDevice,std::string coeff,std::set<byte> Slaves)
{
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_KIND,DEVIO_DATA_USHORT,isFr? "TypeMessage":"MessageKind","",Model,deviceID, "","",OneDevice);
	if(Model == MODEL_ACW_V2_DI2 || Model == MODEL_ACW_V2_DI4)
	{

		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TEST,		DEVIO_DATA_USHORT,isFr? "NumeroMessage":"MessageNumber","",Model,deviceID, "","",OneDevice);
		
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_DI1,		DEVIO_DATA_BOOL,"DI1","",Model,deviceID, "close","open",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_DI2,		DEVIO_DATA_BOOL, "DI2","",Model,deviceID, "close","open",OneDevice);
		
		if(Model == MODEL_ACW_V2_DI4)
		{
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_DI3,			DEVIO_DATA_BOOL,"DI3","",Model,deviceID, "close","open",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_DI4,			DEVIO_DATA_BOOL,"DI4","",Model,deviceID, "close","open",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ALARME3,		DEVIO_DATA_BOOL,isFr? "Alarme3":"Alarm3","",Model,deviceID, "close","open",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ALARME4,		DEVIO_DATA_BOOL,isFr? "Alarme4":"Alarm4","",Model,deviceID, "close","open",OneDevice);
		}
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_VIDLE,	DEVIO_DATA_USHORT,isFr? "TensionAlimRepos":"IdleSupplyVoltage","",Model,deviceID, "","mV",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_VTX,		DEVIO_DATA_USHORT,isFr? "TensionAlimEmis":"TxSupplyVoltage","",Model,deviceID, "","mV",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CUT,		DEVIO_DATA_BOOL,isFr? "Coupure":"Cut","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_IDX1,	DEVIO_DATA_UINT,"Index1","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_IDX2,	DEVIO_DATA_UINT,"Index2","",Model,deviceID, "","",OneDevice);
		if(m_interface=="sigfox")
		{
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CIDX1,DEVIO_DATA_DOUBLE,"Index1Calcul","",Model,deviceID, coeff, "", OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CIDX2,DEVIO_DATA_DOUBLE,"Index2Calcul","",Model,deviceID, coeff, "", OneDevice);
		}
	}
	else if((Model == MODEL_ACW_V2_TM1)||(Model == MODEL_ACW_V2_TM1DV5))
	{
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TEST,		DEVIO_DATA_USHORT,isFr? "NumeroMessage" :"MessageNumber","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TEMP,		DEVIO_DATA_DOUBLE,"Temperature","",Model,deviceID, "","Temperature",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_LOW,			DEVIO_DATA_BOOL,isFr? "TemperatureBasse":"LowTemperature","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HIGH,		DEVIO_DATA_BOOL,isFr? "TemperatureHaute":"HighTemperature","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_VIDLE,		DEVIO_DATA_USHORT,isFr? "TensionAlimRepos":"IdleSupplyVoltage","",Model,deviceID, "","mV",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_VTX,			DEVIO_DATA_USHORT,isFr? "TensionAlimEmis":"TxSupplyVoltage","",Model,deviceID, "","mV",OneDevice);
	}
	else if(Model == MODEL_ACW_V2_DA1)
	{
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TEST,		DEVIO_DATA_USHORT,isFr? "NumeroMessage":"MessageNumber","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_DI1,			DEVIO_DATA_BOOL, "DI1","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_DI2,			DEVIO_DATA_BOOL, "DI2","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_DI3,			DEVIO_DATA_BOOL, "DI3","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_DI4,			DEVIO_DATA_BOOL, "DI4","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_VOLT,		DEVIO_DATA_DOUBLE,isFr? "Tension":"Voltage","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_LOWV,		DEVIO_DATA_BOOL,isFr? "TensionBasse":"LowVoltage","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HIGHV,		DEVIO_DATA_BOOL,isFr? "TensionHaute":"Highvoltage","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CURR,		DEVIO_DATA_DOUBLE,isFr? "Courant":"Current","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_LOWC,		DEVIO_DATA_BOOL,isFr? "CourantBas":"LowCurrent","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HIGHC,		DEVIO_DATA_BOOL,isFr? "CourantHaut":"HighCurrent","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_VIDLE,		DEVIO_DATA_USHORT,isFr? "TensionAlimRepos":"IdleSupplyVoltage","",Model,deviceID, "","mV",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_VTX,			DEVIO_DATA_USHORT,isFr? "TensionAlimEmis":"TxSupplyVoltage","",Model,deviceID, "","mV",OneDevice);
	}
	else if(Model == MODEL_ACW_V2_TH)
	{
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TEST,		DEVIO_DATA_USHORT,isFr? "NumeroMessage":"MessageNumber","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TEMP,		DEVIO_DATA_DOUBLE, "Temperature","",Model,deviceID, "","Temperature",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HR,			DEVIO_DATA_DOUBLE,isFr? "Humidite":"Humidity","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_LOW,			DEVIO_DATA_BOOL,isFr? "TemperatureBasse":"LowTemperature","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HIGH,		DEVIO_DATA_BOOL,isFr? "TemperatureHaute":"HighTemperature","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_VIDLE,		DEVIO_DATA_USHORT,isFr? "TensionAlimRepos":"IdleSupplyVoltage","",Model,deviceID, "","mV",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_VTX,			DEVIO_DATA_USHORT,isFr? "TensionAlimEmis":"TxSupplyVoltage","",Model,deviceID, "","mV",OneDevice);
	}
	else if(Model == MODEL_ACW_V2_TM2)
	{
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TEST,		DEVIO_DATA_USHORT,isFr? "NumeroMessage":"MessageNumber","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TEMP,		DEVIO_DATA_DOUBLE, "Temperature1","",Model,deviceID, "","Temperature",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TEMP2,		DEVIO_DATA_DOUBLE, "Temperature2","",Model,deviceID, "","Temperature",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_LOW,			DEVIO_DATA_BOOL,isFr? "Temperature1Basse":"LowTemperature1","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HIGH,		DEVIO_DATA_BOOL,isFr? "Temperature1Haute":"HighTemperature1","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_LOW2,		DEVIO_DATA_BOOL,isFr? "Temperature2Basse":"LowTemperature2","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HIGH2,		DEVIO_DATA_BOOL,isFr? "Temperature2Haute":"HighTemperature2","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_VIDLE,		DEVIO_DATA_USHORT,isFr? "TensionAlimRepos":"IdleSupplyVoltage","",Model,deviceID, "","mV",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_VTX,			DEVIO_DATA_USHORT,isFr? "TensionAlimEmis":"TxSupplyVoltage","",Model,deviceID, "","mV",OneDevice);
	}
	else if(Model == MODEL_ACW_V2_KEY1 || Model == MODEL_ACW_V2_MIX ||Model == MODEL_ACW_V2_BIN)
	{
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TEST,		DEVIO_DATA_USHORT,isFr? "NumeroMessage":"MessageNumber","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_VIDLE,		DEVIO_DATA_USHORT,isFr? "TensionAlimRepos":"IdleSupplyVoltage","",Model,deviceID, "","mV",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_VTX,			DEVIO_DATA_USHORT,isFr? "TensionAlimEmis":"TxSupplyVoltage","",Model,deviceID, "","mV",OneDevice);
	}
	else if(Model == MODEL_ACW_V2_PC)
	{	
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TEST,		DEVIO_DATA_USHORT,isFr? "NumeroMessage":"MessageNumber","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_DI1,			DEVIO_DATA_BOOL,"DI1","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_DI2,			DEVIO_DATA_BOOL, "DI2","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_DI3,			DEVIO_DATA_BOOL, "DI3","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_DI4,			DEVIO_DATA_BOOL, "DI4","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_VIDLE,		DEVIO_DATA_USHORT,isFr? "TensionAlimRepos":"IdleSupplyVoltage","",Model,deviceID, "","mV",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_VTX,			DEVIO_DATA_USHORT,isFr? "TensionAlimEmis":"TxSupplyVoltage","",Model,deviceID, "","mV",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CUT,			DEVIO_DATA_BOOL,isFr? "Coupure":"Cut","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_IDX1,		DEVIO_DATA_UINT,"Index1","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_IDX2,		DEVIO_DATA_UINT,"Index2","",Model,deviceID, "","",OneDevice);
		if(m_interface=="sigfox")
		{
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CIDX1,	DEVIO_DATA_DOUBLE,"Index1Calcul","",Model,deviceID, coeff, "", OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CIDX2,	DEVIO_DATA_DOUBLE,"Index2Calcul","",Model,deviceID, coeff, "", OneDevice);
		}
	}
	else if(Model == MODEL_ACW_V2_WL)
	{
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TEST,		DEVIO_DATA_USHORT,isFr? "NumeroMessage":"MessageNumber","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_VIDLE,		DEVIO_DATA_USHORT,isFr? "TensionAlimRepos":"IdleSupplyVoltage","",Model,deviceID, "","mV",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_VTX,			DEVIO_DATA_USHORT,isFr? "TensionAlimEmis":"TxSupplyVoltage","",Model,deviceID, "","mV",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_COUNTEUR,	DEVIO_DATA_USHORT,isFr? "FuiteCompteur":"LeakMeter","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_WLEVEL,		DEVIO_DATA_USHORT,isFr? "FuiteNiveau":"LeakLevel","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ALARME,		DEVIO_DATA_BOOL,isFr? "Alarme":"Alarm","",Model,deviceID, "Absence d'eau","Présence d'eau",OneDevice);
	}
	else if(Model == MODEL_ACW_V2_MR2_EX ||Model== MODEL_ACW_V2_MR2)
	{
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TEST,		DEVIO_DATA_USHORT,isFr? "NumeroMessage":"MessageNumber","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_VIDLE,		DEVIO_DATA_USHORT,isFr? "TensionAlimRepos":"IdleSupplyVoltage","",Model,deviceID, "","mV",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_VTX,			DEVIO_DATA_USHORT,isFr? "TensionAlimEmis":"TxSupplyVoltage","",Model,deviceID, "","mV",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CUT,			DEVIO_DATA_BOOL,isFr? "Coupure":"Cut","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_DI1,			DEVIO_DATA_BOOL,"DI1","",Model,deviceID, "close","open",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_DI2,			DEVIO_DATA_BOOL,"DI2","",Model,deviceID, "close","open",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ALARME1,		DEVIO_DATA_BOOL,isFr? "Alarme1":"Alarm2","",Model,deviceID, "close","open",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ALARME2,		DEVIO_DATA_BOOL,isFr? "Alarme2":"Alarm2","",Model,deviceID, "close","open",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_IDX1,		DEVIO_DATA_UINT, "Index1","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_IDX2,		DEVIO_DATA_UINT, "Index2","",Model,deviceID, "","",OneDevice);
		if(m_interface=="sigfox")
		{
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CIDX1,	DEVIO_DATA_DOUBLE,"Index1Calcul","",Model,deviceID, coeff, "", OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CIDX2,	DEVIO_DATA_DOUBLE,"Index2Calcul","",Model,deviceID, coeff, "", OneDevice);
		}
	}
	else if(Model == MODEL_ACW_V2_PIR)
	{
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_PRESENCE,	DEVIO_DATA_BOOL,isFr? "DetectionPresence":"PresenceDetection","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_VIDLE,		DEVIO_DATA_USHORT,isFr? "TensionAlimRepos":"IdleSupplyVoltage","",Model,deviceID, "","mV",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_VTX,			DEVIO_DATA_USHORT,isFr? "TensionAlimEmis":"TxSupplyVoltage","",Model,deviceID, "","mV",OneDevice);
	}
	else if(Model== MODEL_ACW_V2_BTN)
	{
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ON,			DEVIO_DATA_BOOL,isFr? "EtatBouton":"ButtonState","",Model,deviceID, "","",OneDevice);
	}
}
}}