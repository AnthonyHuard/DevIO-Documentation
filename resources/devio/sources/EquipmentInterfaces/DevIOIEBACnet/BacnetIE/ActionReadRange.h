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

#ifndef _bacnetie_ActionReadRange_h_
#define _bacnetie_ActionReadRange_h_

#include "BACnetIE/Action.h"
#include "BACnetIE/DataTypes.h"
#include "BACnetIE/ApplicationLayerTsm.h"

namespace DevIO { namespace BACnetIE
{

	class ActionReadRangeAny : public Action
	{
		public:
			typedef DevIOSharedPtr<ActionReadRangeAny> Ptr;

			ActionReadRangeAny(	Equipment & equipment,
								const BACnetObjectIdentifierTag & objectIdentifier,
								const ASN::BACnetPropertyIdentifier & propertyIdentifier,
								const UnsignedIntegerTag & propertyArrayIndex = UnsignedIntegerTag(),
								const ASN::ReadRangeRequest::Range & range = ASN::ReadRangeRequest::Range() );

			ActionReadRangeAny(	Equipment & equipment,
								const BACnetObjectIdentifierTag & objectIdentifier,
								const ASN::BACnetPropertyIdentifier & propertyIdentifier,
								const ASN::ReadRangeRequest::Range & range );

			USHORT status() const;
			const ASN::BACnetResultFlags & resultFlags() const;
			unsigned long itemCount() const;
			const AnyTag & anyValue() const;
			const UnsignedIntegerTag & firstSequenceNumber() const;

			struct ValueTracer
			{
				ValueTracer( const ActionReadRangeAny & aActionReadRangeAny );

				const ActionReadRangeAny & actionReadRangeAny;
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
			virtual void setTagValue();

			BACnetObjectIdentifierTag m_objectIdentifier;
			ASN::BACnetPropertyIdentifier m_propertyIdentifier;
			UnsignedIntegerTag m_propertyArrayIndex;
			ASN::ReadRangeRequest::Range m_range;
			USHORT m_status;
			ASN::BACnetResultFlags m_resultFlags;
			unsigned long m_itemCount;
			AnyTag m_itemData;
			UnsignedIntegerTag m_firstSequenceNumber;

			bool m_requestPending;
			ApplicationLayerTsm::Id m_tsmId;
	};

	std::ostream & operator<<(std::ostream & os, const ActionReadRangeAny::ValueTracer & rhs);

	template <class T>
	class ActionReadRange : public ActionReadRangeAny
	{
		public:
			typedef DevIOSharedPtr<ActionReadRange> Ptr;
			typedef SequenceOf<T> SequenceOfValue;

			ActionReadRange(	Equipment & equipment,
								const BACnetObjectIdentifierTag & objectIdentifier,
								const ASN::BACnetPropertyIdentifier & propertyIdentifier,
								const UnsignedIntegerTag & propertyArrayIndex = UnsignedIntegerTag(),
								const ASN::ReadRangeRequest::Range & range = ASN::ReadRangeRequest::Range() )
				: ActionReadRangeAny( equipment, objectIdentifier, propertyIdentifier, propertyArrayIndex, range )
			{
			}

			ActionReadRange(	Equipment & equipment,
								const BACnetObjectIdentifierTag & objectIdentifier,
								const ASN::BACnetPropertyIdentifier & propertyIdentifier,
								const ASN::ReadRangeRequest::Range & range )
				: ActionReadRangeAny( equipment, objectIdentifier, propertyIdentifier, range )
			{
			}

			const SequenceOfValue & value() const
			{
				return m_tag;
			}

		protected:
			virtual void setTagValue()
			{
				m_tag = m_itemData;
			}

			virtual void traceValueTo(std::ostream & os) const
			{
				os << m_tag;
			}

			SequenceOfValue m_tag;
	};

} }

#endif // _bacnetie_ActionReadRange_h_
