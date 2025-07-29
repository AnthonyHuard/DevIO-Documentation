//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2021					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _dnp3_ActionReadWriteData_h_
#define _dnp3_ActionReadWriteData_h_

#include "Action.h"
#include "Equipment.h"

namespace DevIO { namespace DNP3IE {

	class ActionReadWriteData : public Action
	{
		protected:
			typedef std::unordered_map<std::string, DNPDEFS_OBJ_GROUP_ID> mapOfObjectGroup;

			ActionReadWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

			virtual void clean();

			void setAllDataState(USHORT usState);
			void setDataState(USHORT usDataIndex, USHORT usState);
			
			bool dataPointNumber(const std::string& dataAddress, DNPDEFS_OBJ_GROUP_ID& objectGroup, USHORT& pointNumber);
		
			static const mapOfObjectGroup objectGroups;
			DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;
	};
}}
#endif
