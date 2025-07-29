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

#ifndef _bacnetie_ActionWriteData_h_
#define _bacnetie_ActionWriteData_h_

#include "BACnetIE/ActionReadWriteData.h"

namespace DevIO { namespace BACnetIE
{

	class ActionWriteDataPropertyBase : public Action
	{
		public:
			typedef DevIOSharedPtr<ActionWriteDataPropertyBase> Ptr;

			virtual USHORT status() const = 0;
			virtual USHORT setData(const DEVIO_SRV_OBJECT & data) = 0;

		protected:
			ActionWriteDataPropertyBase(Equipment & equipment);

			virtual std::string traceName() const;
	};

	class ActionWriteData : public ActionReadWriteData
	{
		public:
			ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			Result subActionWriteDataPropertyCompleted(Result subActionResult, ActionWriteDataPropertyBase & subAction);

			static bool getParametersForWrite(DEVIO_SRV_OBJECT & data, UnsignedIntegerTag & priority);
			ActionWriteDataPropertyBase::Ptr createActionWriteDataProperty(const BACnetObjectIdentifierTag & objectIdentifier, const ASN::BACnetPropertyIdentifier & propertyIdentifier, const UnsignedIntegerTag & propertyArrayIndex, const std::string & propertyType, const UnsignedIntegerTag & priority);

			UnsignedIntegerTag m_priority;
	};

} }

#endif // _bacnetie_ActionWriteData_h_
