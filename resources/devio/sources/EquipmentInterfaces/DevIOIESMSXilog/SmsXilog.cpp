#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4251)
#endif

#define NOMINMAX
#include <windows.h>

#include "DevIOKitTrace.h"
#include "SmsXilog.h"
#include "interface.h"
#include "pduIterator.h"
#include <math.h>
#include <time.h>

namespace DevIO { namespace IESMS {

//***********				Fonctions Statics		 *******************************************************
static std::string getDate(const time_t &t)
{
	time_t time = t;
	struct tm * dt;
	char buf[30];
	dt = localtime(&time);
	strftime(buf, sizeof(buf), "%c", dt);
	return buf;
}
static std::string UpperCase(std::string instring)
{
	std::string::iterator it;
	for ( it = instring.begin();it!=instring.end();it++)
	{
		*it = toupper( *it );
	}
	return instring;
}
static void signe(short numBit, short &val)
{
	switch(numBit)
	{
	case 5:
		if(val&0x10)
		{
			val^=0x10;
			val^=0xFFF0;
		}
		break;
	case 11:
		if(val&0x400)
		{
			val^=0x400;
			val^=0xFC00;
		}
		break;
	default:
		break;
	}
}
static std::string getTypeAddress(short type)
{
	std::string typChannel;

	switch(type)
	{
	case eDescriptionFlow:
	case eDescriptionVolume:
	case eDescriptionEnergy:
	case eDescriptionPower:
		return"D";
		break;

	case eDescriptionPressure:
	case eDescriptionDepth:
	case eDescriptionChlorine:
	case eDescriptionColour:
	case eDescriptionTurbidity:
	case eDescriptionTemperature:
	case eDescriptionRainfall:
	case eDescriptionConductivity:
	case eDescriptionREDOX:
	case eDescriptionPH:
	case eDescriptionDissolvedOxygen:
	case eDescriptionHeight:
	case eDescriptionChangeofState:
	case eDescriptionVelocity:
		return"A";
		break;
	default:			
		throw ErrorEndOfPdu("getAddress. Unknown Description" );
		break;			
	}
	return "";
}

///////////////////////////////////////////////
static std::string getAdrDescription(short type)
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
		throw ErrorEndOfPdu("getAdrHisto. Unknown Description" );
		break;			
	}
}
///////////////////////////////////////////////
static std::string getUnitDescription(short type)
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
		throw ErrorEndOfPdu("getUnitDescription. Unknown Description %i" ) %type;
	}
}
///////////////////////////////////////////////////
static std::string getUnitDescriptionF2F3(short type)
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
//////////////////////////////////////////////////
static long convert2BitEndian(unsigned long in)
{
	unsigned long out;
	char *p_in = (char *) &in;
	char *p_out = (char *) &out;
	p_out[0] = p_in[1];
	p_out[1] = p_in[0];
	return out;	
}
//////////////////////////////////////////////////
static long convert4BitEndian(unsigned long in)
{
	unsigned long out;
	char *p_in = (char *) &in;
	char *p_out = (char *) &out;
	p_out[0] = p_in[3];
	p_out[1] = p_in[2];
	p_out[2] = p_in[1];
	p_out[3] = p_in[0];
	return out;	
}

///////////////////////////////////////////////////////
static unsigned int getIntervalF0(unsigned short val)
{
	//0: 15 minutes (default)
	if(val==0)
		return 15*60;
	// – 59: 1 – 59 seconds
	else if(val>=1 && val<=59)
		return val;
	//60 – 177: 1 to 59.5 minutes (in half minute steps)
	else if(val>=60 && val<=177)
		return ((val-58)/2)*60;
	//178 – 223: 1 to 23.5 hours (in half hour steps)
	else if(val>=178 && val<= 223)
		return ((val-176)/2)*3600;
	//224 – 255: 1 to 32 days
	else if(val>=224 && val<=255)
		return (val-223)*86400;
	else
		throw ErrorEndOfPdu("getIntervalF0. interval Error" );
}
//*********************************************************************************************************************************************


//*********************** Entete 11 bits ******************************
void enTete11Bit::decodePdu( PduIterator &pdu )
{
	try
	{
		pdu.get(m_mois, 4);
		//pf 3 bits 
		pdu.get(m_jour, 3);
		//data timestamp hour
		pdu.get(m_heureData, 5);
		unsigned short tmp;
		//sim changé
		pdu.get(tmp, 1);
		m_SIMChange = tmp == 0 ? false:true;
		//Msg timestamp hour
		pdu.get(m_heureMsg, 5);
		//pF 2 bits	
		pdu.get(tmp, 2);
		tmp <<= 3;
		m_jour += tmp;
		//ls 3 bits data offset
		pdu.get(m_BlockOffset, 3);
		//Exponent
		pdu.get(m_BlockExponent, 5);
		//ms 8 bits data offset
		pdu.get(tmp, 8);
		tmp <<= 3;
		m_BlockOffset += tmp;

		//add msg 1
		pdu.get(m_addMsgData1, 8);
		//add msg 2
		pdu.get(m_addMsgData2, 8);
		//add msg 3
		pdu.get(m_addMsgData3, 8);

		signe(5, m_BlockExponent);
		signe(11, m_BlockOffset);
		setTimeStart();
		setChannelIdAndUnit();
	}
	catch( ErrorEndOfPdu )
	{
		throw ErrorEndOfPdu("enTete11Bit::decodePdu. End Pdu Error" );
	}
}

void enTete11Bit::setTimeStart()
{
	struct tm sTime,*tmp;
	time_t t; time(&t);
	tmp=localtime(&t);

	memset( &sTime, 0, sizeof( tm ));
	sTime.tm_year	= tmp->tm_year;
	sTime.tm_mon	= m_mois -1;
	sTime.tm_mday	= m_jour;
	sTime.tm_hour	= m_heureData;
	sTime.tm_min	= 0;
	sTime.tm_isdst	= -1;
	m_timeStart = static_cast<unsigned long>(mktime( &sTime ));
}

void enTete11Bit::setLogInterval()
{
	if( m_typeMsg == 1 || m_typeMsg == 7 || m_typeMsg == 8 || m_typeMsg == 9 )
	{
		m_logInterval = m_addMsgData3 == 0 ? 15*60 : getIntervalF0(m_addMsgData3);
	}
	else
	{
		m_logInterval = 15*60;
	}
}

void enTete11Bit::setChannelIdAndUnit() // A verifier !!!!!!!!!!!!!!!!!!!!!!! Pas suuuuurr
{
	switch(m_typeMsg)
	{
	case 3:
	case 5:
		m_channelId = ADR_D1A;
		m_units = U_LITRES_PAR_S;
		break;
	case 4:
	case 6:
		m_channelId = ADR_A1;
		m_units = "Metres of water" ;
		break;
	case 11:
	case 13:
		m_channelId = ADR_D2A;
		m_units = U_LITRES_PAR_S;
		break;
	case 12:
	case 14:
		m_channelId = ADR_A1;
		m_units = "Metres of water";
		break;
	case 1:
	case 7:
		{
			if( getTypeAddress(m_addMsgData1) == "D" )
			{
				m_channelId = ADR_D1A;
			}
			else if( getTypeAddress(m_addMsgData1) == "A" )
			{
				m_channelId = ADR_A1;
			}
			m_units = getUnitDescription(m_addMsgData2);
		}
		break;
	case 8:
	case 9:
		{
			if( getTypeAddress(m_addMsgData1) == "D" )
			{
				m_channelId = ADR_D2A;
			}
			else if( getTypeAddress(m_addMsgData1) == "A" )
			{
				m_channelId = ADR_A2;
			}
			m_units = getUnitDescription(m_addMsgData2);
		}
		break;

	default:
		break;
	}
}



