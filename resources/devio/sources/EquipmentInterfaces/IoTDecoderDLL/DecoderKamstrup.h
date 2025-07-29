//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2019					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _DecoderKamstrup_h
#define _DecoderKamstrup_h

#include "IDecoder.h"
#include "CommonMessage.h"
#include <boost\dynamic_bitset.hpp>

namespace DevIO { namespace IoT
{

	class DEVIO_IOT DecoderKamstrup : public IDecoder
	{
		public:

			typedef std::map<std::string, byte> CMI4140Units;
			static const CMI4140Units cmi4140Units;

			enum MessageKind
			{
				MinFlow,
				MaxFlow,
				MinMaxFlow,
				MaxFlowMinWATemp,
				MaxFlowMinWMaxATemp,
				MinMaxFlowMinWMaxMinATemp = 0x07,
				Cmi4140Standard = 0x15,
				Cmi4140Compact,
				Cmi4140JSON,
				Cmi4140Scheduled, // Scheduled
				Cmi4140ScheduledExtended, // Scheduled
				Cmi4140Combined, // Scheduled
				Cmi4140HeatIntelligence, // Scheduled
				LongTPLheader = 0x72,
				NoTPLheader = 0x78,
				ShortTPLheader = 0x7A,
				ClockMessage = 0xFA,
			};

			class MessageData:public CommonMsg
			{
				public:
				MessageData(){ HasTimestamp = false ; usDataNumber = 0;}

				void operator=(const MessageData& msgData);

				long Timestamp;
				bool HasTimestamp;
				Parameter<double> SNR;
				Parameter<LinkQuality> LinkQuality;
				Parameter<unsigned long> SeqNumber;
				Parameter<double> RSSI;
				Parameter<BYTE>  SignalLevel;
				Parameter<unsigned int> fcnt;
				Parameter<MessageKind>  Kind;
				Parameter<bool> log;
				Parameter<byte> units;
				Parameter<byte> scaling;
				Parameter<double> targetVolume;
				Parameter<double> minFlow;
				Parameter<double> maxFlow;
				Parameter<unsigned short> minWTemp;
				Parameter<unsigned short> minATemp;
				Parameter<unsigned short> maxATemp;
				Parameter<unsigned short> batteryLifetime;
				Parameter<bool> burst;
				Parameter<bool> leak;
				Parameter<bool> reverse;
				Parameter<bool> dry;

				Parameter<unsigned int> meterID;
				// cmi4140
				Parameter<std::string> unitsDescription;
				Parameter<std::string> sMeterID;
				Parameter<unsigned int> errorFlags;
				Parameter<unsigned long> meterTime;
				Parameter<unsigned long> currentMeterTime;
				Parameter<byte> errorFlag1;
				Parameter<byte> errorFlag2;
				Parameter<byte> errorFlag3;
				Parameter<byte> errorFlag4;
				Parameter<byte> errorFlag5;
				Parameter<byte> errorFlag6;
				Parameter<byte> errorFlag7;
				Parameter<byte> errorFlag8;
				Parameter<double> fwTemp;
				Parameter<double> rtTemp;
				Parameter<double> flow;
				Parameter<double> power;
				Parameter<double> volume;
				Parameter<double> energyConsumption;
				Parameter<double> energyE8;
				Parameter<double> energyE9;
				Parameter<double> coolingEnergy;
				Parameter<double> heatEnergy;
				// OMS Lorawan WM
				Parameter<unsigned short> manufacturerID;
				Parameter<unsigned short> infoWaterMeterFull;
				Parameter<unsigned short> InfoColdWaterMeter;
				Parameter<unsigned short> infoWaterMeterFullAggregated;
				Parameter<unsigned long long> acousticNoise;
				Parameter<unsigned short> acousticNoiseLastDay;
				Parameter<double> volumeFlowMaximum;
				Parameter<double> volumeFlowMinimum;
				Parameter<double> flowTemperatureMinimum;
				Parameter<double> flowTemperatureMaximum;
				Parameter<byte> version;
				Parameter<byte> deviceType;
				Parameter<byte> aceessNo;
				Parameter<byte> status;
				Parameter<byte> keyVersion;
				Parameter<unsigned int> messageCounter;
				Parameter<unsigned int> moduleTypeConfigNumber;

				Parameter<bool> tamper;
				Parameter<bool> lowBattery;
				Parameter<bool> lowAmbientTemperature;
				Parameter<bool> highAmbientTemperature;
				Parameter<bool> flowAboveQ4;
				Parameter<bool> ultrasonicInterruption;
				Parameter<bool> noConsumption;
				Parameter<bool> hardwareFailure;

