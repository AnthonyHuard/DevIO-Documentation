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

#ifdef _MSC_VER
#pragma warning( disable : 4244 4275 4786 4251)
#endif

#include "DecoderSmilioAction.h"
#include "Skiply.h"
#include <DevIOKitValue.h>
#include <DevIoKitMemory.h>

#include <boost/assign.hpp>

namespace DevIO {
	namespace IoT {

#define COPY_FIELD(f) do { if( msgData.f.validAndNewerThan(f) ) { if( !f.valid()) usDataNumber += 1; f = msgData.f ; } } while(0)
		void DecoderSmilioAction::MessageData::operator=(const MessageData& msgData)
		{
			if (msgData.HasTimestamp && (msgData.Timestamp > Timestamp))
			{
				Timestamp = msgData.Timestamp;
				HasTimestamp = msgData.HasTimestamp;
			}

			// Common Data
			COPY_FIELD(SNR);
			COPY_FIELD(LinkQuality);
			COPY_FIELD(SeqNumber);
			COPY_FIELD(RSSI);
			COPY_FIELD(SignalLevel);
			COPY_FIELD(fcnt);
			// Default Message Data
			COPY_FIELD(Kind);
			COPY_FIELD(Battery_Idle);
			COPY_FIELD(Battery_Tx);
			COPY_FIELD(Counter1);
			COPY_FIELD(Counter2);
			COPY_FIELD(Counter3);
			COPY_FIELD(Counter4);
			COPY_FIELD(Counter5);
			COPY_FIELD(Button1);
			COPY_FIELD(Button2);
			COPY_FIELD(Button3);
			COPY_FIELD(Button4);
			COPY_FIELD(Button5);
			if (msgData.lastButton1.validAndNewerThan(lastButton1))
			{
				lastButton1 = msgData.lastButton1;
			}
			if (msgData.lastButton2.validAndNewerThan(lastButton2))
			{
				lastButton2 = msgData.lastButton2;
			}
			if (msgData.lastButton3.validAndNewerThan(lastButton3))
			{
				lastButton3 = msgData.lastButton3;
			}
			if (msgData.lastButton4.validAndNewerThan(lastButton4))
			{
				lastButton4 = msgData.lastButton4;
			}
			if (msgData.lastButton5.validAndNewerThan(lastButton5))
			{
				lastButton5= msgData.lastButton5;
			}
			COPY_FIELD(MagneticBadge);
			COPY_FIELD(EnteredCode);
			if (msgData.PreviousCode.validAndNewerThan(PreviousCode))
			{
				PreviousCode = msgData.PreviousCode;
			}
			COPY_FIELD(R_CFG_dtx);
			COPY_FIELD(R_CFG_tpb);
			COPY_FIELD(R_CFG_tpbq);
			COPY_FIELD(R_CFG_csc);
			COPY_FIELD(R_CFG_eat);
			COPY_FIELD(R_CFG_rnm);
			COPY_FIELD(R_CFG_Lwf);
			COPY_FIELD(R_CFG_a);
			COPY_FIELD(R_CFG_b);
			COPY_FIELD(R_CFG_c);
			COPY_FIELD(R_CFG_d);
			COPY_FIELD(R_CFG_e);
		}
		//////////////////////////////////////////////////////////////////////////////////////////////
		DecoderSmilioAction::DecoderSmilioAction(IInterface *piInterface, std::string model, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName, const std::string& intf)
			: IDecoder(piInterface, model, historicalRequest, serverName, intf)
			, m_model(model)
		{
		}

		void DecoderSmilioAction::MessageData::setSnr(double aSNR, unsigned long aTime)
		{
			this->SNR = makeParameter(aSNR, (long)aTime);
			this->usDataNumber++;
		}

		void DecoderSmilioAction::MessageData::setRssi(double aRssiValue, unsigned long aTime)
		{
			this->RSSI = makeParameter(aRssiValue, (long)aTime);
			this->usDataNumber++;
		}

		void DecoderSmilioAction::MessageData::setLinkQuality(IDecoder::LinkQuality aLnkQuality, unsigned long aTime)
		{
			this->LinkQuality = makeParameter(aLnkQuality, (long)aTime, DEVIO_DATA_BYTE);
			this->usDataNumber++;
		}

		void DecoderSmilioAction::MessageData::setSeqNumber(unsigned int aSeqNumber, unsigned long aTime)
		{
			this->SeqNumber = makeParameter((unsigned long)aSeqNumber, (long)aTime);
			this->usDataNumber++;
		}

		void DecoderSmilioAction::MessageData::setSignalLevel(BYTE aSignalLevel, unsigned long aTime)
		{
			this->SignalLevel = makeParameter(aSignalLevel, (long)aTime);
			this->usDataNumber++;
		}

		void DecoderSmilioAction::MessageData::setFcnt(unsigned int aFcntValue, unsigned long aTime)
		{
			this->fcnt = makeParameter(aFcntValue, (long)aTime);
			this->usDataNumber++;
		}

