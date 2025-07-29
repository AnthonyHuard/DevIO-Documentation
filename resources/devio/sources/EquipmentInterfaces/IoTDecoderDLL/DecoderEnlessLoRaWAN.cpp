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

#include "DecoderEnlessLoRaWAN.h"
#include "ENLESS_LoraWAN.h"
#include <DevIOKitValue.h>
#include <DevIoKitMemory.h>

#include <boost/assign.hpp>

namespace DevIO {
	namespace IoT {

#define COPY_FIELD(f) do { if( msgData.f.validAndNewerThan(f) ) { if( !f.valid()) usDataNumber += 1; f = msgData.f ; } } while(0)
		void DecoderEnlessLoRaWAN::MessageData::operator=(const MessageData& msgData)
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
			COPY_FIELD(TransmitterID);
			COPY_FIELD(Kind);
			COPY_FIELD(SequentialCounter);
			COPY_FIELD(F_W);
			COPY_FIELD(Settings);
			COPY_FIELD(Temperature);
			COPY_FIELD(Humidity);
			COPY_FIELD(VOC);
			COPY_FIELD(CO2);
			COPY_FIELD(Status);
			COPY_FIELD(BatteryLevel);
			COPY_FIELD(TEMP_HI);
			COPY_FIELD(TEMP_LO);
			COPY_FIELD(HUM_HI);
			COPY_FIELD(HUM_LO);
			COPY_FIELD(VOC_HI);
			COPY_FIELD(VOC_LO);
			COPY_FIELD(CO2_HI);
			COPY_FIELD(CO2_LO);
			COPY_FIELD(Temperature2);
			COPY_FIELD(TEMP2_HI);
			COPY_FIELD(TEMP2_LO);
			COPY_FIELD(_4_20_ma);
			COPY_FIELD(_4_20_ma_HI);
			COPY_FIELD(_4_20_ma_LO);
			COPY_FIELD(Pulse_CH1);
			COPY_FIELD(Pulse_CH2);
			COPY_FIELD(Pulse_OC);
			COPY_FIELD(Pulse_CH1_Leak);
			COPY_FIELD(Pulse_CH1_LoFlow);
			COPY_FIELD(Pulse_CH1_HiFlow);
			COPY_FIELD(Pulse_CH2_Leak);
			COPY_FIELD(Pulse_CH2_LoFlow);
			COPY_FIELD(Pulse_CH2_HiFlow);
			COPY_FIELD(Pulse_OC_Leak);
			COPY_FIELD(Pulse_OC_LoFlow);
			COPY_FIELD(Pulse_OC_HiFlow);
			COPY_FIELD(CH1_State);
			COPY_FIELD(CH2_State);
			COPY_FIELD(OC_State);
			COPY_FIELD(CH1_AlarmNoChange);
			COPY_FIELD(CH2_AlarmNoChange);
			COPY_FIELD(OC_AlarmNoChange);
		}
		//////////////////////////////////////////////////////////////////////////////////////////////
		DecoderEnlessLoRaWAN::DecoderEnlessLoRaWAN(IInterface *piInterface, std::string model, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName, const std::string& intf)
			: IDecoder(piInterface, model, historicalRequest, serverName, intf)
			, m_model(model)
		{
		}

		void DecoderEnlessLoRaWAN::MessageData::setSnr(double aSNR, unsigned long aTime)
		{
			this->SNR = makeParameter(aSNR, (long)aTime);
			this->usDataNumber++;
		}

		void DecoderEnlessLoRaWAN::MessageData::setRssi(double aRssiValue, unsigned long aTime)
		{
			this->RSSI = makeParameter(aRssiValue, (long)aTime);
			this->usDataNumber++;
		}

		void DecoderEnlessLoRaWAN::MessageData::setLinkQuality(IDecoder::LinkQuality aLnkQuality, unsigned long aTime)
		{
			this->LinkQuality = makeParameter(aLnkQuality, (long)aTime, DEVIO_DATA_BYTE);
			this->usDataNumber++;
		}

		void DecoderEnlessLoRaWAN::MessageData::setSeqNumber(unsigned int aSeqNumber, unsigned long aTime)
		{
			this->SeqNumber = makeParameter((unsigned long)aSeqNumber, (long)aTime);
			this->usDataNumber++;
		}

		void DecoderEnlessLoRaWAN::MessageData::setSignalLevel(BYTE aSignalLevel, unsigned long aTime)
		{
			this->SignalLevel = makeParameter(aSignalLevel, (long)aTime);
			this->usDataNumber++;
		}

		void DecoderEnlessLoRaWAN::MessageData::setFcnt(unsigned int aFcntValue, unsigned long aTime)
		{
			this->fcnt = makeParameter(aFcntValue, (long)aTime);
			this->usDataNumber++;
		}

