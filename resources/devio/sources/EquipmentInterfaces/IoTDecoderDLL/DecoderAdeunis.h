//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2018					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _DecoderAdeunis_h
#define _DecoderAdeunis_h

#include "IDecoder.h"
#include "CommonMessage.h"

namespace DevIO { namespace IoT
{
	class DEVIO_IOT DecoderAdeunis : public IDecoder
	{
		public:
			enum MessageKind
			{
				ConfFrame1			= 0x10, // 16
				ConfFrame2			= 0x11, // 17
				ConfFrame3			= 0x12, // 18
				ConfFrame4			= 0x13, // 19
				ConfFrame5			= 0x14, // 20
				DigitalInConfFrame	= 0x1F, // 31
				NetworkConfFrame	= 0x20, // 32
				FrameWriteAck		= 0x2F, // 47
				FrameLife			= 0x30, // 48
				AnswerFrame			= 0x31, // 49
				ResponseSetRegFrame	= 0x33, // 51
				LoraAlertessage		= 0x36, // 54
				SoftwareVersion		= 0X37, // 55
				DryContactsDataFrame= 0x40, // 64
				AnalogDataFrame		= 0x42, // 66
				DataFrame			= 0x43, // 67
				PeriodicDataModbus	= 0x44, // 68
				AlarmModbus			= 0x45, // 69
				PeriodicPulseSingle = 0x46, // 70
				AlarmPulse			= 0x47, // 71
				PeriodicDataTic		= 0x49, // 73 
				AlarmTic			= 0x4A, // 76
				PeriodicDataComfort	= 0x4C, // 74
				AlarmTempHum		= 0x4D, // 77
				AlarmLuminosity		= 0x50, // 80
				AlarmTOR1			= 0x51, // 81
				AlarmTOR2			= 0x52, // 82
				PeriodicDataDeltaP	= 0x53, // 83
				AlarmDeltaP			= 0x54, // 84
				PeriodicData0_10	= 0x55, // 85
				Alarm0_10			= 0x56, // 86
				PeriodicDataTempV3	= 0x57, // 87
				AlarmTemp			= 0x58, // 88
				TimeCounter			= 0x59, // 89
				PeriodicPulseA		= 0x5a, // 90
				PeriodicPulseB		= 0x5b, // 91
				PeriodicDataMotion	= 0x5c, // 92
				AlarmPresence		= 0x5d, // 93
				FrameReadResponse	= 0x5e, // 94
				PeriodicDataModbus2	= 0x5f, // 95
				PeriodicDataModbus3	= 0x60, // 96
				PeriodicDataModbus4	= 0x61, // 97
				PeriodicDataModbus5	= 0x62, // 98
				PeriodicDataModbus6	= 0x63, // 99
			};

			typedef std::vector<Parameter<byte>> RegisterList;
			class MessageData : public CommonMsg
			{
				public:
				MessageData(){	HasTimestamp = false ; usDataNumber = 0;}
				void operator=(const MessageData& msgData);
				long Timestamp;
				bool HasTimestamp;

				// Common Data
				Parameter<LinkQuality> LinkQuality;
				Parameter<unsigned long> SeqNumber;
				Parameter<MessageKind>  Kind;
				Parameter<BYTE>  SignalLevel;
				Parameter<double> SNR;
				Parameter<double> RSSI;
				Parameter<bool> DownlinkAllowed;
				Parameter<bool>  Config;
				Parameter<bool>  HWError;
				Parameter<bool>  FrameTimestamp;
				Parameter<unsigned short> FrameCounter;
				Parameter<unsigned int> fcnt;
				Parameter<unsigned int> PeriodFrameLife;	 // registre 300
				Parameter<byte> OperatingMode;				 // registre 306

