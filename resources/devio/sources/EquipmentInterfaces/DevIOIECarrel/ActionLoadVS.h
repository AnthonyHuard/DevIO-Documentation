//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2016					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _carelie_ActionLoadVS_h_
#define _carelie_ActionLoadVS_h_

#include "ActionReadWritePlannings.h"
#include "ActionHttp.h"

namespace DevIO { namespace CarelIE
{
	class ActionLoadVS : public ActionReadWritePlannings
	{
		public:
			//i node
			struct i
			{
				std::string s0;
				std::string s1;
				std::string a;
			};
			typedef std::queue<i> IntervalNodes;
			//sc node
			struct sc
			{
				std::string tp;
				std::string d;
				std::string m;
				std::string y;
				std::string r;
				std::string e;
				IntervalNodes intervals;
			};
			typedef std::map<std::string,sc>::iterator iScheduleNodes;
			typedef std::pair<std::string,sc> ScheduleNodes_Pair;
			typedef std::map<std::string,sc> ScheduleNodes;
			typedef std::queue<sc> ExceptionScheduleNodes;
			//grp node
			struct grp
			{
				std::string id;
				std::string name;
				std::string tp;
				std::string e;
				ScheduleNodes scheduleWeek;
				ExceptionScheduleNodes exceptionSchedule;
			};
			typedef std::queue<grp> GroupNodes;
			//cat node
			struct cat
			{
				std::string id;
				std::string name;
				std::string icon;
				GroupNodes groups;
			};
			typedef std::queue<cat> CategoryNodes;
			//scheduler 
			struct Scheduler
			{	
				std::string ver;
				CategoryNodes categorys;
			};
			//response
			struct response
			{
				std::string type;
				Scheduler scheduler;
			};
			ActionLoadVS(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest);
		protected:
			virtual std::string traceName() const;
			virtual Result start();
			Result subActionHttp(Result subActionResult, ActionHttp & subAction);
			bool ValuesDecoder(std::string xmldata);
			response m_response;
			DevIO::kit::TimeZone::FileOrderAutoPtr m_fileOrder;
			const std::string m_planningFileName;
			const std::string m_planningParameter;
	};


}}
#endif