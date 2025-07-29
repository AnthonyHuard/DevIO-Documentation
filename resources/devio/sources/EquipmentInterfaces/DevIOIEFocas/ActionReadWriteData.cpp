//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251 )
#endif

#include "ActionReadWriteData.h"
#include "Equipment.h"
#include "Interface.h"
#include <DevIoKitTime.h>
#include <DevIOKitTrace.h>
#include <fwlib32.h>
#include <boost/regex.hpp>

namespace DevIO { namespace Focas {

ActionReadWriteData::ActionReadWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionFocas( equipment )
	, m_readWriteRequest( readWriteRequest )
{
}

void ActionReadWriteData::clean()
{
	Action::clean();

	setAllDataState( m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION );
}

bool ActionReadWriteData::setup()
{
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

Action::Result ActionReadWriteData::processEvent(const EventTimerEquipment & event)
{
	setAllDataState( DEVIO_MAX_ECHANGES );

	return Failed;
}


short ActionReadWriteData::addressType(char kind)
{
	switch (kind)
	{
		case 'G': return 0;
		case 'F': return 1;
		case 'Y': return 2;
		case 'X': return 3;
		case 'A': return 4;
		case 'R': return 5;
		case 'T': return 6;
		case 'K': return 7;
		case 'C': return 8;
		case 'D': return 9;
		case 'M': return 10;
		case 'N': return 11;
		case 'E': return 12;
		default: return -1;
	}
}

bool ActionReadWriteData::decodeAddressPMC(DEVIO_SRV_OBJECT& object, short& addressType, short& dataType, short& start, short& end, short& bit)
{
	boost::regex re("([GFYXARTKCDMNE])([0-9]{4,5})((?:)|(?:\\.([0-7]))|(?:\\.\\.([0-9]{4,5})))");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress , mr, re ) )
	{
		bit = -1;
		addressType = ActionReadWriteData::addressType(mr.str(1)[0]);
		start = atoi(mr.str(2).c_str());
		if (mr.length(3) == 0)
			end = start;
		else if (mr[4].matched)
		{
			bit = atoi(mr.str(4).c_str());
			end = start;
		}
		else
			end = atoi(mr.str(5).c_str());

		switch (object.usType)
		{
		case DEVIO_DATA_BOOL:
			if (bit == -1)
				return false;
		case DEVIO_DATA_BYTE:
		case DEVIO_DATA_UCHAR:
		case DEVIO_DATA_CHAR:
			dataType = 0;
			break;
		case DEVIO_DATA_USHORT:
		case DEVIO_DATA_SHORT:
			if (end == start)
				end = start + 1;
			dataType = 1;
			break;
		case DEVIO_DATA_UINT:
		case DEVIO_DATA_INT:
		case DEVIO_DATA_ULONG:
		case DEVIO_DATA_LONG:
		case DEVIO_DATA_FLOAT:
			if (end == start)
				end = start + 3;
			dataType = 2;
			break;
		case DEVIO_DATA_ARRAY:
			{
				switch (object.sValue.sBuffer.usObjectType)
				{
				case DEVIO_DATA_BYTE:
				case DEVIO_DATA_UCHAR:
				case DEVIO_DATA_CHAR:
					dataType = 0;
					break;
				case DEVIO_DATA_USHORT:
				case DEVIO_DATA_SHORT:
					dataType = 1;
					break;
				case DEVIO_DATA_UINT:
				case DEVIO_DATA_INT:
				case DEVIO_DATA_ULONG:
				case DEVIO_DATA_LONG:
				case DEVIO_DATA_FLOAT:
					dataType = 2;
					break;
				default:
					return false;
				}
			break;
			}
		case DEVIO_DATA_STRING:
			{
				switch (object.sValue.sBuffer.usObjectType)
				{
				case DEVIO_DATA_BYTE:
				case DEVIO_DATA_UCHAR:
				case DEVIO_DATA_CHAR:
					dataType = 0;
					break;
				default:
					return false;
				}
			break;
			}
		default:
			return false;
		}

		return true;
	}

	return false;
}

bool ActionReadWriteData::decodeAddressMacro(DEVIO_SRV_OBJECT& object, short& number)
{
	boost::regex re("#([0-9]{1,5})");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress, mr, re ) )
	{
		number = atoi(mr.str(1).c_str());
		return true;
	}
	return false;
}

bool ActionReadWriteData::decodeAddressProgram(DEVIO_SRV_OBJECT& object, bool& name)
{
	boost::regex re("PRG(N|#)");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress, mr, re ) )
	{
		name = mr.str(1) == "N";
		return true;
	}
	return false;
}

bool ActionReadWriteData::decodeAddressProgramBloc(PUCHAR address)
{
	boost::regex re("PRG");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)address, mr, re ) )
	{
		return true;
	}
	return false;
}

bool ActionReadWriteData::decodeAddressSeqNum(DEVIO_SRV_OBJECT& object)
{
	boost::regex re("SEQ#");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress, mr, re ) )
	{
		return true;
	}
	return false;
}

bool ActionReadWriteData::decodeAddressStatinfoBloc(PUCHAR address)
{
	boost::regex re("STATINFO");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)address, mr, re ) )
	{
		return true;
	}
	return false;
}

bool ActionReadWriteData::decodeAddressStatinfoField(PUCHAR address, int& index)
{
	std::string address_up = (PSZ)address;
	std::transform(address_up.begin(), address_up.end(), address_up.begin(), ::toupper );
	if (address_up == "HDCK")		{ index = 0; return true; }
	if (address_up == "TMMODE")		{ index = 1; return true; }
	if (address_up == "AUT")		{ index = 2; return true; }
	if (address_up == "RUN")		{ index = 3; return true; }
	if (address_up == "MOTION")		{ index = 4; return true; }
	if (address_up == "MSTB")		{ index = 5; return true; }
	if (address_up == "EMERGENCY")	{ index = 6; return true; }
	if (address_up == "ALARM")		{ index = 7; return true; }
	if (address_up == "EDIT")		{ index = 8; return true; }
	return false;
}

