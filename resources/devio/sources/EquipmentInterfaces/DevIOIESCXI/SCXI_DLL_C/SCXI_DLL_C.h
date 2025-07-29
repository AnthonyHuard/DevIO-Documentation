// Max PID : Num PID = 0..4
#define SCXI_MAX_PID	5 

// Max In ANA for one read
#define SCXI_MAX_ANA_IN		16

// Max samples for one read
#define SCXI_MAX_SAMPLES	1000

// Type of analog outputs
enum{
	SCXI_AO_VOLTAGE,
	SCXI_AO_CURRENT,
	SCXI_MAX_AO
	};

// Type of analog inputs
enum{
	SCXI_AI_VOLTAGE,
	SCXI_AI_CURRENT,
	SCXI_AI_THERMO_CPL,
	SCXI_AI_RTD,
	SCXI_MAX_AI
	};

// Current Shunt Resistor Location
enum{
	SCXI_INTERNAL_SHUNT_RESISTOR,
	SCXI_EXTERNAL_SHUNT_RESISTOR,
	SCXI_MAX_SHUNT_RESISTOR_LOCATION
	};


// Type of Thermocouple ***
enum{
	SCXI_TC_J,
	SCXI_TC_K,
	SCXI_TC_N,
	SCXI_TC_R,
	SCXI_TC_S,
	SCXI_TC_T,
	SCXI_TC_B,
	SCXI_TC_E,
	SCXI_MAX_TC_TYPE
	};


// The source of cold junction compensation.
enum{
	SCXI_CJC_BUILT,
	SCXI_CJC_CONST,
	SCXI_CJC_CHAN,
	SCXI_MAX_CJC
	};

// Type of RTD
enum{
	SCXI_PT3750,
	SCXI_PT3851,
	SCXI_PT3911,
	SCXI_PT3916,
	SCXI_PT3920,
	SCXI_PT3928,
	SCXI_MAX_RTD_TYPE
	};

// WIRE MODE (RTD)
enum{
	SCXI_1WIRE,
	SCXI_2WIRE,
	SCXI_3WIRE,
	SCXI_4WIRE,
	SCXI_MAX_WIRE_MODE
	};


// Localisation of Excitation Source (RTD)
enum{
	SCXI_INTERNAL_EXCITATION,
	SCXI_EXTERNAL_EXCITATION,
	SCXI_NONE_EXCITATION,
	SCXI_MAX_EXCITATION_LOCATION
	};

// Type of Measurement (with DMM)
enum{
	SCXI_DC_VOLTS_MEASUREMENT,
	SCXI_AC_VOLTS_MEASUREMENT,
	SCXI_DC_CURRENT_MEASUREMENT,
	SCXI_AC_CURRENT_MEASUREMENT,
	SCXI_2_WIRE_RESISTANCE_MEASUREMENT,
	SCXI_4_WIRE_RESISTANCE_MEASUREMENT,
	SCXI_DIODE_MEASUREMENT,
	SCXI_FREQUENCY_MEASUREMENT,
	SCXI_MAX_MEASUREMENT_TYPE
	};


//
// Functions exported by SCXI_DLL_C.dll
//

// Create Task   
long __stdcall SCXICreateTask (unsigned char *pszName, 
							   unsigned char *pszErrBuffer,
							   unsigned long ulErrBuffSize,
	                           unsigned long *pulTaskHandle);

// Clear Task
long __stdcall SCXIClearTask (unsigned long ulTaskHandle);

// Clear logical channel
long __stdcall SCXIClearChan (unsigned long ulTaskHandle);

// Create logical TOR In channels
long __stdcall SCXICreateInChanDLines (unsigned char *pszTaskName,
									   unsigned char *pszDLines, 
									   unsigned char *pszErrBuffer,
									   unsigned long ulErrBuffSize,
									   unsigned long *pulTaskHandle
									   );
// Read ETOR (module 1162hv)
long __stdcall SCXIReadDLines (unsigned long ulTaskHandle,
							   unsigned long ulNbDLines, 
							   unsigned char *pucValues,
							   unsigned long *pulNbRead,
							   unsigned char *pszErrBuffer,
							   unsigned long ulErrBuffSize
							  );
long __stdcall SCXICreateChanAndReadDLines (unsigned char *pszTaskName,
	                                        unsigned long ulNbDLines, 
	                                   		unsigned char *pszDLines, 
									   		unsigned char *pucValues,
											unsigned long *pulNbRead,
									   		unsigned char *pszErrBuffer,
									   		unsigned long ulErrBuffSize
									   	   ); 


// write ETOR (module 1162hv)
long __stdcall SCXIWriteDLines (unsigned long ulNbChannels, 
								unsigned char *pszChannelNames, 
								unsigned char *pucValues,
								unsigned char *pszErrBuffer,
								unsigned long ulErrBuffSize
							   );
long __stdcall SCXICreateChanAndWriteDLines (unsigned long ulNbDLines, 
											 unsigned char *pszDLines, 
											 unsigned char *pucValues,
											 unsigned char *pszErrBuffer,
											 unsigned long ulErrBuffSize
											);  

