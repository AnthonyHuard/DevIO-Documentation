//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2025					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _opcuaclient_ActionReadOneData_h_
#define _opcuaclient_ActionReadOneData_h_

#include "Action.h"
#include "Equipment.h"

namespace DevIO { namespace OPCUAClientIE {

	class ActionReadOneData : public Action
	{
		public:
			ActionReadOneData(Equipment& equipment, DEVIO_SRV_OBJECT& sObject, const std::string& blocParameters, const std::string& blocAddress);

		protected:
			virtual std::string traceName() const;
			virtual Result start();

			void setDataState(USHORT usState);

			DEVIO_SRV_OBJECT& m_object;
			std::string m_blocParameters;
			std::string m_blocAddress;
	};
}}

#endif