				// Common Data MODEL_ADEUNIS_DRY_CONTACTS_V2 & MODEL_ADEUNIS_COMFORT_V2 & MODEL_ADEUNIS_TEMP_V4
				Parameter<bool> AlertCode;
				Parameter<unsigned int> DownPeriod;			 // registre 307
				Parameter<byte> AppVersionMaj;
				Parameter<byte> AppVersionMin;
				Parameter<byte> AppVersionPatch;
				Parameter<byte> RtuVersionMaj;
				Parameter<byte> RtuVersionMin;
				Parameter<byte> RtuVersionPatch;

				// Common Data  ADEUNIS_TEMP & ADEUNIS_DRY_CONTACTS & ADEUNIS_COMFORT & ADEUNIS_MODBUS & ADEUNIS_ANALOG
				Parameter<bool>  Battery;

				// Common Data  ADEUNIS_TEMP & ADEUNIS_DRY_CONTACTS & ADEUNIS_ANALOG & ADEUNIS_MOTION
				Parameter<unsigned int> PeriodSensorData;	 // registre 301
				Parameter<byte> RepNbr;						 // registre 202

				// Common Data  ADEUNIS_TEMP & ADEUNIS_TIC & ADEUNIS_COMFORT & ADEUNIS MODBUS
				// registre 320 pour ADEUNIS_TIC & ADEUNIS MODBUS.
				// registre 332 pour ADEUNIS_TEMP.
				// registre 321 pour ADEUNIS_COMFORT & MOTION.
				Parameter<unsigned int> AcquisitionPeriod; 

				// Common Data ADEUNIS_DRY_CONTACTS & ADEUNIS_COMFORT & ADEUNIS_MOTION
				Parameter<bool> CurrentStateTOR1;
				Parameter<bool> CurrentStateTOR2;
				Parameter<bool> PreviousStateTOR1;
				Parameter<bool> PreviousStateTOR2;

				// Common Data ADEUNIS_COMFORT & ADEUNIS_MOTION
				Parameter<unsigned int> GlobalCounterTOR1;
				Parameter<unsigned int> GlobalCounterTOR2;
				Parameter<unsigned int> InstantCounterTOR1;
				Parameter<unsigned int> InstantCounterTOR2;

				// ADEUNIS_TEMP Data (17 données)
				//  Probe 1 = Interior
				//  Probe 2 = Exterior
				Parameter<bool> LowIntTemp;
				Parameter<bool> HighIntTemp;
				Parameter<bool> LowExtTemp;
				Parameter<bool> HighExtTemp;
				Parameter<float> LowThresholdExtCapteur;	// registre 322
				Parameter<float> HighThresholdExtCapteur;	// registre 324
				Parameter<float> LowThresholdIntCapteur;	// registre 330
				Parameter<float> HighThresholdIntCapteur;	// registre 328
				Parameter<float> HysteresisLowIntSensor;	// registre 327
				Parameter<float> HysteresisHighIntSensor;	// registre 325
				Parameter<float> HysteresisLowExtSensor;	// registre 331
				Parameter<float> HysteresisHighExtSensor;	// registre 329
				Parameter<float> IntTemp;
				Parameter<float> ExtTemp;
				Parameter<unsigned short> IntSensorId;
				Parameter<unsigned short> ExtSensorId;
				Parameter<byte> SSamplingFactor;			// registre 333

				// ADEUNIS_TEMP_V3 Data
				Parameter<bool> TwoChannels;
				Parameter<bool> AlarmLowIntTemp;
				Parameter<bool> AlarmHighIntTemp;
				Parameter<float> AlarmIntTemp;
				Parameter<bool> AlarmLowExtTemp;
				Parameter<bool> AlarmHighExtTemp;
				Parameter<float> AlarmExtTemp;
				Parameter<unsigned short> RedundantData;	// registre 323
				template <typename T>
				struct PeriodicDataVector : public std::vector<std::pair<Parameter<T>, int> > {};
				PeriodicDataVector<float> PeriodicDataInt;
				PeriodicDataVector<float> PeriodicDataExt;