//********* Trace Entet 11 *******************************

void enTete11Bit::trace( )
{		
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Month:%i \t Day:%i \t Hour:%i \t Time Transmission:%i \n SIMChange:%i  \n Offset:%i \t Exponent:%i \n AddMsg1:%i _t addMsg2:%i \t addMsg3:%i") 
											%m_mois %m_jour %m_heureData %m_heureMsg %m_SIMChange %m_BlockOffset %m_BlockExponent %m_addMsgData1 %m_addMsgData2 %m_addMsgData3;
}

//********* Trace Entet 11 Générique *******************************
void enTete11BitGen::trace()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n ******************** Entête 11 bits Generique ************************************");
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Channel Id : %s\tChannel Description:%s \t Unit:%s \t Log Interval: %i") %m_channelId %getAdrDescription(m_addMsgData1) %m_units %m_logInterval;

	enTete11Bit::trace();
}
//********* Trace Entet 11 Débit *******************************

void enTete11BitDebit::trace()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n ******************** Entête 11 bits Flow ************************************");
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Channel Id : %s \t Channel Description: Flow \t Unit: Litres par sec \t Log Interval:%i sec") %m_channelId %m_logInterval;

	enTete11Bit::trace();
}
//********* Trace Entet 11 Pression *******************************

void enTete11BitPression::trace()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n ******************** Entête 11 bits Pressure ************************************");
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Channel Id : %s \t Channel Description: Pressure \t Unit: Metres of water \t Log Interval:%i sec")%m_channelId  %m_logInterval;

	enTete11Bit::trace();

	enTete11Bit::trace();
}

// ******************* Entete Message 10 *************************************
void enTeteCommunF0F1F2F3::setTimeStart()
{
	struct tm sTime;
	unsigned long ulTime = 0;

	memset( &sTime, 0, sizeof( tm ));
	//sec jusqu'à 0:0:0 1/1/2000
	sTime.tm_year = 100;
	sTime.tm_mday = 1;
	sTime.tm_isdst = -1;
	
	ulTime  = static_cast<unsigned long>(mktime( &sTime ));
	ulTime += static_cast<unsigned long>(convert4BitEndian(m_timeData));

	m_devStartTime.ulTimeT = ulTime;
}

void enTeteCommunF0F1F2F3::setTimeTransmission()
{
	struct tm sTime,*tmp;
	time_t t; time(&t);
	tmp=localtime(&t);

	memset( &sTime, 0, sizeof( tm ));
	sTime.tm_year	= tmp->tm_year;
	sTime.tm_mon	= tmp->tm_mon;
	sTime.tm_mday	= tmp->tm_mday;
	sTime.tm_hour	= 0;
	sTime.tm_min	= 0;
	sTime.tm_isdst	= -1;
	m_timeTransmission += static_cast<unsigned long>(mktime( &sTime ));
	m_timeTransmission += static_cast<unsigned long>(convert2BitEndian(m_heureMsg));

	if(m_amPm)
		m_timeTransmission += 12*3600;
}

//************  Get Channel **********************
void enTeteCommunF0F1F2F3::decodeNumChannel()
{
	switch(m_numChan)
	{
	case 1:
		m_channelId = ADR_D1A;
		break;
	case 33:
		m_channelId = ADR_D1B;
		break;
	case 2:
		m_channelId = ADR_D2A;
		break;
	case 34:
		m_channelId = ADR_D2B;
		break;
	case 65:
		m_channelId = ADR_A1;
		break;
	case 66:
		m_channelId = ADR_A2;
		break;
	case 67:
		m_channelId = ADR_A3;
		break;
	case 68:
		m_channelId = ADR_A4;
		break;
	case 69:
		m_channelId = ADR_A5;
		break;
	case 70:
		m_channelId = ADR_A6;
		break;
	case 71:
		m_channelId = ADR_A7;
		break;
	case 9:
		m_channelId = ADR_TOT_D1A;
		break;
	case 41:
		m_channelId = ADR_TOT_D1B;
		break;
	case 10:
		m_channelId = ADR_TOT_D2A;
		break;
	case 42:
		m_channelId = ADR_TOT_D2B;
		break;
	default:
		throw ErrorEndOfPdu("decodeNumChannel. Unknown Channel!!" );
		break;
	}

}

void enTeteCommunF0F1F2F3::getIntervalF0( _DEVIO_TIME & devioTime, const unsigned int &interval )
{		//0: 15 minutes (default)
	if(interval==0)
		devioTime.ulTimeT += 15*60;
	// – 59: 1 – 59 seconds
	else if(interval>=1 && interval<=59)
		devioTime.ulTimeT += interval;
	//60 – 177: 1 to 59.5 minutes (in half minute steps)
	else if(interval>=60 && interval<=177)
		devioTime.ulTimeT += ((interval-58)/2)*60;
	//178 – 223: 1 to 23.5 hours (in half hour steps)
	else if(interval>=178 && interval<= 223)
		devioTime.ulTimeT += ((interval-176)/2)*3600;
	//224 – 255: 1 to 32 days
	else if(interval>=224 && interval<=255)
		devioTime.ulTimeT += (interval-223)*86400;
	else
		throw ErrorEndOfPdu("getIntervalF0. interval Error" );
}
//////////////////////////////////////////////////////////////////////////////////////////////////////
void enTeteCommunF0F1F2F3::getIntervalF1F2F3( _DEVIO_TIME & devioTime, const unsigned int &interval )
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
		break;
	}
}

