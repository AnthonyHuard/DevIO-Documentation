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

#include <math.h>
#include "DecoderHRLc_G3_LoRaWAN.h"
#include "DIEHL.h"
#include <DevIOKitValue.h>
#include <DevIoKitMemory.h>

#include <boost/assign.hpp>

namespace DevIO {
	namespace IoT {

const double EC2[256] = { 0, 0.0025, 0.0051, 0.005304, 0.00551616, 0.005736807,
			0.005966279, 0.00620493, 0.006453127, 0.006711252,0.006979702,
			0.00725889, 0.007549246, 0.007851216, 0.008165265, 0.008491875,
			0.00883155, 0.009184812, 0.009552204, 0.009934293, 0.010331665,
			0.010744931, 0.011174728, 0.011621717, 0.012086586, 0.01257005,
			0.013072852, 0.013595766, 0.014139596, 0.01470518, 0.015293387,
			0.015905123, 0.016541328, 0.017202981, 0.0178911, 0.018606744,
			0.019351014, 0.020125054, 0.020930056, 0.021767258, 0.022637949,
			0.023543467, 0.024485205, 0.025464614, 0.026483198, 0.027542526,
			0.028644227, 0.029789996, 0.030981596, 0.03222086, 0.033509694,
			0.034850082, 0.036244085, 0.037693849, 0.039201603, 0.040769667,
			0.042400454, 0.044096472, 0.04586033, 0.047694743, 0.049602533,
			0.051586635, 0.0536501, 0.055796104, 0.058027948, 0.060349066,
			0.062763029, 0.06527355, 0.067884492, 0.070599871, 0.073423866,
			0.076360821, 0.079415254, 0.082591864, 0.085895539, 0.08933136,
			0.092904614, 0.096620799, 0.100485631, 0.104505056, 0.108685259,
			0.113032669, 0.117553975, 0.122256134, 0.12714638, 0.132232235,
			0.137521525, 0.143022386, 0.148743281, 0.154693012, 0.160880732,
			0.167315962, 0.1740086, 0.180968944, 0.188207702, 0.19573601,
			0.203565451, 0.211708069, 0.220176391, 0.228983447, 0.238142785,
			0.247668496, 0.257575236, 0.267878246, 0.278593375, 0.28973711,
			0.301326595, 0.313379658, 0.325914845, 0.338951439, 0.352509496,
			0.366609876, 0.381274271, 0.396525242, 0.412386251, 0.428881701,
			0.446036969, 0.463878448, 0.482433586, 0.50173093, 0.521800167,
			0.542672173, 0.56437906, 0.586954223, 0.610432392, 0.634849687,
			0.660243675, 0.686653422, 0.714119559, 0.742684341, 0.772391715,
			0.803287383, 0.835418879, 0.868835634, 0.903589059, 0.939732621,
			0.977321926, 1.016414803, 1.057071395, 1.099354251, 1.143328421,
			1.189061558, 1.23662402, 1.286088981, 1.33753254, 1.391033842,
			1.446675196, 1.504542204, 1.564723892, 1.627312847, 1.692405361,
			1.760101576, 1.830505639, 1.903725864, 1.979874899, 2.059069895,
			2.14143269, 2.227089998, 2.316173598, 2.408820542, 2.505173363,
			2.605380298, 2.70959551, 2.81797933, 2.930698504, 3.047926444,
			3.169843501, 3.296637241, 3.428502731, 3.56564284, 3.708268554,
			3.856599296, 4.010863268, 4.171297798, 4.33814971, 4.511675699,
			4.692142727, 4.879828436, 5.075021573, 5.278022436, 5.489143334,
			5.708709067, 5.937057429, 6.174539727, 6.421521316, 6.678382168,
			6.945517455, 7.223338153, 7.512271679, 7.812762547, 8.125273048,
			8.45028397, 8.788295329, 9.139827142, 9.505420228, 9.885637038,
			10.28106252, 10.69230502, 11.11999722, 11.56479711, 12.027389,
			12.50848456, 13.00882394, 13.52917689, 14.07034397, 14.63315773,
			15.21848404, 15.8272234, 16.46031233, 17.11872483, 17.80347382,
			18.51561277, 19.25623728, 20.02648678, 20.82754625, 21.66064809,
			22.52707402, 23.42815698, 24.36528326, 25.33989459, 26.35349038,
			27.40762999, 28.50393519, 29.6440926, 30.8298563, 32.06305055,
			33.34557258, 34.67939548, 36.0665713, 37.50923415, 39.00960351,
			40.56998766, 42.19278716, 43.88049865, 45.63571859, 47.46114734,
			49.19587904, 100, -0.25, -0.75, -1.5,
			-2.5, -3.5, -4.5, -5.5, -7.5,
			-10.5, -13.5, -17.5, -22.5, -27.5,
			-32.5, -37.5, -42.5, -47.5,
			-100 };

#define COPY_FIELD(f) do { if( msgData.f.validAndNewerThan(f) ) { if( !f.valid()) usDataNumber += 1; f = msgData.f ; } } while(0)
void DecoderHRLc_G3_LoRaWAN::MessageData::operator=(const MessageData& msgData)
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
	COPY_FIELD(ConfigSequenceNumber);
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
	COPY_FIELD(MIAL_MaxAlarmNumber);
	COPY_FIELD(MIAL_BackFlow);
	COPY_FIELD(Index);
	if (msgData.HourlyConsumption.size())
	{
		for (std::map<time_t, int>::const_iterator it = msgData.HourlyConsumption.begin(); it != msgData.HourlyConsumption.end(); ++it)
		{
			HourlyConsumption[it->first] = it->second;
		}
	}
	COPY_FIELD(ForwardFlow_Last24Hours_Sum);
	COPY_FIELD(BackFlow_Last24Hours_Sum);

	COPY_FIELD(PersistenceZeroFlow);
	COPY_FIELD(MinFlowEvent);
	COPY_FIELD(MaxFlowEvent);
	COPY_FIELD(MinFlowPeriodic);
	COPY_FIELD(MaxFlowPeriodic);
	COPY_FIELD(PersistenceFlow);
	COPY_FIELD(MaxFlowMonth);
	COPY_FIELD(BackFlowAlternationPeriodic);
	COPY_FIELD(BackFlowAlternationEvent);
	COPY_FIELD(BackFlowVolumePeriodic);
	COPY_FIELD(DateTime);
	COPY_FIELD(EnergyConsumed);
	COPY_FIELD(ALC_ModuleTampered);
	COPY_FIELD(ALC_BackFlow);
	COPY_FIELD(ALC_FlowPersistence);
	COPY_FIELD(ALC_StopPersistence);
	COPY_FIELD(BackFlowVolumeEvent);
	COPY_FIELD(RepetitionCounterEvent);
	
