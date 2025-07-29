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
#pragma warning( disable : 4275 4503 4786)
#endif

#include "BACnetIE/ActionReadDataProperty.h"
#include "BACnetIE/Equipment.h"
#include "BACnetIE/Logger.h"

namespace DevIO { namespace BACnetIE {


// class ActionReadDataPropertyInBloc

ActionReadDataPropertyInBloc::ActionReadDataPropertyInBloc(Equipment & equipment)
	: ActionReadDataPropertyBase(equipment)
	, m_success(true)
{
}

void ActionReadDataPropertyInBloc::setup(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
{
	for (USHORT dataIndex = 0; dataIndex < readWriteRequest->usNumberOfData; dataIndex++)
	{
		DEVIO_SRV_OBJECT & data = readWriteRequest->sObject[dataIndex];

		if (data.usTypeIO != DEVIO_INPUT &&
			data.usTypeIO != DEVIO_INPUT_OUTPUT)
		{
			LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s, Data(%d): Bad IO Type for input")
				% m_equipment.id
				% m_equipment.layerStack()->id
				% dataIndex;
			data.usState = DEVIO_ILLEGAL;
			data.sTime = DevIOTime::now();
			m_success = false;
			continue;
		}

		BACnetObjectIdentifierTag objectIdentifier;
		ASN::BACnetPropertyIdentifier propertyIdentifier;
		UnsignedIntegerTag propertyArrayIndex;
		std::string propertyType;
		bool readReliability;

		if (!ActionReadData::getParameters(data, objectIdentifier, propertyIdentifier, propertyArrayIndex, propertyType) ||
			!ActionReadData::getParametersForRead(data, readReliability))
		{
			LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s, Data(%d): Bad parameter")
				% m_equipment.id
				% m_equipment.layerStack()->id
				% dataIndex;
			data.usState = DEVIO_BAD_PARAMETERS;
			data.sTime = DevIOTime::now();
			m_success = false;
			continue;
		}

		DataInfoAny::Ptr dataInfo = createDataInfo(data, dataIndex, objectIdentifier, propertyIdentifier, propertyArrayIndex, propertyType, readReliability);
		if (!dataInfo.get())
		{
			m_success = false;
			continue;
		}

		m_dataInfos.push_back(dataInfo);
	}
}

USHORT ActionReadDataPropertyInBloc::status() const
{
	return DEVIO_OK;
}

bool ActionReadDataPropertyInBloc::getData(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest) const
{
	bool success = m_success;

	for (DataInfos::const_iterator dataInfoIt = m_dataInfos.begin(); dataInfoIt != m_dataInfos.end(); ++dataInfoIt)
	{
		DataInfoAny & dataInfo = **dataInfoIt;
		DEVIO_SRV_OBJECT & data = readWriteRequest->sObject[dataInfo.m_dataIndex];

		success &= dataInfo.getData(m_equipment, data);
	}

	return success;
}

Action::Result ActionReadDataPropertyInBloc::start()
{
	m_currentDataInfoStartIt = m_dataInfos.begin();

	return startSubActionReadPropertyMultiple();
}

Action::Result ActionReadDataPropertyInBloc::startSubActionReadPropertyMultiple()
{
	if (m_currentDataInfoStartIt == m_dataInfos.end())
	{
		return Completed;
	}

	m_actionReadPropertyMultiple = ActionReadPropertyMultiple::Ptr(new ActionReadPropertyMultiple(m_equipment));

	m_currentDataInfoEndIt = m_currentDataInfoStartIt;
	unsigned long dataInfoCount = 0;

	do
	{
		(*m_currentDataInfoEndIt)->addTo(m_actionReadPropertyMultiple);
		++m_currentDataInfoEndIt;
		++dataInfoCount;
	} while (m_currentDataInfoEndIt != m_dataInfos.end() && dataInfoCount != m_equipment.blocMaxSize());

	return startSubAction(
		m_actionReadPropertyMultiple,
		this, &ActionReadDataPropertyInBloc::subActionReadPropertyMultipleCompleted
	);
}

Action::Result ActionReadDataPropertyInBloc::subActionReadPropertyMultipleCompleted(Result subActionResult, ActionReadPropertyMultiple & subAction)
{
	m_currentDataInfoStartIt = m_currentDataInfoEndIt;
	return startSubActionReadPropertyMultiple();
}

ActionReadDataPropertyInBloc::DataInfoAny::Ptr ActionReadDataPropertyInBloc::createDataInfo(DEVIO_SRV_OBJECT & data, const USHORT & dataIndex, const BACnetObjectIdentifierTag & objectIdentifier, const ASN::BACnetPropertyIdentifier & propertyIdentifier, const UnsignedIntegerTag & propertyArrayIndex, const std::string & propertyType, const bool & readReliability)
{
	#define CREATE_DATA( typeName, Type ) \
		if ( propertyType == typeName ) \
		{ \
			if ( readReliability ) \
			{ \
				return DataInfoAny::Ptr( new DataInfoWithReliability<Type>( \
					dataIndex, \
					objectIdentifier, \
					propertyIdentifier, \
					propertyArrayIndex \
					) ); \
			} \
			else \
			{ \
				return DataInfoAny::Ptr( new DataInfo<Type>( \
					dataIndex, \
					objectIdentifier, \
					propertyIdentifier, \
					propertyArrayIndex \
					) ); \
			} \
		}

	FOR_EACH_BACNET_TYPE(CREATE_DATA)

	LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s, Data(%d): Bad property type")
		% m_equipment.id
		% m_equipment.layerStack()->id
		% dataIndex;
	data.usState = DEVIO_BAD_CONFIG;
	data.sTime = DevIOTime::now();

	return DataInfoAny::Ptr();
}


// class ActionReadDataPropertyInBloc::DataInfoAny

ActionReadDataPropertyInBloc::DataInfoAny::DataInfoAny(const USHORT & dataIndex, const BACnetObjectIdentifierTag & objectIdentifier, const ASN::BACnetPropertyIdentifier & propertyIdentifier, const UnsignedIntegerTag & propertyArrayIndex)
	: m_dataIndex(dataIndex)
	, m_objectIdentifier(objectIdentifier)
	, m_propertyIdentifier(propertyIdentifier)
	, m_propertyArrayIndex(propertyArrayIndex)
{
}

ActionReadDataPropertyInBloc::DataInfoAny::~DataInfoAny()
{
}

} }