bool ActionReadWriteData::decodeAddressStatinfoFS15BField(PUCHAR address, int& index)
{
	std::string address_up = (PSZ)address;
	std::transform(address_up.begin(), address_up.end(), address_up.begin(), ::toupper );
	if (address_up == "AUT")		{ index = 2; return true; }
	if (address_up == "MANUAL")		{ index = 3; return true; }
	if (address_up == "RUN")		{ index = 4; return true; }
	if (address_up == "EDIT")		{ index = 5; return true; }
	if (address_up == "MOTION")		{ index = 6; return true; }
	if (address_up == "MSTB")		{ index = 7; return true; }
	if (address_up == "EMERGENCY")	{ index = 8; return true; }
	if (address_up == "WRITE")		{ index = 9; return true; }
	if (address_up == "LABELSKIP")	{ index = 10; return true; }
	if (address_up == "ALARM")		{ index = 11; return true; }
	if (address_up == "WARNING")	{ index = 12; return true; }
	if (address_up == "BATTERY")	{ index = 13; return true; }
	return false;
}

bool ActionReadWriteData::decodeAddressToolOffset(DEVIO_SRV_OBJECT& object, short& number, short& type)
{
	boost::regex re("TOFS([0-9]+)/([0-9]+)");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress , mr, re ) )
	{
		number = atoi( mr.str(1).c_str() );
		type = atoi( mr.str(2).c_str() );
		return true;
	}
	return false;
}

bool ActionReadWriteData::decodeAddressWorkZeroOffset(DEVIO_SRV_OBJECT& object, short& number, short& axis)
{
	boost::regex re("ZOFS([0-9]+)(/([0-9]+))?");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress , mr, re ) )
	{
		number = atoi( mr.str(1).c_str() );
		if (mr.length(3) != 0)
			axis = atoi( mr.str(3).c_str() );
		else
			axis = -1;
		return true;
	}
	return false;
}

bool ActionReadWriteData::decodeAddressSerialSpindleLoad(DEVIO_SRV_OBJECT& object, short& number)
{
	boost::regex re("SPL([1-8])?");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress, mr, re ) )
	{
		if (mr.length(1) != 0)
			number = atoi(mr.str(1).c_str());
		else
			number = 0;

		switch (object.usType)
		{
		case DEVIO_DATA_USHORT:
		case DEVIO_DATA_SHORT:
		case DEVIO_DATA_UINT:
		case DEVIO_DATA_INT:
		case DEVIO_DATA_ULONG:
		case DEVIO_DATA_LONG:
		case DEVIO_DATA_FLOAT:
		case DEVIO_DATA_DOUBLE:
			if (number == 0)
				return false;
			break;

		case DEVIO_DATA_ARRAY:
			{
				switch (object.sValue.sBuffer.usObjectType)
				{
				case DEVIO_DATA_USHORT:
				case DEVIO_DATA_SHORT:
				case DEVIO_DATA_UINT:
				case DEVIO_DATA_INT:
				case DEVIO_DATA_ULONG:
				case DEVIO_DATA_LONG:
				case DEVIO_DATA_FLOAT:
				case DEVIO_DATA_DOUBLE:
					if (number != 0)
						return false;
					break;
				default:
					return false;
				}
			break;
			}
		default:
			return false;
		}

		return true;
	}
	return false;
}

bool ActionReadWriteData::decodeAddressAbsolutePosition(DEVIO_SRV_OBJECT& object, short& axis)
{
	boost::regex re("ABS([0-9]+)?");
	boost::cmatch mr;	

	if ( boost::regex_match( (PSZ)object.aucAddress, mr, re ) )
	{
		if (mr.length(1) != 0)
			axis = atoi(mr.str(1).c_str());
		else
			axis = -1;

		switch (object.usType)
		{
		case DEVIO_DATA_USHORT:
		case DEVIO_DATA_SHORT:
		case DEVIO_DATA_UINT:
		case DEVIO_DATA_INT:
		case DEVIO_DATA_ULONG:
		case DEVIO_DATA_LONG:
		case DEVIO_DATA_FLOAT:
		case DEVIO_DATA_DOUBLE:
			if (axis == -1)
				return false;
			break;

		case DEVIO_DATA_ARRAY:
			{
				switch (object.sValue.sBuffer.usObjectType)
				{
				case DEVIO_DATA_USHORT:
				case DEVIO_DATA_SHORT:
				case DEVIO_DATA_UINT:
				case DEVIO_DATA_INT:
				case DEVIO_DATA_ULONG:
				case DEVIO_DATA_LONG:
				case DEVIO_DATA_FLOAT:
				case DEVIO_DATA_DOUBLE:
					if (axis != -1)
						return false;
					break;
				default:
					return false;
				}
			break;
			}
		default:
			return false;
		}

		return true;
	}
	return false;
}

bool ActionReadWriteData::decodeActualRotationSpeed(DEVIO_SRV_OBJECT& object)
{
	boost::regex re("ARS");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress, mr, re ) )
	{
		return true;
	}
	return false;
}
bool ActionReadWriteData::decodeAddressRelativePosition(DEVIO_SRV_OBJECT& object, short& axis)
{
	boost::regex re("REL([0-9]+)?");
	boost::cmatch mr;	

	if ( boost::regex_match( (PSZ)object.aucAddress, mr, re ) )
	{
		if (mr.length(1) != 0)
			axis = atoi(mr.str(1).c_str());
		else
			axis = -1;

		switch (object.usType)
		{
		case DEVIO_DATA_USHORT:
		case DEVIO_DATA_SHORT:
		case DEVIO_DATA_UINT:
		case DEVIO_DATA_INT:
		case DEVIO_DATA_ULONG:
		case DEVIO_DATA_LONG:
		case DEVIO_DATA_FLOAT:
		case DEVIO_DATA_DOUBLE:
			if (axis == -1)
				return false;
			break;

		case DEVIO_DATA_ARRAY:
			{
				switch (object.sValue.sBuffer.usObjectType)
				{
				case DEVIO_DATA_USHORT:
				case DEVIO_DATA_SHORT:
				case DEVIO_DATA_UINT:
				case DEVIO_DATA_INT:
				case DEVIO_DATA_ULONG:
				case DEVIO_DATA_LONG:
				case DEVIO_DATA_FLOAT:
				case DEVIO_DATA_DOUBLE:
					if (axis != -1)
						return false;
					break;
				default:
					return false;
				}
			break;
			}
		default:
			return false;
		}

		return true;
	}
	return false;
}