	COPY_FIELD(CFG1_IndexOffsetConfigured);
	COPY_FIELD(CFG2_SummerWinterTimeEnabled);
	COPY_FIELD(CFG3_DS51_1x_DS51_OE_Enabled);
	COPY_FIELD(CFG3_DS51_5_Enabled);
	COPY_FIELD(CFG3_WD_DB_BackupActived);
	COPY_FIELD(CFG3_LoraWANActived);
	COPY_FIELD(CFG3_NetworkMethod);
	COPY_FIELD(CFG3_TypeOfNetwork);
	COPY_FIELD(CFG4_AutoAdaptativeDataRate);
	COPY_FIELD(CFG4_LostOfSessionManagment);
	COPY_FIELD(LRW_P);
	COPY_FIELD(LRW_DR);
	COPY_FIELD(LRW_TX);
	COPY_FIELD(LRW_RX);
	COPY_FIELD(LRW_CFG);
	COPY_FIELD(LRW_DC);
	COPY_FIELD(LRW_RP);
	COPY_FIELD(LRW_NET);
	COPY_FIELD(LRW_CH_Number);
	COPY_FIELD(LRW_CH_Channel1);
	COPY_FIELD(LRW_CH_Channel2);
	COPY_FIELD(LRW_CH_Channel3);
	COPY_FIELD(LRW_DN);
}
//////////////////////////////////////////////////////////////////////////////////////////////
DecoderHRLc_G3_LoRaWAN::DecoderHRLc_G3_LoRaWAN(IInterface *piInterface, std::string model, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName, const std::string& intf)
	: IDecoder(piInterface, model, historicalRequest, serverName, intf)
	, m_model(model)
{
}

void DecoderHRLc_G3_LoRaWAN::MessageData::setSnr(double aSNR, unsigned long aTime)
{
	this->SNR = makeParameter(aSNR, (long)aTime);
	this->usDataNumber++;
}

void DecoderHRLc_G3_LoRaWAN::MessageData::setRssi(double aRssiValue, unsigned long aTime)
{
	this->RSSI = makeParameter(aRssiValue, (long)aTime);
	this->usDataNumber++;
}

void DecoderHRLc_G3_LoRaWAN::MessageData::setLinkQuality(IDecoder::LinkQuality aLnkQuality, unsigned long aTime)
{
	this->LinkQuality = makeParameter(aLnkQuality, (long)aTime, DEVIO_DATA_BYTE);
	this->usDataNumber++;
}

void DecoderHRLc_G3_LoRaWAN::MessageData::setSeqNumber(unsigned int aSeqNumber, unsigned long aTime)
{
	this->SeqNumber = makeParameter((unsigned long)aSeqNumber, (long)aTime);
	this->usDataNumber++;
}

void DecoderHRLc_G3_LoRaWAN::MessageData::setSignalLevel(BYTE aSignalLevel, unsigned long aTime)
{
	this->SignalLevel = makeParameter(aSignalLevel, (long)aTime);
	this->usDataNumber++;
}

void DecoderHRLc_G3_LoRaWAN::MessageData::setFcnt(unsigned int aFcntValue, unsigned long aTime)
{
	this->fcnt = makeParameter(aFcntValue, (long)aTime);
	this->usDataNumber++;
}

void DecoderHRLc_G3_LoRaWAN::MessageData::setPort(unsigned int aPortValue, unsigned long aTime)
{
	this->port = makeParameter(aPortValue, (long)aTime);
	//this->usDataNumber++;
}
time_t DecoderHRLc_G3_LoRaWAN::toMidnightTime(time_t in)
{
	struct tm sTime = *localtime(&in);
	sTime.tm_hour = 0;
	sTime.tm_min = 0;
	sTime.tm_sec = 0;
	return mktime(&sTime);
}
time_t DecoderHRLc_G3_LoRaWAN::toResolvedHour(time_t in)
{
	struct tm sTime = *localtime(&in);
	sTime.tm_min = 0;
	sTime.tm_sec = 0;
	return mktime(&sTime);
}


double round(double value) {
	return floor(value + 0.5);
}

bool DecoderHRLc_G3_LoRaWAN::DecodeOneMessage(const std::string& type, const std::string& payload_cleartext, time_t& timestamp, CommonMsg& commonMsg)
{
	MessageData& msgData = static_cast<MessageData&>(commonMsg);
	if (type == "uplink" && payload_cleartext.length() > 0 && timestamp)
	{
		msgData.Timestamp = timestamp;
		msgData.HasTimestamp = true;
		ULONG MidnightTime = toMidnightTime(timestamp);
		ULONG ResolvedHour = toResolvedHour(timestamp);
		//Data
		std::vector<byte> data = HexStringToBytes(payload_cleartext);
		if (data.size() > 0)
		{
			byte Kind = (byte)data[0] & 0x0F;
			msgData.Kind = makeParameter(Kind, msgData.Timestamp);
			msgData.usDataNumber += 1;
		}
		if (msgData.Kind == DS51_A && data.size() >= 51)
		{
			msgData.FrameSequenceNumber = makeParameter((byte)(data[0] >> 4), msgData.Timestamp);
			msgData.usDataNumber += 1;

			DS51_MAAL MacroAlarm;
			MacroAlarm.ucByte = data[2];
			msgData.MAAL_Inprogress = makeParameter((MacroAlarm.u.Inprogress != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_Metrology = makeParameter((MacroAlarm.u.Metrology != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_System = makeParameter((MacroAlarm.u.System != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_Tamper = makeParameter((MacroAlarm.u.Tamper != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_WaterQuality = makeParameter((MacroAlarm.u.WaterQuality != 0) ? true : false, msgData.Timestamp);
			msgData.MAAL_FlowPersistence = makeParameter((byte)MacroAlarm.u.FlowPersistence, msgData.Timestamp);
			msgData.MAAL_StopsLeaks = makeParameter((MacroAlarm.u.StopsLeaks != 0) ? true : false, msgData.Timestamp);
			msgData.usDataNumber += 7;

			DS51_MIAL_5Bytes MicroAlarm;
			MicroAlarm.ucByte[0] = data[3];
			MicroAlarm.ucByte[1] = data[4];
			MicroAlarm.ucByte[2] = data[5];
			MicroAlarm.ucByte[3] = data[6];
			MicroAlarm.ucByte[4] = data[7];
			msgData.MIAL_BlockedMeter = makeParameter((MicroAlarm.u.BlockedMeter != 0) ? true : false, msgData.Timestamp);
			msgData.MIAL_OverflowSmallSize = makeParameter((MicroAlarm.u.OverflowSmallSize != 0) ? true : false, msgData.Timestamp);
			msgData.MIAL_OverflowLargeSize = makeParameter((MicroAlarm.u.OverflowLargeSize != 0) ? true : false, msgData.Timestamp);
			msgData.MIAL_Battery = makeParameter((MicroAlarm.u.Battery != 0) ? true : false, msgData.Timestamp);
			msgData.MIAL_ClockUpdated = makeParameter((MicroAlarm.u.ClockUpdated != 0) ? true : false, msgData.Timestamp);
			msgData.MIAL_ModuleReconfigured = makeParameter((MicroAlarm.u.ModuleReconfigured != 0) ? true : false, msgData.Timestamp);
			msgData.MIAL_NoiseReception = makeParameter((MicroAlarm.u.NoiseReception != 0) ? true : false, msgData.Timestamp);
			msgData.MIAL_LowTemperature = makeParameter((MicroAlarm.u.LowTemperature != 0) ? true : false, msgData.Timestamp);
			msgData.MIAL_MaxAlarmNumber = makeParameter((MicroAlarm.u.MaxAlarmCycleAuthorized != 0) ? true : false, msgData.Timestamp);
			msgData.MIAL_ReversedMeter = makeParameter((MicroAlarm.u.ReversedMeter != 0) ? true : false, msgData.Timestamp);
			msgData.MIAL_ModuleTampered = makeParameter((MicroAlarm.u.ModuleTampered != 0) ? true : false, msgData.Timestamp);
			msgData.MIAL_AcquisitionStageFailure = makeParameter((MicroAlarm.u.AcquisitionStageFailure != 0) ? true : false, msgData.Timestamp);
			msgData.MIAL_BackFlow = makeParameter((MicroAlarm.u.BackFlow != 0) ? true : false, msgData.Timestamp);
			msgData.usDataNumber += 13;

			unsigned int uiIndex = (data[11] * 0x1000000U) + (data[10] * 0x10000U) + (data[9] * 0x100U) + data[8];
			msgData.Index = makeParameter(uiIndex, MidnightTime);
			msgData.usDataNumber += 1;

			unsigned int ForwardFlow_Last24Hours_Sum = data[12] + 256 * data[13] + 256 * 256 * (data[14] & 0x0F); 	// Fowardflow 
			msgData.ForwardFlow_Last24Hours_Sum = makeParameter(ForwardFlow_Last24Hours_Sum, msgData.Timestamp);
			msgData.usDataNumber += 1;

			unsigned int BackFlow_Last24Hours_Sum = data[15] + 256 * data[16] + 256 * 256 * (data[14] >> 4); 	// Backflow 
			msgData.BackFlow_Last24Hours_Sum = makeParameter(BackFlow_Last24Hours_Sum, msgData.Timestamp);
			msgData.usDataNumber += 1;

			//Consommation Consommation  journalière
			// Decode the hourly consumption in percentage (First element = h-24) and compute the hourly consumption in pulses
			double ConsumptionPercentage[24];
			int ConsumptionPulses[24];
			unsigned short TmpNumberOfPositiveValues = 0;
			unsigned short TmpNumberOfNegativeValues = 0;
			short TmpPositionOfMaxPositiveValues = -1;
		    short TmpPositionOfMaxNegativeValues = -1;
			double TmpValueOfMaxPositiveValuesInPercentage = 0;
			double TmpValueOfMaxNegativeValuesInPercentage = 0;
			// 1st loop in the array to get min value, max value, positions in the array of min & max values. 
			for (unsigned short i = 0; i<24; i++)
			{
				ConsumptionPercentage[i] = EC2[data[i + 17]];
				if (ConsumptionPercentage[i] == 0)
					ConsumptionPulses[i] = 0;
				if (ConsumptionPercentage[i] > 0) // Only if positive values 
				{
					ConsumptionPulses[i] = (int) round(ConsumptionPercentage[i] * msgData.ForwardFlow_Last24Hours_Sum / 100); // Compute the pulses 
					TmpNumberOfPositiveValues++; // count the number of positive % values
					if (ConsumptionPercentage[i] > TmpValueOfMaxPositiveValuesInPercentage) 
					{
						TmpValueOfMaxPositiveValuesInPercentage = ConsumptionPercentage[i]; // store the  maximum value
						TmpPositionOfMaxPositiveValues = i; // store the position in the array of the maximum value
					}
				} 
				if (ConsumptionPercentage[i] < 0)
				{
					ConsumptionPulses[i] = (int) round(ConsumptionPercentage[i] * msgData.BackFlow_Last24Hours_Sum / 100); // Compute the pulses 
					TmpNumberOfNegativeValues++; // count the number of negative % values 
					if (ConsumptionPercentage[i] < TmpValueOfMaxNegativeValuesInPercentage) {
						TmpValueOfMaxNegativeValuesInPercentage = ConsumptionPercentage[i]; // store the minimum value
						TmpPositionOfMaxNegativeValues = i;// store the position in the array of the minimum value 
					}
				}
			}
			// 2nd loop in the array to compute each maximum values 
			double TmpSumOfPositiveValuesInPercentage = 0;
			double TmpSumOfNegativeValuesInPercentage = 0;
			int TmpSumOfPositiveValuesInPulses = 0;
			int TmpSumOfNegativeValuesInPulses = 0;
			for (unsigned short i = 0; i<24; i++)
			{
				if (ConsumptionPercentage[i] > 0) // Only if positive values 
				{
					if ((TmpPositionOfMaxPositiveValues > -1) && (TmpPositionOfMaxPositiveValues != i))

					{
						TmpSumOfPositiveValuesInPercentage = TmpSumOfPositiveValuesInPercentage +
							ConsumptionPercentage[i];
						TmpSumOfPositiveValuesInPulses = TmpSumOfPositiveValuesInPulses +
							ConsumptionPulses[i];
					}
				}
				if (ConsumptionPercentage[i] < 0) // Only if negative values 
				{
					if ((TmpPositionOfMaxNegativeValues > -1) && (TmpPositionOfMaxNegativeValues != i))

					{
						TmpSumOfNegativeValuesInPercentage = TmpSumOfNegativeValuesInPercentage +
							ConsumptionPercentage[i];
						TmpSumOfNegativeValuesInPulses = TmpSumOfNegativeValuesInPulses +
							ConsumptionPulses[i];
					}
				}
			}
			if (TmpPositionOfMaxPositiveValues > -1) 
				ConsumptionPercentage[TmpPositionOfMaxPositiveValues] = 100 - TmpSumOfPositiveValuesInPercentage; // Update Maximum Value by the re-computed one
			if (TmpPositionOfMaxNegativeValues > -1)
				ConsumptionPercentage[TmpPositionOfMaxNegativeValues] = -100 - TmpSumOfNegativeValuesInPercentage; // Update Minimum Value by the re-computed one
			if (TmpPositionOfMaxPositiveValues > -1)
				ConsumptionPulses[TmpPositionOfMaxPositiveValues] = msgData.ForwardFlow_Last24Hours_Sum - TmpSumOfPositiveValuesInPulses; // Update Maximum Value by the re- computed one
			if (TmpPositionOfMaxNegativeValues > -1)
				ConsumptionPulses[TmpPositionOfMaxNegativeValues] = -((int)msgData.BackFlow_Last24Hours_Sum) - TmpSumOfNegativeValuesInPulses;

			for (unsigned short i = 0; i < 24; i++)
			{
				msgData.HourlyConsumption[ResolvedHour - (((24)-(i+1))*3600)] = ConsumptionPulses[i];
			}

			msgData.MinFlowPeriodic = makeParameter(NonlinearScaleEC1(data[41]), msgData.Timestamp);
			msgData.usDataNumber += 1;

			msgData.MaxFlowPeriodic = makeParameter(NonlinearScaleEC1(data[42]), msgData.Timestamp);
			msgData.usDataNumber += 1;

			msgData.BackFlowAlternationPeriodic = makeParameter(NonlinearScaleEC1(data[43]), msgData.Timestamp);
			msgData.usDataNumber += 1;

			msgData.BackFlowVolumePeriodic = makeParameter(NonlinearScaleEC1(data[44]), msgData.Timestamp);
			msgData.usDataNumber += 1;

			msgData.PersistenceZeroFlow = makeParameter((byte)(data[45] & 0x0F), msgData.Timestamp);
			msgData.usDataNumber += 1;

			msgData.PersistenceFlow = makeParameter((byte)(data[46] >> 4), msgData.Timestamp);
			msgData.usDataNumber += 1;

			msgData.MeterKey = makeParameter((byte)(data[49] & 0x0F), msgData.Timestamp);
			msgData.usDataNumber += 1;
		}
		else if(msgData.Kind == DS51_Event && data.size() >= 51)
		{
			/*T0, time of apparition of the event.The 4 frames that describe the cycle are sent as follow :
				•	Initial transmission of the frame : t0
				•	First repetition : t0 + 5 minutes
				•	Second repetition : t0 + 15 minutes
				•	Third repetition : t0 + 6 hours*/

			msgData.DateTime = makeParameter((unsigned long)GetG3time(data[32], data[33], data[34], data[35]), msgData.Timestamp); //T0 de l'evenement 
			msgData.usDataNumber += 1;

			msgData.AlarmSequenceNumber = makeParameter((byte)(data[0] >> 4), msgData.Timestamp);
			msgData.usDataNumber += 1;

			msgData.ALC_ModuleTampered = makeParameter( (((data[2] >> 2) & 0x01) != 0) ? true : false, msgData.DateTime);
			msgData.usDataNumber += 1;

			msgData.ALC_BackFlow = makeParameter((((data[2] >> 3) & 0x01) != 0) ? true : false, msgData.DateTime);
			msgData.usDataNumber += 1;

			msgData.ALC_FlowPersistence = makeParameter((((data[2] >> 4) & 0x01) != 0) ? true : false, msgData.DateTime);
			msgData.usDataNumber += 1;

			msgData.ALC_StopPersistence = makeParameter((((data[2] >> 5) & 0x01) != 0) ? true : false, msgData.DateTime);
			msgData.usDataNumber += 1;

			DS51_MIAL_5Bytes MicroAlarm;
			MicroAlarm.ucByte[0] = data[3];
			MicroAlarm.ucByte[1] = data[4];
			MicroAlarm.ucByte[2] = data[5];
			MicroAlarm.ucByte[3] = data[6];
			MicroAlarm.ucByte[4] = data[7];
			msgData.MIAL_BlockedMeter = makeParameter((MicroAlarm.u.BlockedMeter != 0) ? true : false, msgData.DateTime);
			msgData.MIAL_OverflowSmallSize = makeParameter((MicroAlarm.u.OverflowSmallSize != 0) ? true : false, msgData.DateTime);
			msgData.MIAL_OverflowLargeSize = makeParameter((MicroAlarm.u.OverflowLargeSize != 0) ? true : false, msgData.DateTime);
			msgData.MIAL_Battery = makeParameter((MicroAlarm.u.Battery != 0) ? true : false, msgData.DateTime);
			msgData.MIAL_ClockUpdated = makeParameter((MicroAlarm.u.ClockUpdated != 0) ? true : false, msgData.DateTime);
			msgData.MIAL_ModuleReconfigured = makeParameter((MicroAlarm.u.ModuleReconfigured != 0) ? true : false, msgData.DateTime);
			msgData.MIAL_NoiseReception = makeParameter((MicroAlarm.u.NoiseReception != 0) ? true : false, msgData.DateTime);
			msgData.MIAL_LowTemperature = makeParameter((MicroAlarm.u.LowTemperature != 0) ? true : false, msgData.DateTime);
			msgData.MIAL_MaxAlarmNumber = makeParameter((MicroAlarm.u.MaxAlarmCycleAuthorized != 0) ? true : false, msgData.DateTime);
			msgData.MIAL_ReversedMeter = makeParameter((MicroAlarm.u.ReversedMeter != 0) ? true : false, msgData.DateTime);
			msgData.MIAL_ModuleTampered = makeParameter((MicroAlarm.u.ModuleTampered != 0) ? true : false, msgData.DateTime);
			msgData.MIAL_AcquisitionStageFailure = makeParameter((MicroAlarm.u.AcquisitionStageFailure != 0) ? true : false, msgData.DateTime);
			msgData.MIAL_BackFlow = makeParameter((MicroAlarm.u.BackFlow != 0) ? true : false, msgData.DateTime);
			msgData.usDataNumber += 13;

			msgData.MinFlowEvent = makeParameter(NonlinearScaleEC1(data[8]), msgData.Timestamp);
			msgData.usDataNumber += 1;

			msgData.MaxFlowEvent = makeParameter(NonlinearScaleEC1(data[10]), msgData.Timestamp);
			msgData.usDataNumber += 1;

			msgData.BackFlowAlternationEvent = makeParameter(NonlinearScaleEC1(data[12]), msgData.Timestamp);
			msgData.usDataNumber += 1;

			msgData.BackFlowVolumeEvent = makeParameter(NonlinearScaleEC1(data[13]), msgData.Timestamp);
			msgData.usDataNumber += 1;

			msgData.PersistenceZeroFlow = makeParameter((byte)(data[19] & 0x0F), msgData.Timestamp);
			msgData.usDataNumber += 1;

			msgData.PersistenceFlow = makeParameter((byte)(data[20] >> 4), msgData.Timestamp);
			msgData.usDataNumber += 1;

			msgData.RepetitionCounterEvent = makeParameter((byte)(data[31] & 0x03), msgData.Timestamp);
			msgData.usDataNumber += 1;

			msgData.MeterKey = makeParameter((byte)(data[44] & 0x0F), msgData.Timestamp);
			msgData.usDataNumber += 1;
		}
		else if (msgData.Kind == DS51_2 && data.size() >= 51)
		{
			msgData.ConfigSequenceNumber = makeParameter((byte)(data[0] >> 4), msgData.Timestamp);
			msgData.usDataNumber += 1;

			msgData.MeterKey = makeParameter((byte)(data[2] >> 4), msgData.Timestamp);
			msgData.usDataNumber += 1;

			msgData.CFG1_IndexOffsetConfigured = makeParameter((((data[2] >> 1) & 0x01) != 0) ? true : false, msgData.Timestamp);
			msgData.usDataNumber += 1;

			msgData.CFG2_SummerWinterTimeEnabled = makeParameter(((data[3] & 0x01) != 0) ? true : false, msgData.Timestamp);
			msgData.usDataNumber += 1;

			msgData.CFG3_DS51_1x_DS51_OE_Enabled = makeParameter(((data[4] & 0x01) != 0) ? true : false, msgData.Timestamp);
			msgData.usDataNumber += 1;

			msgData.CFG3_DS51_5_Enabled = makeParameter((((data[4] >> 1) & 0x01) != 0) ? true : false, msgData.Timestamp);
			msgData.usDataNumber += 1;

			msgData.CFG3_WD_DB_BackupActived = makeParameter((((data[4] >> 3) & 0x01) != 0) ? true : false, msgData.Timestamp);
			msgData.usDataNumber += 1;

			msgData.CFG3_LoraWANActived = makeParameter((((data[4] >> 4) & 0x01) != 0) ? true : false, msgData.Timestamp);
			msgData.usDataNumber += 1;

			msgData.CFG3_NetworkMethod = makeParameter((((data[4] >> 5) & 0x01) != 0) ? true : false, msgData.Timestamp);
			msgData.usDataNumber += 1;

			msgData.CFG3_TypeOfNetwork = makeParameter( (byte) ((data[4] & 0xC0) >> 6), msgData.Timestamp);
			msgData.usDataNumber += 1;

			msgData.CFG4_AutoAdaptativeDataRate = makeParameter(((data[5] & 0x01) != 0) ? true : false, msgData.Timestamp);
			msgData.usDataNumber += 1;
			
			msgData.CFG4_LostOfSessionManagment = makeParameter((((data[5] >> 1) & 0x01) != 0) ? true : false, msgData.Timestamp);
			msgData.usDataNumber += 1;

			msgData.EnergyConsumed = makeParameter( (float)( data[14] * 0.4), msgData.Timestamp);
			msgData.usDataNumber += 1;

			msgData.MaxFlowMonth = makeParameter(NonlinearScaleEC1(data[32]), msgData.Timestamp);
			msgData.usDataNumber += 1;

			msgData.LRW_P = makeParameter((byte)((data[36] & 0xF0) >> 4), msgData.Timestamp);
			msgData.usDataNumber += 1;

			msgData.LRW_DR = makeParameter((byte)(data[36] & 0x0F), msgData.Timestamp);
			msgData.usDataNumber += 1;

			unsigned int CounterOfTransmittedFrames = data[37] * 16 + (data[38] >> 4);
			msgData.LRW_TX = makeParameter(CounterOfTransmittedFrames, msgData.Timestamp);
			msgData.usDataNumber += 1;

			unsigned int CounterOfReceivedFrames = NonlinearScaleEC1((byte) (data[38] & 0x0F) * 16 + (data[39] >> 4) );
			msgData.LRW_RX = makeParameter(CounterOfReceivedFrames, msgData.Timestamp);
			msgData.usDataNumber += 1;

			msgData.LRW_CFG = makeParameter((byte)(data[39] & 0x0F), msgData.Timestamp);
			msgData.usDataNumber += 1;

			msgData.LRW_DC = makeParameter((byte)(data[40] >> 4), msgData.Timestamp);
			msgData.usDataNumber += 1;

			msgData.LRW_RP = makeParameter((byte)(data[40] & 0x0F), msgData.Timestamp);
			msgData.usDataNumber += 1;

			float PercentageOfNonApplicativeFrameSent = (0.4*  data[41] * CounterOfTransmittedFrames) / 100;
			msgData.LRW_NET = makeParameter(PercentageOfNonApplicativeFrameSent, msgData.Timestamp);
			msgData.usDataNumber += 1;

			msgData.LRW_CH_Number = makeParameter((byte)(data[42] >> 3), msgData.Timestamp);
			msgData.usDataNumber += 1;

			msgData.LRW_CH_Channel1 = makeParameter(((data[42] & 0x01) != 0) ? true : false, msgData.Timestamp);
			msgData.usDataNumber += 1;

			msgData.LRW_CH_Channel2 = makeParameter(((data[42] & 0x02) != 0) ? true : false, msgData.Timestamp);
			msgData.usDataNumber += 1;

			msgData.LRW_CH_Channel3 = makeParameter(((data[42] & 0x04) != 0) ? true : false, msgData.Timestamp);
			msgData.usDataNumber += 1;

			unsigned short TotalTimeSpentWithRadioReceiver = (data[44] & 0x3F) * 256 + data[43];
			msgData.LRW_DN = makeParameter(TotalTimeSpentWithRadioReceiver, msgData.Timestamp);
			msgData.usDataNumber += 1;

		}
		
	}
		
	return true;
}
int DecoderHRLc_G3_LoRaWAN::NonlinearScaleEC1(byte first)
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
time_t DecoderHRLc_G3_LoRaWAN::GetG3time(byte first, byte second, byte third, byte fourth)
{
	struct tm sTime;
	sTime.tm_year = 2012-1900;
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


bool DecoderHRLc_G3_LoRaWAN::DecodeMessage(const json_spirit::mArray& dataArray)
{
	for (unsigned short i = dataArray.size(); i-- > 0; )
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

void DecoderHRLc_G3_LoRaWAN::setRecord(MessageData& msgData)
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
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_ConfigSequenceNumber) && msgData.ConfigSequenceNumber.valid())
			{
				sRecord.usState = devioValue << msgData.ConfigSequenceNumber;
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
				sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MAAL_Metrology) && msgData.MAAL_Metrology.valid())
			{
				sRecord.usState = devioValue << msgData.MAAL_Metrology;
				sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MAAL_System) && msgData.MAAL_System.valid())
			{
				sRecord.usState = devioValue << msgData.MAAL_System;
				sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MAAL_Tamper) && msgData.MAAL_Tamper.valid())
			{
				sRecord.usState = devioValue << msgData.MAAL_Tamper;
				sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MAAL_WaterQuality) && msgData.MAAL_WaterQuality.valid())
			{
				sRecord.usState = devioValue << msgData.MAAL_WaterQuality;
				sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MAAL_FlowPersistence) && msgData.MAAL_FlowPersistence.valid())
			{
				sRecord.usState = devioValue << msgData.MAAL_FlowPersistence;
				sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MAAL_StopsLeaks) && msgData.MAAL_StopsLeaks.valid())
			{
				sRecord.usState = devioValue << msgData.MAAL_StopsLeaks;
				sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MIAL_ModuleTampered) && msgData.MIAL_ModuleTampered.valid())
			{
				sRecord.usState = devioValue << msgData.MIAL_ModuleTampered;
				sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MIAL_AcquisitionStageFailure) && msgData.MIAL_AcquisitionStageFailure.valid())
			{
				sRecord.usState = devioValue << msgData.MIAL_AcquisitionStageFailure;
				sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MIAL_BlockedMeter) && msgData.MIAL_BlockedMeter.valid())
			{
				sRecord.usState = devioValue << msgData.MIAL_BlockedMeter;
				sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MIAL_OverflowSmallSize) && msgData.MIAL_OverflowSmallSize.valid())
			{
				sRecord.usState = devioValue << msgData.MIAL_OverflowSmallSize;
				sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MIAL_OverflowLargeSize) && msgData.MIAL_OverflowLargeSize.valid())
			{
				sRecord.usState = devioValue << msgData.MIAL_OverflowLargeSize;
				sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MIAL_Battery) && msgData.MIAL_Battery.valid())
			{
				sRecord.usState = devioValue << msgData.MIAL_Battery;
				sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MIAL_ClockUpdated) && msgData.MIAL_ClockUpdated.valid())
			{
				sRecord.usState = devioValue << msgData.MIAL_ClockUpdated;
				sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MIAL_ModuleReconfigured) && msgData.MIAL_ModuleReconfigured.valid())
			{
				sRecord.usState = devioValue << msgData.MIAL_ModuleReconfigured;
				sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MIAL_NoiseReception) && msgData.MIAL_NoiseReception.valid())
			{
				sRecord.usState = devioValue << msgData.MIAL_NoiseReception;
				sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MIAL_LowTemperature) && msgData.MIAL_LowTemperature.valid())
			{
				sRecord.usState = devioValue << msgData.MIAL_LowTemperature;
				sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MIAL_ReversedMeter) && msgData.MIAL_ReversedMeter.valid())
			{
				sRecord.usState = devioValue << msgData.MIAL_ReversedMeter;
				sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MIAL_MaxAlarmNumber) && msgData.MIAL_MaxAlarmNumber.valid())
			{
				sRecord.usState = devioValue << msgData.MIAL_MaxAlarmNumber;
				sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MIAL_BackFlow) && msgData.MIAL_BackFlow.valid())
			{
				sRecord.usState = devioValue << msgData.MIAL_BackFlow;
				sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_Index) && msgData.Index.valid())
			{
				sRecord.usState = devioValue << msgData.Index;
				sRecord.sTime.ulTimeT = (ULONG)msgData.Index.timestamp();
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_ForwardFlow_Last24Hours_Sum) && msgData.ForwardFlow_Last24Hours_Sum.valid())
			{
				sRecord.usState = devioValue << msgData.ForwardFlow_Last24Hours_Sum;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_BackFlow_Last24Hours_Sum) && msgData.BackFlow_Last24Hours_Sum.valid())
			{
				sRecord.usState = devioValue << msgData.BackFlow_Last24Hours_Sum;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_HourlyConsumption) )
			{
				if (msgData.HourlyConsumption.size())
				{
					for (std::map<time_t, int>::iterator it = msgData.HourlyConsumption.begin(); it != msgData.HourlyConsumption.end(); ++it)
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
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_PersistenceZeroFlow) && msgData.PersistenceZeroFlow.valid())
			{
				sRecord.usState = devioValue << msgData.PersistenceZeroFlow;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MinFlowEvent) && msgData.MinFlowEvent.valid())
			{
				sRecord.usState = devioValue << msgData.MinFlowEvent;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MaxFlowEvent) && msgData.MaxFlowEvent.valid())
			{
				sRecord.usState = devioValue << msgData.MaxFlowEvent;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MinFlowPeriodic) && msgData.MinFlowPeriodic.valid())
			{
				sRecord.usState = devioValue << msgData.MinFlowPeriodic;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MaxFlowPeriodic) && msgData.MaxFlowPeriodic.valid())
			{
				sRecord.usState = devioValue << msgData.MaxFlowPeriodic;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_PersistenceFlow) && msgData.PersistenceFlow.valid())
			{
				sRecord.usState = devioValue << msgData.PersistenceFlow;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_MaxFlowMonth) && msgData.MaxFlowMonth.valid())
			{
				sRecord.usState = devioValue << msgData.MaxFlowMonth;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_BackFlowAlternationPeriodic) && msgData.BackFlowAlternationPeriodic.valid())
			{
				sRecord.usState = devioValue << msgData.BackFlowAlternationPeriodic;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_BackFlowAlternationEvent) && msgData.BackFlowAlternationEvent.valid())
			{
				sRecord.usState = devioValue << msgData.BackFlowAlternationEvent;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_BackFlowVolumePeriodic) && msgData.BackFlowVolumePeriodic.valid())
			{
				sRecord.usState = devioValue << msgData.BackFlowVolumePeriodic;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_DateTime) && msgData.DateTime.valid())
			{
				sRecord.usState = devioValue << msgData.DateTime;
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
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_BackFlowVolumeEvent) && msgData.BackFlowVolumeEvent.valid())
			{
				sRecord.usState = devioValue << msgData.BackFlowVolumeEvent;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_RepetitionCounterEvent) && msgData.RepetitionCounterEvent.valid())
			{
				sRecord.usState = devioValue << msgData.RepetitionCounterEvent;
			}
			
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_CFG1_IndexOffsetConfigured) && msgData.CFG1_IndexOffsetConfigured.valid())
			{
				sRecord.usState = devioValue << msgData.CFG1_IndexOffsetConfigured;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_CFG2_SummerWinterTimeEnabled) && msgData.CFG2_SummerWinterTimeEnabled.valid())
			{
				sRecord.usState = devioValue << msgData.CFG2_SummerWinterTimeEnabled;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_CFG3_DS51_1x_DS51_OE_Enabled) && msgData.CFG3_DS51_1x_DS51_OE_Enabled.valid())
			{
				sRecord.usState = devioValue << msgData.CFG3_DS51_1x_DS51_OE_Enabled;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_CFG3_DS51_5_Enabled) && msgData.CFG3_DS51_5_Enabled.valid())
			{
				sRecord.usState = devioValue << msgData.CFG3_DS51_5_Enabled;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_CFG3_WD_DB_BackupActived) && msgData.CFG3_WD_DB_BackupActived.valid())
			{
				sRecord.usState = devioValue << msgData.CFG3_WD_DB_BackupActived;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_CFG3_LoraWANActived) && msgData.CFG3_LoraWANActived.valid())
			{
				sRecord.usState = devioValue << msgData.CFG3_LoraWANActived;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_CFG3_NetworkMethod) && msgData.CFG3_NetworkMethod.valid())
			{
				sRecord.usState = devioValue << msgData.CFG3_NetworkMethod;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_CFG3_TypeOfNetwork) && msgData.CFG3_TypeOfNetwork.valid())
			{
				sRecord.usState = devioValue << msgData.CFG3_TypeOfNetwork;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_CFG4_AutoAdaptativeDataRate) && msgData.CFG4_AutoAdaptativeDataRate.valid())
			{
				sRecord.usState = devioValue << msgData.CFG4_AutoAdaptativeDataRate;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_CFG4_LostOfSessionManagment) && msgData.CFG4_LostOfSessionManagment.valid())
			{
				sRecord.usState = devioValue << msgData.CFG4_LostOfSessionManagment;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_LRW_P) && msgData.LRW_P.valid())
			{
				sRecord.usState = devioValue << msgData.LRW_P;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_LRW_DR) && msgData.LRW_DR.valid())
			{
				sRecord.usState = devioValue << msgData.LRW_DR;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_LRW_TX) && msgData.LRW_TX.valid())
			{
				sRecord.usState = devioValue << msgData.LRW_TX;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_LRW_RX) && msgData.LRW_RX.valid())
			{
				sRecord.usState = devioValue << msgData.LRW_RX;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_LRW_CFG) && msgData.LRW_CFG.valid())
			{
				sRecord.usState = devioValue << msgData.LRW_CFG;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_LRW_DC) && msgData.LRW_DC.valid())
			{
				sRecord.usState = devioValue << msgData.LRW_DC;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_LRW_RP) && msgData.LRW_RP.valid())
			{
				sRecord.usState = devioValue << msgData.LRW_RP;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_LRW_NET) && msgData.LRW_NET.valid())
			{
				sRecord.usState = devioValue << msgData.LRW_NET;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_LRW_CH_Number) && msgData.LRW_CH_Number.valid())
			{
				sRecord.usState = devioValue << msgData.LRW_CH_Number;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_LRW_CH_Channel1) && msgData.LRW_CH_Channel1.valid())
			{
				sRecord.usState = devioValue << msgData.LRW_CH_Channel1;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_LRW_CH_Channel2) && msgData.LRW_CH_Channel2.valid())
			{
				sRecord.usState = devioValue << msgData.LRW_CH_Channel2;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_LRW_CH_Channel3) && msgData.LRW_CH_Channel3.valid())
			{
				sRecord.usState = devioValue << msgData.LRW_CH_Channel3;
			}
			else if (boost::iequals(dataAddress, ADD_HRLC_G3_LRW_DN) && msgData.LRW_DN.valid())
			{
				sRecord.usState = devioValue << msgData.LRW_DN;
			}

			if (sRecord.usState == DEVIO_OK)
			{
				sRecord.sValue = devioValue.value();
				DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
			}
		}
	}
}

