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


// Résumé de tous les types implémentés, dans l'ordre de la spécification
//
// *********** Confirmed Service Productions ***********
//
// BACnetConfirmedServiceChoice
//
//
// *********** Confirmed Alarm and Event Services ***********
//
// ConfirmedCOVNotificationRequest
// ConfirmedEventNotificationRequest
//
//
// *********** Confirmed Object Access Services ***********
//
// ReadPropertyRequest
// ReadPropertyAck
// ReadPropertyMultipleRequest
// ReadPropertyMultipleAck
// ReadRangeRequest
// ReadRangeAck
// WritePropertyRequest
//
//
// *********** Unconfirmed Request Productions ***********
//
// BACnetUnconfirmedServiceChoice
//
//
// *********** Unconfirmed Alarm and Event Services ***********
//
// UnconfirmedEventNotificationRequest
//
//
// *********** Unconfirmed Remote Device Management Services ***********
//
// IAmRequest
// IHaveRequest
// TimeSynchronizationRequest
// UTCTimeSynchronizationRequest
// WhoHasRequest
// WhoIsRequest
//
//
// *********** Error Productions ***********
//
// BACnetAbortReason
// BACnetRejectReason
// Error
//
//
// *********** Base Types ***********
//
// BACnetAddress
// BACnetAddressBinding
// BACnetBinaryPV
// BACnetCalendarEntry
// BACnetDailySchedule
// BACnetDateRange
// BACnetDateTime
// BACnetDeviceObjectPropertyReference
// BACnetDeviceObjectPropertyValue
// BACnetDeviceStatus
// BACnetEngineeringUnits
// BACnetEventState
// BACnetEventTransitionBits
// BACnetEventType
// BACnetLifeSafetyMode
// BACnetLifeSafetyOperation
// BACnetLifeSafetyState
// BACnetLogRecord
// BACnetLogStatus
// BACnetNotificationParameters
// BACnetNotifyType
// BACnetObjectType
// BACnetObjectTypesSupported
// BACnetPolarity
// BACnetPriorityArray
// BACnetPriorityValue
// BACnetProgramError
// BACnetProgramRequest
// BACnetProgramState
// BACnetPropertyIdentifier
// BACnetPropertyReference
// BACnetPropertyStates
// BACnetPropertyValue
// BACnetReliability
// BACnetResultFlags
// BACnetSegmentation
// BACnetServicesSupported
// BACnetSpecialEvent
// BACnetStatusFlags
// BACnetTimeStamp
// BACnetTimeValue
// BACnetWeekNDay
// ReadAccessResult
// ReadAccessSpecification


#ifndef _bacnetie_DataTypes_h_
#define _bacnetie_DataTypes_h_

#include "BACnetIE/DataTag.h"

namespace DevIO { namespace BACnetIE { namespace ASN
{

	// *********** Base Types ***********

	ASN_SEQUENCE( BACnetAddress )
	{
		UnsignedIntegerTag	networkNumber;
		OctetStringTag		macAddress;

		SET_TAG_FIELDS
		{
			ADD_APPLICATION_TAG_REQUIRED( networkNumber );
			ADD_APPLICATION_TAG_REQUIRED( macAddress );
		};
	};


	ASN_SEQUENCE( BACnetAddressBinding )
	{
		BACnetObjectIdentifierTag	deviceObjectIdentifier;
		BACnetAddress				deviceAddress;

		SET_TAG_FIELDS
		{
			ADD_APPLICATION_TAG_REQUIRED( deviceObjectIdentifier );
			ADD_APPLICATION_TAG_REQUIRED( deviceAddress );
		};
	};


	ASN_ENUMERATED( BACnetBinaryPV )
	{
		#define TAG_VALUES( V ) \
			V( Inactive,	0 ) \
			V( Active,		1 ) \

		SET_TAG_VALUES
		#undef TAG_VALUES
	};


	ASN_SEQUENCE( BACnetDateRange )
	{
		DateTag	startDate;
		DateTag	endDate;

		SET_TAG_FIELDS
		{
			ADD_APPLICATION_TAG_REQUIRED( startDate );
			ADD_APPLICATION_TAG_REQUIRED( endDate );
		};
	};


	ASN_SEQUENCE( BACnetDateTime )
	{
		DateTag	date;
		TimeTag	time;

		SET_TAG_FIELDS
		{
			ADD_APPLICATION_TAG_REQUIRED( date );
			ADD_APPLICATION_TAG_REQUIRED( time );
		};
	};


	ASN_ENUMERATED( BACnetDeviceStatus )
	{
		#define TAG_VALUES( V ) \
			V( Operational,			0 ) \
			V( OperationalReadOnly,	1 ) \
			V( DownloadRequired,	2 ) \
			V( DownloadInProgress,	3 ) \
			V( NonOperational,		4 ) \
			V( BackupInProgress,	5 ) \

		SET_TAG_VALUES
		#undef TAG_VALUES
	};


