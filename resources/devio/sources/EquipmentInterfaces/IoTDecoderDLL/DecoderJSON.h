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

#ifndef _DecoderJSON_h
#define _DecoderJSON_h

#include "IDecoder.h"
#include "CommonMessage.h"

namespace DevIO { namespace IoT
{

	class DEVIO_IOT DecoderJSON : public IDecoder
	{
		public:
			
			struct dataStruct
			{
				e_DEVIO_ObjectsClass type;
				_DEVIO_VALUE devioValue;
				Parameter<std::string> name;
				std::string strvalue;
			};

			class MessageData : public CommonMsg
			{
				public:
				MessageData()
				{
					HasTimestamp = false ;
				}
				void operator=(const MessageData& msgData);
				long Timestamp;
				bool HasTimestamp;
				std::vector<dataStruct> data;
			};

			DecoderJSON(IInterface *piInterface,std::string model,DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName,const std::string& intf);

			virtual bool DecodeMessage(const json_spirit::mArray& dataArray);
			virtual void SendUnsollData(std::string parameter) {return ;}
			virtual void SendUnsollRealTimeData(void) {return ;}
			virtual bool DecodeOneMessage(const std::string& type,const std::string& payload_cleartext,time_t& timestamp,CommonMsg& commonMsg);

		protected:
			MessageData lastValidMsgData;
			void setRecord(MessageData& msgData);
			void unsolicitedSend(MessageData& msgData,bool realunsoll=false);
	};

}}
#endif

