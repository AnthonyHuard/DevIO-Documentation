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

#ifndef _DecoderElsys_h
#define _DecoderElsys_h

#include "IDecoder.h"
#include "CommonMessage.h"

namespace DevIO { namespace IoT
{
	class DEVIO_IOT DecoderElsys : public IDecoder
	{
		public:
		
			enum SType
			{
				TYPE_TEMP      = 1,
				TYPE_RH           , 
				TYPE_ACC          , 
				TYPE_LIGHT        , 
				TYPE_MOTION       , 
				TYPE_CO2          , 
				TYPE_VDD          , 
				TYPE_ANALOG1      ,
				TYPE_GPS          ,
				TYPE_PULSE1       ,
				TYPE_PULSE1_ABS   ,
				TYPE_EXT_TEMP1    ,
				TYPE_EXT_DIGITAL  ,
				TYPE_EXT_DISTANCE ,
				TYPE_ACC_MOTION   ,
				TYPE_IR_TEMP      ,
				TYPE_OCCUPANCY    ,
				TYPE_WATERLEAK    ,
				TYPE_GRIDEYE      ,
				TYPE_PRESSURE     ,
				TYPE_SOUND        ,
				TYPE_PULSE2       ,
				TYPE_PULSE2_ABS   ,
				TYPE_ANALOG2      ,
				TYPE_EXT_TEMP2    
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
				Parameter<double>	Temperature;
				Parameter<double>	ExtTemperature;
				Parameter<double>	IntTemperature;
				Parameter<double>	ExtTemp1;
				Parameter<double>	ExtTemp2;
				Parameter<double>	Sound;
				Parameter<double>	Pressure;
				Parameter<USHORT>	Humidity;
				Parameter<USHORT>	Motion;
				Parameter<USHORT>	AccMotion;
				Parameter<USHORT>	ExtWaterLeak;
				Parameter<USHORT>	CO2;
				Parameter<USHORT>	Luminosity;
				Parameter<USHORT>	Battery;
				Parameter<USHORT>	Analog1;
				Parameter<USHORT>	Analog2;
				Parameter<USHORT>	Pulse1;
				Parameter<USHORT>	Pulse2;
				Parameter<USHORT>	ExtDistance;
				Parameter<UINT>		Lat;
				Parameter<UINT>		Long;
				Parameter<UINT>		Pulse1ABS;
				Parameter<UINT>		Pulse2ABS;
				Parameter<byte>		Occupancy;
				Parameter<bool>		ExtDigital;
				Parameter<SHORT>	AccelerationX;
				Parameter<SHORT>	AccelerationY;
				Parameter<SHORT>	AccelerationZ;

				unsigned short	usDataNumber;
				virtual void setSnr(double aSnr,unsigned long aTime);
				virtual void setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime);
				virtual void setSeqNumber(unsigned int aSeqNumber,unsigned long aTime);
				virtual void setRssi(double aRssiValue,unsigned long aTime);
				virtual void setSignalLevel(BYTE aSignalLevel,unsigned long aTime);
				virtual void setFcnt(unsigned int aFcntValue,unsigned long aTime);
			};

			DecoderElsys(IInterface *piInterface,std::string model,DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName,const std::string& intf);

			virtual void SendUnsollData(std::string parameter);
			virtual void SendUnsollRealTimeData(void) {unsolicitedSend(lastValidMsgData,true);}
			virtual bool DecodeMessage(const json_spirit::mArray& dataArray);
			virtual void DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink ,std::string Model="",bool isPayLoad=false,std::string deviceID="",bool OneDevice=false,std::string coeff="",std::set<byte> Slaves= std::set<byte>());
			virtual bool DecodeOneMessage(const std::string& type,const std::string& payload_cleartext,time_t& timestamp,CommonMsg& commonMsg);
		protected:
			MessageData lastValidMsgData;
			void setRecord(MessageData& msgData);
			void unsolicitedSend(MessageData& msgData,bool realunsoll=false);
			double	GetTemperature(byte first, byte second);
			double	GetPressure(byte first ,byte second ,byte third ,byte fourth);
			SHORT	GetAcceleration(byte first);
			USHORT	GetUshortVar(byte first ,byte second);
		};

}}
#endif
