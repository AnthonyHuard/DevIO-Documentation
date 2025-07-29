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

#ifndef _DecoderHRLc_G3_LoRaWAN_h
#define _DecoderHRLc_G3_LoRaWAN_h

#include "IDecoder.h"
#include "CommonMessage.h"

namespace DevIO {
	namespace IoT
	{
		

		class DEVIO_IOT DecoderHRLc_G3_LoRaWAN : public IDecoder
		{
			
		public:
			#	define Overflow -1
			#	define Anomaly -2

			typedef union
			{
				struct
				{
					unsigned char Inprogress : 1;
					unsigned char Metrology : 1;
					unsigned char System : 1;
					unsigned char Tamper : 1;
					unsigned char WaterQuality : 1;
					unsigned char FlowPersistence : 2;
					unsigned char StopsLeaks : 1;
				}u;
				unsigned char ucByte;
			}DS51_MAAL;

			typedef union
			{
				struct
				{
					unsigned BlockedMeter : 1;
					unsigned bit1_5 : 5;
					unsigned OverflowSmallSize : 1;
					unsigned OverflowLargeSize : 1;
					unsigned bit8_14 : 7;
					unsigned Battery : 1;
					unsigned ClockUpdated : 1;
					unsigned bit17_18 : 2;
					unsigned ModuleReconfigured : 1;
					unsigned bit20_21 : 2;
					unsigned NoiseReception : 1;
					unsigned bit23 : 1;
					unsigned LowTemperature : 1;
					unsigned MaxAlarmCycleAuthorized : 1;
					unsigned bit26 : 1;
					unsigned ReversedMeter : 1;
					unsigned bit28 : 1;
					unsigned ModuleTampered : 1;
					unsigned AcquisitionStageFailure : 1;
					unsigned bit31 : 1;
					unsigned BackFlow : 1;
					unsigned bit33_39 : 7;
				}u;
				unsigned char ucByte[5];
			}DS51_MIAL_5Bytes;

			enum MessageKind
			{
				DS51_Event =0,
				DS51_A  = 10,
				DS51_2 = 11
			};

			class MessageData : public CommonMsg
			{
			public:
				MessageData() { HasTimestamp = false; usDataNumber = 0; }
				void operator=(const MessageData& msgData);
				long Timestamp;
				bool HasTimestamp;
				Parameter<double> SNR;
				Parameter<LinkQuality> LinkQuality;
				Parameter<unsigned long> SeqNumber;
				Parameter<double> RSSI;
				Parameter<BYTE>  SignalLevel;
				Parameter<unsigned int> fcnt;
				Parameter<unsigned int> port;
				////DIEHL compteur d'eau HRLc-G3
				Parameter<BYTE> Kind;
				Parameter<BYTE> FrameSequenceNumber;
				Parameter<BYTE> ConfigSequenceNumber;
				Parameter<BYTE> AlarmSequenceNumber;
				Parameter<BYTE> MeterKey;
				Parameter<bool> MAAL_Inprogress;
				Parameter<bool> MAAL_Metrology;
				Parameter<bool> MAAL_System;
				Parameter<bool> MAAL_Tamper;
				Parameter<bool> MAAL_WaterQuality;
				Parameter<BYTE> MAAL_FlowPersistence;
				Parameter<bool> MAAL_StopsLeaks;
				Parameter<bool> MIAL_ModuleTampered;
				Parameter<bool> MIAL_AcquisitionStageFailure;
				Parameter<bool> MIAL_BlockedMeter;
				Parameter<bool> MIAL_OverflowSmallSize;
				Parameter<bool> MIAL_OverflowLargeSize;
				Parameter<bool> MIAL_Battery;
				Parameter<bool> MIAL_ClockUpdated;
				Parameter<bool> MIAL_ModuleReconfigured;
				Parameter<bool> MIAL_NoiseReception;
				Parameter<bool> MIAL_LowTemperature;
				Parameter<bool> MIAL_ReversedMeter;
				Parameter<bool> MIAL_MaxAlarmNumber;
				Parameter<bool> MIAL_BackFlow;
				Parameter<unsigned int> Index;
				std::map<time_t,int> HourlyConsumption;
				Parameter<unsigned int> ForwardFlow_Last24Hours_Sum;
				Parameter<unsigned int> BackFlow_Last24Hours_Sum;
				Parameter<int> MinFlowPeriodic;
				Parameter<int> MaxFlowPeriodic;
				Parameter<int> BackFlowAlternationPeriodic;
				Parameter<int> BackFlowVolumePeriodic;
				Parameter<BYTE> PersistenceZeroFlow;
				Parameter<BYTE> PersistenceFlow;

