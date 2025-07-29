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

#ifndef _MCXIE_ActionReadPlanning_h_
#define _MCXIE_ActionReadPlanning_h_

#include "ActionHttp.h"

namespace DevIO { namespace MCXIE
{

	class ActionReadPlanning : public Action
	{
		public:
			//parametersList
			struct Elem
			{
				std::string addr;
				std::string val;
				std::string err;
			};
			typedef std::map<std::string,Elem>::iterator iElems;
			typedef std::pair<std::string,Elem> Elems_Pair;
			typedef std::map<std::string,Elem> Elems;
			struct Values
			{
				 Elems elems;
			};
			Values m_response;
			std::string m_Query;
			bool checkResponse();
			ActionReadPlanning(Equipment & equipment, std::string Query);

		protected:
			virtual Result start();
			Result subActionHttp(Result subActionResult, ActionHttp & subAction);
			bool ValuesDecoder(std::string xmldata);		

	};

	class ActionReadHVAC : public ActionReadPlanning
	{
		public:
			ActionReadHVAC(Equipment & equipment,std::string range);
		protected:
			virtual std::string traceName() const;
	};

	class ActionReadLight : public ActionReadPlanning
	{
		public:
			ActionReadLight(Equipment & equipment,std::string range);
		protected:
			virtual std::string traceName() const;
	};

	class ActionReadMiscellaneous : public ActionReadPlanning
	{
		public:
			ActionReadMiscellaneous(Equipment & equipment,std::string range);
		protected:
			virtual std::string traceName() const;
	};
	
	class ActionReadBankHolidays : public ActionReadPlanning
	{
		public:
			ActionReadBankHolidays(Equipment & equipment,std::string range);
		protected:
			virtual std::string traceName() const;
	};

} }

#endif
