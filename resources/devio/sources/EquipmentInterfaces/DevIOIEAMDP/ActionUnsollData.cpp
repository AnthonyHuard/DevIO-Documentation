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
   #pragma warning( disable : 4275 4251 )
#endif

#include "stdafx.h"
#include "ActionUnsollData.h"
#include "Interface.h"

namespace DevIO { namespace AMDPIE {

ActionUnsollData::ActionUnsollData(Equipment & equipment, Equipment::s_msgInfo& msgInfo)
	: Action( equipment )
	, m_msgInfo(msgInfo)
{
	m_now =  DevIOTime::now();
}

std::string ActionUnsollData::traceName() const
{
	return "receiving unsollicited Data";
}

void ActionUnsollData::clean()
{
	Action::clean();
}

Action::Result ActionUnsollData::start()
{
	json_spirit::mValue jsonData;
	if(!json_spirit::read_string(m_msgInfo.frame, jsonData))
	{
		m_equipment.sendACK(m_msgInfo.topicName, m_msgInfo.qos, m_msgInfo.msgid, m_msgInfo.reqid, "ActionUnsollData : receiving unsollicited data");
		return Failed;
	}

	if( jsonData.type() != json_spirit::obj_type)
	{
		m_equipment.sendACK(m_msgInfo.topicName, m_msgInfo.qos, m_msgInfo.msgid, m_msgInfo.reqid, "ActionUnsollData : receiving unsollicited data");
		return Failed;
	}

	json_spirit::mObject obj = jsonData.get_obj();
	if(m_msgInfo.topicName == m_equipment.id.equipmentAddress + "/AME.Result.Received")
		return sendUnsollicitedOneBloc(obj);
	else if(m_msgInfo.topicName == m_equipment.id.equipmentAddress + "/AME.Result.Get/rpc")
	{
		json_spirit::mObject result;
		bool isError = false;
		ActionData::decodeRpcJSON(obj,result,isError);
		if(isError)
		{
			ActionData::getError(obj);
			m_equipment.sendACK(m_msgInfo.topicName, m_msgInfo.qos, m_msgInfo.msgid, m_msgInfo.reqid, "ActionUnsollData : receiving unsollicited result with error");
			return Failed;
		}
		else
			return sendUnsollicitedOneBloc(result);
	}
	else if(m_msgInfo.topicName == m_equipment.id.equipmentAddress + "/AME.Program.Selected")
		return sendUnsollicitedOneData(obj);
	
	m_equipment.sendACK(m_msgInfo.topicName, m_msgInfo.qos, m_msgInfo.msgid, m_msgInfo.reqid, "ActionUnsollData : sendUnsollicitedData");
	return Completed;
}

Action::Result ActionUnsollData::sendUnsollicitedOneData(json_spirit::mObject& obj)
{
	ULONG usLen = sizeof(DEVIO_SRV_READ);
	DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead( (PDEVIO_SRV_READ)DevIOMemAlloc(usLen) );
	memset(pSrvRead.get(), 0, usLen);

	pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
	pSrvRead->hEquipmentHandle						= DEVIO_NO_HANDLE;
	pSrvRead->hBlocHandle							= DEVIO_NO_HANDLE;
	pSrvRead->sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
	pSrvRead->usBlocTypeIO							= DEVIO_INPUT_OUTPUT;
	pSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;
	pSrvRead->usNumberOfData = 1;

	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress),m_equipment.id.equipmentAddress.c_str());
	strcpy(reinterpret_cast<char*>(pSrvRead->sObject[0].aucAddress),SELECTED_PRG);
	pSrvRead->sObject[0].usTypeIO = DEVIO_INPUT;
	pSrvRead->sObject[0].usState	= DEVIO_OK;
	pSrvRead->sObject[0].usType	= DEVIO_DATA_BYTE;
	pSrvRead->sObject[0].hHandle = DEVIO_NO_HANDLE;
	pSrvRead->sObject[0].sTime = m_now;

