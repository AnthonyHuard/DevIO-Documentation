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

#ifdef _MSC_VER
#pragma warning( disable : 4244 4275 4786 4251)
#endif

#include "DecoderConnit_TH.h"
#include "CONNIT.h"
#include <set>
#include <DevIOKitValue.h>

namespace DevIO {
	namespace IoT {

		DecoderConnit_TH::DecoderConnit_TH(IInterface *piInterface,std::string model, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName, const std::string& intf, bool bAlarm, time_t oldestRecord)
			: IDecoder(piInterface,model, historicalRequest, serverName, intf)
			, m_msgConfig(new MsgConfig)
			, m_boolAreAlarms(bAlarm)
			, m_oldestRecord(oldestRecord)
		{
		}

		// Update des infos communues pour pouvoir envoyer dernière valeur en unsollicitedRead
		void DecoderConnit_TH::MsgInit::updateCommonInfos(CommonInfos& commonInfos)
		{
			commonInfos.m_msgKind = m_commonInfos.m_msgKind;
			commonInfos.m_counterFrames = m_commonInfos.m_counterFrames;
			commonInfos.m_protocolVersion = m_commonInfos.m_protocolVersion;
			commonInfos.m_isRestarted = m_commonInfos.m_isRestarted;
			commonInfos.m_hasCountFrames = true;
			commonInfos.m_hasProtocolVersion = true;
			commonInfos.m_hasIsRestarted = true;
		}

		// Send Record for sollicited history
		void DecoderConnit_TH::MsgInit::setRecord(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, HANDLE historicalHandle, bool bAlarm,time_t oldestRecord)
		{
			_DEVIO_HISTO_RECORD sRecord;
			memset(&sRecord, 0, sizeof(sRecord));
			sRecord.usState = DEVIO_OK;
			
			for (DEVIO_OBJECT_NUMBER i = 0; i < historicalRequest->usNumberOfData; i++)
			{
				DEVIO_SRV_OBJECT& object = historicalRequest->sObject[i];
				std::string blocAddress;
				std::string fullAddress;
				std::string dataAddress;
				std::string deviceId;

				if ( DecodeTools::tokenizeItemAddress((PSZ)object.aucAddress, blocAddress, fullAddress, dataAddress, deviceId))
				{
					DevIO::kit::AutoValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);

					strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), blocAddress.c_str());
					strcpy( reinterpret_cast<char*>(sRecord.aucDataAddress), fullAddress.c_str());
					sRecord.usObjectType = object.usType;
					sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
					sRecord.usState = DEVIO_NO_OK;

					if (this->m_isFirst || (!this->m_isFirst && this->m_timeStamp > object.sTime.ulTimeT))
						sRecord.sTime.ulTimeT = this->m_timeStamp;
					else
						continue;

