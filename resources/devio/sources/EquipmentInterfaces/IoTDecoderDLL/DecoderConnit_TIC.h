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

#ifndef _DecoderConnit_TIC_h
#define _DecoderConnit_TIC_h

#include "IDecoder.h"
#include "CONNIT.h"
#include "CommonMessage.h"

namespace DevIO { namespace IoT{

		class DEVIO_IOT DecoderConnit_TIC : public IDecoder
		{
		public:

			enum MessageKind
			{
				APP_INIT,
				APP_DATA,
				APP_EVENT,
				APP_CONFIG,
				APP_GOLD,
				APP_PLATINE,
				APP_FULL,
				APP_UNKNOWN
			};

			enum ErrorCode
			{
				SUCCESS,
				NO_FRAMES,
				NO_LAST_FRAME,
				MISS_FRAMES,
				MISS_SEPARATOR,
				MISS_DATA,
				UNKNOWN
			};

			class CommonInfos
			{
			public:
				CommonInfos() { m_msgKind = DecoderConnit_TIC::APP_UNKNOWN; m_hasCountFrames = false; m_hasProtocolVersion = false; m_hasCountRestart = false; m_hasIsRestarted = false; m_hasRetryFlag = false; HasSNR = false; hasLinkQuality = false; HasRSSI = false; HasSignalLevel = false; Hasfcnt = false; }
				DecoderConnit_TIC::MessageKind m_msgKind;
				int		m_counterFrames;
				bool	m_hasCountFrames;
				int		m_protocolVersion;
				bool	m_hasProtocolVersion;
				int		m_countRestart;
				bool	m_hasCountRestart;
				bool	m_isRestarted;
				bool	m_hasIsRestarted;
				bool	m_retryFlag;
				bool	m_hasRetryFlag;

				double SNR;
				long SNRTimestamp;
				bool HasSNR;

				LinkQuality LinkQuality;
				long LinkQualityTimestamp;
				bool hasLinkQuality;

				unsigned long SeqNumber;
				long SeqNumberTimestamp;
				bool hasSeqNumber;

				double RSSI;
				long RSSITimestamp;
				bool HasRSSI;

				bool DownlinkAllowed;
				long DownlinkAllowedTimestamp;
				bool HasDownlinkAllowed;

				BYTE  SignalLevel;
				long SignalLevelTimestamp;
				bool HasSignalLevel;

				unsigned int fcnt;
				long fcntTimestamp;
				bool Hasfcnt;
			};

			class Msg
			{
			public:
				typedef boost::shared_ptr<Msg> Ptr;

				virtual ~Msg() {};

				CommonInfos m_commonInfos;
				time_t m_timeStamp;
				bool m_hasValue;
				bool m_isFirst;

				virtual void setRecord(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, HANDLE historicalHandle, bool bAlarm,time_t oldestRecord) = 0;
				virtual void SendUnsollData(std::string parameter, HANDLE historicalHandle, bool bAlarm) = 0;
				virtual std::string getFlag() = 0;

			protected:
				virtual void updateCommonInfos(CommonInfos& commonInfos) = 0;
				Msg() { m_timeStamp = 0; m_hasValue = false; m_isFirst = false; }
			};

			class MsgInit : public Msg
			{
			public:
				typedef boost::shared_ptr<MsgInit> Ptr;

				double m_noLoadVoltage;
				double m_fullVoltage;
				bool m_Tflag;
				double m_Tmin;
				double m_Tmax;

				virtual void updateCommonInfos(CommonInfos& commonInfos);
				virtual void setRecord(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, HANDLE historicalHandle, bool bAlarm,time_t oldestRecord);
				virtual void SendUnsollData(std::string parameter, HANDLE historicalHandle, bool bAlarm);
				virtual std::string getFlag() { return FLAG_INIT; }
			};

			class MsgData : public Msg
			{
			public:
				typedef boost::shared_ptr<MsgData> Ptr;

				virtual void updateCommonInfos(CommonInfos& commonInfos);
				virtual void setRecord(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, HANDLE historicalHandle, bool bAlarm,time_t oldestRecord);
				virtual void SendUnsollData(std::string parameter, HANDLE historicalHandle, bool bAlarm);
				virtual std::string getFlag() { return FLAG_DATA; }
			};

			class MsgEvent : public Msg
			{
			public:
				typedef boost::shared_ptr<MsgEvent> Ptr;

