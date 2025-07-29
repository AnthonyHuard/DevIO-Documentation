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

#ifndef DevIOIEVTActionFileXilog_h
#define DevIOIEVTActionFileXilog_h

#include "DevIOIEVTAction.h"
#include "DevIOKitAutoRequest.h"
#include "DevIOKitTrace.h"
#include "DevIOIEVT.h"
#include "DevIOIEVTEvents.h"
#include "DevIO.h"
#include "DevIOKit.h"
#include <fstream>
#include <memory>

//ADDRESS
#define ADR_BLOC_MESURE "MESURE"
#define ADR_HISTO		"MESURE_H"
#define ADR_BLOC_HISTO	(DevIOIEVTInterface::global().isIHDC() ? ADR_HISTO : ADR_HISTO)

#define ADR_DEBIT		"FLOW"
#define ADR_DEBIT_TOTAL	"FLOW_TOTAL"
#define ADR_PRESS		"PRESSURE"
#define ADR_NIVEAU		"DEPTH"
#define ADR_VOLUM		"VOLUM"
#define ADR_CHLOR		"CHLOR"
#define ADR_COL			"COLOUR"
#define ADR_TURB		"TURB"
#define ADR_TEMP		"TEMPERATUE"
#define ADR_PLUVIO		"RNFALL"
#define ADR_COND		"CONDUCTIVITY"
#define ADR_REDOX		"REDOX"
#define ADR_PH			"PH"
#define ADR_DISSO2		"DISSO2"
#define ADR_HEIGHT		"HEIGHT"
#define ADR_CSTATE		"CSTATE"
#define ADR_VELOC		"VELOCITY"
#define ADR_ENERG		"ENERGY"
#define ADR_POWER		"POWER"
#define ADR_SIM			"SIM"

#define ADR_D1A					"D1A"
#define ADR_MAX_D1A				"D1A_DAY_MAX"
#define ADR_MIN_D1A				"D1A_DAY_MIN"
#define ADR_TOT_D1A				"D1A_DAY_TOT"

#define ADR_D2A					"D2A"
#define ADR_MAX_D2A				"D2A_DAY_MAX"
#define ADR_MIN_D2A				"D1A_DAY_MIN"
#define ADR_TOT_D2A				"D2A_DAY_TOT"

#define ADR_D1B					"D1B"
#define ADR_MAX_D1B				"D1B_DAY_MAX"
#define ADR_MIN_D1B				"D1B_DAY_MIN"
#define ADR_TOT_D1B				"D1B_DAY_TOT"

#define ADR_D2B					"D2B"
#define ADR_MAX_D2B				"D2B_DAY_MAX"
#define ADR_MIN_D2B				"D2B_DAY_MIN"
#define ADR_TOT_D2B				"D2B_DAY_TOT"

#define ADR_A1					"A1"
#define ADR_MAX_A1				"A1_DAY_MAX"
#define ADR_MIN_A1				"A1_DAY_MIN"

#define ADR_A2					"A2"
#define ADR_MAX_A2				"A2_DAY_MAX"
#define ADR_MIN_A2				"A2_DAY_MIN"

#define ADR_A3					"A3"
#define ADR_MAX_A3				"A3_DAY_MAX"
#define ADR_MIN_A3				"A3_DAY_MIN"

#define ADR_A4					"A4"
#define ADR_MAX_A4				"A4_DAY_MAX"
#define ADR_MIN_A4				"A4_DAY_MIN"

#define ADR_A5					"A5"
#define ADR_MAX_A5				"A5_DAY_MAX"
#define ADR_MIN_A5				"A5_DAY_MIN"

#define ADR_A6					"A6"
#define ADR_MAX_A6				"A6_DAY_MAX"
#define ADR_MIN_A6				"A6_DAY_MIN"

