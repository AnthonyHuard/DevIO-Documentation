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
   #pragma warning( disable : 4786 4275 4251)
#endif

#include "DevIOIEVTInterface.h"
#include "DevIOIEVTActionFileXilog.h"
#include "DevIOIEVTEquipments.h"
#include "DevIOKitTime.h"
#include <iostream>   // std::cout
#include <string> 


namespace DevIO { namespace IEVT {

static std::string getDate(time_t t)
{
	time_t time = t;
	struct tm * dt;
	char buf[30];
	dt = localtime(&time);
	strftime(buf, sizeof(buf), "%c", dt);
	return buf;
}
////////////////////////////////////////////////////////////////////////////////////
void static getIntervalLoging( _DEVIO_TIME & devioTime, const unsigned int &interval )
{
	switch(interval)
	{
	case 0:
		//OFF
		break;
	case 1:
		devioTime.ulTimeT += 1;
		break;
	case 2:
		devioTime.ulTimeT += 2;
		break;
	case 3:
		devioTime.ulTimeT += 3;
		break;
	case 4:
		devioTime.ulTimeT += 5; //sec
		break;
	case 5:
		devioTime.ulTimeT += 10;//sec
		break;
	case 6:
		devioTime.ulTimeT += 15;//sec
		break;
	case 7:
		devioTime.ulTimeT += 20;//sec
		break;
	case 8:
		devioTime.ulTimeT += 30;//sec
		break;
	case 9:
		devioTime.ulTimeT += 60;//sec
		break;
	case 10:
		devioTime.ulTimeT += 2*60;
		break;
	case 11:
		devioTime.ulTimeT += 3*60;
		break;
	case 12:
		devioTime.ulTimeT += 5*60;
		break;
	case 13:
		devioTime.ulTimeT += 10*60;
		break;
	case 14:
		devioTime.ulTimeT += 15*60;
		break;
	case 15:
		devioTime.ulTimeT += 20*60;
		break;
	case 16:
		devioTime.ulTimeT += 30*60;
		break;
	case 17:
		devioTime.ulTimeT += 60*60;
		break;
	case 18:
		devioTime.ulTimeT += 2*60*60;
		break;
	case 19:
		devioTime.ulTimeT += 3*60*60;
		break;
	case 20:
		devioTime.ulTimeT += 4*60*60;
		break;
	case 21:
		devioTime.ulTimeT += 6*60*60;
		break;
	case 22:
		devioTime.ulTimeT += 8*60*60;
		break;
	case 23:
		devioTime.ulTimeT += 12*60*60;
		break;
	case 24:
		devioTime.ulTimeT += 24*60*60;
		break;
	case 25:
		devioTime.usMs += 5; //5ms
		break;
	case 26:
		devioTime.usMs += 10; //10ms
		break;
	case 27:
		devioTime.usMs += 20; //20ms
		break;
	case 28:
		devioTime.usMs += 50; //50ms
		break;
	case 29:
		devioTime.usMs += 100; //100ms
		break;
	case 30:
		devioTime.usMs += 120; //200ms
		break;
	case 31:
		devioTime.usMs += 200; //500ms
		break;
	default:
		throw ErrorType("getLogingInterval. Loging interval unknown" );
		break;
	}
}
//////////////////////////////////////////////////////
static std::string getAdrDescription(const short &type)
{
	switch(type)
	{
	case eDescriptionFlow:
		return ADR_DEBIT;
	case eDescriptionPressure:
		return ADR_PRESS;
	case eDescriptionDepth:
		return ADR_NIVEAU;
	case eDescriptionVolume:
		return ADR_VOLUM;
	case eDescriptionChlorine:
		return ADR_CHLOR;
	case eDescriptionColour:
		return ADR_COL;
	case eDescriptionTurbidity:
		return ADR_TURB;
	case eDescriptionTemperature:
		return ADR_TEMP;
	case eDescriptionRainfall:
		return ADR_PLUVIO;
	case eDescriptionConductivity:
		return ADR_COND;
	case eDescriptionREDOX:
		return ADR_REDOX;
	case eDescriptionPH:
		return ADR_PH;
	case eDescriptionDissolvedOxygen:
		return ADR_DISSO2;
	case eDescriptionHeight:
		return ADR_HEIGHT;
	case eDescriptionChangeofState:
		return ADR_CSTATE;
	case eDescriptionVelocity:
		return ADR_VELOC;
	case eDescriptionEnergy:
		return ADR_ENERG;
	case eDescriptionPower:
		return ADR_POWER;
	default:			
		throw ErrorType("getChannelDescription. Description inconnue" );
		break;			
	}
}
//////////////////////////////////////////////////////
static std::string getUnitDescription(const short &type)
{
	switch(type)
	{
	case eUnitsLitresPerSecond:
		return U_LITRES_PAR_S;
	case eUnitsLitresPerHour:
		return U_LITRES_PAR_H;
	case eUnitsCubicMetresPerHour:
		return U_MERTES_CUB_PAR_H;
	case eUnitsMetres:
		return U_METRES;
	case eUnitsBar:
		return U_BAR;
	case eUnitsMillimetres:
		return U_MILLIMETTRE;
	case eUnitsMillibar:
		return U_MILIBAR;
	case eUnitsCubicMetres:
		return U_METRES_CUBE;
	case eUnitsLitres:
		return U_LITRES;
	case eUnitsMilligramsPerLitre:
		return U_MILLIG_PAR_LITRE;
	case eUnitsHazen:
		return U_HAZEN;
	case eUnitsNTU:
		return U_NTU;
	case eUnitsDegreesCelcius:
		return U_CELCIUS;
	case eUnitsDegreesFahrenheit:
		return U_FAHRENHEIT;
	case eUnitsDegreesKelvin:
		return U_KELVIN;
	case eUnitsMillimetresPerHour:
		return U_MILLIM_PAR_H;
	default:
		throw ErrorType("getUnitDescription. Description inconnue" );
	}
}
/////////////////////////////////////////////////////////
static std::string getUnitDescriptionTot(const short &type)
{
	switch(type)
	{
	case eVolumeCubicMetres:
		return U_METRES_CUBE;

	case eVolumeLitres:
		return U_LITRES;

	case eVolumeCubicFeet:
		return U_CUBIC_FEET;

	case eVolumeUSGallons:
		return U_GAL_US;

	case eVolumeUSMegaGallons:
		return U_MEGA_GAL_US_PAR_D;

	default:
		throw ErrorEndOfPdu("getUnitVolumeDescription. Unknown Description %i" )%type;
	}
}
//--------------------------------------------------------------------------------------------------------
	//Xilog File
//--------------------------------------------------------------------------------------------------------
unsigned long XilogFile::getTime(std::string &jjMmAa, std::string &hhMmSs) const
{
	if(jjMmAa.length() == 6 && hhMmSs.length() == 8 )
	{
		struct tm sTime;

		memset( &sTime, 0, sizeof( sTime ));

		sTime.tm_year  = (atoi(jjMmAa.substr(4,2).c_str())+2000)-1900;
		sTime.tm_mon   = atoi(jjMmAa.substr(2,2).c_str())-1;
		sTime.tm_mday  = atoi(jjMmAa.substr(0,2).c_str());
		sTime.tm_hour  = atoi(hhMmSs.substr(0,2).c_str());
		sTime.tm_min   = atoi(hhMmSs.substr(3,2).c_str());
		sTime.tm_sec   = atoi(hhMmSs.substr(6,2).c_str());
		sTime.tm_isdst = -1;
		return static_cast<unsigned long>(mktime( &sTime ));
	}
	else
		throw ErrorType("\nXilogFile::getTime. size error");

}
//////////////////// Midnight TimeStamp for totaliser ///////////////////////////////
unsigned long XilogFile::getMidnightTime(unsigned long &timeStart) const
{
	struct tm *sTime;
	unsigned long diff = 0;
	time_t time = timeStart;

	sTime=localtime(&time);

	diff = (sTime->tm_hour * 3600) + (sTime->tm_min * 60) + sTime->tm_sec;

	return static_cast<unsigned long>((86400-diff) + time);
}
unsigned long XilogFile::getTime2( unsigned long &timeStart, std::string &hhMmSs) const
{
	//HH:MM:SS
	if(hhMmSs.length() == 8 )
	{
		struct tm sTime,*tmp;
		time_t t = timeStart;
		tmp=localtime(&t);

		memset( &sTime, 0, sizeof( tm ));
		sTime.tm_year	= tmp->tm_year;
		sTime.tm_mon	= tmp->tm_mon;
		sTime.tm_mday	= tmp->tm_mday;
		sTime.tm_hour	= atoi(hhMmSs.substr(0,2).c_str());
		sTime.tm_min	= atoi(hhMmSs.substr(3,2).c_str());
		sTime.tm_sec	= atoi(hhMmSs.substr(6,2).c_str());
		sTime.tm_isdst	= -1;
		return static_cast<unsigned long>(mktime( &sTime ));
	}
	else
		throw ErrorType("\nXilogFile::getTime2. size error");

}

int XilogFile::getNumberLineFile() const
{
	std::ifstream inputFile( m_pathFile.c_str() );
	int count = 0;

	if(inputFile)
	{
		while( !inputFile.eof() )
		{
			char unused[80];
			inputFile.getline( unused, 80, '\n' );
			count++;
		}
	}
	else
	{
		throw ErrorType("\nXilogFile::getNumberLineFile. Cant open file");
	}
	return count;
}

//--------------------------------------------------------------------------------------------------------
	//Xilog FileLogData
//-------------------------------------------------------------------------------------------------------
void FileLogData::readFile()
{
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nProcess Reading Xilog file: %s", m_pathFile.c_str());
	BlocData blocData;
	std::string header, footer, values;
	std::ostringstream oss;
	bool firstLine = true;
	bool firstHeader = true;
	int numberLine = getNumberLineFile();

	std::ifstream inputFile( m_pathFile.c_str() );

	if(inputFile)
	{
		for(int i=1; i<=numberLine;i++)
		{
			char buf[80];
			
			inputFile.getline( buf, 80, '\n' );
			std::string line = buf;

			if( !firstLine )
			{
				if(line.substr(0,1) == "!") //header
				{
					if( firstHeader )
					{
						firstHeader = false;
						header = line;
					}
					else
					{	
						values = oss.str();
						BlocDataPtr blocData	= BlocDataPtr(new BlocData());
						blocData->m_stringVal	= values;
						blocData->m_blocFooter	= footer;
						blocData->m_blocHeader	= header;
						m_vBlocData.push_back(blocData);
						oss.str("");
						header = line;
					}
				}
				else if( line.substr(0,1) == "*" ) //footer
				{
					footer = line;	
				}
				else if( line != "" ) // Data values max
				{
					oss << line;
				}
				
				if ( i == numberLine ) //last row
				{
					values = oss.str();
					BlocDataPtr blocData	= BlocDataPtr(new BlocData());
					blocData->m_stringVal	= values;
					blocData->m_blocFooter	= footer;
					blocData->m_blocHeader	= header;
					m_vBlocData.push_back(blocData);
					oss.str("");
				}

			}
			else
			{
				firstLine = false;

				if(line.length())
				{
					throw ErrorType("\nXilogFile::readFile. Unexpected First Line !!");
				}
			}
		}
	}
	else
		throw ErrorType("\nXilogFile::readFile. Cant open file");
}
/////////// Decode Data File //////////////////////////////////////////////
void FileLogData::decode()
{
	size_t size = m_vBlocData.size();

	for(size_t j=0; j<size; j++)
	{
		BlocData blocData = *m_vBlocData[j];

		if( blocData.m_blocFooter.length() != 0 )
		{
			decodeBlocFooter(blocData.m_blocFooter, blocData.m_footer);
		}

		if( blocData.m_blocHeader.length() != 0 )
		{
			BlocHeader header;
			decodeBlocHeader(blocData.m_blocHeader, blocData.m_header);
		}

		if( blocData.m_stringVal.length() != 0 &&  (blocData.m_stringVal.length() % 3) == 0)
		{
			blocData.m_vValues = decodeDataVal(blocData.m_stringVal);
		}

		*m_vBlocData[j] = blocData;
	}
}
///////////////////// Bloc Header /////////////////////////////////////////////////
bool FileLogData::decodeBlocHeader(std::string header, BlocHeader &bloc)
{
	std::vector<std::string> fields;

	DevIOIEVTInterface::global().tokenize( fields, header, ",");

	size_t vSize = fields.size();

	if(vSize != 6 )
		throw ErrorType("\nXilogFile::Header. Unknown Format");

	bloc.m_numChannel			= fields[0].substr(1);
	bloc.m_time					= getTime(fields[1], fields[2]);
	bloc.m_logingInterval		= atoi(fields[3].c_str());
	bloc.m_channelDescription	= getAdrDescription(atoi(fields[4].c_str()));
	bloc.m_unit					= getUnitDescription(atoi(fields[5].c_str()));
	return true;
}
// /////////////////////// Bloc Footer Midnight /////////////////////////////////////
bool FileLogData::decodeBlocFooter(std::string footer, BlocFooter &bloc)
{
	std::vector<std::string> fields;
	bloc.m_bDigital = false;
	DevIOIEVTInterface::global().tokenize( fields, footer, ",");

	size_t vSize = fields.size();

	if(vSize != 6 && vSize != 4 )
		throw ErrorType("\nXilogFile::Footer. Unknown Format");

	///Min
	bloc.m_timeMin	= fields[0].substr(1).c_str();

	if(fields[1].length() !=0 )
		bloc.m_valMin = atof(fields[1].c_str());
	else
		bloc.m_valMin = std::numeric_limits<double>::max();

	//Max
	bloc.m_timeMax	= fields[2].c_str();

	if(fields[3].length() !=0 )
		bloc.m_valMax	= atof(fields[3].c_str());
	else
		bloc.m_valMax = std::numeric_limits<double>::max();

	//TOT
	if(vSize == 6 )
	{
		bloc.m_bDigital		 = true;
		bloc.m_totaliser	 = atof(fields[4].c_str());
		bloc.m_unitTotaliser = getUnitDescriptionTot(atoi(fields[5].c_str()));
	}
	return true;
}
//////////////////// Decode Values ///////////////////////////////////////////
std::vector<double> FileLogData::decodeDataVal(std::string stringValue)
{
	std::vector<double> vValues;

	while(stringValue.length() >=3)
	{
		double valuePhysique = 0;

		union
		{
			unsigned long temp;
			Value value;
		}ThreeByte;

		ThreeByte.temp = 0;
		std::string encodedValue = characterToValue(stringValue.substr(0,3));
		stringValue = stringValue.substr(3);

	    if( encodedValue.length() == 3 )
		{
			ThreeByte.temp = (ThreeByte.temp ) | (unsigned long)(encodedValue[0]) << 14;
			ThreeByte.temp = (ThreeByte.temp ) | (unsigned long)(encodedValue[1]) << 7;
			ThreeByte.temp = (ThreeByte.temp ) | (unsigned long)(encodedValue[2]);

			unsigned short exponent = (ThreeByte.value.exponent1) | ( ThreeByte.value.exponent2 << 2 );
			unsigned short fraction = ThreeByte.value.fraction;
			short signe = 1;

			if ( ThreeByte.value.sign )
				signe = -1;

			if( exponent >= 1 && exponent <=62 )
			{
				valuePhysique = (1 + fraction/(double)16384)*pow(2,exponent-31)*signe;
				vValues.push_back(valuePhysique);
			}
			else if ( exponent == 0 )
			{
				valuePhysique = (fraction/(double)16384)*pow(2,-30)*signe;
				vValues.push_back(valuePhysique);
			}
			else if(( exponent == 63 &&  fraction == 0) )
			{
				valuePhysique = std::numeric_limits<double>::min();
				vValues.push_back(valuePhysique);
			}
			else if( exponent == 63 )
			{
				valuePhysique = std::numeric_limits<double>::max();
				vValues.push_back(valuePhysique);
			}
			else
			{
				throw ErrorType("decodeDataVal :: Incorrect value in file" );
			}
		}
		else
		{
			throw ErrorType("decodeDataVal :: Incorrect number of character in file" );
		}
	}
	return vValues;
}

//////////////// Convert Character to Value ////////////////////////////////////////////
std::string FileLogData::characterToValue(std::string string)
{
	std::ostringstream oss;
	unsigned char* pChar = reinterpret_cast<unsigned char*>(const_cast<char*>(string.c_str()));
	int i = 2;

	if( string.length() == 3 )
	{
		while(i>=0 && pChar[i] != '\0')
		{
			unsigned char cTemp = 0x00;

			if(pChar[i] < 112 && pChar[i] >=48 )
			{
				cTemp = pChar[i] - 48;
				oss << cTemp;
			}
			else if( pChar[i] >= 176 )
			{
				cTemp = pChar[i] + 64 - 176;
				oss << cTemp;
			}
			else
			{
				throw ErrorType("characterToValue :: Unknown character !!" );
				return "";
			}
			i--;
		}
		return oss.str();
	}
	else
	{
		throw ErrorType("characterToValue :: Incorrect number of character in file" );
		return "";
	}
}

////////////////////////////////    TRACE       //////////////////////////////////////////////
void FileLogData::trace() const
{
	size_t size = m_vBlocData.size();

	for(size_t i=0; i<size; i++ )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n \n  *************************************\t BLOC DATA %i\t **********************************************") %(i+1);
		if(m_vBlocData[i]->m_blocHeader.length() != 0)
			traceHeader(m_vBlocData[i]->m_header);

		if(m_vBlocData[i]->m_blocFooter.length() != 0 )
		{
			if( m_vBlocData[i]->m_footer.m_bDigital )
				traceFooterDigital(m_vBlocData[i]->m_footer, m_vBlocData[i]->m_header.m_time);
			else
				traceFooterAnalog(m_vBlocData[i]->m_footer, m_vBlocData[i]->m_header.m_time);
		}

		traceValues(m_vBlocData[i]->m_vValues, m_vBlocData[i]->m_header.m_time, m_vBlocData[i]->m_header.m_logingInterval);
	}
}

void FileLogData::traceHeader(BlocHeader &bloc) const
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n +++++++++++++++++++++++++++ Data Header +++++++++++++++++++++++++++");
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Channel Id: %s \t\t\t Channel Description: %s \t Unit: %s ") %bloc.m_numChannel %bloc.m_channelDescription %bloc.m_unit;
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Data Date Time: %s \t Loging Interval Index: %i") %getDate(bloc.m_time) %bloc.m_logingInterval;
}

