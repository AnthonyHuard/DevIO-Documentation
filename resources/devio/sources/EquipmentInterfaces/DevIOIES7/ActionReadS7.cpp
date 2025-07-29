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
#include "ActionReadS7.h"
#include "Interface.h"
#include "EventCompletion.h"

namespace DevIO { namespace S7IE {

ActionReadS7::ActionReadS7(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, S7Object client, int DBNum,
		int WLen, int Area, int Start, const std::string& Type, int Amount, int Bit, int currentData, bool isarray, int ArrayLong, bool commonDecoding)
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
	, m_arrayLong(ArrayLong)
	, m_commonDecoding(commonDecoding)
	, m_error(false)
{
	id = m_equipment.id.equipmentAddress + "/" + m_equipment.id.equipmentCallAddress + "/" + (PSTR)m_readWriteRequest->aucBlocAddress;
}

ActionReadS7::~ActionReadS7()
{
	m_equipment.stopUsingS7Client(m_client, m_error);
}


std::string ActionReadS7::traceName() const
{
	return std::string( "reading S7 object");
}

Action::Result ActionReadS7::start()
{
	TraceFunction tf(id, "ActionReadS7::start", "trace starting", "trace   ending");

	if ( m_status != DEVIO_OK )
		return Failed;

	m_equipment.startUsingS7Client(m_client);

	//Initialize Buffer of byte.
	m_buffer.reset( new byte[std::max(std::max(Interface::global().maxPdu(), Interface::global().localPDU()), (ULONG)m_Amount)] );
	memset(m_buffer.get(), 0, Interface::global().maxPdu());

	int ReadDataError = 0;
	std::ostringstream msg;
	if(!m_commonDecoding)
	{
		msg << (boost::format("Equipment(<%5%>): Cli_AsReadArea(%6$08x) Area= %1%, Offset= %2%, Size= %3%, Word Length= %4%")
				% AreaIntToString(m_Area).c_str() 
				% IntToString(m_Start).c_str() 
				% IntToString(m_Amount).c_str() 
				% WLIntToString(m_WLen).c_str()
				% id
				% (void*)m_client
				).str();

		if(m_Area == S7AreaDB )
			msg << ",Data block number =" << IntToString(m_DBNum);

		// Lit une zone de données à partir d'un automate.
		if (m_Area == S7AreaPA|| m_Area == S7AreaMK||
			m_Area == S7AreaDB|| m_Area == S7AreaPE)
		{
			ReadDataError = Cli_AsReadArea(m_client, m_Area, m_DBNum, m_Start, m_Amount, S7WLByte, m_buffer.get());
		}
		else if (m_Area == S7AreaCT)
			ReadDataError = Cli_AsReadArea(m_client, m_Area, 0, m_Start, m_Amount, S7WLCounter, m_buffer.get());
		else if (m_Area == S7AreaTM)
			ReadDataError = Cli_AsReadArea(m_client, m_Area, 0, m_Start, m_Amount, S7WLTimer, m_buffer.get());
		else
		{
			m_status = DEVIO_BAD_CONFIG;
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(<%s>): Area not Found") % id;
			return Failed;
		}
	}
	else
	{
		msg << (boost::format("Equipment(<%4%>): Cli_AsRead(%5$08x) Area= %1%, Start= %2%, Size= %3%")
				% AreaIntToString(m_Area).c_str() 
				% IntToString(m_Start).c_str() 
				% IntToString(m_Amount).c_str() 
				% id
				% (void*)m_client
				).str();

		if (m_Area == S7AreaDB)
			msg << ", Data block number= " << IntToString(m_DBNum);

		if (m_Area == S7AreaDB) //Lit une partie d'une DB à partir d'un automate.
			ReadDataError = Cli_AsDBRead(m_client, m_DBNum, m_Start, m_Amount, m_buffer.get());
		else if(m_Area == S7AreaPA) // Lit une partie de la zone IPU à partir d'un automate.
			ReadDataError = Cli_AsABRead(m_client, m_Start, m_Amount, m_buffer.get());
		else if(m_Area == S7AreaMK) // Lit une partie de la zone Merkers depuis un automate.
			ReadDataError = Cli_AsMBRead(m_client, m_Start, m_Amount, m_buffer.get());
		else if(m_Area == S7AreaPE) // Lit une partie de la zone IPI à partir d'un automate.
			ReadDataError = Cli_AsEBRead(m_client, m_Start, m_Amount, m_buffer.get());
		else if(m_Area == S7AreaTM) // Lit les minuteries d'un automate.
			ReadDataError = Cli_AsTMRead(m_client, m_Start, m_Amount, m_buffer.get());
		else if(m_Area == S7AreaCT) //Lit les compteurs d'un automate.
			ReadDataError = Cli_AsCTRead(m_client, m_Start, m_Amount, m_buffer.get());
		else
		{
			m_status = DEVIO_BAD_CONFIG;
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(<%s>): Area not Found") % id;
			return Failed;
		}
	}
	
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n %s")% msg.str().c_str();
	if(ReadDataError == 0)
		return StillActive;
	else
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(<%s>): %s") % id % CliErrorText(ReadDataError).c_str(); 

return Failed;	
}


Action::Result ActionReadS7::processEvent(const EventCompletion & evnt)
{
	TraceFunction tf(id, "ActionReadS7::processEvent", "trace starting", "trace   ending");

	if (evnt.m_opResult != 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(<%s>): (%08x) Completion error(%d) %s") % id % (void*)m_client % evnt.m_opResult % CliErrorText(evnt.m_opResult);
		m_equipment.jettisonClient(m_client);
		m_error = true;
		m_status = DEVIO_MAX_ECHANGES;
		return Failed;
	}

	if ( m_equipment.blocIsPending((PSTR)m_readWriteRequest->aucBlocAddress) )
	{
		DevIOTime now = DevIOTime::now();
		for ( USHORT usDataIndex = 0; usDataIndex < m_readWriteRequest->usNumberOfData; usDataIndex++ )
		{
			m_readWriteRequest->sObject[usDataIndex].usState = DEVIO_NO_BD_REFRESH;
			m_readWriteRequest->sObject[usDataIndex].sTime = now;
		}
		return Completed;
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(<%s>): (%08x) Area= %s, Offset= %s, Size= %s Word Length = %s" )
				% id
				% (void*)m_client
				% AreaIntToString(m_Area).c_str() 
				% IntToString(m_Start).c_str() 
				% IntToString(m_Amount).c_str() 
				% WLIntToString(m_WLen).c_str();

	if (Interface::global().dumpData())
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, " buffer data\n%s") % DevIO::kit::dump(std::string((char*)m_buffer.get(), m_Amount), "   ");

	if (!m_commonDecoding)
		return completionReadOneData();
	else
		return completionReadBlocData();
}

Action::Result ActionReadS7::completionReadOneData()
{
	_DEVIO_STATE State;
	DevIOTime now = DevIOTime::now();

	DEVIO_SRV_OBJECT &sObject = m_readWriteRequest->sObject[m_currentData];
	if(!convertS7ValueToRead(State, sObject.usType, sObject.sValue, m_buffer.get(), 0,m_WLen, m_Type, m_Bit, m_Amount, m_isarray, m_arrayLong))
	{
		m_readWriteRequest->sObject[m_currentData].usState = State;
		m_readWriteRequest->sObject[m_currentData].sTime = now;
		return Failed;
	}

	sObject.usState = State;
	sObject.sTime = now;

	//Delete Buffer.
	m_buffer.reset();

	return Completed;
}
Action::Result ActionReadS7::completionReadBlocData()
{
	_DEVIO_STATE State;
	DevIOTime now = DevIOTime::now();

	for(USHORT usCmp = 0 ; usCmp < m_readWriteRequest->usNumberOfData ; usCmp++)
	{
		DEVIO_SRV_OBJECT &sObject = m_readWriteRequest->sObject[usCmp];
		USHORT usByteNumber = 0;
		if(sObject.usType == DEVIO_DATA_STRING)
		{
			 // Lecture des données de type String
			// les adresses sont de type [usByteNumber]
			if(!getAddressByteNumber(usByteNumber, sObject))
			{
				m_readWriteRequest->sObject[m_currentData].usState = DEVIO_BAD_CONFIG;
				m_readWriteRequest->sObject[m_currentData].sTime = now;
				return Failed;
			}

			USHORT usObjectSizeEncoded = 0;
			getStringType(m_Type, m_WLen, sObject, usObjectSizeEncoded);

			if(m_Type == "STRING")
			{
				usByteNumber-= 2;
				usObjectSizeEncoded += 2;
			}

			if(!convertS7ValueToRead(State, sObject.usType, sObject.sValue, &m_buffer[usByteNumber], 0, m_WLen, m_Type, m_Bit, usObjectSizeEncoded, m_isarray, m_arrayLong))
				return Failed;
		}
		else 
		{
			// les adresses sont de type [usByteNumber] ou [usByteNumber/usBitNumber]
			DEVIO_SRV_OBJECT sObjectCopie = sObject;
			strcat((PSZ)sObjectCopie.aucParameters," -MOTO");
			State =  DevIOPDUCommonDecodingOneObject(DEVIO_PDU_MOTOROLA_CODING,
													(USHORT)m_Amount, 
													m_buffer.get(), 
													&(sObjectCopie));
			sObject.sValue = sObjectCopie.sValue;
		}

		sObject.usState = State;
		sObject.sTime = now;
	}

	//Delete Buffer.
	m_buffer.reset();

	return Completed;
}
// Fonction pour récupérer les informations nécessaires 
// pour le décodage des données de type String
void ActionReadS7::getStringType(std::string& stringType, int& wlen, DEVIO_SRV_OBJECT & sObject, USHORT& usObjectSizeEncoded)
{
	if(strstr((PSZ)sObject.aucParameters,"DT"))
	{
		usObjectSizeEncoded += 8;
		wlen = S7WLByte;
		stringType = "DT";
	}
	else if(strstr((PSZ)sObject.aucParameters,"S5TIME"))
	{
		usObjectSizeEncoded += sizeof(USHORT);
		wlen = S7WLWord;
		stringType = "S5TIME";
	}
	else if(strstr((PSZ)sObject.aucParameters,"DATE"))
	{
		usObjectSizeEncoded += sizeof(USHORT);
		wlen = S7WLWord;
		stringType = "DATE";
	}
	else if(strstr((PSZ)sObject.aucParameters,"TIME"))
	{
		usObjectSizeEncoded += sizeof(ULONG);
		wlen = S7WLDWord;
		stringType = "TIME";
	}
	else if(strstr((PSZ)sObject.aucParameters,"TOD"))
	{
		usObjectSizeEncoded += sizeof(ULONG);
		wlen = S7WLDWord;
		stringType = "TOD";
	}
	else
	{
		usObjectSizeEncoded += sObject.sValue.sBuffer.usLengthMax/sizeof(USHORT);
		wlen = S7WLByte;
		stringType = "STRING";
	}
}
bool ActionReadS7::getAddressByteNumber(USHORT& usByteNumber, DEVIO_SRV_OBJECT & sObject)
{
	// Décoder l'adresse qui est sous la forme [usByteNumber]
	std::string address = std::string((PSZ)sObject.aucAddress);
	std::size_t found = address.find(DEVIO_START_STANDARD_ADDRESS);
	if (found != std::string::npos)
		address.erase(0, found + 1);
	else
		return false;

	found = address.find(DEVIO_STOP_STANDARD_ADDRESS);
	if (found != std::string::npos)
		usByteNumber = atoi(address.substr(0, found).c_str());
	else
		return false;

return true;
}
//S7 Bool
bool ActionReadS7::ReadS7Bool(byte Buffer[], int Offset, int Bit)
{
	byte Mask[] = {0x01,0x02,0x04,0x08,0x10,0x20,0x40,0x80};
	if (Bit < 0) Bit = 0;
	if (Bit > 7) Bit = 7;
	return (Buffer[Offset] & Mask[Bit]) != 0;
}
// S7 Byte
byte ActionReadS7::ReadS7Byte(byte Buffer[], int Offset)
{
	return Buffer[Offset];
}
// S7 Byte
std::vector<byte> ActionReadS7::ReadS7ArrayOfByte(byte Buffer[], int Offset,size_t size)
{
	std::vector<byte> Result;
	for(size_t i =0;i<size;i++)
	{
		Result.push_back(ReadS7Byte(Buffer, Offset));
		Offset=Offset+1;
	}
	return Result;
}
// unsigned 16 bit integer
uint16_t ActionReadS7::ReadS7Word(byte Buffer[], int Offset)
{
	return ReadS7UInt(Buffer,Offset);
}
// S7 Array of unsigned 16 bit integer
std::vector<unsigned short> ActionReadS7::ReadS7ArrayOfWord(byte Buffer[], int Offset,size_t size)
{
	std::vector<USHORT> Result;
	for(size_t i =0;i<size;i++)
	{
		Result.push_back(ReadS7Word(Buffer, Offset));
		Offset=Offset+2;
	}
	return Result;
}
// unsigned 32 bit integer
uint32_t ActionReadS7::ReadS7DWord(byte Buffer[], int Offset)
{
	return ReadUDInt(Buffer, Offset);
}
uint32_t ActionReadS7::ReadUDInt(byte Buffer[], int Offset)
{
	uint32_t Result;
	Result = Buffer[Offset]; Result <<= 8;
	Result |= Buffer[Offset + 1]; Result <<= 8;
	Result |= Buffer[Offset + 2]; Result <<= 8;
	Result |= Buffer[Offset + 3];
	return Result;
}
// S7 Array of unsigned 32 bit integer
std::vector<UINT> ActionReadS7::ReadS7ArrayOfDWord(byte Buffer[], int Offset,size_t size)
{
	std::vector<UINT> Result;
	for(size_t i =0;i<size;i++)
	{
		Result.push_back(ReadS7DWord(Buffer, Offset));
		Offset=Offset+4;
	}
	return Result;
}

//32 bit floating point number (S7 Real)
double ActionReadS7::ReadS7Real(byte Buffer[], int Offset)
{
	union {
			float f;
			byte FloatArray[4];
		} u;
	u.FloatArray[0] = Buffer[Offset+3];
	u.FloatArray[1] = Buffer[Offset+2];
	u.FloatArray[2] = Buffer[Offset+1];
	u.FloatArray[3] = Buffer[Offset];
	double d=(double)u.f;
	return d;
}
//S7 Array of Real
std::vector<double> ActionReadS7::ReadS7ArrayOfReal(byte Buffer[], int Offset,size_t size)
{
	std::vector<double> Result;
	for(size_t i =0;i<size;i++)
	{
		Result.push_back(ReadS7Real(Buffer, Offset));
		Offset=Offset+4;
	}
	return Result;
}
//signed 16 bit integer
int16_t ActionReadS7::ReadS7Int(byte Buffer[], int Offset)
{
	return (int16_t)((Buffer[Offset] << 8) | Buffer[Offset+1]);
}
//S7 array of 16 bit integer
std::vector<short> ActionReadS7::ReadS7ArrayOfInt(byte Buffer[], int Offset,size_t size)
{
	std::vector<short> Result;
	for(size_t i =0;i<size;i++)
	{
		Result.push_back(ReadS7Int(Buffer, Offset));
		Offset=Offset+2;
	}
	return Result;
}
//unsigned 16 bit integer
uint16_t ActionReadS7::ReadS7UInt(byte Buffer[], int Offset)
{
	uint16_t Result;
	Result = Buffer[Offset]; Result <<= 8;
	Result |= Buffer[Offset + 1];
	return Result;
}
//signed 32 bit integer
int32_t ActionReadS7::ReadS7DInt(byte Buffer[], int Offset)
{
	int Result;
	Result = Buffer[Offset]; Result <<= 8;
	Result |= Buffer[Offset + 1]; Result <<= 8;
	Result |= Buffer[Offset + 2]; Result <<= 8;
	Result |= Buffer[Offset + 3];
	return Result;
}
//S7 Array of 32 bit integer
std::vector<int> ActionReadS7::ReadS7ArrayOfDInt(byte Buffer[], int Offset,size_t size)
{
	std::vector<int> Result;
	for(size_t i =0;i<size;i++)
	{
		Result.push_back(ReadS7DInt(Buffer, Offset));
		Offset=Offset+4;
	}
	return Result;
}
//S7 Strings
std::string ActionReadS7::ReadS7String(byte Buffer[],int Offset,size_t buffersize)
{
	std::string S7String;
	for(size_t i=2;i<buffersize;i++)
	{
		S7String+=Buffer[i];
	}
	return S7String;
}
//S7 CHARS
std::string ActionReadS7::ReadS7ByteChar(byte Buffer[],int Offset,size_t buffersize)
{
	std::string S7String;
	for(size_t i=0;i<buffersize;i++)
	{
		S7String+=Buffer[i];
	}
	return S7String;
}
std::string ActionReadS7::ReadS7WordChar(byte Buffer[],int Offset,size_t buffersize)
{
	uint16_t unicod = 0;
	std::string S7String;
	std::stringstream convert;
	for(size_t i=0;i<buffersize/2;i++)
	{
		unicod = ReadS7Word(Buffer, Offset);
		Offset=Offset+2;
		wchar_t c = static_cast<wchar_t>(unicod);
		convert<<c;
		S7String +=convert.str();
		convert.clear();
	}
	return S7String;
}
//S7 ARRAY OF CHARS
/*std::vector<char> ActionReadS7::ReadS7ArrayOfChar(byte Buffer[],int Offset,size_t buffersize)
{	
	std::vector<char> CharVect;
	for(size_t i=0;i<buffersize;i++)
	{
		CharVect.push_back(Buffer[i]);
	}
	return CharVect;
}*/
//S7 DT
int ActionReadS7::BCDtoByte(byte B)
{
		return ((B >> 4) * 10) + (B & 0x0F);
}
std::string ActionReadS7::ReadDateTime(byte Buffer[], int Offset)
{
	int Year=0, Month=0, Day=0, Hour=0, Min=0, Sec=0, MSec=0;

	Year = BCDtoByte(Buffer[Offset]);
	if (Year < 90)
	Year += 2000;
	else
	Year += 1900;

	Month	= BCDtoByte(Buffer[Offset + 1]);
	Day		= BCDtoByte(Buffer[Offset + 2]);
	Hour	= BCDtoByte(Buffer[Offset + 3]);
	Min		= BCDtoByte(Buffer[Offset + 4]);
	Sec		= BCDtoByte(Buffer[Offset + 5]);
	MSec	= (BCDtoByte(Buffer[Offset + 6]) * 10) + (BCDtoByte(Buffer[Offset + 7]) / 10);

	std::string S7String = (boost::format("%02d/%02d/%04d %02d:%02d:%02d.%03d")%Day %Month %Year %Hour %Min %Sec %MSec).str();
	return S7String;
}
//S7 TIME_OF_DAY
std::string ActionReadS7::ReadTOD(byte Buffer[], int Offset)
{
	uint32_t ulTime =ReadUDInt(Buffer,Offset);
	int Hour=0, Min=0, Sec=0, MSec=0;
	if(ulTime == 0)
	{
		throw S7Exception("Wrong TIME OF DAY Value = NULL");
	}
	else
	{
		Hour = ulTime/3600000;
		Min  = ((ulTime % 3600000) / 60000);
		Sec  = (((ulTime % 3600000) % 60000) /1000);
		MSec = (((ulTime % 3600000) % 60000) % 1000);
	}
	std::string S7String = (boost::format("%02d:%02d:%02d.%03d")%Hour %Min %Sec %MSec).str();
	return S7String;
}
//S7 Date
std::string ActionReadS7::ReadDate(byte Buffer[], int Offset)
{
	uint16_t NbrJour = ReadS7UInt(Buffer,Offset);
	std::string S7String = "";
	time_t ulTime =7305L*24L*3600L;
	ulTime+= NbrJour*24L*3600L;
	if(ulTime <= 0)
	{
		throw S7Exception("Wrong Date Value");
	}
	else
	{
		struct tm *ltm = gmtime(&ulTime);
		ltm->tm_mon  +=1;
		ltm->tm_year +=1900;
		S7String = (boost::format("%02d/%02d/%04d")%ltm->tm_mday %ltm->tm_mon %ltm->tm_year).str();
	}
	return S7String;
}
//S7 TIME 
std::string ActionReadS7::ReadTime(byte Buffer[], int Offset)
{  
	int Day=0,Hour=0,Min=0, Sec=0, MSec=0;
	int32_t ulTime =ReadS7DInt(Buffer,Offset);
	if(ulTime == 0)
	{
		throw S7Exception("Wrong TIME Value = NULL");
	}
	else
	{
		 Day =  ulTime / (24 *3600000);
		 Hour = (ulTime % (24 *3600000)) /(3600000);
		 Min  = ((ulTime %(24 *3600000))% 3600000) /(60000);
		 Sec  = (((ulTime % (24 *3600000)) % 3600000) % 60000)/ 1000;
		 MSec = ((((ulTime % (24 *3600000)) % (3600000)) %(60000)) % 1000);
	}
	std::string S7String = (boost::format("%02dd%02dh%02dm%02ds%03dms")%Day %Hour %Min %Sec %MSec).str();
	return S7String;
}
//S7 S5TIME
std::string ActionReadS7::ReadS5TIME(byte Buffer[], int Offset)
{  
	int Hour=0,Min=0, Sec=0, MSec=0;
	
	std::string S7String;
	std::stringstream ss;

	int TimeBase	= ((Buffer[Offset]>>4) & 0x0F);
	int BCDTimeTwo  = BCDtoByte((uint8_t)(Buffer[Offset] & 0x0F));
	ss<<BCDTimeTwo;
	int BCDTimeOne = BCDtoByte(Buffer[Offset+1]);
	if(BCDTimeOne<10)
	{
		ss<<"0"<<BCDTimeOne;
	}
	else
	{
		ss<<BCDTimeOne;
	}
	int Time		= atoi(ss.str().c_str());
	if(TimeBase==0)
	{		
		Time=Time*10;
		Sec  = (Time /1000);
		MSec = (Time % 1000);
	}
	else if(TimeBase==1)
	{
		Time=Time*100;
		Min  = (Time /60000);
		Sec  = ((Time % 60000)/1000);
		MSec = ((Time % 60000) % 1000);
	}
	else if(TimeBase==2)
	{
		Time=Time*1000;
		Min  = (Time /60000);
		Sec  = ((Time % 60000)/1000);
		MSec = ((Time % 60000) % 1000);
	}
	else if(TimeBase==3)
	{	
		Time=Time*10000;

		Hour = (Time / (3600000));
		Min  = ((Time % 3600000 )/60000);
		Sec  = (((Time % 3600000) % 60000) /1000);
		MSec = (((Time % 3600000) % 60000) % 1000);
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(<%s>): Time Base out of range") % id;
	}

	S7String = (boost::format("%02dh%02dm%02ds%03dms")% Hour %Min %Sec %MSec).str();
	return S7String;
}

bool ActionReadS7::convertS7ValueToRead(_DEVIO_STATE& usState,USHORT aType,_DEVIO_VALUE& sValue,byte Buffer[],USHORT usByteNumber,int WLen,std::string DataType,int Bit,size_t buffersize,bool isarray,int arrayLong)
{
	try
	{
		switch(WLen)
		{
			case S7WLByte:
				if(DataType=="STRING")
				{	
					DevIO::kit::RefValue devioSqlValue( static_cast<e_DEVIO_Objects>(aType), sValue);	
					usState = devioSqlValue << ReadS7String(Buffer, usByteNumber, buffersize);
					return true;
				}
				else if(DataType=="CHAR")
				{
					/*if(isarray)
					{
						DevIO::kit::RefValue devioSqlValue( static_cast<e_DEVIO_Objects>(aType), sValue);
						usState = devioSqlValue << ReadS7ArrayOfChar(Buffer, 0,arrayLong);
						return true;
					}*/
					DevIO::kit::RefValue devioSqlValue( static_cast<e_DEVIO_Objects>(aType), sValue);
					usState = devioSqlValue << ReadS7ByteChar(Buffer, usByteNumber, buffersize);
					return true;

				}
				else if(DataType=="DT")
				{
					DevIO::kit::RefValue devioSqlValue( static_cast<e_DEVIO_Objects>(aType), sValue);	
					usState = devioSqlValue << ReadDateTime(Buffer, usByteNumber);
					return true;
				}
				else
				{
					if(isarray)
					{
						DevIO::kit::RefValue devioSqlValue( static_cast<e_DEVIO_Objects>(aType), sValue);	
						usState = devioSqlValue << ReadS7ArrayOfByte(Buffer, usByteNumber, arrayLong);
						return true;
					}
					{
						DevIO::kit::RefValue devioSqlValue( static_cast<e_DEVIO_Objects>(aType), sValue);	
						usState = devioSqlValue << ReadS7Byte(Buffer, usByteNumber);
						return true;
					}
				}
				break;
			case S7WLWord:
				if(DataType=="INT")
				{
					if(isarray)
					{
						DevIO::kit::RefValue devioSqlValue( static_cast<e_DEVIO_Objects>(aType), sValue);	
						usState = devioSqlValue << ReadS7ArrayOfInt(Buffer, usByteNumber, arrayLong);
						return true;
					}
					else
					{
						DevIO::kit::RefValue devioSqlValue( static_cast<e_DEVIO_Objects>(aType), sValue);	
						usState = devioSqlValue << ReadS7Int(Buffer, usByteNumber);
						return true;
					}
				}
				else if(DataType=="DATE")
				{
					DevIO::kit::RefValue devioSqlValue( static_cast<e_DEVIO_Objects>(aType), sValue);	
					usState = devioSqlValue << ReadDate(Buffer, usByteNumber);
					return true;
				}
				else if(DataType=="S5TIME")
				{
					DevIO::kit::RefValue devioSqlValue( static_cast<e_DEVIO_Objects>(aType), sValue);
					usState = devioSqlValue << ReadS5TIME(Buffer, usByteNumber);
					return true;
				}
				else if(DataType=="CHAR")
				{	
					DevIO::kit::RefValue devioSqlValue( static_cast<e_DEVIO_Objects>(aType), sValue);
					usState = devioSqlValue << ReadS7WordChar(Buffer, usByteNumber, buffersize);
					return true;
				}
				else
				{
					if(isarray)
					{
						DevIO::kit::RefValue devioSqlValue( static_cast<e_DEVIO_Objects>(aType), sValue);	
						usState = devioSqlValue << ReadS7ArrayOfWord(Buffer, usByteNumber, arrayLong);
						return true;
					}
					else
					{
						DevIO::kit::RefValue devioSqlValue( static_cast<e_DEVIO_Objects>(aType), sValue);	
						usState = devioSqlValue << ReadS7Word(Buffer, usByteNumber);
						return true;
					}
				}
				break;
			case S7WLDWord:
				if(DataType=="DINT")
				{
					if(isarray)
					{
						DevIO::kit::RefValue devioSqlValue( static_cast<e_DEVIO_Objects>(aType), sValue);	
						usState = devioSqlValue << ReadS7ArrayOfDInt(Buffer, usByteNumber, arrayLong);
						return true;
					}
					else
					{
						DevIO::kit::RefValue devioSqlValue( static_cast<e_DEVIO_Objects>(aType), sValue);	
						usState = devioSqlValue << ReadS7DInt(Buffer, usByteNumber);
						return true;
					}
				}
				else if(DataType=="REAL")
				{
					if(isarray)
					{
						DevIO::kit::RefValue devioSqlValue( static_cast<e_DEVIO_Objects>(aType), sValue);	
						usState = devioSqlValue << ReadS7ArrayOfReal(Buffer, usByteNumber, arrayLong);
						return true;
					}
					else
					{
						DevIO::kit::RefValue devioSqlValue( static_cast<e_DEVIO_Objects>(aType), sValue);	
						usState = devioSqlValue << ReadS7Real(Buffer, usByteNumber);
						return true;
					}
				}
				else if(DataType=="TIME")
				{
					DevIO::kit::RefValue devioSqlValue( static_cast<e_DEVIO_Objects>(aType), sValue);
					usState = devioSqlValue << ReadTime(Buffer, usByteNumber);
					return true;
				}
				else if(DataType=="TOD")
				{
					DevIO::kit::RefValue devioSqlValue( static_cast<e_DEVIO_Objects>(aType), sValue);	
					usState = devioSqlValue <<ReadTOD(Buffer, usByteNumber);
					return true;
				}
				else
				{
					if(isarray)
					{
						DevIO::kit::RefValue devioSqlValue( static_cast<e_DEVIO_Objects>(aType), sValue);	
						usState = devioSqlValue << ReadS7ArrayOfDWord(Buffer, usByteNumber, arrayLong);
						return true;
					}
					else
					{
						DevIO::kit::RefValue devioSqlValue( static_cast<e_DEVIO_Objects>(aType), sValue);	
						usState = devioSqlValue << ReadS7DWord(Buffer, usByteNumber);
						return true;
					}
				}
				break;
			case S7WLCounter:
				{
					DevIO::kit::RefValue devioSqlValue( static_cast<e_DEVIO_Objects>(aType), sValue);	
					usState = devioSqlValue << ReadS7Word(Buffer, usByteNumber);
					return true;
				}
				break;
			case S7WLTimer:
				{
					DevIO::kit::RefValue devioSqlValue( static_cast<e_DEVIO_Objects>(aType), sValue);
					usState = devioSqlValue << ReadS5TIME(Buffer, usByteNumber);
					return true;
				}
				break;
			case S7WLBit:
			{
				DevIO::kit::RefValue devioSqlValue( static_cast<e_DEVIO_Objects>(aType), sValue);
				usState = devioSqlValue << ReadS7Bool(Buffer, usByteNumber, Bit);
				return true;
			}
			break;
			default:
				usState = DEVIO_BAD_CONFIG;
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(<%s>): convertS7ValueToRead Error") % id;
				break;	
		}
		
	}
	catch(S7Exception &e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(<%s>): %s")
								% id
								% e.what();
	}
	return false;
}
} }
