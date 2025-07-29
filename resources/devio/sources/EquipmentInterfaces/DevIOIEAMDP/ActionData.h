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

#ifndef _amdp_ActionData_h_
#define _amdp_ActionData_h_

#include "stdafx.h"
#include "Action.h"


namespace DevIO { namespace AMDPIE {

	class ActionData : public Action
	{
		public:

			typedef std::map<size_t,json_spirit::mObject> rpcJsonMap;
			typedef std::map<size_t,json_spirit::mObject>::iterator irpcJsonMap;
			typedef std::pair <size_t,json_spirit::mObject> rpcJsonMap_Pair;

			struct AMDPRecord 
			{
				AMDPRecord() : index(-1), type(0), element(0) {}
				AMDPRecord(int a, USHORT t, const std::string& ad) : index(a), type(t), address(ad) {}
				AMDPRecord(int a, USHORT t, USHORT e, USHORT s, const std::string& ad) : index(a), type(t), element(e), size(s), address(ad) {}

				int index;
				USHORT type;
				USHORT element;
				USHORT size;
				std::string address;
			};

			typedef std::vector<AMDPRecord> RecordList;

			struct AMDPMethod 
			{
				AMDPMethod() : address(0), amdpRecord(0) {}
				AMDPMethod( int a, bool h, const char *d, const char *rgm, const char *rsm)
					: address(a), hasParameter(h),  description(d), rpcGetMethod(rgm), rpcSetMethod(rsm), amdpRecord(0){}

				int address;
				bool hasParameter;
				std::string description;
				std::string rpcGetMethod;
				std::string rpcSetMethod;
				const RecordList* amdpRecord;

			};
			typedef std::vector<AMDPMethod> MethodList;
			static const MethodList methodList;


			static const RecordList toolInfoRecord;
			static const RecordList toolModelRecord;
			static const RecordList resultRecord;
			static const RecordList programRecord;
			static const RecordList calibrationRecord;
			static const RecordList configRecord;
			static const RecordList alarmRecord;
			static const RecordList stepRecord;

			static USHORT decodeRpcJSON(json_spirit::mObject& obj, json_spirit::mObject& result,bool& isError);
			USHORT parseAddressOneData(DEVIO_SRV_OBJECT & object, std::string & s_jsonrpc,size_t amdpNo, USHORT num = 0, USHORT stepnum = 0);
			USHORT parseAddressOneBloc(std::string & s_jsonrpc, size_t amdpNo, USHORT num = 0, USHORT stepnum = 0);
			USHORT setRPCArgs(DEVIO_SRV_OBJECT & object, size_t amdpNo);

			static void getError(json_spirit::mObject& obj);
			void getjsonParamName(DEVIO_SRV_OBJECT & object, json_spirit::mObject& jsonParamName,const std::string& jsonParam);
			void setRpcJsonMap(size_t amdpNo, const std::string& jsonParam,DEVIO_SRV_OBJECT & object, rpcJsonMap & jsonMap, const std::string& obj_name);
			
			ActionData(Equipment & equipment);

		protected:
			virtual Result processEvent(const EventTimerEquipment & evt);

			USHORT m_failureReason;
			std::string getdateTime();
			std::string generateID(const std::string& s_amdpNo);

	};
}}
#endif