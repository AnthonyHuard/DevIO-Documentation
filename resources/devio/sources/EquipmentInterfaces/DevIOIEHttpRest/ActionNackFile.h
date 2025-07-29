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

#ifndef _generiqueie_ActionNackFile_h_
#define _generiqueie_ActionNackFile_h_

#include "Action.h"
#include "ActionHttp.h"
#include "Interface.h"


namespace DevIO { namespace GeneriqueIE
{
	class ActionNackFile : public Action
	{
		public:
			ActionNackFile(Equipment & equipment);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();

		private:
			Result subActionHttpGetPostCompleted(Result subActionResult, ActionHttp & subAction);
			void replace(std::string& str, const std::string& from, const std::string& to);
			
	};
} }

#endif