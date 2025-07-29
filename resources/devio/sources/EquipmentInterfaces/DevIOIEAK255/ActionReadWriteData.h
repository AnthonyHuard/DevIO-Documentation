//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2016					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _AK255IE_ActionReadWriteData_h_
#define _AK255IE_ActionReadWriteData_h_

#include "Action.h"

namespace DevIO { namespace AK255IE
{

	class ActionReadWriteData : public Action
	{
		protected:
			ActionReadWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

			virtual void clean();

			void setAllDataState(USHORT usState);
			UINT getOffset(IN const std::string& adrBloc);
			bool getInfosDataAddress(IN std::string adr, OUT std::string& node, OUT std::string& infos1, OUT std::string& infos2);

			DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;
	};

} }

#endif
