//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2020					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _eventhubie_ActionReadData_h_
#define _eventhubie_ActionReadData_h_

#include "ActionReadWriteData.h"
#include "Equipment.h"

namespace DevIO { namespace EventHubIE
{
	class ActionReadData : public ActionReadWriteData
	{
		public:
			ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

		protected:
			virtual std::string traceName() const;
			virtual Result start();

		private:
			void registerData(const std::string& dataAddress, const std::string& blocAddress, UINT blocNo, USHORT type, USHORT usObjectType, USHORT index, USHORT usLengthMax);
	};
} }

#endif