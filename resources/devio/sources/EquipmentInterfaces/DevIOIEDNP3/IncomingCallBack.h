//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2023					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _dnp3_IncomingCallBack_h
#define _dnp3_IncomingCallBack_h

#include "Interface.h"

namespace DevIO { namespace DNP3IE {

	// class IncomingCallBack
	class IncomingCallBack
	{
		public:
			typedef std::unordered_map<DNPDEFS_OBJ_GROUP_ID, DNPDEFS_OBJ_GROUP_ID> mapOfObjectGroupEvent;

			static void saCallBack(void* pCallbackParam, MDNPSESN_SA_RESP_INFO* pResponse);
			static void statCallback(void* pCallbackParam, TMWSESN_STAT_EVENT eventType, void* pEventData);
			static void dataCallBack(void* pCallbackParam, TMWSIM_POINT* pPoint, TMWSIM_EVENT_TYPE type, DNPDEFS_OBJ_GROUP_ID objectGroup, TMWTYPES_USHORT pointNumber);
			static void updateDataCallBack(void* pCallbackParam, TMWSIM_POINT* pPoint, TMWSIM_EVENT_TYPE type, DNPDEFS_OBJ_GROUP_ID objectGroup, TMWTYPES_USHORT pointNumber);
			static void unsolCallback(void* pCallbackParam, MDNPSESN_UNSOL_RESP_INFO* pResponse);
		
		private:
			static bool dnp3ToDevIO(TMWSESN* session, TMWSIM_POINT* pPoint, registrationInfo& item);
			static bool dnp3ToDevIOWithNoRegistration(TMWSESN* session, TMWSIM_POINT* pPoint, registrationInfo& item);
			static void dnp3Timestamp(TMWSIM_POINT* point, registrationInfo& item);

			static const mapOfObjectGroupEvent objectGroupsEvent;
	};
}}
#endif