	ASN_ENUMERATED( BACnetEngineeringUnits )
	{
		#define TAG_VALUES( V ) \
			/* Acceleration */ \
			V( MetersPerSecondPerSecond,			166 ) \
			\
			/* Area */ \
			V( SquareMeters,						0 ) \
			V( SquareCentimeters,					116 ) \
			V( SquareFeet,							1 ) \
			V( SquareInches,						115 ) \
			\
			/* Currency */ \
			V( Currency1,							105 ) \
			V( Currency2,							106 ) \
			V( Currency3,							107 ) \
			V( Currency4,							108 ) \
			V( Currency5,							109 ) \
			V( Currency6,							110 ) \
			V( Currency7,							111 ) \
			V( Currency8,							112 ) \
			V( Currency9,							113 ) \
			V( Currency10,							114 ) \
			\
			/* Electrical */ \
			V( Milliamperes,						2 ) \
			V( Amperes,								3 ) \
			V( AmperesPerMeter,						167 ) \
			V( AmperesPerSquareMeter,				168 ) \
			V( AmpereSquareMeters,					169 ) \
			V( Decibels,							199 ) \
			V( DecibelsMillivolt,					200 ) \
			V( DecibelsVolt,						201 ) \
			V( Farads,								170 ) \
			V( Henrys,								171 ) \
			V( Ohms,								4 ) \
			V( OhmMeterSquaredPerMeter,				237 ) \
			V( OhmMeters,							172 ) \
			V( Milliohms,							145 ) \
			V( Kilohms,								122 ) \
			V( Megohms,								123 ) \
			V( Microsiemens,						190 ) \
			V( Millisiemens,						202 ) \
			V( Siemens,								173 ) /* 1 mho equals 1 siemens */ \
			V( SiemensPerMeter,						174 ) \
			V( Teslas,								175 ) \
			V( Volts,								5 ) \
			V( Millivolts,							124 ) \
			V( Kilovolts,							6 ) \
			V( Megavolts,							7 ) \
			V( VoltAmperes,							8 ) \
			V( KilovoltAmperes,						9 ) \
			V( MegavoltAmperes,						10 ) \
			V( VoltAmperesReactive,					11 ) \
			V( KilovoltAmperesReactive,				12 ) \
			V( MegavoltAmperesReactive,				13 ) \
			V( VoltsPerDegreeKelvin,				176 ) \
			V( VoltsPerMeter,						177 ) \
			V( DegreesPhase,						14 ) \
			V( PowerFactor,							15 ) \
			V( Webers,								178 ) \
			V( AmpereSeconds,						238 ) \
			V( VoltAmpereHours,						239 ) \
			V( KilovoltAmpereHours,					240 ) \
			V( MegavoltAmpereHours,					241 ) \
			V( VoltAmpereHoursReactive,				242 ) \
			V( KilovoltAmpereHoursReactive,			243 ) \
			V( MegavoltAmpereHoursReactive,			244 ) \
			V( VoltSquareHours,						245 ) \
			V( AmpereSquareHours,					246 ) \
			\
			/* Energy */ \
			V( Joules,								16 ) \
			V( Kilojoules,							17 ) \
			V( KilojoulesPerKilogram,				125 ) \
			V( Megajoules,							126 ) \
			V( WattHours,							18 ) \
			V( KilowattHours,						19 ) \
			V( MegawattHours,						146 ) \
			V( WattHoursReactive,					203 ) \
			V( KilowattHoursReactive,				204 ) \
			V( MegawattHoursReactive,				205 ) \
			V( Btus,								20 ) \
			V( KiloBtus,							147 ) \
			V( MegaBtus,							148 ) \
			V( Therms,								21 ) \
			V( TonHours,							22 ) \
			\
			/* Enthalpy */ \
			V( JoulesPerKilogramDryAir,				23 ) \
			V( KilojoulesPerKilogramDryAir,			149 ) \
			V( MegajoulesPerKilogramDryAir,			150 ) \
			V( BtusPerPoundDryAir,					24 ) \
			V( BtusPerPound,						117 ) \
			\
			/* Entropy */ \
			V( JoulesPerDegreeKelvin,				127 ) \
			V( KilojoulesPerDegreeKelvin,			151 ) \
			V( MegajoulesPerDegreeKelvin,			152 ) \
			V( JoulesPerKilogramDegreeKelvin,		128 ) \
			\
			/*  Force */ \
			V( Newton,								153 ) \
			\
			/* Frequency */ \
			V( CyclesPerHour,						25 ) \
			V( CyclesPerMinute,						26 ) \
			V( Hertz,								27 ) \
			V( Kilohertz,							129 ) \
			V( Megahertz,							130 ) \
			V( PerHour,								131 ) \
			\
			/* Humidity */ \
			V( GramsOfWaterPerKilogramDryAir,		28 ) \
			V( PercentRelativeHumidity,				29 ) \
			\
			/* Length */ \
			V( Micrometers,	194 ) \
			V( Millimeters,							30 ) \
			V( Centimeters,							118 ) \
			V( Kilometers,							193 ) \
			V( Meters,								31 ) \
			V( Inches,								32 ) \
			V( Feet,								33 ) \
			\
			/* Light */ \
			V( Candelas,							179 ) \
			V( CandelasPerSquareMeter,				180 ) \
			V( WattsPerSquareFoot,					34 ) \
			V( WattsPerSquareMeter,					35 ) \
			V( Lumens,								36 ) \
			V( Luxes,								37 ) \
			V( FootCandles,							38 ) \
			\
			/* Mass */ \
			V( Milligrams,							196 ) \
			V( Grams,								195 ) \
			V( Kilograms,							39 ) \
			V( PoundsMass,							40 ) \
			V( Tons,								41 ) \
			\
			/* Mass Flow */ \
			V( GramsPerSecond,						154 ) \
			V( GramsPerMinute,						155 ) \
			V( KilogramsPerSecond,					42 ) \
			V( KilogramsPerMinute,					43 ) \
			V( KilogramsPerHour,					44 ) \
			V( PoundsMassPerSecond,					119 ) \
			V( PoundsMassPerMinute,					45 ) \
			V( PoundsMassPerHour,					46 ) \
			V( TonsPerHour,							156 ) \
			\
			/* Power */ \
			V( Milliwatts,							132 ) \
			V( Watts,								47 ) \
			V( Kilowatts,							48 ) \
			V( Megawatts,							49 ) \
			V( BtusPerHour,							50 ) \
			V( KiloBtusPerHour,						157 ) \
			V( JoulePerHours,						247 ) \
			V( Horsepower,							51 ) \
			V( TonsRefrigeration,					52 ) \
			\
			/* Pressure */ \
			V( Pascals,								53 ) \
			V( Hectopascals,						133 ) \
			V( Kilopascals,							54 ) \
			V( Millibars,							134 ) \
			V( Bars,								55 ) \
			V( PoundsForcePerSquareInch,			56 ) \
			V( MillimetersOfWater,					206 ) \
			V( CentimetersOfWater,					57 ) \
			V( InchesOfWater,						58 ) \
			V( MillimetersOfMercury,				59 ) \
			V( CentimetersOfMercury,				60 ) \
			V( InchesOfMercury,						61 ) \
			\
			/* Temperature */ \
			V( DegreesCelsius,						62 ) \
			V( DegreesKelvin,						63 ) \
			V( DegreesKelvinPerHour,				181 ) \
			V( DegreesKelvinPerMinute,				182 ) \
			V( DegreesFahrenheit,					64 ) \
			V( DegreeDaysCelsius,					65 ) \
			V( DegreeDaysFahrenheit,				66 ) \
			V( DeltaDegreesFahrenheit,				120 ) \
			V( DeltaDegreesKelvin,					121 ) \
			\
			/* Time */ \
			V( Years,								67 ) \
			V( Months,								68 ) \
			V( Weeks,								69 ) \
			V( Days,								70 ) \
			V( Hours,								71 ) \
			V( Minutes,								72 ) \
			V( Seconds,								73 ) \
			V( HundredthsSeconds,					158 ) \
			V( Milliseconds,						159 ) \
			\
			/* Torque */ \
			V( NewtonMeters,						160 ) \
			\
			/* Velocity */ \
			V( MillimetersPerSecond,				161 ) \
			V( MillimetersPerMinute,				162 ) \
			V( MetersPerSecond,						74 ) \
			V( MetersPerMinute,						163 ) \
			V( MetersPerHour,						164 ) \
			V( KilometersPerHour,					75 ) \
			V( FeetPerSecond,						76 ) \
			V( FeetPerMinute,						77 ) \
			V( MilesPerHour,						78 ) \
			\
			/* Volume */ \
			V( CubicFeet,							79 ) \
			V( CubicMeters,							80 ) \
			V( ImperialGallons,						81 ) \
			V( Milliliters,							197 ) \
			V( Liters,								82 ) \
			V( UsGallons,							83 ) \
			\
			/* Volumetric Flow */ \
			V( CubicFeetPerSecond,					142 ) \
			V( CubicFeetPerMinute,					84 ) \
			V( MillionStandardCubicFeetPerMinute,	254 ) \
			V( CubicFeetPerHour,					191 ) \
			V( CubicFeetPerDay,						248 ) \
			V( StandardCubicFeetPerDay,				47808 ) \
			V( MillionStandardCubicFeetPerDay,		47809 ) \
			V( ThousandCubicFeetPerDay,				47810 ) \
			V( ThousandStandardCubicFeetPerDay,		47811 ) \
			V( PoundsMassPerDay,					47812 ) \
			V( CubicMetersPerSecond,				85 ) \
			V( CubicMetersPerMinute,				165 ) \
			V( CubicMetersPerHour,					135 ) \
			V( CubicMetersPerDay,					249 ) \
			V( ImperialGallonsPerMinute,			86 ) \
			V( MillilitersPerSecond,				198 ) \
			V( LitersPerSecond,						87 ) \
			V( LitersPerMinute,						88 ) \
			V( LitersPerHour,						136 ) \
			V( UsGallonsPerMinute,					89 ) \
			\
			/* Other */ \
			V( DegreesAngular,						90 ) \
			V( DegreesCelsiusPerHour,				91 ) \
			V( DegreesCelsiusPerMinute,				92 ) \
			V( DegreesFahrenheitPerHour,			93 ) \
			V( DegreesFahrenheitPerMinute,			94 ) \
			V( JouleSeconds,						183 ) \
			V( KilogramsPerCubicMeter,				186 ) \
			V( KilowattHoursPerSquareMeter,			137 ) \
			V( KilowattHoursPerSquareFoot,			138 ) \
			V( WattHoursPerCubicMeter,				250 ) \
			V( JoulesPerCubicMeter,					251 ) \
			V( MegajoulesPerSquareMeter,			139 ) \
			V( MegajoulesPerSquareFoot,				140 ) \
			V( MolePercent,							252 ) \
			V( NoUnits,								95 ) \
			V( NewtonSeconds,						187 ) \
			V( NewtonsPerMeter,						188 ) \
			V( PartsPerMillion,						96 ) \
			V( PartsPerBillion,						97 ) \
			V( PascalSeconds,						253 ) \
			V( Percent,								98 ) \
			V( PercentObscurationPerFoot,			143 ) \
			V( PercentObscurationPerMeter,			144 ) \
			V( PercentPerSecond,					99 ) \
			V( PerMinute,							100 ) \
			V( PerSecond,							101 ) \
			V( PsiPerDegreeFahrenheit,				102 ) \
			V( Radians,								103 ) \
			V( RadiansPerSecond,					184 ) \
			V( RevolutionsPerMinute,				104 ) \
			V( SquareMetersPerNewton,				185 ) \
			V( WattsPerMeterPerDegreeKelvin,		189 ) \
			V( WattsPerSquareMeterDegreeKelvin,		141 ) \
			V( PerMille,							207 ) \
			V( GramsPerGram,						208 ) \
			V( KilogramsPerKilogram,				209 ) \
			V( GramsPerKilogram,					210 ) \
			V( MilligramsPerGram,					211 ) \
			V( MilligramsPerKilogram,				212 ) \
			V( GramsPerMilliliter,					213 ) \
			V( GramsPerLiter,						214 ) \
			V( MilligramsPerLiter,					215 ) \
			V( MicrogramsPerLiter,					216 ) \
			V( GramsPerCubicMeter,					217 ) \
			V( MilligramsPerCubicMeter,				218 ) \
			V( MicrogramsPerCubicMeter,				219 ) \
			V( NanogramsPerCubicMeter,				220 ) \
			V( GramsPerCubicCentimeter,				221 ) \
			V( Becquerels,							222 ) \
			V( Kilobecquerels,						223 ) \
			V( Megabecquerels,						224 ) \
			V( Gray,								225 ) \
			V( Milligray,							226 ) \
			V( Microgray,							227 ) \
			V( Sieverts,							228 ) \
			V( Millisieverts,						229 ) \
			V( Microsieverts,						230 ) \
			V( MicrosievertsPerHour,				231 ) \
			V( Millirems,							47814 ) \
			V( MilliremsPerHour,					47815 ) \
			V( DecibelsA,							232 ) \
			V( NephelometricTurbidityUnit,			233 ) \
			V( Ph,									234 ) \
			V( GramsPerSquareMeter,					235 ) \
			V( MinutesPerDegreeKelvin,				236 ) \

		SET_TAG_VALUES
		#undef TAG_VALUES
	};


	ASN_ENUMERATED( BACnetEventState )
	{
		#define TAG_VALUES( V ) \
			V( Normal,			0 ) \
			V( Fault,			1 ) \
			V( Offnormal,		2 ) \
			V( HighLimit,		3 ) \
			V( LowLimit,		4 ) \
			V( LifeSafetyAlarm,	5 ) \

		SET_TAG_VALUES
		#undef TAG_VALUES
	};


	ASN_BIT_STRING( BACnetEventTransitionBits, 3 )
	{
		#define TAG_INDEXES( I ) \
			I( ToOffnormal,		0 ) \
			I( ToFault,			1 ) \
			I( ToNormal,		2 ) \

		SET_TAG_INDEXES
		#undef TAG_INDEXES
	};


	ASN_ENUMERATED( BACnetEventType )
	{
		#define TAG_VALUES( V ) \
			V( ChangeOfBitstring,	0 ) \
			V( ChangeOfState,		1 ) \
			V( ChangeOfValue,		2 ) \
			V( CommandFailure,		3 ) \
			V( FloatingLimit,		4 ) \
			V( OutOfRange,			5 ) \
			/* context tag 7 is deprecated */ \
			V( ChangeOfLifeSafety,	8 ) \
			V( Extended,			9 ) \
			V( BufferReady,			10 ) \
			V( UnsignedRange,		11 ) \

		SET_TAG_VALUES
		#undef TAG_VALUES
	};


	ASN_ENUMERATED( BACnetLifeSafetyMode )
	{
		#define TAG_VALUES( V ) \
			V( Off,							0 ) \
			V( On,							1 ) \
			V( Test,						2 ) \
			V( Manned,						3 ) \
			V( Unmanned,					4 ) \
			V( Armed,						5 ) \
			V( Disarmed,					6 ) \
			V( Prearmed,					7 ) \
			V( Slow,						8 ) \
			V( Fast,						9 ) \
			V( Disconnected,				10 ) \
			V( Enabled,						11 ) \
			V( Disabled,					12 ) \
			V( AutomaticReleaseDisabled,	13 ) \
			V( Default,						14 ) \

		SET_TAG_VALUES
		#undef TAG_VALUES
	};


