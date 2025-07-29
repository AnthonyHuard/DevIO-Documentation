//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _IEOpPr_EventBLM_h
#define _IEOpPr_EventBLM_h

#include "Event.h"
#include "EquipmentId.h"
#include <DevIoKitAutoRequest.h>

namespace DevIO { namespace IEOpenProtocol {

//-----------------------------------------------------------------------------
/// @brief Représente un évenement en provenance d'un canal
class EventBLM : public Event
{
	public:
		enum Kind { Connection, Streaming };
		EventBLM(EquipmentId const& id, int d, bool c);
		EventBLM(EquipmentId const& id, int d, unsigned int ti, float t, float a);

		Kind kind;
		EquipmentId equipmentId;
		bool connected;
		int deviceId;
		unsigned int timeValue;
		float torqueValue;
		float angleValue;
	
	protected:
		virtual void process();
		void trace();
};

}}

#endif
