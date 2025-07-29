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

#ifndef _bacnetie_ActionReadProperty_h_
#define _bacnetie_ActionReadProperty_h_

#include "BACnetIE/Action.h"
#include "BACnetIE/DataTypes.h"
#include "BACnetIE/ApplicationLayerTsm.h"

namespace DevIO { namespace BACnetIE
{

	class ActionReadPropertyAny : public Action
	{
		public:
			typedef DevIOSharedPtr<ActionReadPropertyAny> Ptr;

			ActionReadPropertyAny(	Equipment & equipment,
									const BACnetObjectIdentifierTag & objectIdentifier,
									const ASN::BACnetPropertyIdentifier & propertyIdentifier,
									const UnsignedIntegerTag & propertyArrayIndex = UnsignedIntegerTag() );

			USHORT status() const;
			const ASN::BACnetAbortReason & abortReason() const;
			const AnyTag & anyValue() const;

			struct ValueTracer
			{
				ValueTracer( const ActionReadPropertyAny & aActionReadPropertyAny );

				const ActionReadPropertyAny & actionReadPropertyAny;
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
			virtual Result processEvent(const EventAbortIndication & event);
			virtual void setTagValue();

			const BACnetObjectIdentifierTag m_objectIdentifier;
			const ASN::BACnetPropertyIdentifier m_propertyIdentifier;
			const UnsignedIntegerTag m_propertyArrayIndex;
			USHORT m_status;
			ASN::BACnetAbortReason m_abortReason;
			AnyTag m_propertyValue;

			bool m_requestPending;
			ApplicationLayerTsm::Id m_tsmId;
	};

	std::ostream & operator<<(std::ostream & os, const ActionReadPropertyAny::ValueTracer & rhs);

	template <class T>
	class ActionReadProperty : public ActionReadPropertyAny
	{
		public:
			typedef DevIOSharedPtr<ActionReadProperty> Ptr;

			ActionReadProperty(	Equipment & equipment,
								const BACnetObjectIdentifierTag & objectIdentifier,
								const ASN::BACnetPropertyIdentifier & propertyIdentifier,
								const UnsignedIntegerTag & propertyArrayIndex = UnsignedIntegerTag() )
				: ActionReadPropertyAny( equipment, objectIdentifier, propertyIdentifier, propertyArrayIndex )
			{
			}

			const T & value() const
			{
				return m_tag;
			}

		protected:
			virtual void setTagValue()
			{
				m_tag = m_propertyValue;
			}

			virtual void traceValueTo(std::ostream & os) const
			{
				os << m_tag;
			}

			T m_tag;
	};

} }

#endif // _bacnetie_ActionReadProperty_h_
