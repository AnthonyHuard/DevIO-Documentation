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

#ifndef _DecoderSENSUS_h
#define _DecoderSENSUS_h

#include "IDecoder.h"
#include "CommonMessage.h"

namespace DevIO { namespace IoT
{
	class DEVIO_IOT DecoderSENSUS : public IDecoder
	{
		public:
		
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
				Parameter<BYTE> configurationStatus;
				Parameter<BYTE> resetCause; 
				Parameter<BYTE> batteryStatus; 
				Parameter<USHORT> errorCode;
				Parameter<USHORT> intervalTimer;
				Parameter<float> forwardTemp;
				Parameter<float> returnTemp;
				Parameter<float> power;
				Parameter<float> flow;
				Parameter<float> differentTemp; 
				Parameter<unsigned int> moduleSerialNbr;
				Parameter<unsigned int> moduleModelNbr;
				Parameter<unsigned int> meterSerialNbr;
				Parameter<int> energy;
				Parameter<int> volume;
				Parameter<int> energyCooling;
				Parameter<std::string> firmwareVersion;
				Parameter<std::string> firmwareRevision; 
				Parameter<bool> isEnergy;
				Parameter<bool> isVolume;
				Parameter<bool> isPower;
				Parameter<bool> isFlow;
				Parameter<bool> isForwardTemp;
				Parameter<bool> isReturnTemp;
				Parameter<bool> isDifferentTemp;
				Parameter<bool> isMeterSerialNbr;
				Parameter<bool> isErrorCode;
				Parameter<bool> isEnergyCooling;
				Parameter<bool> unknownCommand;
				unsigned short	usDataNumber;

				virtual void setSnr(double aSnr,unsigned long aTime);
				virtual void setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime);
				virtual void setSeqNumber(unsigned int aSeqNumber,unsigned long aTime);
				virtual void setRssi(double aRssiValue,unsigned long aTime);
				virtual void setDownlinkAllowed(std::string aDownlinkAllowedStr, unsigned long aTime);
				virtual void setSignalLevel(BYTE aSignalLevel,unsigned long aTime);
				virtual void setFcnt(unsigned int aFcntValue,unsigned long aTime);
				virtual void setPort(unsigned int aFcntValue,unsigned long aTime);
			};

			DecoderSENSUS(IInterface *piInterface,std::string model,DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName,const std::string& intf);

			virtual void SendUnsollData(std::string parameter);
			virtual void SendUnsollRealTimeData(void) {unsolicitedSend(lastValidMsgData,true);}
			virtual bool DecodeMessage(const json_spirit::mArray& dataArray);
			virtual void DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink ,std::string Model="",bool isPayLoad=false,std::string deviceID="",bool OneDevice=false,std::string coeff="",std::set<byte> Slaves= std::set<byte>());
			virtual bool DecodeOneMessage(const std::string& type,const std::string& payload_cleartext,time_t& timestamp,CommonMsg& commonMsg);
		protected:
			MessageData lastValidMsgData;
			void setRecord(MessageData& msgData);
			void unsolicitedSend(MessageData& msgData,bool realunsoll=false);

		private:
			std::string getVersion(byte first, byte second);
			std::string getRevision(byte first, byte second, byte third, byte fourth);

			void defaultMessage(std::vector<byte>& data, MessageData& msgData);
			unsigned int messageflipForMSB (byte first, byte second, byte third, byte fourth);
			int messageSigned(byte first, byte second, byte third, byte fourth);
			float messageFloatIEEE754(byte first, byte second, byte third, byte fourth);
			float messageTemperature(byte first, byte second, byte third, byte fourth);
			float messageTemperature(byte first, byte second);
			
			std::string m_model;
		};
}}
#endif