	ASN_ENUMERATED( BACnetLifeSafetyOperation )
	{
		#define TAG_VALUES( V ) \
			V( None,						0 ) \
			V( Silence,						1 ) \
			V( SilenceAudible,				2 ) \
			V( SilenceVisual,				3 ) \
			V( Reset,						4 ) \
			V( ResetAlarm,					5 ) \
			V( ResetFault,					6 ) \
			V( Unsilence,					7 ) \
			V( UnsilenceAudible,			8 ) \
			V( UnsilenceVisual,				9 ) \

		SET_TAG_VALUES
		#undef TAG_VALUES
	};


	ASN_ENUMERATED( BACnetLifeSafetyState )
	{
		#define TAG_VALUES( V ) \
			V( Quite,						0 ) \
			V( PreAlarm,					1 ) \
			V( Alarm,						2 ) \
			V( Fault,						3 ) \
			V( FaultPreAlarm,				4 ) \
			V( FaultAlarm,					5 ) \
			V( NotReady,					6 ) \
			V( Active,						7 ) \
			V( Tamper,						8 ) \
			V( TestAlarm,					9 ) \
			V( TestActive,					10 ) \
			V( TestFault,					11 ) \
			V( TestFaultAlarm,				12 ) \
			V( Holdup,						13 ) \
			V( Duress,						14 ) \
			V( TamperAlarm,					15 ) \
			V( Abnormal,					16 ) \
			V( EmergencyPower,				17 ) \
			V( Delayed,						18 ) \
			V( Blocked,						19 ) \
			V( LocalAlarm,					20 ) \
			V( GeneralAlarm,				21 ) \
			V( Supervisory,					22 ) \
			V( TestSupervisory,				23 ) \

		SET_TAG_VALUES
		#undef TAG_VALUES
	};


	ASN_BIT_STRING( BACnetLogStatus, 2 )
	{
		#define TAG_INDEXES( I ) \
			I( LogDisabled,		0 ) \
			I( BufferPurged,	1 ) \

		SET_TAG_INDEXES
		#undef TAG_INDEXES
	};


	ASN_ENUMERATED( BACnetNotifyType )
	{
		#define TAG_VALUES( V ) \
			V( Alarm,			0 ) \
			V( Event,			1 ) \
			V( AckNotification,	2 ) \

		SET_TAG_VALUES
		#undef TAG_VALUES
	};


	ASN_ENUMERATED( BACnetObjectType )
	{
		#define TAG_VALUES( V ) \
			V( Accumulator,			23 ) \
			V( AnalogInput,			0 ) \
			V( AnalogOutput,		1 ) \
			V( AnalogValue,			2 ) \
			V( Averaging,			18 ) \
			V( BinaryInput,			3 ) \
			V( BinaryOutput,		4 ) \
			V( BinaryValue,			5 ) \
			V( Calendar,			6 ) \
			V( Command,				7 ) \
			V( Device,				8 ) \
			V( EventEnrollment,		9 ) \
			V( File,				10 ) \
			V( Group,				11 ) \
			V( LifeSafetyPoint,		21 ) \
			V( LifeSafetyZone,		22 ) \
			V( Loop,				12 ) \
			V( MultiStateInput,		13 ) \
			V( MultiStateOutput,	14 ) \
			V( MultiStateValue,		19 ) \
			V( NotificationClass,	15 ) \
			V( Program,				16 ) \
			V( PulseConverter,		24 ) \
			V( Schedule,			17 ) \
			V( TrendLog,			20 ) \

		SET_TAG_VALUES
		#undef TAG_VALUES
	};


	ASN_BIT_STRING( BACnetObjectTypesSupported, 25 )
	{
		#define TAG_INDEXES( I ) \
			I( AnalogInput,			0 ) \
			I( AnalogOutput,		1 ) \
			I( AnalogValue,			2 ) \
			I( BinaryInput,			3 ) \
			I( BinaryOutput,		4 ) \
			I( BinaryValue,			5 ) \
			I( Calendar,			6 ) \
			I( Command,				7 ) \
			I( Device,				8 ) \
			I( EventEnrollment,		9 ) \
			I( File,				10 ) \
			I( Group,				11 ) \
			I( Loop,				12 ) \
			I( MultiStateInput,		13 ) \
			I( MultiStateOutput,	14 ) \
			I( NotificationClass,	15 ) \
			I( Program,				16 ) \
			I( Schedule,			17 ) \
			I( Averaging,			18 ) \
			I( MultiStateValue,		19 ) \
			I( TrendLog,			20 ) \
			I( LifeSafetyPoint,		21 ) \
			I( LifeSafetyZone,		22 ) \
			I( Accumulator,			23 ) \
			I( PulseConverter,		24 ) \

		SET_TAG_INDEXES
		#undef TAG_INDEXES
	};


	ASN_ENUMERATED( BACnetPolarity )
	{
		#define TAG_VALUES( V ) \
			V( Normal,			0 ) \
			V( Reverse,			1 ) \

		SET_TAG_VALUES
		#undef TAG_VALUES
	};


	ASN_CHOICE( BACnetPriorityValue )
	{
		NullTag				null;
		RealTag				real;
		BACnetBinaryPV		binary;
		UnsignedIntegerTag	integer;
		AnyTag				constructedValue;

		SET_TAG_FIELDS
		{
			ADD_APPLICATION_TAG( null );
			ADD_APPLICATION_TAG( real );
			ADD_APPLICATION_TAG( binary );
			ADD_APPLICATION_TAG( integer );
			ADD_CONTEXT_TAG( 0,  constructedValue );
		};
	};


	typedef SequenceOf<BACnetPriorityValue> BACnetPriorityArray;


	ASN_ENUMERATED( BACnetProgramError )
	{
		#define TAG_VALUES( V ) \
			V( Normal,			0 ) \
			V( LoadFailed,		1 ) \
			V( Internal,		2 ) \
			V( Program,			3 ) \
			V( Other,			4 ) \

		SET_TAG_VALUES
		#undef TAG_VALUES
	};


	ASN_ENUMERATED( BACnetProgramRequest )
	{
		#define TAG_VALUES( V ) \
			V( Ready,			0 ) \
			V( Load,			1 ) \
			V( Run,				2 ) \
			V( Halt,			3 ) \
			V( Restart,			4 ) \
			V( Unload,			5 ) \

		SET_TAG_VALUES
		#undef TAG_VALUES
	};


	ASN_ENUMERATED( BACnetProgramState )
	{
		#define TAG_VALUES( V ) \
			V( Idle,			0 ) \
			V( Loading,			1 ) \
			V( Running,			2 ) \
			V( Waiting,			3 ) \
			V( Halted,			4 ) \
			V( Unloading,		5 ) \

		SET_TAG_VALUES
		#undef TAG_VALUES
	};


