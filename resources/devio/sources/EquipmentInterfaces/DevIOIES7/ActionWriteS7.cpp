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
#include "stdafx.h"
#include "ActionWriteS7.h"
#include "Interface.h"
#include "EventCompletion.h"

namespace DevIO { namespace S7IE {

ActionWriteS7::ActionWriteS7(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, S7Object client, int DBNum,
	int WLen, int Area, int Start, const std::string& Type, int Amount, int Bit, int currentData, bool isarray, int arrayLong, bool blocDecoding)
	: Action( equipment )
	, m_status( DEVIO_OK )
	, m_equipment(equipment)
	, m_readWriteRequest(readWriteRequest)
	, m_client(client)
	, m_DBNum(DBNum)
	, m_Start(Start)
	, m_WLen(WLen)
	, m_Area(Area)
	, m_Amount(Amount)
	, m_Type(Type)
	, m_Bit(Bit)
	, m_currentData(currentData)
	, m_isarray(isarray)
	, m_arrayLong(arrayLong)
	, m_blocDecoding(blocDecoding)
	, m_error(false)
{
	id = m_equipment.id.equipmentAddress + "/" + m_equipment.id.equipmentCallAddress + "/" + (PSTR)m_readWriteRequest->aucBlocAddress;
}

ActionWriteS7::~ActionWriteS7()
{
	m_equipment.stopUsingS7Client(m_client, m_error);
}

std::string ActionWriteS7::traceName() const
{
	return std::string( "writing S7 object");
}

Action::Result ActionWriteS7::start()
{
	if ( m_status != DEVIO_OK )
		return Failed;

	m_equipment.startUsingS7Client(m_client);

	DevIOTime now = DevIOTime::now();

	//Initialize Buffer of byte.
	m_buffer.reset(new byte[m_Amount]);
	memset(m_buffer.get(), 0, m_Amount);

	if(!m_blocDecoding)
		return writeOneData(m_client);
	else
		return writeBlocData(m_client);

	return Failed;
}
Action::Result ActionWriteS7::writeBlocData(S7Object Client)
{
	int WriteDataError = 0;
	std::ostringstream msg;
	msg << (boost::format("Cli_AsWrite : Area= %1%, Start= %2%, Size= %3%") %AreaIntToString(m_Area).c_str() 
				%IntToString(m_Start).c_str() 
				%IntToString(m_Amount).c_str() 
				).str();

	if (m_Area == S7AreaDB)
			msg << ", Data block number =" << IntToString(m_DBNum);

	DEVIO_SRV_OBJECT sObject =  m_readWriteRequest->sObject[m_currentData];
	if(sObject.usType == DEVIO_DATA_STRING) // Écriture des données de type string
	{
		if(!convertStringToWrite(sObject, m_WLen, m_Type, m_buffer.get(), m_Start, m_Bit, m_Amount, m_isarray, m_arrayLong))
		{
			m_status= DEVIO_BAD_CONFIG;
			return Failed;
		}
	}
	else if(sObject.usType == DEVIO_DATA_ARRAY) // Écriture des données de type Array
	{
		if(!convertArrayToWrite(sObject, m_buffer.get(), m_arrayLong))
		{
			m_status= DEVIO_BAD_CONFIG;
			return Failed;
		}
	}
	else if(!convertValueToWrite(sObject, m_buffer.get(), m_Bit))// Écriture des données de type numériques
	{
		m_status= DEVIO_BAD_CONFIG;
		return Failed;
	}

	if (Interface::global().dumpData())
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n data to write\n\r%s" )
				% DevIO::kit::dump(std::string((char*)m_buffer.get(), m_Amount) , "   ");

	if (m_Area == S7AreaDB) // Écrit une partie d'une DB dans un automate.
		WriteDataError = Cli_AsDBWrite(Client, m_DBNum, m_Start, m_Amount, m_buffer.get());
	else if(m_Area == S7AreaPA) // Écrit une partie de la zone IPU dans un automate.
		WriteDataError = Cli_AsABWrite(Client ,m_Start, m_Amount, m_buffer.get());
	else if(m_Area == S7AreaMK) // Ecrit une partie de la zone Merkers dans un automate.
		WriteDataError = Cli_AsMBWrite(Client, m_Start, m_Amount, m_buffer.get());
	else if(m_Area == S7AreaPE) // Ecrit une partie de la zone IPI dans un automate.
		WriteDataError = Cli_AsEBWrite(Client, m_Start, m_Amount, m_buffer.get());
	else if(m_Area == S7AreaTM) // Ecrire des minuteries dans un automate.
		WriteDataError = Cli_AsTMWrite(Client, m_Start, m_Amount, m_buffer.get());
	else if(m_Area == S7AreaCT) // Écrivez des compteurs dans un automate.
		WriteDataError = Cli_AsCTWrite(Client, m_Start, m_Amount, m_buffer.get());
	else
	{
		m_status = DEVIO_BAD_CONFIG;
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Area not Found");
		return Failed;
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n %s")% msg.str();
	if(WriteDataError == 0)	
		return StillActive;
	else
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n %s") % CliErrorText(WriteDataError);

	return Failed;
}
Action::Result ActionWriteS7::writeOneData(S7Object Client)
{
	int WriteDataError = 0;
	std::ostringstream msg;
	msg << (boost::format("Cli_AsWriteArea : Area= %1%, Offset= %2%, Size= %3%, Word Length = %4% ") %AreaIntToString(m_Area).c_str() 
						%IntToString(m_Start).c_str() 
						%IntToString(m_Amount).c_str() 
						%WLIntToString(m_WLen).c_str()
						).str();

	if(m_Area == S7AreaDB )
		msg << ", Data block number =" << IntToString(m_DBNum);

	DEVIO_SRV_OBJECT sObject =  m_readWriteRequest->sObject[m_currentData];
	// Ecriture du Buffer (Adressage SIMATIC)
	if(!convertSIMATICValueToWrite(sObject, m_WLen, m_Type, m_buffer.get(), m_Start, m_Bit, m_Amount, m_isarray, m_arrayLong))
	{
		m_status= DEVIO_BAD_CONFIG;
		return Failed;
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n data to write\n\r%s" )
			% DevIO::kit::dump(std::string((char*)m_buffer.get(), m_Amount) , "   ");

	// Ecrit une zone de données dans un automate.
	if (m_Area == S7AreaPA || m_Area == S7AreaMK||
		m_Area == S7AreaDB || m_Area == S7AreaPE)
	{
		WriteDataError = Cli_AsWriteArea(Client, m_Area, m_DBNum, m_Start, m_Amount, S7WLByte, m_buffer.get());
	}
	else if (m_Area == S7AreaCT)
		WriteDataError = Cli_AsWriteArea(Client, m_Area, 0, m_Start, m_Amount, S7WLCounter, m_buffer.get());
	else if (m_Area == S7AreaTM)
		WriteDataError = Cli_AsWriteArea(Client, m_Area, 0, m_Start, m_Amount, S7WLTimer, m_buffer.get());
	else
	{
		m_status = DEVIO_BAD_CONFIG;
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Area not Found");
		return Failed;
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n %s")% msg.str();
	if(WriteDataError == 0)	
		return StillActive;
	else
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n %s") % CliErrorText(WriteDataError);

	return Failed;
}
Action::Result ActionWriteS7::processEvent(const EventCompletion & evnt)
{
	if (evnt.m_opResult != 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(<%s>): Completion error %s") % id % CliErrorText(evnt.m_opResult);
		m_equipment.jettisonClient(m_client);
		m_error = true;
		m_status = DEVIO_MAX_ECHANGES;
		return Failed;
	}

	DevIOTime now = DevIOTime::now();

	m_readWriteRequest->sObject[m_currentData].usState = DEVIO_OK;
	m_readWriteRequest->sObject[m_currentData].sTime = now;

	return Completed;
}
//S7 Bool
void ActionWriteS7::WriteS7Bool(byte Buffer[], int Offset, int Bit, bool Value)
{
	byte Mask[] = { 0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80 };
	if (Bit < 0) Bit = 0;
	if (Bit > 7) Bit = 7;

	if (Value)
		Buffer[Offset] = (byte)(Buffer[Offset] | Mask[Bit]);
	else
		Buffer[Offset] = (byte)(Buffer[Offset] & ~Mask[Bit]);
}
// S7 Byte
void ActionWriteS7::WriteS7Byte(byte Buffer[], int Offset, byte Value)
{
	Buffer[Offset] = Value;
} 
// S7 Array of Byte
void ActionWriteS7::WriteS7ArrayOfByte(byte Buffer[], int Offset,std::vector<byte> Value,size_t arrayLong)
{
	if(Value.size() != arrayLong)
	{ 
		std::string msg = (boost::format("Array Of BYTE Size Error : (%1%) <> %2%")%IntToString(Value.size()).c_str() %IntToString(arrayLong).c_str()).str();
		throw S7Exception(msg);
	}
	for(size_t i =0;i<Value.size();i++)
	{
		WriteS7Byte(Buffer,Offset,Value[i]);
		Offset=Offset+1;
	}
}
// unsigned 16 bit integer
void ActionWriteS7::WriteS7UInt(byte Buffer[], int Offset, uint16_t Value)
{
	Buffer[Offset +1] = (byte)((Value & 0xFF));
	Buffer[Offset   ] = (byte)((Value >> 8) & 0xFF);
}
void ActionWriteS7::WriteS7Word(byte Buffer[], int Offset, uint16_t Value)
{
		WriteS7UInt(Buffer, Offset, Value);
}
// S7 Array of unsigned 16 bit integer
void ActionWriteS7::WriteS7ArrayOfWord(byte Buffer[], int Offset,std::vector<USHORT> Value,size_t arrayLong)
{
	if(Value.size() != arrayLong)
	{ 
		std::string msg = (boost::format("Array Of WORD Size Error : (%1%) <> %2%")%IntToString(Value.size()).c_str() %IntToString(arrayLong).c_str()).str();
		throw S7Exception(msg);
	}
	for(size_t i =0;i<Value.size();i++)
	{
		WriteS7Word(Buffer,Offset,Value[i]);
		Offset=Offset+2;
	}
}
// unsigned 32 bit integer
void ActionWriteS7::WriteS7UDInt(byte Buffer[], int Offset, unsigned int Value)
{
	Buffer[Offset + 3] = (byte)(Value & 0xFF);
	Buffer[Offset + 2] = (byte)((Value >> 8) & 0xFF);
	Buffer[Offset + 1] = (byte)((Value >> 16) & 0xFF);
	Buffer[Offset ]	   = (byte)((Value >> 24) & 0xFF);
}
void ActionWriteS7::WriteS7DWord(byte Buffer[], int Offset, unsigned int Value)
{
	WriteS7UDInt(Buffer, Offset, Value);
}
// S7 Array of unsigned 32 bit integer
void ActionWriteS7::WriteS7ArrayOfDWord(byte Buffer[], int Offset,std::vector<UINT> Value,size_t arrayLong)
{
	if(Value.size() != arrayLong)
	{ 
		std::string msg = (boost::format("Array Of DWORD Size Error : (%1%) <> %2%")%IntToString(Value.size()).c_str() %IntToString(arrayLong).c_str()).str();
		throw S7Exception(msg);
	}
	for(size_t i =0;i<Value.size();i++)
	{
		WriteS7DWord(Buffer,Offset,Value[i]);
		Offset=Offset+4;
	}
}
//32 bit floating point number (S7 Real)
void ActionWriteS7::WriteS7Real(byte Buffer[], int Offset,double Value)
{
	union {
			float f;
			byte FloatArray[4];
		} u;

	u.f=(float)Value;
	Buffer[Offset  ] =u.FloatArray[3];
	Buffer[Offset+1] =u.FloatArray[2];
	Buffer[Offset+2] =u.FloatArray[1];
	Buffer[Offset+3] =u.FloatArray[0];
}
//S7 Array of Real
void ActionWriteS7::WriteS7ArrayReal(byte Buffer[], int Offset,std::vector<double> Value,size_t arrayLong)
{
	if(Value.size() != arrayLong)
	{ 
		std::string msg = (boost::format("Array Of REAL Size Error : (%1%) <> %2%")%IntToString(Value.size()).c_str() %IntToString(arrayLong).c_str()).str();
		throw S7Exception(msg);
	}
	for(size_t i =0;i<Value.size();i++)
	{
		WriteS7Real(Buffer,Offset,Value[i]);
		Offset=Offset+4;
	}
}
//signed 16 bit integer | signed 16 bit Array
void ActionWriteS7::WriteS7Int(byte Buffer[], int Offset, int16_t Value)
{
	Buffer[Offset +1 ] = (byte)((Value & 0xFF));
	Buffer[Offset    ] = (byte)((Value >> 8 ) & 0xFF);
}
void ActionWriteS7::WriteS7IntArray(byte Buffer[], int Offset,std::vector<short> Value,size_t arrayLong)
{
	if(Value.size() != arrayLong)
	{ 
		std::string msg = (boost::format("Array Of INT Size Error : (%1%) <> %2%")%IntToString(Value.size()).c_str() %IntToString(arrayLong).c_str()).str();
		throw S7Exception(msg);
	}
	for(size_t i =0;i<Value.size();i++)
	{
		WriteS7Int(Buffer, Offset, Value[i]);
		Offset=Offset+2;
	}
}
//signed 32 bit integer
void ActionWriteS7::WriteS7DInt(byte Buffer[], int Offset, int32_t Value)
{
	Buffer[Offset + 3] = (byte)((Value & 0xFF));
	Buffer[Offset + 2] = (byte)((Value >> 8 ) & 0xFF);
	Buffer[Offset + 1] = (byte)((Value >> 16) & 0xFF);
	Buffer[Offset ]    = (byte)((Value >> 24) & 0xFF);
}
//S7 Array of integer
 void ActionWriteS7::WriteS7ArayOfDInt(byte Buffer[], int Offset, std::vector<int> Value,size_t arrayLong)
{
	if(Value.size() != arrayLong)
	{ 
		std::string msg = (boost::format("Array Of DINT Size Error : (%1%) <> %2%")%IntToString(Value.size()).c_str() %IntToString(arrayLong).c_str()).str();
		throw S7Exception(msg);
	}
	for(size_t i =0;i<Value.size();i++)
	{
		WriteS7DInt(Buffer,Offset,Value[i]);
		Offset=Offset+4;
	}
}
//S7 Strings
void ActionWriteS7::WriteS7String(byte Buffer[], int Offset, std::string Value, int MaxLen)
{
	size_t size   = MaxLen - 2;
	size_t sizeLen= MaxLen;
	size_t length = Value.length();
	if(length > size)
	{ 
		std::string msg = (boost::format("String Size Error : Exceeds the maximum length : (%1%) > %2%") % IntToString(length).c_str() % IntToString(size).c_str()).str();
		throw S7Exception(msg);
	}
	Buffer[Offset] = (byte)sizeLen;
	Buffer[Offset + 1] = (byte)size;

	byte ascii = 0;
	std::stringstream convert;
	for(size_t i=0;i<length;i++)
	{
		ascii = (byte)Value.at(i);
		convert << ascii;
	}
	convert.str().copy(reinterpret_cast<char *>(Buffer + 2), size);
}
//S7 byte CHARS/array of chars
void ActionWriteS7::WriteS7ByteChar(byte Buffer[],int Offset,std::string Value,int MaxLen)
{
	size_t length = Value.length();
	if(length > (size_t)MaxLen)
	{ 
		std::string msg = (boost::format("Size Error : Exceeds the maximum length : (%1%) > %2%")%IntToString(length).c_str() %IntToString(MaxLen).c_str()).str();
		throw S7Exception(msg);
	}
	byte ascii = 0;
	std::stringstream convert;
	for(size_t i=0;i<length;i++)
	{
		ascii = (byte)Value.at(i);
		convert << ascii;
	}
	convert.str().copy(reinterpret_cast<char *>(Buffer), MaxLen);
}
//S7 word CHARS/array of chars
void ActionWriteS7::WriteS7WordChar(byte Buffer[],int Offset,std::string Value,int MaxLen)
{
	size_t length = Value.length();
	if(length > (size_t)MaxLen)
	{ 
		std::string msg = (boost::format("Size Error : Exceeds the maximum length : (%1%) > %2%")%IntToString(length).c_str() %IntToString(MaxLen).c_str()).str();
		throw S7Exception(msg);
	}
	uint16_t unicod = 0;
	size_t pos=0;
	int size_needed = MultiByteToWideChar(CP_ACP, 0, &Value[0], (int)Value.size(), NULL, 0);
	std::wstring wstrTo(size_needed, 0);
	MultiByteToWideChar(CP_ACP, 0, &Value[0], (int)Value.size(), &wstrTo[0], size_needed);

	for(size_t i=0;i<length;i++)
	{
		unicod = (uint16_t)wstrTo.at(i);
		Buffer[Offset + pos]		= (byte)(unicod & 0xFF);
		Buffer[Offset + (pos +1)]	= (byte)((unicod >> 8) & 0xFF);
		pos+=2;
	}
}
//S7 ARRAY OF CHARS
/*void ActionWriteS7::WriteS7ArrayOfChar(byte Buffer[],int Offset,std::vector<char> Value,size_t arrayLong)
{
	if(Value.size() != arrayLong){ throw WriteReadDataException("Array Size Error");}
	for(size_t i=0;i<Value.size();i++)
	{
		Buffer[Offset +i]=(byte)Value[i];
	}
}*/
//S7 DT
byte ActionWriteS7::ByteToBCD(int Value)
{
	return (byte)(((Value / 10) << 4) | (Value % 10));
}
void ActionWriteS7::WriteDateTime(byte Buffer[], int Offset, std::string DateTimeValue)
{
	if( DateTimeValue.substr( 2, 1 ) == "/" && DateTimeValue.substr( 5, 1 ) == "/" && DateTimeValue.substr( 10, 1 ) == " " &&
		DateTimeValue.substr( 13, 1 ) == ":" && DateTimeValue.substr( 16, 1 ) == ":" && DateTimeValue.substr( 19, 1 ) == "." && DateTimeValue.substr( 23, 1 ) == "#" && (atoi( DateTimeValue.substr( 24, 1 ).c_str()) <= 7 ) && DateTimeValue.length() == 25)
	{
		int Year	= atoi( DateTimeValue.substr( 6, 4 ).c_str());
		int Month	= atoi( DateTimeValue.substr( 3, 2 ).c_str());
		int Day		= atoi( DateTimeValue.substr( 0, 2 ).c_str());
		int Hour	= atoi( DateTimeValue.substr( 11, 2 ).c_str());
		int Min		= atoi( DateTimeValue.substr( 14, 2 ).c_str());
		int Sec		= atoi( DateTimeValue.substr( 17, 2 ).c_str());
		int Dow		= atoi( DateTimeValue.substr( 24, 1 ).c_str()) + 1;
		// MSecH = First two digits of miliseconds 
		int MsecH = atoi( DateTimeValue.substr( 20, 2 ).c_str())/ 10;
		// MSecL = Last digit of miliseconds
		int MsecL = atoi( DateTimeValue.substr( 22, 1 ).c_str()) % 10;
		if (Year > 1999)
			Year -= 2000; 

		Buffer[Offset] = ByteToBCD(Year);
		Buffer[Offset + 1] = ByteToBCD(Month);
		Buffer[Offset + 2] = ByteToBCD(Day);
		Buffer[Offset + 3] = ByteToBCD(Hour);
		Buffer[Offset + 4] = ByteToBCD(Min);
		Buffer[Offset + 5] = ByteToBCD(Sec);
		Buffer[Offset + 6] = ByteToBCD(MsecH);
		Buffer[Offset + 7] = ByteToBCD(MsecL * 10 +Dow);
	} 
	else
	{
		throw S7Exception("Wrong Date and Time Format");
	}
}
//S7 TIME_OF_DAY
void ActionWriteS7::WriteTOD(byte Buffer[], int Offset,std::string TimeValue)
{
	if( TimeValue.substr( 2, 1 ) == ":" && TimeValue.substr( 5, 1 ) == ":" && TimeValue.substr( 8, 1 ) == "." && TimeValue.length() == 12)
	{
		int Hour = atoi( TimeValue.substr( 0, 2 ).c_str()) *3600000;
		int min  = atoi( TimeValue.substr( 3, 2 ).c_str()) *60000;
		int Sec  = atoi( TimeValue.substr( 6, 2 ).c_str()) *1000;
		int MSec = atoi( TimeValue.substr( 9, 3 ).c_str());

		int time = Hour + min + Sec + MSec;
		WriteS7UDInt(Buffer, Offset,time); 
	}
	else
	{
		throw S7Exception("Wrong Date and Time Format");
	}
}
//S7 Date
void ActionWriteS7::WriteDate(byte Buffer[], int Offset,std::string DateValue)
{	
	if( DateValue.substr( 2, 1 ) == "/" && DateValue.substr( 5, 1 ) == "/"  && DateValue.length() == 10)
	{
		struct tm sTime;
		memset( &sTime, 0, sizeof( sTime ));
		sTime.tm_mday = atoi( DateValue.substr( 0, 2 ).c_str());
		sTime.tm_mon  = atoi( DateValue.substr( 3, 2 ).c_str())-1;
		sTime.tm_year = atoi( DateValue.substr( 6, 4 ).c_str())-1900;
		sTime.tm_isdst = -1;

		time_t pulTime = _mkgmtime(&sTime) - (7305*24*3600);
		if(pulTime <= 0)
		{
			throw S7Exception("Wrong Date Value");
		}
		else
		{
			uint16_t date = (uint16_t)(pulTime/(24*3600)) ;
			WriteS7UInt(Buffer, Offset,date);
		}
	}
	else
	{
		throw S7Exception("Wrong Date Format");
	}
}	
//S7 TIME 
void ActionWriteS7::WriteTime(byte Buffer[], int Offset,std::string TimeValue)
{
	//24D_20H_31M_23S_647MS
	if( TimeValue.substr( 2, 1 ) == "d" && TimeValue.substr( 5, 1 ) == "h" && TimeValue.substr( 8, 1 ) == "m" && TimeValue.substr( 11, 1 ) == "s" && TimeValue.substr( 15, 2 ) == "ms" && TimeValue.length() == 17) 
	{

		int Year = atoi( TimeValue.substr( 0, 2 ).c_str()) *24 *3600000;
		int Hour = atoi( TimeValue.substr( 3, 2 ).c_str()) *3600000;
		int min  = atoi( TimeValue.substr( 6, 2 ).c_str()) *60000;
		int Sec  = atoi( TimeValue.substr( 9, 2 ).c_str()) *1000;
		int MSec = atoi( TimeValue.substr( 12, 3 ).c_str());

		int time = Year + Hour +min + Sec + MSec;
		WriteS7DInt(Buffer, Offset,time);
	}
	else
	{
		throw S7Exception("Wrong Time Format");
	}
}
//S7 S5TIME
void ActionWriteS7::WriteS5TIME(byte Buffer[], int Offset,std::string S5TimeValue)
{
	 byte Mask[] = { 0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80 };
	int Hour, Min, Sec, MSec , Time;
	if( S5TimeValue.substr( 2, 1 ) == "h" && S5TimeValue.substr( 5, 1 ) == "m" && S5TimeValue.substr( 8, 1 ) == "s" && S5TimeValue.substr( 12, 2 ) == "ms" && S5TimeValue.length() == 14)
	{
		 Hour = atoi( S5TimeValue.substr( 0, 2 ).c_str()) *3600000;
		 Min  = atoi( S5TimeValue.substr( 3, 2 ).c_str()) *60000;
		 Sec  = atoi( S5TimeValue.substr( 6, 2 ).c_str()) *1000;
		 MSec = atoi( S5TimeValue.substr( 9, 3 ).c_str());
		 Time = Hour + Min + Sec + MSec;

		 if(Time <=9990)
		 {
			Buffer[Offset] = (byte)(Buffer[Offset] &  ~Mask[5]);
			Buffer[Offset] = (byte)(Buffer[Offset] &  ~Mask[4]);
			Time = Time/10;
		 }
		 else if(Time <=99990)
		 {
			Buffer[Offset] = (byte)(Buffer[Offset] & ~Mask[5]);
			Buffer[Offset] = (byte)(Buffer[Offset] | Mask[4]);
			Time = Time/100;
		 }
		 else if(Time <=999000)
		 {
			Buffer[Offset] = (byte)(Buffer[Offset] | Mask[5]);
			Buffer[Offset] = (byte)(Buffer[Offset] & ~Mask[4]);
			Time = Time/1000;
		 }
		 else if(Time <=9990000)
		 {
			Buffer[Offset] = (byte)(Buffer[Offset] | Mask[5]);
			Buffer[Offset] = (byte)(Buffer[Offset] | Mask[4]);
			Time = Time/10000;
		 }
		 else
		 {
			throw S7Exception("Time base out of range");
		 }

		std::stringstream ss;
		ss <<Time;
		std::string s = ss.str();
		boost::regex re("([0-9])([0-9]{2})");
		boost::smatch mr;
		if ( boost::regex_match(s, mr, re ))
		{
			Buffer[Offset]	= (Buffer[Offset] & 0xF0) | (ByteToBCD(atoi( mr.str(1).c_str()) & 0x0F));
			Buffer[Offset+1]= ByteToBCD(atoi( mr.str(2).c_str()));
		}
		else
		{
			throw S7Exception("Wrong Time Value");
		}
	}
	else
	{
		throw S7Exception("Wrong Time Format");
	}
}

bool ActionWriteS7::convertValueToWrite(DEVIO_SRV_OBJECT sObject,byte Buffer[], int Bit)
{
	switch(sObject.usType)
	{
		case DEVIO_DATA_BOOL:
			{
				WriteS7Bool(Buffer, 0, Bit, ( sObject.sValue.b == 0 ) ? false : true);
				return true;
			}
			break;
			case DEVIO_DATA_BYTE:
			{
				WriteS7Byte(Buffer, 0, (USHORT) sObject.sValue.by);
				return true;
			}
			break;
			case DEVIO_DATA_USHORT:
			{
				uint16_t va=sObject.sValue.us;
				WriteS7Word(Buffer, 0, sObject.sValue.us);
				return true;
			}
			break;
		case DEVIO_DATA_SHORT:
			{
				WriteS7Int(Buffer, 0, sObject.sValue.s);
				return true;
			}
			break;
		case DEVIO_DATA_UINT:
			{
				WriteS7DWord(Buffer, 0, sObject.sValue.ui);
				return true;
			}
			break;
		case DEVIO_DATA_INT:
			{
				WriteS7DInt(Buffer, 0, sObject.sValue.i);
				return true;
			}
			break;	
			case DEVIO_DATA_FLOAT:
			case DEVIO_DATA_DOUBLE:
				{	
					WriteS7Real(Buffer, 0, sObject.sValue.d);
					return true;
				}
				break;
		default:
			break;
	}

	return false;
}
bool ActionWriteS7::convertArrayToWrite(DEVIO_SRV_OBJECT sObject,byte Buffer[], int& arrayLong)
{
	switch (sObject.sValue.sBuffer.usObjectType )
	{
		case DEVIO_DATA_SHORT:
		{
			arrayLong = arrayLong/sizeof(USHORT);
			std::vector<short> values;
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(sObject.usType), sObject.sValue);
			USHORT status = devioValue >> values;
			if (status == DEVIO_OK)
			{
				WriteS7IntArray(Buffer,0,values,arrayLong);
				return true;
			}
		}
		break;	
		case DEVIO_DATA_USHORT:
		{
			arrayLong = arrayLong/sizeof(USHORT);
			std::vector<USHORT> values;
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(sObject.usType), sObject.sValue);
			USHORT status = devioValue >> values;
			if (status == DEVIO_OK)
			{
				WriteS7ArrayOfWord(Buffer,0,values,arrayLong);
				return true;
			}
		}
		break;
	case DEVIO_DATA_INT:
		{
			arrayLong = arrayLong/sizeof(ULONG);
			std::vector<int> values;
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(sObject.usType), sObject.sValue);
			USHORT status = devioValue >> values;
			if (status == DEVIO_OK)
			{
				WriteS7ArayOfDInt(Buffer,0,values,arrayLong);
				return true;
			}
		}
		break;
		case DEVIO_DATA_UINT:
		{
			arrayLong = arrayLong/sizeof(ULONG);
			std::vector<UINT> values;
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(sObject.usType), sObject.sValue);
			USHORT status = devioValue >> values;
			if (status == DEVIO_OK)
			{
				WriteS7ArrayOfDWord(Buffer,0,values,arrayLong);
				return true;
			}
		}
		break;
		case DEVIO_DATA_FLOAT:
			{
				arrayLong = arrayLong/sizeof(FLOAT);
				std::vector<double> values;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(sObject.usType), sObject.sValue);
				USHORT status = devioValue >> values;
				if (status == DEVIO_OK)
				{
					WriteS7ArrayReal(Buffer,0,values,arrayLong);
					return true;
				}
			}
			break;
		case DEVIO_DATA_BYTE:
		{
			arrayLong = arrayLong/sizeof(BYTE);
			std::vector<byte> values;
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(sObject.usType), sObject.sValue);
			USHORT status = devioValue >> values;
			if (status == DEVIO_OK)
			{
				WriteS7ArrayOfByte(Buffer,0,values,arrayLong);
				return true;
			}
		}
		break;
		default:
		return false;
	}

	return false;
}
bool ActionWriteS7::convertSIMATICValueToWrite(DEVIO_SRV_OBJECT sObject,int WLen,std::string DataType,byte Buffer[],int Offset,int Bit,int maxLen,bool isarray,int arrayLong)
{
	try
	{
		switch(sObject.usType)
		{
			case DEVIO_DATA_BOOL:
				{
					if(WLen==S7WLBit && DataType=="")
					{
						WriteS7Bool(Buffer, 0, Bit, ( sObject.sValue.b == 0 ) ? false : true);
						return true;
					}
				}
				break;
			case DEVIO_DATA_BYTE:
				{
					if(WLen==S7WLByte && DataType=="")
					{
						WriteS7Byte(Buffer, 0, (USHORT) sObject.sValue.by);
						return true;
					}
				}
				break;
			case DEVIO_DATA_UCHAR:
			case DEVIO_DATA_CHAR:
			case DEVIO_DATA_USHORT:
				{
					if(WLen==S7WLWord && DataType=="")
					{
						uint16_t va=sObject.sValue.us;
						WriteS7Word(Buffer, 0, sObject.sValue.us);
						return true;
					}
				}
				break;
			case DEVIO_DATA_SHORT:
				{
					if(WLen==S7WLWord && DataType=="INT")
					{
						WriteS7Int(Buffer, 0, sObject.sValue.s);
						return true;
					}
				}
				break;
			case DEVIO_DATA_UINT:
				{
					if(WLen==S7WLDWord && DataType=="")
					{
						WriteS7DWord(Buffer, 0, sObject.sValue.ui);
						return true;
					}
				}
				break;
			case DEVIO_DATA_INT:
				{
					if(WLen==S7WLDWord && DataType=="DINT")
					{
						WriteS7DInt(Buffer, 0, sObject.sValue.i);
						return true;
					}
				}
				break;	
			case DEVIO_DATA_FLOAT:
			case DEVIO_DATA_DOUBLE:
				{
					if(WLen==S7WLDWord && DataType=="REAL")
					{	
						WriteS7Real(Buffer, 0, sObject.sValue.d);
						return true;
					}
				}
				break;
			case DEVIO_DATA_STRING:
				return convertStringToWrite(sObject,WLen,DataType,Buffer,Offset,Bit,maxLen,isarray,arrayLong);
				break;
			case DEVIO_DATA_ARRAY:
				return convertSIMATICArrayValueToWrite(sObject,WLen,DataType,Buffer,Offset,Bit,maxLen,isarray,arrayLong);
				break;
			default:
				break;
		}
	}
	catch(S7Exception &e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n %s")
								% e.what();
	}
	return false;
}