bool ActionReadWriteData::decodeActualFeedRate(DEVIO_SRV_OBJECT& object)
{
	boost::regex re("AFR");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress, mr, re ) )
	{
		return true;
	}
	return false;
}
bool ActionReadWriteData::decodeMachinePosition(DEVIO_SRV_OBJECT& object, short& axis)
{
	boost::regex re("MAC([0-9]+)?");
	boost::cmatch mr;	

	if ( boost::regex_match( (PSZ)object.aucAddress, mr, re ) )
	{
		if (mr.length(1) != 0)
			axis = atoi(mr.str(1).c_str());
		else
			axis = -1;

		switch (object.usType)
		{
		case DEVIO_DATA_USHORT:
		case DEVIO_DATA_SHORT:
		case DEVIO_DATA_UINT:
		case DEVIO_DATA_INT:
		case DEVIO_DATA_ULONG:
		case DEVIO_DATA_LONG:
		case DEVIO_DATA_FLOAT:
		case DEVIO_DATA_DOUBLE:
			if (axis == -1)
				return false;
			break;

		case DEVIO_DATA_ARRAY:
			{
				switch (object.sValue.sBuffer.usObjectType)
				{
				case DEVIO_DATA_USHORT:
				case DEVIO_DATA_SHORT:
				case DEVIO_DATA_UINT:
				case DEVIO_DATA_INT:
				case DEVIO_DATA_ULONG:
				case DEVIO_DATA_LONG:
				case DEVIO_DATA_FLOAT:
				case DEVIO_DATA_DOUBLE:
					if (axis != -1)
						return false;
					break;
				default:
					return false;
				}
			break;
			}
		default:
			return false;
		}

		return true;
	}
	return false;
}

bool ActionReadWriteData::decodeAccelerationDecelerationDelay(DEVIO_SRV_OBJECT& object, short& axis)
{
	boost::regex re("ADLY([0-9]+)?");
	boost::cmatch mr;	

	if ( boost::regex_match( (PSZ)object.aucAddress, mr, re ) )
	{
		if (mr.length(1) != 0)
			axis = atoi(mr.str(1).c_str());
		else
			axis = -1;

		switch (object.usType)
		{
		case DEVIO_DATA_USHORT:
		case DEVIO_DATA_SHORT:
		case DEVIO_DATA_UINT:
		case DEVIO_DATA_INT:
		case DEVIO_DATA_ULONG:
		case DEVIO_DATA_LONG:
		case DEVIO_DATA_FLOAT:
		case DEVIO_DATA_DOUBLE:
			if (axis == -1)
				return false;
			break;

		case DEVIO_DATA_ARRAY:
			{
				switch (object.sValue.sBuffer.usObjectType)
				{
				case DEVIO_DATA_USHORT:
				case DEVIO_DATA_SHORT:
				case DEVIO_DATA_UINT:
				case DEVIO_DATA_INT:
				case DEVIO_DATA_ULONG:
				case DEVIO_DATA_LONG:
				case DEVIO_DATA_FLOAT:
				case DEVIO_DATA_DOUBLE:
					if (axis != -1)
						return false;
					break;
				default:
					return false;
				}
			break;
			}
		default:
			return false;
		}

		return true;
	}
	return false;
}

bool ActionReadWriteData::decodeToolGroupNum(DEVIO_SRV_OBJECT& object, short& number)
{
	boost::regex re("TG#([0-9]+)");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress, mr, re ) )
	{
		number = atoi(mr.str(1).c_str());

		return true;
	}
	return false;
}
bool ActionReadWriteData::decodeAlarmStatus(DEVIO_SRV_OBJECT& object)
{
	boost::regex re("ALRM");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress, mr, re ) )
	{
		return true;
	}
	return false;
}

bool ActionReadWriteData::decodeOperatorMessage(DEVIO_SRV_OBJECT& object, short& type)
{
	boost::regex re("OPMSG([0-4])");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress , mr, re ) )
	{
		type = atoi( mr.str(1).c_str() );
		return true;
	}
	return false;
}

bool ActionReadWriteData::decodeOperatorMessageNum(DEVIO_SRV_OBJECT& object, short& type)
{
	boost::regex re("OPMSG#([0-4])");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress , mr, re ) )
	{
		type = atoi( mr.str(1).c_str() );
		return true;
	}
	return false;
}

bool ActionReadWriteData::decodeServoAdjustmentLoopGain(DEVIO_SRV_OBJECT& object, short& axis)
{
	boost::regex re("SALG([0-9]+)?");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress, mr, re ) )
	{
		if (mr.length(1) != 0)
			axis = atoi(mr.str(1).c_str());
		else
			axis = -1;
		return true;
	}
	return false;
}

bool ActionReadWriteData::decodeServoAdjustmentRealCurrent(DEVIO_SRV_OBJECT& object, short& axis)
{
	boost::regex re("SARC([0-9]+)?");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress, mr, re ) )
	{
		if (mr.length(1) != 0)
			axis = atoi(mr.str(1).c_str());
		else
			axis = -1;
		return true;
	}
	return false;
}


bool ActionReadWriteData::decodeServoAdjustmentRealSpeed(DEVIO_SRV_OBJECT& object, short& axis)
{
	boost::regex re("SARS([0-9]+)?");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress, mr, re ) )
	{
		if (mr.length(1) != 0)
			axis = atoi(mr.str(1).c_str());
		else
			axis = -1;
		return true;
	}
	return false;
}


bool ActionReadWriteData::decodeNumberOfSpindle(DEVIO_SRV_OBJECT& object)
{
	boost::regex re("NBSPL");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress, mr, re ) )
	{
		return true;
	}
	return false;
}

bool ActionReadWriteData::decodeSpindleAjustementOperationMode(DEVIO_SRV_OBJECT& object, short& spindle)
{
	boost::regex re("SPLOM([0-9]+)?");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress, mr, re ) )
	{
		if (mr.length(1) != 0)
			spindle = atoi(mr.str(1).c_str());
		else
			spindle = -1;
		return true;
	}
	return false;
}

bool ActionReadWriteData::decodeSpindlePositionDeflection(DEVIO_SRV_OBJECT& object, short& spindle)
{
	boost::regex re("SPLPE([0-9]+)?");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress, mr, re ) )
	{
		if (mr.length(1) != 0)
			spindle = atoi(mr.str(1).c_str());
		else
			spindle = -1;
		return true;
	}
	return false;
}

