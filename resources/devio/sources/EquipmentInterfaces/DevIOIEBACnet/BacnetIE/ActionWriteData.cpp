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
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "BACnetIE/interface.h"
#include "BACnetIE/ActionWriteData.h"
#include "BACnetIE/ActionWriteDataProperty.h"
#include "BACnetIE/Equipment.h"
#include "BACnetIE/Logger.h"

namespace DevIO { namespace BACnetIE {


// class ActionWriteData

ActionWriteData::ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
{
}

std::string ActionWriteData::traceName() const
{
	return "writing data";
}

Action::Result ActionWriteData::start()
{
	if ( !checkEquipmentConnected() )
	{
		setAllDataState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if (m_readWriteRequest->sObject[0].usTypeIO != DEVIO_OUTPUT &&
		m_readWriteRequest->sObject[0].usTypeIO != DEVIO_INPUT_OUTPUT)
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Bad IO Type for output")
			% m_equipment.id
			% m_equipment.layerStack()->id;
		setAllDataState( DEVIO_ILLEGAL );
		return Failed;
	}

	if (m_readWriteRequest->usNumberOfData != 1)
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Bloc writing is not supported")
			% m_equipment.id
			% m_equipment.layerStack()->id;
		setAllDataState(DEVIO_BAD_CONFIG);
		return Failed;
	}

	if (m_readWriteRequest->sHeader.usAcces == DEVIO_PERIODIC &&
		m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT_OUTPUT)
	{
		// Un input/output périodique ne fait que du read
		setAllDataState( DEVIO_NO_BD_REFRESH );
		return Completed;
	}

	BACnetObjectIdentifierTag objectIdentifier;
	ASN::BACnetPropertyIdentifier propertyIdentifier;
	UnsignedIntegerTag propertyArrayIndex;
	std::string propertyType;
	UnsignedIntegerTag priority;

	if (!getParameters(m_readWriteRequest->sObject[0], objectIdentifier, propertyIdentifier, propertyArrayIndex, propertyType) ||
		!getParametersForWrite(m_readWriteRequest->sObject[0], priority))
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Bad parameter")
			% m_equipment.id
			% m_equipment.layerStack()->id;
		setAllDataState(DEVIO_BAD_PARAMETERS);
		return Failed;
	}

	ActionWriteDataPropertyBase::Ptr actionWriteDataProperty = createActionWriteDataProperty(objectIdentifier, propertyIdentifier, propertyArrayIndex, propertyType, priority);
	if ( !actionWriteDataProperty.get() )
		return Failed;

	USHORT setDataResult = actionWriteDataProperty->setData( m_readWriteRequest->sObject[0] );
	if ( setDataResult != DEVIO_OK )
	{
		setAllDataState( setDataResult );
		return Failed;
	}

	return startSubAction(
		actionWriteDataProperty,
		this, &ActionWriteData::subActionWriteDataPropertyCompleted
		);
}

Action::Result ActionWriteData::subActionWriteDataPropertyCompleted(Result subActionResult, ActionWriteDataPropertyBase & subAction)
{
	if ( subAction.status() != DEVIO_OK )
	{
		setAllDataState( subAction.status() );
		return Failed;
	}

	setAllDataState( DEVIO_OK );
	return Completed;
}

bool ActionWriteData::getParametersForWrite(DEVIO_SRV_OBJECT & data, UnsignedIntegerTag & priority)
{
	unsigned long priorityVal;
	DevIOParameter writePriorityParam =
		Interface::global().parameters[ Interface::ParamDataWritePriority ]
		.in( (PCSTR) data.aucParameters );
	if ( writePriorityParam.isSet() )
	{
		if ( !writePriorityParam.getValue( priorityVal ) )
		{
			return false;
		}
		else
		{
			priority = priorityVal;
		}
	}

	return true;
}

ActionWriteDataPropertyBase::Ptr ActionWriteData::createActionWriteDataProperty(const BACnetObjectIdentifierTag & objectIdentifier, const ASN::BACnetPropertyIdentifier & propertyIdentifier, const UnsignedIntegerTag & propertyArrayIndex, const std::string & propertyType, const UnsignedIntegerTag & priority)
{
	#define CREATE_ACTION_WRITE_DATA_PROPERTY( typeName, Type ) \
		if ( propertyType == typeName ) \
		{ \
			return ActionWriteDataPropertyBase::Ptr( new ActionWriteDataProperty<Type>( \
				m_equipment, \
				objectIdentifier, \
				propertyIdentifier, \
				propertyArrayIndex, \
				priority \
				) ); \
		}

	FOR_EACH_BACNET_TYPE( CREATE_ACTION_WRITE_DATA_PROPERTY )


	LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Bad property type")
		% m_equipment.id
		% m_equipment.layerStack()->id;
	setAllDataState( DEVIO_BAD_CONFIG );
	return ActionWriteDataPropertyBase::Ptr();
}


// class ActionWriteDataPropertyBase

ActionWriteDataPropertyBase::ActionWriteDataPropertyBase(Equipment & equipment)
	: Action( equipment )
{
}

std::string ActionWriteDataPropertyBase::traceName() const
{
	return "writing data property";
}

} }
