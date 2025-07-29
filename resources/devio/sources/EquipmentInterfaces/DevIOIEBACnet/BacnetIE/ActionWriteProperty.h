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

#ifndef _bacnetie_ActionWriteProperty_h_
#define _bacnetie_ActionWriteProperty_h_

#include "BACnetIE/Action.h"
#include "BACnetIE/DataTypes.h"
#include "BACnetIE/ApplicationLayerTsm.h"

namespace DevIO { namespace BACnetIE
{

	class ActionWritePropertyAny : public Action
	{
		public:
			typedef DevIOSharedPtr<ActionWritePropertyAny> Ptr;

			ActionWritePropertyAny(	Equipment & equipment,
									const BACnetObjectIdentifierTag & objectIdentifier,
									const ASN::BACnetPropertyIdentifier & propertyIdentifier,
									const UnsignedIntegerTag & propertyArrayIndex = UnsignedIntegerTag(),
									const UnsignedIntegerTag & priority = UnsignedIntegerTag() );

			USHORT status() const;
			void setAnyValue(const AnyTag & rhs);

			struct ValueTracer
			{
				ValueTracer( const ActionWritePropertyAny & aActionWritePropertyAny );

				const ActionWritePropertyAny & actionWritePropertyAny;
			};

			ValueTracer traceValue();
			virtual void traceValueTo(std::ostream & os) const;

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventConfServConfirmPositive & event);
			virtual Result processEvent(const EventConfServConfirmNegative & event);
			virtual Result processEvent(const EventConfServConfirmNegativeError & event);

			BACnetObjectIdentifierTag m_objectIdentifier;
			ASN::BACnetPropertyIdentifier m_propertyIdentifier;
			UnsignedIntegerTag m_propertyArrayIndex;
			UnsignedIntegerTag m_priority;
			USHORT m_status;
			AnyTag m_propertyValue;

			bool m_requestPending;
			ApplicationLayerTsm::Id m_tsmId;
	};

	std::ostream & operator<<(std::ostream & os, const ActionWritePropertyAny::ValueTracer & rhs);

	template <class T>
	class ActionWriteProperty : public ActionWritePropertyAny
	{
		public:
			typedef DevIOSharedPtr<ActionWriteProperty> Ptr;

			ActionWriteProperty(	Equipment & equipment,
									const BACnetObjectIdentifierTag & objectIdentifier,
									const ASN::BACnetPropertyIdentifier & propertyIdentifier,
									const UnsignedIntegerTag & propertyArrayIndex = UnsignedIntegerTag(),
									const UnsignedIntegerTag & priority = UnsignedIntegerTag() )
				: ActionWritePropertyAny( equipment, objectIdentifier, propertyIdentifier, propertyArrayIndex, priority )
			{
			}

			void setValue(const T & rhs)
			{
				m_tag = rhs;
				m_propertyValue = m_tag;
			}

		protected:
			virtual void traceValueTo(std::ostream & os) const
			{
				os << m_tag;
			}

			T m_tag;
	};

} }

#endif // _bacnetie_ActionWriteProperty_h_