void FileLogData::traceFooterAnalog(BlocFooter &bloc, unsigned long startTime) const
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n +++++++++++++++++++++++++++ Data Footer +++++++++++++++++++++++++++");
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Min Day: %d \t at \t %s") %bloc.m_valMin %getDate(getTime2(startTime, bloc.m_timeMin));
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Max Day: %d \t at \t %s") %bloc.m_valMax %getDate(getTime2(startTime, bloc.m_timeMin));
}
void FileLogData::traceFooterDigital(BlocFooter &bloc, unsigned long startTime) const
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n +++++++++++++++++++++++++++ Data Footer +++++++++++++++++++++++++++");
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Min Day: %d \t at \t %s") %bloc.m_valMin %getDate(getTime2(startTime, bloc.m_timeMin));
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Max Day: %d \t at \t %s") %bloc.m_valMax %getDate(getTime2(startTime, bloc.m_timeMin));
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Totaliser: %d %s") %bloc.m_totaliser %bloc.m_unitTotaliser;
}

void FileLogData::traceValues(std::vector<double> &vValues, unsigned long startTime, unsigned short logInterval) const
{
	size_t size = vValues.size();
	_DEVIO_TIME devioTime;
	memset(&devioTime,0,sizeof(_DEVIO_TIME));
	devioTime.ulTimeT = startTime;

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n +++++++++++++++++++++++++++ %i Values +++++++++++++++++++++++++++") %size;

	for(size_t i=0; i<size; i++ )
	{
		getIntervalLoging(devioTime, logInterval);
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n %s \t Value %i:\t %d") %getDate(devioTime.ulTimeT) %i %vValues[i];
	}
}

