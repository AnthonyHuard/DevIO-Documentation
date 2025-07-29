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

#ifndef _DecoderMbusDiehl_h
#define _DecoderMbusDiehl_h

#include "IDecoder.h"
#include "CommonMessage.h"

namespace DevIO {
	namespace IoT
	{
		class DEVIO_IOT DecoderMbusDiehl : public IDecoder
		{
		public:

			class MessageData : public CommonMsg
			{
			public:
				MessageData() { HasTimestamp = false; usDataNumber = 0; }
				void operator=(const MessageData& msgData);
				long Timestamp;
				bool HasTimestamp;
				Parameter<double> SNR;
				Parameter<LinkQuality> LinkQuality;
				Parameter<unsigned long> SeqNumber;
				Parameter<double> RSSI;
				Parameter<BYTE>  SignalLevel;
				Parameter<unsigned int> fcnt;
				Parameter<unsigned int> port;
				//M-BUS
				Parameter<BYTE> Kind;
				Parameter<double> Energy;
				Parameter<double> CoolingEnergy;
				Parameter<double> Volume;
				Parameter<double> Power;
				Parameter<double> Flow;
				Parameter<double> ForwardTemp;
				Parameter<double> ReturnTemp;
				//DIEHL
				Parameter<unsigned int> MeterId;
				Parameter<unsigned short> MeterManufacturer;
				Parameter<BYTE> MeterVersion;
				Parameter<BYTE> DeviceType;
				Parameter<BYTE> ErrorFlags;
				//ITRON
				Parameter<unsigned int> SerialNumber;
				Parameter<USHORT> ErrorFlags2;

				
				unsigned short	usDataNumber;

				virtual void setSnr(double aSnr, unsigned long aTime);
				virtual void setLinkQuality(IDecoder::LinkQuality aLnkQuality, unsigned long aTime);
				virtual void setSeqNumber(unsigned int aSeqNumber, unsigned long aTime);
				virtual void setRssi(double aRssiValue, unsigned long aTime);
				virtual void setSignalLevel(BYTE aSignalLevel, unsigned long aTime);
				virtual void setFcnt(unsigned int aFcntValue, unsigned long aTime);
				virtual void setPort(unsigned int aFcntValue, unsigned long aTime);
			};

			DecoderMbusDiehl(IInterface *piInterface, std::string model, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName, const std::string& intf);

			virtual void SendUnsollData(std::string parameter);
			virtual void SendUnsollRealTimeData(void) { unsolicitedSend(lastValidMsgData, true); }
			virtual bool DecodeMessage(const json_spirit::mArray& dataArray);
			virtual void DataDiscovery(DevIO::kit::DiscoveredBloc &bloc, DevIO::kit::DiscoveredHistorical &histo, DevIO::kit::DiscoveredBloc &blocDownlink, bool isFr, bool &isblocDownlink, std::string Model = "", bool isPayLoad = false, std::string deviceID = "", bool OneDevice = false, std::string coeff = "", std::set<byte> Slaves = std::set<byte>());
			virtual bool DecodeOneMessage(const std::string& type, const std::string& payload_cleartext, time_t& timestamp, CommonMsg& commonMsg);
		protected:
			MessageData lastValidMsgData;
			void setRecord(MessageData& msgData);
			void unsolicitedSend(MessageData& msgData, bool realunsoll = false);
			double messageEnergy(byte B0, byte B1, byte B2, byte B3, byte B4, byte B5);
			double messageCoolingEnergy(byte B0, byte B1, byte B2, byte B3, byte B4, byte B5 , byte B6, byte B7);
			double messageVolume(byte B0, byte B1, byte B2, byte B3, byte B4);
			double messagePower(byte B0, byte B1, byte B2);
			double messageFlow(byte B0, byte B1, byte B2);
			double messageTemperature(byte B1, byte B2);

		private:

			std::string m_model;
		};
	}
}
#endif