				Parameter<unsigned short> batteryCapacity;

				unsigned short usDataNumber;

				template <typename T>
				struct PeriodicData : public std::map<time_t, Parameter<T>> {};
				PeriodicData<double> periodicVolume;

				virtual void setSnr(double aSnr,unsigned long aTime);
				virtual void setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime);
				virtual void setSeqNumber(unsigned int aSeqNumber,unsigned long aTime);
				virtual void setRssi(double aRssiValue,unsigned long aTime);
				virtual void setSignalLevel(BYTE aSignalLevel,unsigned long aTime);
				virtual void setFcnt(unsigned int aFcntValue,unsigned long aTime);
			};

			DecoderKamstrup(IInterface *piInterface,std::string model,DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName,const std::string& intf, const std::string& parametres);

			virtual bool DecodeMessage(const json_spirit::mArray& dataArray);
			virtual void SendUnsollData(std::string parameter);
			virtual void SendUnsollRealTimeData(void) {unsolicitedSend(lastValidMsgData,true);}
			virtual void DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink ,std::string Model="",bool isPayLoad=false,std::string deviceID="",bool OneDevice=false,std::string coeff="",std::set<byte> Slaves= std::set<byte>());
			virtual bool DecodeOneMessage(const std::string& type,const std::string& payload_cleartext,time_t& timestamp,CommonMsg& commonMsg);
			virtual bool decodeCmi4140(const std::string& type, const std::string& payload_cleartext, time_t& timestamp, CommonMsg& commonMsg);
			virtual bool decodeOmsLorawanWaterMeter(const std::string& type, const std::string& payload_cleartext, time_t& timestamp, CommonMsg& commonMsg);

		private:
			typedef MessageData::PeriodicData<double> PeriodicDataMapVolume;

			MessageData lastValidMsgData;
			void setRecord(const MessageData& msgData);
			void unsolicitedSend(MessageData& msgData,bool realunsoll=false);
			void getDeviceInfo();
			void periodicVolume(MessageData& msgData, double volume, time_t time);
			bool ccmDescryptor(const std::string& nonce, const std::string& associatedData, const std::string& cmacMsg, const std::string& encryptedByte, std::string& decryptedByte);
			bool ctrDescryptor(byte& cnt, const std::string& encryptedByte, std::string& keyByte, std::string & payload_decryptedText);
			bool ctrDescryptorWithSeqNumber(byte& cnt, const std::string& encryptedByte, std::string& keyByte, std::string & payload_decryptedText, unsigned long & aSeqNumber);
			bool ctrVerifyCRC16(const std::string& decryptedByte, boost::uint16_t decryptedByteCrc_16);
			bool getValueWithRangeOfBits(unsigned int offset, unsigned int size, unsigned int* value);
			bool ctrVerifyTag();

			double targetVolume_V1(byte first, byte second, byte third, byte fourth, byte scaling);
			double interpretedFlow(double inValue, byte scaling);
			double messageEnergy(byte B0, byte B1, byte B2, byte B3, byte B4, byte B5);
			double messageVolume(byte B0, byte B1, byte B2, byte B3, byte B4);
			double messagePower(byte B0, byte B1, byte B2);
			double messagePower2(byte B0, byte B1, byte scaling);
			double messageFlow(byte B0, byte B1, byte B2);
			double messageFlow2(byte B0, byte B1, byte scaling);
			double messageTemperature(byte B0, byte B1, byte B2);
			double messageTemperature2(byte B0, byte B1);
			double messageEnergyE3(byte B0, byte B1, byte B2, byte B3, byte B4, byte B5, byte B6, byte B7);
			double messageFlowTemperature(byte B0, byte B1);

			std::string messageMeterId(byte B0, byte B1, byte B2, byte B3);
			std::string decodeDataDCBA(UINT uiValue);
			std::string decodeDataBA(USHORT usValue);

			unsigned long messageDateTimeTypeF(const std::string& data);
			unsigned long messageDateTimeTypeG(const std::string& data);
			unsigned long messageDateTimeTypeJ(const std::string& data);

			std::string hexToASCII(const std::string& hex);
			time_t toMidnightTime(time_t in);

			std::string m_parametres;
			std::string m_device;

			unsigned int m_identificationNumber;
			unsigned short m_manufacturerID;
			byte m_version;
			byte m_deviceType;

			boost::dynamic_bitset<> databits;
	};
}}
#endif