bool ActionReadWriteData::decodeSpindlePositionDeflectionS1S2(DEVIO_SRV_OBJECT& object)
{
	boost::regex re("SPLPES1S2");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress, mr, re ) )
	{
		return true;
	}
	return false;
}

bool ActionReadWriteData::decodeSpindlePositionDeflectionZ(DEVIO_SRV_OBJECT& object)
{
	boost::regex re("SPLPEZ");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress, mr, re ) )
	{
		return true;
	}
	return false;
}

bool ActionReadWriteData::decodeSpindlePositionAdjustmentErrorSynMode(DEVIO_SRV_OBJECT& object)
{
	boost::regex re("SPLSESY");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress, mr, re ) )
	{
		return true;
	}
	return false;
}

bool ActionReadWriteData::decodeSpindlePositionAdjustmentErrorRigidTappingMode(DEVIO_SRV_OBJECT& object)
{
	boost::regex re("SPLSETP");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress, mr, re ) )
	{
		return true;
	}
	return false;
}

bool ActionReadWriteData::decodeSpindleAlarmNumber(DEVIO_SRV_OBJECT& object, short& spindle)
{
	boost::regex re("SPLALM([0-9]+)?");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress, mr, re ) )
	{
		if (mr.length(1) != 0)
			spindle = atoi(mr.str(1).c_str());
		else
			spindle = -1;
		return true;
	}
	return false;
}

bool ActionReadWriteData::decodeSpindleInputSignalName(const char* address, short& index)
{
	std::string address_up = (PSZ)address;
	std::transform(address_up.begin(), address_up.end(), address_up.begin(), ::toupper );
	// sgnl1
	if (address_up == "TLML")		{ index = 0; return true; }
	if (address_up == "TLMH")		{ index = 1; return true; }
	if (address_up == "CTH2")		{ index = 2; return true; }
	if (address_up == "CTH1")		{ index = 3; return true; }
	if (address_up == "SRV")		{ index = 4; return true; }
	if (address_up == "SFR")		{ index = 5; return true; }
	if (address_up == "ORCM")		{ index = 6; return true; }
	if (address_up == "MRDY")		{ index = 7; return true; }
	// sgnl2
	if (address_up == "ARST")		{ index = 8; return true; }
	if (address_up == "*ESP")		{ index = 9; return true; }
	if (address_up == "SPSL")		{ index = 10; return true; }
	if (address_up == "MCFN")		{ index = 11; return true; }
	if (address_up == "SOCN")		{ index = 12; return true; }
	if (address_up == "INTG")		{ index = 13; return true; }
	if (address_up == "RSL")		{ index = 14; return true; }
	if (address_up == "RCH")		{ index = 15; return true; }
	// sgnl3
	if (address_up == "INDX")		{ index = 16; return true; }
	if (address_up == "ROTA")		{ index = 17; return true; }
	if (address_up == "NRRO")		{ index = 18; return true; }
	if (address_up == "DEFM")		{ index = 19; return true; }

	return false;
}

bool ActionReadWriteData::decodeSpindleInputSignal(DEVIO_SRV_OBJECT& object, short& spindle, short& bit)
{
	boost::regex re("SPLI_([*A-Z125]+)(?:_([0-9]+))?");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress, mr, re ) )
	{
		if (!decodeSpindleInputSignalName(mr.str(1).c_str(), bit))
			return false;

		if (mr.length(2) != 0)
			spindle = atoi(mr.str(2).c_str());
		else
			spindle = -1;
		return true;
	}
	return false;
}

bool ActionReadWriteData::decodeSpindleOutputSignalName(const char* address, short& index)
{
	std::string address_up = (PSZ)address;
	std::transform(address_up.begin(), address_up.end(), address_up.begin(), ::toupper );
	// sgnl1
	if (address_up == "ALM")		{ index = 0; return true; }
	if (address_up == "SST")		{ index = 1; return true; }
	if (address_up == "SDT")		{ index = 2; return true; }
	if (address_up == "SAR")		{ index = 3; return true; }
	if (address_up == "LDT1")		{ index = 4; return true; }
	if (address_up == "LDT2")		{ index = 5; return true; }
	if (address_up == "TLM5")		{ index = 6; return true; }
	if (address_up == "ORAR")		{ index = 7; return true; }
	// sgnl2
	if (address_up == "CHP")		{ index = 8; return true; }
	if (address_up == "CFIN")		{ index = 9; return true; }
	if (address_up == "RCHP")		{ index = 10; return true; }
	if (address_up == "RCFN")		{ index = 11; return true; }

	return false;
}

bool ActionReadWriteData::decodeSpindleOutputSignal(DEVIO_SRV_OBJECT& object, short& spindle, short& bit)
{
	boost::regex re("SPLO_([*A-Z125]+)(?:_([0-9]+))?");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress, mr, re ) )
	{
		if (!decodeSpindleOutputSignalName(mr.str(1).c_str(), bit))
			return false;

		if (mr.length(2) != 0)
			spindle = atoi(mr.str(2).c_str());
		else
			spindle = -1;
		return true;
	}
	return false;
}

bool ActionReadWriteData:: decodeSpindleLoadMeterAndSpeedMeter(PUCHAR address, int& index)
{
	std::string address_up = (PSZ)address;
	std::transform(address_up.begin(), address_up.end(), address_up.begin(), ::toupper );
	if (address_up == "VALUE")		{ index = 0; return true; }	
	if (address_up == "UNIT")		{ index = 1; return true; }
	if (address_up == "NAME")		{ index = 2; return true; }
	if (address_up == "NBSPINDLES")	{ index = 3; return true; }
	if (address_up == "SUFF1")		{ index = 4; return true; }
	if (address_up == "SUFF2")		{ index = 5; return true; }

	return false;
}

bool ActionReadWriteData::decodeSpindleSpeedMeterBloc(PUCHAR address)
{
	boost::regex re("SMS");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)address , mr, re ) )
	{
		return true;
	}
	return false;
}

bool ActionReadWriteData::decodeSpindleLoadMeterBloc(PUCHAR address)
{
	boost::regex re("SLM");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)address , mr, re ) )
	{
		return true;
	}
	return false;
}

bool ActionReadWriteData::decodeAxisDataPosValue(PUCHAR address)
{
	boost::regex re("AXISPOS");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)address , mr, re ) )
	{
		return true;
	}
	return false;
}

