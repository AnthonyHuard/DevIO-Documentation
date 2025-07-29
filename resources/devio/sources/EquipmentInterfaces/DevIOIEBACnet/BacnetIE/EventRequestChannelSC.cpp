//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2023					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "BACnetIE/interface.h"
#include "BACnetIE/EventRequestChannelSC.h"
#include "BACnetIE/Logger.h"

namespace DevIO { namespace BACnetIE {

EventRequestChannelSC::EventRequestChannelSC(
	const std::string& aEquipmentAddress,
	const std::string& aData,
	const std::string& aSource)
	: equipmentAddress(aEquipmentAddress)
	, data(aData)
	, source(aSource)
{
}

void EventRequestChannelSC::process()
{
	EquipmentId equipmentId(
		reinterpret_cast<const unsigned char*>(equipmentAddress.c_str()));

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find(equipmentId);
	if (!equipment)
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) not connected (EventRequestChannelSC)")
			% equipmentId;
		return;
	}

	equipment->processEvent(*this);
}
} }