				// ADEUNIS_DELTA_P Data
				Parameter<unsigned short> ScansNbr0_0;	// registre 322
				Parameter<unsigned int> AcquisitionPeriod0_10;	// registre 323
				Parameter<unsigned short> BackupNbr0_10;	// registre 324
				PeriodicDataVector<float> PeriodicDataDeltaP;
				PeriodicDataVector<float> PeriodicData0_10;
				Parameter<bool> AlarmHighDeltaP;
				Parameter<float> AlarmDeltaP;
				Parameter<bool> AlarmHigh0_10;
				Parameter<float> Alarm0_10;

				// ADEUNIS_PULSE
				Parameter<byte> ProductMode; // s306
				Parameter<byte> DebouncePeriod; // s322
				Parameter<unsigned short> FlowPeriod; // s325
				Parameter<unsigned short> OverflowThresholdA; // s326 
				Parameter<unsigned short> OverflowThresholdB; // s327
				Parameter<unsigned short> LeakThresholdA; // s328
				Parameter<unsigned short> LeakThresholdB; // s329
				Parameter<unsigned short> RegularFlowNbrA; // s330
				Parameter<unsigned short> RegularFlowNbrB; // s331
				Parameter<byte> FraudScanPeriod1; // s332
				Parameter<byte> FraudScanAlarmNbr1; // s333
				Parameter<byte> FraudScanPeriod2; // s334
				Parameter<byte> FraudScanAlarmNbr2; // s335
				Parameter<byte> RedundantDataPulse; // s340
				Parameter<bool> AlarmOverflowA;
				Parameter<bool> AlarmOverflowB;
				Parameter<bool> AlarmFraudA;
				Parameter<bool> AlarmFraudB;
				Parameter<bool> AlarmLeakA;
				Parameter<bool> AlarmLeakB;
				Parameter<unsigned short> MaxFlowA;
				Parameter<unsigned short> MaxFlowB;
				Parameter<unsigned short> MinFlowA;
				Parameter<unsigned short> MinFlowB;
				Parameter<unsigned short> AlarmFlowA;
				Parameter<unsigned short> AlarmFlowB;
				PeriodicDataVector<unsigned int> PeriodicDataCounterA;
				PeriodicDataVector<unsigned int> PeriodicDataCounterB;

				// ADEUNIS_DRY_CONTACTS Data (17 données)
				Parameter<byte> TypeTOR1;
				Parameter<byte> TypeTOR2;
				Parameter<byte> TypeTOR3;
				Parameter<byte> TypeTOR4;
				Parameter<byte> CustodyPeriodTOR1;
				Parameter<byte> CustodyPeriodTOR2;
				Parameter<byte> CustodyPeriodTOR3;
				Parameter<byte> CustodyPeriodTOR4;
				Parameter<bool>  CmdOutput;
				Parameter<bool> CurrentStateTOR3;
				Parameter<bool> CurrentStateTOR4;
				Parameter<bool> PreviousStateTOR3;
				Parameter<bool> PreviousStateTOR4;
				Parameter<unsigned int> InfosTOR1;
				Parameter<unsigned int> InfosTOR2;
				Parameter<unsigned int> InfosTOR3;
				Parameter<unsigned int> InfosTOR4;

				// Common Data ADEUNIS_TIC & COMFORT & MODBUS
				Parameter<bool> ErrConfig;
				Parameter<bool>  Mode;
				Parameter<bool>  ADR;
				Parameter<unsigned int> IssuePeriod;		// registre 301

				// Common Data DEUNIS_COMFORT & MOTION
				Parameter<unsigned short> BackupNbr;
				Parameter<unsigned short> ScansNbr;

				// ADEUNIS_TIC Data (4 données)
				Parameter<bool> ErrTic;
				Parameter<std::string>	AlarmLabel;
				Parameter<std::string>	AlarmValue;
				Parameter<byte> AlarmSending;

