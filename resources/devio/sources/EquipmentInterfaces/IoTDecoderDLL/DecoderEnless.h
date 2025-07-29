//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _sigfoxie_DecoderEnless_h
#define _sigfoxie_DecoderEnless_h

#include "IDecoder.h"
#include "CommonMessage.h"

namespace DevIO { namespace IoT
{

	class DEVIO_IOT DecoderEnless : public IDecoder
	{
	public:
		enum MessageKind
		{
			TemperatureSensor = 1,
			TemperatureHumiditySensor,
			PT100TemperatureSensor,
			PulseTransmitter,
			ContactTransmitter,
			CO2Transmitter,
			Current_4_20mATransmitter,
			voltage_0_5VTransmitter,
			voltage_0_10VTransmitter,
			TemperatureSensorAlarm = 0x81,
			TemperatureHumiditySensorAlarm = 0x82,
			PT100TemperatureSensorAlarm = 0x83,
			PulseTransmitterAlarm = 0x84,
			ContactTransmitterAlarm = 0x85,
			EnergyMeterData = 0xD0,
			ModbusSlaveMsg1 = 0xD1,
			ModbusSlaveMsgA = 0xDA
		};

		enum MessageAlarmType
		{
			 HighTempAlarm = 1,
			 LowTempAlarm,
			 HighHumidityAlarm, 
			 LowHumidityAlarm,
			 HighPulse1Alarm, 
			 LowPulse1Alarm,
			 HighPulse2Alarm,
			 LowPulse2Alarm,
			 ZeroContact1CountAlarm,
			 ZeroPulse_Contact_2CountAlarm
		};

		class DEVIO_IOT MessageData : public CommonMsg
		{
			public:
			MessageData()
			{
				EnergyFields.clear();
				usDataNumber = 0;
				sCoefA = "";
				sCoefB = "";
			}

			void operator=(const MessageData& msgData);
			long Timestamp;
			bool HasTimestamp;
			Parameter<double> SNR;
			Parameter<LinkQuality> LinkQuality;
			Parameter<unsigned long> SeqNumber;
			Parameter<double> RSSI;
			Parameter<bool> DownlinkAllowed;
			Parameter<BYTE>  SignalLevel;
			Parameter<unsigned int> fcnt;
			Parameter<MessageKind>  Kind;
			Parameter<MessageAlarmType>  AlarmType;
			Parameter<byte>  FirmWareVersion;
			Parameter<bool>  Battery;
			Parameter<double>  Temperature;
			Parameter<double>  Humidity;
			Parameter<double>  Voltage;
			Parameter<double>  Current;
			Parameter<unsigned int>  Counter1;
			Parameter<unsigned int>  Counter2;
			Parameter<double>  Counter1C;
			Parameter<double>  Counter2C;
			Parameter<bool>  Counter1Direction;
			Parameter<bool>  Counter2Direction;
			Parameter<bool>  Counter1Tamper;
			Parameter<bool>  Counter2Tamper;
			Parameter<bool>  Counter1Spare;
			Parameter<bool>  Counter2Spare;
			Parameter<bool>  Counter1Contact;
			Parameter<bool>  Counter2Contact;
			Parameter<double>  CO2;
			Parameter<bool> LowTemp;
			Parameter<bool> HighTemp;
			Parameter<bool> LowHum;
			Parameter<bool> HigHum;
			Parameter<bool> LowCnt;
			Parameter<bool> HighCnt;
			Parameter<float>  LowTempTrigger;
			Parameter<float>  HighTempTrigger;
			Parameter<float>  LowHumTrigger;
			Parameter<float>  HigHumTrigger;
			Parameter<unsigned short>  LowCntTrigger;
			Parameter<unsigned short>  HighCntTrigger;
			Parameter<byte>  MessageNumber;
			Parameter<byte>  ModbusSlave;

			struct EnergyField {
				Parameter<unsigned short> shortField;
				Parameter<unsigned long> longField;
				Parameter<float> floatField;
				Parameter<double> doubleField;
			};
			typedef std::map<size_t, EnergyField> EFieldMap;
			typedef std::map<size_t, EFieldMap> EFieldSlaveMap;
			EFieldSlaveMap EnergyFields;

			unsigned short usDataNumber;
			std::string sCoefA;
			std::string sCoefB;
			virtual void setSnr(double aSnr,unsigned long aTime);
			virtual void setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime);
			virtual void setSeqNumber(unsigned int aSeqNumber,unsigned long aTime);
			virtual void setRssi(double aRssiValue,unsigned long aTime);
			virtual void setDownlinkAllowed(std::string aDownlinkAllowedStr, unsigned long aTime);
			virtual void setSignalLevel(BYTE aSignalLevel,unsigned long aTime);
			virtual void setFcnt(unsigned int aFcntValue,unsigned long aTime);
		};
		DecoderEnless(IInterface *piInterface, std::string model, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName, const std::string& intf, const std::string& parameters);

		virtual bool DecodeMessage(const json_spirit::mArray& dataArray);
		virtual void SendUnsollData(std::string parameter);
		virtual void SendUnsollRealTimeData(void) {unsolicitedSend(lastValidMsgData,true);}
		virtual void DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink ,std::string Model="",bool isPayLoad=false,std::string deviceID="",bool OneDevice=false,std::string coeff="",std::set<byte> Slaves= std::set<byte>());
		virtual bool DecodeOneMessage(const std::string& type,const std::string& payload_cleartext,time_t& timestamp,CommonMsg& commonMsg);

	protected:
		typedef std::list<std::pair<byte, byte> > SlaveList;
		typedef std::vector<std::string> FormatList;

		MessageData lastValidMsgData;
		void setRecord(MessageData& msgData);
		void unsolicitedSend(MessageData& msgData,bool realunsoll=false);

		bool GetBattery(byte first);
		byte GetFirmWareVersion(byte first);
		double GetTemperature(byte Low, byte High);
		double GetHumidity(byte Low, byte High);
		double GetCO2(byte Low, byte High);
		double GetVoltage(byte Low, byte High);
		double GetCurrent(byte Low, byte High);
		void GetCoeffABFromParameters(const std::string &parameters, std::string &coeffA, std::string &coeffB);
		float GetTemperatureTrigger(byte low);
		MessageData msgRequest;

		static bool decodeModelEnlessEnergy(const std::string& model, SlaveList& slaveList, FormatList& formatList, std::string& endianess);
		SlaveList m_energySlaveList;
		FormatList m_energyFormatList;
		std::string m_energyEndianness;
		std::string m_parameters;
	};

}}
#endif