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

#ifndef _dynasam_ActionWriteButton_h_
#define _dynasam_ActionWriteButton_h_

#include "ActionData.h"

namespace DevIO { namespace DynaSAMIE
{

	class ActionWriteButton : public ActionData
	{
	public:
		ActionWriteButton(Equipment & equipment, bool s);

	protected:
		virtual std::string traceName() const;
		virtual Result start();
		virtual Result processEvent(const EventChannel & evt);

		size_t m_descNo;
		std::string m_response;
		bool m_short;
	};

} }

#endif