//********************** Decode Entete F0 F2 ********************************************************************************************
void enTeteF0F2::decodePdu( PduIterator &pdu )
{
	try
	{
		pdu.get(m_numChan, 8);

		if(m_typeCode == 0)
			pdu.get(m_heureMsg, 16);

		pdu.get(m_timeData, 32);
		

		if(m_typeCode == 0)
		{
			pdu.get(m_channelDescrip, 8);
			pdu.get(m_unitEnum, 8);
			pdu.get(m_logIntervalEnum, 8);

			unsigned short tmp;
			pdu.get(tmp, 8);
			m_SIMChange = (tmp & 0x01) ? true : false;
			m_updateOrResponse = (tmp & 0x02) ? true : false;
			m_amPm = (tmp & 0x04) ? true : false;
			setTimeTransmission();
		}
		else
		{
			pdu.get(m_logIntervalEnum, 8);
			pdu.get(m_channelDescrip, 8);
			pdu.get(m_unitEnum, 8);
			pdu.decal(24);
		}

		decodeNumChannel();
		setTimeStart();
	}
	catch( ErrorEndOfPdu )
	{
		throw ErrorEndOfPdu("setTimeStart::decodePdu. Error End Pdu" );
	}
}
/////////////////////////////////////////////
void enTeteF0F2::trace()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n ************************** Data Header F%i 10bits ***************************") %m_typeCode;
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Data Date Time: %s") %getDate(m_devStartTime.ulTimeT);
	if( m_typeCode == 0 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\t Message Date Time: %s") %getDate(m_timeTransmission);
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Channel: %s \t Channel Description : %s \t Unit : %s") %m_channelId %getAdrDescription(m_channelDescrip)
																									  %getUnitDescription(m_unitEnum);
	_DEVIO_TIME devioTime;
	memset(&devioTime,0,sizeof(_DEVIO_TIME));

	if( m_typeCode == 0 )
	{
		getIntervalF0(devioTime, m_logIntervalEnum);
	}
	else
	{
		getIntervalF1F2F3(devioTime, m_logIntervalEnum);
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Interval log Seconds:%i \t Milli-seconds:%i") %devioTime.ulTimeT %devioTime.usMs;
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n ****************************************************************************");

}


//********************** Decode Entete F3 ********************************************************************************************
void enTeteF1F3::decodePdu( PduIterator &pdu )
{
	try
	{
		pdu.get(m_numChan, 8);

		if(m_typeCode == 1)
		{
			pdu.get(m_heureMsg, 16);

			unsigned short byte = 0;
			unsigned long tot = 0;
			tot = 0;
			pdu.get(byte,8);
			tot = byte;
			tot <<= 8;
			pdu.get(byte,8);
			tot += byte;
			tot <<= 8;
			pdu.get(byte,8);
			tot += byte;

			m_totaliser = tot;
			m_unitVolumEnum = 8;
			m_flowUnitEnum = 1;
			m_logIntervalEnum = 14; // 15 minutes
	
			unsigned short tmp = 0;
			pdu.get(tmp, 8);
			m_SIMChange = (tmp & 0x01) ? true : false;
			m_updateOrResponse = (tmp & 0x02) ? true : false;
			m_amPm = (tmp & 0x04) ? true : false;
			setTimeTransmission();
		}
		else
		{
			pdu.get(m_timeData, 32);
			pdu.get(m_unitVolumEnum, 4);
			pdu.get(m_logIntervalEnum, 4);

			unsigned long	tot1 = 0;
			unsigned short	tot2 = 0;
			__int64			tot	 = 0;

			pdu.get(tot1,32);
			pdu.get(tot2,8);

			m_flowUnitEnum = tot2 >> 2;
			tot2 = tot2 & 0x03;
			tot1 = convert4BitEndian(tot1);
			tot = tot2;
			tot = (tot << 32) | tot1;
			m_totaliser = static_cast<double>(tot);
		}

		decodeNumChannel();
		setAdressTotaliser();
		setTimeStart();
		setMidnightTime();
	}
	catch( ErrorEndOfPdu )
	{
		throw ErrorEndOfPdu("enTeteF1F3::decodePdu. Error End Pdu" );
	}
}

///////////////////////////////////////////////////////////
void enTeteF1F3::trace()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n ************************** Data Header F%i 10bits ***************************")%m_typeCode;
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Date Time: %s") %getDate(m_devStartTime.ulTimeT);
	if( m_typeCode == 1 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\t Message Date Time: %s") %getDate(m_timeTransmission);
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Channel: %s \t Channel Description : Flow \t Unit : %s") %m_channelId %getUnitDescription(m_flowUnitEnum);
	if( m_flowUnitEnum == 0x3F )
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Totaliser: NO DATA \t Unit : NO UNIT");
	else
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Totaliser: %d \t Unit : %s") %m_totaliser %getUnitDescriptionF2F3(m_unitVolumEnum) ;


	_DEVIO_TIME devioTime;
	memset(&devioTime,0,sizeof(_DEVIO_TIME));
	getIntervalF1F2F3(devioTime, m_logIntervalEnum);
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Interval log Seconds:%i \t Milli-seconds:%i") %devioTime.ulTimeT %devioTime.usMs;
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n ****************************************************************************");
}
//////////////////////////////////
void enTeteF1F3::setMidnightTime()
{
	struct tm *sTime;
	unsigned long diff = 0;
	time_t time = m_devStartTime.ulTimeT;

	sTime=localtime(&time);

	diff = (sTime->tm_hour * 3600) + (sTime->tm_min * 60) + sTime->tm_sec;

	m_timeMidnight = static_cast<unsigned long>((86400-diff) + time);
}

//********************** Decode Entete Compressed   ********************************************************************************************

void enTeteCompress::decodePdu( PduIterator &pdu )
{
	try
	{
		pdu.get(m_jour, 5);
		pdu.get(m_mois, 4);
		pdu.get(m_heure, 5);
		setTimeStart();
	}
	catch( ErrorEndOfPdu )
	{
		throw ErrorEndOfPdu("enTeteCompress::decodePdu. Erreur fin Pdu" );
	}	
}
////////////////////////////////////////
void enTeteCompress::trace()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n ********************** Data Compresse Header **************************");
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Time Date Data : %s") %getDate(m_timeStart);
}
///////////////////////////////////////////////
void enTeteCompress::setTimeStart()
{
	struct tm sTime,*tmp;
	time_t t; time(&t);
	tmp=localtime(&t);

	memset( &sTime, 0, sizeof( tm ));
	sTime.tm_year	= tmp->tm_year;
	sTime.tm_mon	= m_mois -1;
	sTime.tm_mday	= m_jour;
	sTime.tm_hour	= m_heure;
	sTime.tm_min = 0;
	sTime.tm_sec = 0;
	sTime.tm_isdst = -1;
	m_timeStart = static_cast<unsigned long>(mktime(&sTime));
}


//*******************************  décodage commun aux msg 11b **************************************************************
void msgData11b::decodePdu( PduIterator &pdu, enTete11Bit enTete )
{
	unsigned int valp =0 ;
	unsigned long addT = enTete.getLogInterval();
	unsigned long timeT = enTete.getTimeStart();

	while( !pdu.endOfPdu() )
	{
		try
		{
			double dTemp =0;

			timeT += addT;
			pdu.get(valp, 11);

			if( valp != 2047 )
				dTemp = (valp + enTete.getBlockOffet()) * pow(2, enTete.getBlockExponent());

			m_vecData.push_back(dTemp);
			m_vecTime.push_back(timeT);
		}
		catch( ErrorEndOfPdu )
		{
			throw ErrorEndOfPdu("msgData11b::decodePdu. End Pdu Error" );
		}
	}
}

