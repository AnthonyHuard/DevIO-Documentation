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

#include "stdafx.h"

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4996 4251 )
#endif

#include "IESintonyActionReadData.h"
#include "IESintonyEquipment.h"
#include "IESintonyInterface.h"
#include <time.h>

//-----------------------------------------------------------------------------
// class IESintonyActionReadData
//-----------------------------------------------------------------------------
const char * IESintonyActionReadData::codingNumberTag		= "-CN ";
const char * IESintonyActionReadData::senseTag				= " -S ";
const char * IESintonyActionReadData::clusterTag			= " -C ";
const char * IESintonyActionReadData::partitionTag			= " -P ";
const char * IESintonyActionReadData::valueTag				= " -V ";
const char * IESintonyActionReadData::inputOutputNumberTag	= " -N ";
const char * IESintonyActionReadData::peripheralTypeTag		= " -PT ";
const char * IESintonyActionReadData::peripheralNumberTag	= " -PN ";
const char * IESintonyActionReadData::generalEventTag		= "Event";

IESintonyActionReadData::IESintonyActionReadData(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: IESintonyActionReadWriteData(readWriteRequest)
{
}

void IESintonyActionReadData::start(IESintonyEquipment & equipment)
{
	if ( !equipment.connected() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment not connected");
		setAllDataState( DEVIO_EQUIPMENT_DISCONNECTION );
		return;
	}

	if (m_readWriteRequest->usBlocTypeIO != DEVIO_INPUT &&
		m_readWriteRequest->usBlocTypeIO != DEVIO_INPUT_OUTPUT)
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad IO Type for input");
		setAllDataState( DEVIO_ILLEGAL );
		return;
	}

	DevIOParameter blocTypeParam = IESintonyInterface::global()
		.parameters[ IESintonyInterface::ParamBlocType ]
		.in( (PCSTR) m_readWriteRequest->aucBlocAddress );
		
	if ( !blocTypeParam.getValue(m_blocType) )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad parameter %s", blocTypeParam.formal().key);
		setAllDataState( DEVIO_BAD_CONFIG );
		return;
	}
	
	DevIOParameter blocStartParam = IESintonyInterface::global()
		.parameters[ IESintonyInterface::ParamBlocStart ]
		.in( (PCSTR) m_readWriteRequest->aucBlocAddress );
		
	if ( !blocStartParam.getValue(m_blocStart) )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad parameter %s", blocStartParam.formal().key);
		setAllDataState( DEVIO_BAD_CONFIG );
		return;
	}
	
	DevIOParameter blocEndParam = IESintonyInterface::global()
		.parameters[ IESintonyInterface::ParamBlocEnd ]
		.in( (PCSTR) m_readWriteRequest->aucBlocAddress );
		
	if ( !blocEndParam.getValue(m_blocEnd) )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad parameter %s", blocEndParam.formal().key);
		setAllDataState( DEVIO_BAD_CONFIG );
		return;
	}
	
	unsigned short maxStructure;
	unsigned short lastStructure;
	switch ( m_blocType )
	{
		case InputStatus: maxStructure = 80; lastStructure = 463; break;
		case OutputStatus: maxStructure = 80; lastStructure = 153; break;
		case PartitionStatus: maxStructure = 4; lastStructure = 15; break;
		case SystemStatus: maxStructure = 0; lastStructure = 0; break;
		
		default:
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad bloc address: %s", m_readWriteRequest->aucBlocAddress);
			setAllDataState( DEVIO_BAD_CONFIG );
			return;
		}
	}
	
	if ( m_blocEnd > lastStructure )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad bloc address: %hd > %hd", m_blocEnd.number, lastStructure);
		setAllDataState( DEVIO_BAD_CONFIG );
		return;
	}
	
	if ( m_blocStart > m_blocEnd )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad bloc address: %hd > %hd", m_blocStart.number, m_blocEnd.number);
		setAllDataState( DEVIO_BAD_CONFIG );
		return;
	}
	
	if ( m_blocEnd - m_blocStart > maxStructure )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Too many structures to read: %hd / %hd", m_blocEnd - m_blocStart, maxStructure);
		setAllDataState( DEVIO_BAD_CONFIG );
		return;
	}
	
	std::ostringstream requestFrame;
	requestFrame	<< 'U'			// Upload sequence
					<< m_blocType
					<< '\0'			// Full upload value
					<< m_blocStart
					<< m_blocEnd;

	e_DEVIO_Status status = equipment.sendRequest( IESintonyFrame::DataTag, requestFrame.str() );
	
	if ( status != DEVIO_OK )
	{
		setAllDataState( status );
	}
	else
	{
		m_state = StateReadingStruct;
		m_active = true;
	}
}