bool ActionReadWriteData::decodeAxisServo(PUCHAR address)
{
	boost::regex re("AXISSRV");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)address , mr, re ) )
	{
		return true;
	}
	return false;
}

bool ActionReadWriteData::decodeAxisSpindle(PUCHAR address)
{
	boost::regex re("AXISSPL");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)address , mr, re ) )
	{
		return true;
	}
	return false;
}

bool ActionReadWriteData::decodeAxisSelectedSpindle(PUCHAR address)
{
	boost::regex re("AXISSELSPL");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)address , mr, re ) )
	{
		return true;
	}
	return false;
}

bool ActionReadWriteData::decodeAxisSpeed(PUCHAR address)
{
	boost::regex re("AXISSPD");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)address , mr, re ) )
	{
		return true;
	}
	return false;
}

bool ActionReadWriteData::decodePosition(PUCHAR address, int& index)
{
	std::string address_up = (PSZ)address;
	std::transform(address_up.begin(), address_up.end(), address_up.begin(), ::toupper );
	if (address_up == "ABSPOS")		{ index = 0; return true; }	
	if (address_up == "MACPOS")		{ index = 1; return true; }	
	if (address_up == "RELPOS")		{ index = 2; return true; }	
	if (address_up == "DISTGO")		{ index = 3; return true; }
	if (address_up == "HNDINTI")	{ index = 4; return true; }	
	if (address_up == "HNDINTO")	{ index = 5; return true; }	
	if (address_up == "STPRST")		{ index = 6; return true; }	
	if (address_up == "DTGPRST")	{ index = 7; return true; }	
	if (address_up == "SPBRST")		{ index = 8; return true; }	
	if (address_up == "DTGBRST")	{ index = 9; return true; }	

	return false;
}

bool ActionReadWriteData::decodeServo(PUCHAR address, int& index)
{
	std::string address_up = (PSZ)address;
	std::transform(address_up.begin(), address_up.end(), address_up.begin(), ::toupper );
	if (address_up == "LDMET")		{ index = 0; return true; }	
	if (address_up == "LDCURPCT")	{ index = 1; return true; }
	if (address_up == "LDCURAMP")	{ index = 2; return true; }
	return false;
}

bool ActionReadWriteData::decodeSpindle(PUCHAR address, int& index)
{
	std::string address_up = (PSZ)address;
	std::transform(address_up.begin(), address_up.end(), address_up.begin(), ::toupper );
	if (address_up == "LDMET")		{ index = 0; return true; }	
	if (address_up == "MTSPD")		{ index = 1; return true; }
	if (address_up == "SPD1")		{ index = 2; return true; }
	if (address_up == "SPD2")		{ index = 3; return true; }
	if (address_up == "LDMETAVG")	{ index = 4; return true; }
	if (address_up == "LDMETMAX")	{ index = 5; return true; }
	if (address_up == "LDMETMAXA")	{ index = 6; return true; }
	if (address_up == "TIME")		{ index = 7; return true; }
	return false;
}

bool ActionReadWriteData::decodeSpeed(PUCHAR address, int& index)
{
	std::string address_up = (PSZ)address;
	std::transform(address_up.begin(), address_up.end(), address_up.begin(), ::toupper );
	if (address_up == "FR")			{ index = 0; return true; }	
	if (address_up == "SPLSP")		{ index = 1; return true; }
	if (address_up == "JOGSP")		{ index = 2; return true; }
	if (address_up == "TTSPD")		{ index = 3; return true; }
	if (address_up == "ROTSPD")		{ index = 4; return true; }
	if (address_up == "FR2")		{ index = 5; return true; }
	return false;
}

bool ActionReadWriteData::decodeToolTipAbsPos(DEVIO_SRV_OBJECT& object, short &index)
{
	boost::regex re("TTPOS[12]");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress, mr, re ) )
	{
		index = atoi(mr.str(1).c_str()) - 1;
		return true;
	}
	return false;
}

bool ActionReadWriteData::decodeToolNumber(DEVIO_SRV_OBJECT& object, short &group, short& number)
{
	boost::regex re("T#([0-9]+)/([0-9]+)");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress, mr, re ) )
	{
		group = atoi(mr.str(1).c_str());
		number = atoi(mr.str(2).c_str());
		return true;
	}
	return false;
}

bool ActionReadWriteData:: decodePeriodicMaintenanceMachineItem(DEVIO_SRV_OBJECT& object, short& number)
{
	boost::regex re("PMMI([0-9]+)");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress, mr, re ) )
	{
		number = atoi(mr.str(1).c_str());
		return true;
	}
	return false;
}

bool ActionReadWriteData:: decodeParameter(DEVIO_SRV_OBJECT& object, short& dataType, short& start, short& end, short& bit, short& axis)
{
	boost::regex re("P([0-9]{5})((?:)|(?:\\.([0-7]))|(?:\\.\\.([0-9]{5})))(?:A([1-9][0-9]?))?");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress , mr, re ) )
	{
		axis = 0;
		bit = -1;
		start = atoi(mr.str(1).c_str()); 
		if (mr.length(2) == 0)
			end = start;
		else if (mr[3].matched)
		{
			bit = atoi(mr.str(3).c_str());
			end = start;
		}
		else
			end = atoi(mr.str(4).c_str());

		if (mr.length(5) != 0)
			axis = atoi(mr.str(5).c_str());

		switch (object.usType)
		{
		case DEVIO_DATA_BOOL:
			if (bit == -1)
				return false;
			dataType = 0;
			break;
		case DEVIO_DATA_BYTE:
		case DEVIO_DATA_UCHAR:
		case DEVIO_DATA_CHAR:
			dataType = 1;
			break;
		case DEVIO_DATA_USHORT:
		case DEVIO_DATA_SHORT:
			dataType = 2;
			break;
		case DEVIO_DATA_UINT:
		case DEVIO_DATA_INT:
		case DEVIO_DATA_ULONG:
		case DEVIO_DATA_LONG:
			dataType = 3;
			break;
		case DEVIO_DATA_FLOAT:
		case DEVIO_DATA_DOUBLE:
			dataType = 4;
			break;
		case DEVIO_DATA_ARRAY:
			{
				switch (object.sValue.sBuffer.usObjectType)
				{
				case DEVIO_DATA_BYTE:
				case DEVIO_DATA_UCHAR:
				case DEVIO_DATA_CHAR:
					dataType = 1;
					break;
				case DEVIO_DATA_USHORT:
				case DEVIO_DATA_SHORT:
					dataType = 2;
					break;
				case DEVIO_DATA_UINT:
				case DEVIO_DATA_INT:
				case DEVIO_DATA_ULONG:
				case DEVIO_DATA_LONG:
					dataType = 3;
					break;
				case DEVIO_DATA_FLOAT:
				case DEVIO_DATA_DOUBLE:
					dataType = 4;
					break;
				default:
					return false;
				}
				dataType += 10;
			break;
			}
		case DEVIO_DATA_STRING:
			{
				switch (object.sValue.sBuffer.usObjectType)
				{
				case DEVIO_DATA_BYTE:
				case DEVIO_DATA_UCHAR:
				case DEVIO_DATA_CHAR:
					dataType = 1;
					break;
				default:
					return false;
				}
				dataType += 20;
			break;
			}
		default:
			return false;
		}

		return true;
	}

	return false;
}

