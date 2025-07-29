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

#ifndef _DecoderNexelec_h
#define _DecoderNexelec_h

#include "IDecoder.h"
#include "CommonMessage.h"
#include <boost\dynamic_bitset.hpp>

namespace DevIO { namespace IoT
{
	class DEVIO_IOT DecoderNexelec : public IDecoder
	{
		public:

			enum ProductType
			{
				InsafePilot = 3,
				InsafeCarbon = 4,
				InsafePilot_LoRa = 6,
				InsafeCarbon_LoRa = 7,
				Atmo_Lora = 0x0A,
				FEEL = 0xA9,
				RISE = 0xAA,
				MOVE = 0xAB,
				SIGN = 0xAD
			};

			class MessageData : public CommonMsg
			{
				public:
					MessageData(){	HasTimestamp = false ; usDataNumber = 0;}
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
					Parameter<unsigned int> port;
					Parameter<ProductType>  Product;
					Parameter<byte>  Kind;

					// NEXELEC_INSAFE_CARBON
					Parameter<USHORT> Conf_Delta_CO2;
					Parameter<USHORT> Conf_T_CO2_1;
					Parameter<USHORT> Conf_T_CO2_2;
					Parameter<USHORT> Product_Activation_Counter;
					Parameter<USHORT> Autocalibration_CO2;
					Parameter<USHORT> Altitude;
					Parameter<USHORT> Start_Time_Period1;
					Parameter<USHORT> Duration_Period1;
					Parameter<USHORT> Start_Time_Period2;
					Parameter<USHORT> Duration_Period2;
					Parameter<byte> Status_Year;
					Parameter<byte> Status_Month;
					Parameter<byte> Status_Day;
					Parameter<byte> Status_Hour;
					Parameter<byte> Status_Minute;

					Parameter<byte> Period1_Activate;
					Parameter<byte>	Period2_Activate;
					Parameter<bool>	T_CO2_1;
					Parameter<bool>	T_CO2_2;
					Parameter<bool> IsCO2Alerts;
					Parameter<bool> IsLedQAI;

					std::map<time_t, USHORT> CO2Map;

					// NEXELEC_INSAFE_PILOT	
					// Common data NEXELEC_INSAFE_PILOT && NEXELEC_INSAFE_CARBON ...
					Parameter<double> Humidity;
					Parameter<double> Temperature;
					Parameter<double> Conf_T_Temp1;
					Parameter<double> Conf_T_Temp2;
					Parameter<double> Conf_Delta_Temp;
					Parameter<double> Conf_Delta_Hum;
					Parameter<byte>	IAQ_GLOBAL;
					Parameter<byte>	IAQ_SRC;
					Parameter<byte>	IAQ_DRY;
					Parameter<byte>	IAQ_MOULD;
					Parameter<byte>	IAQ_DM;
					Parameter<byte>	HCI;
					Parameter<byte>	FRAME_INDEX;
					Parameter<byte>	Button;
					Parameter<byte> BatteryLevel;
					Parameter<byte> Conf_NFC_Status;
					Parameter<bool>	T_TH1;
					Parameter<bool>	T_TH2;
					Parameter<bool> HWStatus;
					Parameter<bool> IsNotifButton;
					Parameter<bool> IsRealTimeData;
					Parameter<bool> IsDatalog;
					Parameter<bool> IsTempAlerts;
					Parameter<bool> IsKeepalive;
					Parameter<bool> IsOrangeLED;
					Parameter<USHORT> Period;
					Parameter<USHORT> Conf_Meas_Period;
					Parameter<USHORT> Conf_Keepalive_Period;
					Parameter<USHORT> Conf_Datalog_Decimation;
					Parameter<USHORT> Conf_SW_Version;

					std::map<time_t, double> HumidityMap;
					std::map<time_t, double> TemperatureMap;

					// NEXELEC_FEEL && NEXELEC_RISE &&  NEXELEC_MOVE && NEXELEC_SIGN
					// Données périodiques
					Parameter<byte> RecordsNbr;
					Parameter<byte> RepNbr;
					//  Statut du produit
					Parameter<byte> PowerSource;
					Parameter<USHORT> BatteryVoltage;
					Parameter<byte>	SdStatus;
					Parameter<USHORT> CumulativeProductActivationTime;
					Parameter<byte> TimeSinceLastManualCalibration;
					Parameter<byte> AntiTearSensorStatus;
					// Configuration du produit
					Parameter<bool> CO2Enabled;
					Parameter<bool> COVEnabled;
					Parameter<bool> PIREnabled;
					Parameter<bool> MicrophoneEnabled;
					Parameter<bool> SDEnabled;
					Parameter<bool> AutomaticCalibrationEnabled;
					Parameter<USHORT> MediumCO2Threshold;
					Parameter<USHORT> HighCO2Threshold;
					Parameter<bool> LedEnabled;
					Parameter<bool> OrangeLEDEnabled;
					Parameter<bool> BuzzerEnabled;
					Parameter<bool> BuzzerConfirmationEnabled;
					Parameter<byte> LedBuzzerSource;
					Parameter<bool> ButtonNotificationEnabled;
					Parameter<bool> PeriodicalDataEnabled;
					Parameter<byte> DataTransmissionPeriod;
					Parameter<USHORT> DeltaCO2;
					Parameter<double>DeltaTemperature;
					Parameter<bool> HistoricalCO2DataEnabled;
					Parameter<bool> HistoricalTemperatureDataEnabled;
					Parameter<byte> ConfRecordsNbr;
					Parameter<byte> ConfRepNbr;
					Parameter<USHORT> TransmissionPeriodOfHistoricalMessage;
					Parameter<byte> NetworkJoinStatus;
					