//****************************** MSG 11 Générique ****************************************************************************
void msgDataGen11b::trace()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n ******************** SMS 11 bits Generique *****************************");
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n %i Values ") %m_vecData.size();
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n ********************");

	if( m_vecData.size() == m_vecTime.size() )
	{
		for(int i=0; i!=m_vecData.size(); ++i)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n %s \t Value %i\t = %i ") %getDate(m_vecTime[i]) %(i+1) %m_vecData[i];
		}
	}
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void msgDataGen11b::unsolicitedSend(const std::string & callAdr, const std::string & adr, enTete11Bit enTete)
{
	DEVIO_SRV_HISTORICAL histoRecord;
	_DEVIO_HISTO_RECORD sRecord;
	HANDLE historicalHandle;
	std::ostringstream oss;

	memset(&histoRecord,0,sizeof(histoRecord));
	
	strcpy( (PSZ)histoRecord.aucEquipmentCallAddress, callAdr.c_str() );
	strcpy( (PSZ)histoRecord.sHistorical.aucDirFileEquipment, ADR_HISTO );
	strcpy( (PSZ)histoRecord.aucBlocAddress, ADR_BLOC_HISTO );
	strcpy( (PSZ)histoRecord.aucEquipmentAddress, adr.c_str() );
	histoRecord.hEquipmentHandle = DEVIO_NO_HANDLE;
	histoRecord.hHandle = DEVIO_NO_HANDLE;

	DevIOStartHistoricalRecord(&histoRecord, &historicalHandle);

	if(historicalHandle)
	{
		if( m_vecData.size() == m_vecTime.size() )
		{
			//Infos Diag
			for(int i=0; i!=m_vecData.size(); ++i)
			{
				memset(&sRecord,0,sizeof(sRecord));

				sRecord.sValue.d = m_vecData[i] ;
				sRecord.usState = sRecord.sValue.d == 2047 ? DEVIO_NO_DATA : DEVIO_OK;
				strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), enTete.getChannelId().c_str());
				strcpy((PSZ)sRecord.aucBlocAddress, ADR_BLOC_MESURE);
				sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
				sRecord.usObjectType = DEVIO_DATA_DOUBLE;
				sRecord.sTime.ulTimeT = m_vecTime[i];
			
				DevIOSetHistoricalRecord(historicalHandle,sRecord);
			}
		}
		else
			DevIOStopHistoricalRecord(historicalHandle,DEVIO_NO_OK);

		//carte sim changée
		oss << ADR_SIM ;
		sRecord.usObjectType = DEVIO_DATA_BOOL;
		sRecord.sTime.ulTimeT = enTete.getTimeStart();//heure 1er msg
		sRecord.sValue.b = enTete.getSIMChange();
		sRecord.usState = DEVIO_OK;

		DevIOSetHistoricalRecord(historicalHandle,sRecord);

		DevIOStopHistoricalRecord(historicalHandle,DEVIO_OK);
	}
	else
		throw ErrorHisto("msgDataGen11b::unsolicitedSend. Error. DevIOStartHistoricalRecord");
	
}

//****************************** MSG 11 DEBIT ****************************************************************************

void msgDataDebit11b::trace()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n ******************** SMS 11 bits Flow *****************************");
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n %s Total Flow Midnight = %i ") %getDate(m_midnightTime) %m_flowTotal;
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n %i Values ") %m_vecData.size();

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n ********************");

	if( m_vecData.size() == m_vecTime.size() )
	{
		for(int i=0; i!=m_vecData.size(); ++i)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n %s \t Value %i\t = %i ") %getDate(m_vecTime[i]) %(i+1) %m_vecData[i];
		}
	}
}

void msgDataDebit11b::setMidnightTime(unsigned long startTime)
{
	struct tm *sTime;
	unsigned long diff = 0;
	time_t time = startTime;

	sTime=localtime(&time);

	diff = (sTime->tm_hour * 3600) + (sTime->tm_min * 60) + sTime->tm_sec;

	m_midnightTime = static_cast<unsigned long>((86400-diff) + time);
}

void msgDataDebit11b::setFlowTotal(unsigned short addMsg1, unsigned short addMsg2, unsigned short addMsg3)
{
	m_flowTotal = addMsg1;
	m_flowTotal <<= 8;
	m_flowTotal += addMsg2;
	m_flowTotal <<= 8;
	m_flowTotal += addMsg3;
}

void msgDataDebit11b::unsolicitedSend(const std::string & callAdr, const std::string & adr, enTete11Bit enTete)
{
	DEVIO_SRV_HISTORICAL histoRecord;
	_DEVIO_HISTO_RECORD sRecord;
	HANDLE historicalHandle;
	std::ostringstream oss;
	
	memset(&histoRecord,0,sizeof(histoRecord));
	
	strcpy( (PSZ)histoRecord.aucEquipmentCallAddress, callAdr.c_str() );
	strcpy( (PSZ)histoRecord.sHistorical.aucDirFileEquipment, ADR_HISTO );
	strcpy( (PSZ)histoRecord.aucBlocAddress, ADR_BLOC_HISTO );
	strcpy( (PSZ)histoRecord.aucEquipmentAddress, adr.c_str() );
	histoRecord.hEquipmentHandle = DEVIO_NO_HANDLE;
	histoRecord.hHandle = DEVIO_NO_HANDLE;

	DevIOStartHistoricalRecord(&histoRecord, &historicalHandle);

	if(historicalHandle)
	{
		//débit total à minuit
		setMidnightTime(enTete.getTimeStart());
		setFlowTotal(enTete.getAddMsgData1(), enTete.getAddMsgData2(), enTete.getAddMsgData3());

		memset(&sRecord,0,sizeof(sRecord));
		
		oss << enTete.getChannelId() << "_DAY_TOT";
		sRecord.sValue.d = m_flowTotal;
		sRecord.usState = sRecord.sValue.d == 0xFFFFFF ? DEVIO_NO_DATA : DEVIO_OK;
		strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), oss.str().c_str());
		strcpy((PSZ)sRecord.aucBlocAddress, ADR_BLOC_MESURE);
		sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
		sRecord.usObjectType = DEVIO_DATA_DOUBLE;		
		sRecord.sTime.ulTimeT = m_midnightTime;

		DevIOSetHistoricalRecord(historicalHandle,sRecord);

		//Sim changé
		oss.str("");
		oss << ADR_SIM ;
		sRecord.usObjectType = DEVIO_DATA_BOOL;
		strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), oss.str().c_str());
		sRecord.sValue.b = enTete.getSIMChange();
		sRecord.sTime.ulTimeT = enTete.getTimeStart();
		sRecord.usState = DEVIO_OK;

		DevIOSetHistoricalRecord(historicalHandle,sRecord);

		///Val Flow
		if( m_vecData.size() == m_vecTime.size() )
		{
			//Infos Diag
			for(int i=0; i!=m_vecData.size(); ++i)
			{
				memset(&sRecord,0,sizeof(sRecord));
				
				sRecord.sValue.d = m_vecData[i];
				sRecord.usState = sRecord.sValue.d == 2047 ? DEVIO_NO_DATA : DEVIO_OK;
				strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), enTete.getChannelId().c_str());
				strcpy((PSZ)sRecord.aucBlocAddress, ADR_BLOC_MESURE);
				sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
				sRecord.usObjectType = DEVIO_DATA_DOUBLE;
				sRecord.sTime.ulTimeT = m_vecTime[i];

				DevIOSetHistoricalRecord(historicalHandle,sRecord);
			}

			DevIOStopHistoricalRecord(historicalHandle,DEVIO_OK);
		}
		else
			DevIOStopHistoricalRecord(historicalHandle,DEVIO_NO_OK);

	}
	else
		throw ErrorHisto("msgDataDebit11b::unsolicitedSend. Error. DevIOStartHistoricalRecord");	
}

//****************************** MSG 11 PRESSION ****************************************************************************

void msgDataPression11b::trace()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n ******************** SMS 11 bits Pressure *****************************");
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Pressure Min = %i \t Pressure Max = %i ") %m_pressionMini %m_pressionMaxi;
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n %i Values ") %m_vecData.size();

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n ********************");

	if( m_vecData.size() == m_vecTime.size() )
	{
		for(int i=0; i!=m_vecData.size(); ++i)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n %s \t Value %i\t = %i ") %getDate(m_vecTime[i]) %(i+1) %m_vecData[i];
		}
	}
}