bool ActionReadWriteData::decodeServoID(PUCHAR address, short& axis)
{
	boost::regex re("SRVID([0-9]+)");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)address, mr, re ) )
	{
		axis = atoi(mr.str(1).c_str());
		return true;
	}
	return false;
}

bool ActionReadWriteData::decodeSpindleID(PUCHAR address, short& spindle)
{
	boost::regex re("SPLID([0-9]+)");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)address, mr, re ) )
	{
		spindle = atoi(mr.str(1).c_str());
		return true;
	}
	return false;
}
///////////////
bool ActionReadWriteData:: decodeDiagnosis(DEVIO_SRV_OBJECT& object,short& dataType,short& number,short& bit, short& axis)
{
	boost::regex re("DIAG([0-9]{4})((?:)|(?:\\.([0-7]))|(?:\\.\\.([0-9]{4})))(?:A([1-9][0-9]?))?");	
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress , mr, re ) )
	{		
		axis = 0;
		bit = -1;
		number = atoi(mr.str(1).c_str());
		if (mr.length(5) != 0)
			axis = atoi(mr.str(5).c_str());
		switch (object.usType)
		{
		case DEVIO_DATA_BOOL:
			dataType = 0;
			break;
		case DEVIO_DATA_BYTE:
		case DEVIO_DATA_UCHAR:
		case DEVIO_DATA_CHAR:
			dataType = 1;
			break;
		case DEVIO_DATA_USHORT:
		case DEVIO_DATA_SHORT:
			dataType = 2;
			break;
		case DEVIO_DATA_UINT:
		case DEVIO_DATA_INT:
		case DEVIO_DATA_ULONG:
		case DEVIO_DATA_LONG:
			dataType = 3;
			break;
		case DEVIO_DATA_FLOAT:
		case DEVIO_DATA_DOUBLE:
			dataType = 4;
			break;
		case DEVIO_DATA_ARRAY:
			{
				switch (object.sValue.sBuffer.usObjectType)
				{
				case DEVIO_DATA_BYTE:
				case DEVIO_DATA_UCHAR:
				case DEVIO_DATA_CHAR:
					dataType = 1;
					break;
				case DEVIO_DATA_USHORT:
				case DEVIO_DATA_SHORT:
					dataType = 2;
					break;
				case DEVIO_DATA_UINT:
				case DEVIO_DATA_INT:
				case DEVIO_DATA_ULONG:
				case DEVIO_DATA_LONG:
					dataType = 3;
					break;
				case DEVIO_DATA_FLOAT:
				case DEVIO_DATA_DOUBLE:
					dataType = 4;
					break;
				default:
					return false;
				}
				dataType += 10;
			break;
			}
		case DEVIO_DATA_STRING:
			{
				switch (object.sValue.sBuffer.usObjectType)
				{
				case DEVIO_DATA_BYTE:
				case DEVIO_DATA_UCHAR:
				case DEVIO_DATA_CHAR:
					dataType = 1;
					break;
				default:
					return false;
				}
				dataType += 20;
			break;
			}
		default:
			return false;
		}
		return true;
	}
	return false;
}
////////////
bool ActionReadWriteData::decodeActiveCutting(DEVIO_SRV_OBJECT& object)
{
	boost::regex re("ACUT#");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress, mr, re ) )
	{	
		return true;
	}
	return false;
}

bool ActionReadWriteData::decodeActivePiercing(DEVIO_SRV_OBJECT& object)
{
	boost::regex re("APRC#");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress, mr, re ) )
	{
		return true;
	}
	return false;
}

bool ActionReadWriteData::decodeActiveSlope(DEVIO_SRV_OBJECT& object)
{
	boost::regex re("ASLP#");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress, mr, re ) )
	{
	  return true;
	}		
	return false;
}
/////////////////
bool ActionReadWriteData::decodeCuttingData(PUCHAR address,short& sno)
{
	boost::regex re("CMAC(([0-9]?){5})");  
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)address, mr, re ) )
	{
		sno = atoi(mr.str(1).c_str());
		return true;
	}
	return false;
}

bool ActionReadWriteData::decodeCuttingDataGroup16_18_i(PUCHAR address, int& index, int& bit)
{
	std::string address_up = (PSZ)address;
	std::transform(address_up.begin(), address_up.end(), address_up.begin(), ::toupper );
	if (address_up == "FEED")		{index = offsetof(IODBPSCD ,feed) / sizeof(short);bit = 0; return true; }
	if (address_up == "POWER")		{ index = offsetof(IODBPSCD ,power) / sizeof(short);bit = 1; return true; }
	if (address_up == "FREQ")		{ index = offsetof(IODBPSCD ,freq) / sizeof(short);bit = 2; return true; }
	if (address_up == "DUTY")		{ index = offsetof(IODBPSCD ,duty) / sizeof(short);bit = 3; return true; }
	if (address_up == "G_PRESS")	{ index = offsetof(IODBPSCD ,g_press) / sizeof(short);bit = 4; return true; }
	if (address_up == "G_KIND")	    { index = offsetof(IODBPSCD ,g_kind) / sizeof(short);bit = 5; return true; }
	if (address_up == "G_READY_T")	{ index = offsetof(IODBPSCD ,g_ready_t) / sizeof(short);bit = 6; return true; }
	if (address_up == "DISPLACE")	{ index = offsetof(IODBPSCD ,displace) / sizeof(short);bit = 7;return true; }
	if (address_up == "SUPPLE")		{ index = offsetof(IODBPSCD ,supple) / sizeof(short);bit = 8; return true; }
	if (address_up == "EDGE_SLT")	{ index = offsetof(IODBPSCD ,edge_slt) / sizeof(short);bit = 9; return true; }
	if (address_up == "APPR_SLT")	{ index = offsetof(IODBPSCD ,appr_slt) / sizeof(short);bit = 10; return true; }
	if (address_up == "PWR_CTRL")	{ index = offsetof(IODBPSCD ,pwr_ctrl) / sizeof(short);bit = 11; return true; }
	return false;
}

