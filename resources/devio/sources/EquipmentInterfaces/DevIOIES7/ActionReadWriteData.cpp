//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4251 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "Interface.h"
#include "ActionReadWriteData.h"
#include "Equipment.h"
namespace DevIO { namespace S7IE {

ActionReadWriteData::ActionReadWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: Action( equipment )
	, m_readWriteRequest( readWriteRequest )
{
	id = m_equipment.id.equipmentAddress + "/" + m_equipment.id.equipmentCallAddress + "/" + (PSTR)m_readWriteRequest->aucBlocAddress;
}

void ActionReadWriteData::clean()
{
	Action::clean();
	setAllDataState( m_equipment.disconnectionWaiting() ? DEVIO_NO_BD_REFRESH : DEVIO_MAX_ECHANGES );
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

void ActionReadWriteData::setDataState(USHORT usDataIndex,USHORT usState)
{
	DevIOTime now = DevIOTime::now();
	m_readWriteRequest->sObject[usDataIndex].usState = usState;
	m_readWriteRequest->sObject[usDataIndex].sTime = now;
}

bool ActionReadWriteData::setup()
{
	return true;
}

bool  ActionReadWriteData::decodeDataBool(DEVIO_SRV_OBJECT& object)
{
	boost::regex re("\\.([0-9]+)");
	boost::cmatch mr;
	if (!boost::regex_search( (PSZ)object.aucAddress, mr, re ))
		return false;

	return true;
}
bool ActionReadWriteData::decodeAddressDataBlockBool(DEVIO_SRV_OBJECT& object, int& DBNumber,int& DataType,int& Area,int& Offset,int& Bit,int& Long)
{
	boost::regex re("DB([0-9]+)\\.DBX?([0-9]+)\\.([0-7])");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress, mr, re ) )
	{
		DBNumber = atoi( mr.str(1).c_str() );
		Offset   = atoi( mr.str(2).c_str() );
		Bit      = atoi( mr.str(3).c_str() );
		Long     = sizeof(BYTE);
		DataType = S7WLBit;
		Area     = S7AreaDB;
		return true;
	}
	return false;
}
bool ActionReadWriteData::decodeAddressAEMBool(DEVIO_SRV_OBJECT& object,int& DataType,int& Area,int& Offset,int& Bit,int& Long)
{
	boost::regex re("([AEM])([0-9]+)\\.([0-7])");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress, mr, re ) )
	{
		if(!S7Area(mr.str(1),Area)){return false;}
		Offset  = atoi( mr.str(2).c_str() );
		Bit     = atoi( mr.str(3).c_str() );
		Long    = sizeof(BYTE);
		DataType= S7WLBit;
		return true;
	}
	return false;
}
bool ActionReadWriteData::decodeAddressDataBlock(DEVIO_SRV_OBJECT& object, int& DBNumber,int& DataType,int& Area,int& Offset,std::string& Type,int& Long,bool& isarray,int& ArrayLong)
{
	boost::regex re("DB([0-9]+)\\.DB([BWD])([0-9]+)(\\:([A-Z5]+))*(\\[([1-9][0-9]*)\\])*");
	boost::regex reg("DB([0-9]+)\\.DB([BWD])([0-9]+)\\:(\\[([1-9][0-9]*)\\])+");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress, mr, re ) )
	{
		DBNumber  = atoi( mr.str(1).c_str() );
		Offset    = atoi( mr.str(3).c_str() );
		Type      = mr.str(5).c_str();
		Area      = S7AreaDB;
		if(!S7DataType(mr.str(2),DataType)){return false;}
		ArrayLong=atoi(mr.str(7).c_str());
		if(Type == "STRING")
		{
			if(ArrayLong == 0)
				Long = 256;
			else
				Long = ArrayLong + 2;
		}
		else if(Type == "DT")
				Long = 8;
		else if(ArrayLong == 0)
		{
			if		(mr.str(2) == "D")	{ Long	= sizeof(ULONG);}
			else if (mr.str(2) == "W")	{ Long	= sizeof(USHORT);}
			else if (mr.str(2) == "B")	{ Long	= sizeof(BYTE);}
		}
		else
		{
			Long = WordSize(ArrayLong, DataType);
			isarray=true;
		}
		return true;
	}
	else if(boost::regex_match( (PSZ)object.aucAddress, mr, reg ) )
	{
		DBNumber  = atoi( mr.str(1).c_str() );
		Offset    = atoi( mr.str(3).c_str() );
		Area      = S7AreaDB;
		if(!S7DataType(mr.str(2),DataType)){return false;}
		ArrayLong=atoi(mr.str(5).c_str());
		if(ArrayLong==0)
		{
			if		(mr.str(2) == "D")	{ Long	= sizeof(ULONG);}
			else if (mr.str(2) == "W")	{ Long	= sizeof(USHORT);}
			else if (mr.str(2) == "B")	{ Long	= sizeof(BYTE);}
		}
		else
		{
			Long = WordSize(ArrayLong, DataType);
			isarray = true;
		}

		return true;
	}
	return false;
}
bool ActionReadWriteData::decodeAddressAEM(DEVIO_SRV_OBJECT& object,int& DataType,int& Area,int& Offset,std::string& Type,int& Long,bool& isarray,int& ArrayLong)
{
	boost::regex re("([AEM])([BWD])([0-9]+)(\\:([A-Z5]+))*(\\[([1-9][0-9]*)\\])*");
	boost::regex reg("([AEM])([BWD])([0-9]+)\\:(\\[([1-9][0-9]*)\\])+");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress, mr, re ) )
	{
		if(!S7Area(mr.str(1),Area))			{return false;}
		if(!S7DataType(mr.str(2),DataType))	{return false;}
		Offset = atoi( mr.str(3).c_str() );
		Type   = mr.str(4).c_str();
		int ArrayLong=atoi(mr.str(6).c_str());
		if(Type == "STRING")
		{
			if(ArrayLong == 0)
				Long = 256;
			else
				Long = ArrayLong + 2;
		}
		else if(Type == "DT")
				Long = 8;
		else if(ArrayLong==0)
		{
			if		(mr.str(2) == "D")	{ Long	= sizeof(ULONG);}
			else if (mr.str(2) == "W")	{ Long	= sizeof(USHORT);}
			else if (mr.str(2) == "B")	{ Long	= sizeof(BYTE);}
		}
		else
		{
			Long = WordSize(ArrayLong, DataType);
			isarray=true;
		}
		return true;
	}
	else if(boost::regex_match( (PSZ)object.aucAddress, mr, reg ) )
	{
	
		if(!S7Area(mr.str(1),Area))			{return false;}
		if(!S7DataType(mr.str(2),DataType))	{return false;}
		Offset =atoi( mr.str(3).c_str() );
		int ArrayLong=atoi(mr.str(5).c_str());
		if(ArrayLong==0)
		{
			if		(mr.str(2) == "D")	{ Long	= sizeof(ULONG);}
			else if (mr.str(2) == "W")	{ Long	= sizeof(USHORT);}
			else if (mr.str(2) == "B")	{ Long	= sizeof(BYTE);}
		}
		else
		{
			Long = WordSize(ArrayLong, DataType);
			isarray = true;
		}
		return true;
	}
	return false;
}
bool ActionReadWriteData::decodeAddressTimer(DEVIO_SRV_OBJECT& object,int& DataType, int& Area,int& offset,int& Long)
{
	boost::regex re("T([0-9]+)");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress, mr, re ) )
	{
		Area    = S7AreaTM;
		DataType= S7WLTimer;
		offset  = atoi( mr.str(1).c_str() );
		Long = sizeof(USHORT);
		return true;
	}
	return false;
}
bool ActionReadWriteData::decodeAddressCounter(DEVIO_SRV_OBJECT& object,int& DataType,int& Area, int& offset,int& Long)
{
	boost::regex re("Z([0-9]+)");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)object.aucAddress, mr, re ) )
	{	
		Area    = S7AreaCT;
		DataType= S7WLCounter;
		offset  = atoi( mr.str(1).c_str() );
		Long = sizeof(USHORT);
		return true;
	}
	return false;
}
int ActionReadWriteData::WordSize(int Amount, int WordLength)
{
	switch (WordLength)
	{
		case S7WLBit:		return Amount * 1;
		case S7WLByte:		return Amount * 1;
		case S7WLWord:		return Amount * 2;
		case S7WLDWord:		return Amount * 4;
		case S7WLReal:		return Amount * 4;
		case S7WLCounter:	return Amount * 2;
		case S7WLTimer:		return Amount * 2;
		default:			return -1;
	}
}
bool ActionReadWriteData::S7DataType(const std::string& type, int& dataType)
{
	if		(type == "D")	{ dataType	= S7WLDWord; return true; }
	else if (type == "W")	{ dataType	= S7WLWord ; return true; }
	else if (type == "B")	{ dataType	= S7WLByte ; return true; }
	else if (type == "X")	{ dataType	= S7WLBit  ; return true; }

	return false;
}
bool ActionReadWriteData::S7Area(const std::string& area, int& s7Area)
{
	if		(area == "A")	{ s7Area = S7AreaPA; return true; }
	else if (area == "E")	{ s7Area = S7AreaPE; return true; }
	else if (area == "M")	{ s7Area = S7AreaMK; return true; }
	else if (area == "T")	{ s7Area = S7AreaTM; return true; }
	else if (area == "Z")	{ s7Area = S7AreaCT; return true; }
	
	return false;
}

bool ActionReadWriteData::getAddressByteNumber(USHORT& usByteNumber, USHORT& usBitNumber,DEVIO_SRV_OBJECT & sObject)
{
	std::string dataAddress((PSZ)sObject.aucAddress);
	std::string address = dataAddress;
	std::size_t foundStart = address.find(DEVIO_START_STANDARD_ADDRESS);
	if (foundStart != std::string::npos)
		address.erase(0, foundStart + 1);
	else
		return false;
			
	std::size_t foundBreak = address.find(DEVIO_BREAK_STANDARD_ADDRESS);
	if (foundBreak != std::string::npos)
	{
		usByteNumber += atoi(address.substr(0, foundBreak).c_str());
		address.erase(0, foundBreak + 1);
		std::size_t foundStop = address.find(DEVIO_STOP_STANDARD_ADDRESS);
		if (foundStop != std::string::npos)
			usBitNumber = atoi(address.substr(0, foundStop).c_str());
		else
			return false;	
	}
	else
	{
		std::size_t foundStop = address.find(DEVIO_STOP_STANDARD_ADDRESS);
		if (foundStop != std::string::npos)
			usByteNumber += atoi(address.substr(0, foundStop).c_str());
		else
			return false;		
	}

	return true;
}
} }
