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

#ifdef _MSC_VER
   #pragma warning( disable : 4244 4275 4786 4251 4503)
#endif

#include "DecoderJSON.h"
#include "JSON.h"
#include <DevIOKitValue.h>
#include <DevIoKitMemory.h>

namespace DevIO { namespace IoT {

void DecoderJSON::MessageData::operator=(const MessageData& msgData)
{
	if( msgData.HasTimestamp && (msgData.Timestamp > Timestamp ) )
	{
		Timestamp = msgData.Timestamp;
		HasTimestamp = msgData.HasTimestamp;
	}
} 
//////////////////////////////////////////////////////////////////////////////////////////////
DecoderJSON::DecoderJSON(IInterface *piInterface,std::string model,DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName,const std::string& intf)
	: IDecoder(piInterface,model,historicalRequest,serverName,intf)
{
}
//Decoder le message
bool DecoderJSON::DecodeOneMessage(const std::string& type,const std::string& strPayload_decoder,time_t& timestamp,CommonMsg& commonMsg)
{
	MessageData& msgData= static_cast<MessageData&>(commonMsg);
	json_spirit::mValue JsonData;
	if(!json_spirit::read_string(strPayload_decoder, JsonData))
	{
		return false;
	}
	json_spirit::mObject &obj = JsonData.get_obj();
	if (type == "uplink" && !obj.empty() && timestamp)
	{
		msgData.Timestamp = timestamp ;
		msgData.HasTimestamp = true;
		for (json_spirit::mObject::iterator itr = obj.begin(); itr != obj.end(); ++itr)
		{
			dataStruct sdata;
			switch(itr->second.type()) 
			{
				case json_spirit::bool_type: 
					sdata.type = DEVIO_OBJECTS_LOGICAL;
					sdata.devioValue.b = itr->second.get_bool();
					break;
				case json_spirit::int_type:
					sdata.type = DEVIO_OBJECTS_INTEGER;
					sdata.devioValue.i = itr->second.get_int();
					break;
				case json_spirit::real_type: 
					sdata.type = DEVIO_OBJECTS_REAL;
					sdata.devioValue.d = itr->second.get_real();
					break;
				case json_spirit::str_type:
					sdata.type = DEVIO_OBJECTS_ARRAY;
					sdata.strvalue = itr->second.get_str();
					break;
				default:
					break;
			}

			sdata.name =  makeParameter(itr->first, msgData.Timestamp);
			msgData.data.push_back(sdata);
		}
	}

 return true;
}
bool DecoderJSON::DecodeMessage(const json_spirit::mArray& dataArray)
{
	for( unsigned short i = dataArray.size(); i-- > 0; )
	{
		if( dataArray[i].type() != json_spirit::obj_type )
			return false;

		MessageData msgData;
		json_spirit::mObject obj = dataArray[i].get_obj();

		
		m_piInterface->PrepareDecode(obj,this,msgData);

		if (msgData.data.size() > 0 && msgData.HasTimestamp)
		{
			lastValidMsgData.data = msgData.data; // Sauvegarder le dernier historique valide temporairement
			lastValidMsgData.Timestamp = msgData.Timestamp;
			long lastSampleDate = 0;
			std::string sLastSampledate(m_historicalRequest->sHistorical.achIEContext); // date (TimeStamp) de l'échantillion le plus récent dans le context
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
			if (lastValidMsgData.data.size() > 0 && lastValidMsgData.HasTimestamp)
				unsolicitedSend(lastValidMsgData); //Dernier Historique ----> Envoyer unsolicitedRead du dernier historique valide
		}
	}
	return true;
}

void DecoderJSON::setRecord(MessageData& msgData)
{
	_DEVIO_HISTO_RECORD sRecord;
	memset(&sRecord,0,sizeof(sRecord));
	sRecord.usState = DEVIO_OK;
	sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;			
	sRecord.sTime.ulTimeT = (ULONG)msgData.Timestamp;

	for(DEVIO_OBJECT_NUMBER i=0; i < m_historicalRequest->usNumberOfData; i++)
	{
		DEVIO_SRV_OBJECT& object = m_historicalRequest->sObject[i];
		std::string blocAddress;
		std::string fullAddress;
		std::string dataAddress;
		std::string deviceId;

		if( DecodeTools::tokenizeItemAddress((PSZ)object.aucAddress, blocAddress, fullAddress, dataAddress, deviceId) )
		{
			DevIO::kit::AutoValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);

			strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), blocAddress.c_str());
			strcpy( reinterpret_cast<char*>(sRecord.aucDataAddress), fullAddress.c_str());
			sRecord.usObjectType = object.usType;
			sRecord.usState = DEVIO_NO_OK;

