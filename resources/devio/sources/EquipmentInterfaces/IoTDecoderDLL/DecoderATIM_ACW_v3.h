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

#ifndef _DecoderATIM_ACW_v3_h
#define _DecoderATIM_ACW_v3_h

#include "IDecoder.h"
#include "CommonMessage.h"

#include <boost/assign.hpp>

namespace DevIO { namespace IoT
{
	class DEVIO_IOT DecoderATIM_ACW_v3 : public IDecoder
	{
		public:
			enum MessageKind
			{
				KeepAlive = 1,
				Test = 5,
				ResponseParam,
				ResponseCmd,
				WrongFrame,
				MeasurementAlert = 13,
				ErrorAlarmFrame,
				AcwFrame,
			};

			enum AlertType
			{
				BetweenThresholds,
				HighThreshold,
				LowThreshold,
			};

			enum MeasureType
			{
				Inputs = 1,
				Counters = 4,
				Temp = 8,
				HR = 9,
				VOC = 12,
				CO2,
			};

			enum AlarmType
			{
				BETWEEN_THRESHOLDS,
				HIGH_THRESHOLD,
				LOW_THRESHOLD,
				REFERENCE
			};

			class MessageData : public CommonMsg
			{
				public:
				MessageData(){	HasTimestamp = false ; usDataNumber = 0; usResponseNumber = 0;}
				void operator=(const MessageData& msgData);
				long Timestamp;
				bool HasTimestamp;
				Parameter<double> SNR;
				Parameter<double> RSSI;
				Parameter<MessageKind>  Kind;
				Parameter<bool> DownlinkAllowed;
				Parameter<LinkQuality> LinkQuality;
				Parameter<BYTE>  SignalLevel;
				Parameter<unsigned long> SeqNumber;
				Parameter<unsigned int> fcnt;
				// generique data
				Parameter<bool> bTmp;
				Parameter<bool> bMeasureFrame;
				Parameter<bool> bNewGeneration;
				Parameter<long> tmp;
				// measurement frame data
				Parameter<byte> samplesNbr;
				Parameter<byte> historyDepth;
				Parameter<unsigned short> transmissionPriod;

				template <typename T>
				struct PeriodicData : public std::map<time_t,Parameter<T>> {};
				PeriodicData<bool> periodicTOR1;
				PeriodicData<bool> periodicTOR2;
				PeriodicData<bool> periodicTOR3;
				PeriodicData<bool> periodicTOR4;

				Parameter<bool> alarmTOR1;
				Parameter<bool> alarmTOR2;
				Parameter<bool> alarmTOR3;
				Parameter<bool> alarmTOR4;

				PeriodicData<unsigned int> periodicCounter1;
				PeriodicData<unsigned int> periodicCounter2;
				PeriodicData<unsigned int> periodicCounter3;
				PeriodicData<unsigned int> periodicCounter4;

				PeriodicData<double> periodicTemp;
				PeriodicData<double> periodicTemp2;
				PeriodicData<double> periodicHR;
				PeriodicData<unsigned int> periodicVOC;
				PeriodicData<unsigned int> periodicCO2;

				// error&alarm frame data
				Parameter<unsigned short> messageLength;
				Parameter<unsigned short> messageIndex;
				Parameter<unsigned short> codeError;
				//Parameter<std::string> messageText;
				Parameter<bool> highThresholdIndex1;
				Parameter<bool> highThresholdIndex2;
				Parameter<bool> highThresholdIndex3;
				Parameter<bool> highThresholdIndex4;
				Parameter<bool> lowThresholdIndex1;
				Parameter<bool> lowThresholdIndex2;
				Parameter<bool> lowThresholdIndex3;
				Parameter<bool> lowThresholdIndex4;
				Parameter<bool> highThresholdTemp;
				Parameter<bool> lowThresholdTemp;
				Parameter<bool> highThresholdTemp2;
				Parameter<bool> lowThresholdTemp2;
				Parameter<bool> highThresholdHR;
				Parameter<bool> lowThresholdHR;
				Parameter<bool> highThresholdVOC;
				Parameter<bool> lowThresholdVOC;
				Parameter<bool> highThresholdCO2;
				Parameter<bool> lowThresholdCO2;
				// keep alive data
				Parameter<unsigned short> VoltageIdle;
				Parameter<unsigned short> VoltageTx;
				// mr4 specific frame
				Parameter<byte> wirecut;
				Parameter<byte> wirecutCurrentState;
				// Response frames
				Parameter<int> iRespParam;
				Parameter<int> iRespDefaultSetting;	
				Parameter<int> iRespWrongFrame;
				Parameter<BYTE> byRespACWType;
				Parameter<BYTE> byRespARMType;
				Parameter<unsigned short> usRespACWVersion;
				Parameter<unsigned short> usRespARMVersion;	
				Parameter<unsigned long> ulRespARMID;
				Parameter<unsigned long> ulParamDate;
				Parameter<BYTE> byParamKeepAlive;

