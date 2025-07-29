//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2022					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _DecoderSOFREL_IoT_SENSOR_h
#define _DecoderSOFREL_IoT_SENSOR_h

#include "IDecoder.h"
#include "CommonMessage.h"

#include <boost\dynamic_bitset.hpp>

namespace DevIO { namespace IoT
{
	class DEVIO_IOT DecoderSOFREL_IoT_SENSOR : public IDecoder
	{
		public:

			enum MessageKind
			{
				KeepAlive = 0x01,
				Alarm = 0x10,
				Data = 0x20,
				Configuration = 0x30,
			};

			class MessageData : public CommonMsg
			{
				public:
				MessageData(){	HasTimestamp = false ; usDataNumber = 0;}
				void operator=(const MessageData& msgData);
				long Timestamp;
				bool HasTimestamp;
				Parameter<MessageKind>  Kind;
				Parameter<double> SNR;
				Parameter<LinkQuality> LinkQuality;
				Parameter<unsigned long> SeqNumber;
				Parameter<double> RSSI;
				Parameter<BYTE>  SignalLevel;
				Parameter<unsigned int> fcnt;
				Parameter<bool> HashAlarm;
				// KEEP ALIVE
				Parameter<byte> MajorSoftwareVersion;
				Parameter<byte> MinorSoftwareVersion;
				Parameter<byte> RevisionSoftwareVersion;
				Parameter<byte> MajorSBSFUVersion;
				Parameter<byte> MinorSBSFUVersion;
				Parameter<byte> RevisionSBSFUVersion;
				Parameter<byte> MajorStackBleutoothVersion;
				Parameter<byte> MinorStackBleutoothVersion;
				Parameter<byte> RevisionStackBleutoothVersion;
				Parameter<byte> BatteryLevel;
				Parameter<bool> RAMError;
				Parameter<bool> BatteryError;
				Parameter<bool> BluetoothCommError;
				Parameter<bool> LoRaWANCommError;
				Parameter<bool> TemperatureSensorError; 
				Parameter<bool> HumSensorError;
				Parameter<bool> AccelerometerError;
				Parameter<bool> WatchdogError; 
				Parameter<bool> Co2Error;
				Parameter<bool> ExternalFlashMemoryError;
				Parameter<bool> InternalFlashMemoryError;
				Parameter<bool> SleepMode;
				Parameter<double> ReferenceTemp;
				Parameter<double> TrameRevisionNumber;
				// ERROR
				Parameter<bool> LowBattery;
				Parameter<bool> TempHighThreshold;
				Parameter<bool> TempLowThreshold;
				Parameter<bool> HRHighThreshold;
				Parameter<bool> HRLowThreshold;
				Parameter<bool> Co2HighThreshold;
				Parameter<bool> Co2LowThreshold;
				Parameter<bool> MotionDetection;
				// CONF
				Parameter<unsigned short> BatteryThreshold;
				Parameter<double> TempHighThresholdValue;
				Parameter<double> TempLowThresholdValue;
				Parameter<float> TempHysteresis;
				Parameter<bool> TempActivation;
				Parameter<bool> TempAlarmActivation;
				Parameter<unsigned short> HRHighThresholdValue;
				Parameter<unsigned short> HRLowThresholdValue;
				Parameter<unsigned short> HRHysteresis;
				Parameter<bool> HRActivation;
				Parameter<bool> HRAlarmActivation;
				Parameter<unsigned short> Co2HighThresholdValue;
				Parameter<unsigned short> Co2AverageThresholdValue;
				Parameter<unsigned short> Co2Hysteresis;
				Parameter<bool> Co2Activation;
				Parameter<bool> Co2AlarmActivation;
				Parameter<bool> Co2LedActivation;
				Parameter<bool> MotionActivation;
				Parameter<bool> MotionAlarmActivation;
				Parameter<byte> MajorHardwareVersion;
				Parameter<byte> MinorHardwareVersion;
				Parameter<byte> RevisionHardwareVersion;
				Parameter<double> BleutoothRevisionNumber;
				Parameter<byte> MeasurePeriod;
				Parameter<bool> AlarmsAcknowlegment;
				Parameter<bool> EnablingTimeChange;
				Parameter<bool> DefaultTime;
				Parameter<unsigned short> CommunicationPeriod;
				Parameter<unsigned int> PairingFrequency;
				Parameter<unsigned short> WeghthingFactor;
				Parameter<bool> LoraAppnonce;
				// DATA
				template <typename T>
				struct PeriodicData : public std::map<time_t,Parameter<T>> {};
				PeriodicData<double> periodicTemp;
				PeriodicData<unsigned short> periodicHum;
				PeriodicData<unsigned short> periodicCO2;
				Parameter<unsigned short> TransmissionPriod;

				unsigned short	usDataNumber;

				virtual void setSnr(double aSnr,unsigned long aTime);
				virtual void setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime);
				virtual void setSeqNumber(unsigned int aSeqNumber,unsigned long aTime);
				virtual void setRssi(double aRssiValue,unsigned long aTime);
				virtual void setSignalLevel(BYTE aSignalLevel,unsigned long aTime);
				virtual void setFcnt(unsigned int aFcntValue,unsigned long aTime);
			};

			DecoderSOFREL_IoT_SENSOR(IInterface *piInterface,std::string model,DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName,const std::string& intf, const std::string& parametres);

			virtual void SendUnsollData(std::string parameter);
			virtual void SendUnsollRealTimeData(void) {unsolicitedSend(lastValidMsgData,true);}
			virtual bool DecodeMessage(const json_spirit::mArray& dataArray);
			virtual void DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink ,std::string Model="",bool isPayLoad=false,std::string deviceID="",bool OneDevice=false,std::string coeff="",std::set<byte> Slaves= std::set<byte>());
			virtual bool DecodeOneMessage(const std::string& type,const std::string& payload_cleartext,time_t& timestamp,CommonMsg& commonMsg);

		protected:
			MessageData lastValidMsgData;
			typedef MessageData::PeriodicData<double> PeriodicDataMapTemp;
			typedef MessageData::PeriodicData<unsigned short> PeriodicDataMapHum;
			typedef MessageData::PeriodicData<unsigned short> PeriodicDataMapCO2;

			void setRecord(MessageData& msgData);
			void unsolicitedSend(MessageData& msgData,bool realunsoll=false);
			void periodicTemp(MessageData& msgData, time_t time, unsigned short& measurementOffset);
			void periodicHum(MessageData& msgData, time_t time, unsigned short& measurementOffset);
			void periodicCO2(MessageData& msgData, time_t time, unsigned short& measurementOffset);

		private:
			bool uplinkKeepAlive(std::vector<byte>& data, MessageData& msgData, unsigned int length, unsigned int& currentOctet);
			bool uplinkAlarm(std::vector<byte>& data, MessageData& msgData, unsigned int length, unsigned int& currentOctet);
			bool uplinkData(std::vector<byte>& data, MessageData& msgData, unsigned int length, unsigned int& currentOctet);
			bool uplinkConfiguration(std::vector<byte>& data, MessageData& msgData, unsigned int length, unsigned int& currentOctet);
			bool cmacHashEncryption(std::string& cleartext, std::string hash, std::string& key);
			bool getValueWithRangeOfBits(unsigned int offset, unsigned int size, unsigned int * value);

			std::string m_model;
			std::string m_parametres;
			boost::dynamic_bitset<> databits;
	};
}}
#endif