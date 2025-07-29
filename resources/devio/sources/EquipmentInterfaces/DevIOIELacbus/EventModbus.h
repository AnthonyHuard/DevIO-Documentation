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

#ifndef _lacbusie_EventModbus_h
#define _lacbusie_EventModbus_h

#include <windows.h>	      

#include "DevIO.h"
#include "DevIOKit.h"

extern "C"
{
#include "DevioIEDLLModbus.h"
}

#include "Event.h"

namespace DevIO { namespace LacbusIE
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement en provenance de la DLL Modbus
	class EventModbus : public Event
	{
		public:
			EventModbus(PDEVIOIEDLLSENDRECEIVE modbusEvent);
			~EventModbus();

			PDEVIOIEDLLSENDRECEIVE m_pModbusEvent;

		protected:
			virtual void process();
	};

} }

#endif // _lacbusie_EventModbus_h