//////////////////////// Send History /////////////////////////////////////////////
void FileLogData::unsolicitedSendHistory(std::string &equipmentAddress)
{
	DEVIO_SRV_HISTORICAL histoRecord;
	_DEVIO_HISTO_RECORD sRecord;
	HANDLE historicalHandle;
	std::string callAdr="";
	std::ostringstream oss;

	memset(&histoRecord,0,sizeof(histoRecord));
	
	strcpy((PSZ)histoRecord.aucEquipmentCallAddress, callAdr.c_str() );
	strcpy((PSZ)histoRecord.sHistorical.aucDirFileEquipment, ADR_HISTO);
	strcpy((PSZ)histoRecord.aucBlocAddress, ADR_BLOC_HISTO);
	strcpy((PSZ)histoRecord.aucEquipmentAddress, equipmentAddress.c_str());
	histoRecord.hEquipmentHandle = DEVIO_NO_HANDLE;
	histoRecord.hHandle = DEVIO_NO_HANDLE;

	DevIOStartHistoricalRecord(&histoRecord, &historicalHandle);

	if(historicalHandle)
	{
		for(size_t i=0; i<m_vBlocData.size(); i++ )
		{
			BlocDataPtr bloc = m_vBlocData[i];

			if(bloc->m_blocHeader.length() != 0) //Header existe
			{
				if( bloc->m_stringVal.length() != 0)
				{
					_DEVIO_TIME devioTime;

					memset(&devioTime,0,sizeof(_DEVIO_TIME));
					memset(&sRecord,0,sizeof(sRecord));

					devioTime.ulTimeT = bloc->m_header.m_time;
					strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), bloc->m_header.m_numChannel.c_str());
					strcpy((PSZ)sRecord.aucBlocAddress, ADR_BLOC_MESURE);
					sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
					sRecord.usObjectType = DEVIO_DATA_DOUBLE;

					for(size_t j=0; j<bloc->m_vValues.size(); j++ )
					{
						getIntervalLoging(devioTime, bloc->m_header.m_logingInterval);	

						if( bloc->m_vValues[j]== std::numeric_limits<double>::max() )
						{
							sRecord.usState = DEVIO_NO_DATA;
						}
						else if( bloc->m_vValues[j] == std::numeric_limits<double>::min() )
						{
							sRecord.usState = DEVIO_NO_OK;
						}
						else
						{
							sRecord.sValue.d = bloc->m_vValues[j];
							sRecord.usState = DEVIO_OK;
						}

						sRecord.sTime.ulTimeT = devioTime.ulTimeT;
						sRecord.sTime.usMs = devioTime.usMs;
						DevIOSetHistoricalRecord(historicalHandle,sRecord);
					}
				}

				if( bloc->m_blocFooter.length() != 0 ) // Le footer existe
				{
					memset(&sRecord,0,sizeof(sRecord));
					std::ostringstream oss;

					strcpy((PSZ)sRecord.aucBlocAddress, ADR_BLOC_MESURE);
					sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
					sRecord.usObjectType = DEVIO_DATA_DOUBLE;

					oss << bloc->m_header.m_numChannel << "_DAY_MAX";
					strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), oss.str().c_str());
					sRecord.sValue.d = bloc->m_footer.m_valMax;
					sRecord.usState = (sRecord.sValue.d == std::numeric_limits<double>::max())? DEVIO_NO_DATA : DEVIO_OK;
					sRecord.sTime.ulTimeT = getTime2(bloc->m_header.m_time, bloc->m_footer.m_timeMax);
					DevIOSetHistoricalRecord(historicalHandle,sRecord);

					oss.str("");
					oss << bloc->m_header.m_numChannel << "_DAY_MIN";
					strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), oss.str().c_str());
					sRecord.sValue.d = bloc->m_footer.m_valMin;
					sRecord.usState = (sRecord.sValue.d == std::numeric_limits<double>::max())? DEVIO_NO_DATA : DEVIO_OK;
					sRecord.sTime.ulTimeT = getTime2(bloc->m_header.m_time, bloc->m_footer.m_timeMin);
					DevIOSetHistoricalRecord(historicalHandle,sRecord);

					if( bloc->m_footer.m_bDigital ) // Footer Digitale
					{
						oss.str("");
						oss << bloc->m_header.m_numChannel << "_DAY_TOT";
						strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), oss.str().c_str());
						sRecord.sValue.d = bloc->m_footer.m_totaliser;
						sRecord.usState = (sRecord.sValue.d == std::numeric_limits<double>::max())? DEVIO_NO_DATA : DEVIO_OK;
						sRecord.sTime.ulTimeT = getMidnightTime(bloc->m_header.m_time);
						DevIOSetHistoricalRecord(historicalHandle,sRecord);
					}
				}
			}
		}
		
		DevIOStopHistoricalRecord(historicalHandle,DEVIO_OK);
	}
	else
	{
		DevIOStopHistoricalRecord(historicalHandle,DEVIO_NO_OK);
		throw ErrorHisto("\n FileLogData::unsolicitedSendHistory. Error. DevIOStartHistoricalRecord");
	}
}
//****************************************************************************************************************
void FileAlarm::readFile()
{
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nProcess Reading Xilog Alarm file: %s", m_pathFile.c_str());

	std::ifstream inputFile( m_pathFile.c_str() );

	if(inputFile)
	{	
		char buf[80];
		
		inputFile.getline( buf, 80, '\n' );
		m_lineAlarm = buf;
		return;
	}
	else
		throw ErrorType("\nXilogFileAlarm::readFile. Cant open file");
}
////////////// Decode File Alarm ///////////////////////////////////////////////////////////////
void FileAlarm::decode()
{
	std::vector<std::string> Field;	
	
	if( m_lineAlarm.substr(0,7) == "dALARM=" )
	{
		m_alarmClear = false;
		m_lineAlarm  = m_lineAlarm.substr(7);
		DevIOIEVTInterface::global().tokenize(Field, m_lineAlarm, ",");

		if( Field.size() == 8)
		{	
			m_dataAddress		= Field[3];
			m_dataVal			= atof(Field[6].c_str());
			m_unit				= Field[7];
			m_channelDescrip	= Field[4];
			m_state				= Field[5];
			m_time				= getTime(Field[0], Field[1]);
			setDataAddress(Field[3], Field[5]);
		}	
	}
	else if( m_lineAlarm.substr(0,8) == "dALMCLR=" )
	{
		m_alarmClear = true;
		m_lineAlarm = m_lineAlarm.substr(8);
		DevIOIEVTInterface::global().tokenize(Field, m_lineAlarm, ",");

		if( Field.size() == 8)
		{
			m_dataAddress		= Field[3];
			m_dataVal			= atof(Field[6].c_str());
			m_unit				= Field[7];
			m_channelDescrip	= Field[4];
			m_state				= Field[5];
			m_time				= getTime(Field[0], Field[1]);
			setDataAddress(Field[3], Field[5]);
		}
	}
	else
	{
		throw ErrorType("FileAlarmXilog::Unknown");
	}
}
////////////////////////////////////////////////////////////////////////////////////
void FileAlarm::setDataAddress(std::string &channel, std::string &threshold)
{
	if(UpperCase(threshold) == "LOW" || UpperCase(threshold) == "BAS")
	{
		m_alarm = FileAlarm::lowThreshold;
		m_dataAlarmAddress = m_dataAddress;
		m_dataAlarmAddress += "_";
		m_dataAlarmAddress += "min";
	}
	else if( UpperCase(threshold) == "HIGH" || UpperCase(threshold) == "HAUT")
	{
		m_alarm = FileAlarm::highThreshold;
		m_dataAlarmAddress = m_dataAddress;
		m_dataAlarmAddress += "_";
		m_dataAlarmAddress += "max";
	}
	else
	{
		throw ErrorType("FileAlarmXilog:: Format threshold unknown !");
	}
}
////////////////// Trace //////////////////////////////////////////////////////////////////////////////////
void FileAlarm::trace() const
{
	if( m_alarmClear )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n \n ***************************\t File Alarm Clear\t ***************************");
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n \n ***************************\t File Alarm\t ***************************");
	}
		
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Channel ID = %s \t\t\t Channel Description = %s \t Units = %s" ) %m_dataAddress %m_channelDescrip %m_unit;
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Time Alarm = %s \t State Alarm = %s  \t\t\t Value = %f ") %getDate(m_time) %m_state %m_dataVal;
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n ***************************************************************************************");
}

