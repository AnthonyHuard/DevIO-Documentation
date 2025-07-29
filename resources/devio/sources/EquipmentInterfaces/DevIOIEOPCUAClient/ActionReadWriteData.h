//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2019					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _opcuaclient_ActionReadWriteData_h_
#define _opcuaclient_ActionReadWriteData_h_

#include "Action.h"
#include "ActionDiscovery.h"

namespace DevIO { namespace OPCUAClientIE {

	class ActionReadWriteData : public Action
	{
		protected:

			enum StringType
			{
				DT,		// DateTime
				UID,	// Guid
				NID,	// NodeId
				ENID,	// ExpandedNodeId
				QN,		// QualifiedName
				LT,		// LocalizedText
				UNKNOWN
			};
			typedef std::unordered_map<std::string, StringType> mapOfStringType;

			ActionReadWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

			virtual void clean();

			void setAllDataState(USHORT usState);
			void setDataState(USHORT usDataIndex, USHORT usState);

			Variant ^ devioToOpcVariant(DEVIO_SRV_OBJECT& object);
			Variant ^ devioStringToOpcVariant(_DEVIO_VALUE &sValue, StringType stringType);
			Variant ^ devioArrayToOpcVariant(USHORT &usDevIOObjectType, _DEVIO_VALUE &sValue);

			DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;

		private:
			static const mapOfStringType m_mapOfStringType;
	};

}}
#endif
