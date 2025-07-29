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

#ifndef _IESMS_sms_h
#define _IESMS_sms_h

#include "pduIterator.h"
#include <vector>


//ADDRESS
#define ADR_BLOC_MESURE "MESURE_H"
#define ADR_HISTO		"MESURE_H"
#define ADR_BLOC_HISTO	(Interface::global().isIHDC() ? ADR_HISTO : ADR_HISTO)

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
#define ADR_TOT_D1A				"D1A_DAY_TOT"

#define ADR_D2A					"D2A"
#define ADR_TOT_D2A				"D2A_DAY_TOT"

#define ADR_D1B					"D1B"
#define ADR_TOT_D1B				"D1B_DAY_TOT"

#define ADR_D2B					"D2B"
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




namespace DevIO { namespace IESMS {

	DEFINE_ERROR_MESSAGE_EXCEPTION( ErrorType )
	DEFINE_ERROR_MESSAGE_EXCEPTION( ErrorUnsupported )
	DEFINE_ERROR_MESSAGE_EXCEPTION( ErrorHisto )

	//messages
	typedef enum 
	{	
		ProprietaryMsg,				//0 Proprietary message (non-interoperable)
		GenDataChan1ReportMsg,		//1 Generic data channel 1 report message
		AsciiTxtMsg,				//2 ASCII text message
		DailyFlowChan1RegUpdMsg,	//3 Daily flow channel 1 regular update message
		DailyPressChan1RegUpdMsg,	//4 Daily pressure channel 1 regular update message
		DailyFlowChan1RespToReq,	//5 Daily flow channel 1 response to request
		DailyPressChan1RepToReq,	//6 Daily pressure channel 1 response to request
		GenDataChan1RespToReq,		//7 Generic data channel 1 response to request
		GenDataChan2ReportMsg,		//8 Generic data channel 2 report message
		GenDataChan2RespToReq,		//9 Generic data channel 2 response to request
		AsciiTxtMsg2,				//10 ASCII text message
		DailyFlowChan2RegUpdMsg,	//11 Daily flow channel 2 regular update message
		DailyPressChan2RegUpdMsg,	//12 Daily pressure channel 2 regular update message
		DailyFlowChan2RespToReq,	//13 Daily flow channel 2 response to request
		DailyPressChan2RespToReq,	//14 Daily pressure channel 2 response to request
		ExpandCodInteropMsg			//15 Expanded code interoperable messages
	}MSG_TYPE;

	//Channel Description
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


	//*EnTete
	//
	class enTete11Bit
	{
		public:
			enTete11Bit() {}
			enTete11Bit(unsigned short chan) : m_numChannel(chan){}

			void decodePdu( PduIterator &pdu );
			void trace();

			unsigned short	getMois()			const	{ return m_mois; }
			unsigned short	getHeureMsg()		const	{ return m_heureMsg; }
			unsigned short	getHeureData()		const	{ return m_heureData; }
			unsigned short	getJour()			const	{ return m_jour;}
			unsigned short	getAddMsgData1()	const	{ return m_addMsgData1; }
			unsigned short	getAddMsgData2()	const	{ return m_addMsgData2; }
			unsigned short	getAddMsgData3()	const	{ return m_addMsgData2; }
			unsigned short	getTypeMsg()		const	{ return m_typeMsg; }
			unsigned long	getTimeStart()		const	{ return m_timeStart; }
			unsigned long	getLogInterval()	const	{ return m_logInterval; }
			short			getBlockExponent()	const	{ return m_BlockExponent; }
			short			getBlockOffet()		const	{ return m_BlockOffset; }
			bool			getSIMChange()		const	{ return m_SIMChange; }
			std::string		getChannelId()		const	{ return m_channelId; }
			std::string		getUnits()			const	{ return m_units; }
			void setTimeStart();
			void setLogInterval();
			void setChannelIdAndUnit();
			

		protected:
			unsigned short	m_typeMsg;
			unsigned short	m_numChannel;
			unsigned short	m_mois;		//4 bits
			unsigned short	m_heureMsg;	//5
			unsigned short	m_heureData;	//5
			unsigned short	m_jour;		//5
			unsigned short	m_addMsgData1;//8
			unsigned short	m_addMsgData2;
			unsigned short	m_addMsgData3;
			unsigned long	m_timeStart;
			unsigned long	m_logInterval;
			short			m_BlockExponent;		//5
			short			m_BlockOffset;		//11
			bool			m_SIMChange;
			std::string		m_channelId;//1
			std::string		m_units;
			
	};

