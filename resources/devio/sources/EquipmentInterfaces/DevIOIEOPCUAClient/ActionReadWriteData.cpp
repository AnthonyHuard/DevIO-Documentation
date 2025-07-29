//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2019					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
#pragma warning( disable : 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "Interface.h"
#include "ActionReadWriteData.h"

namespace DevIO { namespace OPCUAClientIE {

const ActionReadWriteData::mapOfStringType ActionReadWriteData::m_mapOfStringType = {
	{"-DT", DT},
	{"-UID", UID},
	{"-NID", NID},
	{"-ENID", ENID},
	{"-QN", QN},
	{"-LT", LT},
};

ActionReadWriteData::ActionReadWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: Action(equipment)
	, m_readWriteRequest(readWriteRequest)
{
}

void ActionReadWriteData::clean()
{
	Action::clean();
}

void ActionReadWriteData::setAllDataState(USHORT usState)
{
	DevIOTime now = DevIOTime::now();

	for (USHORT usDataIndex = 0; usDataIndex < m_readWriteRequest->usNumberOfData; usDataIndex++)
	{
		if (m_readWriteRequest->sObject[usDataIndex].usState != DEVIO_TEMPORIZE)
		{
			m_readWriteRequest->sObject[usDataIndex].usState = usState;
			m_readWriteRequest->sObject[usDataIndex].sTime = now;
		}
	}
}

void ActionReadWriteData::setDataState(USHORT usDataIndex, USHORT usState)
{
	DevIOTime now = DevIOTime::now();
	m_readWriteRequest->sObject[usDataIndex].usState = usState;
	m_readWriteRequest->sObject[usDataIndex].sTime = now;
}

Variant ^ ActionReadWriteData::devioStringToOpcVariant(_DEVIO_VALUE &sValue, StringType stringType)
{
	Variant ^variant = gcnew Variant();
	String ^string_value = gcnew String((wchar_t*)sValue.sBuffer.pvData, 0, sValue.sBuffer.usLength / 2);

	switch (stringType)
	{
		case DT:
			{
				DateTime ^string_dt = gcnew DateTime();
				string_dt = DateTime::Parse(string_value);
				variant = gcnew Variant(string_dt, TypeInfo::Scalars::DateTime);
			}	
			break;
		case UID:
			{
				Uuid ^string_uid = gcnew Uuid(string_value);
				variant = gcnew Variant(string_uid, TypeInfo::Scalars::Guid);
			}	
			break;
		case NID:
			{
				NodeId ^string_nid = gcnew NodeId(string_value);
				variant = gcnew Variant(string_nid, TypeInfo::Scalars::NodeId);
			}
			break;
			case ENID:
			{
				ExpandedNodeId ^string_enid = gcnew ExpandedNodeId(string_value);
				variant = gcnew Variant(string_enid, TypeInfo::Scalars::ExpandedNodeId);
			}
			break;
		case QN:
			{
				QualifiedName ^string_qn = gcnew QualifiedName(string_value);
				variant = gcnew Variant(string_qn, TypeInfo::Scalars::QualifiedName);
			}
			break;
		case LT:
			{
				LocalizedText ^string_lt = gcnew LocalizedText(string_value);
				variant = gcnew Variant(string_lt, TypeInfo::Scalars::LocalizedText);
			}	
			break;
		default:
			variant = gcnew Variant(string_value, TypeInfo::Scalars::String);
			break;
	}
	
	return variant;
}

template <typename T>
void convertArrayToOpcVariant(const std::vector<T>& vector_T, Variant ^%variant, TypeInfo ^type)
{
	array<T> ^ sArray = gcnew array<T>(vector_T.size());
	for (size_t i = 0; i < vector_T.size(); i++)
		sArray[i] = vector_T[i];

	variant = gcnew Variant(sArray, type);
}

Variant ^ ActionReadWriteData::devioArrayToOpcVariant(USHORT &usDevIOObjectType, _DEVIO_VALUE &sValue)
{
	Variant ^ variant = gcnew Variant();
	switch (sValue.sBuffer.usObjectType)
	{
		case DEVIO_DATA_BOOL:
			{
				std::vector<byte> vector_bool;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(usDevIOObjectType), sValue);
				USHORT status = devioValue >> vector_bool;
				if (status == DEVIO_OK)
				{
					array<bool> ^ sArray = gcnew array<bool>(vector_bool.size());
					for (size_t i = 0; i < vector_bool.size(); i++)
						sArray[i] = vector_bool[i];

					variant = gcnew Variant(sArray, TypeInfo::Arrays::Boolean);
				}
			}
			break;
		case DEVIO_DATA_BYTE:
			{
				std::vector<byte> vector_byte;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(usDevIOObjectType), sValue);
				USHORT status = devioValue >> vector_byte;
				if (status == DEVIO_OK)
					convertArrayToOpcVariant(vector_byte, variant, TypeInfo::Arrays::Byte);
			}
			break;
		case DEVIO_DATA_UCHAR:
		case DEVIO_DATA_CHAR:
			{
				std::vector<CHAR> vector_char;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(usDevIOObjectType), sValue);
				USHORT status = devioValue >> vector_char;
				if (status == DEVIO_OK)
					convertArrayToOpcVariant(vector_char, variant, TypeInfo::Arrays::SByte);
			}
			break;
		case DEVIO_DATA_USHORT:
			{
				std::vector<USHORT> vector_ushort;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(usDevIOObjectType), sValue);
				USHORT status = devioValue >> vector_ushort;
				if (status == DEVIO_OK)
					convertArrayToOpcVariant(vector_ushort, variant, TypeInfo::Arrays::UInt16);
			}
			break;
		case DEVIO_DATA_SHORT:
			{
				std::vector<SHORT> vector_short;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(usDevIOObjectType), sValue);
				USHORT status = devioValue >> vector_short;
				if (status == DEVIO_OK)
					convertArrayToOpcVariant(vector_short, variant, TypeInfo::Arrays::Int16);
			}
			break;
		case DEVIO_DATA_UINT:
			{
				std::vector<UINT> vector_uint;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(usDevIOObjectType), sValue);
				USHORT status = devioValue >> vector_uint;
				if (status == DEVIO_OK)
					convertArrayToOpcVariant(vector_uint, variant, TypeInfo::Arrays::UInt32);
			}
			break;
		case DEVIO_DATA_INT:
			{
				std::vector<INT> vector_int;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(usDevIOObjectType), sValue);
				USHORT status = devioValue >> vector_int;
				if (status == DEVIO_OK)
					convertArrayToOpcVariant(vector_int, variant, TypeInfo::Arrays::Int32);
			}
			break;
		case DEVIO_DATA_ULONG:
			{
				std::vector<ULONG> vector_ulong;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(usDevIOObjectType), sValue);
				USHORT status = devioValue >> vector_ulong;
				if (status == DEVIO_OK)
					convertArrayToOpcVariant(vector_ulong, variant, TypeInfo::Arrays::UInt64);
			}
			break;
		case DEVIO_DATA_LONG:
			{
				std::vector<LONG> vector_long;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(usDevIOObjectType), sValue);
				USHORT status = devioValue >> vector_long;
				if (status == DEVIO_OK)
					convertArrayToOpcVariant(vector_long, variant, TypeInfo::Arrays::Int64);
			}
			break;
		case DEVIO_DATA_FLOAT:
			{
				std::vector<float> vector_float;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(usDevIOObjectType), sValue);
				USHORT status = devioValue >> vector_float;
				if (status == DEVIO_OK)
					convertArrayToOpcVariant(vector_float, variant, TypeInfo::Arrays::Float);
			}
			break;
		case DEVIO_DATA_DOUBLE:
			{
				std::vector<double> vector_double;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(usDevIOObjectType), sValue);
				USHORT status = devioValue >> vector_double;
				if (status == DEVIO_OK)
					convertArrayToOpcVariant(vector_double, variant, TypeInfo::Arrays::Double);
			}
			break;
		default:
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n devioStringToOpcVariant : Devio Value To OPC Value :: Type not found (%i)")
				% sValue.sBuffer.usObjectType;
			break;
	}

	return variant;
}
Variant ^ ActionReadWriteData::devioToOpcVariant(DEVIO_SRV_OBJECT& object)
{
	USHORT	usDevIOObjectType = object.usType;
	_PDEVIO_VALUE psValue = &object.sValue;

	Variant ^ variant = gcnew Variant();
	switch (usDevIOObjectType)
	{
		case DEVIO_DATA_BOOL:
			variant = gcnew Variant(psValue->b == 0 ? false : true, TypeInfo::Scalars::Boolean);
			break;
		case DEVIO_DATA_BYTE:
			variant = gcnew Variant(psValue->by, TypeInfo::Scalars::Byte);
			break;
		case DEVIO_DATA_UCHAR:
		case DEVIO_DATA_CHAR:
			variant = gcnew Variant(psValue->by, TypeInfo::Scalars::SByte);
			break;
		case DEVIO_DATA_USHORT:
			variant = gcnew Variant(psValue->us, TypeInfo::Scalars::UInt16);
			break;
		case DEVIO_DATA_SHORT:
			variant = gcnew Variant(psValue->s, TypeInfo::Scalars::Int16);
			break;
		case DEVIO_DATA_UINT:
			variant = gcnew Variant(psValue->ui, TypeInfo::Scalars::UInt32);
			break;
		case DEVIO_DATA_INT:
			variant = gcnew Variant(psValue->i, TypeInfo::Scalars::Int32);
			break;
		case DEVIO_DATA_ULONG:
			if (strstr((PCSTR)object.aucParameters, "-ST") != 0)
				variant = gcnew Variant((StatusCode)psValue->ul, TypeInfo::Scalars::StatusCode);
			else
				variant = gcnew Variant((ULONGLONG)psValue->ul, TypeInfo::Scalars::UInt32);
			break;
		case DEVIO_DATA_LONG:
			variant = gcnew Variant((LONGLONG)psValue->l, TypeInfo::Scalars::Int32);
			break;
		case DEVIO_DATA_FLOAT:
			variant = gcnew Variant(psValue->f, TypeInfo::Scalars::Float);
			break;
		case DEVIO_DATA_DOUBLE:
			variant = gcnew Variant(psValue->d, TypeInfo::Scalars::Double);
			break;
		case DEVIO_DATA_STRING:
			{
				std::string dataParameters = (PCSTR)object.aucParameters;
				for (auto it = m_mapOfStringType.begin(); it != m_mapOfStringType.end(); ++it)
				{
					if (dataParameters.find(it->first) != std::string::npos)
						return devioStringToOpcVariant(*psValue, it->second);
				}

				return devioStringToOpcVariant(*psValue, UNKNOWN);
			}	
			break;
		case DEVIO_DATA_ARRAY:
			if (strstr((PCSTR)object.aucParameters, "-I8") != 0)
			{
				if (psValue->sBuffer.usLength == 8)
					variant = gcnew Variant(*(LONGLONG*)psValue->sBuffer.pvData, TypeInfo::Scalars::Int64);
				else if ((psValue->sBuffer.usLength % 8) == 0)
				{
					array<LONGLONG> ^ sArray = gcnew array<LONGLONG>(psValue->sBuffer.usLength / 8);
					for (USHORT i = 0; i < psValue->sBuffer.usLength / 8; i++)
						sArray[i] = ((LONGLONG*)psValue->sBuffer.pvData)[i];

					variant = gcnew Variant(sArray, TypeInfo::Arrays::Int64);
				}
				else
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n devioToOpcVariant : Devio Value To OPC Value :: Type not found (%i)") % usDevIOObjectType;
			}
			else if (strstr((PCSTR)object.aucParameters, "-U8") != 0)
			{
				if (psValue->sBuffer.usLength == 8)
					variant = gcnew Variant(*(ULONGLONG*)psValue->sBuffer.pvData, TypeInfo::Scalars::Int64);
				else if ((psValue->sBuffer.usLength % 8) == 0)
				{
					array<ULONGLONG> ^ sArray = gcnew array<ULONGLONG>(psValue->sBuffer.usLength / 8);
					for (USHORT i = 0; i < psValue->sBuffer.usLength / 8; i++)
						sArray[i] = ((ULONGLONG*)psValue->sBuffer.pvData)[i];

					variant = gcnew Variant(sArray, TypeInfo::Arrays::UInt64);
				}
				else
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n devioToOpcVariant : Devio Value To OPC Value :: Type not found (%i)") % usDevIOObjectType;
			}
			else
				variant = devioArrayToOpcVariant(usDevIOObjectType, *psValue);
			break;
		default:
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n devioToOpcVariant : Devio Value To OPC Value :: Type not found (%i)")
				% usDevIOObjectType;
			break;
	}
	return variant;
}
}}