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

#ifndef _dnp3_ActionReadData_h
#define _dnp3_ActionReadData_h

#include "ActionReadWriteData.h"
#include "interface.h"
#include "ActionTimer.h"

namespace DevIO { namespace DNP3IE {
	class ActionReadData : public ActionReadWriteData
	{
		public:
			ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);
			~ActionReadData();

		protected:
			virtual std::string traceName() const;
			virtual Result start();

		private:
			Result subActionTimer(Result subActionResult, ActionTimer& subAction);
			void registerData(const std::string& dataAddress, 
				const std::string& blocAddress, 
				UINT blocNo, 
				USHORT type, 
				USHORT usObjectType, 
				USHORT index, 
				USHORT usLengthMax, 
				_DEVIO_VALUE sValue,
				SessionStruct& sessionStruct);
			bool dataBaseQueueSize(MDNPSIM_DATABASE* database);
			bool dnp3ToDevIO(MDNPSIM_DATABASE* database, DEVIO_SRV_OBJECT& object);
	};
}}
#endif // _dnp3_ActionReadData_h