void IESintonyActionReadData::process(IESintonyEquipment & equipment, e_DEVIO_Status status)
{
	m_active = false;
	
	switch ( m_state )
	{
		case StateReadingStruct: processStruct(equipment, status); break;
		case StateReadingEvent: processEvent(equipment, status); break;
	}
}

void IESintonyActionReadData::processStruct(IESintonyEquipment & equipment, e_DEVIO_Status status)
{
	if ( status != DEVIO_OK )
	{
		setAllDataState( status );
		return;
	}
	
	char dataHead;
	equipment.answerData >> dataHead;
	
	if ( !equipment.answerData || dataHead != 'X' )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad data head");
		setAllDataState( DEVIO_NO_OK );
		return;
	}
	
	typedef void (IESintonyActionReadData::* ProcessOneStruct)(IESintonyEquipment & equipment, unsigned short structIndex);
	ProcessOneStruct processOneStruct;
	
	switch ( m_blocType )
	{
		case InputStatus:		processOneStruct = &IESintonyActionReadData::inputStatus; break;
		case OutputStatus:		processOneStruct = &IESintonyActionReadData::outputStatus; break;
		case PartitionStatus:	processOneStruct = &IESintonyActionReadData::partitionStatus; break;
		case SystemStatus:		processOneStruct = &IESintonyActionReadData::systemStatus; break;
		
		default:
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad bloc address: %s", m_readWriteRequest->aucBlocAddress);
			setAllDataState( DEVIO_BAD_CONFIG );
			return;
		}
	}
	
	setAllDataState( DEVIO_NO_DATA );
	
	for ( unsigned short structIndex = m_blocStart; structIndex <= m_blocEnd; ++structIndex )
	{
		(this->*processOneStruct)(equipment, structIndex);
	}
}

void IESintonyActionReadData::inputStatus(IESintonyEquipment & equipment, unsigned short structIndex)
{
	unsigned char inputStatus1;
	equipment.answerData >> inputStatus1;
	
	if ( !equipment.answerData )
	{
		setAllDataState( DEVIO_NO_OK );
		return;
	}
	
	DevIOTime now = DevIOTime::now();
	
	for ( USHORT usDataIndex = 0; usDataIndex < m_readWriteRequest->usNumberOfData; usDataIndex++ )
	{
		if ( m_readWriteRequest->sObject[usDataIndex].usState != DEVIO_NO_DATA )
			continue;
		
		if ( !dataAddressMatch(usDataIndex, structIndex) )
			continue;
		
		std::string fieldName = requestedFieldName(usDataIndex);
		
		if ( fieldName == "Pstate" )
		{
			readDataBitField(usDataIndex, inputStatus1, 6, 2, now);
		}
		else if ( fieldName == "Lstate" )
		{
			readDataBitField(usDataIndex, inputStatus1, 3, 3, now);
		}
		else
		{
			PCSTR dataAddress = (PCSTR) m_readWriteRequest->sObject[usDataIndex].aucAddress;
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad data address: %s", dataAddress);
			setDataState(usDataIndex, DEVIO_BAD_CONFIG, now);
		}
	}
}

