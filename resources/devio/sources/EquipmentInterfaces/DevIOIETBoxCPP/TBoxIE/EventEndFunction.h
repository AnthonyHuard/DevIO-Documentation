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

#ifndef _TBoxie_EventEndFunction_h
#define _TBoxie_EventEndFunction_h

#include "TBoxIE/Event.h"
#include "TBoxIE/EquipmentId.h"
#include "DevIoKitTime.h"

namespace DevIO { namespace TBoxIE
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement en provenance d'un timer
	class EventEndFunction : public Event
	{
		public:
			EventEndFunction(
				const EquipmentId & aId,
				BOOL	abRet, 
				ULONG aErrorCode);

			const EquipmentId id;
			BOOL bRet;
			ULONG ErrorCode;

		protected:
			virtual void process();
	};

} }

#endif // _bacnetie_EventTimerEquipment_h