				int m_eventValue;

				virtual void updateCommonInfos(CommonInfos& commonInfos);
				virtual void setRecord(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, HANDLE historicalHandle, bool bAlarm,time_t oldestRecord);
				virtual void SendUnsollData(std::string parameter, HANDLE historicalHandle, bool bAlarm);
				virtual std::string getFlag() { return FLAG_EVENT; }
			};

			class MsgConfig : public Msg
			{
			public:
				typedef boost::shared_ptr<MsgConfig> Ptr;

				bool m_isAES;
				int m_speed;
				int m_periodDL;
				bool m_infosTIC;
				int m_scenario;
				int m_network;
				int m_indexAcc;
				int m_deltaAcc;
				double m_tempExtLow;
				double m_tempExtHigh;
				int m_crc;

				virtual void updateCommonInfos(CommonInfos& commonInfos);
				virtual void setRecord(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, HANDLE historicalHandle, bool bAlarm,time_t oldestRecord);
				virtual void SendUnsollData(std::string parameter, HANDLE historicalHandle, bool bAlarm);
				virtual std::string getFlag() { return FLAG_CONFIG; }
			};

			class MsgGoldPlatineFull : public Msg
			{
			public:
				typedef boost::shared_ptr<MsgGoldPlatineFull> Ptr;

				MsgGoldPlatineFull():Msg() { m_isLastFrame = false;  m_errorCode = 0; }

				std::map<int, std::vector<byte>> m_mapFrames;
				std::map<std::string, std::string> m_mapInfos;
				std::map<std::string, time_t> m_mapDates;
				bool m_isLastFrame;
				int m_errorCode;
				int m_countFrame;

				virtual void updateCommonInfos(CommonInfos& commonInfos);
				virtual void setRecord(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, HANDLE historicalHandle, bool bAlarm,time_t oldestRecord);
				virtual void SendUnsollData(std::string parameter, HANDLE historicalHandle, bool bAlarm);
				virtual std::string getFlag() { return FLAG_GPF; }
				int DecodeFrames();
				int getInfos(std::string& s);
				std::string getValue(const std::string& sValue);
			};
			bool m_bFlagInit;	
			bool m_bFlagData;	
			bool m_bFlagEvent;	
			bool m_bFlagConfig;
			bool m_bFlagParam; 
			class MessageData : public CommonMsg
			{
				public:
				std::map<time_t, boost::shared_ptr<Msg>> m_msgList;
				std::map<time_t, double> m_indexMap;
				virtual void setSnr(double aSnr,unsigned long aTime);
				virtual void setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime);
				virtual void setSeqNumber(unsigned int aSeqNumber,unsigned long aTime);
				virtual void setRssi(double aRssiValue,unsigned long aTime);
				virtual void setDownlinkAllowed(std::string aDownlinkAllowedStr, unsigned long aTime);
				virtual void setSignalLevel(BYTE aSignalLevel,unsigned long aTime);
				virtual void setFcnt(unsigned int aFcntValue,unsigned long aTime);
			};

			DecoderConnit_TIC(IInterface *piInterface,std::string model, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName, const std::string& intf, bool bAlarms,time_t oldestRecord=0);


			virtual bool MessageIsComplete(const std::string message);
			virtual bool DecodeMessage(const json_spirit::mArray& dataArray);
			virtual void SendUnsollData(std::string parameter);
			virtual void SendUnsollRealTimeData(void){return ;}
			virtual void DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink ,std::string Model="",bool isPayLoad=false,std::string deviceID="",bool OneDevice=false,std::string coeff="",std::set<byte> Slaves= std::set<byte>());
			bool SendUHisto();
			virtual bool DecodeOneMessage(const std::string& type,const std::string& payload_cleartext,time_t& timestamp,CommonMsg& commonMsg);
			
			MessageData m_msgData;

		protected:
			bool getMsgConfig(bool bConfigNotReceived);
			void sendHistoIndex();
			void sendUnsollIndex();
			double getRealAccuracy(int accuracy);
			void updateContextHistory();
			CommonInfos m_commonInfos;
			MsgConfig::Ptr m_msgConfig;
			std::string m_contextHistory;
			bool m_indexFlag;
			bool m_boolAreAlarms;
			time_t m_oldestRecord;
		};
	}
}
#endif