				// ADEUNIS_COMFORT Data (9 données)
				Parameter<bool> HumidityAlarm;
				Parameter<bool> TemperatureAlarm;
				Parameter<double>  Temperature;
				Parameter<double>  Humidity;
				Parameter<unsigned int> BackupPeriod;
				std::map<time_t, double> TemperatureMap;
				std::map<time_t, double> HumidityMap;

				// ADEUNIS_MODBUS Data
				Parameter<bool> ErrRead;
				Parameter<unsigned int> ExtSupplyTime;
				Parameter<byte> DownFrameCode;
				Parameter<byte> RequestStatus;
				Parameter<byte> BusType;
				Parameter<byte> StopBits;
				Parameter<byte> Parity;
				Parameter<byte> BaudRate;
				RegisterList regs;

				// ADEUNIS_ANALOG Data
				Parameter<byte>  ConfSensorA;
				Parameter<byte>  ConfSensorB;
				Parameter<byte> WaitingPeriodA;
				Parameter<byte> WaitingPeriodB;
				Parameter<byte> AlarmTORA;
				Parameter<byte> AlarmTORB;
				Parameter<byte> AlarmThresholdA;
				Parameter<byte> AlarmThresholdB;
				Parameter<unsigned int> HighThresholdA;  // registre 324
				Parameter<unsigned int> HighHysteresisA; // registre 325
				Parameter<unsigned int> LowThresholdA;   // registre 326
				Parameter<unsigned int> LowHysteresisA;  // registre 327
				Parameter<unsigned int> HighThresholdB;  // registre 328
				Parameter<unsigned int> HighHysteresisB; // registre 329
				Parameter<unsigned int> LowThresholdB;   // registre 330
				Parameter<unsigned int> LowHysteresisB;  // registre 331
				Parameter<unsigned int> ValueSensorA;
				Parameter<unsigned int> ValueSensorB;

				// ADEUNIS_MOTION
				Parameter<bool> AppFlag1;
				Parameter<bool >PresenceState;
				Parameter<bool >AlarmDetectedPresence;
				Parameter<bool >AlarmHighLuminosity;
				Parameter<unsigned int> InhibitionTime; // registre 322
				// registre 380
				Parameter<byte> DebounceDurationIn1;
				Parameter<byte> EventTypeIn1;
				// registre 382
				Parameter<byte> DebounceDurationIn2;
				Parameter<byte> EventTypeIn2;
				Parameter<unsigned short> ThresholdIn1; // registre 381
				Parameter<unsigned short> ThresholdIn2; // registre 383
				Parameter<unsigned short> AlarmPresence;
				Parameter<unsigned short> AlarmLuminosity;
				PeriodicDataVector<unsigned short> PeriodicDataPresence;
				PeriodicDataVector<unsigned short> PeriodicDataLum;

				struct TICField {
					Parameter<unsigned short> shortField;
					Parameter<unsigned long> longField;
					Parameter<float> floatField;
					Parameter<std::string> stringField;
				};
				typedef std::map<size_t, TICField> EFieldMap;
				EFieldMap TicFields;

				unsigned short usDataNumber;
				virtual void setSnr(double aSnr,unsigned long aTime);
				virtual void setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime);
				virtual void setSeqNumber(unsigned int aSeqNumber,unsigned long aTime);
				virtual void setRssi(double aRssiValue,unsigned long aTime);
				virtual void setDownlinkAllowed(std::string aDownlinkAllowedStr, unsigned long aTime);
				virtual void setSignalLevel(BYTE aSignalLevel,unsigned long aTime);
				virtual void setFcnt(unsigned int aFcntValue,unsigned long aTime);
			};

			DecoderAdeunis(IInterface *piInterface, std::string model, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName, const std::string& intf);