					if ( boost::iequals(dataAddress, ADD_KIND) )
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_msgKind;
					}
					else if (boost::iequals(dataAddress, ADD_COUNTER_FRAMES))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_counterFrames;
					}
					else if (boost::iequals(dataAddress, ADD_RESTART))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_isRestarted;
						if (bAlarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
					}
					else if (boost::iequals(dataAddress, ADD_VERS))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_protocolVersion;
					}
					else if (boost::iequals(dataAddress, ADD_TEMPEXT))
					{
						for (std::map<time_t, double>::iterator it = this->m_tempExt.begin(); it != this->m_tempExt.end(); ++it)
						{
							if (this->m_isFirst || (!this->m_isFirst && it->first > object.sTime.ulTimeT))
							{
								if (sRecord.usState == DEVIO_OK)
								{
									sRecord.sValue = devioValue.value();
									if((oldestRecord == 0)||(sRecord.sTime.ulTimeT >= oldestRecord)) 
										DevIOSetHistoricalRecord(historicalHandle, sRecord);
								}
								sRecord.sTime.ulTimeT = it->first;
								sRecord.usState = devioValue << it->second;
							}
						}
					}
					else if (boost::iequals(dataAddress, ADD_HUM))
					{
						for (std::map<time_t, double>::iterator it = this->m_humExt.begin(); it != this->m_humExt.end(); ++it)
						{
							if (this->m_isFirst || (!this->m_isFirst && it->first > object.sTime.ulTimeT))
							{
								if (sRecord.usState == DEVIO_OK)
								{
									sRecord.sValue = devioValue.value();
									if((oldestRecord == 0)||(sRecord.sTime.ulTimeT >= oldestRecord))
										DevIOSetHistoricalRecord(historicalHandle, sRecord);
								}
								sRecord.sTime.ulTimeT = it->first;
								sRecord.usState = devioValue << it->second;
							}
						}
					}
					else if (boost::iequals(dataAddress, ADD_SNR) && this->m_commonInfos.HasSNR)
					{
						sRecord.usState = devioValue << this->m_commonInfos.SNR;
							}
					else if (boost::iequals(dataAddress, ADD_LNK_QUALITY) && this->m_commonInfos.hasLinkQuality)
					{
						sRecord.usState = devioValue << this->m_commonInfos.LinkQuality;
					}
					else if (boost::iequals(dataAddress, ADD_SEQUENCE_NUMBER) && this->m_commonInfos.hasSeqNumber)
					{
						sRecord.usState = devioValue << this->m_commonInfos.SeqNumber;
					}
					else if (boost::iequals(dataAddress, ADD_RSSI) && this->m_commonInfos.HasRSSI)
					{
						sRecord.usState = devioValue << this->m_commonInfos.RSSI;
					}
					else if (boost::iequals(dataAddress, ADD_DOWNLINK_ALLOWED) && this->m_commonInfos.HasDownlinkAllowed)
					{
						sRecord.usState = devioValue << this->m_commonInfos.DownlinkAllowed;
					}
					else if (boost::iequals(dataAddress, ADD_SIGNAL_LEVEL) && this->m_commonInfos.HasSignalLevel)
					{
						sRecord.usState = devioValue << this->m_commonInfos.SignalLevel;
					}
					else if (boost::iequals(dataAddress, ADD_FCNT) && this->m_commonInfos.Hasfcnt)
					{
						sRecord.usState = devioValue << this->m_commonInfos.fcnt;
					}

					if (sRecord.usState == DEVIO_OK)
					{
						sRecord.sValue = devioValue.value();
						if((oldestRecord == 0)||(sRecord.sTime.ulTimeT >= oldestRecord)) 
							DevIOSetHistoricalRecord(historicalHandle, sRecord);
					}
				}
			}
		}

		void DecoderConnit_TH::MsgInit::SendUnsollData(std::string parameter, HANDLE historicalHandle, bool bAlarm)
		{
			std::string blocAddress = ADD_BLOC;
			std::string dataAddress;
			_DEVIO_HISTO_RECORD sRecord;
			memset(&sRecord, 0, sizeof(sRecord));
			sRecord.usState = DEVIO_OK;
			sRecord.sTime.ulTimeT = this->m_timeStamp;
			blocAddress.copy((PSTR)sRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);

			dataAddress = ADD_KIND;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_commonInfos.m_msgKind;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_COUNTER_FRAMES;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_commonInfos.m_counterFrames;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_RESTART;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.b = this->m_commonInfos.m_isRestarted;
			sRecord.usRecordType = bAlarm ? HISTO_RECORD_TYPE_ALARM : HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_BOOL;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_VERS;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_commonInfos.m_protocolVersion;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_TEMPEXT;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_DOUBLE;

			for (std::map<time_t, double>::iterator it = this->m_tempExt.begin(); it != this->m_tempExt.end(); ++it)
			{
				sRecord.sTime.ulTimeT = it->first;
				sRecord.sValue.d = it->second;
				DevIOSetHistoricalRecord(historicalHandle, sRecord);
			}

			dataAddress = ADD_HUM;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);

			for (std::map<time_t, double>::iterator it = this->m_humExt.begin(); it != this->m_humExt.end(); ++it)
			{
				sRecord.sTime.ulTimeT = it->first;
				sRecord.sValue.d = it->second;
				DevIOSetHistoricalRecord(historicalHandle, sRecord);
			}
		}

		// Update des infos communues pour pouvoir envoyer dernière valeur en unsollicitedRead
		void DecoderConnit_TH::MsgData::updateCommonInfos(CommonInfos& commonInfos)
		{
			commonInfos.m_msgKind = m_commonInfos.m_msgKind;
			commonInfos.m_counterFrames = m_commonInfos.m_counterFrames;
			commonInfos.m_retryFlag = m_commonInfos.m_retryFlag;
			commonInfos.m_protocolVersion = m_commonInfos.m_protocolVersion;
			commonInfos.m_countRestart = m_commonInfos.m_countRestart;
			commonInfos.m_isRestarted = m_commonInfos.m_isRestarted;
			commonInfos.m_hasCountFrames = true;
			commonInfos.m_hasRetryFlag = true;
			commonInfos.m_hasProtocolVersion = true;
			commonInfos.m_hasCountRestart = true;
			commonInfos.m_hasIsRestarted = true;
		}

		// Send Record for sollicited history
		void DecoderConnit_TH::MsgData::setRecord(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, HANDLE historicalHandle, bool bAlarm,time_t oldestRecord)
		{
			_DEVIO_HISTO_RECORD sRecord;
			memset(&sRecord, 0, sizeof(sRecord));
			sRecord.usState = DEVIO_OK;

			for (DEVIO_OBJECT_NUMBER i = 0; i < historicalRequest->usNumberOfData; i++)
			{
				DEVIO_SRV_OBJECT& object = historicalRequest->sObject[i];
				std::string blocAddress;
				std::string fullAddress;
				std::string dataAddress;
				std::string deviceId;

				if ( DecodeTools::tokenizeItemAddress((PSZ)object.aucAddress, blocAddress, fullAddress, dataAddress, deviceId))
				{
					DevIO::kit::AutoValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);

					strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), blocAddress.c_str());
					strcpy( reinterpret_cast<char*>(sRecord.aucDataAddress), fullAddress.c_str());
					sRecord.usObjectType = object.usType;
					sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
					sRecord.usState = DEVIO_NO_OK;

					if (this->m_isFirst || (!this->m_isFirst && this->m_timeStamp > object.sTime.ulTimeT))
						sRecord.sTime.ulTimeT = this->m_timeStamp;
					else
						continue;

					if (boost::iequals(dataAddress, ADD_KIND))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_msgKind;
					}
					else if (boost::iequals(dataAddress, ADD_COUNTER_FRAMES))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_counterFrames;
					}
					else if (boost::iequals(dataAddress, ADD_RETRY))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_retryFlag;
						if (bAlarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
					}
					else if (boost::iequals(dataAddress, ADD_VERS))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_protocolVersion;
					}
					else if (boost::iequals(dataAddress, ADD_COUNT_RESTART))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_countRestart;
					}
					else if (boost::iequals(dataAddress, ADD_RESTART))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_isRestarted;
						if (bAlarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
					}
					else if (boost::iequals(dataAddress, ADD_VDD0) && this->m_commonInfos.m_isRestarted)
					{
						sRecord.usState = devioValue << this->m_noLoadVoltage;
					}
					else if (boost::iequals(dataAddress, ADD_VDD) && !this->m_commonInfos.m_isRestarted)
					{
						sRecord.usState = devioValue << this->m_fullVoltage;
					}
					else if (boost::iequals(dataAddress, ADD_TEMPINT))
					{
						for (std::map<time_t, double>::iterator it = this->m_tempInt.begin(); it != this->m_tempInt.end(); ++it)
						{
							if (this->m_isFirst || (!this->m_isFirst && it->first > object.sTime.ulTimeT))
							{
								if (sRecord.usState == DEVIO_OK)
								{
									sRecord.sValue = devioValue.value();
									if((oldestRecord == 0)||(sRecord.sTime.ulTimeT >= oldestRecord))
										DevIOSetHistoricalRecord(historicalHandle, sRecord);
								}
								sRecord.sTime.ulTimeT = it->first;
								sRecord.usState = devioValue << it->second;
							}
						}
					}
					else if (boost::iequals(dataAddress, ADD_SNR) && this->m_commonInfos.HasSNR)
					{
						sRecord.usState = devioValue << this->m_commonInfos.SNR;
					}
					else if (boost::iequals(dataAddress, ADD_LNK_QUALITY) && this->m_commonInfos.hasLinkQuality)
					{
						sRecord.usState = devioValue << this->m_commonInfos.LinkQuality;
					}
					else if (boost::iequals(dataAddress, ADD_SEQUENCE_NUMBER) && this->m_commonInfos.hasSeqNumber)
					{
						sRecord.usState = devioValue << this->m_commonInfos.SeqNumber;
					}
					else if (boost::iequals(dataAddress, ADD_RSSI) && this->m_commonInfos.HasRSSI)
					{
						sRecord.usState = devioValue << this->m_commonInfos.RSSI;
					}
					else if (boost::iequals(dataAddress, ADD_DOWNLINK_ALLOWED) && this->m_commonInfos.HasDownlinkAllowed)
					{
						sRecord.usState = devioValue << this->m_commonInfos.DownlinkAllowed;
					}
					else if (boost::iequals(dataAddress, ADD_SIGNAL_LEVEL) && this->m_commonInfos.HasSignalLevel)
					{
						sRecord.usState = devioValue << this->m_commonInfos.SignalLevel;
					}
					else if (boost::iequals(dataAddress, ADD_FCNT) && this->m_commonInfos.Hasfcnt)
					{
						sRecord.usState = devioValue << this->m_commonInfos.fcnt;
					}

					if (sRecord.usState == DEVIO_OK)
					{
						sRecord.sValue = devioValue.value();
						if((oldestRecord == 0)||(sRecord.sTime.ulTimeT >= oldestRecord)) 
							DevIOSetHistoricalRecord(historicalHandle, sRecord);
					}
				}
			}
		}

		// Send Record for unsollicited history
		void  DecoderConnit_TH::MsgData::SendUnsollData(std::string parameter, HANDLE historicalHandle, bool bAlarm)
		{
			std::string blocAddress = ADD_BLOC;
			std::string dataAddress;
			_DEVIO_HISTO_RECORD sRecord;
			memset(&sRecord, 0, sizeof(sRecord));
			sRecord.usState = DEVIO_OK;
			sRecord.sTime.ulTimeT = this->m_timeStamp;
			blocAddress.copy((PSTR)sRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);

			dataAddress = ADD_KIND;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_commonInfos.m_msgKind;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_COUNTER_FRAMES;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_commonInfos.m_counterFrames;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_RETRY;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.b = this->m_commonInfos.m_retryFlag;
			sRecord.usRecordType = bAlarm ? HISTO_RECORD_TYPE_ALARM : HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_BOOL;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_VERS;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_commonInfos.m_protocolVersion;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_COUNT_RESTART;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_commonInfos.m_countRestart;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_RESTART;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.b = this->m_commonInfos.m_isRestarted;
			sRecord.usRecordType = bAlarm ? HISTO_RECORD_TYPE_ALARM : HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_BOOL;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			if (this->m_commonInfos.m_isRestarted)
			{
				dataAddress = ADD_VDD0;
				dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
				sRecord.sValue.d = this->m_noLoadVoltage;
				sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
				sRecord.usObjectType = DEVIO_DATA_DOUBLE;
				DevIOSetHistoricalRecord(historicalHandle, sRecord);
			}
			else
			{
				dataAddress = ADD_VDD;
				dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
				sRecord.sValue.d = this->m_fullVoltage;
				sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
				sRecord.usObjectType = DEVIO_DATA_DOUBLE;
				DevIOSetHistoricalRecord(historicalHandle, sRecord);
			}

			dataAddress = ADD_TEMPINT;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_DOUBLE;

			for (std::map<time_t, double>::iterator it = this->m_tempInt.begin(); it != this->m_tempInt.end(); ++it)
			{
				sRecord.sTime.ulTimeT = it->first;
				sRecord.sValue.d = it->second;
				DevIOSetHistoricalRecord(historicalHandle, sRecord);
			}
		}

		// Update des infos communues pour pouvoir envoyer dernière valeur en unsollicitedRead
		void DecoderConnit_TH::MsgEvent::updateCommonInfos(CommonInfos& commonInfos)
		{
			commonInfos.m_msgKind = m_commonInfos.m_msgKind;
			commonInfos.m_counterFrames = m_commonInfos.m_counterFrames;
			commonInfos.m_retryFlag = m_commonInfos.m_retryFlag;
			commonInfos.m_protocolVersion = m_commonInfos.m_protocolVersion;
			commonInfos.m_countRestart = m_commonInfos.m_countRestart;
			commonInfos.m_isRestarted = m_commonInfos.m_isRestarted;
			commonInfos.m_hasCountFrames = true;
			commonInfos.m_hasRetryFlag = true;
			commonInfos.m_hasProtocolVersion = true;
			commonInfos.m_hasCountRestart = true;
			commonInfos.m_hasIsRestarted = true;
		}

		// Send Record for sollicited history
		void DecoderConnit_TH::MsgEvent::setRecord(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, HANDLE historicalHandle, bool bAlarm,time_t oldestRecord)
		{
			_DEVIO_HISTO_RECORD sRecord;
			memset(&sRecord, 0, sizeof(sRecord));
			sRecord.usState = DEVIO_OK;

			for (DEVIO_OBJECT_NUMBER i = 0; i < historicalRequest->usNumberOfData; i++)
			{
				DEVIO_SRV_OBJECT& object = historicalRequest->sObject[i];
				std::string blocAddress;
				std::string fullAddress;
				std::string dataAddress;
				std::string deviceId;

				if ( DecodeTools::tokenizeItemAddress((PSZ)object.aucAddress, blocAddress, fullAddress, dataAddress, deviceId))
				{
					DevIO::kit::AutoValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);

					strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), blocAddress.c_str());
					strcpy( reinterpret_cast<char*>(sRecord.aucDataAddress), fullAddress.c_str());
					sRecord.usObjectType = object.usType;
					sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
					sRecord.usState = DEVIO_NO_OK;

					if (this->m_isFirst || (!this->m_isFirst && this->m_timeStamp > object.sTime.ulTimeT))
						sRecord.sTime.ulTimeT = this->m_timeStamp;
					else
						continue;

					if (boost::iequals(dataAddress, ADD_KIND))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_msgKind;
					}
					else if (boost::iequals(dataAddress, ADD_COUNTER_FRAMES))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_counterFrames;
					}
					else if (boost::iequals(dataAddress, ADD_RETRY))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_retryFlag;
						if (bAlarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
					}
					else if (boost::iequals(dataAddress, ADD_VERS))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_protocolVersion;
					}
					else if (boost::iequals(dataAddress, ADD_COUNT_RESTART))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_countRestart;
					}
					else if (boost::iequals(dataAddress, ADD_RESTART))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_isRestarted;
						if (bAlarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
					}
					else if (boost::iequals(dataAddress, ADD_TEMPINT))
					{
						sRecord.usState = devioValue << this->m_tempInt;
					}
					else if (boost::iequals(dataAddress, ADD_TEMPEXT))
					{
						sRecord.usState = devioValue << this->m_tempExt;
					}
					else if (boost::iequals(dataAddress, ADD_HUM))
					{
						sRecord.usState = devioValue << this->m_hum;
					}
					else if (boost::iequals(dataAddress, ADD_EVENT))
					{
						sRecord.usState = devioValue << this->m_eventValue;
					}
					else if (boost::iequals(dataAddress, ADD_USERACTION))
					{
						if (this->m_eventValue == 1)
						{
							sRecord.usState = devioValue << true;
							if (bAlarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						}
					}
					else if (boost::iequals(dataAddress, ADD_TEMPINTH))
					{
						if (this->m_eventValue == 3)
						{
							sRecord.usState = devioValue << true;
							if (bAlarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						}
					}
					else if (boost::iequals(dataAddress, ADD_TEMPINTH))
					{
						if (this->m_eventValue == 4)
						{
							sRecord.usState = devioValue << false;
							if (bAlarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						}
					}
					else if (boost::iequals(dataAddress, ADD_TEMPINTL))
					{
						if (this->m_eventValue == 5)
						{
							sRecord.usState = devioValue << true;
							if (bAlarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						}
					}
					else if (boost::iequals(dataAddress, ADD_TEMPINTL))
					{
						if (this->m_eventValue == 6)
						{
							sRecord.usState = devioValue << false;
							if (bAlarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						}
					}
					else if (boost::iequals(dataAddress, ADD_TEMPEXTH))
					{
						if (this->m_eventValue == 10)
						{
							sRecord.usState = devioValue << true;
							if (bAlarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						}
					}
					else if (boost::iequals(dataAddress, ADD_TEMPEXTH))
					{
						if (this->m_eventValue == 11)
						{
							sRecord.usState = devioValue << false;
							if (bAlarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						}
					}
					else if (boost::iequals(dataAddress, ADD_TEMPEXTL))
					{
						if (this->m_eventValue == 12)
						{
							sRecord.usState = devioValue << true;
							if (bAlarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						}
					}
					else if (boost::iequals(dataAddress, ADD_TEMPEXTL))
					{
						if (this->m_eventValue == 13)
						{
							sRecord.usState = devioValue << false;
							if (bAlarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						}
					}
					else if (boost::iequals(dataAddress, ADD_HUMH))
					{
						if (this->m_eventValue == 21)
						{
							sRecord.usState = devioValue << true;
							if (bAlarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						}
					}
					else if (boost::iequals(dataAddress, ADD_HUMH))
					{
						if (this->m_eventValue == 22)
						{
							sRecord.usState = devioValue << false;
							if (bAlarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						}
					}
					else if (boost::iequals(dataAddress, ADD_HUML))
					{
						if (this->m_eventValue == 23)
						{
							sRecord.usState = devioValue << true;
							if (bAlarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						}
					}
					else if (boost::iequals(dataAddress, ADD_HUML))
					{
						if (this->m_eventValue == 24)
						{
							sRecord.usState = devioValue << false;
							if (bAlarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						}
					}
					else if (boost::iequals(dataAddress, ADD_SNR) && this->m_commonInfos.HasSNR)
					{
						sRecord.usState = devioValue << this->m_commonInfos.SNR;
					}
					else if (boost::iequals(dataAddress, ADD_LNK_QUALITY) && this->m_commonInfos.hasLinkQuality)
					{
						sRecord.usState = devioValue << this->m_commonInfos.LinkQuality;
					}
					else if (boost::iequals(dataAddress, ADD_SEQUENCE_NUMBER) && this->m_commonInfos.hasSeqNumber)
					{
						sRecord.usState = devioValue << this->m_commonInfos.SeqNumber;
					}
					else if (boost::iequals(dataAddress, ADD_RSSI) && this->m_commonInfos.HasRSSI)
					{
						sRecord.usState = devioValue << this->m_commonInfos.RSSI;
					}
					else if (boost::iequals(dataAddress, ADD_DOWNLINK_ALLOWED) && this->m_commonInfos.HasDownlinkAllowed)
					{
						sRecord.usState = devioValue << this->m_commonInfos.DownlinkAllowed;
					}
					else if (boost::iequals(dataAddress, ADD_SIGNAL_LEVEL) && this->m_commonInfos.HasSignalLevel)
					{
						sRecord.usState = devioValue << this->m_commonInfos.SignalLevel;
					}
					else if (boost::iequals(dataAddress, ADD_FCNT) && this->m_commonInfos.Hasfcnt)
					{
						sRecord.usState = devioValue << this->m_commonInfos.fcnt;
					}

					if (sRecord.usState == DEVIO_OK)
					{
						sRecord.sValue = devioValue.value();
						if((oldestRecord == 0)||(sRecord.sTime.ulTimeT >= oldestRecord)) 
							DevIOSetHistoricalRecord(historicalHandle, sRecord);
					}
				}
			}
		}

		// Send Record for unsollicited history
		void DecoderConnit_TH::MsgEvent::SendUnsollData(std::string parameter, HANDLE historicalHandle, bool bAlarm)
		{
			std::string blocAddress = ADD_BLOC;
			std::string dataAddress;
			_DEVIO_HISTO_RECORD sRecord;
			memset(&sRecord, 0, sizeof(sRecord));
			sRecord.usState = DEVIO_OK;
			sRecord.sTime.ulTimeT = this->m_timeStamp;
			blocAddress.copy((PSTR)sRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);

			dataAddress = ADD_KIND;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_commonInfos.m_msgKind;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_COUNTER_FRAMES;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_commonInfos.m_counterFrames;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_RETRY;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.b = this->m_commonInfos.m_retryFlag;
			sRecord.usRecordType = bAlarm ? HISTO_RECORD_TYPE_ALARM : HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_BOOL;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_VERS;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_commonInfos.m_protocolVersion;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_COUNT_RESTART;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_commonInfos.m_countRestart;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_RESTART;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.b = this->m_commonInfos.m_isRestarted;
			sRecord.usRecordType = bAlarm ? HISTO_RECORD_TYPE_ALARM : HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_BOOL;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_TEMPINT;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_DOUBLE;
			sRecord.sValue.d = this->m_tempInt;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_TEMPEXT;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_DOUBLE;
			sRecord.sValue.d = this->m_tempExt;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_HUM;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_DOUBLE;
			sRecord.sValue.d = this->m_hum;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_EVENT;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_eventValue;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			sRecord.usRecordType = bAlarm ? HISTO_RECORD_TYPE_ALARM : HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_BOOL;

			switch (this->m_eventValue)
			{
			case 1:
				dataAddress = ADD_USERACTION;
				dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
				sRecord.sValue.b = TRUE;
				DevIOSetHistoricalRecord(historicalHandle, sRecord);
				break;
			case 3:
				dataAddress = ADD_TEMPINTH;
				dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
				sRecord.sValue.b = TRUE;
				DevIOSetHistoricalRecord(historicalHandle, sRecord);
				break;
			case 4:
				dataAddress = ADD_TEMPINTH;
				dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
				sRecord.sValue.b = FALSE;
				DevIOSetHistoricalRecord(historicalHandle, sRecord);
				break;
			case 5:
				dataAddress = ADD_TEMPINTL;
				dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
				sRecord.sValue.b = TRUE;
				DevIOSetHistoricalRecord(historicalHandle, sRecord);
				break;
			case 6:
				dataAddress = ADD_TEMPINTL;
				dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
				sRecord.sValue.b = FALSE;
				DevIOSetHistoricalRecord(historicalHandle, sRecord);
				break;
			case 10:
				dataAddress = ADD_TEMPEXTH;
				dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
				sRecord.sValue.b = TRUE;
				DevIOSetHistoricalRecord(historicalHandle, sRecord);
				break;
			case 11:
				dataAddress = ADD_TEMPEXTH;
				dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
				sRecord.sValue.b = FALSE;
				DevIOSetHistoricalRecord(historicalHandle, sRecord);
				break;
			case 12:
				dataAddress = ADD_TEMPEXTL;
				dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
				sRecord.sValue.b = TRUE;
				DevIOSetHistoricalRecord(historicalHandle, sRecord);
				break;
			case 13:
				dataAddress = ADD_TEMPEXTL;
				dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
				sRecord.sValue.b = FALSE;
				DevIOSetHistoricalRecord(historicalHandle, sRecord);
				break;
			case 21:
				dataAddress = ADD_HUMH;
				dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
				sRecord.sValue.b = TRUE;
				DevIOSetHistoricalRecord(historicalHandle, sRecord);
				break;
			case 22:
				dataAddress = ADD_HUMH;
				dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
				sRecord.sValue.b = FALSE;
				DevIOSetHistoricalRecord(historicalHandle, sRecord);
				break;
			case 23:
				dataAddress = ADD_HUML;
				dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
				sRecord.sValue.b = TRUE;
				DevIOSetHistoricalRecord(historicalHandle, sRecord);
				break;
			case 24:
				dataAddress = ADD_HUML;
				dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
				sRecord.sValue.b = FALSE;
				DevIOSetHistoricalRecord(historicalHandle, sRecord);
				break;
			}
		}

		// Update des infos communues pour pouvoir envoyer dernière valeur en unsollicitedRead
		void DecoderConnit_TH::MsgConfig::updateCommonInfos(CommonInfos& commonInfos)
		{
			commonInfos.m_msgKind = m_commonInfos.m_msgKind;
			commonInfos.m_counterFrames = m_commonInfos.m_counterFrames;
			commonInfos.m_retryFlag = m_commonInfos.m_retryFlag;
			commonInfos.m_hasCountFrames = true;
			commonInfos.m_hasRetryFlag = true;
		}

		// Send Record for sollicited history
		void DecoderConnit_TH::MsgConfig::setRecord(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, HANDLE historicalHandle, bool bAlarm,time_t oldestRecord)
		{
			_DEVIO_HISTO_RECORD sRecord;
			memset(&sRecord, 0, sizeof(sRecord));
			sRecord.usState = DEVIO_OK;

			for (DEVIO_OBJECT_NUMBER i = 0; i < historicalRequest->usNumberOfData; i++)
			{
				DEVIO_SRV_OBJECT& object = historicalRequest->sObject[i];
				std::string blocAddress;
				std::string fullAddress;
				std::string dataAddress;
				std::string deviceId;

				if (DecodeTools::tokenizeItemAddress((PSZ)object.aucAddress, blocAddress, fullAddress, dataAddress, deviceId))
				{
					DevIO::kit::AutoValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);

					strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), blocAddress.c_str());
					strcpy( reinterpret_cast<char*>(sRecord.aucDataAddress), fullAddress.c_str());
					sRecord.usObjectType = object.usType;
					sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
					sRecord.usState = DEVIO_NO_OK;

					if (this->m_isFirst || (!this->m_isFirst && this->m_timeStamp > object.sTime.ulTimeT))
						sRecord.sTime.ulTimeT = this->m_timeStamp;
					else
						continue;

					if (boost::iequals(dataAddress, ADD_KIND))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_msgKind;
					}
					else if (boost::iequals(dataAddress, ADD_COUNTER_FRAMES))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_counterFrames;
					}
					else if (boost::iequals(dataAddress, ADD_RETRY))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_retryFlag;
						if (bAlarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
					}
					else if (boost::iequals(dataAddress, ADD_AES))
					{
						sRecord.usState = devioValue << this->m_isAES;
						if (bAlarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
					}
					else if (boost::iequals(dataAddress, ADD_SPEED))
					{
						sRecord.usState = devioValue << this->m_speed;
					}
					else if (boost::iequals(dataAddress, ADD_PERIODDL))
					{
						sRecord.usState = devioValue << this->m_periodDL;
					}
					else if (boost::iequals(dataAddress, ADD_NETWORK))
					{
						sRecord.usState = devioValue << this->m_network;
					}
					else if (boost::iequals(dataAddress, ADD_ETOFFSET))
					{
						sRecord.usState = devioValue << this->m_eToffset;
					}
					else if (boost::iequals(dataAddress, ADD_ETACC))
					{
						sRecord.usState = devioValue << this->m_eTacc;
					}
					else if (boost::iequals(dataAddress, ADD_TEMPLOW))
					{
						sRecord.usState = devioValue << this->m_tempExtLow;
					}
					else if (boost::iequals(dataAddress, ADD_TEMPHIGH))
					{
						sRecord.usState = devioValue << this->m_tempExtHigh;
					}
					else if (boost::iequals(dataAddress, ADD_SNR) && this->m_commonInfos.HasSNR)
					{
						sRecord.usState = devioValue << this->m_commonInfos.SNR;
					}
					else if (boost::iequals(dataAddress, ADD_LNK_QUALITY) && this->m_commonInfos.hasLinkQuality)
					{
						sRecord.usState = devioValue << this->m_commonInfos.LinkQuality;
					}
					else if (boost::iequals(dataAddress, ADD_SEQUENCE_NUMBER) && this->m_commonInfos.hasSeqNumber)
					{
						sRecord.usState = devioValue << this->m_commonInfos.SeqNumber;
					}
					else if (boost::iequals(dataAddress, ADD_RSSI) && this->m_commonInfos.HasRSSI)
					{
						sRecord.usState = devioValue << this->m_commonInfos.RSSI;
					}
					else if (boost::iequals(dataAddress, ADD_DOWNLINK_ALLOWED) && this->m_commonInfos.HasDownlinkAllowed)
					{
						sRecord.usState = devioValue << this->m_commonInfos.DownlinkAllowed;
					}
					else if (boost::iequals(dataAddress, ADD_SIGNAL_LEVEL) && this->m_commonInfos.HasSignalLevel)
					{
						sRecord.usState = devioValue << this->m_commonInfos.SignalLevel;
					}
					else if (boost::iequals(dataAddress, ADD_FCNT) && this->m_commonInfos.Hasfcnt)
					{
						sRecord.usState = devioValue << this->m_commonInfos.fcnt;
					}

					if (sRecord.usState == DEVIO_OK)
					{
						sRecord.sValue = devioValue.value();	
						DevIOSetHistoricalRecord(historicalHandle, sRecord);
					}
				}
			}
		}

		// Send Record for unsollicited history
		void DecoderConnit_TH::MsgConfig::SendUnsollData(std::string parameter, HANDLE historicalHandle, bool bAlarm)
		{
			std::string blocAddress = ADD_BLOC;
			std::string dataAddress;
			_DEVIO_HISTO_RECORD sRecord;
			memset(&sRecord, 0, sizeof(sRecord));
			sRecord.usState = DEVIO_OK;
			sRecord.sTime.ulTimeT = this->m_timeStamp;
			blocAddress.copy((PSTR)sRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);

			dataAddress = ADD_KIND;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_commonInfos.m_msgKind;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_COUNTER_FRAMES;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_commonInfos.m_counterFrames;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_RETRY;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.b = this->m_commonInfos.m_retryFlag;
			sRecord.usRecordType = bAlarm ? HISTO_RECORD_TYPE_ALARM : HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_BOOL;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_AES;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.b = this->m_isAES;
			sRecord.usRecordType = bAlarm ? HISTO_RECORD_TYPE_ALARM : HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_BOOL;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_SPEED;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_speed;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_PERIODDL;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_periodDL;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_NETWORK;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_network;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_ETOFFSET;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_eToffset;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_ETACC;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_eTacc;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_TEMPLOW;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.d = this->m_tempExtLow;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_DOUBLE;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_TEMPHIGH;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.d = this->m_tempExtHigh;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_DOUBLE;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);
		}

		//Decoder le message
		void DecoderConnit_TH::MessageData::setSnr(double aSNR,unsigned long aTime)
		{	
			if(this->m_msgList.find(aTime) != this->m_msgList.end())
			{
				this->m_msgList[aTime].get()->m_commonInfos.SNR = aSNR;
				this->m_msgList[aTime].get()->m_commonInfos.HasSNR = true;
				this->m_msgList[aTime].get()->m_commonInfos.SNRTimestamp = (long) aTime;
			}
		}
		void DecoderConnit_TH::MessageData::setRssi(double aRssiValue,unsigned long aTime)
		{
			if(this->m_msgList.find(aTime) != this->m_msgList.end())
			{
				this->m_msgList[aTime].get()->m_commonInfos.RSSI = aRssiValue;
				this->m_msgList[aTime].get()->m_commonInfos.HasRSSI = true;
				this->m_msgList[aTime].get()->m_commonInfos.RSSITimestamp = (long) aTime;
			}
		}
		void DecoderConnit_TH::MessageData::setDownlinkAllowed(std::string aDownlinkAllowedStr, unsigned long aTime)
		{
			if (this->m_msgList.find(aTime) != this->m_msgList.end())
			{
				this->m_msgList[aTime].get()->m_commonInfos.DownlinkAllowed = (aDownlinkAllowedStr == "true") ? true : false;
				this->m_msgList[aTime].get()->m_commonInfos.HasDownlinkAllowed = true;
				this->m_msgList[aTime].get()->m_commonInfos.DownlinkAllowedTimestamp = (long)aTime;
			}
		}
		void DecoderConnit_TH::MessageData::setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime)
		{
			if(this->m_msgList.find(aTime) != this->m_msgList.end())
			{
				this->m_msgList[aTime].get()->m_commonInfos.LinkQuality = aLnkQuality;
				this->m_msgList[aTime].get()->m_commonInfos.hasLinkQuality = true;
				this->m_msgList[aTime].get()->m_commonInfos.LinkQualityTimestamp = (long) aTime;
			}
		}
		void DecoderConnit_TH::MessageData::setSeqNumber(unsigned int aSeqNumber,unsigned long aTime)
		{
			if(this->m_msgList.find(aTime) != this->m_msgList.end())
			{
				this->m_msgList[aTime].get()->m_commonInfos.SeqNumber = aSeqNumber;
				this->m_msgList[aTime].get()->m_commonInfos.hasSeqNumber = true;
				this->m_msgList[aTime].get()->m_commonInfos.SeqNumberTimestamp = (long) aTime;
			}
		}
		void DecoderConnit_TH::MessageData::setSignalLevel(BYTE aSignalLevel,unsigned long aTime)
		{
			if(this->m_msgList.find(aTime) != this->m_msgList.end())
			{
				this->m_msgList[aTime].get()->m_commonInfos.SignalLevel = aSignalLevel;
				this->m_msgList[aTime].get()->m_commonInfos.HasSignalLevel = true;
				this->m_msgList[aTime].get()->m_commonInfos.SignalLevelTimestamp = (long) aTime;
			}
		}
		void DecoderConnit_TH::MessageData::setFcnt(unsigned int aFcntValue,unsigned long aTime)
		{
			if(this->m_msgList.find(aTime) != this->m_msgList.end())
			{
				this->m_msgList[aTime].get()->m_commonInfos.fcnt = aFcntValue;
				this->m_msgList[aTime].get()->m_commonInfos.Hasfcnt = true;
				this->m_msgList[aTime].get()->m_commonInfos.fcntTimestamp = (long) aTime;
			}
		}
		bool DecoderConnit_TH::DecodeOneMessage(const std::string& type, const std::string& payload_cleartext, time_t& timestamp,CommonMsg& commonMsg)
		{
			Msg::Ptr msg;
			if (type == "uplink" && payload_cleartext.length() > 0 && timestamp)
			{
				//Data
				std::vector<byte> data = HexStringToBytes(payload_cleartext);

				if (data.size() > 0)
				{
					DecoderConnit_TH::MessageKind kind = (DecoderConnit_TH::MessageKind)((data[0] & 0xF0) >> 4);
					int counterFrames = (data[0] & 0x0E) >> 1;

					if (kind == DecoderConnit_TH::APP_INIT && data.size() >= 12 && m_msgConfig->m_hasValue)
					{
						MsgInit::Ptr msgInit(new MsgInit()) ;
						msgInit->m_isFirst = m_bFlagInit;
						msgInit->m_hasValue = true;
						msgInit->m_commonInfos.m_msgKind = kind;
						msgInit->m_commonInfos.m_counterFrames = counterFrames;
						msgInit->m_commonInfos.m_isRestarted = (data[0] & 0x01) != 0;
						//Byte 1 
						msgInit->m_commonInfos.m_protocolVersion = (data[1] & 0xF0) >> 4;
						//BYte 1 -- 12
						time_t timeMesure = timestamp;	
						//T0
						int TempExt = (((data[1] & 0x0F) << 3) + ((data[2] & 0xE0) >> 5));
						msgInit->m_tempExt[timeMesure] = TempExt * getRealAccuracy(m_msgConfig->m_eTacc) + getRealOffset(m_msgConfig->m_eToffset);
						//H0
						int HumExt = ((data[6] & 0x03) << 5) + ((data[7] & 0xF8) >> 3);
						msgInit->m_humExt[timeMesure] = HumExt;
						//T-2
						timeMesure = timeMesure - 3600*2 / m_msgConfig->m_speed;
						TempExt = (((data[2] & 0x1F) << 2) + ((data[3] & 0xC0) >> 6));
						msgInit->m_tempExt[timeMesure] = TempExt * getRealAccuracy(m_msgConfig->m_eTacc) + getRealOffset(m_msgConfig->m_eToffset);
						//H-2
						HumExt = ((data[7] & 0x07) << 4) + ((data[8] & 0xF0) >> 4);
						msgInit->m_humExt[timeMesure] = HumExt;
						//T-4
						timeMesure = timeMesure - 3600 * 2 / m_msgConfig->m_speed;
						TempExt = (((data[3] & 0x3F) << 1) + ((data[4] & 0x80) >> 7));
						msgInit->m_tempExt[timeMesure] = TempExt * getRealAccuracy(m_msgConfig->m_eTacc) + getRealOffset(m_msgConfig->m_eToffset);
						//H-4
						HumExt = (((data[8] & 0x0F) << 3) + ((data[9] & 0xE0) >> 5));
						msgInit->m_humExt[timeMesure] = HumExt;
						//T-6
						timeMesure = timeMesure - 3600 * 2 / m_msgConfig->m_speed;
						TempExt = (data[4] & 0x7F);
						msgInit->m_tempExt[timeMesure] = TempExt * getRealAccuracy(m_msgConfig->m_eTacc) + getRealOffset(m_msgConfig->m_eToffset);
						//H-6
						HumExt = (((data[9] & 0x1F) << 2) + ((data[10] & 0xC0) >> 6));
						msgInit->m_humExt[timeMesure] = HumExt;
						//T-8
						timeMesure = timeMesure - 3600 * 2 / m_msgConfig->m_speed;
						TempExt = ((data[5] & 0xFE) >> 1);
						msgInit->m_tempExt[timeMesure] = TempExt * getRealAccuracy(m_msgConfig->m_eTacc) + getRealOffset(m_msgConfig->m_eToffset);
						//H-8
						HumExt = (((data[10] & 0x3F) << 1) + ((data[11] & 0x80) >> 7));
						msgInit->m_humExt[timeMesure] = HumExt;
						//T-10
						timeMesure = timeMesure - 3600 * 2 / m_msgConfig->m_speed;
						TempExt = (((data[5] & 0x01) << 6) + ((data[6] & 0xFC) >> 2));
						msgInit->m_tempExt[timeMesure] = TempExt * getRealAccuracy(m_msgConfig->m_eTacc) + getRealOffset(m_msgConfig->m_eToffset);
						//H-10
						HumExt = (data[11] & 0x7F);
						msgInit->m_humExt[timeMesure] = HumExt;

						while (m_msgData.m_msgList.find(timestamp) != m_msgData.m_msgList.end())
						{
							timestamp = timestamp - 1;
						}
						msgInit->updateCommonInfos(m_commonInfos);
						msgInit->m_timeStamp = timestamp;
						msg = msgInit;
					}
					else if (kind == DecoderConnit_TH::APP_DATA && data.size() >= 12 && m_msgConfig->m_hasValue)
					{
						MsgData::Ptr msgData(new MsgData());
						msgData->m_isFirst = m_bFlagData;
						msgData->m_hasValue = true;
						time_t timeMesure = timestamp;
						msgData->m_commonInfos.m_msgKind = DecoderConnit_TH::APP_DATA;
						//Byte 0
						msgData->m_commonInfos.m_counterFrames = (data[0] & 0x0E) >> 1;
						msgData->m_commonInfos.m_retryFlag = (data[0] & 0x01) != 0;
						//Byte 1
						msgData->m_commonInfos.m_protocolVersion = (data[1] & 0xF0) >> 4;
						msgData->m_commonInfos.m_countRestart = (data[1] & 0x0E) >> 1;
						msgData->m_commonInfos.m_isRestarted = (data[1] & 0x01) != 0;
						//Byte 2
						unsigned int vdd = (unsigned int)(data[2] & 0x7F);

						if ((data[2] & 0x80) == 0)
						{
							if (msgData->m_commonInfos.m_isRestarted)
							{
								msgData->m_noLoadVoltage = vdd * 0.01 + 2;
							}
							else
							{
								msgData->m_fullVoltage = vdd * 0.01 + 2;
							}
						}
						else
						{
							if (msgData->m_commonInfos.m_isRestarted)
							{
								msgData->m_noLoadVoltage = vdd * 0.01 + 3;
							}
							else
							{
								msgData->m_fullVoltage = vdd * 0.01 + 3;
							}
						}
						//Byte 3 - 11
						for (size_t i = 3; i < data.size(); ++i)
						{
							msgData->m_tempInt[timeMesure] = ((data[i] * 0.5) - 30);
							timeMesure = timeMesure - 6 * 3600 / m_msgConfig->m_speed;
						}

						while (m_msgData.m_msgList.find(timestamp) != m_msgData.m_msgList.end())
						{
							timestamp = timestamp - 1;
						}

						msgData->updateCommonInfos(m_commonInfos);
						msgData->m_timeStamp = timestamp;
						msg = msgData;
					}
					else if (kind == DecoderConnit_TH::APP_EVENT && data.size() >= 5 && m_msgConfig->m_hasValue)
					{
						MsgEvent::Ptr msgEvent(new MsgEvent());
						msgEvent->m_isFirst = m_bFlagEvent;
						msgEvent->m_hasValue = true;
						msgEvent->m_commonInfos.m_msgKind = DecoderConnit_TH::APP_EVENT;
						//Byte 0
						msgEvent->m_commonInfos.m_counterFrames = (data[0] & 0x0E) >> 1;
						msgEvent->m_commonInfos.m_retryFlag = (data[0] & 0x01) != 0;
						//Byte 1
						msgEvent->m_commonInfos.m_protocolVersion = (data[1] & 0xF0) >> 4;
						msgEvent->m_commonInfos.m_countRestart = (data[1] & 0x0E) >> 1;
						msgEvent->m_commonInfos.m_isRestarted = (data[1] & 0x01) != 0;
						//Byte 2
						msgEvent->m_eventValue = data[2];
						//Byte 3
						msgEvent->m_tempInt = data[3]*0.5 -30;
						//Byte 4
						msgEvent->m_tempExt = (data[4] & 0x7F) * getRealAccuracy(m_msgConfig->m_eTacc) + getRealOffset(m_msgConfig->m_eToffset);
						//Byte 5
						msgEvent->m_hum = data[5];

						while (m_msgData.m_msgList.find(timestamp) != m_msgData.m_msgList.end())
						{
							timestamp = timestamp - 1;
						}

						msgEvent->updateCommonInfos(m_commonInfos);
						msgEvent->m_timeStamp = timestamp;
						msg = msgEvent;
					}
					else if (kind == DecoderConnit_TH::APP_CONFIG && data.size() >= 8)
					{
						MsgConfig::Ptr msgConfig(new MsgConfig());
						msgConfig->m_isFirst = m_bFlagConfig;
						msgConfig->m_hasValue = true;
						msgConfig->m_commonInfos.m_msgKind = DecoderConnit_TH::APP_CONFIG;
						//Byte 0
						msgConfig->m_commonInfos.m_counterFrames = (data[0] & 0x0E) >> 1;
						msgConfig->m_commonInfos.m_retryFlag = (data[0] & 0x01) != 0;
						//Byte 1
						msgConfig->m_isAES = (data[1] & 0x80) != 0;
						msgConfig->m_speed = data[1] & 0x7F;

						//Byte 2
						msgConfig->m_eToffset = data[2];
						//Byte 3
						msgConfig->m_eTacc = data[3];
						//Byte 4 -- 7
						msgConfig->m_periodDL = (data[4] & 0xF0) >> 4;
						msgConfig->m_network = data[4] & 0x0F;
						msgConfig->m_tempExtLow = data[5];
						msgConfig->m_tempExtHigh = data[6];
						msgConfig->m_crc = data[7];

						while (m_msgData.m_msgList.find(timestamp) != m_msgData.m_msgList.end())
						{
							timestamp = timestamp - 1;
						}

						msgConfig->updateCommonInfos(m_commonInfos);
						msgConfig->m_timeStamp = timestamp;
						m_msgConfig = msgConfig;
						msg = msgConfig;
					}
				}
				else
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n DecodeMessageTH for MSG(Payload:%s Time:%s) :: Kind of frame unknown or config message not received yet !!")% payload_cleartext % type;
				}
			}

			if (!msg.get())
					return false;
			
			m_msgData.m_msgList[timestamp] = msg;
			
			return true;
		}

		bool DecoderConnit_TH::DecodeMessage(const json_spirit::mArray& dataArray)
		{
			std::vector<std::string> vContextFied;
			DevIO::IoT::DecodeTools::getContextInfos(m_historicalRequest, vContextFied);
			m_bFlagInit		= checkFlag(vContextFied, FLAG_INIT);
			m_bFlagData		= checkFlag(vContextFied, FLAG_DATA);
			m_bFlagEvent		= checkFlag(vContextFied, FLAG_EVENT);
			m_bFlagConfig	= checkFlag(vContextFied, FLAG_CONFIG);
			m_bFlagParam 	= checkFlag(vContextFied, FLAG_PARAM);

			getMsgConfig(m_bFlagParam);

			for (size_t i = dataArray.size(); i-- > 0; )
			{
				
				if (dataArray[i].type() != json_spirit::obj_type)
					return false;

				json_spirit::mObject obj = dataArray[i].get_obj();

				m_piInterface->PrepareDecode(obj,this,m_msgData);
			}
			return SendUHisto();
		}

		// Send Sollicited History
		bool DecoderConnit_TH::SendUHisto()
		{
			if (m_msgConfig->m_hasValue)
			{
				if (!m_msgData.m_msgList.size())
				return false;

				std::set<std::string> flags;

				for (std::map<time_t, boost::shared_ptr<Msg>>::iterator it = m_msgData.m_msgList.begin(); it != m_msgData.m_msgList.end(); ++it)
				{
					it->second->setRecord(m_historicalRequest,m_historicalHandle, m_boolAreAlarms,m_oldestRecord);
					flags.insert(it->second->getFlag());
				}

				std::ostringstream oss;
				oss << ((--m_msgData.m_msgList.end())->first + 1);
				m_contextHistory = oss.str(); // date derniere trame
			
				for (std::set<std::string>::iterator it = flags.begin(); it != flags.end(); ++it) // sauvegarde des flags des trames reçues
				{
					m_contextHistory += FLAG_SEPARATOR;
					m_contextHistory += *it;
				}

				updateContextHistory();
				return true;
			}
			else
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n SendUHistoTH:: Config message not received yet !!");
				return false;
			}
		}

		// Send Unsollicited History
		void  DecoderConnit_TH::SendUnsollData(std::string parameter)
		{
			if (m_msgConfig->m_hasValue)
			{
				std::set<std::string> flags;

				for (std::map<time_t, boost::shared_ptr<Msg>>::iterator it = m_msgData.m_msgList.begin(); it != m_msgData.m_msgList.end(); ++it)
				{
					it->second->SendUnsollData(parameter, m_historicalHandle, m_boolAreAlarms);
					flags.insert(it->second->getFlag());
				}

				std::ostringstream oss;
				oss << ((--m_msgData.m_msgList.end())->first + 1);
				m_contextHistory = oss.str(); // date derniere trame


				for (std::set<std::string>::iterator it = flags.begin(); it != flags.end(); ++it) // sauvegarde des flags des trames reçues
				{
					m_contextHistory += FLAG_SEPARATOR;
					m_contextHistory += *it;
				}

				updateContextHistory();
			}
			else
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n SendUnsollDataTH:: Config message not received yet !!");
			}
		}

		//tirer les infos de configuration pour avoir des valeurs réelles et les bons horodatage
		bool DecoderConnit_TH::getMsgConfig(bool bConfigNotReceived)
		{
			m_msgConfig->m_periodDL = 0;
			m_msgConfig->m_eToffset = 0;
			m_msgConfig->m_eTacc = 0;
			m_msgConfig->m_speed = 0;

			for (DEVIO_OBJECT_NUMBER i = 0; i < m_historicalRequest->usNumberOfData; i++)
			{
				DEVIO_SRV_OBJECT& object = m_historicalRequest->sObject[i];
				std::string blocAddress;
				std::string fullAddress;
				std::string dataAddress;
				std::string deviceId;

				if (DecodeTools::tokenizeItemAddress((PSZ)object.aucAddress, blocAddress, fullAddress, dataAddress, deviceId))
				{
					if (boost::iequals(dataAddress, ADD_PERIODDL))
					{
						m_msgConfig->m_periodDL = object.sValue.us;
					}
					else if (boost::iequals(dataAddress, ADD_ETOFFSET))
					{
						m_msgConfig->m_eToffset = object.sValue.us;
					}
					else if (boost::iequals(dataAddress, ADD_ETACC))
					{
						m_msgConfig->m_eTacc = object.sValue.us;
					}
					else if (boost::iequals(dataAddress, ADD_SPEED))
					{
						m_msgConfig->m_speed = object.sValue.us;
					}
				}
			}

			// paramètres config par defaut en dur si le paramètre est a 0
			// paramètres config par defaut en dur si le paramètre est a 0 
			if(bConfigNotReceived) //le 0 peut être le vrai paramètre d'un message CONFIG
			{
				if(m_msgConfig->m_periodDL == 0) 
					m_msgConfig->m_periodDL = 3;
				if(m_msgConfig->m_eToffset == 0)
					m_msgConfig->m_eToffset = 36;
				if(m_msgConfig->m_eTacc    == 0)
					m_msgConfig->m_eTacc    = 1;
			}
			if(m_msgConfig->m_speed	   == 0)
				m_msgConfig->m_speed    = 1;
			m_msgConfig->m_hasValue = true;
			return true;
		}

		double DecoderConnit_TH::getRealOffset(int offset)
		{
			return offset - 50;
		}

		double DecoderConnit_TH::getRealAccuracy(int accuracy)
		{
			return pow((double)2, (int)(-1*accuracy));
		}

		void DecoderConnit_TH::updateContextHistory()
		{
			if (m_contextHistory.length())
			{
				std::string old = std::string((PSZ) m_historicalRequest->sHistorical.achIEContext);
				size_t found = old.find(FLAG_PARAM);
				if( found != std::string::npos )
				{
					m_contextHistory += FLAG_SEPARATOR;
					m_contextHistory += FLAG_PARAM;
				}
				else
				{
					found = m_contextHistory.find(FLAG_CONFIG);
					if( found != std::string::npos )
					{
						m_contextHistory += FLAG_SEPARATOR;
						m_contextHistory += FLAG_PARAM;
					}
				}		
				strcpy(m_historicalRequest->sHistorical.achIEContext, m_contextHistory.c_str());
			}
		}

		void DecoderConnit_TH::DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink,std::string Model,bool isPayLoad,std::string deviceID,bool OneDevice,std::string coeff,std::set<byte> Slaves)
		{
			isblocDownlink = true;
			if (isPayLoad)
			{
				DecodeTools::addDataToBlock(m_interface,blocDownlink, ADD_PAY_LOAD_W,	ADD_PAY_LOAD_W,		DEVIO_DATA_ARRAY,deviceID,OneDevice);
			}
			else
			{
				DecodeTools::addDataToBlock(m_interface,blocDownlink, ADD_AES_W,		ADD_AES_W,		DEVIO_DATA_BOOL,deviceID,OneDevice);
				DecodeTools::addDataToBlock(m_interface,blocDownlink, ADD_SPEED_W,		ADD_SPEED_W,	DEVIO_DATA_USHORT,deviceID,OneDevice);
				DecodeTools::addDataToBlock(m_interface,blocDownlink, ADD_PERIODDL_W,	ADD_PERIODDL_W, DEVIO_DATA_USHORT,deviceID,OneDevice);
				DecodeTools::addDataToBlock(m_interface,blocDownlink, ADD_NETWORK_W,	ADD_NETWORK_W,	DEVIO_DATA_USHORT,deviceID,OneDevice);
				DecodeTools::addDataToBlock(m_interface,blocDownlink, ADD_INFOTIC_W,	ADD_INFOTIC_W,	DEVIO_DATA_BOOL,deviceID,OneDevice);
				DecodeTools::addDataToBlock(m_interface,blocDownlink, ADD_SCENARIO_W,	ADD_SCENARIO_W, DEVIO_DATA_USHORT,deviceID,OneDevice);
				DecodeTools::addDataToBlock(m_interface,blocDownlink, ADD_ACCINDEX_W,	ADD_ACCINDEX_W, DEVIO_DATA_USHORT,deviceID,OneDevice);
				DecodeTools::addDataToBlock(m_interface,blocDownlink, ADD_ACCDELTA_W,	ADD_ACCDELTA_W, DEVIO_DATA_USHORT,deviceID,OneDevice);
				DecodeTools::addDataToBlock(m_interface,blocDownlink, ADD_TEMPLOW_W,	ADD_TEMPLOW_W,	DEVIO_DATA_USHORT,deviceID,OneDevice);
				DecodeTools::addDataToBlock(m_interface,blocDownlink, ADD_TEMPHIGH_W,	ADD_TEMPHIGH_W, DEVIO_DATA_USHORT,deviceID,OneDevice);
			}

			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_RETRY,			DEVIO_DATA_BOOL,	ADD_RETRY, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_KIND,			DEVIO_DATA_USHORT,	isFr? "TypeMessage":"MessageKind", "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_COUNTER_FRAMES,	DEVIO_DATA_USHORT,	ADD_COUNTER_FRAMES, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_VERS,			DEVIO_DATA_USHORT,	ADD_VERS, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_COUNT_RESTART,	DEVIO_DATA_USHORT,	ADD_COUNT_RESTART, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_RESTART,		DEVIO_DATA_BOOL,	ADD_RESTART, "",Model,deviceID, "","",OneDevice);

			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_TEMPEXT,		DEVIO_DATA_DOUBLE,	ADD_TEMPEXT, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_HUM,			DEVIO_DATA_DOUBLE,	ADD_HUM, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_VDD0,			DEVIO_DATA_DOUBLE,	ADD_VDD0, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_VDD,			DEVIO_DATA_DOUBLE,	ADD_VDD, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_TEMPINT,		DEVIO_DATA_DOUBLE,	ADD_TEMPINT, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_TEMPEXTH,		DEVIO_DATA_BOOL,	ADD_TEMPEXTH, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,	ADD_TEMPEXTL,		DEVIO_DATA_BOOL,	ADD_TEMPEXTL, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_TEMPINTH,		DEVIO_DATA_BOOL,	ADD_TEMPINTH, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_TEMPINTL,		DEVIO_DATA_BOOL,	ADD_TEMPINTL, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_HUMH,			DEVIO_DATA_BOOL,	ADD_HUMH, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_HUML,			DEVIO_DATA_BOOL,	ADD_HUML, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_EVENT,			DEVIO_DATA_USHORT,	ADD_EVENT, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_USERACTION,		DEVIO_DATA_BOOL,	ADD_USERACTION, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_ERROR,			DEVIO_DATA_USHORT,	ADD_ERROR, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_AES,			DEVIO_DATA_BOOL,	ADD_AES, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_SPEED,			DEVIO_DATA_USHORT,	ADD_SPEED, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_PERIODDL,		DEVIO_DATA_USHORT,	ADD_PERIODDL, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_NETWORK,		DEVIO_DATA_USHORT,	ADD_NETWORK, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_ETOFFSET,		DEVIO_DATA_USHORT,	ADD_ETOFFSET, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_ETACC,			DEVIO_DATA_USHORT,	ADD_ETACC, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_TEMPLOW,		DEVIO_DATA_USHORT,	ADD_TEMPLOW, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_TEMPHIGH,		DEVIO_DATA_USHORT,	ADD_TEMPHIGH, "",Model,deviceID, "","",OneDevice);
		}
	}
}