void IESintonyActionReadData::outputStatus(IESintonyEquipment & equipment, unsigned short structIndex)
{
	unsigned char outputStatus1;
	equipment.answerData >> outputStatus1;
	
	if ( !equipment.answerData )
	{
		setAllDataState( DEVIO_NO_OK );
		return;
	}
	
	DevIOTime now = DevIOTime::now();
	
	for ( USHORT usDataIndex = 0; usDataIndex < m_readWriteRequest->usNumberOfData; usDataIndex++ )
	{
		if ( m_readWriteRequest->sObject[usDataIndex].usState != DEVIO_NO_DATA )
			continue;
		
		if ( !dataAddressMatch(usDataIndex, structIndex) )
			continue;
		
		std::string fieldName = requestedFieldName(usDataIndex);
		
		if ( fieldName == "State" )
		{
			readDataBitField(usDataIndex, outputStatus1, 7, 1, now);
		}
		else if ( fieldName == "OutInTest" )
		{
			readDataBitField(usDataIndex, outputStatus1, 6, 1, now);
		}
		else if ( fieldName == "BlinkBit" )
		{
			readDataBitField(usDataIndex, outputStatus1, 5, 1, now);
		}
		else if ( fieldName == "NbrPulse" )
		{
			readDataBitField(usDataIndex, outputStatus1, 4, 1, now);
		}
		else
		{
			PCSTR dataAddress = (PCSTR) m_readWriteRequest->sObject[usDataIndex].aucAddress;
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad data address: %s", dataAddress);
			setDataState(usDataIndex, DEVIO_BAD_CONFIG, now);
		}
	}
}

void IESintonyActionReadData::partitionStatus(IESintonyEquipment & equipment, unsigned short structIndex)
{
	IESintonyWORD rState;
	unsigned char rArm, rSet, partitionStatus1, partitionStatus2;
	equipment.answerData >> rState >> rArm >> rSet >> partitionStatus1 >> partitionStatus2;
	
	if ( !equipment.answerData )
	{
		setAllDataState( DEVIO_NO_OK );
		return;
	}
	
	DevIOTime now = DevIOTime::now();
	
	for ( USHORT usDataIndex = 0; usDataIndex < m_readWriteRequest->usNumberOfData; usDataIndex++ )
	{
		if ( m_readWriteRequest->sObject[usDataIndex].usState != DEVIO_NO_DATA )
			continue;
		
		if ( !dataAddressMatch(usDataIndex, structIndex) )
			continue;
		
		std::string fieldName = requestedFieldName(usDataIndex);
		
		if ( fieldName == "RState" )
		{
			readData(usDataIndex, rState, now);
		}
		else if ( fieldName == "Rarm" )
		{
			readData(usDataIndex, rArm, now);
		}
		else if ( fieldName == "RSet" )
		{
			readData(usDataIndex, rSet, now);
		}
		else if ( fieldName == "PState" )
		{
			readDataBitField(usDataIndex, partitionStatus1, 6, 2, now);
		}
		else if ( fieldName == "PFA" )
		{
			readDataBitField(usDataIndex, partitionStatus1, 5, 1, now);
		}
		else if ( fieldName == "PPA" )
		{
			readDataBitField(usDataIndex, partitionStatus1, 4, 1, now);
		}
		else if ( fieldName == "PFS" )
		{
			readDataBitField(usDataIndex, partitionStatus1, 3, 1, now);
		}
		else if ( fieldName == "PPS" )
		{
			readDataBitField(usDataIndex, partitionStatus1, 2, 1, now);
		}
		else if ( fieldName == "PUS" )
		{
			readDataBitField(usDataIndex, partitionStatus1, 1, 1, now);
		}
		else if ( fieldName == "BA" )
		{
			readDataBitField(usDataIndex, partitionStatus1, 0, 1, now);
		}
		else if ( fieldName == "TAMP" )
		{
			readDataBitField(usDataIndex, partitionStatus2, 7, 1, now);
		}
		else if ( fieldName == "PA" )
		{
			readDataBitField(usDataIndex, partitionStatus2, 6, 1, now);
		}
		else if ( fieldName == "Fire" )
		{
			readDataBitField(usDataIndex, partitionStatus2, 5, 1, now);
		}
		else if ( fieldName == "AM" )
		{
			readDataBitField(usDataIndex, partitionStatus2, 4, 1, now);
		}
		else if ( fieldName == "Ch" )
		{
			readDataBitField(usDataIndex, partitionStatus2, 3, 1, now);
		}
		else if ( fieldName == "Mess" )
		{
			readDataBitField(usDataIndex, partitionStatus2, 2, 1, now);
		}
		else
		{
			PCSTR dataAddress = (PCSTR) m_readWriteRequest->sObject[usDataIndex].aucAddress;
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad data address: %s", dataAddress);
			setDataState(usDataIndex, DEVIO_BAD_CONFIG, now);
		}
	}
}