		void DecoderEnlessLoRaWAN::MessageData::setPort(unsigned int aPortValue, unsigned long aTime)
		{
			this->port = makeParameter(aPortValue, (long)aTime);
			//this->usDataNumber++;
		}
		bool DecoderEnlessLoRaWAN::DecodeOneMessage(const std::string& type, const std::string& payload_cleartext, time_t& timestamp, CommonMsg& commonMsg)
		{
			MessageData& msgData = static_cast<MessageData&>(commonMsg);
			if (type == "uplink" && payload_cleartext.length() > 0 && timestamp)
			{
				msgData.Timestamp = timestamp;
				msgData.HasTimestamp = true;
				//Data
				std::vector<byte> data = HexStringToBytes(payload_cleartext);
				if (data.size() > 5)
				{
					unsigned int usTransmitterID = 0x100 * data[0] + 0x10 * data[1] + data[2];
					msgData.TransmitterID = makeParameter(usTransmitterID, msgData.Timestamp);
					msgData.usDataNumber += 1;
					byte Kind = (byte)data[3];
					msgData.Kind = makeParameter(Kind, msgData.Timestamp);
					msgData.usDataNumber += 1;
					byte SequentialCounter = (byte)data[4];
					msgData.SequentialCounter = makeParameter(SequentialCounter, msgData.Timestamp);
					msgData.usDataNumber += 1;
					byte FW = (byte)(data[5] & 0x0F);
					byte Settings = (byte)(data[5] >> 4);
					msgData.F_W = makeParameter(FW, msgData.Timestamp);
					msgData.Settings = makeParameter(Settings, msgData.Timestamp);
					msgData.usDataNumber += 2;
					switch (msgData.Kind)
					{
						case TX_600_021:
							if (data.size() >= 18)
							{
								short sTemperature = (short) (0x100 * data[6] + data[7]);
								float fTemperature = ((float) sTemperature) / 10;
								msgData.Temperature = makeParameter(fTemperature, msgData.Timestamp);
								msgData.usDataNumber += 1;
								short sHumidity = (short)(0x100 * data[8] + data[9]);
								float fHumidity = ((float)sHumidity) / 10;
								msgData.Humidity = makeParameter(fHumidity, msgData.Timestamp);
								msgData.usDataNumber += 1;
								unsigned short usAlarmStatus = (unsigned short)(0x100 * data[14] + data[15]);
								bool tempHi = ((usAlarmStatus & 0x0001) == 0x0001)? true : false;
								bool templo = ((usAlarmStatus & 0x0002) == 0x0002) ? true : false;
								bool HumHi = ((usAlarmStatus & 0x0004) == 0x0004) ? true : false;
								bool Humlo = ((usAlarmStatus & 0x0008) == 0x0008) ? true : false;
								msgData.TEMP_HI = makeParameter(tempHi, msgData.Timestamp);
								msgData.TEMP_LO = makeParameter(templo, msgData.Timestamp);
								msgData.HUM_HI = makeParameter(HumHi, msgData.Timestamp);
								msgData.HUM_LO = makeParameter(Humlo, msgData.Timestamp);
								msgData.usDataNumber += 4;
								unsigned short usStatus = (unsigned short)(0x100 * data[16] + data[17]);
								bool Status = ((usStatus & 0x0001) == 0x0001) ? true : false;
								byte battery = (byte)((usStatus >> 2) & 0x03);
								msgData.Status = makeParameter(Status, msgData.Timestamp);
								msgData.BatteryLevel = makeParameter(battery, msgData.Timestamp);
								msgData.usDataNumber += 2;
							}
							break;
						case TX_600_022:
							if (data.size() >= 18)
							{
								short sTemperature = (short)(0x100 * data[6] + data[7]);
								float fTemperature = ((float)sTemperature) / 10;
								msgData.Temperature = makeParameter(fTemperature, msgData.Timestamp);
								msgData.usDataNumber += 1;
								short sHumidity = (short)(0x100 * data[8] + data[9]);
								float fHumidity = ((float)sHumidity) / 10;
								msgData.Humidity = makeParameter(fHumidity, msgData.Timestamp);
								msgData.usDataNumber += 1;
								unsigned short usVOC = (unsigned short)(0x100 * data[10] + data[11]);
								msgData.VOC = makeParameter(usVOC, msgData.Timestamp);
								msgData.usDataNumber += 1;
								unsigned short usAlarmStatus = (unsigned short)(0x100 * data[14] + data[15]);
								bool tempHi = ((usAlarmStatus & 0x0001) == 0x0001) ? true : false;
								bool templo = ((usAlarmStatus & 0x0002) == 0x0002) ? true : false;
								bool HumHi = ((usAlarmStatus & 0x0004) == 0x0004) ? true : false;
								bool Humlo = ((usAlarmStatus & 0x0008) == 0x0008) ? true : false;
								bool VOCHi = ((usAlarmStatus & 0x0010) == 0x0010) ? true : false;
								bool VOClo = ((usAlarmStatus & 0x0020) == 0x0020) ? true : false;
								msgData.TEMP_HI = makeParameter(tempHi, msgData.Timestamp);
								msgData.TEMP_LO = makeParameter(templo, msgData.Timestamp);
								msgData.HUM_HI = makeParameter(HumHi, msgData.Timestamp);
								msgData.HUM_LO = makeParameter(Humlo, msgData.Timestamp);
								msgData.VOC_HI = makeParameter(VOCHi, msgData.Timestamp);
								msgData.VOC_LO = makeParameter(VOClo, msgData.Timestamp);
								msgData.usDataNumber += 6;
								unsigned short usStatus = (unsigned short)(0x100 * data[16] + data[17]);
								bool Status = ((usStatus & 0x0001) == 0x0001) ? true : false;
								byte battery = (byte)((usStatus >> 2) & 0x03);
								msgData.Status = makeParameter(Status, msgData.Timestamp);
								msgData.BatteryLevel = makeParameter(battery, msgData.Timestamp);
								msgData.usDataNumber += 2;
							}
							break;
						case TX_600_023:
							if (data.size() >= 18)
							{
								short sTemperature = (short)(0x100 * data[6] + data[7]);
								float fTemperature = ((float)sTemperature) / 10;
								msgData.Temperature = makeParameter(fTemperature, msgData.Timestamp);
								msgData.usDataNumber += 1;
								short sHumidity = (short)(0x100 * data[8] + data[9]);
								float fHumidity = ((float)sHumidity) / 10;
								msgData.Humidity = makeParameter(fHumidity, msgData.Timestamp);
								msgData.usDataNumber += 1;
								unsigned short usVOC = (unsigned short)(0x100 * data[10] + data[11]);
								msgData.VOC = makeParameter(usVOC, msgData.Timestamp);
								msgData.usDataNumber += 1;
								unsigned short usCO2 = (unsigned short)(0x100 * data[12] + data[13]);
								msgData.CO2 = makeParameter(usCO2, msgData.Timestamp);
								msgData.usDataNumber += 1;
								unsigned short usAlarmStatus = (unsigned short)(0x100 * data[14] + data[15]);
								bool tempHi = ((usAlarmStatus & 0x0001) == 0x0001) ? true : false;
								bool templo = ((usAlarmStatus & 0x0002) == 0x0002) ? true : false;
								bool HumHi = ((usAlarmStatus & 0x0004) == 0x0004) ? true : false;
								bool Humlo = ((usAlarmStatus & 0x0008) == 0x0008) ? true : false;
								bool VOCHi = ((usAlarmStatus & 0x0010) == 0x0010) ? true : false;
								bool VOClo = ((usAlarmStatus & 0x0020) == 0x0020) ? true : false;
								bool CO2Hi = ((usAlarmStatus & 0x0040) == 0x0040) ? true : false;
								bool CO2lo = ((usAlarmStatus & 0x0080) == 0x0080) ? true : false;
								msgData.TEMP_HI = makeParameter(tempHi, msgData.Timestamp);
								msgData.TEMP_LO = makeParameter(templo, msgData.Timestamp);
								msgData.HUM_HI = makeParameter(HumHi, msgData.Timestamp);
								msgData.HUM_LO = makeParameter(Humlo, msgData.Timestamp);
								msgData.VOC_HI = makeParameter(VOCHi, msgData.Timestamp);
								msgData.VOC_LO = makeParameter(VOClo, msgData.Timestamp);
								msgData.CO2_HI = makeParameter(CO2Hi, msgData.Timestamp);
								msgData.CO2_LO = makeParameter(CO2lo, msgData.Timestamp);
								msgData.usDataNumber += 8;
								unsigned short usStatus = (unsigned short)(0x100 * data[16] + data[17]);
								bool Status = ((usStatus & 0x0001) == 0x0001) ? true : false;
								byte battery = (byte)((usStatus >> 2) & 0x03);
								msgData.Status = makeParameter(Status, msgData.Timestamp);
								msgData.BatteryLevel = makeParameter(battery, msgData.Timestamp);
								msgData.usDataNumber += 2;
							}
							break;
						case TX_600_031:
							if (data.size() >= 14)
							{
								short sTemperature = (short)(0x100 * data[6] + data[7]);
								float fTemperature = ((float)sTemperature) / 10;
								msgData.Temperature = makeParameter(fTemperature, msgData.Timestamp);
								msgData.usDataNumber += 1;
								unsigned short usAlarmStatus = (unsigned short)(0x100 * data[10] + data[11]);
								bool tempHi = ((usAlarmStatus & 0x0001) == 0x0001) ? true : false;
								bool templo = ((usAlarmStatus & 0x0002) == 0x0002) ? true : false;			
								msgData.TEMP_HI = makeParameter(tempHi, msgData.Timestamp);
								msgData.TEMP_LO = makeParameter(templo, msgData.Timestamp);			
								msgData.usDataNumber += 2;
								unsigned short usStatus = (unsigned short)(0x100 * data[12] + data[13]);
								bool Status = ((usStatus & 0x0001) == 0x0001) ? true : false;
								byte battery = (byte)((usStatus >> 2) & 0x03);
								msgData.Status = makeParameter(Status, msgData.Timestamp);
								msgData.BatteryLevel = makeParameter(battery, msgData.Timestamp);
								msgData.usDataNumber += 2;
							}
							break;
						case TX_600_036:
						case TX_600_037:
						case TX_600_038:
							if (data.size() >= 22)
							{
								unsigned int PulseCH1 = (unsigned int)(0x1000000 * data[6] + 0x10000 * data[7] + 0x100 * data[8] + data[9]);
								msgData.Pulse_CH1 = makeParameter(PulseCH1, msgData.Timestamp);
								msgData.usDataNumber += 1;
								unsigned int PulseCH2 = (unsigned int)(0x1000000 * data[10] + 0x10000 * data[11] + 0x100 * data[12] + data[13]);
								msgData.Pulse_CH2 = makeParameter(PulseCH2, msgData.Timestamp);
								msgData.usDataNumber += 1;
								unsigned int PulseOC = (unsigned int)(0x1000000 * data[14] + 0x10000 * data[15] + 0x100 * data[16] + data[17]);
								msgData.Pulse_OC = makeParameter(PulseOC, msgData.Timestamp);
								msgData.usDataNumber += 1;
								unsigned short usAlarmStatus = (unsigned short)(0x100 * data[18] + data[19]);
								bool Pulse_CH1_HiFlow = ((usAlarmStatus & 0x0001) == 0x0001) ? true : false;
								bool Pulse_CH2_HiFlow = ((usAlarmStatus & 0x0002) == 0x0002) ? true : false;
								bool Pulse_OC_HiFlow = ((usAlarmStatus & 0x0004) == 0x0004) ? true : false;
								bool Pulse_CH1_LoFlow = ((usAlarmStatus & 0x0010) == 0x0010) ? true : false;
								bool Pulse_CH2_LoFlow = ((usAlarmStatus & 0x0020) == 0x0020) ? true : false;
								bool Pulse_OC_LoFlow = ((usAlarmStatus & 0x0040) == 0x0040) ? true : false;
								bool Pulse_CH1_Leak = ((usAlarmStatus & 0x0100) == 0x0100) ? true : false;
								bool Pulse_CH2_Leak = ((usAlarmStatus & 0x0200) == 0x0200) ? true : false;
								bool Pulse_OC_Leak = ((usAlarmStatus & 0x0400) == 0x0400) ? true : false;
								msgData.Pulse_CH1_Leak = makeParameter(Pulse_CH1_HiFlow, msgData.Timestamp);
								msgData.Pulse_CH2_HiFlow = makeParameter(Pulse_CH2_HiFlow, msgData.Timestamp);
								msgData.Pulse_OC_HiFlow = makeParameter(Pulse_OC_HiFlow, msgData.Timestamp);
								msgData.Pulse_CH1_LoFlow = makeParameter(Pulse_CH1_LoFlow, msgData.Timestamp);
								msgData.Pulse_CH2_LoFlow = makeParameter(Pulse_CH2_LoFlow, msgData.Timestamp);
								msgData.Pulse_OC_LoFlow = makeParameter(Pulse_OC_LoFlow, msgData.Timestamp);
								msgData.Pulse_CH1_Leak = makeParameter(Pulse_CH1_Leak, msgData.Timestamp);
								msgData.Pulse_CH2_Leak = makeParameter(Pulse_CH2_Leak, msgData.Timestamp);
								msgData.Pulse_OC_Leak = makeParameter(Pulse_OC_Leak, msgData.Timestamp);	
								msgData.usDataNumber += 9;
								unsigned short usStatus = (unsigned short)(0x100 * data[20] + data[21]);
								bool Status = ((usStatus & 0x0001) == 0x0001) ? true : false;
								byte battery = (byte)((usStatus >> 2) & 0x03);
								bool CH1_State = ((usStatus & 0x0020) == 0x0020) ? true : false;
								bool CH2_State = ((usStatus & 0x0040) == 0x0040) ? true : false;
								bool OC_State = ((usStatus & 0x0080) == 0x0080) ? true : false;
								msgData.Status = makeParameter(Status, msgData.Timestamp);
								msgData.BatteryLevel = makeParameter(battery, msgData.Timestamp);
								msgData.CH1_State = makeParameter(CH1_State, msgData.Timestamp);
								msgData.CH2_State = makeParameter(CH2_State, msgData.Timestamp);
								msgData.OC_State = makeParameter(OC_State, msgData.Timestamp);
								msgData.usDataNumber += 5;
							}
							break;
						case TX_600_039:
							if (data.size() >= 22)
							{
								unsigned int PulseCH1 = (unsigned int)(0x1000000 * data[6] + 0x10000 * data[7] + 0x100 * data[8] + data[9]);
								msgData.Pulse_CH1 = makeParameter(PulseCH1, msgData.Timestamp);
								msgData.usDataNumber += 1;
								unsigned int PulseCH2 = (unsigned int)(0x1000000 * data[10] + 0x10000 * data[11] + 0x100 * data[12] + data[13]);
								msgData.Pulse_CH2 = makeParameter(PulseCH2, msgData.Timestamp);
								msgData.usDataNumber += 1;
								unsigned int PulseOC = (unsigned int)(0x1000000 * data[14] + 0x10000 * data[15] + 0x100 * data[16] + data[17]);
								msgData.Pulse_OC = makeParameter(PulseOC, msgData.Timestamp);
								msgData.usDataNumber += 1;
								unsigned short usAlarmStatus = (unsigned short)(0x100 * data[18] + data[19]);
								bool CH1_AlarmNoChange = ((usAlarmStatus & 0x0001) == 0x0001) ? true : false;
								bool CH2_AlarmNoChange = ((usAlarmStatus & 0x0002) == 0x0002) ? true : false;
								bool OC_AlarmNoChange = ((usAlarmStatus & 0x0004) == 0x0004) ? true : false;	
								msgData.CH1_AlarmNoChange = makeParameter(CH1_AlarmNoChange, msgData.Timestamp);
								msgData.CH2_AlarmNoChange = makeParameter(CH2_AlarmNoChange, msgData.Timestamp);
								msgData.OC_AlarmNoChange = makeParameter(OC_AlarmNoChange, msgData.Timestamp);
								msgData.usDataNumber += 3;
								unsigned short usStatus = (unsigned short)(0x100 * data[20] + data[21]);		
								bool Status = ((usStatus & 0x0001) == 0x0001) ? true : false;
								byte battery = (byte)((usStatus >> 2) & 0x03);
								bool CH1_State = ((usStatus & 0x0020) == 0x0020) ? true : false;
								bool CH2_State = ((usStatus & 0x0040) == 0x0040) ? true : false;
								bool OC_State = ((usStatus & 0x0080) == 0x0080) ? true : false;
								msgData.Status = makeParameter(Status, msgData.Timestamp);
								msgData.BatteryLevel = makeParameter(battery, msgData.Timestamp);
								msgData.CH1_State = makeParameter(CH1_State, msgData.Timestamp);
								msgData.CH2_State = makeParameter(CH2_State, msgData.Timestamp);
								msgData.OC_State = makeParameter(OC_State, msgData.Timestamp);
								msgData.usDataNumber += 5;
							}
							break;
						case TX_600_232:
						case TX_600_233:
							if (data.size() >= 14)
							{
								short sTemperature = (short)(0x100 * data[6] + data[7]);
								float fTemperature = ((float)sTemperature) / 10;
								msgData.Temperature = makeParameter(fTemperature, msgData.Timestamp);
								msgData.usDataNumber += 1;
								short sTemperature2 = (short)(0x100 * data[8] + data[9]);
								float fTemperature2 = ((float)sTemperature2) / 10;
								msgData.Temperature2 = makeParameter(fTemperature2, msgData.Timestamp);
								msgData.usDataNumber += 1;
								unsigned short usAlarmStatus = (unsigned short)(0x100 * data[10] + data[11]);
								bool tempHi = ((usAlarmStatus & 0x0001) == 0x0001) ? true : false;
								bool templo = ((usAlarmStatus & 0x0002) == 0x0002) ? true : false;
								bool temp2Hi = ((usAlarmStatus & 0x0004) == 0x0004) ? true : false;
								bool temp2lo = ((usAlarmStatus & 0x0008) == 0x0008) ? true : false;
								msgData.TEMP_HI = makeParameter(tempHi, msgData.Timestamp);
								msgData.TEMP_LO = makeParameter(templo, msgData.Timestamp);
								msgData.TEMP2_HI = makeParameter(temp2Hi, msgData.Timestamp);
								msgData.TEMP2_LO = makeParameter(temp2lo, msgData.Timestamp);
								msgData.usDataNumber += 4;
								unsigned short usStatus = (unsigned short)(0x100 * data[12] + data[13]);
								bool Status = ((usStatus & 0x0001) == 0x0001) ? true : false;
								byte battery = (byte)((usStatus >> 2) & 0x03);
								msgData.Status = makeParameter(Status, msgData.Timestamp);
								msgData.BatteryLevel = makeParameter(battery, msgData.Timestamp);
								msgData.usDataNumber += 2;
							}
							break;
						case TX_600_035:
							if (data.size() >= 12)
							{
								unsigned short s4_20_ma = (unsigned short)(0x100 * data[6] + data[7]);
								float f4_20_ma = ((float)s4_20_ma) / 1000;
								msgData._4_20_ma = makeParameter(f4_20_ma, msgData.Timestamp);
								msgData.usDataNumber += 1;
								unsigned short usAlarmStatus = (unsigned short)(0x100 * data[8] + data[9]);
								bool _4_20_ma_HI = ((usAlarmStatus & 0x0001) == 0x0001) ? true : false;
								bool _4_20_ma_LO = ((usAlarmStatus & 0x0002) == 0x0002) ? true : false;
								msgData._4_20_ma_HI = makeParameter(_4_20_ma_HI, msgData.Timestamp);
								msgData._4_20_ma_LO = makeParameter(_4_20_ma_LO, msgData.Timestamp);
								msgData.usDataNumber += 2;
								unsigned short usStatus = (unsigned short)(0x100 * data[10] + data[11]);
								bool Status = ((usStatus & 0x0001) == 0x0001) ? true : false;
								byte battery = (byte)((usStatus >> 2) & 0x03);
								msgData.Status = makeParameter(Status, msgData.Timestamp);
								msgData.BatteryLevel = makeParameter(battery, msgData.Timestamp);
								msgData.usDataNumber += 2;
							}
							break;
						case TX_600_034:
							if (data.size() >= 14)
							{
								short sTemperature = (short)(0x100 * data[6] + data[7]);
								float fTemperature = ((float)sTemperature) / 10;
								msgData.Temperature = makeParameter(fTemperature, msgData.Timestamp);
								msgData.usDataNumber += 1;
								short sHumidity = (short)(0x100 * data[8] + data[9]);
								float fHumidity = ((float)sHumidity) / 10;
								msgData.Humidity = makeParameter(fHumidity, msgData.Timestamp);
								msgData.usDataNumber += 1;
								unsigned short usAlarmStatus = (unsigned short)(0x100 * data[10] + data[11]);
								bool tempHi = ((usAlarmStatus & 0x0001) == 0x0001) ? true : false;
								bool templo = ((usAlarmStatus & 0x0002) == 0x0002) ? true : false;
								bool HumHi = ((usAlarmStatus & 0x0004) == 0x0004) ? true : false;
								bool Humlo = ((usAlarmStatus & 0x0008) == 0x0008) ? true : false;
								msgData.TEMP_HI = makeParameter(tempHi, msgData.Timestamp);
								msgData.TEMP_LO = makeParameter(templo, msgData.Timestamp);
								msgData.HUM_HI = makeParameter(HumHi, msgData.Timestamp);
								msgData.HUM_LO = makeParameter(Humlo, msgData.Timestamp);
								msgData.usDataNumber += 4;
								unsigned short usStatus = (unsigned short)(0x100 * data[12] + data[13]);
								bool Status = ((usStatus & 0x0001) == 0x0001) ? true : false;
								byte battery = (byte)((usStatus >> 2) & 0x03);
								msgData.Status = makeParameter(Status, msgData.Timestamp);
								msgData.BatteryLevel = makeParameter(battery, msgData.Timestamp);
								msgData.usDataNumber += 2;
							}
							break;
						case TX_600_032:
						case TX_600_033:
							if (data.size() >= 14)
							{
								short sTemperature = (short)(0x100 * data[6] + data[7]);
								float fTemperature = ((float)sTemperature) / 10;
								msgData.Temperature = makeParameter(fTemperature, msgData.Timestamp);
								msgData.usDataNumber += 1;			
								unsigned short usAlarmStatus = (unsigned short)(0x100 * data[10] + data[11]);
								bool tempHi = ((usAlarmStatus & 0x0001) == 0x0001) ? true : false;
								bool templo = ((usAlarmStatus & 0x0002) == 0x0002) ? true : false;				
								msgData.TEMP_HI = makeParameter(tempHi, msgData.Timestamp);
								msgData.TEMP_LO = makeParameter(templo, msgData.Timestamp);
								msgData.usDataNumber += 2;
								unsigned short usStatus = (unsigned short)(0x100 * data[12] + data[13]);
								bool Status = ((usStatus & 0x0001) == 0x0001) ? true : false;
								byte battery = (byte)((usStatus >> 2) & 0x03);
								msgData.Status = makeParameter(Status, msgData.Timestamp);
								msgData.BatteryLevel = makeParameter(battery, msgData.Timestamp);
								msgData.usDataNumber += 2;
							}
							break;
						default:
							break;
					}

				}

			}
			return true;
		}