bool ActionReadWriteData::decodeCuttingDataGroup30_31_i(PUCHAR address, int& index, int& bit)
{
	std::string address_up = (PSZ)address;
	std::transform(address_up.begin(), address_up.end(), address_up.begin(), ::toupper );
	if (address_up == "FEED")		{ index = offsetof(IODBPSCD ,feed) / sizeof(short); bit = 0; return true; }
	if (address_up == "POWER")		{ index = offsetof(IODBPSCD ,power) / sizeof(short); bit = 1; return true; }
	if (address_up == "FREQ")		{ index = offsetof(IODBPSCD ,freq) / sizeof(short); bit = 2; return true; }
	if (address_up == "DUTY")		{ index = offsetof(IODBPSCD ,duty) / sizeof(short); bit = 3; return true; }
	if (address_up == "G_PRESS")	{ index = offsetof(IODBPSCD ,g_press) / sizeof(short); bit = 4; return true; }
	if (address_up == "G_KIND")	    { index = offsetof(IODBPSCD ,g_kind) / sizeof(short); bit = 5; return true; }
	if (address_up == "G_READY_T")	{ index = offsetof(IODBPSCD ,g_ready_t) / sizeof(short); bit = 6; return true; }
	if (address_up == "DISPLACE")	{ index = offsetof(IODBPSCD ,displace) / sizeof(short); bit = 7; return true; }
	if (address_up == "SUPPLE")		{ index = offsetof(IODBPSCD ,supple) / sizeof(short); bit = 8; return true; }
	if (address_up == "EDGE_SLT")	{ index = offsetof(IODBPSCD ,edge_slt) / sizeof(short); bit = 9; return true;}
	if (address_up == "APPR_SLT")	{ index = offsetof(IODBPSCD ,appr_slt) / sizeof(short); bit = 10; return true;}
	if (address_up == "PWR_CTRL")	{ index = offsetof(IODBPSCD ,pwr_ctrl) / sizeof(short); bit = 11; return true;}
	if (address_up == "DISPLACE2")	{ index = offsetof(IODBPSCD ,displace2) / sizeof(short); bit = 12; return true;}
	if (address_up == "GAP_AXIS")	{ index = offsetof(IODBPSCD ,gap_axis) / sizeof(short); bit = 13; return true;}
	return false;
}
/////////////////
bool ActionReadWriteData::decodeSettingScreenItem(PUCHAR address,short& sno)
{
	boost::regex re("SAPC(([0-9]?){5})");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)address, mr, re ) )
	{
		sno = atoi(mr.str(1).c_str());
		return true;
	}
	return false;
}
bool ActionReadWriteData::decodeDataGroupPowerControl(PUCHAR address, int& index, int& bit)
{
	std::string address_up = (PSZ)address;
	std::transform(address_up.begin(), address_up.end(), address_up.begin(), ::toupper );
	if (address_up == "POWER_MIN")	{ index = offsetof(IODBPWRCTL,power_min) / sizeof(short); bit = 0;return true; }
	if (address_up == "PWR_SP_ZR")	{ index = offsetof(IODBPWRCTL,pwr_sp_zr) / sizeof(short); bit = 1; return true; }
	if (address_up == "FREQ_MIN")	{ index = offsetof(IODBPWRCTL,freq_min) / sizeof(short); bit = 2;return true; }
	if (address_up == "FREQ_SP_ZR")	{ index = offsetof(IODBPWRCTL,freq_sp_zr) / sizeof(short);bit = 3; return true; }
	if (address_up == "DUTY_MIN")	{ index = offsetof(IODBPWRCTL,duty_min) / sizeof(short);bit = 4; return true; }
	if (address_up == "DUTY_SP_ZR")	{ index = offsetof(IODBPWRCTL,duty_sp_zr) / sizeof(short);bit = 5; return true; }
	if (address_up == "FEED_R")		{ index = offsetof(IODBPWRCTL,feed_r) / sizeof(short); bit = 6;return true; }
	return false;
}

/////////////////
bool ActionReadWriteData::decodePiercingData(PUCHAR address,short& sno)
{
	boost::regex re("PMAC(([0-9]?){5})");  
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)address, mr, re ) )
	{
		sno = atoi(mr.str(1).c_str());
		return true;
	}
	return false;
}