				unsigned short usDataNumber;
				unsigned short usResponseNumber;

				virtual void setSnr(double aSnr,unsigned long aTime);
				virtual void setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime);
				virtual void setSeqNumber(unsigned int aSeqNumber,unsigned long aTime);
				virtual void setRssi(double aRssiValue,unsigned long aTime);	
				virtual void setDownlinkAllowed(std::string aDownlinkAllowedStr, unsigned long aTime);
				virtual void setSignalLevel(BYTE aSignalLevel,unsigned long aTime);
				virtual void setFcnt(unsigned int aFcntValue,unsigned long aTime);
			};

			DecoderATIM_ACW_v3(IInterface *piInterface,std::string model,DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName,const std::string& intf);

			virtual void SendUnsollData(std::string parameter);
			virtual void SendUnsollRealTimeData(void) {unsolicitedSend(lastValidMsgData,true);}
			virtual void DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink ,std::string Model="",bool isPayLoad=false,std::string deviceID="",bool OneDevice=false,std::string coeff="",std::set<byte> Slaves= std::set<byte>());
			virtual bool DecodeOneMessage(const std::string& type,const std::string& payload_cleartext,time_t& timestamp,CommonMsg& commonMsg);
			virtual bool DecodeMessage(const json_spirit::mArray& dataArray);

		protected:
			typedef MessageData::PeriodicData<bool> PeriodicDataMapTOR;
			typedef MessageData::PeriodicData<unsigned int> PeriodicDataMapCounter;
			typedef MessageData::PeriodicData<double> PeriodicDataMapTemp;
			typedef MessageData::PeriodicData<double> PeriodicDataMapHR;
			typedef MessageData::PeriodicData<unsigned int> PeriodicDataMapVOC;
			typedef MessageData::PeriodicData<unsigned int> PeriodicDataMapCO2;

			MessageData lastValidMsgData;
			void setRecord(MessageData& msgData);
			void unsolicitedSend(MessageData& msgData,bool realunsoll=false);
			void unsolicitedRespDownlinkSend(MessageData& msgData);
			void periodicTOR(std::vector<byte> data, MessageData& msgData, unsigned int& currentOctet, time_t time);
			void periodicCounter(std::vector<byte> data, MessageData& msgData, unsigned int& currentOctet, time_t time, byte counterNumber);
			void periodicTemp(std::vector<byte> data, MessageData& msgData, unsigned int& currentOctet, time_t time);
			void periodicTemp2(std::vector<byte> data, MessageData& msgData, unsigned int& currentOctet, time_t time);
			void periodicHR(std::vector<byte> data, MessageData& msgData, unsigned int& currentOctet, time_t time);
			void periodicVOC(std::vector<byte> data, MessageData& msgData, unsigned int& currentOctet, time_t time);
			void periodicCO2(std::vector<byte> data, MessageData& msgData, unsigned int& currentOctet, time_t time);

			void periodicCounter1(std::vector<byte> data, MessageData& msgData, unsigned int& currentOctet, time_t time);
			void periodicCounter2(std::vector<byte> data, MessageData& msgData, unsigned int& currentOctet, time_t time);
			void periodicCounter3(std::vector<byte> data, MessageData& msgData, unsigned int& currentOctet, time_t time);
			void periodicCounter4(std::vector<byte> data, MessageData& msgData, unsigned int& currentOctet, time_t time);
			void periodicStateTOR1(MessageData& msgData, bool stateTOR, time_t time);
			void periodicStateTOR2(MessageData& msgData, bool stateTOR, time_t time);
			void periodicStateTOR3(MessageData& msgData, bool stateTOR, time_t time);
			void periodicStateTOR4(MessageData& msgData, bool stateTOR, time_t time);

			void measureTOR(MessageData& msgData, std::vector<byte> data, unsigned int& currentOctet, time_t time);
			void DecodeErrorFrame(std::vector<byte> data, MessageData& msgData, unsigned int& currentOctet);
			void measureCounter(MessageData& msgData, std::vector<byte> data, unsigned int& currentOctet, time_t time, byte counterNumber);
			void measureTemp(MessageData& msgData, std::vector<byte> data, unsigned int& currentOctet, time_t time, byte channelNumber);
			void measureHR(MessageData& msgData, std::vector<byte> data, unsigned int& currentOctet, time_t time);
			void measureVOC(MessageData& msgData, std::vector<byte> data, unsigned int& currentOctet, time_t time);
			void measureCO2(MessageData& msgData, std::vector<byte> data, unsigned int& currentOctet, time_t time);
			bool DecodeMeasureFrameData(std::vector<byte> data, MessageData& msgData, unsigned int& currentOctet, time_t& timestamp);

			unsigned short period(byte first, byte second);
			unsigned short SupplyVoltage(byte first, byte second);

		private:
			static const std::map<unsigned short, std::string> m_errorMessageMap;
	};
}}
#endif