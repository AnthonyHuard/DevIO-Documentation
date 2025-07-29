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

#ifndef _DecoderGESOP_h
#define _DecoderGESOP_h

#include "IDecoder.h"
#include "CommonMessage.h"

namespace DevIO { namespace IoT {

	class DEVIO_IOT DecoderGESOP : public IDecoder
	{
		public:
			enum MessageKind
			{
				// Trame Kind 0x60 (commun CEGI 1 et CEGI 2)
				GESOP_60 = 0x60,
				// Trame Kind 0x61 (CEGI 1)
				// Trame Kind Ox61 (CEGI 2)
				GESOP_61 = 0x61,
				// Trame Kind =0x62 et 0x63(commun CEGI 1 et CEGI 2)
				GESOP_62 = 0x62,
				GESOP_63 = 0x63,
				// NKE - Trame Kind 0x71 (commun CEGI 1 et CEGI 2)
				GESOP_71 = 0x71,
				// NKE - Trame Kind 0x91 (commun CEGI 1 et CEGI 2)
				GESOP_91 = 0x91,
				// NKE -Trame Kind 0xB1 (CEGI 1)
				GESOP_B1 = 0xB1,
				// 0xD1, 0xF1 0x13 et 0x33 (commun CEGI 1 et CEGI 2):
				GESOP_D1 = 0xD1,
				GESOP_F1 = 0xF1,
				GESOP_13 = 0x13,
				GESOP_33 = 0x33,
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
					// common data
					template <typename T>
					struct CEGIDataVector : public std::vector<std::pair<Parameter<T>, unsigned short> > {};

					Parameter<MessageKind>  Kind;
					Parameter<bool> typeAnt;
					Parameter<bool> presAnt;
					Parameter<unsigned long> cumulStartDate;
					Parameter<unsigned long> cumulCurrentDate;
					Parameter<unsigned long> referenceDate;
					CEGIDataVector<unsigned int> vCounter;

					template <typename T>
					struct EventsDataVector : public std::vector<Parameter<T>> {};
					struct EventsData : public std::map<unsigned short, EventsDataVector<byte>> {};
					EventsData vEvents;

					// GESOP-CEGI-1
					Parameter<BYTE> typo;
					Parameter<bool> ve;
					Parameter<bool> vp;
					CEGIDataVector<bool> vE;
				
					// GESOP-CEGI-2
					Parameter<bool> gyroDelay;
					Parameter<bool> gyroAd;
					Parameter<bool> motorS;
					Parameter<bool> diMode;
					Parameter<bool> di;
					Parameter<bool> dmd;
					Parameter<bool> dml;
					Parameter<bool> rearm;
					Parameter<bool> dc;
					Parameter<bool> fc;
					Parameter<bool> dcGif;
					Parameter<bool> fcGif;
					Parameter<bool> pwr;
					Parameter<bool> battery;
					Parameter<bool> motor;
					Parameter<bool> suctionCup;
					Parameter<bool> gyro;

					unsigned short	usDataNumber;

					virtual void setSnr(double aSnr,unsigned long aTime);
					virtual void setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime);
					virtual void setSeqNumber(unsigned int aSeqNumber,unsigned long aTime);
					virtual void setRssi(double aRssiValue,unsigned long aTime);
					virtual void setSignalLevel(BYTE aSignalLevel,unsigned long aTime);
					virtual void setFcnt(unsigned int aFcntValue,unsigned long aTime);
			};

			DecoderGESOP(IInterface *piInterface,std::string model,DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName,const std::string& intf);

			virtual void SendUnsollData(std::string parameter);
			virtual void SendUnsollRealTimeData(void) {unsolicitedSend(lastValidMsgData,true);}
			virtual bool DecodeMessage(const json_spirit::mArray& dataArray);
			virtual void DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink ,std::string Model="",bool isPayLoad=false,std::string deviceID="",bool OneDevice=false,std::string coeff="",std::set<byte> Slaves= std::set<byte>());
			virtual bool DecodeOneMessage(const std::string& type,const std::string& payload_cleartext,time_t& timestamp,CommonMsg& commonMsg);

		protected:
			typedef MessageData::CEGIDataVector<bool> CEGIDataVectorBOOL;
			typedef MessageData::CEGIDataVector<unsigned int> CEGIDataVectorUINT;
			typedef MessageData::EventsDataVector<byte> CEGIDEventsVectorBYTE;
			typedef MessageData::EventsData CEGIDEventsMap;
			typedef std::pair<unsigned short, MessageData::EventsDataVector<byte>> CEGIDEventsPair;

			MessageData lastValidMsgData;
			void setRecord(MessageData& msgData);
			void unsolicitedSend(MessageData& msgData,bool realunsoll=false);

		private:	
			bool getGESOPDate();
			bool update(MessageData& msgData);
			unsigned long getx61Date(byte b1 ,byte b2 ,byte b3 ,byte b4, byte b5, byte b6);
			unsigned long getx62Date(byte b1 ,byte b2 ,byte b3 ,byte b4, byte b5);

			std::string m_model;
			unsigned long m_referenceDate;
			unsigned long m_cumulStartDate;
	};
}}
#endif