void msgDataPression11b::setPressMinMax(unsigned short addMsg1, unsigned short addMsg2, unsigned short addMsg3)
{
	//Min
	m_pressionMini= addMsg1;
	m_pressionMini <<= 4;
	m_pressionMini += (addMsg2 & 0xF0) >> 4;

	//Max
	m_pressionMaxi = addMsg2 & 0xF; // 4 derniers 
	m_pressionMaxi <<= 8;
	m_pressionMaxi += addMsg3;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void msgDataPression11b::unsolicitedSend(const std::string & callAdr, const std::string & adr, enTete11Bit enTete)
{
	DEVIO_SRV_HISTORICAL histoRecord;
	_DEVIO_HISTO_RECORD sRecord;
	HANDLE historicalHandle;
	std::ostringstream oss; 
	
	memset(&histoRecord,0,sizeof(histoRecord));
	
	strcpy( (PSZ)histoRecord.aucEquipmentCallAddress, callAdr.c_str() );
	//channel description + _H
	strcpy( (PSZ)histoRecord.sHistorical.aucDirFileEquipment, ADR_HISTO );
	strcpy( (PSZ)histoRecord.aucBlocAddress, ADR_BLOC_HISTO );
	strcpy( (PSZ)histoRecord.aucEquipmentAddress, adr.c_str() );
	histoRecord.hEquipmentHandle = DEVIO_NO_HANDLE;
	histoRecord.hHandle = DEVIO_NO_HANDLE;

	DevIOStartHistoricalRecord(&histoRecord, &historicalHandle);

	if(historicalHandle)
	{
		setPressMinMax(enTete.getAddMsgData1(), enTete.getAddMsgData2(), enTete.getAddMsgData3());

		memset(&sRecord,0,sizeof(sRecord));
			
		oss << enTete.getChannelId() << "_DAY_MIN";

		sRecord.sValue.d = m_pressionMini;
		sRecord.usState = sRecord.sValue.d == 0xFFF ? DEVIO_NO_DATA : DEVIO_OK;
		strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), oss.str().c_str());
		strcpy((PSZ)sRecord.aucBlocAddress, ADR_BLOC_MESURE);
		sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
		sRecord.usObjectType = DEVIO_DATA_DOUBLE;
		sRecord.sTime.ulTimeT = enTete.getTimeStart();

		DevIOSetHistoricalRecord(historicalHandle,sRecord);

		oss.str("");
		oss << enTete.getChannelId()  << "_DAY_MAX";

		sRecord.sValue.d = m_pressionMaxi;
		sRecord.usState = sRecord.sValue.d == 0xFFF ? DEVIO_NO_DATA : DEVIO_OK;
		strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), oss.str().c_str());

		DevIOSetHistoricalRecord(historicalHandle,sRecord);
		
		//Sim changé
		oss.str("");
		oss << ADR_SIM ;
		sRecord.usObjectType = DEVIO_DATA_BOOL;
		strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), oss.str().c_str());
		sRecord.sValue.b = enTete.getSIMChange();
		sRecord.usState = DEVIO_OK;

		DevIOSetHistoricalRecord(historicalHandle,sRecord);

		if( m_vecData.size() == m_vecTime.size() )
		{
			//Infos Diag
			for(int i=0; i!=m_vecData.size(); ++i)
			{
				memset(&sRecord,0,sizeof(sRecord));
				
				sRecord.sValue.d = m_vecData[i];
				sRecord.usState = sRecord.sValue.d == 2047 ? DEVIO_NO_DATA : DEVIO_OK;
				strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), enTete.getChannelId().c_str());
				strcpy((PSZ)sRecord.aucBlocAddress, ADR_BLOC_MESURE);
				sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
				sRecord.usObjectType = DEVIO_DATA_DOUBLE;
				sRecord.sTime.ulTimeT = static_cast<ULONG>(m_vecData[i]);

				DevIOSetHistoricalRecord(historicalHandle,sRecord);
			}

			DevIOStopHistoricalRecord(historicalHandle,DEVIO_OK);
		}
		else
			DevIOStopHistoricalRecord(historicalHandle,DEVIO_NO_OK);

	}
	else
		throw ErrorHisto("msgDataPression11b::unsolicitedSend. Erreur. DevIOStartHistoricalRecord");
}

//****************************** MSG 10 F0F1F2F3***********************************************************************
void msgDataF0F1F2F3::trace()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n ******************   MESSAGE DATA F%i: Corps 10 bits   *********************************") %m_typeCode;
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Value Mini = %d \t Value Maxi = %d") %m_min %m_max;
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n %i Values ") %m_vecData.size();

	for(int i=0; i!=m_vecData.size(); ++i)
	{
		std::ostringstream oss; oss << m_vecData[i];
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n %s\t Value %i\t = %s ") %getDate(m_vecDevTime[i].ulTimeT)%(i+1) %oss.str();
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n ***************************************************");
}



//**************** Decode MESSAGE F0F2 ***********************************************
void msgDataF0F2::decodePdu( PduIterator &pdu, enTeteF0F2 enTete )
{
	try
	{
		_DEVIO_TIME devioTime;
		memset(&devioTime,0,sizeof(_DEVIO_TIME));

		devioTime = enTete.getDevStartTime();
		
		unsigned long min , max;

		pdu.get(min, 32);
		pdu.get(max, 32);

		min = convert4BitEndian(min);
		max = convert4BitEndian(max);

		m_max = *reinterpret_cast<float *>(&max);
		m_min = *reinterpret_cast<float *>(&min);
		
		while( !pdu.endOfPdu() )
		{	
			unsigned int tmp = 0;
			double val =0;

			if( m_typeCode ==0 )
			{
				enTete.getIntervalF0(devioTime, enTete.getLogIntervalEnum());
			}
			else
			{
				enTete.getIntervalF1F2F3(devioTime, enTete.getLogIntervalEnum());
			}

			pdu.get(tmp, 10);

			if( tmp < 0x3FF )
				val = m_min + tmp * (m_max - m_min) / 1022;
			else
				val = tmp;

			m_vecData.push_back(val);
			m_vecDevTime.push_back(devioTime);
		}
	}
	catch( ErrorEndOfPdu )
	{
		throw ErrorEndOfPdu("msgDataF0F2::decodePdu. End Pdu Error" );
	}
}