	ASN_ENUMERATED( BACnetPropertyIdentifier )
	{
		#define TAG_VALUES( V ) \
			V( AcceptedModes,					175 ) \
			V( AckedTransitions,				0 ) \
			V( AckRequired,						1 ) \
			V( Action,							2 ) \
			V( ActionText,						3 ) \
			V( ActiveText,						4 ) \
			V( ActiveVtSessions,				5 ) \
			V( ActiveCovSubscriptions,			152 ) \
			V( AdjustValue,						176 ) \
			V( AlarmValue,						6 ) \
			V( AlarmValues,						7 ) \
			V( All,								8 ) \
			V( AllWritesSuccessful,				9 ) \
			V( ApduSegmentTimeout,				10 ) \
			V( ApduTimeout,						11 ) \
			V( ApplicationSoftwareVersion,		12 ) \
			V( Archive,							13 ) \
			V( AttemptedSamples,				124 ) \
			V( AutoSlaveDiscovery,				169 ) \
			V( AverageValue,					125 ) \
			V( BackupFailureTimeout,			153 ) \
			V( Bias,							14 ) \
			V( BufferSize,						126 ) \
			V( ChangeOfStateCount,				15 ) \
			V( ChangeOfStateTime,				16 ) \
			/* the property in this place was deleted (18), */ \
			V( ClientCovIncrement,				127 ) \
			V( ConfigurationFiles,				154 ) \
			V( ControlledVariableReference,		19 ) \
			V( ControlledVariableUnits,			20 ) \
			V( ControlledVariableValue,			21 ) \
			V( Count,							177 ) \
			V( CountBeforeChange,				178 ) \
			V( CountChangeTime,					179 ) \
			V( CovIncrement,					22 ) \
			V( CovPeriod,						180 ) \
			V( CovResubscriptionInterval,		128 ) \
			/* CurrentNotifyTime (129), This property was deleted in version 1 revision 3. */ \
			V( DatabaseRevision,				155 ) \
			V( DateList,						23 ) \
			V( DaylightSavingsStatus,			24 ) \
			V( Deadband,						25 ) \
			V( DerivativeConstant,				26 ) \
			V( DerivativeConstantUnits,			27 ) \
			V( Description,						28 ) \
			V( DescriptionOfHalt,				29 ) \
			V( DeviceAddressBinding,			30 ) \
			V( DeviceType,						31 ) \
			V( DirectReading,					156 ) \
			V( EffectivePeriod,					32 ) \
			V( ElapsedActiveTime,				33 ) \
			V( ErrorLimit,						34 ) \
			V( EventEnable,						35 ) \
			V( EventState,						36 ) \
			V( EventTimeStamps,					130 ) \
			V( EventType,						37 ) \
			V( EventParameters,					83 ) /* renamed from previous version */ \
			V( ExceptionSchedule,				38 ) \
			V( FaultValues,						39 ) \
			V( FeedbackValue,					40 ) \
			V( FileAccessMethod,				41 ) \
			V( FileSize,						42 ) \
			V( FileType,						43 ) \
			V( FirmwareRevision,				44 ) \
			V( HighLimit,						45 ) \
			V( InactiveText,					46 ) \
			V( InProcess,						47 ) \
			V( InputReference,					181 ) \
			V( InstanceOf,						48 ) \
			V( IntegralConstant,				49 ) \
			V( IntegralConstantUnits,			50 ) \
			/* IssueConfirmedNotifications (51), This property was deleted in version 1 revision 4. */ \
			V( LastNotifyRecord,				173 ) \
			V( LastRestoreTime,					157 ) \
			V( LifeSafetyAlarmValues,			166 ) \
			V( LimitEnable,						52 ) \
			V( LimitMonitoringInterval,			182 ) \
			V( ListOfGroupMembers,				53 ) \
			V( ListOfObjectPropertyReferences,	54 ) \
			V( ListOfSessionKeys,				55 ) \
			V( LocalDate,						56 ) \
			V( LocalTime,						57 ) \
			V( Location,						58 ) \
			V( LogBuffer,						131 ) \
			V( LogDeviceObjectProperty,			132 ) \
			V( LogEnable,						133 ) \
			V( LogInterval,						134 ) \
			V( LoggingObject,					183 ) \
			V( LoggingRecord,					184 ) \
			V( LowLimit,						59 ) \
			V( MaintenanceRequired,				158 ) \
			V( ManipulatedVariableReference,	60 ) \
			V( ManualSlaveAddressBinding,		170 ) \
			V( MaximumOutput,					61 ) \
			V( MaximumValue,					135 ) \
			V( MaximumValueTimestamp,			149 ) \
			V( MaxApduLengthAccepted,			62 ) \
			V( MaxInfoFrames,					63 ) \
			V( MaxMaster,						64 ) \
			V( MaxPresValue,					65 ) \
			V( MaxSegmentsAccepted,				167 ) \
			V( MemberOf,						159 ) \
			V( MinimumOffTime,					66 ) \
			V( MinimumOnTime,					67 ) \
			V( MinimumOutput,					68 ) \
			V( MinimumValue,					136 ) \
			V( MinimumValueTimestamp,			150 ) \
			V( MinPresValue,					69 ) \
			V( Mode,							160 ) \
			V( ModelName,						70 ) \
			V( ModificationDate,				71 ) \
			V( NotificationClass,				17 ) /* renamed from previous version */ \
			V( NotificationThreshold,			137 ) \
			V( NotifyType,						72 ) \
			V( NumberOfApduRetries,				73 ) \
			V( NumberOfStates,					74 ) \
			V( ObjectIdentifier,				75 ) \
			V( ObjectList,						76 ) \
			V( ObjectName,						77 ) \
			V( ObjectPropertyReference,			78 ) \
			V( ObjectType,						79 ) \
			V( OperationExpected,				161 ) \
			V( Optional,						80 ) \
			V( OutOfService,					81 ) \
			V( OutputUnits,						82 ) \
			V( Polarity,						84 ) \
			V( Prescale,						185 ) \
			V( PresentValue,					85 ) \
			/* PreviousNotifyTime (138), This property was deleted in version 1 revision 3. */ \
			V( Priority,						86 ) \
			V( PulseRate,						186 ) \
			V( PriorityArray,					87 ) \
			V( PriorityForWriting,				88 ) \
			V( ProcessIdentifier,				89 ) \
			V( ProfileName,						168 ) \
			V( ProgramChange,					90 ) \
			V( ProgramLocation,					91 ) \
			V( ProgramState,					92 ) \
			V( ProportionalConstant,			93 ) \
			V( ProportionalConstantUnits,		94 ) \
			/* ProtocolConformanceClass (95), This property was deleted in version 1 revision 2. */ \
			V( ProtocolObjectTypesSupported,	96 ) \
			V( ProtocolRevision,				139 ) \
			V( ProtocolServicesSupported,		97 ) \
			V( ProtocolVersion,					98 ) \
			V( ReadOnly,						99 ) \
			V( ReasonForHalt,					100 ) \
			/* Recipient (101), This property was deleted in version 1 revision 4. */ \
			V( RecipientList,					102 ) \
			V( RecordsSinceNotification,		140 ) \
			V( RecordCount,						141 ) \
			V( Reliability,						103 ) \
			V( RelinquishDefault,				104 ) \
			V( Required,						105 ) \
			V( Resolution,						106 ) \
			V( Scale,							187 ) \
			V( ScaleFactor,						188 ) \
			V( ScheduleDefault,					174 ) \
			V( SegmentationSupported,			107 ) \
			V( Setpoint,						108 ) \
			V( SetpointReference,				109 ) \
			V( SlaveAddressBinding,				171 ) \
			V( Setting,							162 ) \
			V( Silenced,						163 ) \
			V( StartTime,						142 ) \
			V( StateText,						110 ) \
			V( StatusFlags,						111 ) \
			V( StopTime,						143 ) \
			V( StopWhenFull,					144 ) \
			V( SystemStatus,					112 ) \
			V( TimeDelay,						113 ) \
			V( TimeOfActiveTimeReset,			114 ) \
			V( TimeOfStateCountReset,			115 ) \
			V( TimeSynchronizationRecipients,	116 ) \
			V( TotalRecordCount,				145 ) \
			V( TrackingValue,					164 ) \
			V( Units,							117 ) \
			V( UpdateInterval,					118 ) \
			V( UpdateTime,						189 ) \
			V( UtcOffset,						119 ) \
			V( ValidSamples,					146 ) \
			V( ValueBeforeChange,				190 ) \
			V( ValueSet,						191 ) \
			V( ValueChangeTime,					192 ) \
			V( VarianceValue,					151 ) \
			V( VendorIdentifier,				120 ) \
			V( VendorName,						121 ) \
			V( VtClassesSupported,				122 ) \
			V( WeeklySchedule,					123 ) \
			V( WindowInterval,					147 ) \
			V( WindowSamples,					148 ) \
			V( ZoneMembers,						165 ) \

		SET_TAG_VALUES
		#undef TAG_VALUES
	};


	ASN_SEQUENCE( BACnetDeviceObjectPropertyReference )
	{
		BACnetObjectIdentifierTag			objectIdentifier;
		BACnetPropertyIdentifier			propertyIdentifier;
		UnsignedIntegerTag					propertyArrayIndex;
		BACnetObjectIdentifierTag			deviceIdentifier;

		SET_TAG_FIELDS
		{
			ADD_CONTEXT_TAG_REQUIRED( 0, objectIdentifier );
			ADD_CONTEXT_TAG_REQUIRED( 1, propertyIdentifier );
			ADD_CONTEXT_TAG_OPTIONAL( 2, propertyArrayIndex );
			ADD_CONTEXT_TAG_OPTIONAL( 3, deviceIdentifier );
		};
	};


	ASN_SEQUENCE( BACnetDeviceObjectPropertyValue )
	{
		BACnetObjectIdentifierTag	deviceIdentifier;
		BACnetObjectIdentifierTag	objectIdentifier;
		BACnetPropertyIdentifier	propertyIdentifier;
		UnsignedIntegerTag			arrayIndex;
		AnyTag						value;

		SET_TAG_FIELDS
		{
			ADD_CONTEXT_TAG_REQUIRED( 0, deviceIdentifier );
			ADD_CONTEXT_TAG_REQUIRED( 1, objectIdentifier );
			ADD_CONTEXT_TAG_REQUIRED( 2, propertyIdentifier );
			ADD_CONTEXT_TAG_OPTIONAL( 3, arrayIndex );
			ADD_CONTEXT_TAG_REQUIRED( 4, value );
		};
	};


	ASN_SEQUENCE( BACnetPropertyReference )
	{
		BACnetPropertyIdentifier			propertyIdentifier;
		UnsignedIntegerTag					propertyArrayIndex;

		SET_TAG_FIELDS
		{
			ADD_CONTEXT_TAG_REQUIRED( 0, propertyIdentifier );
			ADD_CONTEXT_TAG_OPTIONAL( 1, propertyArrayIndex );
		};
	};


	ASN_SEQUENCE( BACnetPropertyValue )
	{
		BACnetPropertyIdentifier			propertyIdentifier;
		UnsignedIntegerTag					propertyArrayIndex;
		AnyTag								value;
		UnsignedIntegerTag					priority;

		SET_TAG_FIELDS
		{
			ADD_CONTEXT_TAG_REQUIRED( 0, propertyIdentifier );
			ADD_CONTEXT_TAG_OPTIONAL( 1, propertyArrayIndex );
			ADD_CONTEXT_TAG_REQUIRED( 2, value );
			ADD_CONTEXT_TAG_OPTIONAL( 3, priority );
		};
	};


	ASN_ENUMERATED( BACnetReliability )
	{
		#define TAG_VALUES( V ) \
			V( NoFaultDetected,		0 ) \
			V( NoSensor,			1 ) \
			V( OverRange,			2 ) \
			V( UnderRange,			3 ) \
			V( OpenLoop,			4 ) \
			V( ShortedLoop,			5 ) \
			V( NoOutput,			6 ) \
			V( UnreliableOther,		7 ) \
			V( ProcessError,		8 ) \
			V( MultiStateFault,		9 ) \
			V( ConfigurationError,	10 ) \

		SET_TAG_VALUES
		#undef TAG_VALUES
	};