void DecoderHRLc_G3_LoRaWAN::unsolicitedSend(MessageData& msgData, bool realunsoll)
{
	ULONG ulStrLen = 0;
	unsigned short usDataNumber = msgData.usDataNumber;
	if (msgData.HourlyConsumption.size())
		usDataNumber += 1;
	ULONG usLen = sizeof(DEVIO_SRV_READ) + (usDataNumber - 1) * sizeof(DEVIO_SRV_OBJECT) + ulStrLen;
	DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead((PDEVIO_SRV_READ)DevIOMemAlloc(usLen));
	memset(pSrvRead.get(), 0, usLen);

	PCHAR pvData = ((PCHAR)pSrvRead.get()) + sizeof(DEVIO_SRV_READ) + (usDataNumber - 1) * sizeof(DEVIO_SRV_OBJECT);

	pSrvRead->sHeader.usAcces = DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment = DEVIO_OK;
	pSrvRead->hEquipmentHandle = DEVIO_NO_HANDLE;
	pSrvRead->hBlocHandle = DEVIO_NO_HANDLE;
	pSrvRead->sHeader.sPassport.ulNumBloc = DEVIO_UNSIGNIFIANT;
	pSrvRead->usBlocTypeIO = DEVIO_INPUT;
	pSrvRead->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;

	pSrvRead->usNumberOfData = usDataNumber;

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

		for (int usCmp = 0; usCmp < usDataNumber; usCmp++)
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
			if (msgData.ConfigSequenceNumber.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.ConfigSequenceNumber;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.ConfigSequenceNumber.timestamp();
				aucAddress += ADD_HRLC_G3_ConfigSequenceNumber;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.ConfigSequenceNumber.reset();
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
			if (msgData.MIAL_MaxAlarmNumber.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.MIAL_MaxAlarmNumber;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.MIAL_MaxAlarmNumber.timestamp();
				aucAddress += ADD_HRLC_G3_MIAL_MaxAlarmNumber;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.MIAL_MaxAlarmNumber.reset();
				continue;
			}
			if (msgData.MIAL_BackFlow.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.MIAL_BackFlow;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.MIAL_BackFlow.timestamp();
				aucAddress += ADD_HRLC_G3_MIAL_BackFlow;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.MIAL_BackFlow.reset();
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
			if (msgData.ForwardFlow_Last24Hours_Sum.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_UINT;
				pSrvRead->sObject[usCmp].sValue.ui = msgData.ForwardFlow_Last24Hours_Sum;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.ForwardFlow_Last24Hours_Sum.timestamp();
				aucAddress += ADD_HRLC_G3_ForwardFlow_Last24Hours_Sum;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.ForwardFlow_Last24Hours_Sum.reset();
				continue;
			}
			if (msgData.BackFlow_Last24Hours_Sum.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_UINT;
				pSrvRead->sObject[usCmp].sValue.ui = msgData.BackFlow_Last24Hours_Sum;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.BackFlow_Last24Hours_Sum.timestamp();
				aucAddress += ADD_HRLC_G3_BackFlow_Last24Hours_Sum;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.BackFlow_Last24Hours_Sum.reset();
				continue;
			}
			if (msgData.HourlyConsumption.size())
			{
				std::map<time_t, int>::reverse_iterator it = msgData.HourlyConsumption.rbegin();
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_INT;
				pSrvRead->sObject[usCmp].sValue.i = it->second;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = it->first;
				aucAddress += ADD_HRLC_G3_HourlyConsumption;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.HourlyConsumption.clear();
				continue;
			}
			if (msgData.PersistenceZeroFlow.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.PersistenceZeroFlow;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.PersistenceZeroFlow.timestamp();
				aucAddress += ADD_HRLC_G3_PersistenceZeroFlow;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.PersistenceZeroFlow.reset();
				continue;
			}
			if (msgData.MinFlowEvent.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_INT;
				pSrvRead->sObject[usCmp].sValue.i = msgData.MinFlowEvent;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.MinFlowEvent.timestamp();
				aucAddress += ADD_HRLC_G3_MinFlowEvent;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.MinFlowEvent.reset();
				continue;
			}
			if (msgData.MaxFlowEvent.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_INT;
				pSrvRead->sObject[usCmp].sValue.i = msgData.MaxFlowEvent;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.MaxFlowEvent.timestamp();
				aucAddress += ADD_HRLC_G3_MaxFlowEvent;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.MaxFlowEvent.reset();
				continue;
			}
			if (msgData.MinFlowPeriodic.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_INT;
				pSrvRead->sObject[usCmp].sValue.i = msgData.MinFlowPeriodic;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.MinFlowPeriodic.timestamp();
				aucAddress += ADD_HRLC_G3_MinFlowPeriodic;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.MinFlowPeriodic.reset();
				continue;
			}
			if (msgData.MaxFlowPeriodic.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_INT;
				pSrvRead->sObject[usCmp].sValue.i = msgData.MaxFlowPeriodic;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.MaxFlowPeriodic.timestamp();
				aucAddress += ADD_HRLC_G3_MaxFlowPeriodic;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.MaxFlowPeriodic.reset();
				continue;
			}
			if (msgData.PersistenceFlow.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.PersistenceFlow;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.PersistenceFlow.timestamp();
				aucAddress += ADD_HRLC_G3_PersistenceFlow;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.PersistenceFlow.reset();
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
			if (msgData.BackFlowAlternationPeriodic.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_INT;
				pSrvRead->sObject[usCmp].sValue.i = msgData.BackFlowAlternationPeriodic;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.BackFlowAlternationPeriodic.timestamp();
				aucAddress += ADD_HRLC_G3_BackFlowAlternationPeriodic;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.BackFlowAlternationPeriodic.reset();
				continue;
			}
			if (msgData.BackFlowAlternationEvent.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_INT;
				pSrvRead->sObject[usCmp].sValue.i = msgData.BackFlowAlternationEvent;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.BackFlowAlternationEvent.timestamp();
				aucAddress += ADD_HRLC_G3_BackFlowAlternationEvent;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.BackFlowAlternationEvent.reset();
				continue;
			}
			if (msgData.BackFlowVolumePeriodic.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_INT;
				pSrvRead->sObject[usCmp].sValue.i = msgData.BackFlowVolumePeriodic;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.BackFlowVolumePeriodic.timestamp();
				aucAddress += ADD_HRLC_G3_BackFlowVolumePeriodic;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.BackFlowVolumePeriodic.reset();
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
			if (msgData.BackFlowVolumeEvent.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_INT;
				pSrvRead->sObject[usCmp].sValue.i = msgData.BackFlowVolumeEvent;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.BackFlowVolumeEvent.timestamp();
				aucAddress += ADD_HRLC_G3_BackFlowVolumeEvent;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.BackFlowVolumeEvent.reset();
				continue;
			}
			if (msgData.RepetitionCounterEvent.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.RepetitionCounterEvent;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.RepetitionCounterEvent.timestamp();
				aucAddress += ADD_HRLC_G3_RepetitionCounterEvent;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.RepetitionCounterEvent.reset();
				continue;
			}
			
			if (msgData.CFG1_IndexOffsetConfigured.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.CFG1_IndexOffsetConfigured;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.CFG1_IndexOffsetConfigured.timestamp();
				aucAddress += ADD_HRLC_G3_CFG1_IndexOffsetConfigured;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.CFG1_IndexOffsetConfigured.reset();
				continue;
			}
			if (msgData.CFG2_SummerWinterTimeEnabled.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.CFG2_SummerWinterTimeEnabled;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.CFG2_SummerWinterTimeEnabled.timestamp();
				aucAddress += ADD_HRLC_G3_CFG2_SummerWinterTimeEnabled;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.CFG2_SummerWinterTimeEnabled.reset();
				continue;
			}
			if (msgData.CFG3_DS51_1x_DS51_OE_Enabled.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.CFG3_DS51_1x_DS51_OE_Enabled;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.CFG3_DS51_1x_DS51_OE_Enabled.timestamp();
				aucAddress += ADD_HRLC_G3_CFG3_DS51_1x_DS51_OE_Enabled;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.CFG3_DS51_1x_DS51_OE_Enabled.reset();
				continue;
			}
			if (msgData.CFG3_DS51_5_Enabled.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.CFG3_DS51_5_Enabled;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.CFG3_DS51_5_Enabled.timestamp();
				aucAddress += ADD_HRLC_G3_CFG3_DS51_5_Enabled;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.CFG3_DS51_5_Enabled.reset();
				continue;
			}
			if (msgData.CFG3_WD_DB_BackupActived.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.CFG3_WD_DB_BackupActived;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.CFG3_WD_DB_BackupActived.timestamp();
				aucAddress += ADD_HRLC_G3_CFG3_WD_DB_BackupActived;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.CFG3_WD_DB_BackupActived.reset();
				continue;
			}
			if (msgData.CFG3_LoraWANActived.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.CFG3_LoraWANActived;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.CFG3_LoraWANActived.timestamp();
				aucAddress += ADD_HRLC_G3_CFG3_LoraWANActived;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.CFG3_LoraWANActived.reset();
				continue;
			}
			if (msgData.CFG3_NetworkMethod.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.CFG3_NetworkMethod;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.CFG3_NetworkMethod.timestamp();
				aucAddress += ADD_HRLC_G3_CFG3_NetworkMethod;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.CFG3_NetworkMethod.reset();
				continue;
			}
			if (msgData.CFG3_TypeOfNetwork.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.CFG3_TypeOfNetwork;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.CFG3_TypeOfNetwork.timestamp();
				aucAddress += ADD_HRLC_G3_CFG3_TypeOfNetwork;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.CFG3_TypeOfNetwork.reset();
				continue;
			}
			if (msgData.CFG4_AutoAdaptativeDataRate.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.CFG4_AutoAdaptativeDataRate;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.CFG4_AutoAdaptativeDataRate.timestamp();
				aucAddress += ADD_HRLC_G3_CFG4_AutoAdaptativeDataRate;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.CFG4_AutoAdaptativeDataRate.reset();
				continue;
			}
			if (msgData.CFG4_LostOfSessionManagment.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.CFG4_LostOfSessionManagment;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.CFG4_LostOfSessionManagment.timestamp();
				aucAddress += ADD_HRLC_G3_CFG4_LostOfSessionManagment;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.CFG4_LostOfSessionManagment.reset();
				continue;
			}
			if (msgData.LRW_P.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.LRW_P;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.LRW_P.timestamp();
				aucAddress += ADD_HRLC_G3_LRW_P;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.LRW_P.reset();
				continue;
			}
			if (msgData.LRW_DR.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.LRW_DR;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.LRW_DR.timestamp();
				aucAddress += ADD_HRLC_G3_LRW_DR;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.LRW_DR.reset();
				continue;
			}
			if (msgData.LRW_TX.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_UINT;
				pSrvRead->sObject[usCmp].sValue.ui = msgData.LRW_TX;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.LRW_TX.timestamp();
				aucAddress += ADD_HRLC_G3_LRW_TX;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.LRW_TX.reset();
				continue;
			}
			if (msgData.LRW_RX.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_UINT;
				pSrvRead->sObject[usCmp].sValue.ui = msgData.LRW_RX;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.LRW_RX.timestamp();
				aucAddress += ADD_HRLC_G3_LRW_RX;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.LRW_RX.reset();
				continue;
			}
			if (msgData.LRW_CFG.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.LRW_CFG;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.LRW_CFG.timestamp();
				aucAddress += ADD_HRLC_G3_LRW_CFG;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.LRW_CFG.reset();
				continue;
			}
			if (msgData.LRW_DC.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.LRW_DC;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.LRW_DC.timestamp();
				aucAddress += ADD_HRLC_G3_LRW_DC;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.LRW_DC.reset();
				continue;
			}
			if (msgData.LRW_RP.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.LRW_RP;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.LRW_RP.timestamp();
				aucAddress += ADD_HRLC_G3_LRW_RP;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.LRW_RP.reset();
				continue;
			}
			if (msgData.LRW_NET.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_FLOAT;
				pSrvRead->sObject[usCmp].sValue.f = msgData.LRW_NET;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.LRW_NET.timestamp();
				aucAddress += ADD_HRLC_G3_LRW_NET;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.LRW_NET.reset();
				continue;
			}
			if (msgData.LRW_CH_Number.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.LRW_CH_Number;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.LRW_CH_Number.timestamp();
				aucAddress += ADD_HRLC_G3_LRW_CH_Number;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.LRW_CH_Number.reset();
				continue;
			}
			if (msgData.LRW_CH_Channel1.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.LRW_CH_Channel1;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.LRW_CH_Channel1.timestamp();
				aucAddress += ADD_HRLC_G3_LRW_CH_Channel1;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.LRW_CH_Channel1.reset();
				continue;
			}
			if (msgData.LRW_CH_Channel2.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.LRW_CH_Channel2;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.LRW_CH_Channel2.timestamp();
				aucAddress += ADD_HRLC_G3_LRW_CH_Channel2;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.LRW_CH_Channel2.reset();
				continue;
			}
			if (msgData.LRW_CH_Channel3.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.LRW_CH_Channel3;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.LRW_CH_Channel3.timestamp();
				aucAddress += ADD_HRLC_G3_LRW_CH_Channel3;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.LRW_CH_Channel3.reset();
				continue;
			}
			if (msgData.LRW_DN.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
				pSrvRead->sObject[usCmp].sValue.us = msgData.LRW_DN;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.LRW_DN.timestamp();
				aucAddress += ADD_HRLC_G3_LRW_DN;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.LRW_DN.reset();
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
void DecoderHRLc_G3_LoRaWAN::SendUnsollData(std::string parameter)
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

#define SET_HISTORICAL_RECORD_ALARM(address, type, param)						\
do { \
memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) ); \
std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + address; \
itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);\
devioHistoRecord.usObjectType = type; \
devioHistoRecord.sValue.ui = (UINT)lastValidMsgData.param; \
devioHistoRecord.sTime.ulTimeT = lastValidMsgData.param.timestamp(); \
devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;\
DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord ); \
devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;\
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

#define SET_HISTORICAL_RECORD_TIME_and_INT(address, time, value )						\
	do { \
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) ); \
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + address; \
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);\
		devioHistoRecord.usObjectType = DEVIO_DATA_INT; \
		devioHistoRecord.sValue.i = value; \
		devioHistoRecord.sTime.ulTimeT = time; \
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
	if (lastValidMsgData.ConfigSequenceNumber.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_ConfigSequenceNumber, DEVIO_DATA_BYTE, ConfigSequenceNumber); }
	if (lastValidMsgData.AlarmSequenceNumber.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_AlarmSequenceNumber, DEVIO_DATA_BYTE, AlarmSequenceNumber); }
	if (lastValidMsgData.MeterKey.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_MeterKey, DEVIO_DATA_BYTE, MeterKey); }
	if (lastValidMsgData.MAAL_Inprogress.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_HRLC_G3_MAAL_Inprogress, DEVIO_DATA_BOOL, MAAL_Inprogress); }
	if (lastValidMsgData.MAAL_Metrology.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_HRLC_G3_MAAL_Metrology, DEVIO_DATA_BOOL, MAAL_Metrology); }
	if (lastValidMsgData.MAAL_System.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_HRLC_G3_MAAL_System, DEVIO_DATA_BOOL, MAAL_System); }
	if (lastValidMsgData.MAAL_Tamper.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_HRLC_G3_MAAL_Tamper, DEVIO_DATA_BOOL, MAAL_Tamper); }
	if (lastValidMsgData.MAAL_WaterQuality.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_HRLC_G3_MAAL_WaterQuality, DEVIO_DATA_BOOL, MAAL_WaterQuality); }
	if (lastValidMsgData.MAAL_FlowPersistence.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_HRLC_G3_MAAL_FlowPersistence, DEVIO_DATA_BYTE, MAAL_FlowPersistence); }
	if (lastValidMsgData.MAAL_StopsLeaks.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_HRLC_G3_MAAL_StopsLeaks, DEVIO_DATA_BOOL, MAAL_StopsLeaks); }
	if (lastValidMsgData.MIAL_ModuleTampered.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_HRLC_G3_MIAL_ModuleTampered, DEVIO_DATA_BOOL, MIAL_ModuleTampered); }
	if (lastValidMsgData.MIAL_AcquisitionStageFailure.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_HRLC_G3_MIAL_AcquisitionStageFailure, DEVIO_DATA_BOOL, MIAL_AcquisitionStageFailure); }
	if (lastValidMsgData.MIAL_BlockedMeter.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_HRLC_G3_MIAL_BlockedMeter, DEVIO_DATA_BOOL, MIAL_BlockedMeter); }
	if (lastValidMsgData.MIAL_OverflowSmallSize.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_HRLC_G3_MIAL_OverflowSmallSize, DEVIO_DATA_BOOL, MIAL_OverflowSmallSize); }
	if (lastValidMsgData.MIAL_OverflowLargeSize.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_HRLC_G3_MIAL_OverflowLargeSize, DEVIO_DATA_BOOL, MIAL_OverflowLargeSize); }
	if (lastValidMsgData.MIAL_Battery.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_HRLC_G3_MIAL_Battery, DEVIO_DATA_BOOL, MIAL_Battery); }
	if (lastValidMsgData.MIAL_ClockUpdated.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_HRLC_G3_MIAL_ClockUpdated, DEVIO_DATA_BOOL, MIAL_ClockUpdated); }
	if (lastValidMsgData.MIAL_ModuleReconfigured.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_HRLC_G3_MIAL_ModuleReconfigured, DEVIO_DATA_BOOL, MIAL_ModuleReconfigured); }
	if (lastValidMsgData.MIAL_NoiseReception.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_HRLC_G3_MIAL_NoiseReception, DEVIO_DATA_BOOL, MIAL_NoiseReception); }
	if (lastValidMsgData.MIAL_LowTemperature.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_HRLC_G3_MIAL_LowTemperature, DEVIO_DATA_BOOL, MIAL_LowTemperature); }
	if (lastValidMsgData.MIAL_ReversedMeter.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_HRLC_G3_MIAL_ReversedMeter, DEVIO_DATA_BOOL, MIAL_ReversedMeter); }
	if (lastValidMsgData.MIAL_MaxAlarmNumber.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_HRLC_G3_MIAL_MaxAlarmNumber, DEVIO_DATA_BOOL, MIAL_MaxAlarmNumber); }
	if (lastValidMsgData.MIAL_BackFlow.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_HRLC_G3_MIAL_BackFlow, DEVIO_DATA_BOOL, MIAL_BackFlow); }
	if (lastValidMsgData.Index.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_Index, DEVIO_DATA_UINT, Index); }
	if (lastValidMsgData.ForwardFlow_Last24Hours_Sum.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_ForwardFlow_Last24Hours_Sum, DEVIO_DATA_UINT, ForwardFlow_Last24Hours_Sum); }
	if (lastValidMsgData.BackFlow_Last24Hours_Sum.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_BackFlow_Last24Hours_Sum, DEVIO_DATA_UINT, BackFlow_Last24Hours_Sum); }
	if (lastValidMsgData.HourlyConsumption.size())
	{
		for (std::map<time_t, int>::iterator it = lastValidMsgData.HourlyConsumption.begin(); it != lastValidMsgData.HourlyConsumption.end(); ++it)
		{
			SET_HISTORICAL_RECORD_TIME_and_INT(ADD_HRLC_G3_HourlyConsumption, it->first, it->second);
		}
	}
	
	if (lastValidMsgData.PersistenceZeroFlow.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_PersistenceZeroFlow, DEVIO_DATA_BYTE, PersistenceZeroFlow); }
	if (lastValidMsgData.MinFlowEvent.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_MinFlowEvent, DEVIO_DATA_INT, MinFlowEvent); }
	if (lastValidMsgData.MaxFlowEvent.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_MaxFlowEvent, DEVIO_DATA_INT, MaxFlowEvent); }
	if (lastValidMsgData.MinFlowPeriodic.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_MinFlowPeriodic, DEVIO_DATA_INT, MinFlowPeriodic); }
	if (lastValidMsgData.MaxFlowPeriodic.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_MaxFlowPeriodic, DEVIO_DATA_INT, MaxFlowPeriodic); }
	if (lastValidMsgData.PersistenceFlow.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_PersistenceFlow, DEVIO_DATA_BYTE, PersistenceFlow); }
	if (lastValidMsgData.MaxFlowMonth.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_MaxFlowMonth, DEVIO_DATA_INT, MaxFlowMonth); }
	if (lastValidMsgData.BackFlowAlternationPeriodic.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_BackFlowAlternationPeriodic, DEVIO_DATA_INT, BackFlowAlternationPeriodic); }
	if (lastValidMsgData.BackFlowAlternationEvent.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_BackFlowAlternationEvent, DEVIO_DATA_INT, BackFlowAlternationEvent); }
	if (lastValidMsgData.BackFlowVolumePeriodic.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_BackFlowVolumePeriodic, DEVIO_DATA_INT, BackFlowVolumePeriodic); }
	if (lastValidMsgData.DateTime.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_DateTime, DEVIO_DATA_ULONG, DateTime); }
	if (lastValidMsgData.EnergyConsumed.valid()) { SET_HISTORICAL_RECORD_F(ADD_HRLC_G3_EnergyConsumed,  EnergyConsumed); }
	if (lastValidMsgData.ALC_ModuleTampered.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_HRLC_G3_ALC_ModuleTampered, DEVIO_DATA_BOOL, ALC_ModuleTampered); }
	if (lastValidMsgData.ALC_BackFlow.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_HRLC_G3_ALC_BackFlow, DEVIO_DATA_BOOL, ALC_BackFlow); }
	if (lastValidMsgData.ALC_FlowPersistence.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_HRLC_G3_ALC_FlowPersistence, DEVIO_DATA_BOOL, ALC_FlowPersistence); }
	if (lastValidMsgData.ALC_StopPersistence.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_HRLC_G3_ALC_StopPersistence, DEVIO_DATA_BOOL, ALC_StopPersistence); }
	if (lastValidMsgData.BackFlowVolumeEvent.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_BackFlowVolumeEvent, DEVIO_DATA_INT, BackFlowVolumeEvent); }
	if (lastValidMsgData.RepetitionCounterEvent.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_RepetitionCounterEvent, DEVIO_DATA_BYTE, RepetitionCounterEvent); }
	
	if (lastValidMsgData.CFG1_IndexOffsetConfigured.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_CFG1_IndexOffsetConfigured, DEVIO_DATA_BOOL, CFG1_IndexOffsetConfigured); }
	if (lastValidMsgData.CFG2_SummerWinterTimeEnabled.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_CFG2_SummerWinterTimeEnabled, DEVIO_DATA_BOOL, CFG2_SummerWinterTimeEnabled); }
	if (lastValidMsgData.CFG3_DS51_1x_DS51_OE_Enabled.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_CFG3_DS51_1x_DS51_OE_Enabled, DEVIO_DATA_BOOL, CFG3_DS51_1x_DS51_OE_Enabled); }
	if (lastValidMsgData.CFG3_DS51_5_Enabled.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_CFG3_DS51_5_Enabled, DEVIO_DATA_BOOL, CFG3_DS51_5_Enabled); }
	if (lastValidMsgData.CFG3_WD_DB_BackupActived.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_CFG3_WD_DB_BackupActived, DEVIO_DATA_BOOL, CFG3_WD_DB_BackupActived); }
	if (lastValidMsgData.CFG3_LoraWANActived.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_CFG3_LoraWANActived, DEVIO_DATA_BOOL, CFG3_LoraWANActived); }
	if (lastValidMsgData.CFG3_NetworkMethod.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_CFG3_NetworkMethod, DEVIO_DATA_BOOL, CFG3_NetworkMethod); }
	if (lastValidMsgData.CFG3_TypeOfNetwork.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_CFG3_TypeOfNetwork, DEVIO_DATA_BYTE, CFG3_TypeOfNetwork); }
	if (lastValidMsgData.CFG4_AutoAdaptativeDataRate.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_CFG4_AutoAdaptativeDataRate, DEVIO_DATA_BOOL, CFG4_AutoAdaptativeDataRate); }
	if (lastValidMsgData.CFG4_LostOfSessionManagment.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_CFG4_LostOfSessionManagment, DEVIO_DATA_BOOL, CFG4_LostOfSessionManagment); }
	if (lastValidMsgData.LRW_P.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_LRW_P, DEVIO_DATA_BYTE, LRW_P); }
	if (lastValidMsgData.LRW_DR.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_LRW_DR, DEVIO_DATA_BYTE, LRW_DR); }
	if (lastValidMsgData.LRW_TX.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_LRW_TX, DEVIO_DATA_UINT, LRW_TX); }
	if (lastValidMsgData.LRW_RX.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_LRW_RX, DEVIO_DATA_UINT, LRW_RX); }
	if (lastValidMsgData.LRW_CFG.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_LRW_CFG, DEVIO_DATA_BYTE, LRW_CFG); }
	if (lastValidMsgData.LRW_DC.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_LRW_DC, DEVIO_DATA_BYTE, LRW_DC); }
	if (lastValidMsgData.LRW_RP.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_LRW_RP, DEVIO_DATA_BYTE, LRW_RP); }
	if (lastValidMsgData.LRW_NET.valid()) { SET_HISTORICAL_RECORD_F(ADD_HRLC_G3_LRW_NET, LRW_NET); }
	if (lastValidMsgData.LRW_CH_Number.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_LRW_CH_Number, DEVIO_DATA_BYTE, LRW_CH_Number); }
	if (lastValidMsgData.LRW_CH_Channel1.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_LRW_CH_Channel1, DEVIO_DATA_BOOL, LRW_CH_Channel1); }
	if (lastValidMsgData.LRW_CH_Channel2.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_LRW_CH_Channel2, DEVIO_DATA_BOOL, LRW_CH_Channel2); }
	if (lastValidMsgData.LRW_CH_Channel3.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_LRW_CH_Channel3, DEVIO_DATA_BOOL, LRW_CH_Channel3); }
	if (lastValidMsgData.LRW_DN.valid()) { SET_HISTORICAL_RECORD(ADD_HRLC_G3_LRW_DN, DEVIO_DATA_USHORT, LRW_DN); }

}