#define ADR_A7					"A7"
#define ADR_MAX_A7				"A7_DAY_MAX"
#define ADR_MIN_A7				"A7_DAY_MIN"
//UNITS
#define U_LITRES_PAR_S		"Litres par sec"
#define U_LITRES_PAR_H		"Litres par heure"
#define U_MERTES_CUB_PAR_H	"Metres cube par heure"
#define	U_METRES			"Metres"
#define U_BAR				"Bar"
#define U_MILLIMETTRE		"Millimetres"
#define U_MILIBAR			"Millibar"
#define U_METRES_CUBE		"Metres cube"
#define	U_LITRES			"Litres"
#define	U_MILLIG_PAR_LITRE	"Milligrammes par litre"
#define	U_HAZEN				"Hazen"
#define	U_NTU				"NTU"
#define	U_CELCIUS			"Celcius"
#define	U_FAHRENHEIT		"Fahrenheit"
#define	U_KELVIN			"Kelvin"
#define	U_MILLIM_PAR_H		"Millimetre par heure"
#define	U_MILLIM_PAR_D		"Millimetre par jour"
#define	U_MICRO_SIEMNS		"Micro Siemens"
#define	U_MILLI_SIEMNS		"Milli-Siemens"
#define	U_VOLT				"Volt"
#define	U_CUBIC_PAR_S		"Metre cube par seconde"
#define	U_MEGA_LITRE_PAR_S	"Mega litres par seconde"
#define	U_GAL_US_PAR_M		"US gallons par minute"
#define	U_GAL_US_PAR_H		"US gallons par heure"
#define	U_MEGA_GAL_US_PAR_D	"Mega US gallons par jour"
#define	U_GAL_US			"US gallons"
#define	U_MEGA_LITRES		"Mega litres"
#define	U_KILO_PASCAL		"Kilo Pascal"
#define	U_PSI				"Psi"
#define	U_UNITLESS			"Pas d'unite"
#define	U_CENTIMETRES		"Centimetres"
#define	U_ON_OFF			"ON/OFF"
#define	U_GAL_US_PAR_S		"US gallons par seconde"
#define	U_GAL_US_PAR_D		"US gallons par jour"
#define	U_GAL_US_PAR_D		"US gallons par jour"
#define	U_CUBIC_FEET_PAR_S	"Cubic feet par seconde"
#define	U_CUBIC_FEET_PAR_M	"Cubic feet par minute"
#define	U_CUBIC_FEET_PAR_H	"Cubic feet par heure"
#define	U_CUBIC_FEET_PAR_D	"Cubic feet par jour"
#define	U_CUBIC_FEET		"Cubic feet"
#define	U_INCHES			"Pouces"
#define	U_MILLIM_PAR_S		"Millimetres par seconde"
#define	U_METRE_PAR_S		"Metres par seconde"
#define	U_FEET_PAR_S		"Feet par seconde"
#define	U_INCHES_PAR_S		"Pouces par seconde"
#define	U_LITRES_PAR_M		"Litres par minute"
#define	U_KW_PAR_H			"Kilo watt par heure"
#define	U_KW				"Kilo watt"


namespace DevIO { namespace IEVT {

	typedef enum
	{
		eDescriptionFlow = 1,
		eDescriptionPressure = 2,
		eDescriptionDepth = 3,
		eDescriptionVolume = 4,
		eDescriptionChlorine = 5,
		eDescriptionColour = 6,
		eDescriptionTurbidity = 7,
		eDescriptionTemperature = 8,
		eDescriptionRainfall = 9,
		eDescriptionConductivity = 10,
		eDescriptionREDOX = 11,
		eDescriptionPH = 12,
		eDescriptionDissolvedOxygen = 13,
		eDescriptionHeight = 14,
		eDescriptionChangeofState = 15,
		eDescriptionVelocity = 16,
		eDescriptionEnergy = 17,
		eDescriptionPower = 18
	}CHAN_DESCR;
	