// Read Analogic F64 (module 1125)
long __stdcall SCXICreateInChanAna64 (unsigned char	*pszTaskName,
									  unsigned long ulTypeAnaIn,
									  double		dRate,       // In Hz (Use for RTD)
									  unsigned long ulNbSamplesToRead, // per channel (Use for RTD)
									  double		dGain,
									  double		dFilterFrequency,
	                                  unsigned char *pszAnaIn, 
								      double		dMinValue,
								      double		dMaxValue,
								      double		dParam1,
								      double		dParam2,
								      double		dParam3,
								      double		dParam4,
								      double		dParam5,
								      unsigned char *pszParam,
								      unsigned char *pszErrBuffer,
								      unsigned long ulErrBuffSize,
									  unsigned long *pulTaskHandle
								     );
long __stdcall SCXIReadAna64 (unsigned long ulTaskHandle,
							  unsigned long ulTypeAnaIn,
 						      unsigned long ulNbAnaIn,
							  unsigned long ulNbSamplesToRead, // per channel (Use for RTD)
							  double 	   	*pdValues,
							  unsigned long *pulNbRead,
						      unsigned char *pszErrBuffer,
							  unsigned long ulErrBuffSize
							 ); 
long __stdcall SCXICreateChanAndReadAna64 (unsigned char *pszTaskName,
										   unsigned long ulTypeAnaIn,
										   double		 dRate,       // In Hz (Use for RTD)
										   unsigned long ulNbSamplesToRead, // per channel (Use for RTD)
										   double		 dGain,
										   double		 dFilterFrequency,
										   unsigned long ulNbAnaIn, 
	                                   	   unsigned char *pszAnaIn, 
										   double 	   	 *pdValues,
										   unsigned long *pulNbRead,
										   double		  dMinValue,
										   double		  dMaxValue,
										   double		  dParam1,
										   double		  dParam2,
										   double		  dParam3,
										   double		  dParam4,
										   double		  dParam5,
										   unsigned char *pszParam,
										   unsigned char *pszErrBuffer,
										   unsigned long ulErrBuffSize
										  ); 

// Write Analogic F64 (module 1125)
long __stdcall SCXIWriteAna64 (unsigned long ulNbChannels, 
	                           unsigned char *pszChannelNames, 
							   double 	   	  *pdValues,
							   unsigned char *pszErrBuffer,
							   unsigned long ulErrBuffSize
							  ); 
long __stdcall SCXICreateChanAndWriteAna64 (unsigned long ulTypeAnaOut,
											unsigned long ulNbAnaOut, 
	                                   		unsigned char *pszAnaOut, 
											double 		  *pdValues,
											double		  dMinValue,
											double		  dMaxValue,
											unsigned char *pszErrBuffer,
											unsigned long ulErrBuffSize
										   );  

// Ramp
double __stdcall SCXINextPointInRamp(double dSetpoint, 
	                                 double dRate, 
									 double dCurrentPoint, 
									 double *pMsTime);

// PID
void __stdcall SCXIConfigPID (unsigned short usNumPID, 
							  unsigned short usMode, 
							  double		 dPropBand, 
							  double		 dResetTime, 
							  double		 dRateTime, 
							  double		 dSetpoint, 
							  double		 dManSet);

double __stdcall SCXICyclePID (unsigned short	usNumPID, 
							   double			dProcessVariable);

void __stdcall SCXISetpointPID (unsigned short	usNumPID, 
							    double			dSetpoint);

void __stdcall SCXITunePID (unsigned short	usNumPID,
							double			dPropBand, 
							double			dResetTime, 
							double			dRateTime);

void __stdcall SCXIModePID (unsigned short	usNumPID,
							unsigned short	usMode);

void __stdcall SCXIManualSetPID (unsigned short	usNumPID,
							     double 		dManualSet);


// DMM
long __stdcall SCXIConfigDMM(unsigned char *pszDMM_ResourceName, 
							 unsigned long ulDMM_MeasurementType,
							 double		   dDMM_Range,
							 double		   dDMM_Resolution,
							 unsigned long ulDMM_SampleCount,
							 double        dDMM_SampleInterval,
							 unsigned long *pulDMM_Session);

long __stdcall  SCXIConfigSW1127(unsigned char *pszSwitchDeviceName,
						 	 	 unsigned char *pszSwitchScanList,
						 	 	 unsigned long ulSwitchTopology,
						 	 	 unsigned long ulSwitchTrigerSourceSC,
						 	 	 unsigned long ulSwitchTrigerSourceMod,
						 	 	 unsigned long *pulTaskHandle);

long __stdcall	SCXIConfigRTDMeasurement(unsigned char *pszDMM_ResourceName,
										 double		   dDMM_Range,
										 double		   dDMM_Resolution,
										 unsigned long ulDMM_SampleCount,
										 double        dDMM_SampleInterval,
										 unsigned char *pszSwitchDeviceName,
						 				 unsigned char *pszSwitchScanList,
										 unsigned long ulSwitchTopology,
										 unsigned long ulSwitchTrigerSourceSC,
										 unsigned long ulSwitchTrigerSourceMod,
										 unsigned long *pulDMM_Session,
										 unsigned long *pulTaskHandle);

long __stdcall	SCXIReadRTDMeasurement(unsigned long ulDMM_Session, 
									   unsigned long ulTaskHandle,
									   unsigned long ulNbRTDToRead,
									   double		 *pdRTDValues,
									   unsigned long *pudNbRTDReaded);

long __stdcall SCXICloseDMM(unsigned long ulDMM_Session);