//************************************ SEND MESSAGE F0F2 ***********************************************
void msgDataF0F2::unsolicitedSend(const std::string & callAdr, const std::string & adr, enTeteF0F2 enTete)
{
	DEVIO_SRV_HISTORICAL histoRecord;
	_DEVIO_HISTO_RECORD sRecord;
	HANDLE historicalHandle;
	std::ostringstream oss;
	
	memset(&histoRecord,0,sizeof(histoRecord));
	
	strcpy( (PSZ)histoRecord.aucEquipmentCallAddress, callAdr.c_str() );
	strcpy( (PSZ)histoRecord.sHistorical.aucDirFileEquipment, ADR_HISTO );
	strcpy( (PSZ)histoRecord.aucBlocAddress, ADR_BLOC_HISTO );
	strcpy( (PSZ)histoRecord.aucEquipmentAddress, adr.c_str() );
	histoRecord.hEquipmentHandle = DEVIO_NO_HANDLE;
	histoRecord.hHandle = DEVIO_NO_HANDLE;

	DevIOStartHistoricalRecord(&histoRecord, &historicalHandle);

	if(historicalHandle)
	{
		memset(&sRecord,0,sizeof(sRecord));
	
		strcpy((PSZ)sRecord.aucBlocAddress, ADR_BLOC_MESURE);
		sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;

		if(	enTete.getTypeCode() == 0 )
		{
			oss << ADR_SIM ;
			sRecord.usObjectType = DEVIO_DATA_BOOL;
			sRecord.sTime.ulTimeT = enTete.getDevStartTime().ulTimeT;//heure 1er msg
			sRecord.sValue.b = enTete.getSIMChange();
			sRecord.usState = DEVIO_OK;
		}

		sRecord.usObjectType = DEVIO_DATA_DOUBLE;
		strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), enTete.getChannelId().c_str());
		
		if( m_vecData.size() == m_vecDevTime.size() )
		{
			for(int i=0; i!=m_vecData.size(); ++i)
			{	
				double val = m_vecData[i];
				sRecord.sValue.d = m_vecData[i];
				sRecord.usState = sRecord.sValue.d >= 0x3FF ? DEVIO_NO_DATA : DEVIO_OK;			
				sRecord.sTime.ulTimeT = m_vecDevTime[i].ulTimeT;;
				sRecord.sTime.usMs = m_vecDevTime[i].usMs;

				DevIOSetHistoricalRecord(historicalHandle,sRecord);
			}

			DevIOStopHistoricalRecord(historicalHandle,DEVIO_OK);
		}
		else
			DevIOStopHistoricalRecord(historicalHandle,DEVIO_NO_OK);
	}
	else
		throw ErrorType("msgDataF0F2::unsolicitedSend. historicalHandle allocation probleme !");
}

//******************** Decode MESSAGE F1F3 ************************************
void msgDataF1F3::decodePdu( PduIterator &pdu,enTeteF1F3 enTete )
{
	try
	{
		_DEVIO_TIME devioTime;
		memset(&devioTime,0,sizeof(_DEVIO_TIME));
		devioTime = enTete.getDevStartTime();

		unsigned long min , max;
		pdu.get(min, 32);
		pdu.get(max, 32);

		min = convert4BitEndian(min);
		max = convert4BitEndian(max);

		m_max = *reinterpret_cast<float *>(&max);
		m_min = *reinterpret_cast<float *>(&min);

		while( !pdu.endOfPdu() )
		{	
			unsigned int tmp = 0;;
			double val =0;

			enTete.getIntervalF1F2F3(devioTime, enTete.getLogIntervalEnum());

			pdu.get(tmp, 10);

			if( tmp < 0x3FF )
				val = m_min + tmp * (m_max - m_min) / 1022;
			else
				val = tmp;

			m_vecData.push_back(val);
			m_vecDevTime.push_back(devioTime);
		}
	}
	catch( ErrorEndOfPdu )
	{
		throw ErrorEndOfPdu("msgDataF1F3::decodePdu. End Pdu Error" );
	}
}
//************************************ SEND MESSAGE F1F3 ***********************************************

void msgDataF1F3::unsolicitedSend(const std::string & callAdr, const std::string & adr, enTeteF1F3 enTete)
{
	DEVIO_SRV_HISTORICAL histoRecord;
	_DEVIO_HISTO_RECORD sRecord;
	HANDLE historicalHandle;
	std::ostringstream oss;
	
	memset(&histoRecord,0,sizeof(histoRecord));
	
	strcpy( (PSZ)histoRecord.aucEquipmentCallAddress, callAdr.c_str() );
	strcpy( (PSZ)histoRecord.sHistorical.aucDirFileEquipment, ADR_HISTO );
	strcpy( (PSZ)histoRecord.aucBlocAddress, ADR_BLOC_HISTO );
	strcpy( (PSZ)histoRecord.aucEquipmentAddress, adr.c_str() );
	histoRecord.hEquipmentHandle = DEVIO_NO_HANDLE;
	histoRecord.hHandle = DEVIO_NO_HANDLE;

	DevIOStartHistoricalRecord(&histoRecord, &historicalHandle);

	if(historicalHandle)
	{
		memset(&sRecord,0,sizeof(sRecord));
		
		if(	enTete.getTypeCode() == 1 )
		{
			oss << ADR_SIM ;
			sRecord.usObjectType = DEVIO_DATA_BOOL;
			sRecord.sTime.ulTimeT = enTete.getDevStartTime().ulTimeT;//heure 1er msg
			sRecord.sValue.b = enTete.getSIMChange();
			sRecord.usState = DEVIO_OK;
		}
		strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), enTete.getAddressTotaliser().c_str());
		strcpy((PSZ)sRecord.aucBlocAddress, ADR_BLOC_MESURE);
		sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
		sRecord.usObjectType = DEVIO_DATA_DOUBLE;
		sRecord.sValue.d = enTete.getTotaliser();
		sRecord.usState = (sRecord.sValue.d == 0x3FFFFFFFF || enTete.getFlowUnitEnum() == 0x3F )? DEVIO_NO_DATA : DEVIO_OK;
		sRecord.sTime.ulTimeT = enTete.getMidnightTime();
		DevIOSetHistoricalRecord(historicalHandle,sRecord);

		strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), enTete.getChannelId().c_str());

		if( m_vecData.size() == m_vecDevTime.size() )
		{
			for(int i=0; i!=m_vecData.size(); ++i)
			{
				sRecord.sValue.d = m_vecData[i];
				sRecord.usState = sRecord.sValue.d >= 0x3FF ? DEVIO_NO_DATA : DEVIO_OK;			
				sRecord.sTime.ulTimeT = m_vecDevTime[i].ulTimeT;;
				sRecord.sTime.usMs = m_vecDevTime[i].usMs;

				DevIOSetHistoricalRecord(historicalHandle,sRecord);
			}

			DevIOStopHistoricalRecord(historicalHandle,DEVIO_OK);
		}
		else
			DevIOStopHistoricalRecord(historicalHandle,DEVIO_NO_OK);
	}
	else
		throw ErrorType("msgDataF1F3::unsolicitedSend. historicalHandle  allocation problem !");
}

