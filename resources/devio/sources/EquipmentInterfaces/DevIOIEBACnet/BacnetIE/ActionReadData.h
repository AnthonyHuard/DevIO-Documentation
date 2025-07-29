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

#ifndef _bacnetie_ActionReadData_h_
#define _bacnetie_ActionReadData_h_

#include "BACnetIE/ActionReadWriteData.h"

namespace DevIO { namespace BACnetIE
{

	class ActionReadDataPropertyBase : public Action
	{
		public:
			typedef DevIOSharedPtr<ActionReadDataPropertyBase> Ptr;

			virtual USHORT status() const = 0;
			virtual bool getData(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest) const = 0;

		protected:
			ActionReadDataPropertyBase(Equipment & equipment);

			virtual std::string traceName() const;
	};

	class ActionReadData : public ActionReadWriteData
	{
		public:
			ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);
			static bool getParametersForRead(DEVIO_SRV_OBJECT & data, bool & readReliability);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			Result subActionReadDataPropertyCompleted(Result subActionResult, ActionReadDataPropertyBase & subAction);

			ActionReadDataPropertyBase::Ptr createActionReadDataProperty(const BACnetObjectIdentifierTag & objectIdentifier, const ASN::BACnetPropertyIdentifier & propertyIdentifier, const UnsignedIntegerTag & propertyArrayIndex, const std::string & propertyType, const bool & readReliability);

			bool m_readReliability;
	};

} }

#endif // _bacnetie_ActionReadData_h_
