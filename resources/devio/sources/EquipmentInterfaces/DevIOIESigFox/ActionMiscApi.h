//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _sigfoxie_ActionMiscApi_h_
#define _sigfoxie_ActionMiscApi_h_

#include "Action.h"
#include "ActionHttp.h"

namespace DevIO { namespace SigFoxIE
{

	class ActionMiscApi : public Action
	{
		public:
			ActionMiscApi(Equipment & equipment);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();

			Result subActionHttpGetCompleted(Result subActionResult, ActionHttp & subAction);

		private:
			bool AddData(const json_spirit::mObject& obj);
			std::string getNextPage(const json_spirit::mObject& obj);
			bool decodeData();
			json_spirit::mArray m_dataArray;
			unsigned long long m_lastReceived;
	};

} }

#endif