	ASN_CHOICE( BACnetPropertyStates )
	{
		BooleanTag					booleanValue;
		BACnetBinaryPV				binaryValue;
		BACnetEventType				eventType;
		BACnetPolarity				polarity;
		BACnetProgramRequest		programChange;
		BACnetProgramState			programState;
		BACnetProgramError			reasonForHalt;
		BACnetReliability			reliability;
		BACnetEventState			state;
		BACnetDeviceStatus			systemStatus;
		BACnetEngineeringUnits		units;
		UnsignedIntegerTag			unsignedValue;
		BACnetLifeSafetyMode		lifeSafetyMode;
		BACnetLifeSafetyState		lifeSafetyState;

		SET_TAG_FIELDS
		{
			ADD_CONTEXT_TAG( 0, booleanValue );
			ADD_CONTEXT_TAG( 1, binaryValue );
			ADD_CONTEXT_TAG( 2, eventType );
			ADD_CONTEXT_TAG( 3, polarity );
			ADD_CONTEXT_TAG( 4, programChange );
			ADD_CONTEXT_TAG( 5, programState );
			ADD_CONTEXT_TAG( 6, reasonForHalt );
			ADD_CONTEXT_TAG( 7, reliability );
			ADD_CONTEXT_TAG( 8, state );
			ADD_CONTEXT_TAG( 9, systemStatus );
			ADD_CONTEXT_TAG( 10, units );
			ADD_CONTEXT_TAG( 11, unsignedValue );
			ADD_CONTEXT_TAG( 12, lifeSafetyMode );
			ADD_CONTEXT_TAG( 13, lifeSafetyState );
		};
	};


	ASN_BIT_STRING( BACnetResultFlags, 3 )
	{
		#define TAG_INDEXES( I ) \
			I( FirstItem,		0 ) \
			I( LastItem,		1 ) \
			I( MoreItems,		2 ) \

		SET_TAG_INDEXES
		#undef TAG_INDEXES
	};


	ASN_ENUMERATED( BACnetSegmentation )
	{
		#define TAG_VALUES( V ) \
			V( SegmentedBoth,		0 ) \
			V( SegmentedTransmit,	1 ) \
			V( SegmentedReceived,	2 ) \
			V( NoSegmentation,		3 ) \

		SET_TAG_VALUES
		#undef TAG_VALUES
	};


	ASN_BIT_STRING( BACnetServicesSupported, 40 )
	{
		#define TAG_INDEXES( I ) \
			I( AcknowledgeAlarm,				0 ) \
			I( ConfirmedCOVNotification,		1 ) \
			I( ConfirmedEventNotification,		2 ) \
			I( GetAlarmSummary,					3 ) \
			I( GetEnrollmentSummary,			4 ) \
			I( SubscribeCOV,					5 ) \
			I( AtomicReadFile,					6 ) \
			I( AtomicWriteFile,					7 ) \
			I( AddListElement,					8 ) \
			I( RemoveListElement,				9 ) \
			I( CreateObject,					10 ) \
			I( DeleteObject,					11 ) \
			I( ReadProperty,					12 ) \
			I( ReadPropertyConditional,			13 ) \
			I( ReadPropertyMultiple,			14 ) \
			I( WriteProperty,					15 ) \
			I( WritePropertyMultiple,			16 ) \
			I( DeviceCommunicationControl,		17 ) \
			I( ConfirmedPrivateTransfer,		18 ) \
			I( ConfirmedTextMessage,			19 ) \
			I( ReinitializeDevice,				20 ) \
			I( VtOpen,							21 ) \
			I( VtClose,							22 ) \
			I( VtData,							23 ) \
			I( Authenticate,					24 ) \
			I( RequestKey,						25 ) \
			I( IAm,								26 ) \
			I( IHave,							27 ) \
			I( UnconfirmedCOVNotification,		28 ) \
			I( UnconfirmedEventNotification,	29 ) \
			I( UnconfirmedPrivateTransfer,		30 ) \
			I( UnconfirmedTextMessage,			31 ) \
			I( TimeSynchronization,				32 ) \
			I( WhoHas,							33 ) \
			I( WhoIs,							34 ) \
			I( ReadRange,						35 ) \
			I( UtcTimeSynchronization,			36 ) \
			I( LifeSafetyOperation,				37 ) \
			I( SubscribeCOVProperty,			38 ) \
			I( GetEventInformation,				39 ) \

		SET_TAG_INDEXES
		#undef TAG_INDEXES
	};


	ASN_BIT_STRING( BACnetStatusFlags, 4 )
	{
		#define TAG_INDEXES( I ) \
			I( InAlarm,			0 ) \
			I( Fault,			1 ) \
			I( Overridden,		2 ) \
			I( OutOfService,	3 ) \

		SET_TAG_INDEXES
		#undef TAG_INDEXES
	};


	ASN_CHOICE( BACnetNotificationParameters )
	{
		ASN_SEQUENCE( ChangeOfBitstring )
		{
			BitStringTag			referencedBitstring;
			BACnetStatusFlags		statusFlags;

			SET_TAG_FIELDS
			{
				ADD_CONTEXT_TAG_REQUIRED( 0, referencedBitstring );
				ADD_CONTEXT_TAG_REQUIRED( 1, statusFlags );
			};
		} changeOfBitstring;

		ASN_SEQUENCE( ChangeOfState )
		{
			BACnetPropertyStates	newState;
			BACnetStatusFlags		statusFlags;

			SET_TAG_FIELDS
			{
				ADD_CONTEXT_TAG_REQUIRED( 0, newState );
				ADD_CONTEXT_TAG_REQUIRED( 1, statusFlags );
			};
		} changeOfState;

		ASN_SEQUENCE( ChangeOfValue )
		{
			ASN_CHOICE( NewValue )
			{
				BitStringTag		changedBits;
				RealTag				changedValue;

				SET_TAG_FIELDS
				{
					ADD_CONTEXT_TAG( 0, changedBits );
					ADD_CONTEXT_TAG( 1, changedValue );
				};
			} newValue;

			BACnetStatusFlags		statusFlags;

			SET_TAG_FIELDS
			{
				ADD_CONTEXT_TAG_REQUIRED( 0, newValue );
				ADD_CONTEXT_TAG_REQUIRED( 1, statusFlags );
			};
		} changeOfValue;

		ASN_SEQUENCE( CommandFailure )
		{
			AnyTag					commandValue;
			BACnetStatusFlags		statusFlags;
			AnyTag					feedbackValue;

			SET_TAG_FIELDS
			{
				ADD_CONTEXT_TAG_REQUIRED( 0, commandValue );
				ADD_CONTEXT_TAG_REQUIRED( 1, statusFlags );
				ADD_CONTEXT_TAG_REQUIRED( 2, feedbackValue );
			};
		} commandFailure;

		ASN_SEQUENCE( FloatingLimit )
		{
			RealTag					referenceValue;
			BACnetStatusFlags		statusFlags;
			RealTag					setpointValue;
			RealTag					errorLimit;

			SET_TAG_FIELDS
			{
				ADD_CONTEXT_TAG_REQUIRED( 0, referenceValue );
				ADD_CONTEXT_TAG_REQUIRED( 1, statusFlags );
				ADD_CONTEXT_TAG_REQUIRED( 2, setpointValue );
				ADD_CONTEXT_TAG_REQUIRED( 3, errorLimit );
			};
		} floatingLimit;

		ASN_SEQUENCE( OutOfRange )
		{
			RealTag					exceedingValue;
			BACnetStatusFlags		statusFlags;
			RealTag					deadband;
			RealTag					exceededLimit;

			SET_TAG_FIELDS
			{
				ADD_CONTEXT_TAG_REQUIRED( 0, exceedingValue );
				ADD_CONTEXT_TAG_REQUIRED( 1, statusFlags );
				ADD_CONTEXT_TAG_REQUIRED( 2, deadband );
				ADD_CONTEXT_TAG_REQUIRED( 3, exceededLimit );
			};
		} outOfRange;

		typedef SequenceOf<BACnetPropertyValue>	ComplexEventType;
		ComplexEventType complexEventType;

		ASN_SEQUENCE( ChangeOfLifeSafety )
		{
			BACnetLifeSafetyState		newState;
			BACnetLifeSafetyMode		newMode;
			BACnetStatusFlags			statusFlags;
			BACnetLifeSafetyOperation	operationExpected;

			SET_TAG_FIELDS
			{
				ADD_CONTEXT_TAG_REQUIRED( 0, newState );
				ADD_CONTEXT_TAG_REQUIRED( 1, newMode );
				ADD_CONTEXT_TAG_REQUIRED( 2, statusFlags );
				ADD_CONTEXT_TAG_REQUIRED( 3, operationExpected );
			};
		} changeOfLifeSafety;

		ASN_SEQUENCE( Extended )
		{
			UnsignedIntegerTag		vendorId;
			UnsignedIntegerTag		extendedEventType;

			ASN_CHOICE( Parameter )
			{
				NullTag								null;
				RealTag								real;
				UnsignedIntegerTag					integer;
				BooleanTag							boolean;
				DoubleTag							double_;
				OctetStringTag						octet;
				BitStringTag						bitstring;
				EnumeratedTag						enum_;
				BACnetDeviceObjectPropertyValue		propertyValue;

				SET_TAG_FIELDS
				{
					ADD_APPLICATION_TAG( null );
					ADD_APPLICATION_TAG( real );
					ADD_APPLICATION_TAG( integer );
					ADD_APPLICATION_TAG( boolean );
					ADD_APPLICATION_TAG( double_ );
					ADD_APPLICATION_TAG( octet );
					ADD_APPLICATION_TAG( bitstring );
					ADD_APPLICATION_TAG( enum_ );
					ADD_CONTEXT_TAG( 0,  propertyValue );
				};
			};
			typedef SequenceOf<Parameter> Parameters;
			Parameters parameters;

			SET_TAG_FIELDS
			{
				ADD_CONTEXT_TAG_REQUIRED( 0, vendorId );
				ADD_CONTEXT_TAG_REQUIRED( 1, extendedEventType );
				ADD_CONTEXT_TAG_REQUIRED( 2, parameters );
			};
		} extended;

		ASN_SEQUENCE( BufferReady )
		{
			BACnetDeviceObjectPropertyReference		bufferProperty;
			UnsignedIntegerTag						previousNotification;
			UnsignedIntegerTag						currentNotification;

			SET_TAG_FIELDS
			{
				ADD_CONTEXT_TAG_REQUIRED( 0, bufferProperty );
				ADD_CONTEXT_TAG_REQUIRED( 1, previousNotification );
				ADD_CONTEXT_TAG_REQUIRED( 2, currentNotification );
			};
		} bufferReady;

		ASN_SEQUENCE( UnsignedRange )
		{
			UnsignedIntegerTag		exceedingValue;
			BACnetStatusFlags		statusFlags;
			UnsignedIntegerTag		exceededLimit;

			SET_TAG_FIELDS
			{
				ADD_CONTEXT_TAG_REQUIRED( 0, exceedingValue );
				ADD_CONTEXT_TAG_REQUIRED( 1, statusFlags );
				ADD_CONTEXT_TAG_REQUIRED( 2, exceededLimit );
			};
		} unsignedRange;

		SET_TAG_FIELDS
		{
			ADD_CONTEXT_TAG( 0, changeOfBitstring );
			ADD_CONTEXT_TAG( 1, changeOfState );
			ADD_CONTEXT_TAG( 2, changeOfValue );
			ADD_CONTEXT_TAG( 3, commandFailure );
			ADD_CONTEXT_TAG( 4, floatingLimit );
			ADD_CONTEXT_TAG( 5, outOfRange );
			ADD_CONTEXT_TAG( 6, complexEventType );
			ADD_CONTEXT_TAG( 8, changeOfLifeSafety );
			ADD_CONTEXT_TAG( 9, extended );
			ADD_CONTEXT_TAG( 10, bufferReady );
			ADD_CONTEXT_TAG( 11, unsignedRange );
		};
	};


