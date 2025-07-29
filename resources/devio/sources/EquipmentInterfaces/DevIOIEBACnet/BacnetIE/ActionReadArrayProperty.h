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

#ifndef _bacnetie_ActionReadArrayProperty_h_
#define _bacnetie_ActionReadArrayProperty_h_

#include "BACnetIE/Action.h"
#include "BACnetIE/ActionReadProperty.h"
#include "BACnetIE/DataTypes.h"

namespace DevIO { namespace BACnetIE
{

	class ActionReadArrayPropertyBase : public Action
	{
		public:
			typedef DevIOSharedPtr<ActionReadArrayPropertyBase> Ptr;

			USHORT status() const;

		protected:
			ActionReadArrayPropertyBase(Equipment & equipment,
										const BACnetObjectIdentifierTag & objectIdentifier,
										const ASN::BACnetPropertyIdentifier & propertyIdentifier);

			virtual std::string traceName() const;
			Result readArraySize();
			Result subActionReadArraySizeCompleted(Result subActionResult, ActionReadProperty<UnsignedIntegerTag> & subAction);
			virtual Result readArrayItem() = 0;
			void traceReadArrayItem() const;

			const BACnetObjectIdentifierTag m_objectIdentifier;
			const ASN::BACnetPropertyIdentifier m_propertyIdentifier;
			USHORT m_status;
			unsigned long m_arraySize;
			unsigned long m_arrayIndex;
	};

	template <class T>
	class ActionReadArrayProperty : public ActionReadArrayPropertyBase
	{
		public:
			typedef DevIOSharedPtr<ActionReadArrayProperty> Ptr;
			typedef SequenceOf<T> ArrayType;

			ActionReadArrayProperty(Equipment & equipment,
									const BACnetObjectIdentifierTag & objectIdentifier,
									const ASN::BACnetPropertyIdentifier & propertyIdentifier,
									bool bOneByOne)
				: ActionReadArrayPropertyBase( equipment, objectIdentifier, propertyIdentifier )
				, m_bOneByOne( bOneByOne )
			{
			}

			const ArrayType & value() const { return m_tag; }

		protected:
			virtual Result start()
			{
				if(m_bOneByOne)
					return readArraySize();
				else
					return startSubAction(
					new ActionReadProperty<ArrayType>(m_equipment, m_objectIdentifier, m_propertyIdentifier),
					this, &ActionReadArrayProperty::subActionReadAllAtOnceCompleted
					);
			}

			Result subActionReadAllAtOnceCompleted(Result subActionResult, ActionReadProperty<ArrayType> & subAction)
			{
				m_status = subAction.status();

				if ( m_status == DEVIO_TOO_SMALL )
					return readArraySize();

				if ( m_status != DEVIO_OK &&
						subAction.abortReason().hasValue() &&
						(subAction.abortReason() == ASN::BACnetAbortReason::InvalidApduInThisState
							|| subAction.abortReason() == ASN::BACnetAbortReason::OutOfResources))
					return readArraySize(); // Pour contourner un bug dans le SAUTER modu525(InvalidApduInThisState) et le Distech(OutOfResources) en cas de traitement trop lent de la requête

				if ( m_status != DEVIO_OK )
					return Failed;

				m_tag = subAction.value();
				return Completed;
			}

			virtual Result readArrayItem()
			{
				if ( m_arrayIndex > m_arraySize)
				{
					if ( m_tag.empty() )
						m_tag = EmptyValue;
					return Completed;
				}

				traceReadArrayItem();

				UnsignedIntegerTag propertyArrayIndex;
				propertyArrayIndex = m_arrayIndex;

				return startSubAction(
					new ActionReadProperty<T>(m_equipment, m_objectIdentifier, m_propertyIdentifier, propertyArrayIndex),
					this, &ActionReadArrayProperty::subActionReadArrayItemCompleted
					);
			}

			Result subActionReadArrayItemCompleted(Result subActionResult, ActionReadProperty<T> & subAction)
			{
				m_status = subAction.status();

				if ( m_status != DEVIO_OK )
					return Failed;

				m_tag.push_back( subAction.value() );

				++m_arrayIndex;
				return readArrayItem();
			}
			
			ArrayType m_tag;
			bool	m_bOneByOne;
	};

} }

#endif // _bacnetie_ActionReadArrayProperty_h_
