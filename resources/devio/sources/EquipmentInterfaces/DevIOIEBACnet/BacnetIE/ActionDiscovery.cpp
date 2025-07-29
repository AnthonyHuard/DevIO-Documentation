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
   #pragma warning( disable : 4275 4786 4503 4251 4250 )
#endif

#include "BACnetIE/interface.h"
#include "BACnetIE/ActionDiscovery.h"
#include "BACnetIE/Equipment.h"
#include "BACnetIE/Logger.h"
#include "DevIOIdParameters.h"
#include "DevIOKitDiscovery.h"

bool operator<(  const DevIO::kit::DiscoveredData &lhs,const DevIO::kit::DiscoveredData &rhs)
{
	DevIO::kit::DiscoveredData lh = lhs;
	DevIO::kit::DiscoveredData rh = rhs;

	if( lh.getInfoFlags() < rh.getInfoFlags()) return true;
	if( lh.getInfoFlags() > rh.getInfoFlags()) return false;


	int compare = strcmp((PSZ)lhs.sHeaderIO.aucAddress, (PSZ)rhs.sHeaderIO.aucAddress);
	if ( compare < 0 ) return true;
	if ( compare > 0 ) return false;

	if ( lh[DEVIO_ID_PARAMETER_DESCRIPTION] < rh[DEVIO_ID_PARAMETER_DESCRIPTION] ) return true; 
	if ( lh[DEVIO_ID_PARAMETER_DESCRIPTION] > rh[DEVIO_ID_PARAMETER_DESCRIPTION] ) return false;

	return false;
}

