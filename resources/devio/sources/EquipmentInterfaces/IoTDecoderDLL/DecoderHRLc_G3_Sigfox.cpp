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

#include "DecoderHRLc_G3_Sigfox.h"
#include "DIEHL.h"
#include <DevIOKitValue.h>
#include <DevIoKitMemory.h>

#include <boost/assign.hpp>

namespace DevIO {
	namespace IoT {

#define COPY_FIELD(f) do { if( msgData.f.validAndNewerThan(f) ) { if( !f.valid()) usDataNumber += 1; f = msgData.f ; } } while(0)
void DecoderHRLc_G3_Sigfox::MessageData::operator=(const MessageData& msgData)
{
	if (msgData.HasTimestamp && (msgData.Timestamp > Timestamp))
	{
		Timestamp = msgData.Timestamp;
		HasTimestamp = msgData.HasTimestamp;
	}
	// Common Data
	COPY_FIELD(SNR);
	COPY_FIELD(LinkQuality);
	COPY_FIELD(SeqNumber);
	COPY_FIELD(RSSI);
	COPY_FIELD(SignalLevel);
	COPY_FIELD(fcnt);
	// Default Message Data
	COPY_FIELD(Kind);
	COPY_FIELD(FrameSequenceNumber);
	COPY_FIELD(AlarmSequenceNumber);
	COPY_FIELD(MeterKey);
	COPY_FIELD(MAAL_Inprogress);
	COPY_FIELD(MAAL_Metrology);
	COPY_FIELD(MAAL_System);
	COPY_FIELD(MAAL_Tamper);
	COPY_FIELD(MAAL_WaterQuality);
	COPY_FIELD(MAAL_FlowPersistence);
	COPY_FIELD(MAAL_StopsLeaks);
	COPY_FIELD(MIAL_ModuleTampered);
	COPY_FIELD(MIAL_AcquisitionStageFailure);
	COPY_FIELD(MIAL_BlockedMeter);
	COPY_FIELD(MIAL_OverflowSmallSize);
	COPY_FIELD(MIAL_OverflowLargeSize);
	COPY_FIELD(MIAL_Battery);
	COPY_FIELD(MIAL_ClockUpdated);
	COPY_FIELD(MIAL_ModuleReconfigured);
	COPY_FIELD(MIAL_NoiseReception);
	COPY_FIELD(MIAL_LowTemperature);
	COPY_FIELD(MIAL_ReversedMeter);
	COPY_FIELD(Index);
	COPY_FIELD(PersistenceZeroFlowDay);
	COPY_FIELD(MinFlowDay);
	COPY_FIELD(MaxFlowDay);
	COPY_FIELD(MinFlowWeek);
	COPY_FIELD(MaxFlowWeek);
	COPY_FIELD(PersistenceFlowDay);
	COPY_FIELD(MaxFlowMonth);
	COPY_FIELD(BackFlowAlternationWeek);
	COPY_FIELD(BackFlowVolumeWeek);
	COPY_FIELD(DateTime);
	COPY_FIELD(CFG_DS12C_Enable);
	COPY_FIELD(CFG_DS12S_Enable);
	COPY_FIELD(CFG_DS12C_Transmit);
	COPY_FIELD(CFG_DS12S_Transmit);
	COPY_FIELD(CFG_DS12C_Redondancy);
	COPY_FIELD(CFG_DS12S_Redondancy);
	COPY_FIELD(CFG_DS15_Backup);
	COPY_FIELD(CFG2_Duration);
	COPY_FIELD(CFG2_MobileTool);
	COPY_FIELD(EnergyConsumed);
	COPY_FIELD(ALC_ModuleTampered);
	COPY_FIELD(ALC_BackFlow);
	COPY_FIELD(ALC_FlowPersistence);
	COPY_FIELD(ALC_StopPersistence);
	COPY_FIELD(CFG1_AlarmMatrix);
	COPY_FIELD(BackFlowVolumeAlarm);
	COPY_FIELD(PersistenceFlowAlarm);
}
//////////////////////////////////////////////////////////////////////////////////////////////
DecoderHRLc_G3_Sigfox::DecoderHRLc_G3_Sigfox(IInterface *piInterface, std::string model, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName, const std::string& intf)
	: IDecoder(piInterface, model, historicalRequest, serverName, intf)
	, m_model(model)
{
}

void DecoderHRLc_G3_Sigfox::MessageData::setSnr(double aSNR, unsigned long aTime)
{
	this->SNR = makeParameter(aSNR, (long)aTime);
	this->usDataNumber++;
}

void DecoderHRLc_G3_Sigfox::MessageData::setRssi(double aRssiValue, unsigned long aTime)
{
	this->RSSI = makeParameter(aRssiValue, (long)aTime);
	this->usDataNumber++;
}

void DecoderHRLc_G3_Sigfox::MessageData::setLinkQuality(IDecoder::LinkQuality aLnkQuality, unsigned long aTime)
{
	this->LinkQuality = makeParameter(aLnkQuality, (long)aTime, DEVIO_DATA_BYTE);
	this->usDataNumber++;
}

void DecoderHRLc_G3_Sigfox::MessageData::setSeqNumber(unsigned int aSeqNumber, unsigned long aTime)
{
	this->SeqNumber = makeParameter((unsigned long)aSeqNumber, (long)aTime);
	this->usDataNumber++;
}

void DecoderHRLc_G3_Sigfox::MessageData::setSignalLevel(BYTE aSignalLevel, unsigned long aTime)
{
	this->SignalLevel = makeParameter(aSignalLevel, (long)aTime);
	this->usDataNumber++;
}

void DecoderHRLc_G3_Sigfox::MessageData::setFcnt(unsigned int aFcntValue, unsigned long aTime)
{
	this->fcnt = makeParameter(aFcntValue, (long)aTime);
	this->usDataNumber++;
}

void DecoderHRLc_G3_Sigfox::MessageData::setPort(unsigned int aPortValue, unsigned long aTime)
{
	this->port = makeParameter(aPortValue, (long)aTime);
	//this->usDataNumber++;
}
time_t DecoderHRLc_G3_Sigfox::toMidnightTime(time_t in)
{
	struct tm sTime = *localtime(&in);
	sTime.tm_hour = 0;
	sTime.tm_min = 0;
	sTime.tm_sec = 0;
	return mktime(&sTime);
}

bool DecoderHRLc_G3_Sigfox::DecodeOneMessage(const std::string& type, const std::string& payload_cleartext, time_t& timestamp, CommonMsg& commonMsg)
{
	MessageData& msgData = static_cast<MessageData&>(commonMsg);
	if (type == "uplink" && payload_cleartext.length() > 0 && timestamp)
	{
		msgData.Timestamp = timestamp;
		msgData.HasTimestamp = true;
		ULONG MidnightTime = toMidnightTime(timestamp);
		//Data
		std::vector<byte> data = HexStringToBytes(payload_cleartext);
		if (data.size() > 0)
		{
			byte Kind = (byte)data[0] & 0x0F;
			msgData.Kind = makeParameter(Kind, msgData.Timestamp);
			msgData.usDataNumber += 1;
		}
		if (msgData.Kind == DS12C && data.size() >= 12)
		{
			msgData.FrameSequenceNumber = makeParameter((byte)(data[0] >> 4), msgData.Timestamp);
			msgData.usDataNumber += 1;
			DS12_MAAL MacroAlarm;
			MacroAlarm.ucByte = data[1];
			msgData.MAAL_Inprogress = makeParameter( (MacroAlarm.u.Inprogress != 0) ? true:false, msgData.Timestamp);
			msgData.MAAL_Metrology = makeParameter((MacroAlarm.u.Metrology != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_System = makeParameter((MacroAlarm.u.System != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_Tamper = makeParameter((MacroAlarm.u.Tamper != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_WaterQuality = makeParameter((MacroAlarm.u.WaterQuality != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_FlowPersistence = makeParameter( (byte) MacroAlarm.u.FlowPersistence , msgData.Timestamp);
			msgData.MAAL_StopsLeaks = makeParameter((MacroAlarm.u.StopsLeaks != 0) ? true : false, msgData.Timestamp);
			msgData.usDataNumber += 7;
			DS12_MIAL_OnByte MicroAlarm;
			MicroAlarm.ucByte = data[2];
			msgData.MIAL_AcquisitionStageFailure = makeParameter((MicroAlarm.u.AcquisitionStageFailure != 0) ? true : false, msgData.Timestamp);
			msgData.MIAL_ModuleTampered = makeParameter((MicroAlarm.u.ModuleTampered != 0) ? true : false, msgData.Timestamp);
			msgData.usDataNumber += 2;
			unsigned uiIndex = (data[6] * 0x1000000U)+(data[5] * 0x10000U)+  (data[4] * 0x100U) + data[3];
			msgData.Index = makeParameter(uiIndex, MidnightTime);
			msgData.usDataNumber += 1;
			byte  MeterKey = (byte)(data[9] >> 4);
			byte  PersistenceZeroFlowDay = (byte)(data[9] & 0x0F);
			msgData.MeterKey = makeParameter(MeterKey, msgData.Timestamp);
			msgData.PersistenceZeroFlowDay = makeParameter(PersistenceZeroFlowDay, msgData.Timestamp);
			msgData.usDataNumber += 2;
			msgData.MinFlowDay = makeParameter(NonlinearScaleEC1(data[10]), msgData.Timestamp);
			msgData.MaxFlowDay = makeParameter(NonlinearScaleEC1(data[11]), msgData.Timestamp);
			msgData.usDataNumber += 2;
		}
		else if (msgData.Kind == DS12S_1 && data.size() >= 12)
		{
			msgData.MeterKey = makeParameter((byte)(data[0] >> 4), msgData.Timestamp);
			msgData.usDataNumber += 1;
			DS12_MAAL MacroAlarm;
			MacroAlarm.ucByte = data[1];
			msgData.MAAL_Inprogress = makeParameter((MacroAlarm.u.Inprogress != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_Metrology = makeParameter((MacroAlarm.u.Metrology != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_System = makeParameter((MacroAlarm.u.System != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_Tamper = makeParameter((MacroAlarm.u.Tamper != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_WaterQuality = makeParameter((MacroAlarm.u.WaterQuality != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_FlowPersistence = makeParameter((byte)MacroAlarm.u.FlowPersistence, msgData.Timestamp);
			msgData.MAAL_StopsLeaks = makeParameter((MacroAlarm.u.StopsLeaks != 0) ? true : false, msgData.Timestamp);
			msgData.usDataNumber += 7;
		}
		else if (msgData.Kind == DS12S_2 && data.size() >= 12)
		{
			msgData.MeterKey = makeParameter((byte)(data[0] >> 4), msgData.Timestamp);
			msgData.usDataNumber += 1;
			DS12_MAAL MacroAlarm;
			MacroAlarm.ucByte = data[1];
			msgData.MAAL_Inprogress = makeParameter((MacroAlarm.u.Inprogress != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_Metrology = makeParameter((MacroAlarm.u.Metrology != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_System = makeParameter((MacroAlarm.u.System != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_Tamper = makeParameter((MacroAlarm.u.Tamper != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_WaterQuality = makeParameter((MacroAlarm.u.WaterQuality != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_FlowPersistence = makeParameter((byte)MacroAlarm.u.FlowPersistence, msgData.Timestamp);
			msgData.MAAL_StopsLeaks = makeParameter((MacroAlarm.u.StopsLeaks != 0) ? true : false, msgData.Timestamp);
			msgData.usDataNumber += 7;
			DS12_MIAL_5Bytes MicroAlarm;
			MicroAlarm.ucByte[0] = data[2];
			MicroAlarm.ucByte[1] = data[3];
			MicroAlarm.ucByte[2] = data[4];
			MicroAlarm.ucByte[3] = data[5];
			MicroAlarm.ucByte[4] = data[6];
			msgData.MIAL_BlockedMeter = makeParameter((MicroAlarm.u.BlockedMeter != 0) ? true : false, msgData.Timestamp);
			msgData.MIAL_OverflowSmallSize = makeParameter((MicroAlarm.u.OverflowSmallSize != 0) ? true : false, msgData.Timestamp);
			msgData.MIAL_OverflowLargeSize = makeParameter((MicroAlarm.u.OverflowLargeSize != 0) ? true : false, msgData.Timestamp);
			msgData.MIAL_Battery = makeParameter((MicroAlarm.u.Battery != 0) ? true : false, msgData.Timestamp);
			msgData.MIAL_ClockUpdated = makeParameter((MicroAlarm.u.ClockUpdated != 0) ? true : false, msgData.Timestamp);
			msgData.MIAL_ModuleReconfigured = makeParameter((MicroAlarm.u.ModuleReconfigured != 0) ? true : false, msgData.Timestamp);
			msgData.MIAL_NoiseReception = makeParameter((MicroAlarm.u.NoiseReception != 0) ? true : false, msgData.Timestamp);
			msgData.MIAL_LowTemperature = makeParameter((MicroAlarm.u.LowTemperature != 0) ? true : false, msgData.Timestamp);
			msgData.MIAL_ReversedMeter = makeParameter((MicroAlarm.u.ReversedMeter != 0) ? true : false, msgData.Timestamp);
			msgData.MIAL_ModuleTampered = makeParameter((MicroAlarm.u.ModuleTampered != 0) ? true : false, msgData.Timestamp);
			msgData.MIAL_AcquisitionStageFailure = makeParameter((MicroAlarm.u.AcquisitionStageFailure != 0) ? true : false, msgData.Timestamp);
			msgData.usDataNumber += 11;
		}
		else if (msgData.Kind == DS12S_3 && data.size() >= 12)
		{
			msgData.MeterKey = makeParameter((byte)(data[0] >> 4), msgData.Timestamp);
			msgData.usDataNumber += 1;
			DS12_MAAL MacroAlarm;
			MacroAlarm.ucByte = data[1];
			msgData.MAAL_Inprogress = makeParameter((MacroAlarm.u.Inprogress != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_Metrology = makeParameter((MacroAlarm.u.Metrology != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_System = makeParameter((MacroAlarm.u.System != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_Tamper = makeParameter((MacroAlarm.u.Tamper != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_WaterQuality = makeParameter((MacroAlarm.u.WaterQuality != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_FlowPersistence = makeParameter((byte)MacroAlarm.u.FlowPersistence, msgData.Timestamp);
			msgData.MAAL_StopsLeaks = makeParameter((MacroAlarm.u.StopsLeaks != 0) ? true : false, msgData.Timestamp);
			msgData.usDataNumber += 7;
			msgData.MinFlowWeek = makeParameter(NonlinearScaleEC1(data[2]), msgData.Timestamp);
			msgData.MaxFlowWeek = makeParameter(NonlinearScaleEC1(data[3]), msgData.Timestamp);
			msgData.usDataNumber += 2;
			byte FlowPersistence = (byte)data[4] & 0x0F;
			msgData.PersistenceFlowDay = makeParameter(FlowPersistence, msgData.Timestamp);
			msgData.usDataNumber += 1;	
		}
		else if (msgData.Kind == DS12S_4 && data.size() >= 12)
		{
			msgData.MeterKey = makeParameter((byte)(data[0] >> 4), msgData.Timestamp);
			msgData.usDataNumber += 1;
			DS12_MAAL MacroAlarm;
			MacroAlarm.ucByte = data[1];
			msgData.MAAL_Inprogress = makeParameter((MacroAlarm.u.Inprogress != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_Metrology = makeParameter((MacroAlarm.u.Metrology != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_System = makeParameter((MacroAlarm.u.System != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_Tamper = makeParameter((MacroAlarm.u.Tamper != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_WaterQuality = makeParameter((MacroAlarm.u.WaterQuality != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_FlowPersistence = makeParameter((byte)MacroAlarm.u.FlowPersistence, msgData.Timestamp);
			msgData.MAAL_StopsLeaks = makeParameter((MacroAlarm.u.StopsLeaks != 0) ? true : false, msgData.Timestamp);
			msgData.usDataNumber += 7;
			msgData.MaxFlowMonth = makeParameter(NonlinearScaleEC1(data[4]), msgData.Timestamp);
			msgData.usDataNumber += 1;
		}
		else if (msgData.Kind == DS12S_5 && data.size() >= 12)
		{
			msgData.MeterKey = makeParameter((byte)(data[0] >> 4), msgData.Timestamp);
			msgData.usDataNumber += 1;
			DS12_MAAL MacroAlarm;
			MacroAlarm.ucByte = data[1];
			msgData.MAAL_Inprogress = makeParameter((MacroAlarm.u.Inprogress != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_Metrology = makeParameter((MacroAlarm.u.Metrology != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_System = makeParameter((MacroAlarm.u.System != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_Tamper = makeParameter((MacroAlarm.u.Tamper != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_WaterQuality = makeParameter((MacroAlarm.u.WaterQuality != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_FlowPersistence = makeParameter((byte)MacroAlarm.u.FlowPersistence, msgData.Timestamp);
			msgData.MAAL_StopsLeaks = makeParameter((MacroAlarm.u.StopsLeaks != 0) ? true : false, msgData.Timestamp);
			msgData.usDataNumber += 7;
		}
		else if (msgData.Kind == DS12S_6 && data.size() >= 12)
		{
			msgData.MeterKey = makeParameter((byte)(data[0] >> 4), msgData.Timestamp);
			msgData.usDataNumber += 1;
			DS12_MAAL MacroAlarm;
			MacroAlarm.ucByte = data[1];
			msgData.MAAL_Inprogress = makeParameter((MacroAlarm.u.Inprogress != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_Metrology = makeParameter((MacroAlarm.u.Metrology != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_System = makeParameter((MacroAlarm.u.System != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_Tamper = makeParameter((MacroAlarm.u.Tamper != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_WaterQuality = makeParameter((MacroAlarm.u.WaterQuality != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_FlowPersistence = makeParameter((byte)MacroAlarm.u.FlowPersistence, msgData.Timestamp);
			msgData.MAAL_StopsLeaks = makeParameter((MacroAlarm.u.StopsLeaks != 0) ? true : false, msgData.Timestamp);
			msgData.usDataNumber += 7;
			msgData.BackFlowAlternationWeek = makeParameter(NonlinearScaleEC1(data[3]), msgData.Timestamp);
			msgData.BackFlowVolumeWeek = makeParameter(NonlinearScaleEC1(data[4]), msgData.Timestamp);
			msgData.usDataNumber += 2;
		}
		else if (msgData.Kind == DS12S_7 && data.size() >= 12)
		{
			msgData.MeterKey = makeParameter((byte)(data[0] >> 4), msgData.Timestamp);
			msgData.usDataNumber += 1;
			DS12_MAAL MacroAlarm;
			MacroAlarm.ucByte = data[1];
			msgData.MAAL_Inprogress = makeParameter((MacroAlarm.u.Inprogress != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_Metrology = makeParameter((MacroAlarm.u.Metrology != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_System = makeParameter((MacroAlarm.u.System != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_Tamper = makeParameter((MacroAlarm.u.Tamper != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_WaterQuality = makeParameter((MacroAlarm.u.WaterQuality != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_FlowPersistence = makeParameter((byte)MacroAlarm.u.FlowPersistence, msgData.Timestamp);
			msgData.MAAL_StopsLeaks = makeParameter((MacroAlarm.u.StopsLeaks != 0) ? true : false, msgData.Timestamp);
			msgData.usDataNumber += 7;
			msgData.DateTime = makeParameter((unsigned long)GetG3time(data[3], data[4], data[5], data[6]), msgData.Timestamp);
			msgData.usDataNumber += 1;
		}
		else if (msgData.Kind == DS12S_8 && data.size() >= 12)
		{
			msgData.MeterKey = makeParameter((byte)(data[0] >> 4), msgData.Timestamp);
			msgData.usDataNumber += 1;
			DS12_CFG ConfigurationCFG;
			ConfigurationCFG.ucByte = data[9];
			msgData.CFG_DS12C_Enable = makeParameter((ConfigurationCFG.u.DS12C_Enabled != 0) ? true : false, msgData.Timestamp);
			msgData.CFG_DS12S_Enable = makeParameter((ConfigurationCFG.u.DS12S_Enabled != 0) ? true : false, msgData.Timestamp);
			msgData.CFG_DS12C_Transmit = makeParameter((ConfigurationCFG.u.DS12C_Transmit != 0) ? true : false, msgData.Timestamp);
			msgData.CFG_DS12S_Transmit = makeParameter((ConfigurationCFG.u.DS12S_Transmit != 0) ? true : false, msgData.Timestamp);
			msgData.CFG_DS12C_Redondancy = makeParameter((ConfigurationCFG.u.DS12C_Redondancy != 0) ? true : false, msgData.Timestamp);
			msgData.CFG_DS12S_Redondancy = makeParameter((ConfigurationCFG.u.DS12S_Redondancy != 0) ? true : false, msgData.Timestamp);
			msgData.CFG_DS15_Backup = makeParameter((ConfigurationCFG.u.DS15_Backup != 0) ? true : false, msgData.Timestamp);
			msgData.usDataNumber += 7;
			DS12_CFG2 ConfigurationCFG2;
			ConfigurationCFG2.ucByte = data[10];
			msgData.CFG2_Duration = makeParameter((USHORT)(ConfigurationCFG2.u.Duration*128), msgData.Timestamp);
			msgData.CFG2_MobileTool = makeParameter((ConfigurationCFG2.u.MobileTool != 0) ? true : false, msgData.Timestamp);
			msgData.usDataNumber += 2;
			msgData.EnergyConsumed = makeParameter((float) (data[11] * 0.4), msgData.Timestamp);
			msgData.usDataNumber += 1;		
		}
		else if (msgData.Kind == DS12_Event && data.size() >= 12)
		{
			msgData.FrameSequenceNumber = makeParameter((byte)(data[0] >> 4), msgData.Timestamp);
			msgData.usDataNumber += 1;
			DS12_MAAL MacroAlarm;
			MacroAlarm.ucByte = data[1];
			msgData.MAAL_Inprogress = makeParameter((MacroAlarm.u.Inprogress != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_Metrology = makeParameter((MacroAlarm.u.Metrology != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_System = makeParameter((MacroAlarm.u.System != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_Tamper = makeParameter((MacroAlarm.u.Tamper != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_WaterQuality = makeParameter((MacroAlarm.u.WaterQuality != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_FlowPersistence = makeParameter((byte)MacroAlarm.u.FlowPersistence, msgData.Timestamp);
			msgData.MAAL_StopsLeaks = makeParameter((MacroAlarm.u.StopsLeaks != 0) ? true : false, msgData.Timestamp);
			msgData.usDataNumber += 7;
			DS12_MIAL_5Bytes MicroAlarm;
			MicroAlarm.ucByte[0] = data[2];
			MicroAlarm.ucByte[1] = data[3];
			MicroAlarm.ucByte[2] = data[4];
			MicroAlarm.ucByte[3] = data[5];
			MicroAlarm.ucByte[4] = data[6];
			msgData.MIAL_BlockedMeter = makeParameter((MicroAlarm.u.BlockedMeter != 0) ? true : false, msgData.Timestamp);
			msgData.MIAL_OverflowSmallSize = makeParameter((MicroAlarm.u.OverflowSmallSize != 0) ? true : false, msgData.Timestamp);
			msgData.MIAL_OverflowLargeSize = makeParameter((MicroAlarm.u.OverflowLargeSize != 0) ? true : false, msgData.Timestamp);
			msgData.MIAL_Battery = makeParameter((MicroAlarm.u.Battery != 0) ? true : false, msgData.Timestamp);
			msgData.MIAL_ClockUpdated = makeParameter((MicroAlarm.u.ClockUpdated != 0) ? true : false, msgData.Timestamp);
			msgData.MIAL_ModuleReconfigured = makeParameter((MicroAlarm.u.ModuleReconfigured != 0) ? true : false, msgData.Timestamp);
			msgData.MIAL_NoiseReception = makeParameter((MicroAlarm.u.NoiseReception != 0) ? true : false, msgData.Timestamp);
			msgData.MIAL_LowTemperature = makeParameter((MicroAlarm.u.LowTemperature != 0) ? true : false, msgData.Timestamp);
			msgData.MIAL_ReversedMeter = makeParameter((MicroAlarm.u.ReversedMeter != 0) ? true : false, msgData.Timestamp);
			msgData.MIAL_ModuleTampered = makeParameter((MicroAlarm.u.ModuleTampered != 0) ? true : false, msgData.Timestamp);
			msgData.MIAL_AcquisitionStageFailure = makeParameter((MicroAlarm.u.AcquisitionStageFailure != 0) ? true : false, msgData.Timestamp);
			msgData.usDataNumber += 11;
			msgData.MeterKey = makeParameter((byte)(data[7] >> 4), msgData.Timestamp);
			msgData.CFG1_AlarmMatrix = makeParameter((data[7] && 0x04 == 0x04) ? true : false, msgData.Timestamp);
			msgData.usDataNumber += 2;
			msgData.BackFlowVolumeAlarm = makeParameter(NonlinearScaleEC1(data[8]), msgData.Timestamp);
			msgData.usDataNumber += 1;
			msgData.PersistenceFlowAlarm = makeParameter((byte)(data[10] >> 4), msgData.Timestamp);	
		}
	}
		
	return true;
}
int DecoderHRLc_G3_Sigfox::NonlinearScaleEC1(byte first)
{
	int value = 0;
	if (first <= 10)
		value = first;
	else if (first <= 20)
		value = 12 + ((first - 11) * 2);
	else if (first <= 54)
		value = 35 + ((first - 21) * 5);
	else if (first <= 74)
		value = 210 + ((first - 55) * 10);
	else if (first <= 94)
		value = 420 + ((first - 75) * 20);
	else if (first <= 114)
		value = 840 + ((first - 95) * 40);
	else if (first <= 134)
		value = 1680 + ((first - 115) * 80);
	else if (first <= 154)
		value = 3360 + ((first - 135) * 160);
	else if (first <= 174)
		value = 6720 + ((first - 155) * 320);
	else if (first <= 194)
		value = 13440 + ((first - 175) * 640);
	else if (first <= 214)
		value = 26880 + ((first - 195) * 1280);
	else if (first <= 234)
		value = 53760 + ((first - 215) * 2560);
	else if (first <= 253)
		value = 107520 + ((first - 235) * 5120);
	else if (first == 254)
		value = Overflow;
	else if (first == 255)
		value = Anomaly;

	return value;	
}
time_t DecoderHRLc_G3_Sigfox::GetG3time(byte first, byte second, byte third, byte fourth)
{
	struct tm sTime;
	sTime.tm_year = 2012-1970;
	sTime.tm_mon = 0;
	sTime.tm_mday = 1;
	sTime.tm_hour = 0;
	sTime.tm_min = 0;
	sTime.tm_sec = 0;
	sTime.tm_isdst = -1;
	time_t offsetG3 = mktime(&sTime);
	offsetG3 +=  (fourth *0x1000000) + (third * 0x10000) + (second * 0x100)+ first;
	return offsetG3;
}


bool DecoderHRLc_G3_Sigfox::DecodeMessage(const json_spirit::mArray& dataArray)
{
	for (auto i = dataArray.size(); i-- > 0; )
	{
		if (dataArray[i].type() != json_spirit::obj_type)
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

		if (i == 0) //Dernier Echantillon
		{
			if (lastValidMsgData.usDataNumber > 0 && lastValidMsgData.HasTimestamp)
				unsolicitedSend(lastValidMsgData); //Dernier Historique ----> Envoyer unsolicitedRead du dernier historique valide
		}
	}
	return true;
}

void DecoderHRLc_G3_Sigfox::setRecord(MessageData& msgData)
{
	_DEVIO_HISTO_RECORD sRecord;
	memset(&sRecord, 0, sizeof(sRecord));
	sRecord.usState = DEVIO_OK;

	for (int i = 0; i < m_historicalRequest->usNumberOfData; i++)
	{
		DEVIO_SRV_OBJECT& object = m_historicalRequest->sObject[i];
		std::string blocAddress;
		std::string fullAddress;
		std::string dataAddress;
		std::string deviceId;
		sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
		sRecord.sTime.ulTimeT = (ULONG)msgData.Timestamp;

		if (DecodeTools::tokenizeItemAddress((PSZ)object.aucAddress, blocAddress, fullAddress, dataAddress, deviceId))
		{
			DevIO::kit::AutoValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);

			strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), blocAddress.c_str());
			strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), fullAddress.c_str());
			sRecord.usObjectType = object.usType;
			sRecord.usState = DEVIO_NO_OK;

			if (boost::iequals(dataAddress, ADD_SNR) && msgData.SNR.valid())
			{
				sRecord.usState = devioValue << msgData.SNR;
			}
			else if (boost::iequals(dataAddress, ADD_LNK_QUALITY) && msgData.LinkQuality.valid())
			{
				sRecord.usState = devioValue << msgData.LinkQuality;
			}
			else if (boost::iequals(dataAddress, ADD_SEQUENCE_NUMBER) && msgData.SeqNumber.valid())
			{
				sRecord.usState = devioValue << msgData.SeqNumber;
			}
			else if (boost::iequals(dataAddress, ADD_RSSI) && msgData.RSSI.valid())
			{
				sRecord.usState = devioValue << msgData.RSSI;
			}
			else if (boost::iequals(dataAddress, ADD_SIGNAL_LEVEL) && msgData.SignalLevel.valid())
			{
				sRecord.usState = devioValue << msgData.SignalLevel;
			}
			else if (boost::iequals(dataAddress, ADD_FCNT) && msgData.fcnt.valid())
			{
				sRecord.usState = devioValue << msgData.fcnt;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_KIND) && msgData.Kind.valid())
			{
				sRecord.usState = devioValue << msgData.Kind;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_FrameSequenceNumber) && msgData.FrameSequenceNumber.valid())
			{
				sRecord.usState = devioValue << msgData.FrameSequenceNumber;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_AlarmSequenceNumber) && msgData.AlarmSequenceNumber.valid())
			{
				sRecord.usState = devioValue << msgData.AlarmSequenceNumber;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MeterKey) && msgData.MeterKey.valid())
			{
				sRecord.usState = devioValue << msgData.MeterKey;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MAAL_Inprogress) && msgData.MAAL_Inprogress.valid())
			{
				sRecord.usState = devioValue << msgData.MAAL_Inprogress;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MAAL_Metrology) && msgData.MAAL_Metrology.valid())
			{
				sRecord.usState = devioValue << msgData.MAAL_Metrology;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MAAL_System) && msgData.MAAL_System.valid())
			{
				sRecord.usState = devioValue << msgData.MAAL_System;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MAAL_Tamper) && msgData.MAAL_Tamper.valid())
			{
				sRecord.usState = devioValue << msgData.MAAL_Tamper;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MAAL_WaterQuality) && msgData.MAAL_WaterQuality.valid())
			{
				sRecord.usState = devioValue << msgData.MAAL_WaterQuality;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MAAL_FlowPersistence) && msgData.MAAL_FlowPersistence.valid())
			{
				sRecord.usState = devioValue << msgData.MAAL_FlowPersistence;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MAAL_StopsLeaks) && msgData.MAAL_StopsLeaks.valid())
			{
				sRecord.usState = devioValue << msgData.MAAL_StopsLeaks;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MIAL_ModuleTampered) && msgData.MIAL_ModuleTampered.valid())
			{
				sRecord.usState = devioValue << msgData.MIAL_ModuleTampered;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MIAL_AcquisitionStageFailure) && msgData.MIAL_AcquisitionStageFailure.valid())
			{
				sRecord.usState = devioValue << msgData.MIAL_AcquisitionStageFailure;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MIAL_BlockedMeter) && msgData.MIAL_BlockedMeter.valid())
			{
				sRecord.usState = devioValue << msgData.MIAL_BlockedMeter;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MIAL_OverflowSmallSize) && msgData.MIAL_OverflowSmallSize.valid())
			{
				sRecord.usState = devioValue << msgData.MIAL_OverflowSmallSize;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MIAL_OverflowLargeSize) && msgData.MIAL_OverflowLargeSize.valid())
			{
				sRecord.usState = devioValue << msgData.MIAL_OverflowLargeSize;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MIAL_Battery) && msgData.MIAL_Battery.valid())
			{
				sRecord.usState = devioValue << msgData.MIAL_Battery;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MIAL_ClockUpdated) && msgData.MIAL_ClockUpdated.valid())
			{
				sRecord.usState = devioValue << msgData.MIAL_ClockUpdated;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MIAL_ModuleReconfigured) && msgData.MIAL_ModuleReconfigured.valid())
			{
				sRecord.usState = devioValue << msgData.MIAL_ModuleReconfigured;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MIAL_NoiseReception) && msgData.MIAL_NoiseReception.valid())
			{
				sRecord.usState = devioValue << msgData.MIAL_NoiseReception;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MIAL_LowTemperature) && msgData.MIAL_LowTemperature.valid())
			{
				sRecord.usState = devioValue << msgData.MIAL_LowTemperature;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MIAL_ReversedMeter) && msgData.MIAL_ReversedMeter.valid())
			{
				sRecord.usState = devioValue << msgData.MIAL_ReversedMeter;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_Index) && msgData.Index.valid())
			{
				sRecord.usState = devioValue << msgData.Index;
				sRecord.sTime.ulTimeT = (ULONG)msgData.Index.timestamp();
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_PersistenceZeroFlowDay) && msgData.PersistenceZeroFlowDay.valid())
			{
				sRecord.usState = devioValue << msgData.PersistenceZeroFlowDay;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MinFlowDay) && msgData.MinFlowDay.valid())
			{
				sRecord.usState = devioValue << msgData.MinFlowDay;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MaxFlowDay) && msgData.MaxFlowDay.valid())
			{
				sRecord.usState = devioValue << msgData.MaxFlowDay;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MinFlowWeek) && msgData.MinFlowWeek.valid())
			{
				sRecord.usState = devioValue << msgData.MinFlowWeek;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MaxFlowWeek) && msgData.MaxFlowWeek.valid())
			{
				sRecord.usState = devioValue << msgData.MaxFlowWeek;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_PersistenceFlowDay) && msgData.PersistenceFlowDay.valid())
			{
				sRecord.usState = devioValue << msgData.PersistenceFlowDay;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MaxFlowMonth) && msgData.MaxFlowMonth.valid())
			{
				sRecord.usState = devioValue << msgData.MaxFlowMonth;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_BackFlowAlternationWeek) && msgData.BackFlowAlternationWeek.valid())
			{
				sRecord.usState = devioValue << msgData.BackFlowAlternationWeek;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_BackFlowVolumeWeek) && msgData.BackFlowVolumeWeek.valid())
			{
				sRecord.usState = devioValue << msgData.BackFlowVolumeWeek;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_DateTime) && msgData.DateTime.valid())
			{
				sRecord.usState = devioValue << msgData.DateTime;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_CFG_DS12C_Enable) && msgData.CFG_DS12C_Enable.valid())
			{
				sRecord.usState = devioValue << msgData.CFG_DS12C_Enable;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_CFG_DS12S_Enable) && msgData.CFG_DS12S_Enable.valid())
			{
				sRecord.usState = devioValue << msgData.CFG_DS12S_Enable;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_CFG_DS12C_Transmit) && msgData.CFG_DS12C_Transmit.valid())
			{
				sRecord.usState = devioValue << msgData.CFG_DS12C_Transmit;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_CFG_DS12S_Transmit) && msgData.CFG_DS12S_Transmit.valid())
			{
				sRecord.usState = devioValue << msgData.CFG_DS12S_Transmit;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_CFG_DS12C_Redondancy) && msgData.CFG_DS12C_Redondancy.valid())
			{
				sRecord.usState = devioValue << msgData.CFG_DS12C_Redondancy;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_CFG_DS12S_Redondancy) && msgData.CFG_DS12S_Redondancy.valid())
			{
				sRecord.usState = devioValue << msgData.CFG_DS12S_Redondancy;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_CFG_DS15_Backup) && msgData.CFG_DS15_Backup.valid())
			{
				sRecord.usState = devioValue << msgData.CFG_DS15_Backup;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_CFG2_Duration) && msgData.CFG2_Duration.valid())
			{
				sRecord.usState = devioValue << msgData.CFG2_Duration;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_CFG2_MobileTool) && msgData.CFG2_MobileTool.valid())
			{
				sRecord.usState = devioValue << msgData.CFG2_MobileTool;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_EnergyConsumed) && msgData.EnergyConsumed.valid())
			{
				sRecord.usState = devioValue << msgData.EnergyConsumed;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_ALC_ModuleTampered) && msgData.ALC_ModuleTampered.valid())
			{
				sRecord.usState = devioValue << msgData.ALC_ModuleTampered;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_ALC_BackFlow) && msgData.ALC_BackFlow.valid())
			{
				sRecord.usState = devioValue << msgData.ALC_BackFlow;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_ALC_FlowPersistence) && msgData.ALC_FlowPersistence.valid())
			{
				sRecord.usState = devioValue << msgData.ALC_FlowPersistence;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_ALC_StopPersistence) && msgData.ALC_StopPersistence.valid())
			{
				sRecord.usState = devioValue << msgData.ALC_StopPersistence;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_CFG1_AlarmMatrix) && msgData.CFG1_AlarmMatrix.valid())
			{
				sRecord.usState = devioValue << msgData.CFG1_AlarmMatrix;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_BackFlowVolumeAlarme) && msgData.BackFlowVolumeAlarm.valid())
			{
				sRecord.usState = devioValue << msgData.BackFlowVolumeAlarm;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_PersistenceFlowAlarm) && msgData.PersistenceFlowAlarm.valid())
			{
				sRecord.usState = devioValue << msgData.PersistenceFlowAlarm;
			}

			if (sRecord.usState == DEVIO_OK)
			{
				sRecord.sValue = devioValue.value();
				DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
			}
		}
	}
}

void DecoderHRLc_G3_Sigfox::unsolicitedSend(MessageData& msgData, bool realunsoll)
{
	ULONG ulStrLen = 0;

	ULONG usLen = sizeof(DEVIO_SRV_READ) + (msgData.usDataNumber - 1) * sizeof(DEVIO_SRV_OBJECT) + ulStrLen;
	DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead((PDEVIO_SRV_READ)DevIOMemAlloc(usLen));
	memset(pSrvRead.get(), 0, usLen);

	PCHAR pvData = ((PCHAR)pSrvRead.get()) + sizeof(DEVIO_SRV_READ) + (msgData.usDataNumber - 1) * sizeof(DEVIO_SRV_OBJECT);

	pSrvRead->sHeader.usAcces = DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment = DEVIO_OK;
	pSrvRead->hEquipmentHandle = DEVIO_NO_HANDLE;
	pSrvRead->hBlocHandle = DEVIO_NO_HANDLE;
	pSrvRead->sHeader.sPassport.ulNumBloc = DEVIO_UNSIGNIFIANT;
	pSrvRead->usBlocTypeIO = DEVIO_INPUT;
	pSrvRead->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;

	pSrvRead->usNumberOfData = msgData.usDataNumber;

	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), reinterpret_cast<char*>(m_historicalRequest->aucEquipmentAddress));
	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentCallAddress), reinterpret_cast<char*>(m_historicalRequest->aucEquipmentCallAddress));

	std::string blocAddress;
	std::string fullAddress;
	std::string dataAddress;
	std::string deviceId;

	if (!realunsoll)
	{
		if (!DecodeTools::tokenizeItemAddress((PSZ)m_historicalRequest->sObject[0].aucAddress, blocAddress, fullAddress, dataAddress, deviceId))
			return;
	}
	else
	{
		std::string Address((PSZ)m_historicalRequest->sHistorical.aucDirFileEquipment);
		size_t found = Address.find(ADD_RESS_SEPARATOR);
		if (found == std::string::npos)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nunsolicitedSend Invalid address:%s ") % Address;
			return;
		}
		deviceId = Address.substr(0, found);
		blocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
	}

	if (blocAddress.length())
	{
		strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), blocAddress.c_str());

		for (int usCmp = 0; usCmp < msgData.usDataNumber; usCmp++)
		{
			DEVIO_SRV_OBJECT& object = pSrvRead->sObject[usCmp];
			std::string aucAddress = deviceId + ((deviceId != "") ? ADD_RESS_SEPARATOR : "");
			object.usTypeIO = DEVIO_INPUT;
			object.usState = DEVIO_OK;

			if (msgData.SNR.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.SNR;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.SNR.timestamp();
				aucAddress += ADD_SNR;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.SNR.reset();
				continue;
			}
			if (msgData.LinkQuality.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.LinkQuality;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.LinkQuality.timestamp();
				aucAddress += ADD_LNK_QUALITY;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.LinkQuality.reset();
				continue;
			}
			if (msgData.SeqNumber.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_ULONG;
				pSrvRead->sObject[usCmp].sValue.ul = msgData.SeqNumber;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.SeqNumber.timestamp();
				aucAddress += ADD_SEQUENCE_NUMBER;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.SeqNumber.reset();
				continue;
			}
			if (msgData.RSSI.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.RSSI;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.RSSI.timestamp();
				aucAddress += ADD_RSSI;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.RSSI.reset();
				continue;
			}
			if (msgData.SignalLevel.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.SignalLevel;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.SignalLevel.timestamp();
				aucAddress += ADD_SIGNAL_LEVEL;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.SignalLevel.reset();
				continue;
			}
			if (msgData.fcnt.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_UINT;
				pSrvRead->sObject[usCmp].sValue.ui = msgData.fcnt;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.fcnt.timestamp();
				aucAddress += ADD_FCNT;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.fcnt.reset();
				continue;
			}
			if (msgData.Kind.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.Kind;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Kind.timestamp();
				aucAddress += ADD_HRLC_G3_KIND;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Kind.reset();
				continue;
			}
			if (msgData.FrameSequenceNumber.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.FrameSequenceNumber;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.FrameSequenceNumber.timestamp();
				aucAddress += ADD_HRLC_G3_FrameSequenceNumber;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.FrameSequenceNumber.reset();
				continue;
			}
			if (msgData.AlarmSequenceNumber.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.AlarmSequenceNumber;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.AlarmSequenceNumber.timestamp();
				aucAddress += ADD_HRLC_G3_AlarmSequenceNumber;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.AlarmSequenceNumber.reset();
				continue;
			}
			if (msgData.MeterKey.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.MeterKey;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.MeterKey.timestamp();
				aucAddress += ADD_HRLC_G3_MeterKey;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.MeterKey.reset();
				continue;
			}
			if (msgData.MAAL_Inprogress.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.MAAL_Inprogress;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.MAAL_Inprogress.timestamp();
				aucAddress += ADD_HRLC_G3_MAAL_Inprogress;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.MAAL_Inprogress.reset();
				continue;
			}
			if (msgData.MAAL_Metrology.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.MAAL_Metrology;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.MAAL_Metrology.timestamp();
				aucAddress += ADD_HRLC_G3_MAAL_Metrology;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.MAAL_Metrology.reset();
				continue;
			}
			if (msgData.MAAL_System.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.MAAL_System;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.MAAL_System.timestamp();
				aucAddress += ADD_HRLC_G3_MAAL_System;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.MAAL_System.reset();
				continue;
			}
			if (msgData.MAAL_Tamper.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.MAAL_Tamper;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.MAAL_Tamper.timestamp();
				aucAddress += ADD_HRLC_G3_MAAL_Tamper;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.MAAL_Tamper.reset();
				continue;
			}
			if (msgData.MAAL_WaterQuality.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.MAAL_WaterQuality;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.MAAL_WaterQuality.timestamp();
				aucAddress += ADD_HRLC_G3_MAAL_WaterQuality;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.MAAL_WaterQuality.reset();
				continue;
			}
			if (msgData.MAAL_FlowPersistence.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.MAAL_FlowPersistence;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.MAAL_FlowPersistence.timestamp();
				aucAddress += ADD_HRLC_G3_MAAL_FlowPersistence;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.MAAL_FlowPersistence.reset();
				continue;
			}
			if (msgData.MAAL_StopsLeaks.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.MAAL_StopsLeaks;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.MAAL_StopsLeaks.timestamp();
				aucAddress += ADD_HRLC_G3_MAAL_StopsLeaks;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.MAAL_StopsLeaks.reset();
				continue;
			}
			if (msgData.MIAL_ModuleTampered.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.MIAL_ModuleTampered;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.MIAL_ModuleTampered.timestamp();
				aucAddress += ADD_HRLC_G3_MIAL_ModuleTampered;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.MIAL_ModuleTampered.reset();
				continue;
			}
			if (msgData.MIAL_AcquisitionStageFailure.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.MIAL_AcquisitionStageFailure;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.MIAL_AcquisitionStageFailure.timestamp();
				aucAddress += ADD_HRLC_G3_MIAL_AcquisitionStageFailure;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.MIAL_AcquisitionStageFailure.reset();
				continue;
			}
			if (msgData.MIAL_BlockedMeter.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.MIAL_BlockedMeter;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.MIAL_BlockedMeter.timestamp();
				aucAddress += ADD_HRLC_G3_MIAL_BlockedMeter;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.MIAL_BlockedMeter.reset();
				continue;
			}
			if (msgData.MIAL_OverflowSmallSize.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.MIAL_OverflowSmallSize;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.MIAL_OverflowSmallSize.timestamp();
				aucAddress += ADD_HRLC_G3_MIAL_OverflowSmallSize;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.MIAL_OverflowSmallSize.reset();
				continue;
			}
			if (msgData.MIAL_OverflowLargeSize.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.MIAL_OverflowLargeSize;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.MIAL_OverflowLargeSize.timestamp();
				aucAddress += ADD_HRLC_G3_MIAL_OverflowLargeSize;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.MIAL_OverflowLargeSize.reset();
				continue;
			}
			if (msgData.MIAL_Battery.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.MIAL_Battery;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.MIAL_Battery.timestamp();
				aucAddress += ADD_HRLC_G3_MIAL_Battery;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.MIAL_Battery.reset();
				continue;
			}
			if (msgData.MIAL_ClockUpdated.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.MIAL_ClockUpdated;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.MIAL_ClockUpdated.timestamp();
				aucAddress += ADD_HRLC_G3_MIAL_ClockUpdated;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.MIAL_ClockUpdated.reset();
				continue;
			}
			if (msgData.MIAL_ModuleReconfigured.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.MIAL_ModuleReconfigured;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.MIAL_ModuleReconfigured.timestamp();
				aucAddress += ADD_HRLC_G3_MIAL_ModuleReconfigured;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.MIAL_ModuleReconfigured.reset();
				continue;
			}
			if (msgData.MIAL_NoiseReception.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.MIAL_NoiseReception;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.MIAL_NoiseReception.timestamp();
				aucAddress += ADD_HRLC_G3_MIAL_NoiseReception;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.MIAL_NoiseReception.reset();
				continue;
			}
			if (msgData.MIAL_LowTemperature.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.MIAL_LowTemperature;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.MIAL_LowTemperature.timestamp();
				aucAddress += ADD_HRLC_G3_MIAL_LowTemperature;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.MIAL_LowTemperature.reset();
				continue;
			}
			if (msgData.MIAL_ReversedMeter.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.MIAL_ReversedMeter;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.MIAL_ReversedMeter.timestamp();
				aucAddress += ADD_HRLC_G3_MIAL_ReversedMeter;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.MIAL_ReversedMeter.reset();
				continue;
			}
			if (msgData.Index.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_UINT;
				pSrvRead->sObject[usCmp].sValue.ui = msgData.Index;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Index.timestamp();
				aucAddress += ADD_HRLC_G3_Index;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Index.reset();
				continue;
			}
			if (msgData.PersistenceZeroFlowDay.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.PersistenceZeroFlowDay;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.PersistenceZeroFlowDay.timestamp();
				aucAddress += ADD_HRLC_G3_PersistenceZeroFlowDay;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.PersistenceZeroFlowDay.reset();
				continue;
			}
			if (msgData.MinFlowDay.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_INT;
				pSrvRead->sObject[usCmp].sValue.i = msgData.MinFlowDay;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.MinFlowDay.timestamp();
				aucAddress += ADD_HRLC_G3_MinFlowDay;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.MinFlowDay.reset();
				continue;
			}
			if (msgData.MaxFlowDay.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_INT;
				pSrvRead->sObject[usCmp].sValue.i = msgData.MaxFlowDay;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.MaxFlowDay.timestamp();
				aucAddress += ADD_HRLC_G3_MaxFlowDay;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.MaxFlowDay.reset();
				continue;
			}
			if (msgData.MinFlowWeek.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_INT;
				pSrvRead->sObject[usCmp].sValue.i = msgData.MinFlowWeek;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.MinFlowWeek.timestamp();
				aucAddress += ADD_HRLC_G3_MinFlowWeek;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.MinFlowWeek.reset();
				continue;
			}
			if (msgData.MaxFlowWeek.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_INT;
				pSrvRead->sObject[usCmp].sValue.i = msgData.MaxFlowWeek;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.MaxFlowWeek.timestamp();
				aucAddress += ADD_HRLC_G3_MaxFlowWeek;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.MaxFlowWeek.reset();
				continue;
			}
			if (msgData.PersistenceFlowDay.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.PersistenceFlowDay;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.PersistenceFlowDay.timestamp();
				aucAddress += ADD_HRLC_G3_PersistenceFlowDay;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.PersistenceFlowDay.reset();
				continue;
			}
			if (msgData.MaxFlowMonth.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_INT;
				pSrvRead->sObject[usCmp].sValue.i = msgData.MaxFlowMonth;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.MaxFlowMonth.timestamp();
				aucAddress += ADD_HRLC_G3_MaxFlowMonth;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.MaxFlowMonth.reset();
				continue;
			}
			if (msgData.BackFlowAlternationWeek.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_INT;
				pSrvRead->sObject[usCmp].sValue.i = msgData.BackFlowAlternationWeek;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.BackFlowAlternationWeek.timestamp();
				aucAddress += ADD_HRLC_G3_BackFlowAlternationWeek;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.BackFlowAlternationWeek.reset();
				continue;
			}
			if (msgData.BackFlowVolumeWeek.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_INT;
				pSrvRead->sObject[usCmp].sValue.i = msgData.BackFlowVolumeWeek;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.BackFlowVolumeWeek.timestamp();
				aucAddress += ADD_HRLC_G3_BackFlowVolumeWeek;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.BackFlowVolumeWeek.reset();
				continue;
			}
			if (msgData.DateTime.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_ULONG;
				pSrvRead->sObject[usCmp].sValue.ul = msgData.DateTime;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.DateTime.timestamp();
				aucAddress += ADD_HRLC_G3_DateTime;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.DateTime.reset();
				continue;
			}
			if (msgData.CFG_DS12C_Enable.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.CFG_DS12C_Enable;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.CFG_DS12C_Enable.timestamp();
				aucAddress += ADD_HRLC_G3_CFG_DS12C_Enable;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.CFG_DS12C_Enable.reset();
				continue;
			}
			if (msgData.CFG_DS12S_Enable.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.CFG_DS12S_Enable;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.CFG_DS12S_Enable.timestamp();
				aucAddress += ADD_HRLC_G3_CFG_DS12S_Enable;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.CFG_DS12S_Enable.reset();
				continue;
			}
			if (msgData.CFG_DS12C_Transmit.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.CFG_DS12C_Transmit;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.CFG_DS12C_Transmit.timestamp();
				aucAddress += ADD_HRLC_G3_CFG_DS12C_Transmit;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.CFG_DS12C_Transmit.reset();
				continue;
			}
			if (msgData.CFG_DS12S_Transmit.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.CFG_DS12S_Transmit;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.CFG_DS12S_Transmit.timestamp();
				aucAddress += ADD_HRLC_G3_CFG_DS12S_Transmit;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.CFG_DS12S_Transmit.reset();
				continue;
			}
			if (msgData.CFG_DS12C_Redondancy.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.CFG_DS12C_Redondancy;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.CFG_DS12C_Redondancy.timestamp();
				aucAddress += ADD_HRLC_G3_CFG_DS12C_Redondancy;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.CFG_DS12C_Redondancy.reset();
				continue;
			}
			if (msgData.CFG_DS12S_Redondancy.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.CFG_DS12S_Redondancy;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.CFG_DS12S_Redondancy.timestamp();
				aucAddress += ADD_HRLC_G3_CFG_DS12S_Redondancy;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.CFG_DS12S_Redondancy.reset();
				continue;
			}
			if (msgData.CFG_DS15_Backup.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.CFG_DS15_Backup;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.CFG_DS15_Backup.timestamp();
				aucAddress += ADD_HRLC_G3_CFG_DS15_Backup;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.CFG_DS15_Backup.reset();
				continue;
			}
			if (msgData.CFG2_Duration.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
				pSrvRead->sObject[usCmp].sValue.us = msgData.CFG2_Duration;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.CFG2_Duration.timestamp();
				aucAddress += ADD_HRLC_G3_CFG2_Duration;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.CFG2_Duration.reset();
				continue;
			}
			if (msgData.CFG2_MobileTool.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.CFG2_MobileTool;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.CFG2_MobileTool.timestamp();
				aucAddress += ADD_HRLC_G3_CFG2_MobileTool;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.CFG2_MobileTool.reset();
				continue;
			}
			if (msgData.EnergyConsumed.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_FLOAT;
				pSrvRead->sObject[usCmp].sValue.f = msgData.EnergyConsumed;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.EnergyConsumed.timestamp();
				aucAddress += ADD_HRLC_G3_EnergyConsumed;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.EnergyConsumed.reset();
				continue;
			}
			if (msgData.ALC_ModuleTampered.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.ALC_ModuleTampered;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.ALC_ModuleTampered.timestamp();
				aucAddress += ADD_HRLC_G3_ALC_ModuleTampered;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.ALC_ModuleTampered.reset();
				continue;
			}
			if (msgData.ALC_BackFlow.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.ALC_BackFlow;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.ALC_BackFlow.timestamp();
				aucAddress += ADD_HRLC_G3_ALC_BackFlow;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.ALC_BackFlow.reset();
				continue;
			}
			if (msgData.ALC_FlowPersistence.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.ALC_FlowPersistence;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.ALC_FlowPersistence.timestamp();
				aucAddress += ADD_HRLC_G3_ALC_FlowPersistence;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.ALC_FlowPersistence.reset();
				continue;
			}
			if (msgData.ALC_StopPersistence.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.ALC_StopPersistence;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.ALC_StopPersistence.timestamp();
				aucAddress += ADD_HRLC_G3_ALC_StopPersistence;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.ALC_StopPersistence.reset();
				continue;
			}
			if (msgData.CFG1_AlarmMatrix.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.CFG1_AlarmMatrix;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.CFG1_AlarmMatrix.timestamp();
				aucAddress += ADD_HRLC_G3_CFG1_AlarmMatrix;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.CFG1_AlarmMatrix.reset();
				continue;
			}
			if (msgData.BackFlowVolumeAlarm.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_INT;
				pSrvRead->sObject[usCmp].sValue.i = msgData.BackFlowVolumeAlarm;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.BackFlowVolumeAlarm.timestamp();
				aucAddress += ADD_HRLC_G3_BackFlowVolumeAlarme;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.BackFlowVolumeAlarm.reset();
				continue;
			}
			if (msgData.PersistenceFlowAlarm.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.PersistenceFlowAlarm;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.PersistenceFlowAlarm.timestamp();
				aucAddress += ADD_HRLC_G3_PersistenceFlowAlarm;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.PersistenceFlowAlarm.reset();
				continue;
			}

		}

		DevIOReqSendL((char*)m_serverName.c_str(),
			DEVIO_RID_UNSOLLICITED_READ,
			pSrvRead.get(),
			usLen,
			DEVIO_PRIORITY_MIDLE_HIGHT);

		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());
	}
}
// Send Unsollicited History
void DecoderHRLc_G3_Sigfox::SendUnsollData(std::string parameter)
{
	_DEVIO_HISTO_RECORD devioHistoRecord;
	std::string Address((PSZ)m_historicalRequest->sHistorical.aucDirFileEquipment);
	size_t found = Address.find(ADD_RESS_SEPARATOR);
	if (found == std::string::npos)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nSendUnsollData Invalid address:%s ") % Address;
		return;
	}
	std::string deviceId = Address.substr(0, found);

	memset(&devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD));
	std::string itemBlocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
	itemBlocAddress.copy((PSTR)devioHistoRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);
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

	// Common Data
	if (lastValidMsgData.SNR.valid()) { SET_HISTORICAL_RECORD_D(ADD_SNR, SNR); }
	if (lastValidMsgData.LinkQuality.valid()) { SET_HISTORICAL_RECORD(ADD_LNK_QUALITY, DEVIO_DATA_BYTE, LinkQuality); }
	if (lastValidMsgData.SeqNumber.valid()) { SET_HISTORICAL_RECORD(ADD_SEQUENCE_NUMBER, DEVIO_DATA_ULONG, SeqNumber); }
	if (lastValidMsgData.RSSI.valid()) { SET_HISTORICAL_RECORD_D(ADD_RSSI, RSSI); }
	if (lastValidMsgData.SignalLevel.valid()) { SET_HISTORICAL_RECORD(ADD_SIGNAL_LEVEL, DEVIO_DATA_BYTE, SignalLevel); }
	if (lastValidMsgData.fcnt.valid()) { SET_HISTORICAL_RECORD(ADD_FCNT, DEVIO_DATA_UINT, fcnt); }
	// Default Message
	if (lastValidMsgData.Kind.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_KIND, DEVIO_DATA_BYTE, Kind); }
	if (lastValidMsgData.FrameSequenceNumber.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_FrameSequenceNumber, DEVIO_DATA_BYTE, FrameSequenceNumber); }
	if (lastValidMsgData.AlarmSequenceNumber.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_AlarmSequenceNumber, DEVIO_DATA_BYTE, AlarmSequenceNumber); }
	if (lastValidMsgData.MeterKey.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_MeterKey, DEVIO_DATA_BYTE, MeterKey); }
	if (lastValidMsgData.MAAL_Inprogress.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_MAAL_Inprogress, DEVIO_DATA_BOOL, MAAL_Inprogress); }
	if (lastValidMsgData.MAAL_Metrology.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_MAAL_Metrology, DEVIO_DATA_BOOL, MAAL_Metrology); }
	if (lastValidMsgData.MAAL_System.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_MAAL_System, DEVIO_DATA_BOOL, MAAL_System); }
	if (lastValidMsgData.MAAL_Tamper.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_MAAL_Tamper, DEVIO_DATA_BOOL, MAAL_Tamper); }
	if (lastValidMsgData.MAAL_WaterQuality.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_MAAL_WaterQuality, DEVIO_DATA_BOOL, MAAL_WaterQuality); }
	if (lastValidMsgData.MAAL_FlowPersistence.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_MAAL_FlowPersistence, DEVIO_DATA_BYTE, MAAL_FlowPersistence); }
	if (lastValidMsgData.MAAL_StopsLeaks.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_MAAL_StopsLeaks, DEVIO_DATA_BOOL, MAAL_StopsLeaks); }
	if (lastValidMsgData.MIAL_ModuleTampered.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_MIAL_ModuleTampered, DEVIO_DATA_BOOL, MIAL_ModuleTampered); }
	if (lastValidMsgData.MIAL_AcquisitionStageFailure.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_MIAL_AcquisitionStageFailure, DEVIO_DATA_BOOL, MIAL_AcquisitionStageFailure); }
	if (lastValidMsgData.MIAL_BlockedMeter.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_MIAL_BlockedMeter, DEVIO_DATA_BOOL, MIAL_BlockedMeter); }
	if (lastValidMsgData.MIAL_OverflowSmallSize.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_MIAL_OverflowSmallSize, DEVIO_DATA_BOOL, MIAL_OverflowSmallSize); }
	if (lastValidMsgData.MIAL_OverflowLargeSize.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_MIAL_OverflowLargeSize, DEVIO_DATA_BOOL, MIAL_OverflowLargeSize); }
	if (lastValidMsgData.MIAL_Battery.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_MIAL_Battery, DEVIO_DATA_BOOL, MIAL_Battery); }
	if (lastValidMsgData.MIAL_ClockUpdated.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_MIAL_ClockUpdated, DEVIO_DATA_BOOL, MIAL_ClockUpdated); }
	if (lastValidMsgData.MIAL_ModuleReconfigured.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_MIAL_ModuleReconfigured, DEVIO_DATA_BOOL, MIAL_ModuleReconfigured); }
	if (lastValidMsgData.MIAL_NoiseReception.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_MIAL_NoiseReception, DEVIO_DATA_BOOL, MIAL_NoiseReception); }
	if (lastValidMsgData.MIAL_LowTemperature.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_MIAL_LowTemperature, DEVIO_DATA_BOOL, MIAL_LowTemperature); }
	if (lastValidMsgData.MIAL_ReversedMeter.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_MIAL_ReversedMeter, DEVIO_DATA_BOOL, MIAL_ReversedMeter); }
	if (lastValidMsgData.Index.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_Index, DEVIO_DATA_UINT, Index); }
	if (lastValidMsgData.PersistenceZeroFlowDay.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_PersistenceZeroFlowDay, DEVIO_DATA_BYTE, PersistenceZeroFlowDay); }
	if (lastValidMsgData.MinFlowDay.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_MinFlowDay, DEVIO_DATA_INT, MinFlowDay); }
	if (lastValidMsgData.MaxFlowDay.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_MaxFlowDay, DEVIO_DATA_INT, MaxFlowDay); }
	if (lastValidMsgData.MinFlowWeek.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_MinFlowWeek, DEVIO_DATA_INT, MinFlowWeek); }
	if (lastValidMsgData.MaxFlowWeek.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_MaxFlowWeek, DEVIO_DATA_INT, MaxFlowWeek); }
	if (lastValidMsgData.PersistenceFlowDay.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_PersistenceFlowDay, DEVIO_DATA_BYTE, PersistenceFlowDay); }
	if (lastValidMsgData.MaxFlowMonth.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_MaxFlowMonth, DEVIO_DATA_INT, MaxFlowMonth); }
	if (lastValidMsgData.BackFlowAlternationWeek.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_BackFlowAlternationWeek, DEVIO_DATA_INT, BackFlowAlternationWeek); }
	if (lastValidMsgData.BackFlowVolumeWeek.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_BackFlowVolumeWeek, DEVIO_DATA_INT, BackFlowVolumeWeek); }
	if (lastValidMsgData.DateTime.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_DateTime, DEVIO_DATA_ULONG, DateTime); }
	if (lastValidMsgData.CFG_DS12C_Enable.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_CFG_DS12C_Enable, DEVIO_DATA_BOOL, CFG_DS12C_Enable); }
	if (lastValidMsgData.CFG_DS12S_Enable.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_CFG_DS12S_Enable, DEVIO_DATA_BOOL, CFG_DS12S_Enable); }
	if (lastValidMsgData.CFG_DS12C_Transmit.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_CFG_DS12C_Transmit, DEVIO_DATA_BOOL, CFG_DS12C_Transmit); }
	if (lastValidMsgData.CFG_DS12S_Transmit.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_CFG_DS12S_Transmit, DEVIO_DATA_BOOL, CFG_DS12S_Transmit); }
	if (lastValidMsgData.CFG_DS12C_Redondancy.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_CFG_DS12C_Redondancy, DEVIO_DATA_BOOL, CFG_DS12C_Redondancy); }
	if (lastValidMsgData.CFG_DS12S_Redondancy.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_CFG_DS12S_Redondancy, DEVIO_DATA_BOOL, CFG_DS12S_Redondancy); }
	if (lastValidMsgData.CFG_DS15_Backup.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_CFG_DS15_Backup, DEVIO_DATA_BOOL, CFG_DS15_Backup); }
	if (lastValidMsgData.CFG2_Duration.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_CFG2_Duration, DEVIO_DATA_USHORT, CFG2_Duration); }
	if (lastValidMsgData.CFG2_MobileTool.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_CFG2_MobileTool, DEVIO_DATA_BOOL, CFG2_MobileTool); }
	if (lastValidMsgData.EnergyConsumed.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_EnergyConsumed, DEVIO_DATA_FLOAT, EnergyConsumed); }
	if (lastValidMsgData.ALC_ModuleTampered.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_ALC_ModuleTampered, DEVIO_DATA_BOOL, ALC_ModuleTampered); }
	if (lastValidMsgData.ALC_BackFlow.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_ALC_BackFlow, DEVIO_DATA_BOOL, ALC_BackFlow); }
	if (lastValidMsgData.ALC_FlowPersistence.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_ALC_FlowPersistence, DEVIO_DATA_BOOL, ALC_FlowPersistence); }
	if (lastValidMsgData.ALC_StopPersistence.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_ALC_StopPersistence, DEVIO_DATA_BOOL, ALC_StopPersistence); }
	if (lastValidMsgData.CFG1_AlarmMatrix.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_CFG1_AlarmMatrix, DEVIO_DATA_BOOL, CFG1_AlarmMatrix); }
	if (lastValidMsgData.BackFlowVolumeAlarm.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_BackFlowVolumeAlarme, DEVIO_DATA_INT, BackFlowVolumeAlarm); }
	if (lastValidMsgData.PersistenceFlowAlarm.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_PersistenceFlowAlarm, DEVIO_DATA_BYTE, PersistenceFlowAlarm); }

}

