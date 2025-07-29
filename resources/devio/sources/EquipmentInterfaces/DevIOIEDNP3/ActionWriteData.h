//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2021					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _dnp3_ActionWriteData_h
#define _dnp3_ActionWriteData_h

#include "ActionReadWriteData.h"

namespace DevIO { namespace DNP3IE {

	class ActionWriteData : public ActionReadWriteData
	{
		public:
			ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

		protected:
			virtual std::string traceName() const;
			virtual Result start();

		private:
			bool devIOToDnp3(DEVIO_SRV_OBJECT& object, DNPDEFS_OBJ_GROUP_ID objectGroup, USHORT pointNumber);
			static void writeCallback(void *pCallbackParam, void *pPoint);
			void analogValue(USHORT usType, _PDEVIO_VALUE psValue, TMWTYPES_ANALOG_VALUE& value, unsigned char& variation);

			TMWTYPES_UCHAR m_commandQualifier;
	};
}}
#endif // _dnp3_ActionWriteData_h