	class enTete11BitGen : public enTete11Bit
	{
		public:
			enTete11BitGen(){}
			enTete11BitGen(unsigned short chan) : enTete11Bit(chan){}
			void trace();
	};

	class enTete11BitDebit : public enTete11Bit
	{
		public:
			enTete11BitDebit(){}
			enTete11BitDebit(unsigned short chan) : enTete11Bit(chan){}
			void trace();
	};

	class enTete11BitPression : public enTete11Bit
	{
		public:
			enTete11BitPression(){}
			enTete11BitPression(unsigned short chan) : enTete11Bit(chan){}
			void trace();
	};

	//**************** commun F0F1F2F3 ************************
	class enTeteCommunF0F1F2F3
	{
		public:

			short			getNumChan()			const	{return m_numChan;}
			bool			getSIMChange()			const	{return m_SIMChange; }
			std::string		getChannelId()			const	{return m_channelId;}
			_DEVIO_TIME		getDevStartTime()		const	{return m_devStartTime;}

			
			void decodeNumChannel();
			void getIntervalF1F2F3( _DEVIO_TIME & devioTime, const unsigned int &interval );
			void getIntervalF0( _DEVIO_TIME & devioTime, const unsigned int &interval );
			void setTimeStart();
			void setTimeTransmission();

		protected:
			unsigned short  m_numChan;
			unsigned short	m_heureMsg;		//2//1 byte
			unsigned int	m_timeData;		//4 byte
			unsigned long	m_timeTransmission;
			bool			m_SIMChange;		//1 sim changé
			bool			m_updateOrResponse;//0 maj 1 réponse
			bool			m_amPm;	//1 PM
			std::string		m_channelId;
			_DEVIO_TIME		m_devStartTime;	
	};


	///*********** Entete F2 ***************************************************
	class enTeteF0F2 : public enTeteCommunF0F1F2F3
	{
		public:
			enTeteF0F2(short type):m_typeCode(type){}

			void decodePdu( PduIterator &pdu );
			void trace();

			unsigned short	getLogIntervalEnum()	const	{return m_logIntervalEnum;}
			unsigned short	getChannelDescrip()		const	{return m_channelDescrip;}
			unsigned int	getUnitEnum()			const	{return m_unitEnum;}
			short			getTypeCode()			const	{return m_typeCode;}	

		protected:
			short			m_typeCode;
			unsigned short	m_logIntervalEnum;	//1 byte
			unsigned short	m_channelDescrip;
			unsigned short	m_unitEnum;
	};

	//********************* Entete F3 *****************************************
	class enTeteF1F3 : public enTeteCommunF0F1F2F3
	{
		public:
			enTeteF1F3(short type):m_typeCode(type){}

			void decodePdu( PduIterator &pdu );
			void trace();
			
			unsigned long	getMidnightTime()		const	{return m_timeMidnight;}
			unsigned short	getFlowUnitEnum()		const	{return m_flowUnitEnum;}
			unsigned short	getLogIntervalEnum()	const	{return m_logIntervalEnum;}
			short			getTypeCode()			const	{return m_typeCode;}
			double			getTotaliser()			const	{return m_totaliser;}
			std::string		getAddressTotaliser()	const	{return m_addressTotaliser;}

			void setMidnightTime();
			void setAdressTotaliser()
			{
				if( m_channelId == ADR_D1A || m_channelId == ADR_D1B || m_channelId == ADR_D2A || m_channelId == ADR_D2B )
				{
					m_addressTotaliser = m_channelId;
					m_addressTotaliser += "_DAY_TOT";
				}
				else
				{
					m_addressTotaliser = m_channelId;
				}
			}

		protected:
			unsigned short	m_logIntervalEnum;		//4  bits
			unsigned short	m_unitVolumEnum;	//4  bits
			unsigned short	m_flowUnitEnum;
			unsigned long   m_timeMidnight;
			short			m_typeCode;//6  bits
			double			m_totaliser;		//34 bits
			std::string		m_addressTotaliser;

	};

	// ********************** Entete Data Compressed ****************************
	class enTeteCompress
	{
	public:
		enTeteCompress(){}
		
		void decodePdu( PduIterator &pdu );
		void trace();