			for(size_t j=0; j< msgData.data.size(); j++)
			{
				dataStruct& data = msgData.data[j];
				std::string jsonAddress = data.name;
				if (data.name.valid() && boost::iequals(dataAddress, jsonAddress))
				{
					if(data.type == DEVIO_OBJECTS_INTEGER)
						sRecord.usState = devioValue << data.devioValue.i;
					else if(data.type == DEVIO_OBJECTS_REAL)
						sRecord.usState = devioValue << data.devioValue.d;
					else if(data.type == DEVIO_OBJECTS_LOGICAL)
						sRecord.usState = devioValue << data.devioValue.b;
					else if(data.type == DEVIO_OBJECTS_ARRAY)
						sRecord.usState = devioValue << data.strvalue;

					break;
				}
			}

			if (sRecord.usState == DEVIO_OK)
			{
				sRecord.sValue = devioValue.value();
				DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
			}	
		}
	}
}

void DecoderJSON::unsolicitedSend(MessageData& msgData,bool realunsoll)
{
	ULONG ulLen = 0;
	ulLen = sizeof(DEVIO_SRV_READ) + (msgData.data.size()-1) * sizeof( DEVIO_SRV_OBJECT );
	for(size_t usCmp=0; usCmp < msgData.data.size(); usCmp++)
	{
		if(msgData.data[usCmp].type == DEVIO_OBJECTS_ARRAY)
			ulLen += msgData.data[usCmp].devioValue.sBuffer.usLengthMax;
	}

	DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead( (PDEVIO_SRV_READ)DevIOMemAlloc(ulLen) );
	memset(pSrvRead.get(), 0, sizeof(ulLen));
			
	pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
	pSrvRead->hEquipmentHandle						= DEVIO_NO_HANDLE;
	pSrvRead->hBlocHandle							= DEVIO_NO_HANDLE;
	pSrvRead->sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
	pSrvRead->usBlocTypeIO							= DEVIO_INPUT;
	pSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;

	pSrvRead->usNumberOfData = msgData.data.size();

	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), reinterpret_cast<char*>(m_historicalRequest->aucEquipmentAddress));
	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentCallAddress), reinterpret_cast<char*>(m_historicalRequest->aucEquipmentCallAddress));

	std::string blocAddress;
	std::string fullAddress;
	std::string dataAddress;
	std::string deviceId;

	if(!realunsoll)
	{
		if( !DecodeTools::tokenizeItemAddress((PSZ)m_historicalRequest->sObject[0].aucAddress, blocAddress, fullAddress, dataAddress, deviceId) )
		{
			return;
		}
	}
	else
	{
		std::string Address((PSZ)m_historicalRequest->sHistorical.aucDirFileEquipment);
		size_t found = Address.find(ADD_RESS_SEPARATOR);
		if( found == std::string::npos )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nunsolicitedSend Invalid address:%s ") % Address;
			return ;
		}
		deviceId = Address.substr(0,found);
		blocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
	}

	if(blocAddress.length())
	{
		strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), blocAddress.c_str());
		for(size_t usCmp=0; usCmp < msgData.data.size(); usCmp++)
		{
			
			std::string aucAddress= deviceId + ((deviceId != "")?ADD_RESS_SEPARATOR:"");
			pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT;
			pSrvRead->sObject[usCmp].usState = DEVIO_OK;
			pSrvRead->sObject[usCmp].usType = msgData.data[usCmp].type;
			pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Timestamp;
			aucAddress += msgData.data[usCmp].name;
			if(msgData.data[usCmp].type == DEVIO_OBJECTS_ARRAY)
			{
				pSrvRead->sObject[usCmp].sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
				pSrvRead->sObject[usCmp].sValue.sBuffer.usLengthMax = msgData.data[usCmp].strvalue.size() *2;
				pSrvRead->sObject[usCmp].sValue.sBuffer.usLength = msgData.data[usCmp].strvalue.size() *2;
				pSrvRead->sObject[usCmp].sValue.sBuffer.pvData = ((PCHAR)pSrvRead.get()) + sizeof(DEVIO_SRV_READ) + (msgData.data.size()-1) * sizeof( DEVIO_SRV_OBJECT );
				DevIO::kit::RefValue devioValue(DEVIO_DATA_STRING, pSrvRead->sObject[usCmp].sValue );
				pSrvRead->sObject[usCmp].usState = devioValue << msgData.data[usCmp].strvalue;
			}
			else
				pSrvRead->sObject[usCmp].sValue = msgData.data[usCmp].devioValue;

			strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());

		}
		
		DevIOReqSendL( (char*)m_serverName.c_str(),
				DEVIO_RID_UNSOLLICITED_READ,
				pSrvRead.get(),
				ulLen,
				DEVIO_PRIORITY_MIDLE_HIGHT);

		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());
	}
}
}}