		void DecoderSmilioAction::MessageData::setPort(unsigned int aPortValue, unsigned long aTime)
		{
			this->port = makeParameter(aPortValue, (long)aTime);
			//this->usDataNumber++;
		}
		time_t DecoderSmilioAction::toMinuteTime(time_t in)
		{
			struct tm sTime = *localtime(&in);
			sTime.tm_sec = 0;
			return mktime(&sTime);
		}
		bool DecoderSmilioAction::DecodeOneMessage(const std::string& type, const std::string& payload_cleartext, time_t& timestamp, CommonMsg& commonMsg)
		{
			MessageData& msgData = static_cast<MessageData&>(commonMsg);
			if (type == "uplink" && payload_cleartext.length() > 0 && timestamp)
			{
				msgData.Timestamp = timestamp;
				msgData.HasTimestamp = true;
				//Data
				std::vector<byte> data = HexStringToBytes(payload_cleartext);
				if (data.size() > 0)
				{
					byte Kind = (byte)data[0];
					msgData.Kind = makeParameter(Kind, msgData.Timestamp);
					msgData.usDataNumber += 1;
				}
				if((msgData.Kind == 0x01)&& data.size() >= 6 )//KeepAlive
				{ 
					USHORT Battery = data[1] * 0x100 + data[2];
					msgData.Battery_Idle = makeParameter(Battery, msgData.Timestamp);
					msgData.usDataNumber += 1;
					Battery = data[3] * 0x100 + data[4];
					msgData.Battery_Tx = makeParameter(Battery, msgData.Timestamp);
					msgData.usDataNumber += 1;
				}
				else if ((msgData.Kind == 0x02) && data.size() >= 11) //Normal Data Frame
				{
					USHORT counter1 = data[1] * 0x100 + data[2];
					msgData.Counter1 = makeParameter(counter1, msgData.Timestamp);
					msgData.usDataNumber += 1;
					USHORT counter2 = data[3] * 0x100 + data[4];
					msgData.Counter2 = makeParameter(counter2, msgData.Timestamp);
					msgData.usDataNumber += 1;
					USHORT counter3 = data[5] * 0x100 + data[6];
					msgData.Counter3 = makeParameter(counter3, msgData.Timestamp);
					msgData.usDataNumber += 1;
					USHORT counter4 = data[7] * 0x100 + data[8];
					msgData.Counter4 = makeParameter(counter4, msgData.Timestamp);
					msgData.usDataNumber += 1;
					USHORT counter5 = data[9] * 0x100 + data[10];
					msgData.Counter5 = makeParameter(counter5, msgData.Timestamp);
					msgData.usDataNumber += 1;
					if ((counter1 <= 1) && (counter2 <= 1) && (counter3 <= 1) && (counter4 <= 1) && (counter5 <= 1))
					{
						msgData.Button1 = makeParameter((counter1!=0) ? true:false, msgData.Timestamp);
						msgData.usDataNumber += 1;
						msgData.Button2 = makeParameter((counter2 != 0) ? true : false, msgData.Timestamp);
						msgData.usDataNumber += 1;
						msgData.Button3 = makeParameter((counter3 != 0) ? true : false, msgData.Timestamp);
						msgData.usDataNumber += 1;
						msgData.Button4 = makeParameter((counter4 != 0) ? true : false, msgData.Timestamp);
						msgData.usDataNumber += 1;
						msgData.Button5 = makeParameter((counter5 != 0) ? true : false, msgData.Timestamp);
						msgData.usDataNumber += 1;
					}
				}
				else if ((msgData.Kind == 0x03) && data.size() >= 11) //Magnetic Badge
				{
					msgData.MagneticBadge  = makeParameter( true , msgData.Timestamp);
					msgData.usDataNumber += 1;
					USHORT counter1 = data[1] * 0x100 + data[2];
					msgData.Counter1 = makeParameter(counter1, msgData.Timestamp);
					msgData.usDataNumber += 1;
					USHORT counter2 = data[3] * 0x100 + data[4];
					msgData.Counter2 = makeParameter(counter2, msgData.Timestamp);
					msgData.usDataNumber += 1;
					USHORT counter3 = data[5] * 0x100 + data[6];
					msgData.Counter3 = makeParameter(counter3, msgData.Timestamp);
					msgData.usDataNumber += 1;
					USHORT counter4 = data[7] * 0x100 + data[8];
					msgData.Counter4 = makeParameter(counter4, msgData.Timestamp);
					msgData.usDataNumber += 1;
					USHORT counter5 = data[9] * 0x100 + data[10];
					msgData.Counter5 = makeParameter(counter5, msgData.Timestamp);
					msgData.usDataNumber += 1;
					/*if ((counter1 <= 1) && (counter2 <= 1) && (counter3 <= 1) && (counter4 <= 1) && (counter5 <= 1))
					{
						msgData.Button1 = makeParameter((counter1 != 0) ? true : false, msgData.Timestamp);
						msgData.usDataNumber += 1;
						msgData.Button2 = makeParameter((counter2 != 0) ? true : false, msgData.Timestamp);
						msgData.usDataNumber += 1;
						msgData.Button3 = makeParameter((counter3 != 0) ? true : false, msgData.Timestamp);
						msgData.usDataNumber += 1;
						msgData.Button4 = makeParameter((counter4 != 0) ? true : false, msgData.Timestamp);
						msgData.usDataNumber += 1;
						msgData.Button5 = makeParameter((counter5 != 0) ? true : false, msgData.Timestamp);
						msgData.usDataNumber += 1;
					}*/
				}
				else if ((msgData.Kind == 0x04) && data.size() >= 8) //Config Read
				{
					BYTE UU = data[1];
					msgData.R_CFG_csc = makeParameter( ((UU & 0x10) != 0) ? true : false, msgData.Timestamp);
					msgData.R_CFG_eat = makeParameter((BYTE)(UU & 0x0F), msgData.Timestamp);
					msgData.usDataNumber += 2;
					USHORT VVVV = data[2] * 0x100 + data[3];
					msgData.R_CFG_a = makeParameter( ((VVVV & 0x8000) != 0) ? true : false, msgData.Timestamp);
					msgData.R_CFG_b = makeParameter( ((VVVV & 0x4000) != 0) ? true : false, msgData.Timestamp);
					msgData.R_CFG_c = makeParameter( ((VVVV & 0x2000) != 0) ? true : false, msgData.Timestamp);
					msgData.R_CFG_d = makeParameter( ((VVVV & 0x1000) != 0) ? true : false, msgData.Timestamp);
					msgData.R_CFG_e = makeParameter( ((VVVV & 0x0800) != 0) ? true : false, msgData.Timestamp);
					msgData.R_CFG_dtx = makeParameter((USHORT) (VVVV & 0x07FF ) , msgData.Timestamp);
					msgData.usDataNumber += 6;
					BYTE WW = data[4];
					msgData.R_CFG_tpb = makeParameter(WW, msgData.Timestamp);
					msgData.usDataNumber += 1;
					BYTE XX = data[5];
					msgData.R_CFG_rnm = makeParameter(XX, msgData.Timestamp);
					msgData.usDataNumber += 1;
					BYTE YZ = data[6];
					msgData.R_CFG_Lwf = makeParameter(YZ, msgData.Timestamp);
					msgData.usDataNumber += 1;
					BYTE TT = data[7];
					msgData.R_CFG_tpbq = makeParameter(TT, msgData.Timestamp);
					msgData.usDataNumber += 1;
				}
				else if ((msgData.Kind == 0x40) && data.size() >= 11) //Mode Pulse
				{
					USHORT counter1 = data[1] * 0x100 + data[2];			
					USHORT counter2 = data[3] * 0x100 + data[4];		
					USHORT counter3 = data[5] * 0x100 + data[6];	
					USHORT counter4 = data[7] * 0x100 + data[8];	
					USHORT counter5 = data[9] * 0x100 + data[10];	
					if ((counter1 <= 1) && (counter2 <= 1) && (counter3 <= 1) && (counter4 <= 1) && (counter5 <= 1))
					{
						msgData.Button1 = makeParameter((counter1 != 0) ? true : false, msgData.Timestamp);
						msgData.usDataNumber += 1;
						msgData.Button2 = makeParameter((counter2 != 0) ? true : false, msgData.Timestamp);
						msgData.usDataNumber += 1;
						msgData.Button3 = makeParameter((counter3 != 0) ? true : false, msgData.Timestamp);
						msgData.usDataNumber += 1;
						msgData.Button4 = makeParameter((counter4 != 0) ? true : false, msgData.Timestamp);
						msgData.usDataNumber += 1;
						msgData.Button5 = makeParameter((counter5 != 0) ? true : false, msgData.Timestamp);
						msgData.usDataNumber += 1;
					}
				}
				else if ( ((msgData.Kind == 0x10)||(msgData.Kind == 0x30)||(msgData.Kind == 0x11)||(msgData.Kind == 0x13)||(msgData.Kind == 0x31)||(msgData.Kind == 0x33))
					&& data.size() >= 10) //mode CODE
				{
					ULONG MinuteTime = toMinuteTime(timestamp);
					BYTE Xa = BYTE(data[0] >> 4);
					BYTE Xb = BYTE(data[0] & 0x0F);
					BYTE TT = data[1]; //temps de saisi on ignore
					USHORT YYYY = data[2] * 0x100 + data[3]; //temps en minutes entre les 2 codes. 
					//les codes sont sous une représentation décimal ou bien FFFFFF (si non saisi)
					//code précédent
					INT BBBBBB = (data[4] >> 4) * 100000 + (data[4] & 0x0F) * 10000 + (data[5] >> 4) * 1000 + (data[5] & 0x0F) * 100 + (data[6] >> 4) * 10 + (data[6] & 0x0F) ;
					if (data[4] == 0xFF)
						BBBBBB = 0xFFFFFF;
					//code en cours
					INT AAAAAA = (data[7] >> 4) * 100000 + (data[7] & 0x0F) * 10000 + (data[8] >> 4) * 1000 + (data[8] & 0x0F) * 100 + (data[9] >> 4) * 10 + (data[9] & 0x0F);
					if (data[7] == 0xFF)
						AAAAAA = 0xFFFFFF;
					//si le code n'a pas été badgé (acquitté) alors envoi en négatif 
					if (Xa == 0x01) // without ack
					{
						msgData.EnteredCode = makeParameter(-AAAAAA, msgData.Timestamp);
						msgData.usDataNumber += 1;
					}
					else if (Xa == 0x03)//with ack
					{
						msgData.EnteredCode = makeParameter(AAAAAA, msgData.Timestamp);
						msgData.MagneticBadge = makeParameter(true, msgData.Timestamp);
						msgData.usDataNumber += 2;
					}
					if((Xb == 0x01) && (YYYY != 0))
					{
						msgData.PreviousCode = makeParameter(-BBBBBB, (msgData.Timestamp- YYYY*60));
						msgData.usDataNumber += 1;
					}
					else if((Xb == 0x03) && (YYYY != 0))
					{
						msgData.PreviousCode = makeParameter(BBBBBB, (msgData.Timestamp - YYYY * 60));
						msgData.usDataNumber += 1;
					}
					if((BBBBBB != 0xFFFFFF) && (Xb!=0x00) && (YYYY!=0))
					{
						char szBuffer[256];
						sprintf(szBuffer,"%d", BBBBBB);
						std::string buffer = std::string(szBuffer);
						std::size_t found = buffer.find("1");
						if (found != std::string::npos)
							msgData.lastButton1 = makeParameter(true, (MinuteTime - YYYY * 60));
						else
							msgData.lastButton1 = makeParameter(false, (MinuteTime - YYYY * 60));
						found = buffer.find("2");
						if (found != std::string::npos)
							msgData.lastButton2 = makeParameter(true, (MinuteTime - YYYY * 60));
						else
							msgData.lastButton2 = makeParameter(false, (MinuteTime - YYYY * 60));
						found = buffer.find("3");
						if (found != std::string::npos)
							msgData.lastButton3 = makeParameter(true, (MinuteTime - YYYY * 60));
						else
							msgData.lastButton3 = makeParameter(false, (MinuteTime - YYYY * 60));
						found = buffer.find("4");
						if (found != std::string::npos)
							msgData.lastButton4 = makeParameter(true, (MinuteTime - YYYY * 60));
						else
							msgData.lastButton4 = makeParameter(false, (MinuteTime - YYYY * 60));
						found = buffer.find("5");
						if (found != std::string::npos)
							msgData.lastButton5 = makeParameter(true, (MinuteTime - YYYY * 60));
						else
							msgData.lastButton5 = makeParameter(false, (MinuteTime - YYYY * 60));

					}
					if (AAAAAA != 0xFFFFFF)
					{
						char szBuffer[256];
						sprintf(szBuffer, "%d", AAAAAA);
						std::string buffer = std::string(szBuffer);
						std::size_t found = buffer.find("1");
						if (found != std::string::npos)
							msgData.Button1 = makeParameter(true, MinuteTime);
						else
							msgData.Button1 = makeParameter(false, MinuteTime);
						found = buffer.find("2");
						if (found != std::string::npos)
							msgData.Button2 = makeParameter(true, MinuteTime);
						else
							msgData.Button2 = makeParameter(false, MinuteTime);
						found = buffer.find("3");
						if (found != std::string::npos)
							msgData.Button3 = makeParameter(true, MinuteTime);
						else
							msgData.Button3 = makeParameter(false, MinuteTime);
						found = buffer.find("4");
						if (found != std::string::npos)
							msgData.Button4 = makeParameter(true, MinuteTime);
						else
							msgData.Button4 = makeParameter(false, MinuteTime);
						found = buffer.find("5");
						if (found != std::string::npos)
							msgData.Button5 = makeParameter(true, MinuteTime);
						else
							msgData.Button5 = makeParameter(false, MinuteTime);
					}

				}

			}
			return true;
		}

