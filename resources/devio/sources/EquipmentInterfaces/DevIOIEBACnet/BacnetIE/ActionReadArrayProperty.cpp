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

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4786)
#endif

#include "BACnetIE/ActionReadArrayProperty.h"
#include "BACnetIE/Equipment.h"
#include "BACnetIE/Logger.h"

namespace DevIO { namespace BACnetIE {


// class ActionReadArrayPropertyBase

ActionReadArrayPropertyBase::ActionReadArrayPropertyBase(
	Equipment & equipment,
	const BACnetObjectIdentifierTag & objectIdentifier,
	const ASN::BACnetPropertyIdentifier & propertyIdentifier )
	: Action( equipment )
	, m_objectIdentifier( objectIdentifier )
	, m_propertyIdentifier( propertyIdentifier )
	, m_status( DEVIO_OK )
{
}

USHORT ActionReadArrayPropertyBase::status() const
{
	return m_status;
}

std::string ActionReadArrayPropertyBase::traceName() const
{
	return "reading array property";
}

Action::Result ActionReadArrayPropertyBase::readArraySize()
{
	LoggerDevIO(DEVIO_SCR_YELLOW, "\n Equipment(%s) on %s: Trying to read array property item by item. Reading array size")
		% m_equipment.id
		% m_equipment.layerStack()->id;

	UnsignedIntegerTag propertyArrayIndex;
	propertyArrayIndex = 0;

	return startSubAction(
		new ActionReadProperty<UnsignedIntegerTag>(m_equipment, m_objectIdentifier, m_propertyIdentifier, propertyArrayIndex),
		this, &ActionReadArrayPropertyBase::subActionReadArraySizeCompleted
		);
}

Action::Result ActionReadArrayPropertyBase::subActionReadArraySizeCompleted(Result subActionResult, ActionReadProperty<UnsignedIntegerTag> & subAction)
{
	m_status = subAction.status();

	if ( m_status != DEVIO_OK )
		return Failed;

	m_arraySize = subAction.value();

	m_arrayIndex = 1;
	return readArrayItem();
}

void ActionReadArrayPropertyBase::traceReadArrayItem() const
{
	LoggerDevIO(DEVIO_SCR_YELLOW, "\n Equipment(%s) on %s: Reading array item %d/%d")
		% m_equipment.id
		% m_equipment.layerStack()->id
		% m_arrayIndex
		% m_arraySize;
}


} }