	json_spirit::mObject::iterator it = obj.find("num");
	if (it != obj.end())
	{
		DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(pSrvRead->sObject[0].usType), pSrvRead->sObject[0].sValue );
		pSrvRead->sObject[0].usState = devioValue << (byte)it->second.get_int();

	}
	
	DevIOReqSendL( (PSZ) Interface::global().serverName().c_str(),
				DEVIO_RID_UNSOLLICITED_READ,
				pSrvRead.get(),
				usLen,
				DEVIO_PRIORITY_MIDLE_HIGHT);
	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());

	m_equipment.sendACK(m_msgInfo.topicName, m_msgInfo.qos, m_msgInfo.msgid, m_msgInfo.reqid, "receiving unsollicited data");
	return Completed;
}
Action::Result ActionUnsollData::sendUnsollicitedOneBloc(json_spirit::mObject& obj)
{
	ULONG ulStrLen0 = 0, ulStrLen = 0;
	for (ActionData::RecordList::const_iterator il = ActionData::resultRecord.begin(); il != ActionData::resultRecord.end(); ++il)
	{
		if (il->type == DEVIO_DATA_ARRAY)
		{
			json_spirit::mObject::iterator it = obj.find(il->address);
			if (it != obj.end())
				ulStrLen0 += it->second.get_array().size();
		}
		else if (il->type == DEVIO_DATA_STRING)
		{
			json_spirit::mObject::iterator it = obj.find(il->address);
			if (it != obj.end())
				ulStrLen0 += it->second.get_str().size() * sizeof(USHORT);
		}
	}

	ULONG usLen = sizeof(DEVIO_SRV_READ) + (ActionData::resultRecord.size() - 1)* sizeof( DEVIO_SRV_OBJECT ) + ulStrLen0;
	DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead( (PDEVIO_SRV_READ)DevIOMemAlloc(usLen) );
	memset(pSrvRead.get(), 0, usLen);

	PCHAR pvData = (PCHAR)pSrvRead.get() + sizeof(DEVIO_SRV_READ) + (ActionData::resultRecord.size()-1) * sizeof(DEVIO_SRV_OBJECT);
	PCHAR pvData0 = pvData;

	pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
	pSrvRead->hEquipmentHandle						= DEVIO_NO_HANDLE;
	pSrvRead->hBlocHandle							= DEVIO_NO_HANDLE;
	pSrvRead->sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
	pSrvRead->usBlocTypeIO							= DEVIO_INPUT_OUTPUT;
	pSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;
	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), m_equipment.id.equipmentAddress.c_str());
	strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), "RESULT");

	DevIOTime now = DevIOTime::now();
	int curObject = 0;
	for (ActionData::RecordList::const_iterator i = ActionData::resultRecord.begin(); i != ActionData::resultRecord.end(); ++i)
	{
		std::string search_address = i->address;
		json_spirit::mObject::iterator it = obj.find(search_address);
		if (it != obj.end())
		{
			DEVIO_SRV_OBJECT& object = pSrvRead->sObject[curObject];
			
			strcpy((PSZ)object.aucAddress, search_address.c_str());
			object.sTime = now;
			object.hHandle = DEVIO_NO_HANDLE;
			object.usTypeIO = DEVIO_INPUT;
			object.usType = i->type;

			if (object.usType == DEVIO_DATA_ARRAY)
			{
				object.sValue.sBuffer.usObjectType = DEVIO_DATA_BYTE;
				object.sValue.sBuffer.usLength = 0;
				object.sValue.sBuffer.usLengthMax = it->second.get_array().size();
				object.sValue.sBuffer.pvData = pvData;
				pvData += object.sValue.sBuffer.usLengthMax;
				ulStrLen += object.sValue.sBuffer.usLengthMax;
			}
			else if(object.usType == DEVIO_DATA_STRING)
			{
				object.sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
				object.sValue.sBuffer.usLength = 0;
				object.sValue.sBuffer.usLengthMax = it->second.get_str().size() * sizeof(USHORT);
				object.sValue.sBuffer.pvData = pvData;
				pvData += object.sValue.sBuffer.usLengthMax;
				ulStrLen += object.sValue.sBuffer.usLengthMax;
			}

			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
			switch(it->second.type()) 
			{
				case json_spirit::array_type:
					{
						json_spirit::mArray js_array = it->second.get_array();
						m_equipment.decodeAMDPArray(js_array, object, devioValue, i->address);
					}
					break;
				case json_spirit::str_type:
					m_equipment.amdpStringtoByte(object, devioValue, i->address, it->second.get_str());
					break;
				case json_spirit::bool_type: 
					object.usState = devioValue << it->second.get_bool();
					break;
				case json_spirit::int_type:
					object.usState = devioValue << it->second.get_int();
					break;
				case json_spirit::real_type: 
					object.usState = devioValue << it->second.get_real();
					break;
				default:
					break;
			}

			curObject++;
		}
		else if(search_address == "result_num")
		{
			DEVIO_SRV_OBJECT& object = pSrvRead->sObject[curObject];

			strcpy((PSZ)pSrvRead->sObject[curObject].aucAddress, search_address.c_str());
			pSrvRead->sObject[curObject].sTime = now;
			pSrvRead->sObject[curObject].hHandle = DEVIO_NO_HANDLE;
			pSrvRead->sObject[curObject].usTypeIO = DEVIO_INPUT;
			pSrvRead->sObject[curObject].usType = i->type;

			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
			boost::regex ra("[0-9]+_(N[0-9]+_)?[0-9]+");
			boost::cmatch mr;
			if (boost::regex_match( m_msgInfo.reqid.c_str(), mr, ra ) ) //reqid : amdpNO_N[num]_S[stepnum]_count
			{
				std::string num = mr.str(1);
				num.erase(num.begin()); //erase N
				num.erase(num.end() - 1); //erase _
				object.usState = devioValue << atoi(num.c_str());
			}
			else
				object.usState = devioValue << -1;
		
			curObject++;
		}
	}

	pSrvRead->usNumberOfData = curObject;
	if (ulStrLen != 0 && curObject != ActionData::resultRecord.size())
	{
		pvData = (PCHAR)pSrvRead.get() + sizeof(DEVIO_SRV_READ) + (curObject - 1) * sizeof(DEVIO_SRV_OBJECT);
		memmove(pvData, pvData0, ulStrLen);
	}

	DevIOReqSendL( (PSZ) Interface::global().serverName().c_str(),
				DEVIO_RID_UNSOLLICITED_READ,
				pSrvRead.get(),
				sizeof(DEVIO_SRV_READ) + (curObject - 1) * sizeof(DEVIO_SRV_OBJECT)+ ulStrLen,
				DEVIO_PRIORITY_MIDLE_HIGHT);

	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());

	m_equipment.sendACK(m_msgInfo.topicName, m_msgInfo.qos, m_msgInfo.msgid, m_msgInfo.reqid, "receiving unsollicited result");
	return Completed;
}
} }
