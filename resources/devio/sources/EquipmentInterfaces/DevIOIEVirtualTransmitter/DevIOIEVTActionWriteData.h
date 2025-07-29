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

#ifndef DevIOIEVTActionWriteData_h
#define DevIOIEVTActionWriteData_h

#include "DevIOKitAutoRequest.h"

#include "DevIOIEVTAction.h"
#include "DevIOIEVTFileTAIGA.h"

namespace DevIO { namespace IEVT {
//-----------------------------------------------------------------------------
/// @brief Représente une action d'écriture de données

	class DevIOIEVTActionWriteData : public DevIOIEVTAction
	{
		public:
			DevIOIEVTActionWriteData( DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest );
			virtual BOOL active();
			virtual VOID clean();
			virtual VOID start( DevIOIEVTEquipment & equipment );
			virtual VOID processEvent( DevIOIEVTEquipment & equipment );
			void setAllDataState(USHORT usState);

		protected:
			DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;
	};
}}
#endif