void FileAlarm::unsolicitedSendHistory(std::string &equipmentAddress)
{
	DEVIO_SRV_HISTORICAL histoRecord;
	_DEVIO_HISTO_RECORD sRecord;
	HANDLE historicalHandle;
	std::string callAdr="";
	
	memset(&histoRecord,0,sizeof(histoRecord));
	
	strcpy( (PSZ)histoRecord.aucEquipmentCallAddress, callAdr.c_str() );
	strcpy( (PSZ)histoRecord.sHistorical.aucDirFileEquipment, ADR_HISTO );
	strcpy( (PSZ)histoRecord.aucBlocAddress, ADR_BLOC_HISTO );
	strcpy( (PSZ)histoRecord.aucEquipmentAddress, equipmentAddress.c_str() );
	histoRecord.hEquipmentHandle = DEVIO_NO_HANDLE;
	histoRecord.hHandle = DEVIO_NO_HANDLE;

	DevIOStartHistoricalRecord(&histoRecord, &historicalHandle);

	if(historicalHandle)
	{
		memset(&sRecord,0,sizeof(sRecord));

		strcpy((PSZ)sRecord.aucBlocAddress, ADR_BLOC_MESURE);
		strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), m_dataAlarmAddress.c_str());
		sRecord.usObjectType	= DEVIO_DATA_BOOL;
		sRecord.sTime.ulTimeT	= m_time;
		sRecord.usState	= DEVIO_OK;

		if( m_alarmClear )
			sRecord.sValue.b = false;
		else
			sRecord.sValue.b = true;;
		
		DevIOSetHistoricalRecord(historicalHandle,sRecord);

		strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), m_dataAddress.c_str());
		sRecord.usObjectType	= DEVIO_DATA_DOUBLE;
		sRecord.sValue.d = m_dataVal;
		DevIOSetHistoricalRecord(historicalHandle,sRecord);
	}
	else
	{
		DevIOStopHistoricalRecord(historicalHandle,DEVIO_NO_OK);
		throw ErrorHisto("\n FileLogData::unsolicitedSendHistory. Error. DevIOStartHistoricalRecord");
	}

	DevIOStopHistoricalRecord(historicalHandle,DEVIO_OK);
}

