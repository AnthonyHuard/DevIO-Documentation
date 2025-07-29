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

#ifndef _bacnetie_ActionReadWriteData_h_
#define _bacnetie_ActionReadWriteData_h_

#include "BACnetIE/Action.h"
#include "BACnetIE/DataTypes.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace BACnetIE
{

	class ActionReadWriteData : public Action
	{
		public:
			static bool getParameters(DEVIO_SRV_OBJECT & data, BACnetObjectIdentifierTag & objectIdentifier, ASN::BACnetPropertyIdentifier & propertyIdentifier, UnsignedIntegerTag & propertyArrayIndex, std::string & propertyType);

		protected:
			ActionReadWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

			virtual void clean();

			void setAllDataState(USHORT usState);

			DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;
	};

} }

#endif // _bacnetie_ActionReadWriteData_h_