void IESintonyActionReadData::systemStatus(IESintonyEquipment & equipment, unsigned short structIndex)
{
	unsigned char systemStatus1, systemStatus2;
	equipment.answerData >> systemStatus1 >> systemStatus2;
	
	if ( !equipment.answerData )
	{
		setAllDataState( DEVIO_NO_OK );
		return;
	}
	
	DevIOTime now = DevIOTime::now();
	
	for ( USHORT usDataIndex = 0; usDataIndex < m_readWriteRequest->usNumberOfData; usDataIndex++ )
	{
		if ( m_readWriteRequest->sObject[usDataIndex].usState != DEVIO_NO_DATA )
			continue;
		
		if ( !dataAddressMatch(usDataIndex, structIndex) )
			continue;
		
		std::string fieldName = requestedFieldName(usDataIndex);
		
		if ( fieldName == "Mains" )
		{
			readDataBitField(usDataIndex, systemStatus1, 7, 1, now);
		}
		else if ( fieldName == "Batt" )
		{
			readDataBitField(usDataIndex, systemStatus1, 6, 1, now);
		}
		else if ( fieldName == "Fuse" )
		{
			readDataBitField(usDataIndex, systemStatus1, 5, 1, now);
		}
		else if ( fieldName == "Line" )
		{
			readDataBitField(usDataIndex, systemStatus1, 4, 1, now);
		}
		else if ( fieldName == "CMS1" )
		{
			readDataBitField(usDataIndex, systemStatus1, 3, 1, now);
		}
		else if ( fieldName == "CMS2" )
		{
			readDataBitField(usDataIndex, systemStatus1, 2, 1, now);
		}
		else if ( fieldName == "InComm" )
		{
			readDataBitField(usDataIndex, systemStatus1, 1, 1, now);
		}
		else if ( fieldName == "EvtQueue" )
		{
			readDataBitField(usDataIndex, systemStatus1, 0, 1, now);
		}
		else if ( fieldName == "ParamCh" )
		{
			readDataBitField(usDataIndex, systemStatus2, 7, 1, now);
		}
		else if ( fieldName == "EventOverflow" )
		{
			readDataBitField(usDataIndex, systemStatus2, 6, 1, now);
		}
		else if ( fieldName == "AVzone" )
		{
			readDataBitField(usDataIndex, systemStatus2, 0, 6, now);
		}
		else
		{
			PCSTR dataAddress = (PCSTR) m_readWriteRequest->sObject[usDataIndex].aucAddress;
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad data address: %s", dataAddress);
			setDataState(usDataIndex, DEVIO_BAD_CONFIG, now);
		}
	}
	
	bool evtQueue = systemStatus1 & 0x01;
	if ( evtQueue )
	{
		readEvent(equipment);
	}
}

void IESintonyActionReadData::readEvent(IESintonyEquipment & equipment)
{
	std::ostringstream requestFrame;
	requestFrame	<< 'U'											// Upload sequence
					<< static_cast<unsigned char>( EventMemory )
					<< '\0'											// Full upload value
					<< IESintonyWORD( 0 )							// Start
					<< IESintonyWORD( 1 );							// End

	e_DEVIO_Status status = equipment.sendRequest( IESintonyFrame::DataTag, requestFrame.str() );
	
	if ( status == DEVIO_OK )
	{
		m_state = StateReadingEvent;
		m_active = true;
	}
}