//--------------------------------------------------------------------------------------------------------
// DevIOIEVTActionConnect class
//-----------------------------------------------------------------------------
DevIOIEVTActionFileXilog::DevIOIEVTActionFileXilog( std::string xilogFile, std::string &equipmentAdresse, bool typeFile )
	: m_xilogPathFile( xilogFile ),
	  m_equipmentAdress( equipmentAdresse),
	  m_active( TRUE ),
	  m_typeFile(typeFile)
{
}

BOOL DevIOIEVTActionFileXilog::active()
{
	return m_active;	
}

VOID DevIOIEVTActionFileXilog::start (DevIOIEVTEquipment & equipment )
{
	equipment.connected( TRUE );
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\n Process Xilog file: %s", m_xilogPathFile.c_str());

	try
	{
		if( !m_typeFile )
		{
			m_xilogFile = XilogFilePtr(new FileLogData(m_xilogPathFile));
		}
		else
		{
			m_xilogFile = XilogFilePtr(new FileAlarm(m_xilogPathFile));
		}
		
		if( m_xilogFile.get() )
		{

			m_xilogFile->readFile();
			m_xilogFile->decode();
			m_xilogFile->trace();
			m_xilogFile->unsolicitedSendHistory(m_equipmentAdress);
			renameFile(EXT_END);
		}
		else
			throw ErrorType("\n FileLogData::Allocation Error");

		m_active =FALSE;
	}
	catch( ErrorEndOfPdu &e )
	{
		m_active =FALSE;
		renameFile(EXT_ERROR);
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n %s of File-XILOG : %s") % e %m_xilogPathFile;
	}
	catch( ErrorType &e)
	{
		m_active =FALSE;
		renameFile(EXT_ERROR);
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n %s of File-XILOG : %s") % e %m_xilogPathFile;
	}
	catch( ErrorHisto &e)
	{
		m_active =FALSE;
		renameFile(EXT_ERROR);
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n %s of File-XILOG : %s") % e %m_xilogPathFile;
	}
	catch( ... )
	{
		m_active =FALSE;
		renameFile(EXT_ERROR);
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ProcessDecodingFile-XILOG:: Error : %s !!") %m_xilogPathFile;
	}
}

///******************** RENAME FILE Xilog *********************************************************************************
void DevIOIEVTActionFileXilog::renameFile(std::string extension)
{
	std::string renameFile;
	renameFile = m_xilogPathFile;
	renameFile.erase( m_xilogPathFile.length() - strlen( EXT_BUSY ));
	renameFile += extension;

	if(!MoveFileEx(m_xilogPathFile.c_str(), renameFile.c_str(), MOVEFILE_REPLACE_EXISTING))
		DevIOScreenMsg( DEVIO_SCR_RED, "\n Error rename file Xilog: %s -> %s", m_xilogPathFile.c_str(), renameFile.c_str() );
	else
	{
		if( extension == EXT_END )
			DevIOScreenMsg( DEVIO_SCR_GREEN, "\n Rename file Xilog: %s -> %s", m_xilogPathFile.c_str(), renameFile.c_str() );
		else
			DevIOScreenMsg( DEVIO_SCR_BLACK, "\n Rename file Xilog: %s -> %s", m_xilogPathFile.c_str(), renameFile.c_str() );
	}
}

// ************************ PRCESS EVENT ***************************************
VOID DevIOIEVTActionFileXilog::processEvent( DevIOIEVTEquipment & equipment )
{
	m_active =FALSE;
}

}}