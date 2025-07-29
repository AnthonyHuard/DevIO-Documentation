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

#ifndef _AK255IE_ActionConnect_h_
#define _AK255IE_ActionConnect_h_

#include "Action.h"
#include "ActionHttp.h"

namespace DevIO { namespace AK255IE
{

	class ActionReadDateTime : public Action
	{
	public:
		ActionReadDateTime(Equipment & equipment);
		virtual Result subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction);

	protected:

		virtual std::string traceName() const;
		virtual void clean();
		virtual Result start();
		bool getTimeInfos(xmlNode* pXmlRootNode);

	};

	class ActionConnect : public Action
	{
		public:
			ActionConnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
			virtual Result subActionReadDateTimeCompleted(Result subActionResult, ActionReadDateTime & subAction);

		protected:

			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();

			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;
	};



} }

#endif
