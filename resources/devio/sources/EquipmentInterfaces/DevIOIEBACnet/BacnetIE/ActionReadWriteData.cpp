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
#include "BACnetIE/ActionReadWriteData.h"
#include "BACnetIE/Equipment.h"
#include "BACnetIE/Logger.h"
#include "DevIoKitTime.h"

namespace DevIO { namespace BACnetIE {

ActionReadWriteData::ActionReadWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: Action( equipment )
	, m_readWriteRequest( readWriteRequest )
{
}

void ActionReadWriteData::clean()
{
	Action::clean();

	setAllDataState( m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION );
}

bool ActionReadWriteData::getParameters(DEVIO_SRV_OBJECT & data, BACnetObjectIdentifierTag & objectIdentifier, ASN::BACnetPropertyIdentifier & propertyIdentifier, UnsignedIntegerTag & propertyArrayIndex, std::string & propertyType)
{
	unsigned long objectType;
	if ( !Interface::global().parameters[ Interface::ParamDataObjectType ]
		.in( (PCSTR) data.aucAddress )
		.getValue( objectType ) )
	{
		return false;
	}

	unsigned long objectNumber;
	if ( !Interface::global().parameters[ Interface::ParamDataObjectNumber ]
		.in( (PCSTR) data.aucAddress )
		.getValue( objectNumber ) )
	{
		return false;
	}

	objectIdentifier.setValue( objectType, objectNumber );

	unsigned long propertyIdentifierVal;
	if ( !Interface::global().parameters[ Interface::ParamDataPropertyIdentifier ]
		.in( (PCSTR) data.aucAddress )
		.getValue( propertyIdentifierVal ) )
	{
		return false;
	}

	propertyIdentifier = static_cast<ASN::BACnetPropertyIdentifier::ValueType>( propertyIdentifierVal );

	unsigned long propertyArrayIndexVal;
	DevIOParameter propertyArrayIndexParam =
		Interface::global().parameters[ Interface::ParamDataPropertyArrayIndex ]
		.in( (PCSTR) data.aucAddress );
	if ( propertyArrayIndexParam.isSet() )
	{
		if ( !propertyArrayIndexParam.getValue( propertyArrayIndexVal ) )
		{
			return false;
		}
		else
		{
			propertyArrayIndex = propertyArrayIndexVal;
		}
	}

	if ( !Interface::global().parameters[ Interface::ParamDataPropertyType ]
		.in( (PCSTR) data.aucParameters )
		.getValue( propertyType ) )
	{
		return false;
	}

	return true;
}

void ActionReadWriteData::setAllDataState(USHORT usState)
{
	DevIOTime now = DevIOTime::now();

	for ( USHORT usDataIndex = 0; usDataIndex < m_readWriteRequest->usNumberOfData; usDataIndex++ )
	{
		m_readWriteRequest->sObject[usDataIndex].usState = usState;
		m_readWriteRequest->sObject[usDataIndex].sTime = now;
	}
}

} }
