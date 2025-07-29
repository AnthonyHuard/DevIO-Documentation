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

#ifndef _DecoderHRLc_G3_Sigfox_h
#define _DecoderHRLc_G3_Sigfox_h

#include "IDecoder.h"
#include "CommonMessage.h"

namespace DevIO {
	namespace IoT
	{
		class DEVIO_IOT DecoderHRLc_G3_Sigfox : public IDecoder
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
			}DS12_MAAL;

			typedef union
			{
				struct
				{
					unsigned char bit0 : 1;
					unsigned char bit1 : 1;
					unsigned char AcquisitionStageFailure : 1;
					unsigned char ModuleTampered : 1;
					unsigned char NotUsed : 4;
				}u;
				unsigned char ucByte;
			}DS12_MIAL_OnByte;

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
					unsigned bit25_26 : 2;
					unsigned ReversedMeter : 1;
					unsigned bit28 : 1;
					unsigned ModuleTampered : 1;
					unsigned AcquisitionStageFailure : 1;
					unsigned bit31_39 : 9;
				}u;
				unsigned char ucByte[5];
			}DS12_MIAL_5Bytes;

			typedef union
			{
				struct
				{
					unsigned char DS12C_Enabled : 1;
					unsigned char DS12S_Enabled : 1;
					unsigned char DS12C_Transmit : 1;
					unsigned char DS12S_Transmit : 1;
					unsigned char DS12C_Redondancy : 1;
					unsigned char DS12S_Redondancy : 1;
					unsigned char DS15_Backup : 1;
					unsigned char bit7 : 1;
				}u;
				unsigned char ucByte;
			}DS12_CFG;
			typedef union
			{
				struct
				{
					unsigned char Duration : 4;
					unsigned char MobileTool : 1;
					unsigned char bit5_7 : 3;
				}u;
				unsigned char ucByte;
			}DS12_CFG2;

			enum MessageKind
			{
				DS12_Event =0,
				DS12S_1,
				DS12S_2,
				DS12S_3,
				DS12S_4,
				DS12S_5,
				DS12S_6,
				DS12S_7,
				DS12S_8,
				DS12C = 15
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
				Parameter<unsigned int> Index;
				Parameter<BYTE> PersistenceZeroFlowDay;
				Parameter<int> MinFlowDay;
				Parameter<int> MaxFlowDay;
				Parameter<int> MinFlowWeek;
				Parameter<int> MaxFlowWeek;
				Parameter<BYTE> PersistenceFlowDay;
				Parameter<int> MaxFlowMonth;
				Parameter<int> BackFlowAlternationWeek;
				Parameter<int> BackFlowVolumeWeek;
				Parameter<unsigned long> DateTime;
				Parameter<bool> CFG_DS12C_Enable;
				Parameter<bool> CFG_DS12S_Enable;
				Parameter<bool> CFG_DS12C_Transmit;
				Parameter<bool> CFG_DS12S_Transmit;
				Parameter<bool> CFG_DS12C_Redondancy;
				Parameter<bool> CFG_DS12S_Redondancy;
				Parameter<bool> CFG_DS15_Backup;
				Parameter<unsigned short> CFG2_Duration;
				Parameter<bool> CFG2_MobileTool;
				Parameter<float> EnergyConsumed;
				Parameter<bool> ALC_ModuleTampered;
				Parameter<bool> ALC_BackFlow;
				Parameter<bool> ALC_FlowPersistence;
				Parameter<bool> ALC_StopPersistence;
				Parameter<bool> CFG1_AlarmMatrix;
				Parameter<int> BackFlowVolumeAlarm;
				Parameter<BYTE> PersistenceFlowAlarm;

				unsigned short	usDataNumber;

				virtual void setSnr(double aSnr, unsigned long aTime);
				virtual void setLinkQuality(IDecoder::LinkQuality aLnkQuality, unsigned long aTime);
				virtual void setSeqNumber(unsigned int aSeqNumber, unsigned long aTime);
				virtual void setRssi(double aRssiValue, unsigned long aTime);
				virtual void setSignalLevel(BYTE aSignalLevel, unsigned long aTime);
				virtual void setFcnt(unsigned int aFcntValue, unsigned long aTime);
				virtual void setPort(unsigned int aFcntValue, unsigned long aTime);
			};

			DecoderHRLc_G3_Sigfox(IInterface *piInterface, std::string model, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName, const std::string& intf);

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
			int NonlinearScaleEC1(byte first);
			time_t DecoderHRLc_G3_Sigfox::GetG3time(byte first, byte second, byte third, byte fourth);
		};
	}
}
#endif