		bool DecoderSmilioAction::DecodeMessage(const json_spirit::mArray& dataArray)
		{
			for (unsigned short i = dataArray.size(); i-- > 0; )
			{
				if (dataArray[i].type() != json_spirit::obj_type)
					return false;

				MessageData msgData;
				json_spirit::mObject obj = dataArray[i].get_obj();


				m_piInterface->PrepareDecode(obj, this, msgData);

				if (msgData.usDataNumber > 0 && msgData.HasTimestamp)
				{
					lastValidMsgData = msgData; // Sauvegarder le dernier historique valide temporairement
					long lastSampleDate = 0;
					std::string sLastSampledate(m_historicalRequest->sHistorical.achIEContext); // date (TimeStamp) de l'échantillon le plus récent dans le context
					if (StringToValue<long>(m_historicalRequest->sHistorical.achIEContext, lastSampleDate))
					{
						if (lastSampleDate < msgData.Timestamp)
						{
							strcpy(m_historicalRequest->sHistorical.achIEContext, ValueToString<long>(msgData.Timestamp).c_str());
							setRecord(msgData);
						}
					}
					else
					{
						strcpy(m_historicalRequest->sHistorical.achIEContext, ValueToString<long>(msgData.Timestamp).c_str());
						setRecord(msgData);
					}
				}

				if (i == 0) //Dernier Echantillon
				{
					if (lastValidMsgData.usDataNumber > 0 && lastValidMsgData.HasTimestamp)
						unsolicitedSend(lastValidMsgData); //Dernier Historique ----> Envoyer unsolicitedRead du dernier historique valide
				}
			}
			return true;
		}