void DecoderHRLc_G3_LoRaWAN::DataDiscovery(DevIO::kit::DiscoveredBloc &bloc, DevIO::kit::DiscoveredHistorical &histo, DevIO::kit::DiscoveredBloc &blocDownlink, bool isFr,
	bool &isblocDownlink, std::string Model, bool isPayLoad, std::string deviceID, bool OneDevice, std::string coeff, std::set<byte> Slaves)
{
	// COmmon Message &Periodic
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_KIND, DEVIO_DATA_BYTE, isFr ? "TypeMessage" : "MessageKind", "", Model, deviceID, "", "", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_FrameSequenceNumber, DEVIO_DATA_BYTE, isFr ? "NumeroSequenceTrame" : "FrameSequenceNumber", "", Model, deviceID, "", "", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_ConfigSequenceNumber, DEVIO_DATA_BYTE, isFr ? "NumeroSequenceConfig" : "ConfigSequenceNumber", "", Model, deviceID, "", "", OneDevice);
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
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_MIAL_MaxAlarmNumber, DEVIO_DATA_BOOL, isFr ? "MIAL_NombreAlarmeMaximum" : "MIAL_MaxAlarmNumber", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_MIAL_BackFlow, DEVIO_DATA_BOOL, isFr ? "MIAL_Reflux" : "MIAL_BackFlow", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_Index, DEVIO_DATA_UINT, isFr ? "IndiceCompteur" : "Index", "", Model, deviceID, "", "Pulse", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_ForwardFlow_Last24Hours_Sum, DEVIO_DATA_UINT, isFr ? "Somme_Flux_Dernieres24Heures" : "ForwardFlow_Last24Hours_Sum", "", Model, deviceID, "", "Pulse/24H", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_BackFlow_Last24Hours_Sum, DEVIO_DATA_UINT, isFr ? "Somme_Reflux_Dernieres24Heures" : "BackFlow_Last24Hours_Sum", "", Model, deviceID, "", "Pulse/24H", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_HourlyConsumption, DEVIO_DATA_INT, isFr ? "ConsommationHoraire" : "HourlyConsumption", "", Model, deviceID, "", "Pulse/h", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_MinFlowPeriodic, DEVIO_DATA_INT, isFr ? "DebitMinPeriodique" : "MinFlowPeriodic", "", Model, deviceID, "", "Pulse/h", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_MaxFlowPeriodic, DEVIO_DATA_INT, isFr ? "DebitMaxPeriodique" : "MaxFlowPeriodic", "", Model, deviceID, "", "Pulse/h", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_BackFlowAlternationPeriodic, DEVIO_DATA_INT, isFr ? "AlternaceRefluxPeriodique" : "BackFlowAlternationPeriodic", "", Model, deviceID, "", "AlternationNumber", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_BackFlowVolumePeriodic, DEVIO_DATA_INT, isFr ? "VolumeRefluxPeriodique" : "BackFlowVolumePeriodic", "", Model, deviceID, "", "Pulse", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_PersistenceZeroFlow, DEVIO_DATA_BYTE, isFr ? "PersistanceZeroDebit" : "PersistenceZeroFlow", "", Model, deviceID, "", "", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_PersistenceFlow, DEVIO_DATA_BYTE, isFr ? "PersistanceDebit" : "PersistenceFlow", "", Model, deviceID, "", "", OneDevice);
	// Event Message 
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_ALC_ModuleTampered, DEVIO_DATA_BOOL, isFr ? "ALC_ModuleAltere" : "ALC_ModuleTampered", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_ALC_BackFlow, DEVIO_DATA_BOOL, isFr ? "ALC_Reflux" : "ALC_BackFlow", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_ALC_FlowPersistence, DEVIO_DATA_BOOL, isFr ? "ALC_PersistanceDebit" : "ALC_FlowPersistence", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_ALC_StopPersistence, DEVIO_DATA_BOOL, isFr ? "ALC_ArretPersistance" : "ALC_StopPersistence", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_MinFlowEvent, DEVIO_DATA_INT, isFr ? "DebitMinEvenementiel" : "MinFlowEvent", "", Model, deviceID, "", "Pulse/h", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_MaxFlowEvent, DEVIO_DATA_INT, isFr ? "DebitMaxEvenementiel" : "MaxFlowEvent", "", Model, deviceID, "", "Pulse/h", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_BackFlowAlternationEvent, DEVIO_DATA_INT, isFr ? "AlternaceRefluxEvenementiel" : "BackFlowAlternationEvent", "", Model, deviceID, "", "AlternationNumber", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_BackFlowVolumeEvent, DEVIO_DATA_INT, isFr ? "VolumeRefluxEvenementiel" : "BackFlowVolumeEvent", "", Model, deviceID, "", "Pulse", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_RepetitionCounterEvent, DEVIO_DATA_BYTE, isFr ? "CompteurRepetitionEvenementiel" : "RepetitionCounterEvent", "", Model, deviceID, "", "0-3", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_DateTime, DEVIO_DATA_ULONG, isFr ? "DateHeure" : "DateTime", "", Model, deviceID, "", "Seconds since 1 01 1970", OneDevice);

	//Config
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_CFG1_IndexOffsetConfigured, DEVIO_DATA_BOOL, isFr ? "CFG1_DecalageIndiceCompteurConfigure" : "CFG1_IndexOffsetConfigured", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_CFG2_SummerWinterTimeEnabled, DEVIO_DATA_BOOL, isFr ? "CFG2_GestionEteHiver" : "CFG2_SummerWinterTimeEnabled", "", Model, deviceID, "No", "Yes", OneDevice); 
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_CFG3_DS51_1x_DS51_OE_Enabled, DEVIO_DATA_BOOL, isFr ? "CFG3_DS51_1x_DS51_OE_Actif" : "CFG3_DS51_1x_DS51_OE_Enabled", "", Model, deviceID, "No", "Yes", OneDevice); 
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_CFG3_DS51_5_Enabled, DEVIO_DATA_BOOL, isFr ? "CFG3_DS51_5_Actif" : "CFG3_DS51_5_Enabled", "", Model, deviceID, "No", "Yes", OneDevice); 
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_CFG3_WD_DB_BackupActived, DEVIO_DATA_BOOL, isFr ? "CFG3_WD_DB_SauvegardeActive" : "CFG3_WD_DB_BackupActived", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_CFG3_LoraWANActived, DEVIO_DATA_BOOL, isFr ? "CFG3_LoraWANActif" : "CFG3_LoraWANActived", "", Model, deviceID, "No", "Yes", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_CFG3_NetworkMethod, DEVIO_DATA_BOOL, isFr ? "CFG3_MethodeReseau" : "CFG3_NetworkMethod", "", Model, deviceID, "OTAA", "ABP", OneDevice); 
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_CFG3_TypeOfNetwork, DEVIO_DATA_BYTE, isFr ? "CFG3_TypeReseau" : "CFG3_TypeOfNetwork", "", Model, deviceID, "", "0=Public 1=Private 2=Hybrid", OneDevice); 
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_CFG4_AutoAdaptativeDataRate, DEVIO_DATA_BOOL, isFr ? "CFG4_DebitAutoAdaptatif" : "CFG4_AutoAdaptativeDataRate", "", Model, deviceID, "Disabled", "Enabled", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_CFG4_LostOfSessionManagment, DEVIO_DATA_BOOL, isFr ? "CFG4_GestionPerteSession" : "CFG4_LostOfSessionManagment", "", Model, deviceID, "Disabled", "Enabled", OneDevice); 
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_EnergyConsumed, DEVIO_DATA_FLOAT, isFr ? "EnergieConsommee" : "EnergyConsumed", "", Model, deviceID, "", "percent", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_MaxFlowMonth, DEVIO_DATA_INT, isFr ? "DebitMaxMois" : "MaxFlowMonth", "", Model, deviceID, "", "Pulse/h", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_LRW_P, DEVIO_DATA_BYTE, isFr ? "LRW_PuissanceEmission" : "LRW_TransmissionPower", "", Model, deviceID, "", "enum dbm", OneDevice); 
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_LRW_DR, DEVIO_DATA_BYTE, isFr ? "LRW_ReglageDebitDonnees" : "LRW_DataRateSetting", "", Model, deviceID, "", "enum kHz", OneDevice); 
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_LRW_TX, DEVIO_DATA_UINT, isFr ? "LRW_CompteurTrameEmise" : "LRW_FrameSentCounter", "", Model, deviceID, "", "Counter TX", OneDevice); 
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_LRW_RX, DEVIO_DATA_UINT, isFr ? "LRW_CompteurTrameRecue" : "LRW_FrameReceivedCounter", "", Model, deviceID, "", "Counter RX", OneDevice); 
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_LRW_CFG, DEVIO_DATA_BYTE, isFr ? "LRW_CompteurChangementsConfig" : "LRW_ConfigurationChangesCounter", "", Model, deviceID, "", "Counter CFG Change", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_LRW_DC, DEVIO_DATA_BYTE, isFr ? "LRW_BandePassante" : "LRW_Bandwidth", "", Model, deviceID, "", "0-15", OneDevice); 
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_LRW_RP, DEVIO_DATA_BYTE, isFr ? "LRW_NombreRepetition" : "LRW_RepetitionNumber", "", Model, deviceID, "", "0-15", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_LRW_NET, DEVIO_DATA_FLOAT, isFr ? "LRW_NET" : "LRW_NET", "", Model, deviceID, "", "percent", OneDevice); 
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_LRW_CH_Number, DEVIO_DATA_BYTE, isFr ? "LRW_NombreCanaux" : "LRW_ChannelsNumber", "", Model, deviceID, "", "0-15", OneDevice); 
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_LRW_CH_Channel1, DEVIO_DATA_BOOL, isFr ? "LRW_Status_Canal1" : "LRW_Channel1_State", "", Model, deviceID, "Default", "Active", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_LRW_CH_Channel2, DEVIO_DATA_BOOL, isFr ? "LRW_Status_Canal2" : "LRW_Channel2_State", "", Model, deviceID, "Default", "Active", OneDevice); 
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_LRW_CH_Channel3, DEVIO_DATA_BOOL, isFr ? "LRW_Status_Canal3" : "LRW_Channel3_State", "", Model, deviceID, "Default", "Active", OneDevice); 
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HRLC_G3_LRW_DN, DEVIO_DATA_USHORT, isFr ? "LRW_TempsPasseTotalRadio" : "LRW_RadioTotalTimespent", "", Model, deviceID, "", "seconds", OneDevice); 

}

}}