				Parameter<bool> ALC_ModuleTampered;
				Parameter<bool> ALC_BackFlow;
				Parameter<bool> ALC_FlowPersistence;
				Parameter<bool> ALC_StopPersistence;
				Parameter<int> MinFlowEvent;
				Parameter<int> MaxFlowEvent;
				Parameter<int> BackFlowAlternationEvent;
				Parameter<int> BackFlowVolumeEvent;
				Parameter<BYTE> RepetitionCounterEvent;
				Parameter<unsigned long> DateTime;
	
				Parameter<bool> CFG1_IndexOffsetConfigured;
				Parameter<bool> CFG2_SummerWinterTimeEnabled;
				Parameter<bool> CFG3_DS51_1x_DS51_OE_Enabled;
				Parameter<bool> CFG3_DS51_5_Enabled;
				Parameter<bool> CFG3_WD_DB_BackupActived;
				Parameter<bool> CFG3_LoraWANActived;
				Parameter<bool> CFG3_NetworkMethod;
				Parameter<BYTE> CFG3_TypeOfNetwork;
				Parameter<bool> CFG4_AutoAdaptativeDataRate;
				Parameter<bool> CFG4_LostOfSessionManagment;
				Parameter<float> EnergyConsumed;
				Parameter<int> MaxFlowMonth;
				Parameter<BYTE> LRW_P;
				Parameter<BYTE> LRW_DR;
				Parameter<unsigned int> LRW_TX;
				Parameter<unsigned int> LRW_RX;
				Parameter<BYTE> LRW_CFG;
				Parameter<BYTE> LRW_DC;
				Parameter<BYTE> LRW_RP;
				Parameter<float> LRW_NET;
				Parameter<BYTE> LRW_CH_Number;
				Parameter<bool> LRW_CH_Channel1;
				Parameter<bool> LRW_CH_Channel2;
				Parameter<bool> LRW_CH_Channel3;
				Parameter<unsigned short> LRW_DN;
				

				unsigned short	usDataNumber;

				virtual void setSnr(double aSnr, unsigned long aTime);
				virtual void setLinkQuality(IDecoder::LinkQuality aLnkQuality, unsigned long aTime);
				virtual void setSeqNumber(unsigned int aSeqNumber, unsigned long aTime);
				virtual void setRssi(double aRssiValue, unsigned long aTime);
				virtual void setSignalLevel(BYTE aSignalLevel, unsigned long aTime);
				virtual void setFcnt(unsigned int aFcntValue, unsigned long aTime);
				virtual void setPort(unsigned int aFcntValue, unsigned long aTime);
			};

			DecoderHRLc_G3_LoRaWAN(IInterface *piInterface, std::string model, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName, const std::string& intf);

			virtual void SendUnsollData(std::string parameter);
			virtual void SendUnsollRealTimeData(void) { unsolicitedSend(lastValidMsgData, true); }
			virtual bool DecodeMessage(const json_spirit::mArray& dataArray);
			virtual void DataDiscovery(DevIO::kit::DiscoveredBloc &bloc, DevIO::kit::DiscoveredHistorical &histo, DevIO::kit::DiscoveredBloc &blocDownlink, bool isFr, bool &isblocDownlink, std::string Model = "", bool isPayLoad = false, std::string deviceID = "", bool OneDevice = false, std::string coeff = "", std::set<byte> Slaves = std::set<byte>());
			virtual bool DecodeOneMessage(const std::string& type, const std::string& payload_cleartext, time_t& timestamp, CommonMsg& commonMsg);
		protected:
			MessageData lastValidMsgData;
			void setRecord(MessageData& msgData);
			void unsolicitedSend(MessageData& msgData, bool realunsoll = false);
			

		private:

			std::string m_model;
			time_t toMidnightTime(time_t in);
			time_t toResolvedHour(time_t in);
			int NonlinearScaleEC1(byte first);
			time_t DecoderHRLc_G3_LoRaWAN::GetG3time(byte first, byte second, byte third, byte fourth);
		};
	}
}
#endif