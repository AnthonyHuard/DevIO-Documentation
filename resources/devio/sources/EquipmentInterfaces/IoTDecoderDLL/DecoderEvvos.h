#ifndef _iotdecoders_decoderevvos_h_
#define _iotdecoders_decoderevvos_h_


#include "DecoderFactory.h"
#include "CommonMessage.h"

namespace DevIO { namespace IoT {

	class DEVIO_IOT DecoderEvvos : public IDecoder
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
			Parameter<BYTE>  SignalLevel;
			Parameter<unsigned int> fcnt;
			Parameter<byte> Kind;

			Parameter<unsigned int> ValueA;
			Parameter<unsigned int> ValueB;
			Parameter<unsigned short> ValueC;
			Parameter<byte> SettlingTime;
			Parameter<byte> FirmwareVersion;
			Parameter<byte> BatteryVoltageEvvos;
			Parameter<byte> TransmitRate;
			Parameter<byte> DeviceType;
			Parameter<bool> Resolution;
			Parameter<bool> CountingMode;

			Parameter<byte> TransmitInterval;
			Parameter<byte> BatteryIndicator;
			Parameter<unsigned short> Altitude;
			Parameter<byte> SatelliteNr;
			Parameter<float> Vdop;
			Parameter<float> Hdop;
			Parameter<double> Longitude;
			Parameter<double> Latitude;


			unsigned short	usDataNumber;

			virtual void setSnr(double aSnr,unsigned long aTime);
			virtual void setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime);
			virtual void setSeqNumber(unsigned int aSeqNumber,unsigned long aTime);
			virtual void setRssi(double aRssiValue,unsigned long aTime);
			virtual void setSignalLevel(BYTE aSignalLevel,unsigned long aTime);
			virtual void setFcnt(unsigned int aFcntValue,unsigned long aTime);
		};

		DecoderEvvos(IInterface*, const std::string&, DevIOAutoRequest<DEVIO_SRV_HISTORICAL>, const std::string&, const std::string& );
		virtual bool DecodeMessage(const json_spirit::mArray& dataArray);
		virtual bool DecodeOneMessage(const std::string& type,const std::string& payload_cleartext,time_t& timestamp,CommonMsg& commonMsg);
		virtual void SendUnsollData(std::string parameter);
		virtual void SendUnsollRealTimeData(void) { unsolicitedSend(lastValidMsgData, true); }
		virtual void DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink ,std::string Model="",bool isPayLoad=false,std::string deviceID="",bool OneDevice=false,std::string coeff="",std::set<byte> Slaves= std::set<byte>());

	protected:
		MessageData lastValidMsgData;
		void setRecord(MessageData& msgData);
		void unsolicitedSend(MessageData& msgData, bool realunsoll = false);


	};

}}

#endif // _iotdecoders_decoderevvos_h_
