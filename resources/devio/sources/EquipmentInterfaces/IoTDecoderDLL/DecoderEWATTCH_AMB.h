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

#ifndef _DecoderEWATTCH_AMB_h
#define _DecoderEWATTCH_AMB_h

#include "IDecoder.h"
#include "CommonMessage.h"

namespace DevIO { namespace IoT
{
	class DEVIO_IOT DecoderEWATTCH_AMB : public IDecoder
	{
	public:
		enum MessageKind
		{
			PeriodicData,
			EventData,
			StatusData = 16
		};

		enum ObjectTypePData
		{
			TempType,
			HumType = 4,
			CO2Type = 8,
			LumType = 16,
			PirType = 20
		};

		enum ObjectTypeSData
		{
			SnrType,
			FirmVersion = 2,
			BatterylevelType = 4,
			PeriodicityType = 8
		};

		enum SensorType
		{
			Ambience = 2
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
			Parameter<BYTE>  SignalLevel;
			Parameter<unsigned int> fcnt;
			Parameter<MessageKind>	Kind;
			Parameter<ObjectTypePData>	PData;
			Parameter<ObjectTypeSData>	SData;
			Parameter<SensorType>	SType;
			Parameter<double>	Temperature;
			Parameter<double>	Humidity;
			Parameter<double>	luminosity;
			Parameter<double>	CO2;
			Parameter<USHORT>	PayloadSize;
			Parameter<UINT>		IndexPresence;
			Parameter<UINT>		Periodicity;
			Parameter<std::string>	FirmWareVersion;
			unsigned short	usDataNumber;
			unsigned short	usBytePosition;
			Parameter<bool>	Presence;
			Parameter<byte>	Battery;
			virtual void setSnr(double aSnr,unsigned long aTime);
			virtual void setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime);
			virtual void setSeqNumber(unsigned int aSeqNumber,unsigned long aTime);
			virtual void setRssi(double aRssiValue,unsigned long aTime);
			virtual void setSignalLevel(BYTE aSignalLevel,unsigned long aTime);
			virtual void setFcnt(unsigned int aFcntValue,unsigned long aTime);
		};

		DecoderEWATTCH_AMB(IInterface *piInterface,std::string model,DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName,const std::string& intf);

		virtual void SendUnsollData(std::string parameter);
		virtual void SendUnsollRealTimeData(void){return ;}
		virtual bool DecodeMessage(const json_spirit::mArray& dataArray);
		virtual void DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink ,std::string Model="",bool isPayLoad=false,std::string deviceID="",bool OneDevice=false,std::string coeff="",std::set<byte> Slaves= std::set<byte>());
		virtual bool DecodeOneMessage(const std::string& type,const std::string& payload_cleartext,time_t& timestamp,CommonMsg& commonMsg);

	protected:
		MessageData lastValidMsgData;
		void setRecord(MessageData& msgData);
		void unsolicitedSend(MessageData& msgData,bool realunsoll=false);
		double	GetTemperature(byte first, byte second);
		double	GetHumidity(byte first);
		UINT	GetPeriod(byte first, byte second);
		bool	GetPresence(byte second);
		std::string GetVersione(byte first, byte second);
	};

}}
#endif
