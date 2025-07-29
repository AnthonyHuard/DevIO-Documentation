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

#ifndef _texie_ActionGetPressure_h_
#define _texie_ActionGetPressure_h_

#include "Action.h"
#include "DevIoKitAutoRequest.h"
#include "Station.h"

namespace DevIO { namespace TexIE
{

	
	class ActionGetPressure : public Action
	{
		public:
			typedef DevIOSharedPtr<ActionGetPressure> Ptr;

			ActionGetPressure( Equipment & equipment , USHORT address);
			USHORT status() const { return m_status; }

			Pressure pressure;
		

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventModbus & event);

			bool m_first;
			USHORT m_status;
			USHORT m_address;
			std::string m_pressureName;

			static const USHORT m_pressureWordQuantity;
	};


} }

#endif // _texie_ActionGetStation_h_