bool ActionWriteS7::convertSIMATICArrayValueToWrite(DEVIO_SRV_OBJECT sObject,int WLen,std::string DataType,byte Buffer[],int Offset,int Bit,int maxLen,bool isarray,int arrayLong)
{
	if(isarray)
	{
		switch (sObject.sValue.sBuffer.usObjectType )
		{
			/*case DEVIO_DATA_CHAR:
				{
					std::vector<char> values;
					DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(sObject.usType), sObject.sValue);
					USHORT status = devioValue >> values;
					if (status == DEVIO_OK)
					{
						WriteS7ArrayOfChar(Buffer,0, values,arrayLong);
						return true;
					}
					else
					throw WriteReadDataException("Bad Config");
				}
				break;*/
			case DEVIO_DATA_SHORT:
				{
					if(WLen==S7WLWord && DataType=="INT")
					{
						std::vector<short> values;
						DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(sObject.usType), sObject.sValue);
						USHORT status = devioValue >> values;
						if (status == DEVIO_OK)
						{
							WriteS7IntArray(Buffer,0,values,arrayLong);
							return true;
						}
					}
					else
					throw S7Exception("Bad Config");
				}
				break;	
				case DEVIO_DATA_USHORT:
				{
					if(WLen==S7WLWord && DataType=="")
					{
						std::vector<USHORT> values;
						DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(sObject.usType), sObject.sValue);
						USHORT status = devioValue >> values;
						if (status == DEVIO_OK)
						{
							WriteS7ArrayOfWord(Buffer,0,values,arrayLong);
							return true;
						}
					}
					else
					throw S7Exception("Bad Config");
				}
				break;
			case DEVIO_DATA_INT:
				{
					if(WLen==S7WLDWord && DataType=="DINT")
					{
						std::vector<int> values;
						DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(sObject.usType), sObject.sValue);
						USHORT status = devioValue >> values;
						if (status == DEVIO_OK)
						{
							WriteS7ArayOfDInt(Buffer,0,values,arrayLong);
							return true;
						}
					}
					else
					throw S7Exception("Bad Config");
				}
				break;
			case DEVIO_DATA_UINT:
			{
				if(WLen==S7WLDWord && DataType=="")
				{
					std::vector<UINT> values;
					DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(sObject.usType), sObject.sValue);
					USHORT status = devioValue >> values;
					if (status == DEVIO_OK)
					{
						WriteS7ArrayOfDWord(Buffer,0,values,arrayLong);
						return true;
					}
				}
				else
				throw S7Exception("Bad Config");
			}
			break;
			case DEVIO_DATA_FLOAT:
			case DEVIO_DATA_DOUBLE:
				{
					if(WLen==S7WLDWord && DataType=="REAL")
					{
						std::vector<double> values;
						DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(sObject.usType), sObject.sValue);
						USHORT status = devioValue >> values;
						if (status == DEVIO_OK)
						{
							WriteS7ArrayReal(Buffer,0,values,arrayLong);
							return true;
						}
					}
					else 
					throw S7Exception("Bad Config");
				}
				break;
			case DEVIO_DATA_BYTE:
			{
				if(WLen==S7WLByte && DataType=="")
				{
					std::vector<byte> values;
					DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(sObject.usType), sObject.sValue);
					USHORT status = devioValue >> values;
					if (status == DEVIO_OK)
					{
						WriteS7ArrayOfByte(Buffer,0,values,arrayLong);
						return true;
					}
				}
				else 
				throw S7Exception("Bad Config");
			}
			break;
			default:
			throw S7Exception("Not Supported");
			return false;
		}
	}
	else
	throw S7Exception("Bad Config");
	return false;
}
bool ActionWriteS7::convertStringToWrite(DEVIO_SRV_OBJECT sObject,int WLen,std::string DataType,byte Buffer[],int Offset,int Bit,int maxLen,bool isarray,int arrayLong)
{
	std::string value ;	
	std::auto_ptr<char> buffer(new char[sObject.sValue.sBuffer.usLengthMax]);
	size_t lg = wcstombs(buffer.get(), reinterpret_cast<const wchar_t *>(sObject.sValue.sBuffer.pvData), sObject.sValue.sBuffer.usLength);
	value.assign( buffer.get(), lg);
	switch(WLen)
	{
		case S7WLByte:
			{
				if(DataType=="STRING")
				{
					WriteS7String(Buffer,0,value,maxLen);
					return true;
				}
				else if(DataType=="DT")
				{	
					//Date And Time Format "10/12/2017 01:38:05.000#1"
					WriteDateTime(Buffer,0,value);
					return true;
				}
				else if(DataType=="CHAR")
				{	
					WriteS7ByteChar(Buffer,0, value,maxLen);
					return true;
				}
			}
			break;
		case S7WLWord:
			{	
				if(DataType=="DATE")
				{
					//Date Format "10/12/2017"
					WriteDate(Buffer,0,value);
					return true;
				}
				else if(DataType=="S5TIME")
				{
					WriteS5TIME(Buffer,0,value);
					return true;
				}
				else if(DataType=="CHAR")
				{	
					WriteS7WordChar(Buffer,0, value,maxLen);
					return true;
				}
			}
			break;
		case S7WLDWord:
			{
				if(DataType=="TIME")
				{
					WriteTime(Buffer,0,value);
					return true;
				}
				else if(DataType=="TOD")
				{
					//Time Of Day Format "10:24:32.000"
					WriteTOD(Buffer,0,value);
					return true;
				}
			}
			break;
		default:
			return false;
	}
return false;
}
}}