		bool DecoderEnlessLoRaWAN::DecodeMessage(const json_spirit::mArray& dataArray)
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

		void DecoderEnlessLoRaWAN::setRecord(MessageData& msgData)
		{
			_DEVIO_HISTO_RECORD sRecord;
			memset(&sRecord, 0, sizeof(sRecord));
			sRecord.usState = DEVIO_OK;
			

			for (int i = 0; i < m_historicalRequest->usNumberOfData; i++)
			{
				sRecord.sTime.ulTimeT = (ULONG)msgData.Timestamp;
				sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
				DEVIO_SRV_OBJECT& object = m_historicalRequest->sObject[i];
				std::string blocAddress;
				std::string fullAddress;
				std::string dataAddress;
				std::string deviceId;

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
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_TransmitterID) && msgData.TransmitterID.valid())
					{
						sRecord.usState = devioValue << msgData.TransmitterID;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_KIND) && msgData.Kind.valid())
					{
						sRecord.usState = devioValue << msgData.Kind;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_SequentialCounter) && msgData.SequentialCounter.valid())
					{
						sRecord.usState = devioValue << msgData.SequentialCounter;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_F_W) && msgData.F_W.valid())
					{
						sRecord.usState = devioValue << msgData.F_W;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_Settings) && msgData.Settings.valid())
					{
						sRecord.usState = devioValue << msgData.Settings;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_Temperature) && msgData.Temperature.valid())
					{
						sRecord.usState = devioValue << msgData.Temperature;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_Humidity) && msgData.Humidity.valid())
					{
						sRecord.usState = devioValue << msgData.Humidity;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_VOC) && msgData.VOC.valid())
					{
						sRecord.usState = devioValue << msgData.VOC;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_CO2) && msgData.CO2.valid())
					{
						sRecord.usState = devioValue << msgData.CO2;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_Status) && msgData.Status.valid())
					{
						sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						sRecord.usState = devioValue << msgData.Status;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_BatteryLevel) && msgData.BatteryLevel.valid())
					{
						sRecord.usState = devioValue << msgData.BatteryLevel;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_TEMP_HI) && msgData.TEMP_HI.valid())
					{
						sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						sRecord.usState = devioValue << msgData.TEMP_HI;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_TEMP_LO) && msgData.TEMP_LO.valid())
					{
						sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						sRecord.usState = devioValue << msgData.TEMP_LO;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_HUM_HI) && msgData.HUM_HI.valid())
					{
						sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						sRecord.usState = devioValue << msgData.HUM_HI;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_HUM_LO) && msgData.HUM_LO.valid())
					{
						sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						sRecord.usState = devioValue << msgData.HUM_LO;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_VOC_HI) && msgData.VOC_HI.valid())
					{
						sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						sRecord.usState = devioValue << msgData.VOC_HI;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_VOC_LO) && msgData.VOC_LO.valid())
					{
						sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						sRecord.usState = devioValue << msgData.VOC_LO;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_CO2_HI) && msgData.CO2_HI.valid())
					{
						sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						sRecord.usState = devioValue << msgData.CO2_HI;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_CO2_LO) && msgData.CO2_LO.valid())
					{
						sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						sRecord.usState = devioValue << msgData.CO2_LO;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_Temperature2) && msgData.Temperature2.valid())
					{
						sRecord.usState = devioValue << msgData.Temperature2;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_TEMP2_HI) && msgData.TEMP2_HI.valid())
					{
						sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						sRecord.usState = devioValue << msgData.TEMP2_HI;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_TEMP2_LO) && msgData.TEMP2_LO.valid())
					{
						sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						sRecord.usState = devioValue << msgData.TEMP2_LO;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_4_20_ma) && msgData._4_20_ma.valid())
					{
						sRecord.usState = devioValue << msgData._4_20_ma;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_4_20_ma_HI) && msgData._4_20_ma_HI.valid())
					{
						sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						sRecord.usState = devioValue << msgData._4_20_ma_HI;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_4_20_ma_LO) && msgData._4_20_ma_LO.valid())
					{
						sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						sRecord.usState = devioValue << msgData._4_20_ma_LO;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_Pulse_CH1) && msgData.Pulse_CH1.valid())
					{
						sRecord.usState = devioValue << msgData.Pulse_CH1;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_Pulse_CH2) && msgData.Pulse_CH2.valid())
					{
						sRecord.usState = devioValue << msgData.Pulse_CH2;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_Pulse_OC) && msgData.Pulse_OC.valid())
					{
						sRecord.usState = devioValue << msgData.Pulse_OC;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_Pulse_CH1_Leak) && msgData.Pulse_CH1_Leak.valid())
					{
						sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						sRecord.usState = devioValue << msgData.Pulse_CH1_Leak;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_Pulse_CH1_LoFlow) && msgData.Pulse_CH1_LoFlow.valid())
					{
						sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						sRecord.usState = devioValue << msgData.Pulse_CH1_LoFlow;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_Pulse_CH1_HiFlow) && msgData.Pulse_CH1_HiFlow.valid())
					{
						sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						sRecord.usState = devioValue << msgData.Pulse_CH1_HiFlow;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_Pulse_CH2_Leak) && msgData.Pulse_CH2_Leak.valid())
					{
						sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						sRecord.usState = devioValue << msgData.Pulse_CH2_Leak;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_Pulse_CH2_LoFlow) && msgData.Pulse_CH2_LoFlow.valid())
					{
						sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						sRecord.usState = devioValue << msgData.Pulse_CH2_LoFlow;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_Pulse_CH2_HiFlow) && msgData.Pulse_CH2_HiFlow.valid())
					{
						sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						sRecord.usState = devioValue << msgData.Pulse_CH2_HiFlow;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_Pulse_OC_Leak) && msgData.Pulse_OC_Leak.valid())
					{
						sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						sRecord.usState = devioValue << msgData.Pulse_OC_Leak;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_Pulse_OC_LoFlow) && msgData.Pulse_OC_LoFlow.valid())
					{
						sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						sRecord.usState = devioValue << msgData.Pulse_OC_LoFlow;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_Pulse_OC_HiFlow) && msgData.Pulse_OC_HiFlow.valid())
					{
						sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						sRecord.usState = devioValue << msgData.Pulse_OC_HiFlow;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_CH1_State) && msgData.CH1_State.valid())
					{
						sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						sRecord.usState = devioValue << msgData.CH1_State;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_CH2_State) && msgData.CH2_State.valid())
					{
						sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						sRecord.usState = devioValue << msgData.CH2_State;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_OC_State) && msgData.OC_State.valid())
					{
						sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						sRecord.usState = devioValue << msgData.OC_State;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_CH1_AlarmNoChange) && msgData.CH1_AlarmNoChange.valid())
					{
						sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						sRecord.usState = devioValue << msgData.CH1_AlarmNoChange;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_CH2_AlarmNoChange) && msgData.CH2_AlarmNoChange.valid())
					{
						sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						sRecord.usState = devioValue << msgData.CH2_AlarmNoChange;
					}
					else if (boost::iequals(dataAddress, ADD_ENLESS_LORAWAN_OC_AlarmNoChange) && msgData.OC_AlarmNoChange.valid())
					{
						sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						sRecord.usState = devioValue << msgData.OC_AlarmNoChange;
					}

					if (sRecord.usState == DEVIO_OK)
					{
						sRecord.sValue = devioValue.value();
						DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
					}
				}
			}
		}

		void DecoderEnlessLoRaWAN::unsolicitedSend(MessageData& msgData, bool realunsoll)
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
					if (msgData.TransmitterID.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_UINT;
						pSrvRead->sObject[usCmp].sValue.ui = msgData.TransmitterID;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.TransmitterID.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_TransmitterID;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.TransmitterID.reset();
						continue;
					}
					if (msgData.Kind.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
						pSrvRead->sObject[usCmp].sValue.by = msgData.Kind;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Kind.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_KIND;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.Kind.reset();
						continue;
					}
					if (msgData.SequentialCounter.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
						pSrvRead->sObject[usCmp].sValue.by = msgData.SequentialCounter;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.SequentialCounter.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_SequentialCounter;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.SequentialCounter.reset();
						continue;
					}
					if (msgData.F_W.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
						pSrvRead->sObject[usCmp].sValue.by = msgData.F_W;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.F_W.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_F_W;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.F_W.reset();
						continue;
					}
					if (msgData.Settings.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
						pSrvRead->sObject[usCmp].sValue.by = msgData.Settings;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Settings.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_Settings;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.Settings.reset();
						continue;
					}
					if (msgData.Temperature.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_FLOAT;
						pSrvRead->sObject[usCmp].sValue.f= msgData.Temperature;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Temperature.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_Temperature;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.Temperature.reset();
						continue;
					}
					if (msgData.Humidity.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_FLOAT;
						pSrvRead->sObject[usCmp].sValue.f = msgData.Humidity;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Humidity.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_Humidity;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.Humidity.reset();
						continue;
					}
					if (msgData.VOC.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
						pSrvRead->sObject[usCmp].sValue.us = msgData.VOC;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.VOC.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_VOC;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.VOC.reset();
						continue;
					}
					if (msgData.CO2.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
						pSrvRead->sObject[usCmp].sValue.us = msgData.CO2;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.CO2.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_CO2;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.CO2.reset();
						continue;
					}
					if (msgData.Status.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.Status;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Status.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_Status;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.Status.reset();
						continue;
					}
					if (msgData.BatteryLevel.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
						pSrvRead->sObject[usCmp].sValue.by = msgData.BatteryLevel;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.BatteryLevel.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_BatteryLevel;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.BatteryLevel.reset();
						continue;
					}
					if (msgData.TEMP_HI.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.TEMP_HI;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.TEMP_HI.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_TEMP_HI;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.TEMP_HI.reset();
						continue;
					}
					if (msgData.TEMP_LO.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.TEMP_LO;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.TEMP_LO.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_TEMP_LO;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.TEMP_LO.reset();
						continue;
					}
					if (msgData.HUM_HI.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.HUM_HI;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.HUM_HI.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_HUM_HI;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.HUM_HI.reset();
						continue;
					}
					if (msgData.HUM_LO.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.HUM_LO;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.HUM_LO.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_HUM_LO;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.HUM_LO.reset();
						continue;
					}
					if (msgData.VOC_HI.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.VOC_HI;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.VOC_HI.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_VOC_HI;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.VOC_HI.reset();
						continue;
					}
					if (msgData.VOC_LO.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.VOC_LO;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.VOC_LO.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_VOC_LO;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.VOC_LO.reset();
						continue;
					}
					if (msgData.CO2_HI.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.CO2_HI;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.CO2_HI.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_CO2_HI;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.CO2_HI.reset();
						continue;
					}
					if (msgData.CO2_LO.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.CO2_LO;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.CO2_LO.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_CO2_LO;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.CO2_LO.reset();
						continue;
					}
					if (msgData.Temperature2.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_FLOAT;
						pSrvRead->sObject[usCmp].sValue.f = msgData.Temperature2;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Temperature2.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_Temperature2;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.Temperature2.reset();
						continue;
					}
					if (msgData.TEMP2_HI.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.TEMP2_HI;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.TEMP2_HI.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_TEMP2_HI;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.TEMP2_HI.reset();
						continue;
					}
					if (msgData.TEMP2_LO.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.TEMP2_LO;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.TEMP2_LO.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_TEMP2_LO;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.TEMP2_LO.reset();
						continue;
					}
					if (msgData._4_20_ma.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_FLOAT;
						pSrvRead->sObject[usCmp].sValue.f = msgData._4_20_ma;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData._4_20_ma.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_4_20_ma;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData._4_20_ma.reset();
						continue;
					}
					if (msgData._4_20_ma_HI.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData._4_20_ma_HI;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData._4_20_ma_HI.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_4_20_ma_HI;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData._4_20_ma_HI.reset();
						continue;
					}
					if (msgData._4_20_ma_LO.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData._4_20_ma_LO;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData._4_20_ma_LO.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_4_20_ma_LO;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData._4_20_ma_LO.reset();
						continue;
					}
					if (msgData.Pulse_CH1.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_UINT;
						pSrvRead->sObject[usCmp].sValue.ui = msgData.Pulse_CH1;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Pulse_CH1.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_Pulse_CH1;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.Pulse_CH1.reset();
						continue;
					}
					if (msgData.Pulse_CH2.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_UINT;
						pSrvRead->sObject[usCmp].sValue.ui = msgData.Pulse_CH2;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Pulse_CH2.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_Pulse_CH2;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.Pulse_CH2.reset();
						continue;
					}
					if (msgData.Pulse_OC.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_UINT;
						pSrvRead->sObject[usCmp].sValue.ui = msgData.Pulse_OC;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Pulse_OC.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_Pulse_OC;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.Pulse_OC.reset();
						continue;
					}
					if (msgData.Pulse_CH1_Leak.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.Pulse_CH1_Leak;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Pulse_CH1_Leak.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_Pulse_CH1_Leak;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.Pulse_CH1_Leak.reset();
						continue;
					}
					if (msgData.Pulse_CH1_LoFlow.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.Pulse_CH1_LoFlow;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Pulse_CH1_LoFlow.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_Pulse_CH1_LoFlow;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.Pulse_CH1_LoFlow.reset();
						continue;
					}
					if (msgData.Pulse_CH1_HiFlow.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.Pulse_CH1_HiFlow;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Pulse_CH1_HiFlow.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_Pulse_CH1_HiFlow;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.Pulse_CH1_HiFlow.reset();
						continue;
					}
					if (msgData.Pulse_CH2_Leak.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.Pulse_CH2_Leak;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Pulse_CH2_Leak.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_Pulse_CH2_Leak;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.Pulse_CH2_Leak.reset();
						continue;
					}
					if (msgData.Pulse_CH2_LoFlow.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.Pulse_CH2_LoFlow;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Pulse_CH2_LoFlow.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_Pulse_CH2_LoFlow;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.Pulse_CH2_LoFlow.reset();
						continue;
					}
					if (msgData.Pulse_CH2_HiFlow.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.Pulse_CH2_HiFlow;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Pulse_CH2_HiFlow.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_Pulse_CH2_HiFlow;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.Pulse_CH2_HiFlow.reset();
						continue;
					}
					if (msgData.Pulse_OC_Leak.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.Pulse_OC_Leak;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Pulse_OC_Leak.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_Pulse_OC_Leak;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.Pulse_OC_Leak.reset();
						continue;
					}
					if (msgData.Pulse_OC_LoFlow.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.Pulse_OC_LoFlow;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Pulse_OC_LoFlow.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_Pulse_OC_LoFlow;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.Pulse_OC_LoFlow.reset();
						continue;
					}
					if (msgData.Pulse_OC_HiFlow.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.Pulse_OC_HiFlow;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Pulse_OC_HiFlow.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_Pulse_OC_HiFlow;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.Pulse_OC_HiFlow.reset();
						continue;
					}
					if (msgData.CH1_State.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.CH1_State;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.CH1_State.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_CH1_State;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.CH1_State.reset();
						continue;
					}
					if (msgData.CH2_State.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.CH2_State;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.CH2_State.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_CH2_State;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.CH2_State.reset();
						continue;
					}
					if (msgData.OC_State.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.OC_State;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.OC_State.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_OC_State;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.OC_State.reset();
						continue;
					}
					if (msgData.CH1_AlarmNoChange.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.CH1_AlarmNoChange;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.CH1_AlarmNoChange.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_CH1_AlarmNoChange;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.CH1_AlarmNoChange.reset();
						continue;
					}
					if (msgData.CH2_AlarmNoChange.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.CH2_AlarmNoChange;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.CH2_AlarmNoChange.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_CH2_AlarmNoChange;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.CH2_AlarmNoChange.reset();
						continue;
					}
					if (msgData.OC_AlarmNoChange.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.OC_AlarmNoChange;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.OC_AlarmNoChange.timestamp();
						aucAddress += ADD_ENLESS_LORAWAN_OC_AlarmNoChange;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.OC_AlarmNoChange.reset();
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
		void DecoderEnlessLoRaWAN::SendUnsollData(std::string parameter)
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

#define SET_HISTORICAL_RECORD_ALARM(address, type, param)						\
	do { \
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) ); \
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + address; \
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);\
		devioHistoRecord.usObjectType = type; \
		devioHistoRecord.sValue.ui = (UINT)lastValidMsgData.param; \
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.param.timestamp(); \
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;	\
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord ); \
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;	\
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

			// Common Data
			if (lastValidMsgData.SNR.valid()) { SET_HISTORICAL_RECORD_D(ADD_SNR, SNR); }
			if (lastValidMsgData.LinkQuality.valid()) { SET_HISTORICAL_RECORD(ADD_LNK_QUALITY, DEVIO_DATA_BYTE, LinkQuality); }
			if (lastValidMsgData.SeqNumber.valid()) { SET_HISTORICAL_RECORD(ADD_SEQUENCE_NUMBER, DEVIO_DATA_ULONG, SeqNumber); }
			if (lastValidMsgData.RSSI.valid()) { SET_HISTORICAL_RECORD_D(ADD_RSSI, RSSI); }
			if (lastValidMsgData.SignalLevel.valid()) { SET_HISTORICAL_RECORD(ADD_SIGNAL_LEVEL, DEVIO_DATA_BYTE, SignalLevel); }
			if (lastValidMsgData.fcnt.valid()) { SET_HISTORICAL_RECORD(ADD_FCNT, DEVIO_DATA_UINT, fcnt); }
			// Default Message
			if (lastValidMsgData.TransmitterID.valid()) { SET_HISTORICAL_RECORD(ADD_ENLESS_LORAWAN_TransmitterID, DEVIO_DATA_UINT, TransmitterID); }
			if (lastValidMsgData.Kind.valid()) { SET_HISTORICAL_RECORD(ADD_ENLESS_LORAWAN_KIND, DEVIO_DATA_BYTE, Kind); }
			if (lastValidMsgData.SequentialCounter.valid()) { SET_HISTORICAL_RECORD(ADD_ENLESS_LORAWAN_SequentialCounter, DEVIO_DATA_BYTE, SequentialCounter); }
			if (lastValidMsgData.F_W.valid()) { SET_HISTORICAL_RECORD(ADD_ENLESS_LORAWAN_F_W, DEVIO_DATA_BYTE, F_W); }
			if (lastValidMsgData.Settings.valid()) { SET_HISTORICAL_RECORD(ADD_ENLESS_LORAWAN_Settings, DEVIO_DATA_BYTE, Settings); }
			if (lastValidMsgData.Temperature.valid()) { SET_HISTORICAL_RECORD_F(ADD_ENLESS_LORAWAN_Temperature, Temperature); }
			if (lastValidMsgData.Humidity.valid()) { SET_HISTORICAL_RECORD_F(ADD_ENLESS_LORAWAN_Humidity, Humidity); }
			if (lastValidMsgData.VOC.valid()) { SET_HISTORICAL_RECORD(ADD_ENLESS_LORAWAN_VOC, DEVIO_DATA_USHORT, VOC); }
			if (lastValidMsgData.CO2.valid()) { SET_HISTORICAL_RECORD(ADD_ENLESS_LORAWAN_CO2, DEVIO_DATA_USHORT, CO2); }
			if (lastValidMsgData.Status.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_ENLESS_LORAWAN_Status, DEVIO_DATA_BOOL, Status); }
			if (lastValidMsgData.BatteryLevel.valid()) { SET_HISTORICAL_RECORD(ADD_ENLESS_LORAWAN_BatteryLevel, DEVIO_DATA_BYTE, BatteryLevel); }
			if (lastValidMsgData.TEMP_HI.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_ENLESS_LORAWAN_TEMP_HI, DEVIO_DATA_BOOL, TEMP_HI); }
			if (lastValidMsgData.TEMP_LO.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_ENLESS_LORAWAN_TEMP_LO, DEVIO_DATA_BOOL, TEMP_LO); }
			if (lastValidMsgData.HUM_HI.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_ENLESS_LORAWAN_HUM_HI, DEVIO_DATA_BOOL, HUM_HI); }
			if (lastValidMsgData.HUM_LO.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_ENLESS_LORAWAN_HUM_LO, DEVIO_DATA_BOOL, HUM_LO); }
			if (lastValidMsgData.VOC_HI.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_ENLESS_LORAWAN_VOC_HI, DEVIO_DATA_BOOL, VOC_HI); }
			if (lastValidMsgData.VOC_LO.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_ENLESS_LORAWAN_VOC_LO, DEVIO_DATA_BOOL, VOC_LO); }
			if (lastValidMsgData.CO2_HI.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_ENLESS_LORAWAN_CO2_HI, DEVIO_DATA_BOOL, CO2_HI); }
			if (lastValidMsgData.CO2_LO.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_ENLESS_LORAWAN_CO2_LO, DEVIO_DATA_BOOL, CO2_LO); }
			if (lastValidMsgData.Temperature2.valid()) { SET_HISTORICAL_RECORD_F(ADD_ENLESS_LORAWAN_Temperature2, Temperature2); }
			if (lastValidMsgData.TEMP2_HI.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_ENLESS_LORAWAN_TEMP2_HI, DEVIO_DATA_BOOL, TEMP2_HI); }
			if (lastValidMsgData.TEMP2_LO.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_ENLESS_LORAWAN_TEMP2_LO, DEVIO_DATA_BOOL, TEMP2_LO); }
			if (lastValidMsgData._4_20_ma.valid()) { SET_HISTORICAL_RECORD_F(ADD_ENLESS_LORAWAN_4_20_ma, _4_20_ma); }
			if (lastValidMsgData._4_20_ma_HI.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_ENLESS_LORAWAN_4_20_ma_HI, DEVIO_DATA_BOOL, _4_20_ma_HI); }
			if (lastValidMsgData._4_20_ma_LO.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_ENLESS_LORAWAN_4_20_ma_LO, DEVIO_DATA_BOOL, _4_20_ma_LO); }
			if (lastValidMsgData.Pulse_CH1.valid()) { SET_HISTORICAL_RECORD(ADD_ENLESS_LORAWAN_Pulse_CH1, DEVIO_DATA_UINT, Pulse_CH1); }
			if (lastValidMsgData.Pulse_CH2.valid()) { SET_HISTORICAL_RECORD(ADD_ENLESS_LORAWAN_Pulse_CH2, DEVIO_DATA_UINT, Pulse_CH2); }
			if (lastValidMsgData.Pulse_OC.valid()) { SET_HISTORICAL_RECORD(ADD_ENLESS_LORAWAN_Pulse_OC, DEVIO_DATA_UINT, Pulse_OC); }
			if (lastValidMsgData.Pulse_CH1_Leak.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_ENLESS_LORAWAN_Pulse_CH1_Leak, DEVIO_DATA_BOOL, Pulse_CH1_Leak); }
			if (lastValidMsgData.Pulse_CH1_LoFlow.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_ENLESS_LORAWAN_Pulse_CH1_LoFlow, DEVIO_DATA_BOOL, Pulse_CH1_LoFlow); }
			if (lastValidMsgData.Pulse_CH1_HiFlow.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_ENLESS_LORAWAN_Pulse_CH1_HiFlow, DEVIO_DATA_BOOL, Pulse_CH1_HiFlow); }
			if (lastValidMsgData.Pulse_CH2_Leak.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_ENLESS_LORAWAN_Pulse_CH2_Leak, DEVIO_DATA_BOOL, Pulse_CH1_Leak); }
			if (lastValidMsgData.Pulse_CH2_LoFlow.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_ENLESS_LORAWAN_Pulse_CH2_LoFlow, DEVIO_DATA_BOOL, Pulse_CH2_LoFlow); }
			if (lastValidMsgData.Pulse_CH2_HiFlow.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_ENLESS_LORAWAN_Pulse_CH2_HiFlow, DEVIO_DATA_BOOL, Pulse_CH2_HiFlow); }
			if (lastValidMsgData.Pulse_OC_Leak.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_ENLESS_LORAWAN_Pulse_OC_Leak, DEVIO_DATA_BOOL, Pulse_OC_Leak); }
			if (lastValidMsgData.Pulse_OC_LoFlow.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_ENLESS_LORAWAN_Pulse_OC_LoFlow, DEVIO_DATA_BOOL, Pulse_OC_LoFlow); }
			if (lastValidMsgData.Pulse_OC_HiFlow.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_ENLESS_LORAWAN_Pulse_OC_HiFlow, DEVIO_DATA_BOOL, Pulse_OC_HiFlow); }
			if (lastValidMsgData.CH1_State.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_ENLESS_LORAWAN_CH1_State, DEVIO_DATA_BOOL, CH1_State); }
			if (lastValidMsgData.CH2_State.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_ENLESS_LORAWAN_CH2_State, DEVIO_DATA_BOOL, CH2_State); }
			if (lastValidMsgData.OC_State.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_ENLESS_LORAWAN_OC_State, DEVIO_DATA_BOOL, OC_State); }
			if (lastValidMsgData.CH1_AlarmNoChange.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_ENLESS_LORAWAN_CH1_AlarmNoChange, DEVIO_DATA_BOOL, CH1_AlarmNoChange); }
			if (lastValidMsgData.CH2_AlarmNoChange.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_ENLESS_LORAWAN_CH2_AlarmNoChange, DEVIO_DATA_BOOL, CH2_AlarmNoChange); }
			if (lastValidMsgData.OC_AlarmNoChange.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_ENLESS_LORAWAN_OC_AlarmNoChange, DEVIO_DATA_BOOL, OC_AlarmNoChange); }

		}

		void DecoderEnlessLoRaWAN::DataDiscovery(DevIO::kit::DiscoveredBloc &bloc, DevIO::kit::DiscoveredHistorical &histo, DevIO::kit::DiscoveredBloc &blocDownlink, bool isFr,
			bool &isblocDownlink, std::string Model, bool isPayLoad, std::string deviceID, bool OneDevice, std::string coeff, std::set<byte> Slaves)
		{
			// Default Message

			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_TransmitterID, DEVIO_DATA_UINT, isFr ? "ID_Emetteur" : "TransmitterID", "", Model, deviceID, "", "", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_KIND, DEVIO_DATA_BYTE, isFr ? "TypeMessage" : "MessageKind", "", Model, deviceID, "", "", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_SequentialCounter, DEVIO_DATA_BYTE, isFr ? "CompteurSequentiel" : "SequentialCounter", "", Model, deviceID, "", "", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_F_W, DEVIO_DATA_BYTE, isFr ? "MicroLogiciel" : "FirmWare", "", Model, deviceID, "", "", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_Settings, DEVIO_DATA_BYTE, isFr ? "Reglages" : "Settings", "", Model, deviceID, "", "", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_Status, DEVIO_DATA_BOOL, isFr ? "Statut" : "Status", "", Model, deviceID, "Normal", "Alarm", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_BatteryLevel, DEVIO_DATA_BYTE, isFr ? "NiveauBatterie" : "BatteryLevel", "", Model, deviceID, "","0 : 100%, 1 : 75%, 2 : 50%, 3 : 25%", OneDevice);

			if (Model == MODEL_ENLESS_LORAWAN_600_021)
			{
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_Temperature, DEVIO_DATA_FLOAT, isFr ? "Temperature" : "Temperature", "", Model, deviceID, "", "degC", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_Humidity, DEVIO_DATA_FLOAT, isFr ? "Humidite" : "Humidity", "", Model, deviceID, "", "%", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_TEMP_HI, DEVIO_DATA_BOOL, isFr ? "TemperatureHaute" : "HighTemperature", "", Model, deviceID, "Normal", "Alarm", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_TEMP_LO, DEVIO_DATA_BOOL, isFr ? "TemperatureBasse" : "LowTemperature", "", Model, deviceID, "Normal", "Alarm", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_HUM_HI, DEVIO_DATA_BOOL, isFr ? "HumiditeHaute" : "HighHumidity", "", Model, deviceID, "Normal", "Alarm", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_HUM_LO, DEVIO_DATA_BOOL, isFr ? "HumiditeBasse" : "LowHumidity", "", Model, deviceID, "Normal", "Alarm", OneDevice);
			}
			else if (Model == MODEL_ENLESS_LORAWAN_600_022)
			{
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_Temperature, DEVIO_DATA_FLOAT, isFr ? "Temperature" : "Temperature", "", Model, deviceID, "", "degC", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_Humidity, DEVIO_DATA_FLOAT, isFr ? "Humidite" : "Humidity", "", Model, deviceID, "", "%", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_VOC, DEVIO_DATA_USHORT, isFr ? "VOC" : "VOC", "", Model, deviceID, "", "ppb", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_TEMP_HI, DEVIO_DATA_BOOL, isFr ? "TemperatureHaute" : "HighTemperature", "", Model, deviceID, "Normal", "Alarm", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_TEMP_LO, DEVIO_DATA_BOOL, isFr ? "TemperatureBasse" : "LowTemperature", "", Model, deviceID, "Normal", "Alarm", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_HUM_HI, DEVIO_DATA_BOOL, isFr ? "HumiditeHaute" : "HighHumidity", "", Model, deviceID, "Normal", "Alarm", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_HUM_LO, DEVIO_DATA_BOOL, isFr ? "HumiditeBasse" : "LowHumidity", "", Model, deviceID, "Normal", "Alarm", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_VOC_HI, DEVIO_DATA_BOOL, isFr ? "VOCHaut" : "HighVOC", "", Model, deviceID, "Normal", "Alarm", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_VOC_LO, DEVIO_DATA_BOOL, isFr ? "VOCBas" : "LowVOC", "", Model, deviceID, "Normal", "Alarm", OneDevice);
			}
			else if (Model == MODEL_ENLESS_LORAWAN_600_023)
			{
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_Temperature, DEVIO_DATA_FLOAT, isFr ? "Temperature" : "Temperature", "", Model, deviceID, "", "degC", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_Humidity, DEVIO_DATA_FLOAT, isFr ? "Humidite" : "Humidity", "", Model, deviceID, "", "%", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_VOC, DEVIO_DATA_USHORT, isFr ? "VOC" : "VOC", "", Model, deviceID, "", "ppb", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_CO2, DEVIO_DATA_USHORT, isFr ? "CO2" : "CO2", "", Model, deviceID, "", "ppm", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_TEMP_HI, DEVIO_DATA_BOOL, isFr ? "TemperatureHaute" : "HighTemperature", "", Model, deviceID, "Normal", "Alarm", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_TEMP_LO, DEVIO_DATA_BOOL, isFr ? "TemperatureBasse" : "LowTemperature", "", Model, deviceID, "Normal", "Alarm", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_HUM_HI, DEVIO_DATA_BOOL, isFr ? "HumiditeHaute" : "HighHumidity", "", Model, deviceID, "Normal", "Alarm", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_HUM_LO, DEVIO_DATA_BOOL, isFr ? "HumiditeBasse" : "LowHumidity", "", Model, deviceID, "Normal", "Alarm", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_VOC_HI, DEVIO_DATA_BOOL, isFr ? "VOCHaut" : "HighVOC", "", Model, deviceID, "Normal", "Alarm", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_VOC_LO, DEVIO_DATA_BOOL, isFr ? "VOCBas" : "LowVOC", "", Model, deviceID, "Normal", "Alarm", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_CO2_HI, DEVIO_DATA_BOOL, isFr ? "CO2Haut" : "HighCO2", "", Model, deviceID, "Normal", "Alarm", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_CO2_LO, DEVIO_DATA_BOOL, isFr ? "CO2Bas" : "LowCO2", "", Model, deviceID, "Normal", "Alarm", OneDevice);
			}
			else if (Model == MODEL_ENLESS_LORAWAN_600_031)
			{
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_Temperature, DEVIO_DATA_FLOAT, isFr ? "Temperature" : "Temperature", "", Model, deviceID, "", "degC", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_TEMP_HI, DEVIO_DATA_BOOL, isFr ? "TemperatureHaute" : "HighTemperature", "", Model, deviceID, "Normal", "Alarm", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_TEMP_LO, DEVIO_DATA_BOOL, isFr ? "TemperatureBasse" : "LowTemperature", "", Model, deviceID, "Normal", "Alarm", OneDevice);
			}
			else if (Model == MODEL_ENLESS_LORAWAN_600_036 || Model == MODEL_ENLESS_LORAWAN_600_037 || Model == MODEL_ENLESS_LORAWAN_600_038)
			{
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_Pulse_CH1, DEVIO_DATA_UINT, isFr ? "ImpulsionCH1" : "PulseCH1", "", Model, deviceID, "", "", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_Pulse_CH2, DEVIO_DATA_UINT, isFr ? "ImpulsionCH2" : "PulseCH2", "", Model, deviceID, "", "", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_Pulse_OC, DEVIO_DATA_UINT, isFr ? "ImpulsionOC" : "PulseOC", "", Model, deviceID, "", "", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_Pulse_CH1_Leak, DEVIO_DATA_BOOL, isFr ? "Fuite_CH1" : "CH1_Leak", "", Model, deviceID, "Normal", "Alarm", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_Pulse_CH1_LoFlow, DEVIO_DATA_BOOL, isFr ? "DebitBas_CH1" : "CH1_LowFlow", "", Model, deviceID, "Normal", "Alarm", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_Pulse_CH1_HiFlow, DEVIO_DATA_BOOL, isFr ? "DebitHaut_CH1" : "CH1_HighFlow", "", Model, deviceID, "Normal", "Alarm", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_Pulse_CH2_Leak, DEVIO_DATA_BOOL, isFr ? "Fuite_CH2" : "CH2_Leak", "", Model, deviceID, "Normal", "Alarm", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_Pulse_CH2_LoFlow, DEVIO_DATA_BOOL, isFr ? "DebitBas_CH2" : "CH2_LowFlow", "", Model, deviceID, "Normal", "Alarm", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_Pulse_CH2_HiFlow, DEVIO_DATA_BOOL, isFr ? "DebitHaut_CH2" : "CH2_HighFlow", "", Model, deviceID, "Normal", "Alarm", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_Pulse_OC_Leak, DEVIO_DATA_BOOL, isFr ? "Fuite_OC" : "OC_Leak", "", Model, deviceID, "Normal", "Alarm", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_Pulse_OC_LoFlow, DEVIO_DATA_BOOL, isFr ? "DebitBas_OC" : "OC_LowFlow", "", Model, deviceID, "Normal", "Alarm", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_Pulse_OC_HiFlow, DEVIO_DATA_BOOL, isFr ? "DebitHaut_OC" : "OC_HighFlow", "", Model, deviceID, "Normal", "Alarm", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_CH1_State, DEVIO_DATA_BOOL, isFr ? "Etat_CH1" : "CH1_State", "", Model, deviceID, "Open", "Closed", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_CH2_State, DEVIO_DATA_BOOL, isFr ? "Etat_CH2" : "CH2_State", "", Model, deviceID, "Open", "Closed", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_OC_State, DEVIO_DATA_BOOL, isFr ? "Etat_OC" : "OC_State", "", Model, deviceID, "Open", "Closed", OneDevice);
			}
			else if (Model == MODEL_ENLESS_LORAWAN_600_039)
			{
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_Pulse_CH1, DEVIO_DATA_UINT, isFr ? "ImpulsionCH1" : "PulseCH1", "", Model, deviceID, "", "", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_Pulse_CH2, DEVIO_DATA_UINT, isFr ? "ImpulsionCH2" : "PulseCH2", "", Model, deviceID, "", "", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_Pulse_OC, DEVIO_DATA_UINT, isFr ? "ImpulsionOC" : "PulseOC", "", Model, deviceID, "", "", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_CH1_AlarmNoChange, DEVIO_DATA_BOOL, isFr ? "AlarmeAucunChangement_CH1" : "CH1_AlarmNoChange", "", Model, deviceID, "Normal", "Alarm", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_CH2_AlarmNoChange, DEVIO_DATA_BOOL, isFr ? "AlarmeAucunChangemen_CH2" : "CH2_AlarmNoChange", "", Model, deviceID, "Normal", "Alarm", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_OC_AlarmNoChange, DEVIO_DATA_BOOL, isFr ? "AlarmeAucunChangemen_OC" : "OC_AlarmNoChange", "", Model, deviceID, "Normal", "Alarm", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_CH1_State, DEVIO_DATA_BOOL, isFr ? "Etat_CH1" : "CH1_State", "", Model, deviceID, "Open", "Closed", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_CH2_State, DEVIO_DATA_BOOL, isFr ? "Etat_CH2" : "CH2_State", "", Model, deviceID, "Open", "Closed", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_OC_State, DEVIO_DATA_BOOL, isFr ? "Etat_OC" : "OC_State", "", Model, deviceID, "Open", "Closed", OneDevice);	
			}
			else if (Model == MODEL_ENLESS_LORAWAN_600_232 || Model == MODEL_ENLESS_LORAWAN_600_233)
			{
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_Temperature, DEVIO_DATA_FLOAT, isFr ? "Temperature" : "Temperature", "", Model, deviceID, "", "degC", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_TEMP_HI, DEVIO_DATA_BOOL, isFr ? "TemperatureHaute" : "HighTemperature", "", Model, deviceID, "Normal", "Alarm", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_TEMP_LO, DEVIO_DATA_BOOL, isFr ? "TemperatureBasse" : "LowTemperature", "", Model, deviceID, "Normal", "Alarm", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_Temperature2, DEVIO_DATA_FLOAT, isFr ? "Temperature2" : "Temperature2", "", Model, deviceID, "", "degC", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_TEMP2_HI, DEVIO_DATA_BOOL, isFr ? "Temperature2Haute" : "HighTemperature2", "", Model, deviceID, "Normal", "Alarm", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_TEMP2_LO, DEVIO_DATA_BOOL, isFr ? "Temperature2Basse" : "LowTemperature2", "", Model, deviceID, "Normal", "Alarm", OneDevice);
			}
			else if (Model == MODEL_ENLESS_LORAWAN_600_035)
			{
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_4_20_ma, DEVIO_DATA_FLOAT, isFr ? "4_20_ma" : "4_20_ma", "", Model, deviceID, "", "mA", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_4_20_ma_HI, DEVIO_DATA_BOOL, isFr ? "4_20_ma_Haut" : "High_4_20_ma", "", Model, deviceID, "Normal", "Alarm", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_4_20_ma_LO, DEVIO_DATA_BOOL, isFr ? "4_20_ma_Bas" : "Low_4_20_ma", "", Model, deviceID, "Normal", "Alarm", OneDevice);
			}
			else if (Model == MODEL_ENLESS_LORAWAN_600_034)
			{
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_Temperature, DEVIO_DATA_FLOAT, isFr ? "Temperature" : "Temperature", "", Model, deviceID, "", "degC", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_Humidity, DEVIO_DATA_FLOAT, isFr ? "Humidite" : "Humidity", "", Model, deviceID, "", "%", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_TEMP_HI, DEVIO_DATA_BOOL, isFr ? "TemperatureHaute" : "HighTemperature", "", Model, deviceID, "Normal", "Alarm", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_TEMP_LO, DEVIO_DATA_BOOL, isFr ? "TemperatureBasse" : "LowTemperature", "", Model, deviceID, "Normal", "Alarm", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_HUM_HI, DEVIO_DATA_BOOL, isFr ? "HumiditeHaute" : "HighHumidity", "", Model, deviceID, "Normal", "Alarm", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_HUM_LO, DEVIO_DATA_BOOL, isFr ? "HumiditeBasse" : "LowHumidity", "", Model, deviceID, "Normal", "Alarm", OneDevice);
			}
			else if (Model == MODEL_ENLESS_LORAWAN_600_032 || Model == MODEL_ENLESS_LORAWAN_600_033)
			{
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_Temperature, DEVIO_DATA_FLOAT, isFr ? "Temperature" : "Temperature", "", Model, deviceID, "", "degC", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_TEMP_HI, DEVIO_DATA_BOOL, isFr ? "TemperatureHaute" : "HighTemperature", "", Model, deviceID, "Normal", "Alarm", OneDevice);
				DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENLESS_LORAWAN_TEMP_LO, DEVIO_DATA_BOOL, isFr ? "TemperatureBasse" : "LowTemperature", "", Model, deviceID, "Normal", "Alarm", OneDevice);
			}


		}

	}
}