void IESintonyActionReadData::processEvent(IESintonyEquipment & equipment, e_DEVIO_Status status)
{
	if ( status != DEVIO_OK ) return;
	
	char dataHead;
	equipment.answerData >> dataHead;
	
	if ( !equipment.answerData || dataHead != 'X' )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad data head");
		return;
	}
	
	unsigned char size, blocType, sense;
	char codingNumber[4];
	equipment.answerData	>> size >> blocType >> sense
							>> codingNumber[0]
							>> codingNumber[1]
							>> codingNumber[2];
	codingNumber[3] = '\0';
	unsigned char nbRead = 4;
	
	if ( !equipment.answerData )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad event data");
		return;
	}
	
	if ( strcmp(codingNumber, "000") == 0 )
	{
		// La file d'événement est vide
		return;
	}

	DevIOTime dataTime = DevIOTime::now();
	
	typedef DevIOSharedPtr<InformationField> InformationFieldPtr;
	typedef std::map<unsigned char, InformationFieldPtr> InformationFields;
	InformationFields informationFields;
	
	enum
	{
		DateAndTime = 1,
		Partition = 4,
		Value = 7,
		InputOutputNumber = 9,
		PeripheralType = 13,
		PeripheralNumber = 14
	};
	
	while ( nbRead < size )
	{
		unsigned char informationFieldType;
		equipment.answerData >> informationFieldType;
		++nbRead;
		
		if ( !equipment.answerData )
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad event information field type");
			return;
		}
		
		unsigned char informationFieldSize = informationFieldType & 0x0F;
		informationFieldType >>= 4;
		if ( informationFieldSize == 0 )
		{
			equipment.answerData >> informationFieldSize;
			++nbRead;
			
			if ( !equipment.answerData )
			{
				DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad event information field size");
				return;
			}
		}
		
		switch ( informationFieldType )
		{
			case DateAndTime:
			{
				IESintonyBCD<unsigned short, 2> year;
				IESintonyBCD<unsigned short, 1> month, day, hour, minute, second;
				equipment.answerData >> year >> month >> day >> hour >> minute >> second;
				nbRead += 7;
				if ( !equipment.answerData )
				{
					DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad event date and time field");
					return;
				}
				
				dataTime = bcdTimeToDevIOTime(year, month, day, hour, minute, second);
				break;
			}
			
			case Partition:
			{
				InformationFieldPtr field( new InformationFieldPartition );
				if ( !field->readFrom(equipment.answerData, nbRead) ) return;
				informationFields[informationFieldType] = field;
				break;
			}
			
			case Value:
			{
				InformationFieldPtr field( new InformationFieldValue(informationFieldSize, codingNumber) );
				if ( !field->readFrom(equipment.answerData, nbRead) ) return;
				informationFields[informationFieldType] = field;
				break;
			}
			
			case InputOutputNumber:
			{
				InformationFieldPtr field( new InformationFieldBCD2Bytes("input output number", inputOutputNumberTag) );
				if ( !field->readFrom(equipment.answerData, nbRead) ) return;
				informationFields[informationFieldType] = field;
				break;
			}
			
			case PeripheralType:
			{
				InformationFieldPtr field( new InformationFieldBCD2Bytes("peripheral type", peripheralTypeTag) );
				if ( !field->readFrom(equipment.answerData, nbRead) ) return;
				informationFields[informationFieldType] = field;
				break;
			}
			
			case PeripheralNumber:
			{
				InformationFieldPtr field( new InformationFieldBCD2Bytes("peripheral number", peripheralNumberTag) );
				if ( !field->readFrom(equipment.answerData, nbRead) ) return;
				informationFields[informationFieldType] = field;
				break;
			}
			
			default:
			{
				equipment.answerData.ignore(informationFieldSize);
				nbRead += informationFieldSize;
				
				if ( !equipment.answerData )
				{
					DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad event information unknown field");
					return;
				}
			}
		}
	}
	
	const char startTag	= '@';
	const char endTag	= '$';
	const char stateTag	= '#';
	
	enum
	{
		StartValue	= 1,
		EndValue	= 0,
		StateValue	= 2
	};
	
	// Envoyer la donnée spécifique
	bool hasInputOutputNumber = informationFields.find(InputOutputNumber) != informationFields.end();
	
	std::ostringstream dataAddress;
	dataAddress << codingNumberTag << codingNumber;
	InformationFields::const_iterator fieldIt;
	for ( fieldIt = informationFields.begin(); fieldIt != informationFields.end(); ++fieldIt )
	{
		if ( fieldIt->first == Partition && hasInputOutputNumber ) continue;
		fieldIt->second->writeToAddress(dataAddress);
	}
	
	_DEVIO_VALUE value;
	value.us = (sense == endTag ? EndValue : (sense == startTag ? StartValue : StateValue) );
	
	sendUnsollicitedData( equipment.equipmentAddress(),
		dataAddress.str(),
		DEVIO_DATA_USHORT,
		value,
		dataTime );
	
	// Envoyer la donnée générale
	std::ostringstream dataValue;
	dataValue	<< codingNumberTag << codingNumber
				<< senseTag << (sense == endTag ? EndValue : (sense == startTag ? StartValue : StateValue) );
	for ( fieldIt = informationFields.begin(); fieldIt != informationFields.end(); ++fieldIt )
	{
		fieldIt->second->writeToValue(dataValue);
	}
	
	std::string valueString = dataValue.str();
	
	value.sBuffer.pvData = (PVOID) valueString.data();
	value.sBuffer.usLength = static_cast<USHORT>( valueString.size() );
	value.sBuffer.usLengthMax = value.sBuffer.usLength;
	value.sBuffer.usObjectType = DEVIO_DATA_CHAR;

	sendUnsollicitedData( equipment.equipmentAddress(),
		generalEventTag,
		DEVIO_DATA_ARRAY,
		value,
		dataTime );
	
	// Lire l'événement suivant
	readEvent(equipment);
}