		unsigned short	getJour()		const	{return m_jour;}
		unsigned short	getMois()		const	{return m_mois;}
		unsigned short	getHeure()		const	{return m_heure;}
		unsigned long	getTimeStart()	const	{return m_timeStart;}

		void setTimeStart();

	private:
		unsigned short	m_jour;		// 5 bits
		unsigned short	m_mois;		// 4 bits
		unsigned short	m_heure;		// 5 bits
		unsigned long	m_timeStart;
	};


	//********** Message 11 bit *****************
	class msgData11b
	{
		public:
			msgData11b(){}
			msgData11b(unsigned short chan) : m_channel(chan){}

			void decodePdu( PduIterator &pdu,  enTete11Bit enTete);
			unsigned short	getChannel()	const	{return m_channel;}

		protected:
			unsigned short				m_channel;
			std::vector<double>			m_vecData;
			std::vector<unsigned long>	m_vecTime;
			
	};

	//*********** message 11  générique **********************
	class msgDataGen11b : public msgData11b
	{
		public:
			msgDataGen11b(){}
			msgDataGen11b(unsigned short chan) : msgData11b(chan){}
			void trace();
			void unsolicitedSend(const std::string & callAdr, const std::string & adr, enTete11Bit enTete);

		protected:
			unsigned short m_unite;
	};


	//********** message 11 débit ******************************
	class msgDataDebit11b : public msgData11b
	{
		public:
			msgDataDebit11b() : m_midnightTime(0), m_flowTotal(0){}
			msgDataDebit11b(unsigned short chan) : msgData11b(chan), m_midnightTime(0), m_flowTotal(0){}
			void unsolicitedSend(const std::string & callAdr, const std::string & adr, enTete11Bit enTete);
			void trace();
			void setMidnightTime(unsigned long startTime);
			void setFlowTotal(unsigned short addMsg1, unsigned short addMsg2, unsigned short addMsg3);

		protected:
			unsigned long	m_midnightTime;
			unsigned int	m_flowTotal;
	};

		// ************* message 11  pression ****************************
	class msgDataPression11b : public msgData11b
	{
		public:
			msgDataPression11b() : m_pressionMini(0), m_pressionMaxi(0){}
			msgDataPression11b(unsigned short chan) : msgData11b(chan), m_pressionMini(0), m_pressionMaxi(0){}
			void unsolicitedSend(const std::string & callAdr, const std::string & adr, enTete11Bit enTete);
			void trace();
			void setPressMinMax(unsigned short addMsg1, unsigned short addMsg2, unsigned short addMsg3);


		protected:
			unsigned short	m_pressionMini;	//durant la période d'enregistrement
			unsigned short	m_pressionMaxi;	// ""
	};

	//10 bits
	//*************** commun 10bits *************************************
	class msgDataF0F1F2F3
	{
	public:
		msgDataF0F1F2F3(){}
		msgDataF0F1F2F3(short typeCode):m_typeCode(typeCode){}

		void trace();	

	protected:
		short						m_typeCode;
		unsigned short				m_intervalLog;
		unsigned long				m_timeStart;
		double						m_min;
		double						m_max;
		std::vector<double>			m_vecData;
		std::vector<unsigned long>	m_vecTime;
		std::vector<_DEVIO_TIME>	m_vecDevTime;
	};

	//*********** Message F2 & F0 **************************************
	class msgDataF0F2 : public msgDataF0F1F2F3 
	{
		public:
			msgDataF0F2(){}
			msgDataF0F2(short typeCode):msgDataF0F1F2F3(typeCode){}

			void decodePdu( PduIterator &pdu, enTeteF0F2 enTete );
			void unsolicitedSend(const std::string & callAdr, const std::string & adr, enTeteF0F2 enTete);
			unsigned short getChanDEscript(){return m_chanDescript;}

		protected:
			unsigned short	m_chanDescript;
			unsigned short	m_unitEnum;
	};

	//************ Message F3 & F1 **************************************
	class msgDataF1F3 : public msgDataF0F1F2F3 
	{
		public:
			msgDataF1F3(){}
			msgDataF1F3(short typeCode):msgDataF0F1F2F3(typeCode){}

			void decodePdu( PduIterator &pdu, enTeteF1F3 enTete );
			void unsolicitedSend(const std::string & callAdr, const std::string & adr, enTeteF1F3 enTete);

		protected:
			double			m_totalFlow;
			unsigned short	m_unitEnumInLogInterval;
			unsigned short	m_unitEnumInLogAddMsg;
	};