	//Generic Units
	typedef enum
	{
		eUnitsLitresPerSecond = 1,
		eUnitsLitresPerHour = 2,
		eUnitsCubicMetresPerHour = 3,
		eUnitsMetres = 4,
		eUnitsBar = 5,
		eUnitsMillimetres = 6,
		eUnitsMillibar = 7,
		eUnitsCubicMetres = 8,
		eUnitsLitres = 9,
		eUnitsMilligramsPerLitre = 10,
		eUnitsHazen = 11,
		eUnitsNTU = 12,
		eUnitsDegreesCelcius = 13,
		eUnitsDegreesFahrenheit = 14,
		eUnitsDegreesKelvin = 15,
		eUnitsMillimetresPerHour = 16,
		eUnitsMillimetresPerDay = 17,
		eUnitsMicroSiemens = 18,
		eUnitsMilliSiemens = 19,
		eUnitsVolts = 20,
		eUnitsCubicMetresPerSecond = 21,
		eUnitsMegaLitresPerDay = 22,
		eUnitsUSGallonsPerMinute = 23,
		eUnitsUSGallonsPerHour = 24,
		eUnitsUSMegaGallonsPerDay = 25,
		eUnitsUSGallons = 26,
		eUnitsMegaLitres = 27,
		eUnitsKiloPascal = 28,
		eUnitsPoundsPerSquareInch = 29,
		eUnitless = 30,
		eUnitsCentimetres = 31,
		eUnitsOnOff = 32,
		eUnitsMilliAmps = 33,
		eUnitsUSGallonsPerSecond = 34,
		eUnitsUSGallonsPerDay = 35,
		eUnitsCubicFeetPerSecond = 36,
		eUnitsCubicFeetPerMinute = 37,
		eUnitsCubicFeetPerHour = 38,
		eUnitsCubicFeetPerDay = 39,
		eUnitsCubicFeet = 40,
		eUnitsUSMegaGallons = 41,
		eUnitsFeet = 42,
		eUnitsInches = 43,
		eUnitsMilliMetresPerSecond = 44,
		eUnitsMetresPerSecond = 45,
		eUnitsFeetPerSecond = 46,
		eUnitsInchesPerSecond = 47,
		eUnitsLitresPerMinute = 48,
		eUnitsKiloWattHour = 49,
		eUnitsKiloWatt = 50
	}UNITES;

		//Volume Units (msg F3)
	typedef enum
	{
		eVolumeCubicMetres = 0,
		eVolumeLitres = 1,
		eVolumeCubicFeet = 2,
		eVolumeUSGallons = 3,
		eVolumeUSMegaGallons = 4
	}VOLUM_UNITES;

	///////////////////////////////////
	struct Value
	{
		unsigned short fraction : 14;
		unsigned short exponent1 : 2;
		unsigned short exponent2 : 4;
		unsigned short sign : 1;
	};

	/// Exemple File Log Data
	
	/*!		D1A,060315,17:30:00,14,1,2							// Header 1
			000000000000000000000000000000000					
			000000000000000000000000000000000000000000000		// Values 1
			*13:45:00,0,13:45:00,0,0000000142,0					// Footer 1

			!A1,060315,17:30:00,14,2,5							// Header 2
			SjFV¥GbbHMÀGÕEHC‚GV¥G €HbbHÕEH
			?hHg·H €HXπH?hH± HabH €H‰9IEÁHX1I”ƒHEÁHG4I‰9I?hH	// Values 2	
			*16:15:00,-0.001355,08:30:00,0.0255802				// Footer 2 */


	//********** Header *********************
	struct BlocHeader
	{
		std::string			m_numChannel;
		std::string			m_channelDescription;
		std::string			m_unit;
		unsigned long		m_time;
		unsigned short		m_logingInterval;
	};


	//******* Footer *************************
	struct BlocFooter
	{
		double			m_valMin;
		double			m_valMax;
		double			m_totaliser;
		std::string		m_timeMin;
		std::string		m_timeMax;
		std::string		m_unitTotaliser;
		bool			m_bDigital;
	};