		void DecoderSmilioAction::setRecord(MessageData& msgData)
		{
			_DEVIO_HISTO_RECORD sRecord;
			memset(&sRecord, 0, sizeof(sRecord));
			sRecord.usState = DEVIO_OK;
			

			for (int i = 0; i < m_historicalRequest->usNumberOfData; i++)
			{
				sRecord.sTime.ulTimeT = (ULONG)msgData.Timestamp;
				sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
				DEVIO_SRV_OBJECT& object = m_historicalRequest->sObject[i];
				std::string blocAddress;
				std::string fullAddress;
				std::string dataAddress;
				std::string deviceId;

				if (DecodeTools::tokenizeItemAddress((PSZ)object.aucAddress, blocAddress, fullAddress, dataAddress, deviceId))
				{
					DevIO::kit::AutoValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);

					strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), blocAddress.c_str());
					strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), fullAddress.c_str());
					sRecord.usObjectType = object.usType;
					sRecord.usState = DEVIO_NO_OK;

					if (boost::iequals(dataAddress, ADD_SNR) && msgData.SNR.valid())
					{
						sRecord.usState = devioValue << msgData.SNR;
					}
					else if (boost::iequals(dataAddress, ADD_LNK_QUALITY) && msgData.LinkQuality.valid())
					{
						sRecord.usState = devioValue << msgData.LinkQuality;
					}
					else if (boost::iequals(dataAddress, ADD_SEQUENCE_NUMBER) && msgData.SeqNumber.valid())
					{
						sRecord.usState = devioValue << msgData.SeqNumber;
					}
					else if (boost::iequals(dataAddress, ADD_RSSI) && msgData.RSSI.valid())
					{
						sRecord.usState = devioValue << msgData.RSSI;
					}
					else if (boost::iequals(dataAddress, ADD_SIGNAL_LEVEL) && msgData.SignalLevel.valid())
					{
						sRecord.usState = devioValue << msgData.SignalLevel;
					}
					else if (boost::iequals(dataAddress, ADD_FCNT) && msgData.fcnt.valid())
					{
						sRecord.usState = devioValue << msgData.fcnt;
					}
					else if (boost::iequals(dataAddress, ADD_SMILIO_KIND) && msgData.Kind.valid())
					{
						sRecord.usState = devioValue << msgData.Kind;
					}
					else if (boost::iequals(dataAddress, ADD_SMILIO_Battery_Idle) && msgData.Battery_Idle.valid())
					{
						sRecord.usState = devioValue << msgData.Battery_Idle;
					}
					else if (boost::iequals(dataAddress, ADD_SMILIO_Battery_Tx) && msgData.Battery_Tx.valid())
					{
						sRecord.usState = devioValue << msgData.Battery_Tx;
					}
					else if (boost::iequals(dataAddress, ADD_SMILIO_Counter1) && msgData.Counter1.valid())
					{
						sRecord.usState = devioValue << msgData.Counter1;
					}
					else if (boost::iequals(dataAddress, ADD_SMILIO_Counter2) && msgData.Counter2.valid())
					{
						sRecord.usState = devioValue << msgData.Counter2;
					}
					else if (boost::iequals(dataAddress, ADD_SMILIO_Counter3) && msgData.Counter3.valid())
					{
						sRecord.usState = devioValue << msgData.Counter3;
					}
					else if (boost::iequals(dataAddress, ADD_SMILIO_Counter4) && msgData.Counter4.valid())
					{
						sRecord.usState = devioValue << msgData.Counter4;
					}
					else if (boost::iequals(dataAddress, ADD_SMILIO_Counter5) && msgData.Counter5.valid())
					{
						sRecord.usState = devioValue << msgData.Counter5;
					}
					else if (boost::iequals(dataAddress, ADD_SMILIO_Button1))
					{
						if (msgData.lastButton1.valid())
						{
							sRecord.usState = devioValue << msgData.lastButton1;
							if (sRecord.usState == DEVIO_OK)
							{
								sRecord.sValue = devioValue.value();
								sRecord.sTime.ulTimeT = (ULONG)msgData.lastButton1.timestamp();
								DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
							}
							sRecord.usState = DEVIO_NO_OK;

						}
						if (msgData.Button1.valid())
						{
							sRecord.usRecordType = msgData.EnteredCode.valid()? HISTO_RECORD_TYPE_MEASURE_STATE:HISTO_RECORD_TYPE_ALARM;
							sRecord.usState = devioValue << msgData.Button1;
							sRecord.sTime.ulTimeT = (ULONG)msgData.Button1.timestamp();
						}
					}
					else if (boost::iequals(dataAddress, ADD_SMILIO_Button2))
					{
						if (msgData.lastButton2.valid())
						{
							sRecord.usState = devioValue << msgData.lastButton2;
							if (sRecord.usState == DEVIO_OK)
							{
								sRecord.sValue = devioValue.value();
								sRecord.sTime.ulTimeT = (ULONG)msgData.lastButton2.timestamp();
								DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
							}
							sRecord.usState = DEVIO_NO_OK;

						}
						if (msgData.Button2.valid())
						{
							sRecord.usRecordType = msgData.EnteredCode.valid() ? HISTO_RECORD_TYPE_MEASURE_STATE : HISTO_RECORD_TYPE_ALARM;
							sRecord.usState = devioValue << msgData.Button2;
							sRecord.sTime.ulTimeT = (ULONG)msgData.Button2.timestamp();
						}
					}
					else if (boost::iequals(dataAddress, ADD_SMILIO_Button3))
					{
						if (msgData.lastButton3.valid())
						{
							sRecord.usState = devioValue << msgData.lastButton3;
							if (sRecord.usState == DEVIO_OK)
							{
								sRecord.sValue = devioValue.value();
								sRecord.sTime.ulTimeT = (ULONG)msgData.lastButton3.timestamp();
								DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
							}
							sRecord.usState = DEVIO_NO_OK;

						}
						if (msgData.Button3.valid())
						{
							sRecord.usRecordType = msgData.EnteredCode.valid() ? HISTO_RECORD_TYPE_MEASURE_STATE : HISTO_RECORD_TYPE_ALARM;
							sRecord.usState = devioValue << msgData.Button3;
							sRecord.sTime.ulTimeT = (ULONG)msgData.Button3.timestamp();
						}
					}
					else if (boost::iequals(dataAddress, ADD_SMILIO_Button4))
					{
						if (msgData.lastButton4.valid())
						{
							sRecord.usState = devioValue << msgData.lastButton4;
							if (sRecord.usState == DEVIO_OK)
							{
								sRecord.sValue = devioValue.value();
								sRecord.sTime.ulTimeT = (ULONG)msgData.lastButton4.timestamp();
								DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
							}
							sRecord.usState = DEVIO_NO_OK;

						}
						if (msgData.Button4.valid())
						{
							sRecord.usRecordType = msgData.EnteredCode.valid() ? HISTO_RECORD_TYPE_MEASURE_STATE : HISTO_RECORD_TYPE_ALARM;
							sRecord.usState = devioValue << msgData.Button4;
							sRecord.sTime.ulTimeT = (ULONG)msgData.Button4.timestamp();
						}
					}
					else if (boost::iequals(dataAddress, ADD_SMILIO_Button5))
					{
						if (msgData.lastButton5.valid())
						{
							sRecord.usState = devioValue << msgData.lastButton5;
							if (sRecord.usState == DEVIO_OK)
							{
								sRecord.sValue = devioValue.value();
								sRecord.sTime.ulTimeT = (ULONG)msgData.lastButton5.timestamp();
								DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
							}
							sRecord.usState = DEVIO_NO_OK;

						}
						if (msgData.Button5.valid())
						{
							sRecord.usRecordType = msgData.EnteredCode.valid() ? HISTO_RECORD_TYPE_MEASURE_STATE : HISTO_RECORD_TYPE_ALARM;
							sRecord.usState = devioValue << msgData.Button5;
							sRecord.sTime.ulTimeT = (ULONG)msgData.Button5.timestamp();
						}
					}
					else if (boost::iequals(dataAddress, ADD_SMILIO_MagneticBadge) && msgData.MagneticBadge.valid())
					{
						sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						sRecord.usState = devioValue << msgData.MagneticBadge;
					}
					else if (boost::iequals(dataAddress, ADD_SMILIO_EnteredCode))
					{
						if(msgData.PreviousCode.valid())
						{
							sRecord.usState = devioValue << msgData.PreviousCode;
							if (sRecord.usState == DEVIO_OK)
							{
								sRecord.sValue = devioValue.value();
								sRecord.sTime.ulTimeT = (ULONG)msgData.PreviousCode.timestamp();
								DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
							}
							sRecord.usState = DEVIO_NO_OK;
						}
						if (msgData.EnteredCode.valid())
						{
							sRecord.usState = devioValue << msgData.EnteredCode;
							sRecord.sTime.ulTimeT = (ULONG)msgData.EnteredCode.timestamp();
						}
					}
					else if (boost::iequals(dataAddress, ADD_SMILIO_R_CFG_dtx) && msgData.R_CFG_dtx.valid())
					{
						sRecord.usState = devioValue << msgData.R_CFG_dtx;
					}
					else if (boost::iequals(dataAddress, ADD_SMILIO_R_CFG_tpb) && msgData.R_CFG_tpb.valid())
					{
						sRecord.usState = devioValue << msgData.R_CFG_tpb;
					}
					else if (boost::iequals(dataAddress, ADD_SMILIO_R_CFG_tpbq) && msgData.R_CFG_tpbq.valid())
					{
						sRecord.usState = devioValue << msgData.R_CFG_tpbq;
					}
					else if (boost::iequals(dataAddress, ADD_SMILIO_R_CFG_csc) && msgData.R_CFG_csc.valid())
					{
						sRecord.usState = devioValue << msgData.R_CFG_csc;
					}
					else if (boost::iequals(dataAddress, ADD_SMILIO_R_CFG_eat) && msgData.R_CFG_eat.valid())
					{
						sRecord.usState = devioValue << msgData.R_CFG_eat;
					}
					else if (boost::iequals(dataAddress, ADD_SMILIO_R_CFG_rnm) && msgData.R_CFG_rnm.valid())
					{
						sRecord.usState = devioValue << msgData.R_CFG_rnm;
					}
					else if (boost::iequals(dataAddress, ADD_SMILIO_R_CFG_Lwf) && msgData.R_CFG_Lwf.valid())
					{
						sRecord.usState = devioValue << msgData.R_CFG_Lwf;
					}
					else if (boost::iequals(dataAddress, ADD_SMILIO_R_CFG_a) && msgData.R_CFG_a.valid())
					{
						sRecord.usState = devioValue << msgData.R_CFG_a;
					}
					else if (boost::iequals(dataAddress, ADD_SMILIO_R_CFG_b) && msgData.R_CFG_b.valid())
					{
						sRecord.usState = devioValue << msgData.R_CFG_b;
					}
					else if (boost::iequals(dataAddress, ADD_SMILIO_R_CFG_c) && msgData.R_CFG_c.valid())
					{
						sRecord.usState = devioValue << msgData.R_CFG_c;
					}
					else if (boost::iequals(dataAddress, ADD_SMILIO_R_CFG_d) && msgData.R_CFG_d.valid())
					{
						sRecord.usState = devioValue << msgData.R_CFG_d;
					}
					else if (boost::iequals(dataAddress, ADD_SMILIO_R_CFG_e) && msgData.R_CFG_e.valid())
					{
						sRecord.usState = devioValue << msgData.R_CFG_e;
					}

					if (sRecord.usState == DEVIO_OK)
					{
						sRecord.sValue = devioValue.value();
						DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
					}
				}
			}
		}

		void DecoderSmilioAction::unsolicitedSend(MessageData& msgData, bool realunsoll)
		{
			ULONG ulStrLen = 0;

			ULONG usLen = sizeof(DEVIO_SRV_READ) + (msgData.usDataNumber - 1) * sizeof(DEVIO_SRV_OBJECT) + ulStrLen;
			DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead((PDEVIO_SRV_READ)DevIOMemAlloc(usLen));
			memset(pSrvRead.get(), 0, usLen);

			PCHAR pvData = ((PCHAR)pSrvRead.get()) + sizeof(DEVIO_SRV_READ) + (msgData.usDataNumber - 1) * sizeof(DEVIO_SRV_OBJECT);

			pSrvRead->sHeader.usAcces = DEVIO_ASYNCHRONE;
			pSrvRead->sHeader.sStatus.usEquipment = DEVIO_OK;
			pSrvRead->hEquipmentHandle = DEVIO_NO_HANDLE;
			pSrvRead->hBlocHandle = DEVIO_NO_HANDLE;
			pSrvRead->sHeader.sPassport.ulNumBloc = DEVIO_UNSIGNIFIANT;
			pSrvRead->usBlocTypeIO = DEVIO_INPUT;
			pSrvRead->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;

			pSrvRead->usNumberOfData = msgData.usDataNumber;

			strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), reinterpret_cast<char*>(m_historicalRequest->aucEquipmentAddress));
			strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentCallAddress), reinterpret_cast<char*>(m_historicalRequest->aucEquipmentCallAddress));

			std::string blocAddress;
			std::string fullAddress;
			std::string dataAddress;
			std::string deviceId;

			if (!realunsoll)
			{
				if (!DecodeTools::tokenizeItemAddress((PSZ)m_historicalRequest->sObject[0].aucAddress, blocAddress, fullAddress, dataAddress, deviceId))
					return;
			}
			else
			{
				std::string Address((PSZ)m_historicalRequest->sHistorical.aucDirFileEquipment);
				size_t found = Address.find(ADD_RESS_SEPARATOR);
				if (found == std::string::npos)
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nunsolicitedSend Invalid address:%s ") % Address;
					return;
				}
				deviceId = Address.substr(0, found);
				blocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
			}

			if (blocAddress.length())
			{
				strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), blocAddress.c_str());

				for (int usCmp = 0; usCmp < msgData.usDataNumber; usCmp++)
				{
					DEVIO_SRV_OBJECT& object = pSrvRead->sObject[usCmp];
					std::string aucAddress = deviceId + ((deviceId != "") ? ADD_RESS_SEPARATOR : "");
					object.usTypeIO = DEVIO_INPUT;
					object.usState = DEVIO_OK;

					if (msgData.SNR.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
						pSrvRead->sObject[usCmp].sValue.d = msgData.SNR;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.SNR.timestamp();
						aucAddress += ADD_SNR;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.SNR.reset();
						continue;
					}
					if (msgData.LinkQuality.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
						pSrvRead->sObject[usCmp].sValue.by = msgData.LinkQuality;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.LinkQuality.timestamp();
						aucAddress += ADD_LNK_QUALITY;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.LinkQuality.reset();
						continue;
					}
					if (msgData.SeqNumber.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_ULONG;
						pSrvRead->sObject[usCmp].sValue.ul = msgData.SeqNumber;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.SeqNumber.timestamp();
						aucAddress += ADD_SEQUENCE_NUMBER;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.SeqNumber.reset();
						continue;
					}
					if (msgData.RSSI.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
						pSrvRead->sObject[usCmp].sValue.d = msgData.RSSI;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.RSSI.timestamp();
						aucAddress += ADD_RSSI;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.RSSI.reset();
						continue;
					}
					if (msgData.SignalLevel.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
						pSrvRead->sObject[usCmp].sValue.by = msgData.SignalLevel;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.SignalLevel.timestamp();
						aucAddress += ADD_SIGNAL_LEVEL;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.SignalLevel.reset();
						continue;
					}
					if (msgData.fcnt.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_UINT;
						pSrvRead->sObject[usCmp].sValue.ui = msgData.fcnt;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.fcnt.timestamp();
						aucAddress += ADD_FCNT;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.fcnt.reset();
						continue;
					}
					if (msgData.Kind.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
						pSrvRead->sObject[usCmp].sValue.by = msgData.Kind;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Kind.timestamp();
						aucAddress += ADD_SMILIO_KIND;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.Kind.reset();
						continue;
					}
					if (msgData.Battery_Idle.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
						pSrvRead->sObject[usCmp].sValue.us = msgData.Battery_Idle;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Battery_Idle.timestamp();
						aucAddress += ADD_SMILIO_Battery_Idle;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.Battery_Idle.reset();
						continue;
					}
					if (msgData.Battery_Tx.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
						pSrvRead->sObject[usCmp].sValue.us = msgData.Battery_Tx;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Battery_Tx.timestamp();
						aucAddress += ADD_SMILIO_Battery_Tx;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.Battery_Tx.reset();
						continue;
					}
					if (msgData.Counter1.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
						pSrvRead->sObject[usCmp].sValue.us = msgData.Counter1;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Counter1.timestamp();
						aucAddress += ADD_SMILIO_Counter1;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.Counter1.reset();
						continue;
					}
					if (msgData.Counter2.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
						pSrvRead->sObject[usCmp].sValue.us = msgData.Counter2;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Counter2.timestamp();
						aucAddress += ADD_SMILIO_Counter2;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.Counter2.reset();
						continue;
					}
					if (msgData.Counter3.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
						pSrvRead->sObject[usCmp].sValue.us = msgData.Counter3;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Counter3.timestamp();
						aucAddress += ADD_SMILIO_Counter3;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.Counter3.reset();
						continue;
					}
					if (msgData.Counter4.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
						pSrvRead->sObject[usCmp].sValue.us = msgData.Counter4;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Counter4.timestamp();
						aucAddress += ADD_SMILIO_Counter4;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.Counter4.reset();
						continue;
					}
					if (msgData.Counter5.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
						pSrvRead->sObject[usCmp].sValue.us = msgData.Counter5;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Counter5.timestamp();
						aucAddress += ADD_SMILIO_Counter5;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.Counter5.reset();
						continue;
					}
					if (msgData.Button1.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.Button1;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Button1.timestamp();
						aucAddress += ADD_SMILIO_Button1;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.Button1.reset();
						continue;
					}
					if (msgData.Button2.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.Button2;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Button2.timestamp();
						aucAddress += ADD_SMILIO_Button2;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.Button2.reset();
						continue;
					}
					if (msgData.Button3.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.Button3;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Button3.timestamp();
						aucAddress += ADD_SMILIO_Button3;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.Button3.reset();
						continue;
					}
					if (msgData.Button4.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.Button4;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Button4.timestamp();
						aucAddress += ADD_SMILIO_Button4;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.Button4.reset();
						continue;
					}
					if (msgData.Button5.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.Button5;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Button5.timestamp();
						aucAddress += ADD_SMILIO_Button5;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.Button5.reset();
						continue;
					}
					if (msgData.MagneticBadge.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.MagneticBadge;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.MagneticBadge.timestamp();
						aucAddress += ADD_SMILIO_MagneticBadge;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.MagneticBadge.reset();
						continue;
					}
					if (msgData.EnteredCode.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_INT;
						pSrvRead->sObject[usCmp].sValue.i = msgData.EnteredCode;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.EnteredCode.timestamp();
						aucAddress += ADD_SMILIO_EnteredCode;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.EnteredCode.reset();
						continue;
					}
					if (msgData.R_CFG_dtx.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
						pSrvRead->sObject[usCmp].sValue.us = msgData.R_CFG_dtx;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.R_CFG_dtx.timestamp();
						aucAddress += ADD_SMILIO_R_CFG_dtx;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.R_CFG_dtx.reset();
						continue;
					}
					if (msgData.R_CFG_tpb.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
						pSrvRead->sObject[usCmp].sValue.by = msgData.R_CFG_tpb;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.R_CFG_tpb.timestamp();
						aucAddress += ADD_SMILIO_R_CFG_tpb;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.R_CFG_tpb.reset();
						continue;
					}
					if (msgData.R_CFG_tpbq.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
						pSrvRead->sObject[usCmp].sValue.by = msgData.R_CFG_tpbq;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.R_CFG_tpbq.timestamp();
						aucAddress += ADD_SMILIO_R_CFG_tpbq;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.R_CFG_tpbq.reset();
						continue;
					}
					if (msgData.R_CFG_csc.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.R_CFG_csc;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.R_CFG_csc.timestamp();
						aucAddress += ADD_SMILIO_R_CFG_csc;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.R_CFG_csc.reset();
						continue;
					}
					if (msgData.R_CFG_eat.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
						pSrvRead->sObject[usCmp].sValue.by = msgData.R_CFG_eat;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.R_CFG_eat.timestamp();
						aucAddress += ADD_SMILIO_R_CFG_eat;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.R_CFG_eat.reset();
						continue;
					}
					if (msgData.R_CFG_rnm.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
						pSrvRead->sObject[usCmp].sValue.by = msgData.R_CFG_rnm;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.R_CFG_rnm.timestamp();
						aucAddress += ADD_SMILIO_R_CFG_rnm;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.R_CFG_rnm.reset();
						continue;
					}
					if (msgData.R_CFG_Lwf.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
						pSrvRead->sObject[usCmp].sValue.by = msgData.R_CFG_Lwf;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.R_CFG_Lwf.timestamp();
						aucAddress += ADD_SMILIO_R_CFG_Lwf;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.R_CFG_Lwf.reset();
						continue;
					}
					if (msgData.R_CFG_a.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.R_CFG_a;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.R_CFG_a.timestamp();
						aucAddress += ADD_SMILIO_R_CFG_a;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.R_CFG_a.reset();
						continue;
					}
					if (msgData.R_CFG_b.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.R_CFG_b;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.R_CFG_b.timestamp();
						aucAddress += ADD_SMILIO_R_CFG_b;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.R_CFG_b.reset();
						continue;
					}
					if (msgData.R_CFG_c.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.R_CFG_c;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.R_CFG_c.timestamp();
						aucAddress += ADD_SMILIO_R_CFG_c;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.R_CFG_c.reset();
						continue;
					}
					if (msgData.R_CFG_d.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.R_CFG_d;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.R_CFG_d.timestamp();
						aucAddress += ADD_SMILIO_R_CFG_d;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.R_CFG_d.reset();
						continue;
					}
					if (msgData.R_CFG_e.valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.R_CFG_e;
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.R_CFG_e.timestamp();
						aucAddress += ADD_SMILIO_R_CFG_e;
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.R_CFG_e.reset();
						continue;
					}
					
				}

				DevIOReqSendL((char*)m_serverName.c_str(),
					DEVIO_RID_UNSOLLICITED_READ,
					pSrvRead.get(),
					usLen,
					DEVIO_PRIORITY_MIDLE_HIGHT);

				DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());
			}
		}
		// Send Unsollicited History
		void DecoderSmilioAction::SendUnsollData(std::string parameter)
		{
			_DEVIO_HISTO_RECORD devioHistoRecord;
			std::string Address((PSZ)m_historicalRequest->sHistorical.aucDirFileEquipment);
			size_t found = Address.find(ADD_RESS_SEPARATOR);
			if (found == std::string::npos)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nSendUnsollData Invalid address:%s ") % Address;
				return;
			}
			std::string deviceId = Address.substr(0, found);

			memset(&devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD));
			std::string itemBlocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
			itemBlocAddress.copy((PSTR)devioHistoRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);
			devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			devioHistoRecord.usState = DEVIO_OK;