bool IESintonyActionReadData::dataAddressMatch(USHORT usDataIndex, unsigned short structIndex)
{
	PCSTR dataAddress = (PCSTR) m_readWriteRequest->sObject[usDataIndex].aucAddress;
	
	DevIOParameter dataIndexParam = IESintonyInterface::global()
		.parameters[ IESintonyInterface::ParamDataIndex ]
		.in( dataAddress );
		
	unsigned short requestedStructIndex;
	if (!dataIndexParam.getValue(requestedStructIndex) ||
		requestedStructIndex < m_blocStart ||
		requestedStructIndex > m_blocEnd)
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad parameter %s", dataIndexParam.formal().key);
		setDataState( usDataIndex, DEVIO_BAD_CONFIG, DevIOTime::now() );
		return false;
	}
	
	return requestedStructIndex == structIndex;
}

std::string IESintonyActionReadData::requestedFieldName(USHORT usDataIndex)
{
	PCSTR dataAddress = (PCSTR) m_readWriteRequest->sObject[usDataIndex].aucAddress;
	
	DevIOParameter dataFieldParam = IESintonyInterface::global()
		.parameters[ IESintonyInterface::ParamDataField ]
		.in( dataAddress );
		
	std::string requestedFieldName;
	if ( !dataFieldParam.getValue( DevIOParameter::vc8ToVc6(requestedFieldName) ) )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad parameter %s", dataFieldParam.formal().key);
		setDataState( usDataIndex, DEVIO_BAD_CONFIG, DevIOTime::now() );
		return "";
	}
	
	return requestedFieldName;
}

void IESintonyActionReadData::readDataBitField(USHORT usDataIndex, unsigned char value, size_t bitOffset, size_t nbBits, const DevIOTime & now)
{
	size_t mask = (1 << nbBits) - 1;
	value = static_cast<unsigned char>( (value >> bitOffset) & mask );
	
	readData(usDataIndex, value, now);
}

void IESintonyActionReadData::readData(USHORT usDataIndex, unsigned long value, const DevIOTime & now)
{
	DEVIO_SRV_OBJECT & devioData = m_readWriteRequest->sObject[usDataIndex];
	
	switch ( devioData.usType )
	{
		case DEVIO_DATA_BOOL:	devioData.sValue.b	= static_cast<BOOL>(value); break;
		case DEVIO_DATA_BYTE:	devioData.sValue.by	= static_cast<BYTE>(value); break;
		case DEVIO_DATA_UCHAR:	devioData.sValue.uc	= static_cast<UCHAR>(value); break;
		case DEVIO_DATA_CHAR:	devioData.sValue.c	= static_cast<CHAR>(value); break;
		case DEVIO_DATA_USHORT:	devioData.sValue.us	= static_cast<USHORT>(value); break;
		case DEVIO_DATA_SHORT:	devioData.sValue.s	= static_cast<SHORT>(value); break;
		case DEVIO_DATA_UINT:	devioData.sValue.ui	= static_cast<UINT>(value); break;
		case DEVIO_DATA_INT:	devioData.sValue.i	= static_cast<INT>(value); break;
		case DEVIO_DATA_ULONG:	devioData.sValue.ul	= static_cast<ULONG>(value); break;
		case DEVIO_DATA_LONG:	devioData.sValue.l	= static_cast<LONG>(value); break;
		case DEVIO_DATA_FLOAT:	devioData.sValue.f	= static_cast<FLOAT>(value); break;
		case DEVIO_DATA_DOUBLE:	devioData.sValue.d	= static_cast<DOUBLE>(value); break;
		default:
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad type for data %s", devioData.aucAddress);
			setDataState(usDataIndex, DEVIO_BAD_CONFIG, now);
			return;
		}
	}
	
	setDataState(usDataIndex, DEVIO_OK, now);
}