	ASN_CHOICE( BACnetTimeStamp )
	{
		TimeTag				time;
		UnsignedIntegerTag	sequenceNumber;
		BACnetDateTime		dateTime;

		SET_TAG_FIELDS
		{
			ADD_CONTEXT_TAG( 0, time );
			ADD_CONTEXT_TAG( 1, sequenceNumber );
			ADD_CONTEXT_TAG( 2, dateTime );
		};
	};


	ASN_SEQUENCE( BACnetTimeValue )
	{
		TimeTag				time;
		AnyPrimitiveTag		value;

		SET_TAG_FIELDS
		{
			ADD_APPLICATION_TAG_REQUIRED( time );
			ADD_APPLICATION_TAG_REQUIRED( value );
		};
	};


	ASN_SEQUENCE( BACnetDailySchedule )
	{
		typedef SequenceOf<BACnetTimeValue>	DaySchedule;
		DaySchedule	daySchedule;

		SET_TAG_FIELDS
		{
			ADD_CONTEXT_TAG_REQUIRED( 0, daySchedule );
		};
	};


	typedef OctetStringTag BACnetWeekNDay;


	ASN_CHOICE( BACnetCalendarEntry )
	{
		DateTag				date;
		BACnetDateRange		dateRange;
		BACnetWeekNDay		weekNDay;

		SET_TAG_FIELDS
		{
			ADD_CONTEXT_TAG( 0, date );
			ADD_CONTEXT_TAG( 1, dateRange );
			ADD_CONTEXT_TAG( 2, weekNDay );
		};
	};


	ASN_SEQUENCE( BACnetSpecialEvent )
	{
		ASN_CHOICE( Period )
		{
			BACnetCalendarEntry			calendarEntry;
			BACnetObjectIdentifierTag	calendarReference;

			SET_TAG_FIELDS
			{
				ADD_CONTEXT_TAG( 0, calendarEntry );
				ADD_CONTEXT_TAG( 1, calendarReference );
			};
		} period;

		typedef SequenceOf<BACnetTimeValue>	ListOfTimeValues;
		ListOfTimeValues	listOfTimeValues;

		UnsignedIntegerTag	eventPriority;

		SET_TAG_FIELDS
		{
			ADD_APPLICATION_TAG_REQUIRED( period );
			ADD_CONTEXT_TAG_REQUIRED( 2, listOfTimeValues );
			ADD_CONTEXT_TAG_REQUIRED( 3, eventPriority );
		};
	};


	ASN_SEQUENCE( ReadAccessSpecification )
	{
		BACnetObjectIdentifierTag					objectIdentifier;

		typedef SequenceOf<BACnetPropertyReference>	ListOfPropertyReferences;
		ListOfPropertyReferences					listOfPropertyReferences;

		SET_TAG_FIELDS
		{
			ADD_CONTEXT_TAG_REQUIRED( 0, objectIdentifier );
			ADD_CONTEXT_TAG_REQUIRED( 1, listOfPropertyReferences );
		};
	};


	// *********** Error Productions ***********

	ASN_ENUMERATED( BACnetAbortReason )
	{
		#define TAG_VALUES( V ) \
			V( Other,							0 ) \
			V( BufferOverflow,					1 ) \
			V( InvalidApduInThisState,			2 ) \
			V( PreemptedByHigherPriorityTask,	3 ) \
			V( SegmentationNotSupported,		4 ) \
			V( SecurityError,					5 ) \
			V( InsufficientSecurity,			6 ) \
			V( WindowSizeOutOfRange,			7 ) \
			V( ApplicationExceededReplyTime,	8 ) \
			V( OutOfResources,					9 ) \
			V( TsmTimeout,						10 ) \
			V( ApduTooLong,						11 ) \

		SET_TAG_VALUES
		#undef TAG_VALUES
	};


	ASN_SEQUENCE( Error )
	{
		ASN_ENUMERATED( ErrorClass )
		{
			#define TAG_VALUES( V ) \
				V( Device,		0 ) \
				V( Object,		1 ) \
				V( Property,	2 ) \
				V( Resources,	3 ) \
				V( Security,	4 ) \
				V( Services,	5 ) \
				V( Vt,			6 ) \

			SET_TAG_VALUES
			#undef TAG_VALUES
		} errorClass;

		ASN_ENUMERATED( ErrorCode )
		{
			#define TAG_VALUES( V ) \
				V( Other,								0 ) \
				V( AuthenticationFailed,				1 ) \
				V( CharacterSetNotSupported,			41 ) \
				V( ConfigurationInProgress,				2 ) \
				V( DatatypeNotSupported,				47 ) \
				V( DeviceBusy,							3 ) \
				V( DuplicateName,						48 ) \
				V( DuplicateObjectId,					49 ) \
				V( DynamicCreationNotSupported,			4 ) \
				V( FileAccessDenied,					5 ) \
				V( IncompatibleSecurityLevels,			6 ) \
				V( InconsistentParameters,				7 ) \
				V( InconsistentSelectionCriterion,		8 ) \
				V( InvalidArrayIndex,					42 ) \
				V( InvalidConfigurationData,			46 ) \
				V( InvalidDataType,						9 ) \
				V( InvalidFileAccessMethod,				10 ) \
				V( InvalidFileStartPosition,			11 ) \
				V( InvalidOperatorName,					12 ) \
				V( InvalidParameterDataType,			13 ) \
				V( InvalidTimeStamp,					14 ) \
				V( KeyGenerationError,					15 ) \
				V( MissingRequiredParameter,			16 ) \
				V( NoObjectsOfSpecifiedType,			17 ) \
				V( NoSpaceForObject,					18 ) \
				V( NoSpaceToAddListElement,				19 ) \
				V( NoSpaceToWriteProperty,				20 ) \
				V( NoVtSessionsAvailable,				21 ) \
				V( ObjectDeletionNotPermitted,			23 ) \
				V( ObjectIdentifierAlreadyExists,		24 ) \
				V( OperationalProblem,					25 ) \
				V( OptionalFunctionalityNotSupported,	45 ) \
				V( PasswordFailure,						26 ) \
				V( PropertyIsNotAList,					22 ) \
				V( PropertyIsNotAnArray,				50 ) \
				V( ReadAccessDenied,					27 ) \
				V( SecurityNotSupported,				28 ) \
				V( ServiceRequestDenied,				29 ) \
				V( Timeout,								30 ) \
				V( UnknownObject,						31 ) \
				V( UnknownProperty,						32 ) \
				V( UnknownVtClass,						34 ) \
				V( UnknownVtSession,					35 ) \
				V( UnsupportedObjectType,				36 ) \
				V( ValueOutOfRange,						37 ) \
				V( VtSessionAlreadyClosed,				38 ) \
				V( VtSessionTerminationFailure,			39 ) \
				V( WriteAccessDenied,					40 ) \
				V( CovSubscriptionFailed,				43 ) \
				V( NotCovProperty,						44 ) \

			SET_TAG_VALUES
			#undef TAG_VALUES
		} errorCode;

		SET_TAG_FIELDS
		{
			ADD_APPLICATION_TAG_REQUIRED( errorClass );
			ADD_APPLICATION_TAG_REQUIRED( errorCode );
		};
	};


	ASN_ENUMERATED( BACnetRejectReason )
	{
		#define TAG_VALUES( V ) \
			V( Other,							0 ) \
			V( BufferOverflow,					1 ) \
			V( InconsistentParameters,			2 ) \
			V( InvalidParameterDataType,		3 ) \
			V( InvalidTag,						4 ) \
			V( MissingRequiredParameter,		5 ) \
			V( ParameterOutOfRange,				6 ) \
			V( TooManyArguments,				7 ) \
			V( UndefinedEnumeration,			8 ) \
			V( UnrecognizeService,				9 ) \

		SET_TAG_VALUES
		#undef TAG_VALUES
	};


	// *********** Base Types ***********

	ASN_SEQUENCE( ReadAccessResult )
	{
		BACnetObjectIdentifierTag	objectIdentifier;

		ASN_SEQUENCE( Result )
		{
			BACnetPropertyIdentifier	propertyIdentifier;
			UnsignedIntegerTag			propertyArrayIndex;

			ASN_CHOICE( ReadResult )
			{
				AnyTag						propertyValue;
				Error						propertyAccessError;

				SET_TAG_FIELDS
				{
					ADD_CONTEXT_TAG( 4, propertyValue );
					ADD_CONTEXT_TAG( 5, propertyAccessError );
				};
			} readResult;

			SET_TAG_FIELDS
			{
				ADD_CONTEXT_TAG_REQUIRED( 2, propertyIdentifier );
				ADD_CONTEXT_TAG_OPTIONAL( 3, propertyArrayIndex );
				ADD_APPLICATION_TAG_REQUIRED( readResult );
			};
		};
		typedef SequenceOf<Result>	ListOfResults;
		ListOfResults				listOfResults;

		SET_TAG_FIELDS
		{
			ADD_CONTEXT_TAG_REQUIRED( 0, objectIdentifier );
			ADD_CONTEXT_TAG_OPTIONAL( 1, listOfResults );
		};
	};