#define SET_HISTORICAL_RECORD(address, type, param)						\
	do { \
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) ); \
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + address; \
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);\
		devioHistoRecord.usObjectType = type; \
		devioHistoRecord.sValue.ui = (UINT)lastValidMsgData.param; \
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.param.timestamp(); \
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord ); \
	} while(0)

#define SET_HISTORICAL_RECORD_ALARM(address, type, param)						\
	do { \
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) ); \
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + address; \
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);\
		devioHistoRecord.usObjectType = type; \
		devioHistoRecord.sValue.ui = (UINT)lastValidMsgData.param; \
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.param.timestamp(); \
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;	\
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord ); \
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;	\
	} while(0)

#define SET_HISTORICAL_RECORD_D(address, param)						\
	do { \
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) ); \
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + address; \
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);\
		devioHistoRecord.usObjectType = DEVIO_DATA_DOUBLE; \
		devioHistoRecord.sValue.d = lastValidMsgData.param; \
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.param.timestamp(); \
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord ); \
	} while(0)

			// Common Data
			if (lastValidMsgData.SNR.valid()) { SET_HISTORICAL_RECORD_D(ADD_SNR, SNR); }
			if (lastValidMsgData.LinkQuality.valid()) { SET_HISTORICAL_RECORD(ADD_LNK_QUALITY, DEVIO_DATA_BYTE, LinkQuality); }
			if (lastValidMsgData.SeqNumber.valid()) { SET_HISTORICAL_RECORD(ADD_SEQUENCE_NUMBER, DEVIO_DATA_ULONG, SeqNumber); }
			if (lastValidMsgData.RSSI.valid()) { SET_HISTORICAL_RECORD_D(ADD_RSSI, RSSI); }
			if (lastValidMsgData.SignalLevel.valid()) { SET_HISTORICAL_RECORD(ADD_SIGNAL_LEVEL, DEVIO_DATA_BYTE, SignalLevel); }
			if (lastValidMsgData.fcnt.valid()) { SET_HISTORICAL_RECORD(ADD_FCNT, DEVIO_DATA_UINT, fcnt); }
			// Default Message
			if (lastValidMsgData.Kind.valid()) { SET_HISTORICAL_RECORD(ADD_SMILIO_KIND, DEVIO_DATA_BYTE, Kind); }
			if (lastValidMsgData.Battery_Idle.valid()) { SET_HISTORICAL_RECORD(ADD_SMILIO_Battery_Idle, DEVIO_DATA_USHORT, Battery_Idle); }
			if (lastValidMsgData.Battery_Tx.valid()) { SET_HISTORICAL_RECORD(ADD_SMILIO_Battery_Tx, DEVIO_DATA_USHORT, Battery_Tx); }
			if (lastValidMsgData.Counter1.valid()) { SET_HISTORICAL_RECORD(ADD_SMILIO_Counter1, DEVIO_DATA_USHORT, Counter1); }
			if (lastValidMsgData.Counter2.valid()) { SET_HISTORICAL_RECORD(ADD_SMILIO_Counter2, DEVIO_DATA_USHORT, Counter2); }
			if (lastValidMsgData.Counter3.valid()) { SET_HISTORICAL_RECORD(ADD_SMILIO_Counter3, DEVIO_DATA_USHORT, Counter3); }
			if (lastValidMsgData.Counter4.valid()) { SET_HISTORICAL_RECORD(ADD_SMILIO_Counter4, DEVIO_DATA_USHORT, Counter4); }
			if (lastValidMsgData.Counter5.valid()) { SET_HISTORICAL_RECORD(ADD_SMILIO_Counter5, DEVIO_DATA_USHORT, Counter5); }
			if (lastValidMsgData.lastButton1.valid()) { SET_HISTORICAL_RECORD(ADD_SMILIO_Button1, DEVIO_DATA_BOOL, lastButton1); }
			if (lastValidMsgData.Button1.valid()) {
				if(lastValidMsgData.EnteredCode.valid())
					SET_HISTORICAL_RECORD(ADD_SMILIO_Button1, DEVIO_DATA_BOOL, Button1);
				else
					SET_HISTORICAL_RECORD_ALARM(ADD_SMILIO_Button1, DEVIO_DATA_BOOL, Button1); 
			}
			if (lastValidMsgData.lastButton2.valid()) { SET_HISTORICAL_RECORD(ADD_SMILIO_Button2, DEVIO_DATA_BOOL, lastButton2); }
			if (lastValidMsgData.Button2.valid()) {
				if (lastValidMsgData.EnteredCode.valid())
					SET_HISTORICAL_RECORD(ADD_SMILIO_Button2, DEVIO_DATA_BOOL, Button2);
				else
					SET_HISTORICAL_RECORD_ALARM(ADD_SMILIO_Button2, DEVIO_DATA_BOOL, Button2);
			}
			if (lastValidMsgData.lastButton3.valid()) { SET_HISTORICAL_RECORD(ADD_SMILIO_Button3, DEVIO_DATA_BOOL, lastButton3); }
			if (lastValidMsgData.Button3.valid()) {
				if (lastValidMsgData.EnteredCode.valid())
					SET_HISTORICAL_RECORD(ADD_SMILIO_Button3, DEVIO_DATA_BOOL, Button3);
				else
					SET_HISTORICAL_RECORD_ALARM(ADD_SMILIO_Button3, DEVIO_DATA_BOOL, Button3);
			}
			if (lastValidMsgData.lastButton4.valid()) { SET_HISTORICAL_RECORD(ADD_SMILIO_Button4, DEVIO_DATA_BOOL, lastButton4); }
			if (lastValidMsgData.Button4.valid()) {
				if (lastValidMsgData.EnteredCode.valid())
					SET_HISTORICAL_RECORD(ADD_SMILIO_Button4, DEVIO_DATA_BOOL, Button4);
				else
					SET_HISTORICAL_RECORD_ALARM(ADD_SMILIO_Button4, DEVIO_DATA_BOOL, Button4);
			}
			if (lastValidMsgData.lastButton5.valid()) { SET_HISTORICAL_RECORD(ADD_SMILIO_Button5, DEVIO_DATA_BOOL, lastButton5); }
			if (lastValidMsgData.Button5.valid()) {
				if (lastValidMsgData.EnteredCode.valid())
					SET_HISTORICAL_RECORD(ADD_SMILIO_Button5, DEVIO_DATA_BOOL, Button5);
				else
					SET_HISTORICAL_RECORD_ALARM(ADD_SMILIO_Button5, DEVIO_DATA_BOOL, Button5);
			}
			if (lastValidMsgData.MagneticBadge.valid()) { SET_HISTORICAL_RECORD_ALARM(ADD_SMILIO_MagneticBadge, DEVIO_DATA_BOOL, MagneticBadge); }
			if (lastValidMsgData.PreviousCode.valid()) { SET_HISTORICAL_RECORD(ADD_SMILIO_EnteredCode, DEVIO_DATA_INT, PreviousCode); }
			if (lastValidMsgData.EnteredCode.valid()) { SET_HISTORICAL_RECORD(ADD_SMILIO_EnteredCode, DEVIO_DATA_INT, EnteredCode); }
			if (lastValidMsgData.R_CFG_dtx.valid()) { SET_HISTORICAL_RECORD(ADD_SMILIO_R_CFG_dtx, DEVIO_DATA_USHORT, R_CFG_dtx); }
			if (lastValidMsgData.R_CFG_tpb.valid()) { SET_HISTORICAL_RECORD(ADD_SMILIO_R_CFG_tpb, DEVIO_DATA_BYTE, R_CFG_tpb); }
			if (lastValidMsgData.R_CFG_tpbq.valid()) { SET_HISTORICAL_RECORD(ADD_SMILIO_R_CFG_tpbq, DEVIO_DATA_BYTE, R_CFG_tpbq); }
			if (lastValidMsgData.R_CFG_csc.valid()) { SET_HISTORICAL_RECORD(ADD_SMILIO_R_CFG_csc, DEVIO_DATA_BOOL, R_CFG_csc); }
			if (lastValidMsgData.R_CFG_eat.valid()) { SET_HISTORICAL_RECORD(ADD_SMILIO_R_CFG_eat, DEVIO_DATA_BYTE, R_CFG_eat); }
			if (lastValidMsgData.R_CFG_rnm.valid()) { SET_HISTORICAL_RECORD(ADD_SMILIO_R_CFG_rnm, DEVIO_DATA_BYTE, R_CFG_rnm); }
			if (lastValidMsgData.R_CFG_Lwf.valid()) { SET_HISTORICAL_RECORD(ADD_SMILIO_R_CFG_Lwf, DEVIO_DATA_BYTE, R_CFG_Lwf); }
			if (lastValidMsgData.R_CFG_a.valid()) { SET_HISTORICAL_RECORD(ADD_SMILIO_R_CFG_a, DEVIO_DATA_BOOL, R_CFG_a); }
			if (lastValidMsgData.R_CFG_b.valid()) { SET_HISTORICAL_RECORD(ADD_SMILIO_R_CFG_b, DEVIO_DATA_BOOL, R_CFG_b); }
			if (lastValidMsgData.R_CFG_c.valid()) { SET_HISTORICAL_RECORD(ADD_SMILIO_R_CFG_c, DEVIO_DATA_BOOL, R_CFG_c); }
			if (lastValidMsgData.R_CFG_d.valid()) { SET_HISTORICAL_RECORD(ADD_SMILIO_R_CFG_d, DEVIO_DATA_BOOL, R_CFG_d); }
			if (lastValidMsgData.R_CFG_e.valid()) { SET_HISTORICAL_RECORD(ADD_SMILIO_R_CFG_e, DEVIO_DATA_BOOL, R_CFG_e); }
			

		}

		void DecoderSmilioAction::DataDiscovery(DevIO::kit::DiscoveredBloc &bloc, DevIO::kit::DiscoveredHistorical &histo, DevIO::kit::DiscoveredBloc &blocDownlink, bool isFr,
			bool &isblocDownlink, std::string Model, bool isPayLoad, std::string deviceID, bool OneDevice, std::string coeff, std::set<byte> Slaves)
		{
			// Default Message
			//DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_DIEHL_KIND, DEVIO_DATA_BYTE, isFr ? "TypeMessage" : "MessageKind", "", Model, deviceID, "", "0x1E=Standard 0x23=Combined head/cooling", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_SMILIO_KIND, DEVIO_DATA_BYTE, isFr ? "TypeMessage" : "MessageKind", "", Model, deviceID, "", "", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_SMILIO_Battery_Idle, DEVIO_DATA_USHORT, isFr ? "Batterie_Idle" : "Battery_Idle", "", Model, deviceID, "", "mV", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_SMILIO_Battery_Tx, DEVIO_DATA_USHORT, isFr ? "Batterie_Tx" : "Battery_Tx", "", Model, deviceID, "", "mV", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_SMILIO_Counter1, DEVIO_DATA_USHORT, isFr ? "Compteur1" : "Counter1", "", Model, deviceID, "", "nb Push", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_SMILIO_Counter2, DEVIO_DATA_USHORT, isFr ? "Compteur2" : "Counter2", "", Model, deviceID, "", "nb Push", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_SMILIO_Counter3, DEVIO_DATA_USHORT, isFr ? "Compteur3" : "Counter3", "", Model, deviceID, "", "nb Push", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_SMILIO_Counter4, DEVIO_DATA_USHORT, isFr ? "Compteur4" : "Counter4", "", Model, deviceID, "", "nb Push", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_SMILIO_Counter5, DEVIO_DATA_USHORT, isFr ? "Compteur5" : "Counter5", "", Model, deviceID, "", "nb Push", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_SMILIO_Button1, DEVIO_DATA_BOOL, isFr ? "Bouton1" : "Button1", "", Model, deviceID, "Not Pushed", "Pushed", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_SMILIO_Button2, DEVIO_DATA_BOOL, isFr ? "Bouton2" : "Button2", "", Model, deviceID, "Not Pushed", "Pushed", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_SMILIO_Button3, DEVIO_DATA_BOOL, isFr ? "Bouton3" : "Button3", "", Model, deviceID, "Not Pushed", "Pushed", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_SMILIO_Button4, DEVIO_DATA_BOOL, isFr ? "Bouton4" : "Button4", "", Model, deviceID, "Not Pushed", "Pushed", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_SMILIO_Button5, DEVIO_DATA_BOOL, isFr ? "Bouton5" : "Button5", "", Model, deviceID, "Not Pushed", "Pushed", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_SMILIO_MagneticBadge, DEVIO_DATA_BOOL, isFr ? "BadgeMagnetique" : "MagneticBadge", "", Model, deviceID, "", "", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_SMILIO_EnteredCode, DEVIO_DATA_INT, isFr ? "CodeSaisi" : "EnteredCode", "", Model, deviceID, "", "<0 : unack, >0 : ack, 16777215 : not entered ", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_SMILIO_R_CFG_dtx, DEVIO_DATA_USHORT, "R_CFG_dtx", "", Model, deviceID, "", "1 at 1440 minutes", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_SMILIO_R_CFG_tpb, DEVIO_DATA_BYTE, "R_CFG_tpb", "", Model, deviceID, "", "1 at 60 secondes", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_SMILIO_R_CFG_tpbq, DEVIO_DATA_BYTE, "R_CFG_tpbq", "", Model, deviceID, "", "3 at 60 secondes", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_SMILIO_R_CFG_csc, DEVIO_DATA_BOOL, "R_CFG_csc", "", Model, deviceID, "Send periodic", "Send periodic+counters change", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_SMILIO_R_CFG_eat, DEVIO_DATA_BYTE, "R_CFG_eat", "", Model, deviceID, "", "0 : Periodic , 1 : Instansly , 2: Dual", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_SMILIO_R_CFG_rnm, DEVIO_DATA_BYTE, "R_CFG_rnm", "", Model, deviceID, "", "Runing Mode 1,2,3,4,6,7,8,9", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_SMILIO_R_CFG_Lwf, DEVIO_DATA_BYTE, "R_CFG_Lwf", "", Model, deviceID, "", "0xYZ", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_SMILIO_R_CFG_a, DEVIO_DATA_BOOL, "R_CFG_a", "", Model, deviceID, "disabled", "enabled", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_SMILIO_R_CFG_b, DEVIO_DATA_BOOL, "R_CFG_b", "", Model, deviceID, "disabled", "enabled", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_SMILIO_R_CFG_c, DEVIO_DATA_BOOL, "R_CFG_c", "", Model, deviceID, "disabled", "enabled", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_SMILIO_R_CFG_d, DEVIO_DATA_BOOL, "R_CFG_d", "", Model, deviceID, "disabled", "enabled", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_SMILIO_R_CFG_e, DEVIO_DATA_BOOL, "R_CFG_e", "", Model, deviceID, "disabled", "enabled", OneDevice);
		}

	}
}