	//******************** Message Data Compressed ****************************
	class msgDataCompress
	{
		public:
			msgDataCompress() : m_maxFlowVal(96), m_maxPressVal(96), m_channelAddressFlow(ADR_D1A) , m_channelAddressPress(ADR_A1){ }
			void decodePdu( PduIterator &pdu, enTeteCompress enTete );
			void unsolicitedSend(const std::string & callAdr, const std::string & adr, enTeteCompress enTete);
			void trace();

		protected:
			unsigned short					m_maxFlowVal;
			unsigned short					m_flowExponent;	// 3
			unsigned short					m_maxPressVal;
			unsigned short					m_minPressMantiss;		// 8
			unsigned short					m_maxPressMantiss;		// 8
			unsigned short					m_pressExponent;			// 3
			short							m_minFlowMantiss;			// 11 bits
			short							m_maxFlowMantiss;			// 11 bits
			double							m_totalFlow;
			double							m_minFlow;
			double							m_maxFlow;
			double							m_minPress;
			double							m_maxPress;
			std::string						m_channelAddressFlow;
			std::string						m_channelAddressPress;
			std::vector<unsigned short>		m_vecFlowVal;	// 7
			std::vector<unsigned short>		m_vecPressVal;	// 4
			std::vector<unsigned long>		m_vecTime;
			
	};

	//
	/// ******************  Message Base **************************
	class msgBase
	{
		public:
			virtual ~msgBase(){}
			virtual void decodePdu( PduIterator &pdu )=0;
			virtual void unsolicitedSend( const std::string & callAdr, const std::string & adr )=0;
			virtual void trace()=0;
	};
	typedef std::auto_ptr<msgBase> MsgPtr;

	//******************************************************************************
	template <class T_EnTete, class T_MsgData>
	class message : public msgBase
	{
		public:
			message()
			{
				m_enTete = std::auto_ptr<T_EnTete>(new T_EnTete());
				m_msgData = std::auto_ptr<T_MsgData>(new T_MsgData());
			}

			template <typename T>
			message(T t)
			{
				m_enTete = std::auto_ptr<T_EnTete>(new T_EnTete(t));
				m_msgData = std::auto_ptr<T_MsgData>(new T_MsgData(t));
			}

			virtual void decodePdu( PduIterator &pdu )
			{
				m_enTete->decodePdu(pdu);
				m_msgData->decodePdu(pdu, *m_enTete);
			}

			virtual void unsolicitedSend(const std::string & callAdr, const std::string & adr)
			{	
				m_msgData->unsolicitedSend(callAdr, adr, *m_enTete);
			}

			virtual void trace()
			{
				if( m_enTete.get() )
					m_enTete->trace();

				if( m_msgData.get() )
					m_msgData->trace();
			}

		private:
			std::auto_ptr<T_EnTete> m_enTete;
			std::auto_ptr<T_MsgData> m_msgData;
	};

	//******************** sms binaire **********************************************
	class smsXilog
	{
		public:
			smsXilog(std::string callAdr,std::string adr){m_callAdr=callAdr; m_Adr=adr;}
			~smsXilog();
			void decodePdu( PduIterator &pdu );
			void unsolicitedSend();
			std::string getCallAdr(){return m_callAdr;}
			std::string getAdr(){return m_Adr;}

		private:
			std::string m_callAdr;
			std::string m_Adr;
			MsgPtr m_message;
	};

	//******************* sms text (ASCII)  *************************************************
	class smsXilogAscii
	{
		public:

			smsXilogAscii(std::string callAdr,std::string adr){m_callAdr=callAdr; m_Adr=adr;}
			~smsXilogAscii();
			void unsolicitedSend();
			void decodeSms(std::string &sms);
			void trace();
			void tokenize( std::vector<std::string> &smsField, std::string sms, std::string delim );
			void setTime(std::string &jjMmAa, std::string &hhMmSs);
			void setDataAddress(std::string &channel, std::string &threshold);
			
			enum AlarmThreshold
			{
				lowThreshold  = 0,
				highThreshold = 1,
			};

		private:

			std::string m_callAdr;
			std::string m_Adr;
			std::string m_state;
			std::string m_channelDescrip;
			std::string m_unit;
			std::string m_dataAddress;
			std::string m_dataAlarmAddress;
			double m_dataVal;
			unsigned long m_time;
			bool m_alarmClear;
			AlarmThreshold m_alarm;			
	};

}}

#endif