void IESintonyActionReadData::setDataState(USHORT usDataIndex, e_DEVIO_Status usState, const DevIOTime & now)
{
	m_readWriteRequest->sObject[usDataIndex].usState = usState;
	m_readWriteRequest->sObject[usDataIndex].sTime = now;
}

DevIOTime IESintonyActionReadData::bcdTimeToDevIOTime(unsigned short year, unsigned short month,
	unsigned short day, unsigned short hour, unsigned short minute, unsigned short second)
{
	DevIOTime result;
	
	tm sTime;
	sTime.tm_isdst	= -1;
	sTime.tm_year	= year - 1900;
	sTime.tm_mon	= month - 1;
	sTime.tm_mday	= day;
	sTime.tm_hour	= hour;
	sTime.tm_min	= minute;
	sTime.tm_sec	= second;
	
	result.ulTimeT = static_cast<ULONG>( mktime(&sTime) );
	result.usMs = 0;
	
	return result;
}

void IESintonyActionReadData::sendUnsollicitedData(const std::string & equipmentAddress,
	const std::string & dataAddress,
	USHORT type,
	const _DEVIO_VALUE & value,
	const DevIOTime & dataTime)
{
	size_t bufferSize = sizeof(DEVIO_SRV_READ);
	if ( type == DEVIO_DATA_ARRAY )
	{
		bufferSize += value.sBuffer.usLengthMax;
	}
	
	std::auto_ptr<char> buffer( new char[bufferSize] );
	memset( buffer.get(), 0, bufferSize );
	
	PDEVIO_SRV_READ pSrvRead = reinterpret_cast<PDEVIO_SRV_READ>( buffer.get() );
	pSrvRead->sHeader.usAcces				= DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment	= DEVIO_UNSIGNIFIANT;
	pSrvRead->hEquipmentHandle				= DEVIO_UNSIGNIFIANT;
	pSrvRead->hBlocHandle					= DEVIO_UNSIGNIFIANT;
	pSrvRead->sHeader.sPassport.usNumBloc	= DEVIO_UNSIGNIFIANT;
	equipmentAddress.copy( (PSZ) pSrvRead->aucEquipmentAddress, DEVIO_LEN_ADDRESS_EQUIPMENT );
	pSrvRead->usNumberOfData = 1;
	pSrvRead->sObject[0].usState = DEVIO_OK;
	pSrvRead->sObject[0].sTime = dataTime;
	
	dataAddress.copy( (PSZ) pSrvRead->sObject[0].aucAddress, DEVIO_LEN_ADDRESS );
	pSrvRead->sObject[0].usType = type;
	pSrvRead->sObject[0].sValue = value;
	
	if ( type == DEVIO_DATA_ARRAY )
	{
		memcpy(pSrvRead + 1, value.sBuffer.pvData, value.sBuffer.usLengthMax);
	}
	
	const time_t horodate = dataTime.ulTimeT;
	
	DevIOScreenMsg(DEVIO_SCR_GREEN,
		"\n Unsollicited Read:"
		"\n  | address: %s"
		"\n  | value: %s"
		"\n  | time: %s",
		dataAddress.c_str(),
		DevIOValue2Text((e_DEVIO_Objects) type, value),
		ctime(&horodate) );
	
	USHORT usErreur = DevIOReqSend(
		(PSZ) IESintonyInterface::global().serverName().c_str(),
		DEVIO_RID_UNSOLLICITED_READ,
		buffer.get(),
		static_cast<USHORT>(bufferSize),
		DEVIO_PRIORITY_MIDLE_HIGHT
		);
	
	if ( usErreur != DEVIO_OK )
	{
		DevIOScreenMsg(DEVIO_SCR_RED,
			"\n Error %s in DevIOReqSend",
			DevIOStatus2Text((e_DEVIO_Status) usErreur) );
	}
}