//***********************  MESSAGE DATA COMPRESSED ***************************************************************
void msgDataCompress::decodePdu( PduIterator &pdu, enTeteCompress enTete )
{
	try
	{
		unsigned short i = 0;
		pdu.get(m_minFlowMantiss, 11);
		pdu.get(m_maxFlowMantiss, 11);
		pdu.get(m_flowExponent, 3);
		pdu.get(m_minPressMantiss, 8);
		pdu.get(m_maxPressMantiss, 8);
		pdu.get(m_pressExponent, 3);

		signe(11, m_minFlowMantiss);
		m_minFlow = (double)m_minFlowMantiss / 512;
		m_minFlow *= pow(2, m_flowExponent);

		signe(11, m_maxFlowMantiss);
		m_maxFlow = (double)m_maxFlowMantiss / 512;
		m_maxFlow *= pow(2, m_flowExponent);

		//min max pression
		m_minPress = (double)m_minPressMantiss / 128;
		m_minPress *= pow(2, m_pressExponent);

		m_maxPress = (double)m_maxPressMantiss / 128;
		m_maxPress *= pow(2, m_pressExponent);

		unsigned short val = 0;
		unsigned long time = enTete.getTimeStart();
		double valPhy = 0;
		
		for(i=0; i<m_maxFlowVal; ++i)
		{
			time += 15*60;
			m_vecTime.push_back(time);

			pdu.get(val, 7);

			if( val >= 0x7F )
				valPhy = m_minFlow + ((m_maxFlow - m_minFlow) * (val / 126));
			else
				valPhy = std::numeric_limits<double>::max();

			m_vecFlowVal.push_back(val);	
		}

		for(i=0; i<m_maxPressVal; ++i)
		{
			pdu.get(val, 4);

			if( val >= 0xF )
				valPhy = m_minFlow + ((m_maxFlow - m_minFlow) * (val / 14));
			else
				valPhy = std::numeric_limits<double>::max();

			m_vecPressVal.push_back(val);
		}
	}
	catch( ErrorEndOfPdu )
	{
		throw ErrorEndOfPdu("msgDataCompress::decodePdu.End Pdu Error" );
	}
}
//////////////////////////////////////////////////////////
void msgDataCompress::trace()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n *************************  Message Data Compressed: Corps 10 bits ******************************************");

	if( m_vecFlowVal.size() == m_vecPressVal.size() && m_vecPressVal.size() == m_vecTime.size() )
	{
		size_t i=0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Min Flow Mantissa = %i \t Max Flow Mantissa = %i \t Min/Max Flow Exponent = %i" ) %m_minFlowMantiss %m_maxFlowMantiss %m_flowExponent;
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Min Flow = %d \t Max Flow = %d \t ") %m_minFlow % m_maxFlow;
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n %i Flow Values") %m_vecFlowVal.size();

		for( i=0; i!=m_vecFlowVal.size(); ++i)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n %s\t Flow Value %i \t = %i ")%getDate(m_vecTime[i]) %(i+1) %m_vecFlowVal[i];
		}

		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n ****************");
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Min Pressure Mantissa = %i \t Max Pressure Mantissa = %i \t Min/Max Pressure Exponent = %i" ) %m_minPressMantiss %m_maxPressMantiss %m_pressExponent;
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Min Pressure = %d \t Max Pressure = %d \t" ) %m_minPress % m_maxPress;
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n %i Pressure Values") %m_vecPressVal.size();

		for( i=0; i!=m_vecPressVal.size(); ++i)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n%s\t Pressure Value %i \t = %i ")%getDate(m_vecTime[i]) %(i+1) %m_vecPressVal[i];
		}
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Size Flow/Pressure/Time Error !!");
	}

}
//**************************** SEND DATA COMPRESSED ***********************************************
void msgDataCompress::unsolicitedSend(const std::string & callAdr, const std::string & adr, enTeteCompress enTete)
{
	DEVIO_SRV_HISTORICAL histoRecord;
	_DEVIO_HISTO_RECORD sRecord;
	HANDLE historicalHandle;
	std::ostringstream oss;
	
	memset(&histoRecord,0,sizeof(histoRecord));
	
	strcpy( (PSZ)histoRecord.aucEquipmentCallAddress, callAdr.c_str() );
	strcpy( (PSZ)histoRecord.sHistorical.aucDirFileEquipment, ADR_HISTO );
	strcpy( (PSZ)histoRecord.aucBlocAddress, ADR_BLOC_HISTO );
	strcpy( (PSZ)histoRecord.aucEquipmentAddress, adr.c_str() );
	histoRecord.hEquipmentHandle = DEVIO_NO_HANDLE;
	histoRecord.hHandle = DEVIO_NO_HANDLE;

	DevIOStartHistoricalRecord(&histoRecord, &historicalHandle);

	if(historicalHandle)
	{
		if( m_vecFlowVal.size() == m_vecPressVal.size() && m_vecPressVal.size() == m_vecTime.size() )
		{
			for(int i=0; i!=m_vecFlowVal.size(); ++i)
			{
				memset(&sRecord,0,sizeof(sRecord));

				strcpy((PSZ)sRecord.aucBlocAddress, ADR_BLOC_MESURE);
				strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), m_channelAddressFlow.c_str());
				sRecord.usObjectType	= DEVIO_DATA_DOUBLE;
				sRecord.sTime.ulTimeT	= m_vecTime[i];
				sRecord.sValue.d		= m_vecFlowVal[i];
				sRecord.usState			= sRecord.sValue.d == std::numeric_limits<double>::max() ? DEVIO_NO_DATA : DEVIO_OK;
				
				DevIOSetHistoricalRecord(historicalHandle,sRecord);


				strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), m_channelAddressPress.c_str());
				sRecord.usObjectType	= DEVIO_DATA_DOUBLE;
				sRecord.sTime.ulTimeT	= m_vecTime[i];
				sRecord.sValue.d		= m_vecPressVal[i];
				sRecord.usState			= sRecord.sValue.d == std::numeric_limits<double>::max() ? DEVIO_NO_DATA : DEVIO_OK;

				DevIOSetHistoricalRecord(historicalHandle,sRecord);
			}

			DevIOStopHistoricalRecord(historicalHandle,DEVIO_OK);
		}
		else
			DevIOStopHistoricalRecord(historicalHandle,DEVIO_NO_OK);

	}
	else
		throw ErrorType("msgDataCompress::unsolicitedSend. historicalHandle allocation problem !");
}

void smsXilog::decodePdu( PduIterator &pdu )
{
	try
	{
		short type;
		pdu.get(type, 4);
		MSG_TYPE msgType = (MSG_TYPE)type;
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Type message : %i") %msgType;

		unsigned short chan=0;
		switch(msgType)
		{
		case ProprietaryMsg:	//0
		case AsciiTxtMsg:		//2
		case AsciiTxtMsg2:		//10
			throw ErrorType("smsXilog::ASCII Message : %i Unsupprted !") %msgType;
			break;

		case GenDataChan1ReportMsg:		//1
			case GenDataChan1RespToReq:		//7
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, " Generic Data Messages channel 1");
			m_message = MsgPtr( new message<enTete11BitGen, msgDataGen11b>(1) );
			break;

		case GenDataChan2ReportMsg:		//8
		case GenDataChan2RespToReq:		//9
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, " Generic Data Messages channel 2");
			m_message = MsgPtr( new message<enTete11BitGen, msgDataGen11b>(2) );
			break;

		case DailyFlowChan1RegUpdMsg:	//3
		case DailyFlowChan1RespToReq:	//5
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "Flow Data Messages channel 1");
			m_message = MsgPtr( new message<enTete11BitDebit, msgDataDebit11b>(1) );
			break;

		case DailyFlowChan2RegUpdMsg:	//11
		case DailyFlowChan2RespToReq:	//13
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, " Daily Flow Data Messages channel 2");
			m_message = MsgPtr( new message<enTete11BitDebit, msgDataDebit11b>(2) );
			break;

		case DailyPressChan1RegUpdMsg:	//4
		case DailyPressChan1RepToReq:	//6
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "Pressure Data Messages channel 1");
			m_message = MsgPtr( new message<enTete11BitPression, msgDataPression11b>(1) );
			break;

		case DailyPressChan2RegUpdMsg:	//12
		case DailyPressChan2RespToReq:	//14
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, " Pressure Data Messages channel 2");
			m_message = MsgPtr( new message<enTete11BitPression, msgDataPression11b>(2) );
			break;		

		case ExpandCodInteropMsg:		//15
			pdu.get(type, 2);
			if( type == 3 )
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "Compressed Data Message");
				//10 bits compressed data
				m_message = MsgPtr( new message<enTeteCompress, msgDataCompress>() );
			}
			else
			{
				short type2;
				pdu.get(type2,2);
				type2;
				switch(type2)
				{
				case 0:
				case 2:
					DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "Messages F%i") %type2;
					m_message = MsgPtr( new message<enTeteF0F2, msgDataF0F2>(type2) );
					break;

				case 1:
				case 3:
					DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "Messages F%i") %type2;
					m_message = MsgPtr( new message<enTeteF1F3, msgDataF1F3>(type2) );
					break;
				
				default:
					throw ErrorType("Message ExpandCodInteropMsg : %i Unsupported !") %type2;
					break;
				}
			}			
			break;

		default:
			throw ErrorType("smsXilog::decodePdu. Message Error %i unknown !") %msgType;
			break;
		}

		m_message->decodePdu(pdu);
	}
	catch( ... )
	{
		throw;
	}
}

