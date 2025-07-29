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

#ifndef _texie_ActionInputsParam_h_
#define _texie_ActionInputsParam_h_

#include "Action.h"
#include "DevIoKitAutoRequest.h"
#include "Station.h"

namespace DevIO { namespace TexIE
{
	class ActionGetInputParam : public Action
	{
		public:
			typedef DevIOSharedPtr<ActionGetInputParam> Ptr;

			ActionGetInputParam( Equipment & equipment , USHORT address);
			USHORT status() const { return m_status; }

			InputParam inputParam;
			

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventModbus & event);

			bool m_first;
			USHORT m_status;
			USHORT m_address;
			int m_inputNumber;
			

			static const USHORT m_inputParamWordQuantity;
	};


} }

#endif // _texie_ActionGetStation_h_
