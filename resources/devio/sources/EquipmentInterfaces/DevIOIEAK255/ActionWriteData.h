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

#ifndef _AK255IE_ActionWriteData_h_
#define _AK255IE_ActionWriteData_h_

#include "ActionReadWriteData.h"
#include "ActionHttp.h"

namespace DevIO { namespace AK255IE
{

	class ActionWriteVal : public Action
	{
	public:
		ActionWriteVal(Equipment & equipment, const std::string& node, const std::string& cid, const std::string& vid, const std::string& val);

	protected:
		virtual std::string traceName() const;
		virtual Result start();
		Result subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction);

	private:
		std::string m_node;
		std::string m_cid;
		std::string m_vid;
		std::string m_val;

	};

	class ActionSetOverrideZone : public Action
	{
	public:
		enum State
		{
			AUTO,
			MANUAL_ON,
			MANUAL_OFF,
			TIMED_ON
		};

		ActionSetOverrideZone(Equipment & equipment, UINT indexZone, State state);

	protected:
		virtual std::string traceName() const;
		virtual Result start();
		Result subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction);

	private:
		UINT m_index;
		State m_state;

	};

	class ActionWriteData : public ActionReadWriteData
	{
		public:
			ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result subActionSetOverrideZoneCompleted(Result subActionResult, ActionSetOverrideZone & subAction);
			virtual Result subActionWriteValCompleted(Result subActionResult, ActionWriteVal & subAction);

	};

} }

#endif