bool ActionReadWriteData::decodePiercingData16_18_i(PUCHAR address, int& index, int& bit)
{
	std::string address_up = (PSZ)address;
	std::transform(address_up.begin(), address_up.end(), address_up.begin(), ::toupper );
	if (address_up == "POWER")		{ index = offsetof(IODBPIRC,power) / sizeof(short);bit = 0; return true; }
	if (address_up == "FREQ")		{ index = offsetof(IODBPIRC,freq) / sizeof(short);bit = 1; return true; }
	if (address_up == "DUTY")		{ index = offsetof(IODBPIRC,duty) / sizeof(short);bit = 2; return true; }
	if (address_up == "I_FREQ")		{ index = offsetof(IODBPIRC,i_freq) / sizeof(short); bit = 3; return true; }
	if (address_up == "I_DUTY")		{ index = offsetof(IODBPIRC,i_duty) / sizeof(short); bit = 4; return true; }
	if (address_up == "STEP_T")		{ index = offsetof(IODBPIRC,step_t) / sizeof(short); bit = 5; return true; }
	if (address_up == "STEP_SUM")	{ index = offsetof(IODBPIRC,step_sum) / sizeof(short);bit = 6;  return true; }
	if (address_up == "PIER_T")		{ index = offsetof(IODBPIRC,pier_t) / sizeof(short); bit = 7; return true; }
	if (address_up == "G_PRESS")	{ index = offsetof(IODBPIRC,g_press) / sizeof(short);bit = 8;  return true; }
	if (address_up == "G_KIND")	    { index = offsetof(IODBPIRC,g_kind) / sizeof(short);bit = 9;  return true;}
	if (address_up == "G_TIME")		{ index = offsetof(IODBPIRC,g_time) / sizeof(short);bit = 10;  return true;}
	if (address_up == "DEF_POS")	{ index = offsetof(IODBPIRC,def_pos) / sizeof(short);bit = 11;  return true;}
	return false;
}
bool ActionReadWriteData::decodePiercingData30_31_i(PUCHAR address, int& index, int& bit)
{
	std::string address_up = (PSZ)address;
	std::transform(address_up.begin(), address_up.end(), address_up.begin(), ::toupper );
	if (address_up == "POWER")		{ index = offsetof(IODBPIRC,power) / sizeof(short);bit = 0; return true;}
	if (address_up == "FREQ")		{ index = offsetof(IODBPIRC,freq) / sizeof(short);bit = 1; return true;}
	if (address_up == "DUTY")		{index = offsetof(IODBPIRC,duty) / sizeof(short);bit = 2; return true; }
	if (address_up == "I_FREQ")		{ index = offsetof(IODBPIRC,i_freq) / sizeof(short);bit = 3; return true; }
	if (address_up == "I_DUTY")		{ index = offsetof(IODBPIRC,i_duty) / sizeof(short);bit = 4; return true; }
	if (address_up == "STEP_T")		{ index = offsetof(IODBPIRC,step_t) / sizeof(short);bit = 5; return true; }
	if (address_up == "STEP_SUM")	{ index = offsetof(IODBPIRC,step_sum) / sizeof(short);bit = 6; return true; }
	if (address_up == "PIER_T")		{ index = offsetof(IODBPIRC,pier_t) / sizeof(short);bit = 7; return true; }
	if (address_up == "G_PRESS")	{ index = offsetof(IODBPIRC,g_press) / sizeof(short);bit = 8; return true; }
	if (address_up == "G_KIND")	    { index = offsetof(IODBPIRC,g_kind) / sizeof(short);bit = 9; return true;}
	if (address_up == "G_TIME")		{ index = offsetof(IODBPIRC,g_time) / sizeof(short);bit = 10; return true;}
	if (address_up == "DEF_POS")	{ index = offsetof(IODBPIRC,def_pos) / sizeof(short);bit =11; return true;}
	if (address_up == "DEF_POS2")	{ index = offsetof(IODBPIRC,def_pos2) / sizeof(short);bit =12; return true;}
	if (address_up == "GAP_AXIS")	{ index = offsetof(IODBPIRC,gap_axis) / sizeof(short);bit =13; return true;}
	return false;
}
short ActionReadWriteData::returnMaxDataSizeOfBloc(DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest)
{
	short number, dataSize, maxNumber=0;
	for (int i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
		{
			switch (m_readWriteRequest->sObject[i].usType)
			{			
			case DEVIO_DATA_ARRAY:
			{
				switch (m_readWriteRequest->sObject[i].sValue.sBuffer.usObjectType)
				{
				case DEVIO_DATA_BYTE:
				case DEVIO_DATA_UCHAR:
				case DEVIO_DATA_CHAR:
					dataSize = sizeof(BYTE);					
					break;
				case DEVIO_DATA_USHORT:
				case DEVIO_DATA_SHORT:
					dataSize = sizeof(SHORT);
					break;
				case DEVIO_DATA_UINT:
				case DEVIO_DATA_INT:
				case DEVIO_DATA_ULONG:
				case DEVIO_DATA_LONG:
					dataSize = sizeof(LONG);
					break;
				case DEVIO_DATA_FLOAT:
					dataSize = sizeof(FLOAT);
					break;
				case DEVIO_DATA_DOUBLE:
					dataSize = sizeof(DOUBLE);
					break;
				}
				
				number=m_readWriteRequest->sObject[i].sValue.sBuffer.usLengthMax/dataSize; 
				break;
			}
			case DEVIO_DATA_STRING:
			{
					switch (m_readWriteRequest->sObject[i].sValue.sBuffer.usObjectType)
					{
					case DEVIO_DATA_BYTE:
					case DEVIO_DATA_UCHAR:
					case DEVIO_DATA_CHAR:
						dataSize = sizeof(CHAR);
						break;
					}
					number=m_readWriteRequest->sObject[i].sValue.sBuffer.usLengthMax/dataSize; 
					break;
			};
			default :
				{
					number=1;
					break;
				}
			}
			if(maxNumber<number)
			{
				maxNumber= number;
			}			
		}
	return maxNumber;
}

short ActionReadWriteData::returnDataSizeOfEachBlocMember(s_SrvDevioObject dataType)
{
	short number, dataSize;		
	switch (dataType.usType)
	{			
	case DEVIO_DATA_ARRAY:
	{
		switch (dataType.sValue.sBuffer.usObjectType)
		{
		case DEVIO_DATA_BYTE:
		case DEVIO_DATA_UCHAR:
		case DEVIO_DATA_CHAR:
			dataSize = sizeof(BYTE);					
			break;
		case DEVIO_DATA_USHORT:
		case DEVIO_DATA_SHORT:
			dataSize = sizeof(SHORT);
			break;
		case DEVIO_DATA_UINT:
		case DEVIO_DATA_INT:
		case DEVIO_DATA_ULONG:
		case DEVIO_DATA_LONG:
			dataSize = sizeof(LONG);
			break;
		case DEVIO_DATA_FLOAT:
			dataSize = sizeof(FLOAT);
			break;
		case DEVIO_DATA_DOUBLE:
			dataSize = sizeof(DOUBLE);
			break;
		}				
		number=dataType.sValue.sBuffer.usLengthMax/dataSize; 
		break;
	}
	case DEVIO_DATA_STRING:
	{
			switch (dataType.sValue.sBuffer.usObjectType)
			{
			case DEVIO_DATA_BYTE:
			case DEVIO_DATA_UCHAR:
			case DEVIO_DATA_CHAR:
				dataSize = sizeof(CHAR);
				break;
			}
			number=dataType.sValue.sBuffer.usLengthMax/dataSize; 
			break;
		};
	default :
		{
			number=1;
			break;
		}
	}	
	return number;
}
} }


