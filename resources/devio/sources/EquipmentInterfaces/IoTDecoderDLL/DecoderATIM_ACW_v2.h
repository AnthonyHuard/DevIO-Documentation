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

#ifndef _DecoderATIM_ACW_v2_h
#define _DecoderATIM_ACW_v2_h

#include "IDecoder.h"
#include "CommonMessage.h"

namespace DevIO { namespace IoT
{

	class DEVIO_IOT DecoderATIM_ACW_v2 : public IDecoder
	{
	public:
		enum MessageKind
		{
			KeepAlive = 1,
			Test = 5,
			ResponseParam,
			ResponseCmd,
			WrongFrame,
			InterruptAlert2 = 9,
			InterruptAlert,
			LowTempThresholdBegin,
			LowTempThresholdEnd,
			HighTempThresholdBegin,
			HighTempThresholdEnd,
			LowTempHumThresholdBegin,
			LowTempHumThresholdEnd,
			HighTempHumThresholdBegin,
			HighTempHumThresholdEnd,
			WaterLeakDetection,
			MeterReading = 20,
			TemperatureReading,
			MeterDigitalReading,
			TempHumidityReading,
			VoltageReading,
			CurrentReading,
			TemperatureReading2D,
			TemperatureReading1D,

			LowVoltageThresholdBegin = 30,
			LowVoltageThresholdEnd,
			HighVoltageThresholdBegin,
			HighVoltageThresholdEnd,
			LowCurrentThresholdBegin,
			LowCurrentThresholdEnd,
			HighCurrentThresholdBegin,
			HighCurrentThresholdEnd,
			LowTempThresholdBegin2D,
			LowTempThresholdEnd2D ,
			HighTempThresholdBegin2D = 40,
			HighTempThresholdEnd2D,
			LowTempThresholdBegin1D,
			LowTempThresholdEnd1D,
			HighTempThresholdBegin1D,
			HighTempThresholdEnd1D,

			PirAbsence=62,
			PirPresence=63,

			BoutonOnOff=83,
			TM2D_S1Low_S2Ok,
			TM2D_S1Low_S2High,
			TM2D_S1Ok_S2Low,
			TM2D_S1Ok_S2Ok,
			TM2D_S1Ok_S2High,
			TM2D_S1High_S2Low,
			TM2D_S1High_S2Ok,
			TM2D_S1High_S2High,


			KeyappFrame = 106,


			MeterReading2 = 240
		};
		#define TM2D_S1Low_S2Low  BoutonOnOff

		class MessageData : public CommonMsg
		{
			public:
			MessageData(){	HasTimestamp = false ; usDataNumber = 0;usResponseNumber = 0;}
			void operator=(const MessageData& msgData);
			long Timestamp;
			bool HasTimestamp;
			Parameter<double> SNR;
			Parameter<LinkQuality> LinkQuality;
			Parameter<unsigned long> SeqNumber;
			Parameter<double> RSSI;
			Parameter<bool> DownlinkAllowed;
			Parameter<MessageKind>  Kind;
			Parameter<unsigned short>  Test;
			Parameter<bool>  Di1;
			Parameter<bool>  Di2;
			Parameter<bool> Di3;
			Parameter<bool> Di4;
			Parameter<bool>  AlarmDi1;
			Parameter<bool>  AlarmDi2;
			Parameter<bool> AlarmDi3;
			Parameter<bool> AlarmDi4;
			Parameter<double> Temperature;
			Parameter<double> Temperature2;
			Parameter<double> Humidity;
			Parameter<double> Voltage;
			Parameter<double> Current;
			Parameter<bool> LowTemp;
			Parameter<bool> HighTemp;
			Parameter<bool> LowTemp2;
			Parameter<bool> HighTemp2;
			Parameter<bool> LowVolt;
			Parameter<bool> HighVolt;
			Parameter<bool> LowCurr;
			Parameter<bool> HighCurr;
			Parameter<bool> Cut;
			Parameter<unsigned int> Index1;
			Parameter<unsigned int> Index2;
			Parameter<double> IndexC1;
			Parameter<double> IndexC2;
			Parameter<unsigned short> VoltageIdle;
			Parameter<unsigned short> VoltageTx;
			Parameter<byte> Counter;
			Parameter<byte> WaterLevel;
			Parameter<bool> WaterLevelAlarm;
			Parameter<bool> PirPresence;
			Parameter<bool> BtnOnOff;	
			unsigned short usDataNumber;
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
			Parameter<float> fParamDelta;
			Parameter<bool> bParamMode;
			Parameter<float> fParamLowTemp;
			Parameter<float> fParamHighTemp;
			Parameter<BYTE>  byParamMinuteIssuePeriod;
			Parameter<BYTE>  byParamHourIssuePeriod;
			Parameter<BYTE>  byParamMinuteMeasurePeriod;
			Parameter<BYTE>  byParamHourMeasurePeriod;
			Parameter<float> fParamTempOffset;
			Parameter<bool> bParamLoRaWAN;
			Parameter<unsigned short>  usParamIssuePeriod;
			Parameter<unsigned short>  usParamMeasurePeriod;
			Parameter<float> fParamLowTemp2;
			Parameter<float> fParamHighTemp2;
			Parameter<float> fParamTempOffset2;
			Parameter<float> fParamDelta2;
			Parameter<BYTE>  SignalLevel;
			Parameter<unsigned int> fcnt;
			unsigned short usResponseNumber;
			virtual void setSnr(double aSnr,unsigned long aTime);
			virtual void setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime);
			virtual void setSeqNumber(unsigned int aSeqNumber,unsigned long aTime);
			virtual void setRssi(double aRssiValue,unsigned long aTime);
			virtual void setDownlinkAllowed(std::string aDownlinkAllowedStr, unsigned long aTime);
			virtual void setSignalLevel(BYTE aSignalLevel,unsigned long aTime);
			virtual void setFcnt(unsigned int aFcntValue,unsigned long aTime);
		};

		DecoderATIM_ACW_v2(IInterface *piInterface,std::string model,DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName,const std::string& intf);

		virtual bool DecodeMessage(const json_spirit::mArray& dataArray);
		virtual void SendUnsollData(std::string parameter);
		virtual void SendUnsollRealTimeData(void) {unsolicitedSend(lastValidMsgData,true);}
		virtual void DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink ,std::string Model="",bool isPayLoad=false,std::string deviceID="",bool OneDevice=false,std::string coeff="",std::set<byte> Slaves= std::set<byte>());
		virtual bool DecodeOneMessage(const std::string& type,const std::string& payload_cleartext,time_t& timestamp,CommonMsg& commonMsg);

	protected:
		MessageData lastValidMsgData;
		void setRecord(MessageData& msgData);
		void unsolicitedSend(MessageData& msgData,bool realunsoll=false);
		void unsolicitedRespDownlinkSend(MessageData& msgData);
		double TemperaturePT100(byte first, byte second);
		double TemperatureNum(byte first, byte second);
		double Temperature1D(byte first, byte second);
		float  Seuil(byte lowByte, byte highByte);
		float  SeuilTM(byte lowByte, byte highByte);
		double HumidityNum(byte first, byte second);
		unsigned short SupplyVoltage(byte first, byte second);
		double Voltage(byte first, byte second);
		double Current(byte first, byte second);
		void GetCoeffABFromParameters(const std::string &parameters, std::string &coeffA, std::string &coeffB);

	};

}}
#endif