	ASN_SEQUENCE( BACnetLogRecord )
	{
		BACnetDateTime				timestamp;

		ASN_CHOICE( LogDatum )
		{
			BACnetLogStatus			logStatus;
			BooleanTag				booleanValue;
			RealTag					realValue;
			EnumeratedTag			enumValue;
			UnsignedIntegerTag		unsignedValue;
			SignedIntegerTag		signedValue;
			BitStringTag			bitstringValue;
			NullTag					nullValue;
			Error					failure;
			RealTag					timeChange;
			AnyTag					anyValue;

			SET_TAG_FIELDS
			{
				ADD_CONTEXT_TAG( 0, logStatus );
				ADD_CONTEXT_TAG( 1, booleanValue );
				ADD_CONTEXT_TAG( 2, realValue );
				ADD_CONTEXT_TAG( 3, enumValue );
				ADD_CONTEXT_TAG( 4, unsignedValue );
				ADD_CONTEXT_TAG( 5, signedValue );
				ADD_CONTEXT_TAG( 6, bitstringValue );
				ADD_CONTEXT_TAG( 7, nullValue );
				ADD_CONTEXT_TAG( 8, failure );
				ADD_CONTEXT_TAG( 9, timeChange );
				ADD_CONTEXT_TAG( 10, anyValue );
			};
		} logDatum;

		BACnetStatusFlags			statusFlags;

		SET_TAG_FIELDS
		{
			ADD_CONTEXT_TAG_REQUIRED( 0, timestamp );
			ADD_CONTEXT_TAG_REQUIRED( 1, logDatum );
			ADD_CONTEXT_TAG_OPTIONAL( 2, statusFlags );
		};
	};


	// *********** Unconfirmed Request Productions ***********

	ASN_ENUMERATED( BACnetUnconfirmedServiceChoice )
	{
		#define TAG_VALUES( V ) \
			V( IAm,								0 ) \
			V( IHave,							1 ) \
			V( UnconfirmedCOVNotification,		2 ) \
			V( UnconfirmedEventNotification,	3 ) \
			V( UnconfirmedPrivateTransfer,		4 ) \
			V( UnconfirmedTextMessage,			5 ) \
			V( TimeSynchronization,				6 ) \
			V( WhoHas,							7 ) \
			V( WhoIs,							8 ) \
			V( UtcTimeSynchronization,			9 ) \

		SET_TAG_VALUES
		#undef TAG_VALUES
	};


	// *********** Unconfirmed Alarm and Event Services ***********

	ASN_SEQUENCE(UnconfirmedCOVNotificationRequest)
	{
		UnsignedIntegerTag					subscriberProcessIdentifier;
		BACnetObjectIdentifierTag			initiatingDeviceIdentifier;
		BACnetObjectIdentifierTag			monitoredObjectIdentifier;
		UnsignedIntegerTag					timeRemaining;
		SequenceOf<BACnetPropertyValue>		listOfValues;

		SET_TAG_FIELDS
		{
			ADD_CONTEXT_TAG_REQUIRED(0, subscriberProcessIdentifier);
			ADD_CONTEXT_TAG_REQUIRED(1, initiatingDeviceIdentifier);
			ADD_CONTEXT_TAG_REQUIRED(2, monitoredObjectIdentifier);
			ADD_CONTEXT_TAG_REQUIRED(3, timeRemaining);
			ADD_CONTEXT_TAG_REQUIRED(4, listOfValues);
		};
	};

	ASN_SEQUENCE( UnconfirmedEventNotificationRequest )
	{
		UnsignedIntegerTag					processIdentifier;
		BACnetObjectIdentifierTag			initiatingDeviceIdentifier;
		BACnetObjectIdentifierTag			eventObjectIdentifier;
		BACnetTimeStamp						timeStamp;
		UnsignedIntegerTag					notificationClass;
		UnsignedIntegerTag					priority;
		BACnetEventType						eventType;
		CharacterStringTag					messageText;
		BACnetNotifyType					notifyType;
		BooleanTag							ackRequired;
		BACnetEventState					fromState;
		BACnetEventState					toState;
		BACnetNotificationParameters		eventValues;

		SET_TAG_FIELDS
		{
			ADD_CONTEXT_TAG_REQUIRED( 0, processIdentifier );
			ADD_CONTEXT_TAG_REQUIRED( 1, initiatingDeviceIdentifier );
			ADD_CONTEXT_TAG_REQUIRED( 2, eventObjectIdentifier );
			ADD_CONTEXT_TAG_REQUIRED( 3, timeStamp );
			ADD_CONTEXT_TAG_REQUIRED( 4, notificationClass );
			ADD_CONTEXT_TAG_REQUIRED( 5, priority );
			ADD_CONTEXT_TAG_REQUIRED( 6, eventType );
			ADD_CONTEXT_TAG_OPTIONAL( 7, messageText );
			ADD_CONTEXT_TAG_REQUIRED( 8, notifyType );
			ADD_CONTEXT_TAG_OPTIONAL( 9, ackRequired );
			ADD_CONTEXT_TAG_OPTIONAL( 10, fromState );
			ADD_CONTEXT_TAG_REQUIRED( 11, toState );
			ADD_CONTEXT_TAG_OPTIONAL( 12, eventValues );
		};
	};

	// *********** Unconfirmed Remote Device Management Services ***********

	ASN_SEQUENCE( IAmRequest )
	{
		BACnetObjectIdentifierTag			iAmDeviceIdentifier;
		UnsignedIntegerTag					maxAPDULengthAccepted;
		BACnetSegmentation					segmentationSupported;
		UnsignedIntegerTag					vendorID;

		SET_TAG_FIELDS
		{
			ADD_APPLICATION_TAG_REQUIRED( iAmDeviceIdentifier );
			ADD_APPLICATION_TAG_REQUIRED( maxAPDULengthAccepted );
			ADD_APPLICATION_TAG_REQUIRED( segmentationSupported );
			ADD_APPLICATION_TAG_REQUIRED( vendorID );
		};
	};


	ASN_SEQUENCE( IHaveRequest )
	{
		BACnetObjectIdentifierTag			deviceIdentifier;
		BACnetObjectIdentifierTag			objectIdentifier;
		CharacterStringTag					objectName;

		SET_TAG_FIELDS
		{
			ADD_APPLICATION_TAG_REQUIRED( deviceIdentifier );
			ADD_APPLICATION_TAG_REQUIRED( objectIdentifier );
			ADD_APPLICATION_TAG_REQUIRED( objectName );
		};
	};


	ASN_SEQUENCE( TimeSynchronizationRequest )
	{
		BACnetDateTime		time;

		SET_TAG_FIELDS
		{
			ADD_APPLICATION_TAG_REQUIRED( time );
		};
	};


	ASN_SEQUENCE( UTCTimeSynchronizationRequest )
	{
		BACnetDateTime		time;

		SET_TAG_FIELDS
		{
			ADD_APPLICATION_TAG_REQUIRED( time );
		};
	};


	ASN_SEQUENCE( WhoHasRequest )
	{
		ASN_SEQUENCE( Limits )
		{
			UnsignedIntegerTag deviceInstanceRangeLowLimit;
			UnsignedIntegerTag deviceInstanceRangeHighLimit;

			SET_TAG_FIELDS
			{
				ADD_CONTEXT_TAG_REQUIRED( 0, deviceInstanceRangeLowLimit );
				ADD_CONTEXT_TAG_REQUIRED( 1, deviceInstanceRangeHighLimit );
			};
		} limits;

		ASN_CHOICE( Object )
		{
			BACnetObjectIdentifierTag	objectIdentifier;
			CharacterStringTag			objectName;

			SET_TAG_FIELDS
			{
				ADD_CONTEXT_TAG( 2, objectIdentifier );
				ADD_CONTEXT_TAG( 3, objectName );
			};
		} object;

		SET_TAG_FIELDS
		{
			ADD_APPLICATION_TAG_OPTIONAL( limits );
			ADD_APPLICATION_TAG_REQUIRED( object );
		};
	};


	ASN_SEQUENCE( WhoIsRequest )
	{
		UnsignedIntegerTag deviceInstanceRangeLowLimit;
		UnsignedIntegerTag deviceInstanceRangeHighLimit;

		SET_TAG_FIELDS
		{
			ADD_CONTEXT_TAG_OPTIONAL( 0, deviceInstanceRangeLowLimit );
			ADD_CONTEXT_TAG_OPTIONAL( 1, deviceInstanceRangeHighLimit );
		};
	};


	// *********** Confirmed Service Productions ***********

	ASN_ENUMERATED( BACnetConfirmedServiceChoice )
	{
		#define TAG_VALUES( V ) \
			/* Alarm and Event Services */ \
			V( AcknowledgeAlarm,					0 ) \
			V( ConfirmedCOVNotification,			1 ) \
			V( ConfirmedEventNotification,			2 ) \
			V( GetAlarmSummary,						3 ) \
			V( GetEnrollmentSummary,				4 ) \
			V( GetEventInformation,					29 ) \
			V( SubscribeCOV,						5 ) \
			V( SubscribeCOVProperty,				28 ) \
			V( LifeSafetyOperation,					27 ) \
			\
			/* File Access Services */ \
			V( AtomicReadFile,						6 ) \
			V( AtomicWriteFile,						7 ) \
			\
			/* Object Access Services */ \
			V( AddListElement,						8 ) \
			V( RemoveListElement,					9 ) \
			V( CreateObject,						10 ) \
			V( DeleteObject,						11 ) \
			V( ReadProperty,						12 ) \
			V( ReadPropertyConditional,				13 ) \
			V( ReadPropertyMultiple,				14 ) \
			V( ReadRange,							26 ) \
			V( WriteProperty,						15 ) \
			V( WritePropertyMultiple,				16 ) \
			\
			/* Remote Device Management Services */ \
			V( DeviceCommunicationControl,			17 ) \
			V( ConfirmedPrivateTransfer,			18 ) \
			V( ConfirmedTextMessage,				19 ) \
			V( ReinitializeDevice,					20 ) \
			\
			/* Virtual Terminal Services */ \
			V( VtOpen,								21 ) \
			V( VtClose,								22 ) \
			V( VtData,								23 ) \
			\
			/* Security Services */ \
			V( Authenticate,						24 ) \
			V( RequestKey,							25 ) \

		SET_TAG_VALUES
		#undef TAG_VALUES
	};