					// NEXELEC_ATMO_LORA
					// Données périodiques
					Parameter<USHORT> Atmo_PM1;
					Parameter<USHORT> Atmo_PM2_5;
					Parameter<USHORT> Atmo_PM10;
					Parameter<FLOAT> Atmo_Temperature;
					Parameter<FLOAT> Atmo_Humidity;
					Parameter<USHORT> Atmo_Formaldehyde;
					Parameter<USHORT> Atmo_Pressure;
					Parameter<BYTE> Atmo_FrameIndex;
					//  Statut du produit
					Parameter<BYTE> Atmo_PMStatus;
					Parameter<BYTE>	Atmo_FormaldehydeStatus;
					Parameter<BYTE>	Atmo_PressureStatus;
					Parameter<BYTE>	Atmo_AccelerometerStatus;
					Parameter<bool>	Atmo_PendingJoin;
					Parameter<BYTE>	Atmo_ActivationTime;
					// Configuration du produit
					Parameter<bool>	Atmo_LEDEnabled;
					Parameter<BYTE>	Atmo_LEDFunction;
					Parameter<bool>	Atmo_IAQLevel;
					Parameter<bool>	Atmo_KeepAliveEnabled;
					Parameter<BYTE>	Atmo_NFCStatus;
					Parameter<BYTE>	Atmo_LoraRegion;
					Parameter<BYTE>	Atmo_KeepAlivePeriod;
					Parameter<USHORT> Atmo_CO2Low;
					Parameter<USHORT> Atmo_CO2High;
					
					// Common data NEXELEC_ATMO_LORA && NEXELEC_FEEL && NEXELEC_RISE &&  NEXELEC_MOVE && NEXELEC_SIGN
					// Données périodiques	
					Parameter<byte> ProductType;
					Parameter<USHORT> Luminosity;
					Parameter<USHORT> CO2;
					Parameter<USHORT> COV;
					Parameter<USHORT> AverageNoise;
					Parameter<USHORT> NoisePeak;
					Parameter<USHORT> OccupancyRate;
					Parameter<BYTE> HardwareVersion;
					Parameter<BYTE> SoftwareVersion;
					Parameter<byte>	IAQ_COV;
					Parameter<byte>	IAQ_CO2;
					Parameter<bool>	ButtonEnabled;
					//  Statut du produit
					Parameter<bool> HardwareStatus; 
					Parameter<BYTE> TempHumStatus;
					Parameter<BYTE> CO2Status;
					Parameter<BYTE> COVStatus;
					Parameter<BYTE>	PIRStatus;
					Parameter<BYTE>	MicrophoneStatus;
					Parameter<BYTE>	LuminosityStatus;
					// Configuration du produit
					Parameter<BYTE>	ReconfigurationSource;
					Parameter<BYTE>	ReconfigurationStatus;
					Parameter<BYTE>	MeasurePeriod;
					Parameter<BYTE>	Year;
					Parameter<BYTE>	Month;
					Parameter<BYTE>	Day;
					Parameter<BYTE>	Hour;
					Parameter<BYTE>	Minute;
					Parameter<BYTE>	NFCStatus;
					Parameter<BYTE>	LoraRegion;

					unsigned short	usDataNumber;

					virtual void setSnr(double aSnr,unsigned long aTime);
					virtual void setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime);
					virtual void setSeqNumber(unsigned int aSeqNumber,unsigned long aTime);
					virtual void setRssi(double aRssiValue,unsigned long aTime);
					virtual void setDownlinkAllowed(std::string aDownlinkAllowedStr, unsigned long aTime);
					virtual void setSignalLevel(BYTE aSignalLevel,unsigned long aTime);
					virtual void setFcnt(unsigned int aFcntValue,unsigned long aTime);
			};

			DecoderNexelec(IInterface *piInterface,std::string model,DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName,const std::string& intf);

			virtual void SendUnsollData(std::string parameter);
			virtual void SendUnsollRealTimeData(void){ unsolicitedSend(lastValidMsgData, true);}
			virtual bool DecodeMessage(const json_spirit::mArray& dataArray);
			virtual void DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink ,std::string Model="",bool isPayLoad=false,std::string deviceID="",bool OneDevice=false,std::string coeff="",std::set<byte> Slaves= std::set<byte>());
			virtual bool DecodeOneMessage(const std::string& type,const std::string& payload_cleartext,time_t& timestamp,CommonMsg& commonMsg);
			void DecodeInsafeCarbonMessage(std::vector<byte> data, MessageData& msgData);
			void DecodeInsafePilotMessage(std::vector<byte> data, MessageData& msgData);
			void DecodeAtmoLoraMessage(std::vector<byte> data, MessageData& msgData);
			void DecodeFEELRISEMOVESIGNMessage(std::vector<byte> data, MessageData& msgData);

		protected:
			MessageData lastValidMsgData;
			void setRecord(MessageData& msgData);
			void unsolicitedSend(MessageData& msgData,bool realunsoll=false);

		private:
			void DecodeAlertesTemp(std::vector<byte> data, MessageData& msgData);
			void DecodeButton(std::vector<byte> data, MessageData& msgData);
			void DecodeGeneralConfig(std::vector<byte> data, MessageData& msgData);
			void DecodeStatus(std::vector<byte> data, MessageData& msgData);
			bool  GetValueWithRangeOfBits(unsigned int offset, unsigned int size, unsigned int * value);
			float GetTemp(unsigned int value);
			float GetHum(unsigned int value);
			float GetAtmoHum(unsigned int value);
			float GetDeltaTemp(unsigned int value);

			std::string m_model;
			boost::dynamic_bitset<> databits;
		};
}}
#endif