	//********* BlocData (Header + footer + values) *************
	struct BlocData
	{
		std::string				m_blocHeader;
		std::string				m_stringVal;
		std::string				m_blocFooter;
		BlocHeader				m_header;
		BlocFooter				m_footer;
		std::vector<double>		m_vValues; // time --> value
	};
	typedef boost::shared_ptr<BlocData> BlocDataPtr;

	//*************** FILE BASE ********************************
	class XilogFile
	{
		public:
			virtual ~XilogFile(){}
			virtual void readFile() = 0;
			virtual void decode() = 0;
			virtual void trace() const = 0;
			virtual void unsolicitedSendHistory(std::string &equipmentAddress)=0;
			virtual int				getNumberLineFile() const;
			virtual unsigned long	getTime(std::string &jjMmAa, std::string &hhMmSs) const;
			virtual	unsigned long	getTime2( unsigned long &timeStart, std::string &hhMmSs) const;
			virtual	unsigned long	getMidnightTime(unsigned long &timeStart) const;

			std::string getPathFile() const
				{ return m_pathFile; }

		protected:
			XilogFile(std::string &pathFile){ m_pathFile = pathFile; }
			std::string m_pathFile;
	};
	typedef std::auto_ptr<XilogFile> XilogFilePtr;

	//**************** File Log Data *************************************************
	class FileLogData : public XilogFile
	{
		public:
			explicit FileLogData(std::string &pathFile) : XilogFile(pathFile) {}

			virtual void readFile();
			virtual void decode();
			virtual void unsolicitedSendHistory(std::string &equipmentAddress);
			virtual void trace() const;

			void traceHeader(BlocHeader &bloc) const;
			void traceFooterDigital(BlocFooter &bloc, unsigned long startTime) const;
			void traceFooterAnalog(BlocFooter &bloc, unsigned long startTime) const;
			void traceValues(std::vector<double> &vValues, unsigned long startTime, unsigned short logInterval) const;
			bool decodeBlocHeader(std::string footer, BlocHeader &bloc);
			bool decodeBlocFooter(std::string header, BlocFooter &bloc);

			std::vector<double> decodeDataVal(std::string stringValue);
			std::string			characterToValue(std::string string);

		private:
			std::vector<BlocDataPtr> m_vBlocData;

	};
	
	//************ File Alarm **************************************************
	class FileAlarm : public XilogFile
	{
		public:

			explicit FileAlarm(std::string &pathFile) : XilogFile(pathFile) {}

			virtual void readFile();
			virtual void decode();
			virtual void trace() const;
			virtual void unsolicitedSendHistory(std::string &equipmentAddress);

			void setDataAddress(std::string &channel, std::string &threshold);

			enum AlarmThreshold
			{
				lowThreshold  = 0,
				highThreshold = 1,
			};

		private:
			std::string		m_lineAlarm;
			std::string		m_state;
			std::string		m_channelDescrip;
			std::string		m_unit;
			std::string		m_dataAddress;
			std::string		m_dataAlarmAddress;
			double			m_dataVal;
			unsigned long	m_time;
			bool			m_alarmClear;
			AlarmThreshold	m_alarm;	

	};

	
//-----------------------------------------------------------------------------
/// @brief ReprÈsente une action de dÈcodage du fichier Xilog
	class DevIOIEVTActionFileXilog : public DevIOIEVTAction
	{
		public:
			DevIOIEVTActionFileXilog(std::string xilogFile, std::string &equipmentAdresse, bool typeFile);

			virtual BOOL active();
			virtual VOID start( DevIOIEVTEquipment & equipment );
			virtual VOID processEvent( DevIOIEVTEquipment & equipment );

			void renameFile(std::string extension);

		private:
			std::string m_xilogPathFile;
			std::string m_equipmentAdress;
			bool m_active;
			bool m_typeFile;
			XilogFilePtr m_xilogFile;
			
	};
}}
#endif // DevIOIEVTActionConnect_h
