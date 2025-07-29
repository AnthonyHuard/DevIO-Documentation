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
#include "BACnetIE/ActionReadData.h"
#include "BACnetIE/ActionReadDataProperty.h"
#include "BACnetIE/Equipment.h"
#include "BACnetIE/Logger.h"

namespace DevIO { namespace BACnetIE {


// class ActionReadData

ActionReadData::ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
{
}

std::string ActionReadData::traceName() const
{
	return "reading data";
}

Action::Result ActionReadData::start()
{
	if ( !checkEquipmentConnected() )
	{
		setAllDataState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	ActionReadDataPropertyBase::Ptr actionReadDataProperty;

	if ( m_readWriteRequest->usNumberOfData == 1 )
	{
		DEVIO_SRV_OBJECT & data = m_readWriteRequest->sObject[0];

		if (data.usTypeIO != DEVIO_INPUT &&
			data.usTypeIO != DEVIO_INPUT_OUTPUT)
		{
			LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Bad IO Type for input")
				% m_equipment.id
				% m_equipment.layerStack()->id;
			setAllDataState( DEVIO_ILLEGAL );
			return Failed;
		}

		BACnetObjectIdentifierTag objectIdentifier;
		ASN::BACnetPropertyIdentifier propertyIdentifier;
		UnsignedIntegerTag propertyArrayIndex;
		std::string propertyType;
		bool readReliability;

		if (!getParameters(data, objectIdentifier, propertyIdentifier, propertyArrayIndex, propertyType) ||
			!getParametersForRead(data, readReliability))
		{
			LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Bad parameter")
				% m_equipment.id
				% m_equipment.layerStack()->id;
			setAllDataState(DEVIO_BAD_PARAMETERS);
			return Failed;
		}

		actionReadDataProperty = createActionReadDataProperty(objectIdentifier, propertyIdentifier, propertyArrayIndex, propertyType, readReliability);
		if ( !actionReadDataProperty.get() )
			return Failed;
	}
	else
	{
		ActionReadDataPropertyInBloc::Ptr actionReadDataPropertyInBloc = ActionReadDataPropertyInBloc::Ptr(new ActionReadDataPropertyInBloc(m_equipment));
		actionReadDataPropertyInBloc->setup(m_readWriteRequest);
		actionReadDataProperty = castDevIOSharedPtr(actionReadDataPropertyInBloc);
	}

	return startSubAction(
		actionReadDataProperty,
		this, &ActionReadData::subActionReadDataPropertyCompleted
		);
}

Action::Result ActionReadData::subActionReadDataPropertyCompleted(Result subActionResult, ActionReadDataPropertyBase & subAction)
{
	if ( subAction.status() != DEVIO_OK )
	{
		setAllDataState( subAction.status() );
		return Failed;
	}

	bool success = subAction.getData( m_readWriteRequest );

	if ( !success )
	{
		return Failed;
	}
	else
	{
		return Completed;
	}
}

bool ActionReadData::getParametersForRead(DEVIO_SRV_OBJECT & data, bool & readReliability)
{
	readReliability = Interface::global().parameters[ Interface::ParamDataReadReliability ]
		.in( (PCSTR) data.aucParameters )
		.isSet();

	return true;
}

ActionReadDataPropertyBase::Ptr ActionReadData::createActionReadDataProperty(const BACnetObjectIdentifierTag & objectIdentifier, const ASN::BACnetPropertyIdentifier & propertyIdentifier, const UnsignedIntegerTag & propertyArrayIndex, const std::string & propertyType, const bool & readReliability)
{
	#define CREATE_ACTION_READ_DATA_PROPERTY( typeName, Type ) \
		if ( propertyType == typeName ) \
		{ \
			if ( readReliability ) \
			{ \
				return ActionReadDataPropertyBase::Ptr( new ActionReadDataPropertyWithReliability<Type>( \
					m_equipment, \
					objectIdentifier, \
					propertyIdentifier, \
					propertyArrayIndex \
					) ); \
			} \
			else \
			{ \
				return ActionReadDataPropertyBase::Ptr( new ActionReadDataProperty<Type>( \
					m_equipment, \
					objectIdentifier, \
					propertyIdentifier, \
					propertyArrayIndex \
					) ); \
			} \
		}

	FOR_EACH_BACNET_TYPE( CREATE_ACTION_READ_DATA_PROPERTY )

	LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Bad property type")
		% m_equipment.id
		% m_equipment.layerStack()->id;
	setAllDataState( DEVIO_BAD_CONFIG );
	return ActionReadDataPropertyBase::Ptr();

}


// class ActionReadDataPropertyBase

ActionReadDataPropertyBase::ActionReadDataPropertyBase(Equipment & equipment)
	: Action( equipment )
{
}

std::string ActionReadDataPropertyBase::traceName() const
{
	return "reading data property";
}

} }