namespace DevIO { namespace BACnetIE {


// class PropertyVariableBase

PropertyVariableBase::PropertyVariableBase(const BACnetObjectIdentifierTag & objectIdentifier, const ASN::BACnetPropertyIdentifier & propertyIdentifier, bool optional)
	: m_objectIdentifier(objectIdentifier)
	, m_propertyIdentifier(propertyIdentifier)
	, m_optional(optional)
	, m_variableStatus(DEVIO_OK)
{
}

PropertyVariableBase::~PropertyVariableBase()
{
}

USHORT PropertyVariableBase::status() const
{
	if (m_variableStatus == DEVIO_NOT_FOUND && m_optional)
		return DEVIO_OK;
	else
		return m_variableStatus;
}


// class DevioEntityLinkInfo

DevioEntityLinkInfo::DevioEntityLinkInfo()
	: valueIsAlarm( false )
	, valueHasReliability( false )
	, pDataEntityLnkHisto( NULL )
	, pAlarmEntityLnkHisto( NULL )
{
}

DevioEntityLinkInfo::DevioEntityLinkInfo(std::string aValueName, std::string aValueBACnetType, bool aValueIsAlarm, bool aValueHasReliability, DevIO::kit::DiscoveredData *apDataEntityLnkHisto, std::string aAlarmName, DevIO::kit::DiscoveredData *apAlarmEntityLnkHisto)
	: valueName( aValueName )
	, valueBacnetType( aValueBACnetType )
	, valueIsAlarm( aValueIsAlarm )
	, valueHasReliability( aValueHasReliability )
	, alarmName( aAlarmName )
	, pDataEntityLnkHisto( apDataEntityLnkHisto )
	, pAlarmEntityLnkHisto( apAlarmEntityLnkHisto )
{
}

bool DevioEntityLinkInfo::isValid() const
{
	return !valueName.empty();
}


// class BACnetObject

BACnetObject::BACnetObject()
	: m_populatePropertyListDone( false )
	, m_createDevioEntitiesDone( false )
{
	memset( m_createUnsolicitedHistoricalLinkEntitiesDone, 0, sizeof(m_createUnsolicitedHistoricalLinkEntitiesDone) );
}

BACnetObject::~BACnetObject()
{
}

void BACnetObject::populatePropertyList(ActionDiscovery & actionDiscovery)
{
	if ( m_populatePropertyListDone ) return;
	m_populatePropertyListDone = true;

	addProperty(actionDiscovery, ASN::BACnetPropertyIdentifier::ObjectName, objectName);
	addProperty(actionDiscovery, ASN::BACnetPropertyIdentifier::Description, description, Optional);
}

void BACnetObject::createDevioEntities(ActionDiscovery & actionDiscovery) const
{
	if ( m_createDevioEntitiesDone ) return;
	m_createDevioEntitiesDone = true;
}

void BACnetObject::createUnsolicitedHistoricalLinkEntities(ActionDiscovery & actionDiscovery, DevIO::kit::DiscoveredHistorical & discoveredHistorical, ASN::BACnetNotifyType::ValueType notifyType) const
{
	if ( m_createUnsolicitedHistoricalLinkEntitiesDone[ notifyType ] ) return;
	m_createUnsolicitedHistoricalLinkEntitiesDone[ notifyType ] = true;
}

DevioEntityLinkInfo BACnetObject::getDevioEntityLinkInfoFor(const ASN::BACnetPropertyIdentifier & propertyIdentifier, const UnsignedIntegerTag & propertyArrayIndex)
{
	return DevioEntityLinkInfo();
}

void BACnetObject::fillAddressWithObjectIdentifier(std::ostream & address) const
{
	address << Interface::global().parameters[ Interface::ParamDataObjectType ].key
			<< " " << objectIdentifier.getObjectType() << " "
			<< Interface::global().parameters[ Interface::ParamDataObjectNumber ].key
			<< " " << objectIdentifier.getInstanceNumber();
}

void BACnetObject::fillParametersWithPriority16(std::ostream & parameters) const
{
	parameters	<< " " << Interface::global().parameters[ Interface::ParamDataWritePriority ].key
				<< " " << 16;
}

std::string BACnetObject::getEntityName(const std::string & nameSuffix) const
{
	return objectName.asIso88591() + "_" + nameSuffix;
}

std::string BACnetObject::getEntityDescription(const std::string & nameSuffix) const
{
	return description.asIso88591() + "_" + nameSuffix;
}

void BACnetObject::createDevioDataEntity(ActionDiscovery & actionDiscovery, const std::string & nameSuffix, ASN::BACnetPropertyIdentifier::ValueType propertyIdentifier, const std::string & bacnetType, e_DEVIO_Objects devioType, e_DEVIO_IOType ioType, bool readReliability) const
{
	DevIO::kit::DiscoveredData dataEntity;

	//dataEntity.setName( getEntityName(nameSuffix) );

	std::ostringstream address;
	fillAddressWithObjectIdentifier( address );
	address << " " << Interface::global().parameters[ Interface::ParamDataPropertyIdentifier ].key
			<< " " << propertyIdentifier;
	dataEntity.setAddress( address.str() );

	std::ostringstream parameters;
	parameters	<< Interface::global().parameters[ Interface::ParamDataPropertyType ].key
				<< " " << bacnetType;
	if ( ioType != DEVIO_INPUT )
	{
		fillParametersWithPriority16( parameters );
	}
	if ( readReliability )
	{
		parameters << " " << Interface::global().parameters[ Interface::ParamDataReadReliability ].key;
	}
	dataEntity.setParameters( parameters.str() );

	dataEntity.setType( devioType );
	if ( devioType == DEVIO_DATA_ARRAY )
	{
		dataEntity.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
		dataEntity.sElectricalValue.sBuffer.usLengthMax = actionDiscovery.equipment().discoveryStringSize();
	}
	dataEntity.sHeaderIO.usIOType = ioType;
	dataEntity.sHeaderIO.ulPeriodicity = actionDiscovery.equipment().discoveryDataPeriod();

	if(actionDiscovery.equipment().discoWithDesc())
	{
		if ( description.hasValue() && !description.asIso88591().empty() )
		{
			dataEntity[ DEVIO_ID_PARAMETER_DESCRIPTION ] =  getEntityDescription(nameSuffix);

		}
	}
	else
		dataEntity[ DEVIO_ID_PARAMETER_DESCRIPTION ] = getEntityName(nameSuffix); 

	dataEntity.setInfoFlags(DEVIO_NO_FLAG);

	if ( actionDiscovery.equipment().discoBloc() )
		actionDiscovery.discoveredBlocR.add( dataEntity );
	else
		actionDiscovery.discoveredEquipment.add( dataEntity );

	dataEntityLnkHistos.insert( std::pair<ASN::BACnetPropertyIdentifier::ValueType, DevIO::kit::DiscoveredData>(propertyIdentifier , dataEntity));
}

bool BACnetObject::hasReliability() const
{
	return false;
}


// class ObjectWithPresentValue

const char * ObjectWithPresentValue::m_nameSuffix = "Value";

ObjectWithPresentValue::ObjectWithPresentValue()
	: m_createDevioEntitiesDone( false )
{
}

void ObjectWithPresentValue::createDevioEntities(ActionDiscovery & actionDiscovery) const
{
	if ( m_createDevioEntitiesDone ) return;
	m_createDevioEntitiesDone = true;

	BACnetObject::createDevioEntities( actionDiscovery );
	createPresentValueEntity( actionDiscovery );
}

DevioEntityLinkInfo ObjectWithPresentValue::getDevioEntityLinkInfoFor(const ASN::BACnetPropertyIdentifier & propertyIdentifier, const UnsignedIntegerTag & propertyArrayIndex)
{
	if ( propertyIdentifier == ASN::BACnetPropertyIdentifier::PresentValue &&
		!propertyArrayIndex.hasValue() )
	{
		ASN::BACnetPropertyIdentifier alarmPropertyIdentifier = ASN::BACnetPropertyIdentifier::EventState;
		DevioEntityLinkInfo alarmLinkInfo = getDevioEntityLinkInfoFor( alarmPropertyIdentifier, UnsignedIntegerTag() );

		DevIO::kit::DiscoveredData *pdataEntityLnkHisto = NULL;
		std::map<ASN::BACnetPropertyIdentifier::ValueType,DevIO::kit::DiscoveredData>::iterator it;
		it=dataEntityLnkHistos.find(propertyIdentifier);
		if(it != dataEntityLnkHistos.end())
			pdataEntityLnkHisto = &(it->second);

		return DevioEntityLinkInfo( getEntityName(m_nameSuffix), getPresentValueBACnetType(), false, hasReliability(), pdataEntityLnkHisto, alarmLinkInfo.valueName, alarmLinkInfo.pDataEntityLnkHisto );
		
	}

	return BACnetObject::getDevioEntityLinkInfoFor(propertyIdentifier, propertyArrayIndex);
}

void ObjectWithPresentValue::createPresentValueEntity(ActionDiscovery & actionDiscovery) const
{
	DevIO::kit::DiscoveredData presentValueEntity;

	//presentValueEntity.setName( getEntityName(m_nameSuffix) );

	std::ostringstream address;
	fillAddressWithObjectIdentifier( address );
	address << " " << Interface::global().parameters[ Interface::ParamDataPropertyIdentifier ].key
			<< " " << ASN::BACnetPropertyIdentifier::PresentValue;
	presentValueEntity.setAddress( address.str() );

	std::ostringstream parameters;
	parameters	<< Interface::global().parameters[ Interface::ParamDataPropertyType ].key
				<< " " << getPresentValueBACnetType();
	if ( getPresentValueIOType() != DEVIO_INPUT )
	{
		fillParametersWithPriority16( parameters );
	}
	if ( hasReliability() )
	{
		parameters << " " << Interface::global().parameters[ Interface::ParamDataReadReliability ].key;
	}
	presentValueEntity.setParameters( parameters.str() );

	presentValueEntity.setType( getPresentValueDevioType() );
	presentValueEntity.sHeaderIO.usIOType = getPresentValueIOType();
	presentValueEntity.sHeaderIO.ulPeriodicity = actionDiscovery.equipment().discoveryDataPeriod();

	setPresentValueEntityOthersParameters( presentValueEntity );
	if(actionDiscovery.equipment().discoWithDesc())
	{
		if ( description.hasValue() && !description.asIso88591().empty() )
		{
			presentValueEntity[ DEVIO_ID_PARAMETER_DESCRIPTION ] =  getEntityDescription(m_nameSuffix);

		}
	}
	else
		presentValueEntity[ DEVIO_ID_PARAMETER_DESCRIPTION ] = getEntityName(m_nameSuffix); 

	if ( actionDiscovery.equipment().discoBloc() )
		actionDiscovery.discoveredBlocR.add( presentValueEntity );
	else
		actionDiscovery.discoveredEquipment.add( presentValueEntity );

	dataEntityLnkHistos.insert( std::pair<ASN::BACnetPropertyIdentifier::ValueType, DevIO::kit::DiscoveredData>(ASN::BACnetPropertyIdentifier::PresentValue, presentValueEntity));
}

void ObjectWithPresentValue::setPresentValueEntityOthersParameters(DevIO::kit::DiscoveredData & presentValueEntity) const
{
}


// class ObjectWithEventState

const char * ObjectWithEventState::m_nameSuffix = "Alarm";

ObjectWithEventState::ObjectWithEventState()
	: m_populatePropertyListDone( false )
	, m_createDevioEntitiesDone( false )
{
	memset( m_createUnsolicitedHistoricalLinkEntitiesDone, 0, sizeof(m_createUnsolicitedHistoricalLinkEntitiesDone) );
}

void ObjectWithEventState::populatePropertyList(ActionDiscovery & actionDiscovery)
{
	if ( m_populatePropertyListDone ) return;
	m_populatePropertyListDone = true;

	BACnetObject::populatePropertyList( actionDiscovery );

	addProperty(actionDiscovery, ASN::BACnetPropertyIdentifier::EventEnable, m_eventEnable, Optional);
	addProperty(actionDiscovery, ASN::BACnetPropertyIdentifier::NotifyType, m_notifyType, Optional);
}

void ObjectWithEventState::createDevioEntities(ActionDiscovery & actionDiscovery) const
{
	if ( m_createDevioEntitiesDone ) return;
	m_createDevioEntitiesDone = true;

	BACnetObject::createDevioEntities( actionDiscovery );
	createEventStateEntity( actionDiscovery, m_nameSuffix, hasReliability() );
}

void ObjectWithEventState::createEventStateEntity(ActionDiscovery & actionDiscovery, const std::string & nameSuffix, bool readReliability) const
{
	DevIO::kit::DiscoveredData dataEntity;

	//dataEntity.setName( getEntityName(nameSuffix) );

	std::ostringstream address;
	fillAddressWithObjectIdentifier( address );
	address << " " << Interface::global().parameters[ Interface::ParamDataPropertyIdentifier ].key
			<< " " << ASN::BACnetPropertyIdentifier::EventState;
	dataEntity.setAddress( address.str() );

	std::ostringstream parameters;
	parameters	<< Interface::global().parameters[ Interface::ParamDataPropertyType ].key
				<< " " << "BACnetEventState";
	
	if ( readReliability )
	{
		parameters << " " << Interface::global().parameters[ Interface::ParamDataReadReliability ].key;
	}
	dataEntity.setParameters( parameters.str() );

	dataEntity.setType( DEVIO_DATA_BOOL );
	dataEntity.sHeaderIO.usIOType = DEVIO_INPUT;
	dataEntity.sHeaderIO.ulPeriodicity = actionDiscovery.equipment().discoveryDataPeriod();

	if(actionDiscovery.equipment().discoWithDesc())
	{
		if ( description.hasValue() && !description.asIso88591().empty() )
		{
			dataEntity[ DEVIO_ID_PARAMETER_DESCRIPTION ] =  getEntityDescription(nameSuffix);

		}
	}
	else
		dataEntity[ DEVIO_ID_PARAMETER_DESCRIPTION ] = getEntityName(nameSuffix); 

	dataEntity.setInfoFlags(DEVIO_NO_FLAG);

	if ( actionDiscovery.equipment().discoBloc() )
		actionDiscovery.discoveredBlocR.add( dataEntity );
	else
		actionDiscovery.discoveredEquipment.add( dataEntity );

	dataEntityLnkHistos.insert( 
		std::pair<ASN::BACnetPropertyIdentifier::ValueType, DevIO::kit::DiscoveredData>(ASN::BACnetPropertyIdentifier::EventState, dataEntity)); 

	if ( actionDiscovery.equipment().discoIhdc() && m_eventEnable.hasValue() && m_notifyType.hasValue() &&
		( m_notifyType == ASN::BACnetNotifyType::Alarm || m_notifyType == ASN::BACnetNotifyType::Event ) )
	{
		if (m_eventEnable[ ASN::BACnetEventTransitionBits::ToOffnormal ] ||
			m_eventEnable[ ASN::BACnetEventTransitionBits::ToFault ] ||
			m_eventEnable[ ASN::BACnetEventTransitionBits::ToNormal ])
		{
			std::ostringstream address;
			fillAddressWithObjectIdentifier( address );
			dataEntity.eraseAddress();
			dataEntity.setAddress( address.str() );
			dataEntity.setInfoFlags(DEVIO_FLAG_ALARM+DEVIO_FLAG_HISTORICAL);
			dataEntity.sHeaderIO.ulPeriodicity = 0;
			dataEntity.sHeaderIO.usIOType = DEVIO_INPUT;
			
			if ( actionDiscovery.equipment().discoBloc() )
				actionDiscovery.discoveredBlocH.add( dataEntity );
			else
				actionDiscovery.discoveredEquipment.add( dataEntity );
		}
	}
	
}

void ObjectWithEventState::createUnsolicitedHistoricalLinkEntities(ActionDiscovery & actionDiscovery, DevIO::kit::DiscoveredHistorical & discoveredHistorical, ASN::BACnetNotifyType::ValueType notifyType) const
{
	if ( m_createUnsolicitedHistoricalLinkEntitiesDone[ notifyType ] ) return;
	m_createUnsolicitedHistoricalLinkEntitiesDone[ notifyType ] = true;

	BACnetObject::createUnsolicitedHistoricalLinkEntities(actionDiscovery, discoveredHistorical, notifyType);

	if ( m_eventEnable.hasValue() && m_notifyType.hasValue() && m_notifyType == notifyType )
	{
		if (m_eventEnable[ ASN::BACnetEventTransitionBits::ToOffnormal ] ||
			m_eventEnable[ ASN::BACnetEventTransitionBits::ToFault ] ||
			m_eventEnable[ ASN::BACnetEventTransitionBits::ToNormal ])
		{
			DevIO::kit::DiscoveredHistoricalLink historicalLinkEntity;
			//historicalLinkEntity.setShortName( getEntityName(m_nameSuffix) );
			
			if(actionDiscovery.equipment().discoWithDesc())
			{
				if ( description.hasValue() && !description.asIso88591().empty() )
					historicalLinkEntity[ DEVIO_ID_PARAMETER_DESCRIPTION ] =  getEntityDescription(m_nameSuffix);
			}
			else
				historicalLinkEntity[ DEVIO_ID_PARAMETER_DESCRIPTION ] = getEntityName(m_nameSuffix); 

			std::ostringstream address;
			fillAddressWithObjectIdentifier(address);
			historicalLinkEntity.setDataAddress(address.str());

			if (actionDiscovery.equipment().discoIhdc())
			{
				historicalLinkEntity.setDataLinkAddress(address.str());
				historicalLinkEntity.setInfoFlags(DEVIO_FLAG_ALARM + DEVIO_FLAG_HISTORICAL);
			}
			else
			{
				std::ostringstream lnkaddress;
				fillAddressWithObjectIdentifier(lnkaddress);
				lnkaddress << " " << Interface::global().parameters[Interface::ParamDataPropertyIdentifier].key
						   << " " << ASN::BACnetPropertyIdentifier::EventState;
				historicalLinkEntity.setDataLinkAddress(lnkaddress.str());
				historicalLinkEntity.setInfoFlags(DEVIO_NO_FLAG);
			}

			discoveredHistorical.add( historicalLinkEntity );
		}
	}
}

DevioEntityLinkInfo ObjectWithEventState::getDevioEntityLinkInfoFor(const ASN::BACnetPropertyIdentifier & propertyIdentifier, const UnsignedIntegerTag & propertyArrayIndex)
{
	if ( propertyIdentifier == ASN::BACnetPropertyIdentifier::EventState &&
		!propertyArrayIndex.hasValue() )
	{
		DevIO::kit::DiscoveredData *pdataEntityLnkHisto = NULL;
		std::map<ASN::BACnetPropertyIdentifier::ValueType,DevIO::kit::DiscoveredData>::iterator it;
		it=dataEntityLnkHistos.find(propertyIdentifier);
		if(it != dataEntityLnkHistos.end())
			pdataEntityLnkHisto = &(it->second);

		return DevioEntityLinkInfo( getEntityName(m_nameSuffix), "BACnetEventState", true, hasReliability(), pdataEntityLnkHisto);
	}

	return BACnetObject::getDevioEntityLinkInfoFor(propertyIdentifier, propertyArrayIndex);
}


// class ObjectWithInputPresentValue

e_DEVIO_IOType ObjectWithInputPresentValue::getPresentValueIOType() const
{
	return DEVIO_INPUT;
}


// class ObjectWithOutputPresentValue

e_DEVIO_IOType ObjectWithOutputPresentValue::getPresentValueIOType() const
{
	return DEVIO_INPUT_OUTPUT;
}


// class ObjectWithInputOrOutputPresentValue

ObjectWithInputOrOutputPresentValue::ObjectWithInputOrOutputPresentValue()
	: m_populatePropertyListDone( false )
{
}

void ObjectWithInputOrOutputPresentValue::populatePropertyList(ActionDiscovery & actionDiscovery)
{
	if ( m_populatePropertyListDone ) return;
	m_populatePropertyListDone = true;

	ObjectWithPresentValue::populatePropertyList( actionDiscovery );

	addProperty(actionDiscovery, ASN::BACnetPropertyIdentifier::RelinquishDefault, m_relinquishDefault, Optional);
}

e_DEVIO_IOType ObjectWithInputOrOutputPresentValue::getPresentValueIOType() const
{
	if ( m_relinquishDefault.hasValue() )
		return DEVIO_INPUT_OUTPUT;
	else
		return DEVIO_INPUT;
}


// class AccumulatorObject

AccumulatorObject::AccumulatorObject()
	: m_populatePropertyListDone( false )
	, m_createDevioEntitiesDone( false )
{
}

void AccumulatorObject::populatePropertyList(ActionDiscovery & actionDiscovery)
{
	if ( m_populatePropertyListDone ) return;
	m_populatePropertyListDone = true;

	ObjectWithInputPresentValue::populatePropertyList( actionDiscovery );
	ObjectWithEventState::populatePropertyList( actionDiscovery );

	addProperty(actionDiscovery, ASN::BACnetPropertyIdentifier::Units, units);
	addProperty(actionDiscovery, ASN::BACnetPropertyIdentifier::MaxPresValue, maxPresValue, Optional);
	addProperty(actionDiscovery, ASN::BACnetPropertyIdentifier::Reliability, m_reliability, Optional);
}

void AccumulatorObject::createDevioEntities(ActionDiscovery & actionDiscovery) const
{
	if ( m_createDevioEntitiesDone ) return;
	m_createDevioEntitiesDone = true;

	ObjectWithInputPresentValue::createDevioEntities( actionDiscovery );
	ObjectWithEventState::createDevioEntities( actionDiscovery );
}

DevioEntityLinkInfo AccumulatorObject::getDevioEntityLinkInfoFor(const ASN::BACnetPropertyIdentifier & propertyIdentifier, const UnsignedIntegerTag & propertyArrayIndex)
{
	DevioEntityLinkInfo linkInfo;

	linkInfo = ObjectWithInputPresentValue::getDevioEntityLinkInfoFor(propertyIdentifier, propertyArrayIndex);
	if ( linkInfo.isValid() ) return linkInfo;

	linkInfo = ObjectWithEventState::getDevioEntityLinkInfoFor(propertyIdentifier, propertyArrayIndex);
	if ( linkInfo.isValid() ) return linkInfo;

	return DevioEntityLinkInfo();
}

std::string AccumulatorObject::getPresentValueBACnetType() const
{
	return "UnsignedInteger";
}

e_DEVIO_Objects AccumulatorObject::getPresentValueDevioType() const
{
	return DEVIO_DATA_ULONG;
}

void AccumulatorObject::setPresentValueEntityOthersParameters(DevIO::kit::DiscoveredData & presentValueEntity) const
{
	ObjectWithInputPresentValue::setPresentValueEntityOthersParameters( presentValueEntity );

	presentValueEntity[ DEVIO_ID_PARAMETER_UNIT ] = units.asText();

	if ( maxPresValue.hasValue() )
	{
		std::ostringstream valueAsText;
		valueAsText << static_cast<unsigned long>( maxPresValue );
		presentValueEntity[ DEVIO_ID_PARAMETER_MAXIMUM_PHYS ] = valueAsText.str();
	}
}

bool AccumulatorObject::hasReliability() const
{
	return m_reliability.hasValue();
}


// class Analog

Analog::Analog()
	: m_populatePropertyListDone( false )
	, m_createDevioEntitiesDone( false )
{
}

void Analog::populatePropertyList(ActionDiscovery & actionDiscovery)
{
	if ( m_populatePropertyListDone ) return;
	m_populatePropertyListDone = true;

	ObjectWithPresentValue::populatePropertyList( actionDiscovery );
	ObjectWithEventState::populatePropertyList( actionDiscovery );

	addProperty(actionDiscovery, ASN::BACnetPropertyIdentifier::Units, units);
	addProperty(actionDiscovery, ASN::BACnetPropertyIdentifier::Reliability, m_reliability, Optional);
}

void Analog::createDevioEntities(ActionDiscovery & actionDiscovery) const
{
	if ( m_createDevioEntitiesDone ) return;
	m_createDevioEntitiesDone = true;

	ObjectWithPresentValue::createDevioEntities( actionDiscovery );
	ObjectWithEventState::createDevioEntities( actionDiscovery );
}

DevioEntityLinkInfo Analog::getDevioEntityLinkInfoFor(const ASN::BACnetPropertyIdentifier & propertyIdentifier, const UnsignedIntegerTag & propertyArrayIndex)
{
	DevioEntityLinkInfo linkInfo;

	linkInfo = ObjectWithPresentValue::getDevioEntityLinkInfoFor(propertyIdentifier, propertyArrayIndex);
	if ( linkInfo.isValid() ) return linkInfo;

	linkInfo = ObjectWithEventState::getDevioEntityLinkInfoFor(propertyIdentifier, propertyArrayIndex);
	if ( linkInfo.isValid() ) return linkInfo;

	return DevioEntityLinkInfo();
}

std::string Analog::getPresentValueBACnetType() const
{
	return "Real";
}

e_DEVIO_Objects Analog::getPresentValueDevioType() const
{
	return DEVIO_DATA_FLOAT;
}

void Analog::setPresentValueEntityOthersParameters(DevIO::kit::DiscoveredData & presentValueEntity) const
{
	ObjectWithPresentValue::setPresentValueEntityOthersParameters( presentValueEntity );

	presentValueEntity[ DEVIO_ID_PARAMETER_UNIT ] = units.asText();
}

bool Analog::hasReliability() const
{
	return m_reliability.hasValue();
}


// class AnalogPhysical

AnalogPhysical::AnalogPhysical()
	: m_populatePropertyListDone( false )
{
}

void AnalogPhysical::populatePropertyList(ActionDiscovery & actionDiscovery)
{
	if ( m_populatePropertyListDone ) return;
	m_populatePropertyListDone = true;

	Analog::populatePropertyList( actionDiscovery );

	addProperty(actionDiscovery, ASN::BACnetPropertyIdentifier::MinPresValue, minPresValue, Optional);
	addProperty(actionDiscovery, ASN::BACnetPropertyIdentifier::MaxPresValue, maxPresValue, Optional);
}

void AnalogPhysical::setPresentValueEntityOthersParameters(DevIO::kit::DiscoveredData & presentValueEntity) const
{
	Analog::setPresentValueEntityOthersParameters( presentValueEntity );

	if ( minPresValue.hasValue() )
	{
		std::ostringstream valueAsText;
		valueAsText << static_cast<float>( minPresValue );
		presentValueEntity[ DEVIO_ID_PARAMETER_MINIMUM_PHYS ] = valueAsText.str();
	}

	if ( maxPresValue.hasValue() )
	{
		std::ostringstream valueAsText;
		valueAsText << static_cast<float>( maxPresValue );
		presentValueEntity[ DEVIO_ID_PARAMETER_MAXIMUM_PHYS ] = valueAsText.str();
	}
}


// class AnalogValueObject

AnalogValueObject::AnalogValueObject()
	: m_populatePropertyListDone( false )
{
}

void AnalogValueObject::populatePropertyList(ActionDiscovery & actionDiscovery)
{
	if ( m_populatePropertyListDone ) return;
	m_populatePropertyListDone = true;

	Analog::populatePropertyList( actionDiscovery );
	ObjectWithInputOrOutputPresentValue::populatePropertyList( actionDiscovery );
}


// class AveragingObject

AveragingObject::AveragingObject()
	: m_populatePropertyListDone( false )
	, m_createDevioEntitiesDone( false )
{
}

void AveragingObject::populatePropertyList(ActionDiscovery & actionDiscovery)
{
	if ( m_populatePropertyListDone ) return;
	m_populatePropertyListDone = true;

	BACnetObject::populatePropertyList( actionDiscovery );

	addProperty(actionDiscovery, ASN::BACnetPropertyIdentifier::VarianceValue, varianceValue, Optional);
}

void AveragingObject::createDevioEntities(ActionDiscovery & actionDiscovery) const
{
	if ( m_createDevioEntitiesDone ) return;
	m_createDevioEntitiesDone = true;

	BACnetObject::createDevioEntities( actionDiscovery );

	createDevioDataEntity( actionDiscovery, "MinimumValue", ASN::BACnetPropertyIdentifier::MinimumValue, "Real", DEVIO_DATA_FLOAT, DEVIO_INPUT, false );
	createDevioDataEntity( actionDiscovery, "AverageValue", ASN::BACnetPropertyIdentifier::AverageValue, "Real", DEVIO_DATA_FLOAT, DEVIO_INPUT, false );

	if ( varianceValue.hasValue() )
	{
		createDevioDataEntity( actionDiscovery, "VarianceValue", ASN::BACnetPropertyIdentifier::VarianceValue, "Real", DEVIO_DATA_FLOAT, DEVIO_INPUT, false );
	}

	createDevioDataEntity( actionDiscovery, "MaximumValue", ASN::BACnetPropertyIdentifier::MaximumValue, "Real", DEVIO_DATA_FLOAT, DEVIO_INPUT, false );
}

DevioEntityLinkInfo AveragingObject::getDevioEntityLinkInfoFor(const ASN::BACnetPropertyIdentifier & propertyIdentifier, const UnsignedIntegerTag & propertyArrayIndex)
{
	if ( !propertyArrayIndex.hasValue() )
	{
		DevIO::kit::DiscoveredData *pdataEntityLnkHisto = NULL;
		std::map<ASN::BACnetPropertyIdentifier::ValueType,DevIO::kit::DiscoveredData>::iterator it;
		it=dataEntityLnkHistos.find(propertyIdentifier);
		if(it != dataEntityLnkHistos.end())
			pdataEntityLnkHisto = &(it->second);

		if ( propertyIdentifier == ASN::BACnetPropertyIdentifier::MinimumValue )
		{
			return DevioEntityLinkInfo( getEntityName("MinimumValue"), "Real", false, false,pdataEntityLnkHisto );
		}

		if ( propertyIdentifier == ASN::BACnetPropertyIdentifier::AverageValue )
		{
			return DevioEntityLinkInfo( getEntityName("AverageValue"), "Real", false, false,pdataEntityLnkHisto );
		}

		if ( propertyIdentifier == ASN::BACnetPropertyIdentifier::VarianceValue && varianceValue.hasValue() )
		{
			return DevioEntityLinkInfo( getEntityName("VarianceValue"), "Real", false, false,pdataEntityLnkHisto );
		}

		if ( propertyIdentifier == ASN::BACnetPropertyIdentifier::MaximumValue )
		{
			return DevioEntityLinkInfo( getEntityName("MaximumValue"), "Real", false, false,pdataEntityLnkHisto );
		}
	}

	return BACnetObject::getDevioEntityLinkInfoFor(propertyIdentifier, propertyArrayIndex);
}


// class Binary

Binary::Binary()
	: m_populatePropertyListDone( false )
	, m_createDevioEntitiesDone( false )
{
}

void Binary::populatePropertyList(ActionDiscovery & actionDiscovery)
{
	if ( m_populatePropertyListDone ) return;
	m_populatePropertyListDone = true;

	ObjectWithPresentValue::populatePropertyList( actionDiscovery );
	ObjectWithEventState::populatePropertyList( actionDiscovery );

	addProperty(actionDiscovery, ASN::BACnetPropertyIdentifier::ActiveText, activeText, Optional);
	addProperty(actionDiscovery, ASN::BACnetPropertyIdentifier::InactiveText, inactiveText, Optional);
	addProperty(actionDiscovery, ASN::BACnetPropertyIdentifier::Reliability, m_reliability, Optional);
}

void Binary::createDevioEntities(ActionDiscovery & actionDiscovery) const
{
	if ( m_createDevioEntitiesDone ) return;
	m_createDevioEntitiesDone = true;

	ObjectWithPresentValue::createDevioEntities( actionDiscovery );
	ObjectWithEventState::createDevioEntities( actionDiscovery );
}

DevioEntityLinkInfo Binary::getDevioEntityLinkInfoFor(const ASN::BACnetPropertyIdentifier & propertyIdentifier, const UnsignedIntegerTag & propertyArrayIndex)
{
	DevioEntityLinkInfo linkInfo;

	linkInfo = ObjectWithPresentValue::getDevioEntityLinkInfoFor(propertyIdentifier, propertyArrayIndex);
	if ( linkInfo.isValid() ) return linkInfo;

	linkInfo = ObjectWithEventState::getDevioEntityLinkInfoFor(propertyIdentifier, propertyArrayIndex);
	if ( linkInfo.isValid() ) return linkInfo;

	return DevioEntityLinkInfo();
}

std::string Binary::getPresentValueBACnetType() const
{
	return "BACnetBinaryPV";
}

e_DEVIO_Objects Binary::getPresentValueDevioType() const
{
	return DEVIO_DATA_BOOL;
}

void Binary::setPresentValueEntityOthersParameters(DevIO::kit::DiscoveredData & presentValueEntity) const
{
	ObjectWithPresentValue::setPresentValueEntityOthersParameters( presentValueEntity );

	if ( activeText.hasValue() && inactiveText.hasValue() )
	{
		presentValueEntity[ DEVIO_ID_PARAMETER_HIGHT_STATE ] = activeText.asIso88591();
		presentValueEntity[ DEVIO_ID_PARAMETER_LOW_STATE ] = inactiveText.asIso88591();
	}
}

bool Binary::hasReliability() const
{
	return m_reliability.hasValue();
}


// class BinaryValueObject

BinaryValueObject::BinaryValueObject()
	: m_populatePropertyListDone( false )
{
}

void BinaryValueObject::populatePropertyList(ActionDiscovery & actionDiscovery)
{
	if ( m_populatePropertyListDone ) return;
	m_populatePropertyListDone = true;

	Binary::populatePropertyList( actionDiscovery );
	ObjectWithInputOrOutputPresentValue::populatePropertyList( actionDiscovery );
}


// class CalendarObject

std::string CalendarObject::getPresentValueBACnetType() const
{
	return "Boolean";
}

e_DEVIO_Objects CalendarObject::getPresentValueDevioType() const
{
	return DEVIO_DATA_BOOL;
}


// class CommandObject

CommandObject::CommandObject()
	: m_createDevioEntitiesDone( false )
{
}

void CommandObject::createDevioEntities(ActionDiscovery & actionDiscovery) const
{
	if ( m_createDevioEntitiesDone ) return;
	m_createDevioEntitiesDone = true;

	ObjectWithOutputPresentValue::createDevioEntities( actionDiscovery );

	createDevioDataEntity( actionDiscovery, "InProcess", ASN::BACnetPropertyIdentifier::InProcess, "Boolean", DEVIO_DATA_BOOL, DEVIO_INPUT, false );
	createDevioDataEntity( actionDiscovery, "AllWritesSuccessful", ASN::BACnetPropertyIdentifier::AllWritesSuccessful, "Boolean", DEVIO_DATA_BOOL, DEVIO_INPUT, false );
}

DevioEntityLinkInfo CommandObject::getDevioEntityLinkInfoFor(const ASN::BACnetPropertyIdentifier & propertyIdentifier, const UnsignedIntegerTag & propertyArrayIndex)
{
	if ( !propertyArrayIndex.hasValue() )
	{
		DevIO::kit::DiscoveredData *pdataEntityLnkHisto = NULL;
		std::map<ASN::BACnetPropertyIdentifier::ValueType,DevIO::kit::DiscoveredData>::iterator it;
		it=dataEntityLnkHistos.find(propertyIdentifier);
		if(it != dataEntityLnkHistos.end())
			pdataEntityLnkHisto = &(it->second);

		if ( propertyIdentifier == ASN::BACnetPropertyIdentifier::InProcess )
		{
			return DevioEntityLinkInfo( getEntityName("InProcess"), "Boolean", false, false ,pdataEntityLnkHisto );
		}

		if ( propertyIdentifier == ASN::BACnetPropertyIdentifier::AllWritesSuccessful )
		{
			return DevioEntityLinkInfo( getEntityName("AllWritesSuccessful"), "Boolean", false, false,pdataEntityLnkHisto );
		}
	}

	return ObjectWithOutputPresentValue::getDevioEntityLinkInfoFor(propertyIdentifier, propertyArrayIndex);
}

std::string CommandObject::getPresentValueBACnetType() const
{
	return "UnsignedInteger";
}

e_DEVIO_Objects CommandObject::getPresentValueDevioType() const
{
	return DEVIO_DATA_ULONG;
}


// class LifeSafety

LifeSafety::LifeSafety()
	: m_createDevioEntitiesDone( false )
{
}

void LifeSafety::createDevioEntities(ActionDiscovery & actionDiscovery) const
{
	if ( m_createDevioEntitiesDone ) return;
	m_createDevioEntitiesDone = true;

	ObjectWithInputPresentValue::createDevioEntities( actionDiscovery );
	ObjectWithEventState::createDevioEntities( actionDiscovery );

	createDevioDataEntity( actionDiscovery, "TrackingValue", ASN::BACnetPropertyIdentifier::TrackingValue, "BACnetLifeSafetyState", DEVIO_DATA_ULONG, DEVIO_INPUT, false );
	createDevioDataEntity( actionDiscovery, "Mode", ASN::BACnetPropertyIdentifier::Mode, "BACnetLifeSafetyMode", DEVIO_DATA_ULONG, DEVIO_INPUT_OUTPUT, false );
}

DevioEntityLinkInfo LifeSafety::getDevioEntityLinkInfoFor(const ASN::BACnetPropertyIdentifier & propertyIdentifier, const UnsignedIntegerTag & propertyArrayIndex)
{
	if ( !propertyArrayIndex.hasValue() )
	{
		DevIO::kit::DiscoveredData *pdataEntityLnkHisto = NULL;
		std::map<ASN::BACnetPropertyIdentifier::ValueType,DevIO::kit::DiscoveredData>::iterator it;
		it=dataEntityLnkHistos.find(propertyIdentifier);
		if(it != dataEntityLnkHistos.end())
			pdataEntityLnkHisto = &(it->second);

		if ( propertyIdentifier == ASN::BACnetPropertyIdentifier::TrackingValue )
		{
			return DevioEntityLinkInfo( getEntityName("TrackingValue"), "BACnetLifeSafetyState", false, false ,pdataEntityLnkHisto);
		}

		if ( propertyIdentifier == ASN::BACnetPropertyIdentifier::Mode )
		{
			return DevioEntityLinkInfo( getEntityName("Mode"), "BACnetLifeSafetyMode", false, false ,pdataEntityLnkHisto);
		}
	}

	DevioEntityLinkInfo linkInfo;

	linkInfo = ObjectWithInputPresentValue::getDevioEntityLinkInfoFor(propertyIdentifier, propertyArrayIndex);
	if ( linkInfo.isValid() ) return linkInfo;

	linkInfo = ObjectWithEventState::getDevioEntityLinkInfoFor(propertyIdentifier, propertyArrayIndex);
	if ( linkInfo.isValid() ) return linkInfo;

	return DevioEntityLinkInfo();
}

std::string LifeSafety::getPresentValueBACnetType() const
{
	return "BACnetLifeSafetyState";
}

e_DEVIO_Objects LifeSafety::getPresentValueDevioType() const
{
	return DEVIO_DATA_ULONG;
}

bool LifeSafety::hasReliability() const
{
	return true; // Required
}


// class LoopObject

LoopObject::LoopObject()
	: m_populatePropertyListDone( false )
	, m_createDevioEntitiesDone( false )
{
}

void LoopObject::populatePropertyList(ActionDiscovery & actionDiscovery)
{
	if ( m_populatePropertyListDone ) return;
	m_populatePropertyListDone = true;

	ObjectWithInputPresentValue::populatePropertyList( actionDiscovery );
	ObjectWithEventState::populatePropertyList( actionDiscovery );

	addProperty(actionDiscovery, ASN::BACnetPropertyIdentifier::Reliability, m_reliability, Optional);
}

void LoopObject::createDevioEntities(ActionDiscovery & actionDiscovery) const
{
	if ( m_createDevioEntitiesDone ) return;
	m_createDevioEntitiesDone = true;

	ObjectWithInputPresentValue::createDevioEntities( actionDiscovery );
	ObjectWithEventState::createDevioEntities( actionDiscovery );

	createDevioDataEntity( actionDiscovery, "ControlledVariableValue", ASN::BACnetPropertyIdentifier::ControlledVariableValue, "Real", DEVIO_DATA_FLOAT, DEVIO_INPUT, false );
	createDevioDataEntity( actionDiscovery, "Setpoint", ASN::BACnetPropertyIdentifier::Setpoint, "Real", DEVIO_DATA_FLOAT, DEVIO_INPUT, false );
}

DevioEntityLinkInfo LoopObject::getDevioEntityLinkInfoFor(const ASN::BACnetPropertyIdentifier & propertyIdentifier, const UnsignedIntegerTag & propertyArrayIndex)
{
	if ( !propertyArrayIndex.hasValue() )
	{
		DevIO::kit::DiscoveredData *pdataEntityLnkHisto = NULL;
		std::map<ASN::BACnetPropertyIdentifier::ValueType,DevIO::kit::DiscoveredData>::iterator it;
		it=dataEntityLnkHistos.find(propertyIdentifier);
		if(it != dataEntityLnkHistos.end())
			pdataEntityLnkHisto = &(it->second);

		if ( propertyIdentifier == ASN::BACnetPropertyIdentifier::ControlledVariableValue )
		{
			return DevioEntityLinkInfo( getEntityName("ControlledVariableValue"), "Real", false, false,pdataEntityLnkHisto );
		}

		if ( propertyIdentifier == ASN::BACnetPropertyIdentifier::Setpoint )
		{
			return DevioEntityLinkInfo( getEntityName("Setpoint"), "Real", false, false ,pdataEntityLnkHisto);
		}
	}

	DevioEntityLinkInfo linkInfo;

	linkInfo = ObjectWithInputPresentValue::getDevioEntityLinkInfoFor(propertyIdentifier, propertyArrayIndex);
	if ( linkInfo.isValid() ) return linkInfo;

	linkInfo = ObjectWithEventState::getDevioEntityLinkInfoFor(propertyIdentifier, propertyArrayIndex);
	if ( linkInfo.isValid() ) return linkInfo;

	return DevioEntityLinkInfo();
}

std::string LoopObject::getPresentValueBACnetType() const
{
	return "Real";
}

e_DEVIO_Objects LoopObject::getPresentValueDevioType() const
{
	return DEVIO_DATA_FLOAT;
}

bool LoopObject::hasReliability() const
{
	return m_reliability.hasValue();
}


// class MultiState

MultiState::MultiState()
	: m_populatePropertyListDone( false )
	, m_createDevioEntitiesDone( false )
{
}

void MultiState::populatePropertyList(ActionDiscovery & actionDiscovery)
{
	if ( m_populatePropertyListDone ) return;
	m_populatePropertyListDone = true;

	ObjectWithPresentValue::populatePropertyList( actionDiscovery );
	ObjectWithEventState::populatePropertyList( actionDiscovery );

	addProperty(actionDiscovery, ASN::BACnetPropertyIdentifier::StateText, stateText, Optional);
	addProperty(actionDiscovery, ASN::BACnetPropertyIdentifier::Reliability, m_reliability, Optional);
}

void MultiState::createDevioEntities(ActionDiscovery & actionDiscovery) const
{
	if ( m_createDevioEntitiesDone ) return;
	m_createDevioEntitiesDone = true;

	ObjectWithPresentValue::createDevioEntities( actionDiscovery );
	ObjectWithEventState::createDevioEntities( actionDiscovery );
}

DevioEntityLinkInfo MultiState::getDevioEntityLinkInfoFor(const ASN::BACnetPropertyIdentifier & propertyIdentifier, const UnsignedIntegerTag & propertyArrayIndex)
{
	DevioEntityLinkInfo linkInfo;

	linkInfo = ObjectWithPresentValue::getDevioEntityLinkInfoFor(propertyIdentifier, propertyArrayIndex);
	if ( linkInfo.isValid() ) return linkInfo;

	linkInfo = ObjectWithEventState::getDevioEntityLinkInfoFor(propertyIdentifier, propertyArrayIndex);
	if ( linkInfo.isValid() ) return linkInfo;

	return DevioEntityLinkInfo();
}

std::string MultiState::getPresentValueBACnetType() const
{
	return "UnsignedInteger";
}

e_DEVIO_Objects MultiState::getPresentValueDevioType() const
{
	return DEVIO_DATA_ULONG;
}

void MultiState::setPresentValueEntityOthersParameters(DevIO::kit::DiscoveredData & presentValueEntity) const
{
	ObjectWithPresentValue::setPresentValueEntityOthersParameters( presentValueEntity );

	if ( stateText.hasValue() )
	{
		std::ostringstream enumLabels;
		enumLabels << "ENUM/";

		for (CharacterStringArray::const_iterator it = stateText.begin(); it != stateText.end(); ++it )
		{
			enumLabels << "/";

			if ( it->hasValue() )
				enumLabels << it->asIso88591();
		}

		presentValueEntity[ DEVIO_ID_PARAMETER_UNIT ] = enumLabels.str();
	}
}

bool MultiState::hasReliability() const
{
	return m_reliability.hasValue();
}


// class MultiStateValueObject

MultiStateValueObject::MultiStateValueObject()
	: m_populatePropertyListDone( false )
{
}

void MultiStateValueObject::populatePropertyList(ActionDiscovery & actionDiscovery)
{
	if ( m_populatePropertyListDone ) return;
	m_populatePropertyListDone = true;

	MultiState::populatePropertyList( actionDiscovery );
	ObjectWithInputOrOutputPresentValue::populatePropertyList( actionDiscovery );
}


// class ProgramObject

ProgramObject::ProgramObject()
	: m_populatePropertyListDone( false )
	, m_createDevioEntitiesDone( false )
{
}

void ProgramObject::populatePropertyList(ActionDiscovery & actionDiscovery)
{
	if ( m_populatePropertyListDone ) return;
	m_populatePropertyListDone = true;

	BACnetObject::populatePropertyList( actionDiscovery );

	addProperty(actionDiscovery, ASN::BACnetPropertyIdentifier::ReasonForHalt, reasonForHalt, Optional);
	addProperty(actionDiscovery, ASN::BACnetPropertyIdentifier::DescriptionOfHalt, descriptionOfHalt, Optional);

	if ( actionDiscovery.equipment().vendorIdentifier() != 5 ) // Johnson Controls, Inc
		addProperty(actionDiscovery, ASN::BACnetPropertyIdentifier::ProgramLocation, programLocation, Optional);

	addProperty(actionDiscovery, ASN::BACnetPropertyIdentifier::Reliability, m_reliability, Optional);
}

void ProgramObject::createDevioEntities(ActionDiscovery & actionDiscovery) const
{
	if ( m_createDevioEntitiesDone ) return;
	m_createDevioEntitiesDone = true;

	BACnetObject::createDevioEntities( actionDiscovery );

	createDevioDataEntity( actionDiscovery, "ProgramState", ASN::BACnetPropertyIdentifier::ProgramState, "BACnetProgramState", DEVIO_DATA_ULONG, DEVIO_INPUT, m_reliability.hasValue() );
	createDevioDataEntity( actionDiscovery, "ProgramChange", ASN::BACnetPropertyIdentifier::ProgramChange, "BACnetProgramRequest", DEVIO_DATA_ULONG, DEVIO_INPUT_OUTPUT, m_reliability.hasValue() );

	if ( reasonForHalt.hasValue() )
	{
		createDevioDataEntity( actionDiscovery, "ReasonForHalt", ASN::BACnetPropertyIdentifier::ReasonForHalt, "BACnetProgramError", DEVIO_DATA_ULONG, DEVIO_INPUT, m_reliability.hasValue() );
	}

	if ( descriptionOfHalt.hasValue() )
	{
		createDevioDataEntity( actionDiscovery, "DescriptionOfHalt", ASN::BACnetPropertyIdentifier::DescriptionOfHalt, "CharacterString", DEVIO_DATA_ARRAY, DEVIO_INPUT, m_reliability.hasValue() );
	}

	if ( programLocation.hasValue() )
	{
		createDevioDataEntity( actionDiscovery, "ProgramLocation", ASN::BACnetPropertyIdentifier::ProgramLocation, "CharacterString", DEVIO_DATA_ARRAY, DEVIO_INPUT, m_reliability.hasValue() );
	}
}

DevioEntityLinkInfo ProgramObject::getDevioEntityLinkInfoFor(const ASN::BACnetPropertyIdentifier & propertyIdentifier, const UnsignedIntegerTag & propertyArrayIndex)
{
	if ( !propertyArrayIndex.hasValue() )
	{
		DevIO::kit::DiscoveredData *pdataEntityLnkHisto = NULL;
		std::map<ASN::BACnetPropertyIdentifier::ValueType,DevIO::kit::DiscoveredData>::iterator it;
		it=dataEntityLnkHistos.find(propertyIdentifier);
		if(it != dataEntityLnkHistos.end())
			pdataEntityLnkHisto = &(it->second);

		if ( propertyIdentifier == ASN::BACnetPropertyIdentifier::ProgramState )
		{
			return DevioEntityLinkInfo( getEntityName("ProgramState"), "BACnetProgramState", false, m_reliability.hasValue(),pdataEntityLnkHisto );
		}

		if ( propertyIdentifier == ASN::BACnetPropertyIdentifier::ProgramChange )
		{
			return DevioEntityLinkInfo( getEntityName("ProgramChange"), "BACnetProgramRequest", false, m_reliability.hasValue(),pdataEntityLnkHisto );
		}

		if ( propertyIdentifier == ASN::BACnetPropertyIdentifier::ReasonForHalt && reasonForHalt.hasValue() )
		{
			return DevioEntityLinkInfo( getEntityName("ReasonForHalt"), "BACnetProgramError", false, m_reliability.hasValue(),pdataEntityLnkHisto );
		}

		if ( propertyIdentifier == ASN::BACnetPropertyIdentifier::DescriptionOfHalt && descriptionOfHalt.hasValue() )
		{
			return DevioEntityLinkInfo( getEntityName("DescriptionOfHalt"), "CharacterString", false, m_reliability.hasValue(),pdataEntityLnkHisto );
		}

		if ( propertyIdentifier == ASN::BACnetPropertyIdentifier::ProgramLocation && programLocation.hasValue() )
		{
			return DevioEntityLinkInfo( getEntityName("ProgramLocation"), "CharacterString", false, m_reliability.hasValue(),pdataEntityLnkHisto );
		}
	}

	return BACnetObject::getDevioEntityLinkInfoFor(propertyIdentifier, propertyArrayIndex);
}


// class PulseConverterObject

PulseConverterObject::PulseConverterObject()
	: m_populatePropertyListDone( false )
	, m_createDevioEntitiesDone( false )
{
}

void PulseConverterObject::populatePropertyList(ActionDiscovery & actionDiscovery)
{
	if ( m_populatePropertyListDone ) return;
	m_populatePropertyListDone = true;

	ObjectWithInputPresentValue::populatePropertyList( actionDiscovery );
	ObjectWithEventState::populatePropertyList( actionDiscovery );

	addProperty(actionDiscovery, ASN::BACnetPropertyIdentifier::Units, units);
	addProperty(actionDiscovery, ASN::BACnetPropertyIdentifier::Reliability, m_reliability, Optional);
}

void PulseConverterObject::createDevioEntities(ActionDiscovery & actionDiscovery) const
{
	if ( m_createDevioEntitiesDone ) return;
	m_createDevioEntitiesDone = true;

	ObjectWithInputPresentValue::createDevioEntities( actionDiscovery );
	ObjectWithEventState::createDevioEntities( actionDiscovery );

	createDevioDataEntity( actionDiscovery, "AdjustValue", ASN::BACnetPropertyIdentifier::AdjustValue, "Real", DEVIO_DATA_FLOAT, DEVIO_INPUT_OUTPUT, false );
	createDevioDataEntity( actionDiscovery, "Count", ASN::BACnetPropertyIdentifier::Count, "UnsignedInteger", DEVIO_DATA_ULONG, DEVIO_INPUT, m_reliability.hasValue() );
}

DevioEntityLinkInfo PulseConverterObject::getDevioEntityLinkInfoFor(const ASN::BACnetPropertyIdentifier & propertyIdentifier, const UnsignedIntegerTag & propertyArrayIndex)
{
	if ( !propertyArrayIndex.hasValue() )
	{
		DevIO::kit::DiscoveredData *pdataEntityLnkHisto = NULL;
		std::map<ASN::BACnetPropertyIdentifier::ValueType,DevIO::kit::DiscoveredData>::iterator it;
		it=dataEntityLnkHistos.find(propertyIdentifier);
		if(it != dataEntityLnkHistos.end())
			pdataEntityLnkHisto = &(it->second);
		if ( propertyIdentifier == ASN::BACnetPropertyIdentifier::AdjustValue )
		{
			return DevioEntityLinkInfo( getEntityName("AdjustValue"), "Real", false, false ,pdataEntityLnkHisto);
		}

		if ( propertyIdentifier == ASN::BACnetPropertyIdentifier::Count )
		{
			return DevioEntityLinkInfo( getEntityName("Count"), "UnsignedInteger", false, m_reliability.hasValue(),pdataEntityLnkHisto );
		}
	}

	DevioEntityLinkInfo linkInfo;

	linkInfo = ObjectWithInputPresentValue::getDevioEntityLinkInfoFor(propertyIdentifier, propertyArrayIndex);
	if ( linkInfo.isValid() ) return linkInfo;

	linkInfo = ObjectWithEventState::getDevioEntityLinkInfoFor(propertyIdentifier, propertyArrayIndex);
	if ( linkInfo.isValid() ) return linkInfo;

	return DevioEntityLinkInfo();
}

std::string PulseConverterObject::getPresentValueBACnetType() const
{
	return "Real";
}

e_DEVIO_Objects PulseConverterObject::getPresentValueDevioType() const
{
	return DEVIO_DATA_FLOAT;
}

void PulseConverterObject::setPresentValueEntityOthersParameters(DevIO::kit::DiscoveredData & presentValueEntity) const
{
	ObjectWithInputPresentValue::setPresentValueEntityOthersParameters( presentValueEntity );

	presentValueEntity[ DEVIO_ID_PARAMETER_UNIT ] = units.asText();
}

bool PulseConverterObject::hasReliability() const
{
	return m_reliability.hasValue();
}


// class TrendLogObject

TrendLogObject::TrendLogObject()
	: m_populatePropertyListDone( false )
	, m_createDevioEntitiesDone( false )
{
}

void TrendLogObject::populatePropertyList(ActionDiscovery & actionDiscovery)
{
	if ( m_populatePropertyListDone ) return;
	m_populatePropertyListDone = true;

	if(actionDiscovery.equipment().discoNoEventState())
		BACnetObject::populatePropertyList( actionDiscovery );
	else
		ObjectWithEventState::populatePropertyList( actionDiscovery );

	addProperty(actionDiscovery, ASN::BACnetPropertyIdentifier::LogDeviceObjectProperty, logDeviceObjectProperty, Optional);
}

void TrendLogObject::createDevioEntities(ActionDiscovery & actionDiscovery) const
{
	if ( m_createDevioEntitiesDone ) return;
	m_createDevioEntitiesDone = true;

	if(actionDiscovery.equipment().discoNoEventState())
		BACnetObject::createDevioEntities( actionDiscovery );
	else
		ObjectWithEventState::createDevioEntities( actionDiscovery );
	createHistoricalEntity( actionDiscovery );
}

USHORT TrendLogObject::createHistoricalEntity(ActionDiscovery & actionDiscovery) const
{
	DevIO::kit::DiscoveredHistorical historicalEntity;

	historicalEntity.setName( objectName.asIso88591() );

	std::ostringstream address;
	address << Interface::global().parameters[ Interface::ParamDataObjectNumber ].key
			<< " " << objectIdentifier.getInstanceNumber();
	historicalEntity.setAddress( address.str() );

	historicalEntity.sHeaderIO.usIOType = DEVIO_INPUT;

	if ( description.hasValue() && !description.asIso88591().empty() )
	{
		historicalEntity[ DEVIO_ID_PARAMETER_DESCRIPTION ] = description.asIso88591();
	}
	else
		historicalEntity[ DEVIO_ID_PARAMETER_DESCRIPTION ] = objectName.asIso88591();

	bool containsAlarm;
	USHORT createResult = createHistoricalLinkEntities( actionDiscovery, historicalEntity, containsAlarm );

	if ( createResult == DEVIO_NO_DATA )
		createResult = createHistoricalLinkExternal( actionDiscovery, historicalEntity, containsAlarm );

	if ( createResult != DEVIO_OK )
		return createResult;

	std::ostringstream parameters;
	if ( containsAlarm )
	{
		historicalEntity.sHeaderIO.ulPeriodicity = actionDiscovery.equipment().discoveryHistoAlarmPeriod();
		parameters << DEVIO_PARAMETER_ALARMS;
	}
	historicalEntity.setParameters( parameters.str() );

	actionDiscovery.discoveredEquipment.add( historicalEntity );

	return DEVIO_OK;
}

USHORT TrendLogObject::createHistoricalLinkEntities(ActionDiscovery & actionDiscovery, DevIO::kit::DiscoveredHistorical & discoveredHistorical, bool & containsAlarm) const
{
	if ( !logDeviceObjectProperty.hasValue() )
		return DEVIO_NO_DATA;

	if (logDeviceObjectProperty.deviceIdentifier.hasValue() &&
		logDeviceObjectProperty.deviceIdentifier.getInstanceNumber() != actionDiscovery.equipment().instanceNumber() )
	{
		return DEVIO_NO_DATA;
	}

	BACnetObjects::const_iterator loggedObjectIt = actionDiscovery.bacnetObjects.find( logDeviceObjectProperty.objectIdentifier );

	if ( loggedObjectIt == actionDiscovery.bacnetObjects.end() )
	{
		return DEVIO_NO_DATA;
	}

	BACnetObject::Ptr loggedObject = loggedObjectIt->second;

	DevioEntityLinkInfo linkInfo = loggedObject->getDevioEntityLinkInfoFor( logDeviceObjectProperty.propertyIdentifier, logDeviceObjectProperty.propertyArrayIndex );

	if ( !linkInfo.isValid() )
	{
		return DEVIO_NO_DATA;
	}

	DevIO::kit::DiscoveredHistoricalLink historicalLinkValueEntity;
	historicalLinkValueEntity.setInfoFlags( actionDiscovery.equipment().discoIhdc() ? DEVIO_FLAG_HISTORICAL : linkInfo.pDataEntityLnkHisto->getInfoFlags() );
	std::ostringstream address;
	fillHistoricalLinkValueEntityAddress( address, linkInfo );
	historicalLinkValueEntity.setDataAddress( address.str() );
	historicalLinkValueEntity.setDataLinkAddress( actionDiscovery.equipment().discoIhdc() ? address.str() : (PSZ) linkInfo.pDataEntityLnkHisto->sHeaderIO.aucAddress );
	if(!((*(linkInfo.pDataEntityLnkHisto))[DEVIO_ID_PARAMETER_DESCRIPTION]).empty())
	{
		historicalLinkValueEntity[DEVIO_ID_PARAMETER_DESCRIPTION] = (*(linkInfo.pDataEntityLnkHisto))[DEVIO_ID_PARAMETER_DESCRIPTION];	
	}

	
	if(actionDiscovery.equipment().discoIhdc())
	{
		DevIO::kit::DiscoveredData DataEntityIHDC = *(linkInfo.pDataEntityLnkHisto);
		DataEntityIHDC.setInfoFlags(  DEVIO_FLAG_HISTORICAL );
		DataEntityIHDC.eraseAddress();
		DataEntityIHDC.setAddress( address.str() );
		DataEntityIHDC.sHeaderIO.ulPeriodicity = 0;
		DataEntityIHDC.sHeaderIO.usIOType = DEVIO_INPUT;
		std::set<DevIO::kit::DiscoveredData>::iterator it = actionDiscovery.ihdcDatas.find(DataEntityIHDC);
		if(it == actionDiscovery.ihdcDatas.end())
		{
			actionDiscovery.ihdcDatas.insert(DataEntityIHDC);	

			if ( actionDiscovery.equipment().discoBloc() )
				actionDiscovery.discoveredBlocH.add( DataEntityIHDC );
			else
				actionDiscovery.discoveredEquipment.add( DataEntityIHDC );
		}
	}
	discoveredHistorical.add( historicalLinkValueEntity );

	if ( !linkInfo.alarmName.empty() )
	{
		
		DevIO::kit::DiscoveredHistoricalLink historicalLinkAlarmEntity;
		if(!((*(linkInfo.pAlarmEntityLnkHisto))[DEVIO_ID_PARAMETER_DESCRIPTION]).empty())
		{
			historicalLinkAlarmEntity[DEVIO_ID_PARAMETER_DESCRIPTION] = (*(linkInfo.pAlarmEntityLnkHisto))[DEVIO_ID_PARAMETER_DESCRIPTION];	
		}
		historicalLinkAlarmEntity.setInfoFlags( actionDiscovery.equipment().discoIhdc() ? DEVIO_FLAG_HISTORICAL : linkInfo.pAlarmEntityLnkHisto->getInfoFlags());
		historicalLinkAlarmEntity.setDataAddress( Interface::global().parameters[ Interface::ParamHistoAlarm ].key );
		historicalLinkAlarmEntity.setDataLinkAddress( 
			actionDiscovery.equipment().discoIhdc() ? Interface::global().parameters[ Interface::ParamHistoAlarm ].key : (PSZ) linkInfo.pAlarmEntityLnkHisto->sHeaderIO.aucAddress );
		
		if(actionDiscovery.equipment().discoIhdc())
		{
			DevIO::kit::DiscoveredData DataEntityIHDC = *(linkInfo.pAlarmEntityLnkHisto);
			DataEntityIHDC.setInfoFlags( DEVIO_FLAG_HISTORICAL );
			DataEntityIHDC.eraseAddress();
			DataEntityIHDC.setAddress( Interface::global().parameters[ Interface::ParamHistoAlarm ].key );
			DataEntityIHDC.sHeaderIO.usIOType = DEVIO_INPUT;
			DataEntityIHDC.sHeaderIO.ulPeriodicity = 0;
			std::set<DevIO::kit::DiscoveredData>::iterator it = actionDiscovery.ihdcDatas.find(DataEntityIHDC);
			if(it == actionDiscovery.ihdcDatas.end())
			{
				actionDiscovery.ihdcDatas.insert(DataEntityIHDC);	
				
				if ( actionDiscovery.equipment().discoBloc() )
					actionDiscovery.discoveredBlocH.add( DataEntityIHDC );
				else
					actionDiscovery.discoveredEquipment.add( DataEntityIHDC );
			}

		}
		discoveredHistorical.add( historicalLinkAlarmEntity );
	}

	containsAlarm = linkInfo.valueIsAlarm || !linkInfo.alarmName.empty();
	return DEVIO_OK;
}

void TrendLogObject::fillHistoricalLinkValueEntityAddress(std::ostream & address, const DevioEntityLinkInfo & linkInfo) const
{
	address << Interface::global().parameters[ Interface::ParamHistoValue ].key
			<< " " << Interface::global().parameters[ Interface::ParamDataPropertyType ].key
			<< " " << linkInfo.valueBacnetType;

	if ( linkInfo.valueIsAlarm )
	{
		address << " " << Interface::global().parameters[ Interface::ParamHistoValueIsAlarm ].key;
	}

	if ( linkInfo.valueHasReliability )
	{
		address << " " << Interface::global().parameters[ Interface::ParamDataReadReliability ].key;
	}
}

USHORT TrendLogObject::createHistoricalLinkExternal(ActionDiscovery & actionDiscovery, DevIO::kit::DiscoveredHistorical & discoveredHistorical, bool & containsAlarm) const
{
	DevIO::kit::DiscoveredHistoricalLink historicalLinkValueEntity;
	historicalLinkValueEntity.setInfoFlags( DEVIO_FLAG_HISTORICAL );
	std::string address = Interface::global().parameters[ Interface::ParamHistoValue ].key;
	historicalLinkValueEntity.setDataAddress( address );
	historicalLinkValueEntity.setDataLinkAddress( address );
	historicalLinkValueEntity[ DEVIO_ID_PARAMETER_DESCRIPTION ] = (PSZ) discoveredHistorical.sHeader.aucName;
	discoveredHistorical.add( historicalLinkValueEntity );

	DevIO::kit::DiscoveredData externalDataEntity;
	externalDataEntity.setInfoFlags( DEVIO_FLAG_HISTORICAL );
	externalDataEntity.setAddress( address );
	externalDataEntity[ DEVIO_ID_PARAMETER_DESCRIPTION ] = historicalLinkValueEntity[ DEVIO_ID_PARAMETER_DESCRIPTION ];
	externalDataEntity.setType( DEVIO_DATA_DOUBLE );
	externalDataEntity.sHeaderIO.ulPeriodicity = 0;
	externalDataEntity.sHeaderIO.usIOType = DEVIO_INPUT;
	std::set<DevIO::kit::DiscoveredData>::iterator it = actionDiscovery.ihdcDatas.find( externalDataEntity );
	if(it == actionDiscovery.ihdcDatas.end())
	{
		actionDiscovery.ihdcDatas.insert( externalDataEntity );
		
		if ( actionDiscovery.equipment().discoBloc() )
			actionDiscovery.discoveredBlocH.add( externalDataEntity );
		else
			actionDiscovery.discoveredEquipment.add( externalDataEntity );
	}

	containsAlarm = false;
	return DEVIO_OK;
}


// class ActionDiscovery

const char * ActionDiscovery::m_blocAddressR = "BLOC_DATA";
const char * ActionDiscovery::m_blocAddressH = "BLOC_HISTO";

ActionDiscovery::ActionDiscovery(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest)
	: Action( equipment )
	, m_discoveryRequest( discoveryRequest )
{
}

Equipment & ActionDiscovery::equipment() const
{
	return m_equipment;
}

std::string ActionDiscovery::traceName() const
{
	return "discovering equipment";
}

void ActionDiscovery::clean()
{
	Action::clean();

	discoveredEquipment.setState( m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION );
	m_discoveryRequest.data()->sHeader.sStatus.usEquipment = m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION;
	discoveredEquipment.apply( m_discoveryRequest.data() );
}

Action::Result ActionDiscovery::start()
{
	if ( !checkEquipmentConnected() )
	{
		discoveredEquipment.setState( DEVIO_EQUIPMENT_DISCONNECTION );
		m_discoveryRequest.data()->sHeader.sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		discoveredEquipment.apply( m_discoveryRequest.data() );
		return Failed;
	}

	// Lire la propriété ModelName du device object de l'équipement
	BACnetObjectIdentifierTag objectIdentifier;
	objectIdentifier.setValue( ASN::BACnetObjectType::Device, m_equipment.instanceNumber() );

	ASN::BACnetPropertyIdentifier propertyIdentifier;
	propertyIdentifier = ASN::BACnetPropertyIdentifier::ModelName;

	return startSubAction(
		new ActionReadPropertyString(m_equipment, objectIdentifier, propertyIdentifier),
		this, &ActionDiscovery::subActionReadModelNameCompleted
		);
}

Action::Result ActionDiscovery::subActionReadModelNameCompleted(Result subActionResult, ActionReadPropertyString & subAction)
{
	if ( subAction.status() == DEVIO_NOT_FOUND )
	{
		LoggerDevIO(DEVIO_SCR_YELLOW, "\n Equipment(%s) on %s: Ignoring missing optional property")
			% m_equipment.id
			% m_equipment.layerStack()->id;
	}
	else
	{
		if ( fail(subAction.status()) )
			return Failed;

		if ( subAction.value().hasValue() )
			m_modelName = subAction.value().asIso88591();
	}

	// Lire la propriété FirmwareRevision du device object de l'équipement
	BACnetObjectIdentifierTag objectIdentifier;
	objectIdentifier.setValue( ASN::BACnetObjectType::Device, m_equipment.instanceNumber() );

	ASN::BACnetPropertyIdentifier propertyIdentifier;
	propertyIdentifier = ASN::BACnetPropertyIdentifier::FirmwareRevision;

	return startSubAction(
		new ActionReadPropertyString(m_equipment, objectIdentifier, propertyIdentifier),
		this, &ActionDiscovery::subActionReadFirmwareRevisionCompleted
		);
}

Action::Result ActionDiscovery::subActionReadFirmwareRevisionCompleted(Result subActionResult, ActionReadPropertyString & subAction)
{
	if ( subAction.status() == DEVIO_NOT_FOUND )
	{
		LoggerDevIO(DEVIO_SCR_YELLOW, "\n Equipment(%s) on %s: Ignoring missing optional property")
			% m_equipment.id
			% m_equipment.layerStack()->id;
	}
	else
	{
		if ( fail(subAction.status()) )
			return Failed;

		if ( subAction.value().hasValue() )
			m_firmwareRevision = subAction.value().asIso88591();
	}

	// Lire la propriété ObjectList du device object de l'équipement
	BACnetObjectIdentifierTag objectIdentifier;
	objectIdentifier.setValue( ASN::BACnetObjectType::Device, m_equipment.instanceNumber() );

	ASN::BACnetPropertyIdentifier propertyIdentifier;
	propertyIdentifier = ASN::BACnetPropertyIdentifier::ObjectList;

	return startSubAction(
		new ActionReadPropertyObjectIdentifiers(m_equipment,
												objectIdentifier,
												propertyIdentifier,
												Interface::global().parameters[ Interface::ParamEqReadArrayOnebyOne ].in( m_equipment.equipmentParameters().c_str() ).isSet()),
		this, &ActionDiscovery::subActionReadObjectListCompleted
		);
}

Action::Result ActionDiscovery::subActionReadObjectListCompleted(Result subActionResult, ActionReadPropertyObjectIdentifiers & subAction)
{
	if ( fail(subAction.status()) )
		return Failed;

	ObjectIdentifierArray objectIdentifiers = subAction.value();

	return createBACnetObjects(objectIdentifiers);
}

Action::Result ActionDiscovery::createBACnetObjects(const ObjectIdentifierArray & objectIdentifiers)
{
	size_t objectIndex = 0;

	for (ObjectIdentifierArray::const_iterator objectIdentifierIt = objectIdentifiers.begin(); objectIdentifierIt != objectIdentifiers.end(); ++objectIdentifierIt)
	{
		++objectIndex;

		if ( skipUnknownObjectTypes(*objectIdentifierIt) )
		{
			ASN::BACnetObjectType objectType;
			objectType = static_cast<ASN::BACnetObjectType::ValueType>( objectIdentifierIt->getObjectType() );
			LoggerDevIO(DEVIO_SCR_YELLOW, "\n Equipment(%s) on %s: Skipping discovering object %d/%d of unsupported type %s")
				% m_equipment.id
				% m_equipment.layerStack()->id
				% objectIndex
				% objectIdentifiers.size()
				% objectType;
			continue;
		}

		BACnetObject::Ptr bacnetObject;

		switch ( objectIdentifierIt->getObjectType() )
		{
			case ASN::BACnetObjectType::Accumulator:
				bacnetObject.reset( new AccumulatorObject() );
				break;

			case ASN::BACnetObjectType::AnalogInput:
				bacnetObject.reset( new AnalogInputObject() );
				break;

			case ASN::BACnetObjectType::AnalogOutput:
				bacnetObject.reset( new AnalogOutputObject() );
				break;

			case ASN::BACnetObjectType::AnalogValue:
				bacnetObject.reset( new AnalogValueObject() );
				break;

			case ASN::BACnetObjectType::Averaging:
				bacnetObject.reset( new AveragingObject() );
				break;

			case ASN::BACnetObjectType::BinaryInput:
				bacnetObject.reset( new BinaryInputObject() );
				break;

			case ASN::BACnetObjectType::BinaryOutput:
				bacnetObject.reset( new BinaryOutputObject() );
				break;

			case ASN::BACnetObjectType::BinaryValue:
				bacnetObject.reset( new BinaryValueObject() );
				break;

			case ASN::BACnetObjectType::Calendar:
				bacnetObject.reset( new CalendarObject() );
				break;

			case ASN::BACnetObjectType::Command:
				bacnetObject.reset( new CommandObject() );
				break;

			case ASN::BACnetObjectType::EventEnrollment:
				bacnetObject.reset( new EventEnrollmentObject() );
				break;

			case ASN::BACnetObjectType::LifeSafetyPoint:
				bacnetObject.reset( new LifeSafetyPointObject() );
				break;

			case ASN::BACnetObjectType::LifeSafetyZone:
				bacnetObject.reset( new LifeSafetyZoneObject() );
				break;

			case ASN::BACnetObjectType::Loop:
				bacnetObject.reset( new LoopObject() );
				break;

			case ASN::BACnetObjectType::MultiStateInput:
				bacnetObject.reset( new MultiStateInputObject() );
				break;

			case ASN::BACnetObjectType::MultiStateOutput:
				bacnetObject.reset( new MultiStateOutputObject() );
				break;

			case ASN::BACnetObjectType::MultiStateValue:
				bacnetObject.reset( new MultiStateValueObject() );
				break;

			case ASN::BACnetObjectType::Program:
				bacnetObject.reset( new ProgramObject() );
				break;

			case ASN::BACnetObjectType::PulseConverter:
				bacnetObject.reset( new PulseConverterObject() );
				break;

			case ASN::BACnetObjectType::TrendLog:
				bacnetObject.reset( new TrendLogObject() );
				break;

			default:
				ASN::BACnetObjectType objectType;
				objectType = static_cast<ASN::BACnetObjectType::ValueType>( objectIdentifierIt->getObjectType() );
				LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: discovering object %d/%d of unsupported type %s")
					% m_equipment.id
					% m_equipment.layerStack()->id
					% objectIndex
					% objectIdentifiers.size()
					% objectType;
				fail( DEVIO_NOT_SUPPORTED );
				return Failed;
		}

		bacnetObject->objectIdentifier = *objectIdentifierIt;
		bacnetObjects[ bacnetObject->objectIdentifier ] = bacnetObject;

		bacnetObject->populatePropertyList(*this);
	}

	return readPropertyVariables();
}

Action::Result ActionDiscovery::readPropertyVariables()
{
	m_currentPropertyVariableStartIt = m_propertyVariables.begin();
	return readNextPropertyVariables();
}

Action::Result ActionDiscovery::readNextPropertyVariables()
{
	if ( m_currentPropertyVariableStartIt == m_propertyVariables.end() )
	{
		return discoverObjects();
	}

	ActionReadPropertyMultiple::Ptr actionReadPropertyMultiple = ActionReadPropertyMultiple::Ptr(new ActionReadPropertyMultiple(m_equipment));

	m_currentPropertyVariableEndIt = m_currentPropertyVariableStartIt;
	unsigned long propertyVariableCount = 0;

	do
	{
		(*m_currentPropertyVariableEndIt)->addTo(actionReadPropertyMultiple);
		++m_currentPropertyVariableEndIt;
		++propertyVariableCount;
	} while (m_currentPropertyVariableEndIt != m_propertyVariables.end() && propertyVariableCount != m_equipment.discoMaxSize());

	return startSubAction(
		actionReadPropertyMultiple,
		this, &ActionDiscovery::subActionReadNextPropertyVariablesCompleted
	);
}

Action::Result ActionDiscovery::subActionReadNextPropertyVariablesCompleted(Result subActionResult, ActionReadPropertyMultiple & subAction)
{
	for (PropertyVariables::const_iterator propertyVariableIt = m_currentPropertyVariableStartIt; propertyVariableIt != m_currentPropertyVariableEndIt; ++propertyVariableIt)
	{
		USHORT status = (*propertyVariableIt)->status();

		if ( fail(status) )
			return Failed;
	}

	m_currentPropertyVariableStartIt = m_currentPropertyVariableEndIt;
	return readNextPropertyVariables();
}

Action::Result ActionDiscovery::discoverObjects()
{
	// Ajout de SOFTWARE_VERSION
	std::ostringstream softwareVersion;
	softwareVersion << m_modelName;
	if ( !m_modelName.empty() && !m_firmwareRevision.empty() )
		softwareVersion << " ";
	softwareVersion << m_firmwareRevision;
	if ( !m_modelName.empty() || !m_firmwareRevision.empty() )
		softwareVersion << " ";
	softwareVersion << "B" << m_equipment.protocolVersion().version << "." << m_equipment.protocolVersion().revision;
	discoveredEquipment[DEVIO_ID_PARAMETER_SOFTWARE_VERSION] = softwareVersion.str();

	// Ajout des entités spécifiques à chaque objet BACnet découvert
	BACnetObjects::const_iterator bacnetObjectIt;
	for ( bacnetObjectIt = bacnetObjects.begin(); bacnetObjectIt != bacnetObjects.end(); ++bacnetObjectIt )
	{
		if( bacnetObjectIt->first.getObjectType() != ASN::BACnetObjectType::TrendLog )
		{
			const BACnetObject & bacnetObject = *bacnetObjectIt->second;
			bacnetObject.createDevioEntities( *this );
		}
	}

	//Ajout des historiques de mesures == TrendLog
	for ( bacnetObjectIt = bacnetObjects.begin(); bacnetObjectIt != bacnetObjects.end(); ++bacnetObjectIt )
	{
		if( bacnetObjectIt->first.getObjectType() == ASN::BACnetObjectType::TrendLog )
		{
			const BACnetObject & bacnetObject = *bacnetObjectIt->second;
			bacnetObject.createDevioEntities( *this );
		}
	}

	// Ajout de l'historique des alarmes non sollicitées
	DevIO::kit::DiscoveredHistorical unsolicitedAlarmHistoricalEntity;
	unsolicitedAlarmHistoricalEntity.setName( UnsolicitedAlarmHistorical::alarmAddress );
	unsolicitedAlarmHistoricalEntity.setAddress( UnsolicitedAlarmHistorical::alarmAddress );
	unsolicitedAlarmHistoricalEntity.sHeaderIO.usIOType = DEVIO_INPUT;
	for ( bacnetObjectIt = bacnetObjects.begin(); bacnetObjectIt != bacnetObjects.end(); ++bacnetObjectIt )
	{
		const BACnetObject & bacnetObject = *bacnetObjectIt->second;
		bacnetObject.createUnsolicitedHistoricalLinkEntities(*this, unsolicitedAlarmHistoricalEntity, ASN::BACnetNotifyType::Alarm);
	}
	if ( !unsolicitedAlarmHistoricalEntity.empty() )
		discoveredEquipment.add( unsolicitedAlarmHistoricalEntity );

	// Ajout de l'historique des évènements non sollicités
	DevIO::kit::DiscoveredHistorical unsolicitedEventHistoricalEntity;
	unsolicitedEventHistoricalEntity.setName( UnsolicitedAlarmHistorical::eventAddress );
	unsolicitedEventHistoricalEntity.setAddress( UnsolicitedAlarmHistorical::eventAddress );
	unsolicitedEventHistoricalEntity.sHeaderIO.usIOType = DEVIO_INPUT;
	for ( bacnetObjectIt = bacnetObjects.begin(); bacnetObjectIt != bacnetObjects.end(); ++bacnetObjectIt )
	{
		const BACnetObject & bacnetObject = *bacnetObjectIt->second;
		bacnetObject.createUnsolicitedHistoricalLinkEntities(*this, unsolicitedEventHistoricalEntity, ASN::BACnetNotifyType::Event);
	}
	if ( !unsolicitedEventHistoricalEntity.empty() )
		discoveredEquipment.add( unsolicitedEventHistoricalEntity );

	// Ajout des blocs
	if ( !discoveredBlocR.empty() )
	{
		discoveredBlocR.setAddress(m_blocAddressR);
		discoveredBlocR.setParameters("-SINGLEWRITE");
		discoveredBlocR.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
		discoveredBlocR.sHeaderIO.ulPeriodicity = equipment().discoveryDataPeriod();
		discoveredEquipment.add(discoveredBlocR);
	}

	if ( !discoveredBlocH.empty() )
	{
		discoveredBlocH.setAddress(m_blocAddressH);
		discoveredBlocH.sHeaderIO.usIOType = DEVIO_INPUT;
		discoveredBlocH.sHeaderIO.ulPeriodicity = 0;
		discoveredEquipment.add(discoveredBlocH);
	}

	// Ajout des plannings
	DevIO::kit::DiscoveredFile planningEntity;
	planningEntity.setName("Planning");
	planningEntity.setAddress("PLANNING");
	planningEntity.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	discoveredEquipment.add( planningEntity );

	// Fin de l'auto-découverte
	discoveredEquipment.setState( DEVIO_OK );
	m_discoveryRequest.data()->sHeader.sStatus.usEquipment = DEVIO_OK;
	discoveredEquipment.apply( m_discoveryRequest.data() );
	return Completed;
}

bool ActionDiscovery::skipUnknownObjectTypes(const BACnetObjectIdentifierTag & objectIdentifier)
{
	switch ( objectIdentifier.getObjectType() )
	{
		case ASN::BACnetObjectType::Accumulator:
		case ASN::BACnetObjectType::AnalogInput:
		case ASN::BACnetObjectType::AnalogOutput:
		case ASN::BACnetObjectType::AnalogValue:
		case ASN::BACnetObjectType::Averaging:
		case ASN::BACnetObjectType::BinaryInput:
		case ASN::BACnetObjectType::BinaryOutput:
		case ASN::BACnetObjectType::BinaryValue:
		case ASN::BACnetObjectType::Calendar:
		case ASN::BACnetObjectType::Command:
		case ASN::BACnetObjectType::EventEnrollment:
		case ASN::BACnetObjectType::LifeSafetyPoint:
		case ASN::BACnetObjectType::LifeSafetyZone:
		case ASN::BACnetObjectType::Loop:
		case ASN::BACnetObjectType::MultiStateInput:
		case ASN::BACnetObjectType::MultiStateOutput:
		case ASN::BACnetObjectType::MultiStateValue:
		case ASN::BACnetObjectType::Program:
		case ASN::BACnetObjectType::PulseConverter:
		case ASN::BACnetObjectType::TrendLog:
			return false;

		default:
			return true;
	}
}

bool ActionDiscovery::fail(USHORT usState)
{
	if ( usState == DEVIO_OK )
		return false;

	discoveredEquipment.setState( usState );
	m_discoveryRequest.data()->sHeader.sStatus.usEquipment = usState;
	discoveredEquipment.apply( m_discoveryRequest.data() );
	return true;
}

} }