//-----------------------------------------------------------------------------
// class IESintonyActionReadData::InformationFieldPartition
//-----------------------------------------------------------------------------
bool IESintonyActionReadData::InformationFieldPartition::readFrom(std::istream & is, unsigned char & nbRead)
{
	is >> m_cluster >> m_partition;
	nbRead += 2;
	
	if ( !is )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad event partition field");
		return false;
	}
	
	return true;
}

void IESintonyActionReadData::InformationFieldPartition::writeTo(std::ostream & os)
{
	os	<< clusterTag << m_cluster.number
		<< partitionTag << m_partition.number;
}


//-----------------------------------------------------------------------------
// class IESintonyActionReadData::InformationFieldValue
//-----------------------------------------------------------------------------
IESintonyActionReadData::InformationFieldValue::InformationFieldValue(unsigned char size, char * codingNumber)
	: m_size(size), m_codingNumber(codingNumber)
{
}

bool IESintonyActionReadData::InformationFieldValue::readFrom(std::istream & is, unsigned char & nbRead)
{
	if ( m_size < 1 || m_size > 8 )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad event value field size");
		return false;
	}
	
	memset(m_value, 0, 9);
	
	is.read(m_value, m_size);
	nbRead += m_size;
	
	if ( !is )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad event value field");
		return false;
	}
	
	return true;
}

void IESintonyActionReadData::InformationFieldValue::writeToValue(std::ostream & os)
{
	if (strcmp(m_codingNumber, "131") == 0 ||
		strcmp(m_codingNumber, "140") == 0 ||
		strcmp(m_codingNumber, "211") == 0 ||
		strcmp(m_codingNumber, "221") == 0 ||
		strcmp(m_codingNumber, "222") == 0 ||
		strcmp(m_codingNumber, "300") == 0 ||
		strcmp(m_codingNumber, "330") == 0 ||
		strcmp(m_codingNumber, "331") == 0 ||
		strcmp(m_codingNumber, "520") == 0 ||
		strcmp(m_codingNumber, "521") == 0 ||
		strcmp(m_codingNumber, "522") == 0 ||
		strcmp(m_codingNumber, "523") == 0 ||
		strcmp(m_codingNumber, "524") == 0 ||
		strcmp(m_codingNumber, "525") == 0 ||
		strcmp(m_codingNumber, "526") == 0 ||
		strcmp(m_codingNumber, "527") == 0 ||
		strcmp(m_codingNumber, "528") == 0 ||
		strcmp(m_codingNumber, "540") == 0)
	{
		os << valueTag << m_value;
	}
}

void IESintonyActionReadData::InformationFieldValue::writeToAddress(std::ostream & os)
{
	if (strcmp(m_codingNumber, "131") == 0 ||
		strcmp(m_codingNumber, "140") == 0 ||
		strcmp(m_codingNumber, "211") == 0 ||
		strcmp(m_codingNumber, "300") == 0 ||
		strcmp(m_codingNumber, "330") == 0 ||
		strcmp(m_codingNumber, "331") == 0 ||
		strcmp(m_codingNumber, "520") == 0 ||
		strcmp(m_codingNumber, "521") == 0 ||
		strcmp(m_codingNumber, "522") == 0 ||
		strcmp(m_codingNumber, "523") == 0 ||
		strcmp(m_codingNumber, "524") == 0 ||
		strcmp(m_codingNumber, "525") == 0 ||
		strcmp(m_codingNumber, "526") == 0 ||
		strcmp(m_codingNumber, "527") == 0 ||
		strcmp(m_codingNumber, "528") == 0 ||
		strcmp(m_codingNumber, "540") == 0)
	{
		os << valueTag << m_value;
	}
}


//-----------------------------------------------------------------------------
// class IESintonyActionReadData::InformationFieldBCD2Bytes
//-----------------------------------------------------------------------------
IESintonyActionReadData::InformationFieldBCD2Bytes::InformationFieldBCD2Bytes(const char * name, const char * tag)
	: m_name(name), m_tag(tag)
{
}

bool IESintonyActionReadData::InformationFieldBCD2Bytes::readFrom(std::istream & is, unsigned char & nbRead)
{
	is >> m_value;
	nbRead += 2;
	
	if ( !is )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad event %s field", m_name);
		return false;
	}
	
	return true;
}

void IESintonyActionReadData::InformationFieldBCD2Bytes::writeTo(std::ostream & os)
{
	os << m_tag << m_value.number;
}