void smsXilog::unsolicitedSend( )
{
	try
	{
		if( m_message.get() )
		{
			m_message->trace();
			m_message->unsolicitedSend( getCallAdr(), getAdr() );
		}
	}
	catch( ... )
	{
		throw;
	}
}

smsXilog::~smsXilog()
{	
}

//***************************** SMS ASCII ALARME *********************************************************
//dALARM=250215,16:24:00,Test02,A1,Pression,Bas,-0.005553,Bar
//dALMCLR=250215,16:46:00,Test02,D1A,Flow,Low,420,cu.m/h

void smsXilogAscii::tokenize( std::vector<std::string> &smsField, std::string sms, std::string delim )
{
	while (sms.size() != 0)
	{
		std::string::size_type p = sms.find( delim );
		if (p == std::string::npos)
		{
			smsField.push_back(sms);
			sms = "";
		}
		else
		{
			if(p == 0)
			{
				smsField.push_back("");
				sms.erase( 0, p + 1 );
			}
			else
			{
				smsField.push_back(sms.substr( 0, p )) ;
				sms.erase( 0, p + 1 );
			}
		}
	}
}

//050315,19:24:00
void smsXilogAscii::setTime(std::string &jjMmAa, std::string &hhMmSs)
{
	if(jjMmAa.length() == 6 && hhMmSs.length() == 8 )
	{
		struct tm sTime;

		memset( &sTime, 0, sizeof( sTime ));

		sTime.tm_year	= (atoi(jjMmAa.substr(4,2).c_str())+2000)-1900;
		sTime.tm_mon	= atoi(jjMmAa.substr(2,2).c_str())-1;
		sTime.tm_mday	= atoi(jjMmAa.substr(0,2).c_str());
		sTime.tm_hour	= atoi(hhMmSs.substr(0,2).c_str());
		sTime.tm_min	= atoi(hhMmSs.substr(3,2).c_str());
		sTime.tm_sec	= atoi(hhMmSs.substr(6,2).c_str());
		sTime.tm_isdst	= -1;
		m_time = static_cast<unsigned long>(mktime( &sTime ));
		return;
	}
	else
	{
		m_time =0;
		throw ErrorType("smsXilogAscii::decodeSms: Format Time Unknown !");
	}		
}

//dALARM=050315,19:24:00,Technilog,A1,Pression,Haut,0.0136866,Bar
void smsXilogAscii::decodeSms(std::string &sms)
{
	std::vector<std::string> smsField;	
	
	if( sms.substr(0,7) == "dALARM=" )
	{
		m_alarmClear = false;
		sms = sms.substr(7);
		tokenize(smsField, sms, ",");

		if( smsField.size() == 8)
		{	
			m_dataAddress		= smsField[3];
			m_dataVal			= atof(smsField[6].c_str());
			m_unit				= smsField[7];
			m_channelDescrip	= smsField[4];
			m_state				= smsField[5];
			setTime(smsField[0], smsField[1]);
			setDataAddress(smsField[3], smsField[5]);
		}	
	}
	else if( sms.substr(0,8) == "dALMCLR=" )
	{
		m_alarmClear = true;
		sms = sms.substr(8);
		tokenize(smsField, sms, ",");

		if( smsField.size() == 8)
		{
			m_dataAddress		= smsField[3];
			m_dataVal			= atof(smsField[6].c_str());
			m_unit				= smsField[7];
			m_channelDescrip	= smsField[4];
			m_state				= smsField[5];
			setTime(smsField[0], smsField[1]);
			setDataAddress(smsField[3], smsField[5]);
		}
	}
	else
	{
		throw ErrorType("smsXilogAscii::Unknown");
	}
}

void smsXilogAscii::setDataAddress(std::string &channel, std::string &threshold)
{
	if(UpperCase(threshold) == "LOW" || UpperCase(threshold) == "BAS")
	{
		m_alarm = smsXilogAscii::lowThreshold;
		m_dataAlarmAddress = m_dataAddress;
		m_dataAlarmAddress += "_";
		m_dataAlarmAddress += "min";
	}
	else if( UpperCase(threshold) == "HIGH" || UpperCase(threshold) == "HAUT")
	{
		m_alarm = smsXilogAscii::highThreshold;
		m_dataAlarmAddress = m_dataAddress;
		m_dataAlarmAddress += "_";
		m_dataAlarmAddress += "max";
	}
	else
	{
		throw ErrorType("smsXilogAscii::decodeSms: Format threshold unknown !");
	}
}
void smsXilogAscii::trace()
{
	if( m_alarmClear )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n *************************  Message Alarm Clear ************************************");
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n *************************  Message Alarm ******************************************");
	}
		
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Channel ID = %s \t Channel Description = %s \t Units = %s" ) %m_dataAddress %m_channelDescrip %m_unit;
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Time Alarm = %s \t State Alarm = %s  \t Value = %f ") %getDate(m_time) %m_state %m_dataVal;
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n ***************************************************************************************");
}

void smsXilogAscii::unsolicitedSend()
{
	DEVIO_SRV_HISTORICAL histoRecord;
	_DEVIO_HISTO_RECORD sRecord;
	HANDLE historicalHandle;
	
	memset(&histoRecord,0,sizeof(histoRecord));
	
	strcpy( (PSZ)histoRecord.aucEquipmentCallAddress, m_callAdr.c_str() );
	strcpy( (PSZ)histoRecord.sHistorical.aucDirFileEquipment, ADR_HISTO );
	strcpy( (PSZ)histoRecord.aucBlocAddress, ADR_BLOC_HISTO );
	strcpy( (PSZ)histoRecord.aucEquipmentAddress, m_Adr.c_str() );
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
		DevIOStopHistoricalRecord(historicalHandle,DEVIO_NO_OK);

	DevIOStopHistoricalRecord(historicalHandle,DEVIO_OK);
}

smsXilogAscii::~smsXilogAscii()
{
}

}}