void DecoderHRLc_G3_Sigfox::DataDiscovery(DevIO::kit::DiscoveredBloc &bloc, DevIO::kit::DiscoveredHistorical &histo, DevIO::kit::DiscoveredBloc &blocDownlink, bool isFr,
	bool &isblocDownlink, std::string Model, bool isPayLoad, std::string deviceID, bool OneDevice, std::string coeff, std::set<byte> Slaves)
{
	// Default Message
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_KIND, DEVIO_DATA_BYTE, isFr ? "TypeMessage" : "MessageKind", "", Model, deviceID, "", "", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_FrameSequenceNumber, DEVIO_DATA_BYTE, isFr ? "NumeroSequenceTrame" : "NumeroSequenceTrame", "", Model, deviceID, "", "", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_AlarmSequenceNumber, DEVIO_DATA_BYTE, isFr ? "NumeroSequenceAlarme" : "AlarmSequenceNumber", "", Model, deviceID, "", "", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_MeterKey, DEVIO_DATA_BYTE, isFr ? "TypeCompteur" : "MeterKey", "", Model, deviceID, "", "", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_MAAL_Inprogress, DEVIO_DATA_BOOL, isFr ? "MAAL_EnCours" : "MAAL_Inprogress", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_MAAL_Metrology, DEVIO_DATA_BOOL, isFr ? "MAAL_Metrologie" : "MAAL_Metrology", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_MAAL_System, DEVIO_DATA_BOOL, isFr ? "MAAL_Systeme" : "MAAL_System", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_MAAL_Tamper, DEVIO_DATA_BOOL, isFr ? "MAAL_Alterer" : "MAAL_Tamper", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_MAAL_WaterQuality, DEVIO_DATA_BOOL, isFr ? "MAAL_QualiteEau" : "MAAL_WaterQuality", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_MAAL_FlowPersistence, DEVIO_DATA_BYTE, isFr ? "MAAL_PersistanceFlux" : "MAAL_FlowPersistence", "", Model, deviceID, "", "0=Nothing 1=Pastpersistence 2=Inprogress 3=Impacting", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_MAAL_StopsLeaks, DEVIO_DATA_BOOL, isFr ? "MAAL_ArretFuites" : "MAAL_StopsLeaks", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_MIAL_ModuleTampered, DEVIO_DATA_BOOL, isFr ? "MIAL_ModuleAltere" : "MIAL_ModuleTampered", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_MIAL_AcquisitionStageFailure, DEVIO_DATA_BOOL, isFr ? "MIAL_EchecEtapeAcquisition" : "MIAL_AcquisitionStageFailure", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_MIAL_BlockedMeter, DEVIO_DATA_BOOL, isFr ? "MIAL_CompteurBloque" : "MIAL_BlockedMeter", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_MIAL_OverflowSmallSize, DEVIO_DATA_BOOL, isFr ? "MIAL_DebordementPetitFormat" : "MIAL_OverflowSmallSize", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_MIAL_OverflowLargeSize, DEVIO_DATA_BOOL, isFr ? "MIAL_DebordementGrandFormat" : "MIAL_OverflowLargeSize", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_MIAL_Battery, DEVIO_DATA_BOOL, isFr ? "MIAL_Batterie" : "MIAL_Battery", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_MIAL_ClockUpdated, DEVIO_DATA_BOOL, isFr ? "MIAL_HorlogeMAJ" : "MIAL_ClockUpdated", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_MIAL_ModuleReconfigured, DEVIO_DATA_BOOL, isFr ? "MIAL_ModuleReconfigure" : "MIAL_ModuleReconfigured", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_MIAL_NoiseReception, DEVIO_DATA_BOOL, isFr ? "MIAL_ReceptionBruit" : "MIAL_NoiseReception", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_MIAL_LowTemperature, DEVIO_DATA_BOOL, isFr ? "MIAL_BasseTemperature" : "MIAL_LowTemperature", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_MIAL_ReversedMeter, DEVIO_DATA_BOOL, isFr ? "MIAL_CompteurInverse" : "MIAL_ReversedMeter", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_Index, DEVIO_DATA_UINT, isFr ? "IndiceCompteur" : "Index", "", Model, deviceID, "", "Pulse", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_PersistenceZeroFlowDay, DEVIO_DATA_BYTE, isFr ? "PersistanceZeroDebitJour" : "PersistenceZeroFlowDay", "", Model, deviceID, "", "", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_MinFlowDay, DEVIO_DATA_INT, isFr ? "DebitMinJour" : "MinFlowDay", "", Model, deviceID, "", "Pulse/h", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_MaxFlowDay, DEVIO_DATA_INT, isFr ? "DebitMaxJour" : "MaxFlowDay", "", Model, deviceID, "", "Pulse/h", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_MinFlowWeek, DEVIO_DATA_INT, isFr ? "DebitMinSemaine" : "MinFlowWeek", "", Model, deviceID, "", "Pulse/h", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_MaxFlowWeek, DEVIO_DATA_INT, isFr ? "DebitMaxSemaine" : "MaxFlowWeek", "", Model, deviceID, "", "Pulse/h", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_PersistenceFlowDay, DEVIO_DATA_BYTE, isFr ? "PersistanceDebitJour" : "PersistenceFlowDay", "", Model, deviceID, "", "", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_MaxFlowMonth, DEVIO_DATA_INT, isFr ? "DebitMaxMois" : "MaxFlowMonth", "", Model, deviceID, "", "Pulse/h", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_BackFlowAlternationWeek, DEVIO_DATA_INT, isFr ? "AlternaceRefluxSemaine" : "BackFlowAlternationWeek", "", Model, deviceID, "", "Pulse", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_BackFlowVolumeWeek, DEVIO_DATA_INT, isFr ? "VolumeRefluxSemaine" : "BackFlowVolumeWeek", "", Model, deviceID, "", "Pulse", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_DateTime, DEVIO_DATA_ULONG, isFr ? "DateHeure" : "DateTime", "", Model, deviceID, "", "Seconds since 1 01 1970", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_CFG_DS12C_Enable, DEVIO_DATA_BOOL, isFr ? "CFG_DS12C_Actif" : "CFG_DS12C_Enable", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_CFG_DS12S_Enable, DEVIO_DATA_BOOL, isFr ? "CFG_DS12S_Actif" : "CFG_DS12S_Enable", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_CFG_DS12C_Transmit, DEVIO_DATA_BOOL, isFr ? "CFG_DS12C_Transmission" : "CFG_DS12C_Transmit", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_CFG_DS12S_Transmit, DEVIO_DATA_BOOL, isFr ? "CFG_DS12S_Transmission" : "CFG_DS12S_Transmit", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_CFG_DS12C_Redondancy, DEVIO_DATA_BOOL, isFr ? "CFG_DS12C_Redondance" : "CFG_DS12C_Redondancy", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_CFG_DS12S_Redondancy, DEVIO_DATA_BOOL, isFr ? "CFG_DS12S_Redondance" : "CFG_DS12S_Redondancy", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_CFG_DS15_Backup, DEVIO_DATA_BOOL, isFr ? "CFG_DS15_Sauvegarde" : "CFG_DS15_Backup", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_CFG2_Duration, DEVIO_DATA_USHORT, isFr ? "CFG2_Duree" : "CFG2_Duration", "", Model, deviceID, "", "ms", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_CFG2_MobileTool, DEVIO_DATA_BOOL, isFr ? "CFG2_OutilMobile" : "CFG2_MobileTool", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_EnergyConsumed, DEVIO_DATA_FLOAT, isFr ? "EnergieConsommee" : "EnergyConsumed", "", Model, deviceID, "", "percent", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_ALC_ModuleTampered, DEVIO_DATA_BOOL, isFr ? "ALC_ModuleAltere" : "ALC_ModuleTampered", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_ALC_BackFlow, DEVIO_DATA_BOOL, isFr ? "ALC_Reflux" : "ALC_BackFlow", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_ALC_FlowPersistence, DEVIO_DATA_BOOL, isFr ? "ALC_PersistanceDebit" : "ALC_FlowPersistence", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_ALC_StopPersistence, DEVIO_DATA_BOOL, isFr ? "ALC_ArretPersistance" : "ALC_StopPersistence", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_CFG1_AlarmMatrix, DEVIO_DATA_BOOL, isFr ? "CFG1_MatriceAlarme" : "CFG1_AlarmMatrix", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_BackFlowVolumeAlarme, DEVIO_DATA_INT, isFr ? "VolumeRefluxAlarme" : "BackFlowVolumeAlarm", "", Model, deviceID, "", "Pulse", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_PersistenceFlowAlarm, DEVIO_DATA_BYTE, isFr ? "PersistanceDebitAlarm" : "PersistenceFlowAlarm", "", Model, deviceID, "", "", OneDevice);

}

}}