			virtual bool DecodeMessage(const json_spirit::mArray& dataArray);
			virtual void SendUnsollData(std::string parameter);
			virtual void SendUnsollRealTimeData(void) { unsolicitedSend(lastValidMsgData, true); }
			virtual void DataDiscovery(DevIO::kit::DiscoveredBloc &bloc, DevIO::kit::DiscoveredHistorical &histo, DevIO::kit::DiscoveredBloc &blocDownlink, bool isFr, bool &isblocDownlink, std::string Model = "", bool isPayLoad = false, std::string deviceID = "", bool OneDevice = false, std::string coeff="", std::set<byte> Slaves= std::set<byte>());
			virtual bool DecodeOneMessage(const std::string& type, const std::string& payload_cleartext, time_t& timestamp, CommonMsg& commonMsg);

		protected:
			typedef MessageData::PeriodicDataVector<float> PeriodicDataVectorFloat;
			typedef MessageData::PeriodicDataVector<unsigned int> PeriodicDataVectorUInt;
			typedef MessageData::PeriodicDataVector<unsigned short> PeriodicDataVectorUShort;

			struct TICFormat {
				TICFormat() : asciiLength(0) {}
				TICFormat(const std::string& f) : format(f), asciiLength(0){}
				TICFormat(const std::string& f, unsigned short l) : format(f), asciiLength(l){}
				std::string format;
				unsigned short asciiLength;
			};
			typedef std::vector<TICFormat> FormatList;

			MessageData lastValidMsgData;
			void setRecord(MessageData& msgData);
			void unsolicitedSend(MessageData& msgData,bool realunsoll=false);	
			unsigned short	GetFrameCounter(byte first);
			unsigned short	GetSensorId(byte first);
			unsigned int	GetTransmitPeriod(byte first, byte second);
			unsigned int	GetIssuePeriod(byte first, byte second, byte third, byte fourth);
			// --- ADEUNIS_TIC
			unsigned int	GetAcquisitionPeriodTic(byte first, byte second, byte third);
			// --- ADEUNIS_COMFORT
			unsigned short	GetAcquisitionPeriodComfort(byte first, byte second);
			unsigned int	GetTransmitPeriodComfort(byte first, byte second);
			unsigned int	GetIssuePeriodComfort(byte first, byte second, unsigned int s320);
			unsigned int	GetBackupPeriodComfort(byte first, byte second, unsigned short s321);
			// --- ADEUNIS_MODBUS
			unsigned int	GetPeriodModbus(byte first, byte second);
			// --- ADEUNIS_TEMP
			unsigned int	GetAcquisitionPeriodTemp(byte first, byte second);

			float GetThreshold(byte first, byte second);
			float GetHysteresis(byte first);
			bool GetLowTemp(byte first);
			bool GetHighTemp(byte first);
			byte GetTypeTOR(byte first);
			byte GetPeriodeGarde(byte first);

			static bool decodeModelAdeunisTic(const std::string& model, FormatList& formatList, std::string& endianness);
			FormatList m_ticFormatList;
			std::string m_ticEndianness;

		private:
			void getPeriodConfig();
			void getAnalogConfig(); // --- ADEUNIS_ANALOG
			unsigned int GetAnalogValue(byte first, byte second, byte third, byte configChannel);
			
			bool decodAddress(const std::string& dataAddress, USHORT& byteNumber, MessageKind& kind);
			bool productConfigurationx10(std::vector<byte>& data, MessageData& msgData); 
			bool productConfigurationx11(std::vector<byte>& data, MessageData& msgData); 
			bool productConfigurationx12(std::vector<byte>& data, MessageData& msgData); 
			bool productConfigurationx13(std::vector<byte>& data, MessageData& msgData); 
			bool productConfigurationx14(std::vector<byte>& data, MessageData& msgData); 
			bool networkConfiguration(std::vector<byte>& data, MessageData& msgData);

			std::string m_model;
			unsigned int m_acPeriod;
			unsigned short m_backupNbr;
			unsigned short m_scansNbr;
			unsigned int m_acPeriod0_10;
			unsigned short m_backupNbr0_10;
			unsigned short m_scansNbr0_10;
			byte m_configSensorA; // --- ADEUNIS_ANALOG
			byte m_configSensorB;
			std::string m_device;
	};
}}
#endif