	// *********** Confirmed Alarm and Event Services ***********

	ASN_SEQUENCE( ConfirmedCOVNotificationRequest )
	{
		UnsignedIntegerTag					subscriberProcessIdentifier;
		BACnetObjectIdentifierTag			initiatingDeviceIdentifier;
		BACnetObjectIdentifierTag			monitoredObjectIdentifier;
		UnsignedIntegerTag					timeRemaining;
		SequenceOf<BACnetPropertyValue>		listOfValues;

		SET_TAG_FIELDS
		{
			ADD_CONTEXT_TAG_REQUIRED( 0, subscriberProcessIdentifier );
			ADD_CONTEXT_TAG_REQUIRED( 1, initiatingDeviceIdentifier );
			ADD_CONTEXT_TAG_REQUIRED( 2, monitoredObjectIdentifier );
			ADD_CONTEXT_TAG_REQUIRED( 3, timeRemaining );
			ADD_CONTEXT_TAG_REQUIRED( 4, listOfValues );
		};
	};


	ASN_SEQUENCE( ConfirmedEventNotificationRequest )
	{
		UnsignedIntegerTag					processIdentifier;
		BACnetObjectIdentifierTag			initiatingDeviceIdentifier;
		BACnetObjectIdentifierTag			eventObjectIdentifier;
		BACnetTimeStamp						timeStamp;
		UnsignedIntegerTag					notificationClass;
		UnsignedIntegerTag					priority;
		BACnetEventType						eventType;
		CharacterStringTag					messageText;
		BACnetNotifyType					notifyType;
		BooleanTag							ackRequired;
		BACnetEventState					fromState;
		BACnetEventState					toState;
		BACnetNotificationParameters		eventValues;

		SET_TAG_FIELDS
		{
			ADD_CONTEXT_TAG_REQUIRED( 0, processIdentifier );
			ADD_CONTEXT_TAG_REQUIRED( 1, initiatingDeviceIdentifier );
			ADD_CONTEXT_TAG_REQUIRED( 2, eventObjectIdentifier );
			ADD_CONTEXT_TAG_REQUIRED( 3, timeStamp );
			ADD_CONTEXT_TAG_REQUIRED( 4, notificationClass );
			ADD_CONTEXT_TAG_REQUIRED( 5, priority );
			ADD_CONTEXT_TAG_REQUIRED( 6, eventType );
			ADD_CONTEXT_TAG_OPTIONAL( 7, messageText );
			ADD_CONTEXT_TAG_REQUIRED( 8, notifyType );
			ADD_CONTEXT_TAG_OPTIONAL( 9, ackRequired );
			ADD_CONTEXT_TAG_OPTIONAL( 10, fromState );
			ADD_CONTEXT_TAG_REQUIRED( 11, toState );
			ADD_CONTEXT_TAG_OPTIONAL( 12, eventValues );
		};
	};


	// *********** Confirmed Object Access Services ***********

	ASN_SEQUENCE( ReadPropertyRequest )
	{
		BACnetObjectIdentifierTag			objectIdentifier;
		BACnetPropertyIdentifier			propertyIdentifier;
		UnsignedIntegerTag					propertyArrayIndex;

		SET_TAG_FIELDS
		{
			ADD_CONTEXT_TAG_REQUIRED( 0, objectIdentifier );
			ADD_CONTEXT_TAG_REQUIRED( 1, propertyIdentifier );
			ADD_CONTEXT_TAG_OPTIONAL( 2, propertyArrayIndex );
		};
	};


	ASN_SEQUENCE( ReadPropertyAck )
	{
		BACnetObjectIdentifierTag			objectIdentifier;
		BACnetPropertyIdentifier			propertyIdentifier;
		UnsignedIntegerTag					propertyArrayIndex;
		AnyTag								propertyValue;

		SET_TAG_FIELDS
		{
			ADD_CONTEXT_TAG_REQUIRED( 0, objectIdentifier );
			ADD_CONTEXT_TAG_REQUIRED( 1, propertyIdentifier );
			ADD_CONTEXT_TAG_OPTIONAL( 2, propertyArrayIndex );
			ADD_CONTEXT_TAG_REQUIRED( 3, propertyValue );
		};
	};


	ASN_SEQUENCE( ReadPropertyMultipleRequest )
	{
		typedef SequenceOf<ReadAccessSpecification>	ListOfReadAccessSpecs;
		ListOfReadAccessSpecs						listOfReadAccessSpecs;

		SET_TAG_FIELDS
		{
			ADD_APPLICATION_TAG_REQUIRED( listOfReadAccessSpecs );
		};
	};


	ASN_SEQUENCE( ReadPropertyMultipleAck )
	{
		typedef SequenceOf<ReadAccessResult>	ListOfReadAccessResults;
		ListOfReadAccessResults					listOfReadAccessResults;

		SET_TAG_FIELDS
		{
			ADD_APPLICATION_TAG_REQUIRED( listOfReadAccessResults );
		};
	};


	ASN_SEQUENCE( ReadRangeRequest )
	{
		BACnetObjectIdentifierTag			objectIdentifier;
		BACnetPropertyIdentifier			propertyIdentifier;
		UnsignedIntegerTag					propertyArrayIndex;

		ASN_CHOICE( Range )
		{
			ASN_SEQUENCE( ByPosition )
			{
				UnsignedIntegerTag	referenceIndex;
				SignedIntegerTag	count;

				SET_TAG_FIELDS
				{
					ADD_APPLICATION_TAG_REQUIRED( referenceIndex );
					ADD_APPLICATION_TAG_REQUIRED( count );
				};
			} byPosition;

			ASN_SEQUENCE( ByTime )
			{
				BACnetDateTime		referenceTime;
				SignedIntegerTag	count;

				SET_TAG_FIELDS
				{
					ADD_APPLICATION_TAG_REQUIRED( referenceTime );
					ADD_APPLICATION_TAG_REQUIRED( count );
				};
			} byTime_1_1, byTime;

			ASN_SEQUENCE( TimeRange_1_1 )
			{
				BACnetDateTime		beginningTime;
				BACnetDateTime		endingTime;

				SET_TAG_FIELDS
				{
					ADD_APPLICATION_TAG_REQUIRED( beginningTime );
					ADD_APPLICATION_TAG_REQUIRED( endingTime );
				};
			} timeRange_1_1;

			ASN_SEQUENCE( BySequenceNumber )
			{
				UnsignedIntegerTag	referenceIndex;
				SignedIntegerTag	count;

				SET_TAG_FIELDS
				{
					ADD_APPLICATION_TAG_REQUIRED( referenceIndex );
					ADD_APPLICATION_TAG_REQUIRED( count );
				};
			} bySequenceNumber;

			SET_TAG_FIELDS
			{
				ADD_CONTEXT_TAG( 3, byPosition );
				ADD_CONTEXT_TAG( 4, byTime_1_1 );
				ADD_CONTEXT_TAG( 5, timeRange_1_1 );
				ADD_CONTEXT_TAG( 6, bySequenceNumber );
				ADD_CONTEXT_TAG( 7, byTime );
			};
		} range;

		SET_TAG_FIELDS
		{
			ADD_CONTEXT_TAG_REQUIRED( 0, objectIdentifier );
			ADD_CONTEXT_TAG_REQUIRED( 1, propertyIdentifier );
			ADD_CONTEXT_TAG_OPTIONAL( 2, propertyArrayIndex );
			ADD_APPLICATION_TAG_OPTIONAL( range );
		};
	};


	ASN_SEQUENCE( ReadRangeAck )
	{
		BACnetObjectIdentifierTag			objectIdentifier;
		BACnetPropertyIdentifier			propertyIdentifier;
		UnsignedIntegerTag					propertyArrayIndex;
		BACnetResultFlags					resultFlags;
		UnsignedIntegerTag					itemCount;
		AnyTag								itemData;
		UnsignedIntegerTag					firstSequenceNumber;

		SET_TAG_FIELDS
		{
			ADD_CONTEXT_TAG_REQUIRED( 0, objectIdentifier );
			ADD_CONTEXT_TAG_REQUIRED( 1, propertyIdentifier );
			ADD_CONTEXT_TAG_OPTIONAL( 2, propertyArrayIndex );
			ADD_CONTEXT_TAG_REQUIRED( 3, resultFlags );
			ADD_CONTEXT_TAG_REQUIRED( 4, itemCount );
			ADD_CONTEXT_TAG_REQUIRED( 5, itemData );
			ADD_CONTEXT_TAG_OPTIONAL( 6, firstSequenceNumber );
		};
	};


	ASN_SEQUENCE( WritePropertyRequest )
	{
		BACnetObjectIdentifierTag			objectIdentifier;
		BACnetPropertyIdentifier			propertyIdentifier;
		UnsignedIntegerTag					propertyArrayIndex;
		AnyTag								propertyValue;
		UnsignedIntegerTag					priority;

		SET_TAG_FIELDS
		{
			ADD_CONTEXT_TAG_REQUIRED( 0, objectIdentifier );
			ADD_CONTEXT_TAG_REQUIRED( 1, propertyIdentifier );
			ADD_CONTEXT_TAG_OPTIONAL( 2, propertyArrayIndex );
			ADD_CONTEXT_TAG_REQUIRED( 3, propertyValue );
			ADD_CONTEXT_TAG_OPTIONAL( 4, priority );
		};
	};

} } }

#endif // _bacnetie_DataTypes_h_
