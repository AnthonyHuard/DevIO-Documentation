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

#ifndef _texie_ActionWriteSingleRegister_h_
#define _texie_ActionWriteSingleRegister_h_

#include "Action.h"
#include "DevIoKitAutoRequest.h"
#include "Station.h"
#include<vector>

namespace DevIO { namespace TexIE
{

	class ActionWriteSingleRegister : public Action
	{
		public:
			typedef DevIOSharedPtr<ActionWriteSingleRegister> Ptr;

			ActionWriteSingleRegister( Equipment & equipment , USHORT adresse, USHORT value);
			USHORT status() const { return m_status; }

			

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventModbus & event);

			bool m_first;
			USHORT m_status;
			USHORT m_address;
			USHORT m_value;
	};



} }

#endif // _texie_ActionWriteSingleRegister_h_
