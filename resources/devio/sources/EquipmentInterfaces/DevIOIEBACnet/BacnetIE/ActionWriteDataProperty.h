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

#ifndef _bacnetie_ActionWriteDataProperty_h_
#define _bacnetie_ActionWriteDataProperty_h_

#include "BACnetIE/Action.h"
#include "BACnetIE/ActionWriteData.h"
#include "BACnetIE/ActionWriteProperty.h"
#include "BACnetIE/DataDevIO.h"

namespace DevIO { namespace BACnetIE
{

	template <class T>
	class ActionWriteDataProperty : public ActionWriteDataPropertyBase
	{
		public:
			typedef DevIOSharedPtr<ActionWriteDataProperty> Ptr;

			ActionWriteDataProperty(Equipment & equipment,
									const BACnetObjectIdentifierTag & objectIdentifier,
									const ASN::BACnetPropertyIdentifier & propertyIdentifier,
									const UnsignedIntegerTag & propertyArrayIndex,
									const UnsignedIntegerTag & priority)
				: ActionWriteDataPropertyBase( equipment )
				, m_actionWriteProperty( new ActionWriteProperty<T>(equipment, objectIdentifier, propertyIdentifier, propertyArrayIndex, priority) )
			{
			}

			virtual USHORT status() const
			{
				return m_actionWriteProperty->status();
			}

			virtual USHORT setData(const DEVIO_SRV_OBJECT & data)
			{
				DevIO::kit::ConstRefValue devioValue(static_cast<e_DEVIO_Objects>(data.usType), data.sValue);

				T tag;
				USHORT conversionResult = devioValue >> tag;

				if ( conversionResult == DEVIO_BAD_CONFIG )
				{
					LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Bad DevIO data type")
						% m_equipment.id
						% m_equipment.layerStack()->id;
					return conversionResult;
				}
				else if ( conversionResult != DEVIO_OK )
				{
					LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Bad DevIO data")
						% m_equipment.id
						% m_equipment.layerStack()->id;
					return conversionResult;
				}
				else
				{
					m_actionWriteProperty->setValue( tag );
					return DEVIO_OK;
				}
			}

		protected:
			virtual Result start()
			{
				return startSubAction( m_actionWriteProperty );
			}

			typename ActionWriteProperty<T>::Ptr m_actionWriteProperty;
	};

} }

#endif // _bacnetie_ActionWriteDataProperty_h_
