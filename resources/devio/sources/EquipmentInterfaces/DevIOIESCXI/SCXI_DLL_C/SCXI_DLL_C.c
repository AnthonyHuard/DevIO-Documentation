#include <analysis.h>
#include <ansi_c.h>
#include <NIDAQmx.h>
#include <DAQmxIOctrl.h>
#include <pid.h>
#include "SCXI_DLL_C.h"   




// Create Task
long __stdcall SCXICreateTask (unsigned char *pszName, 
							   unsigned char *pszErrBuffer,
							   unsigned long ulErrBuffSize,
	                           unsigned long *pulTaskHandle)
{
	int32 	iError;
	

	iError = DAQmxCreateTask(pszName, pulTaskHandle);
	
	if(iError)
	{
		*pulTaskHandle = 0;
		
		if(pszErrBuffer && ulErrBuffSize)
		{
			DAQmxGetErrorString (iError, pszErrBuffer, ulErrBuffSize);
		}
	}
	
	return iError;
}

// Clear Task
long __stdcall SCXIClearTask (unsigned long ulTaskHandle)
{
	if(ulTaskHandle!=0)
	{
		DAQmxStopTask(ulTaskHandle);
		DAQmxClearTask (ulTaskHandle);
	}
	return 0;
}

// Clear channels
long __stdcall SCXIClearChan (unsigned long ulTaskHandle)
{
	SCXIClearTask (ulTaskHandle);
	return 0;
}



//////////////////////////////////////////////////////////////////////////////
//							ETOR Exported Functions							//
//////////////////////////////////////////////////////////////////////////////

// Create logical TOR In channels
long __stdcall SCXICreateInChanDLines (unsigned char *pszTaskName,
									   unsigned char *pszDLines, 
									   unsigned char *pszErrBuffer,
									   unsigned long ulErrBuffSize,
									   unsigned long *pulTaskHandle
									   ) 
{
	int32 			iError;
	

	iError = SCXICreateTask(pszTaskName,pszErrBuffer,ulErrBuffSize,pulTaskHandle);
	
	if(!iError)
	{
		// Create logical Channels
		iError = DAQmxCreateDIChan (*pulTaskHandle, 
						   		    pszDLines, 
						   		  	"", 
						   		  	DAQmx_Val_ChanForAllLines);
		
		if(iError)
		{
			SCXIClearTask(*pulTaskHandle);
			*pulTaskHandle = 0;
			
			if(pszErrBuffer && ulErrBuffSize)
			{
				DAQmxGetErrorString (iError, pszErrBuffer, ulErrBuffSize);
			}
		}
	}

	return iError;
}

// READ ETOR
long __stdcall SCXIReadDLines (unsigned long ulTaskHandle,
							   unsigned long ulNbDLines, 
							   unsigned char *pucValues,
							   unsigned long *pulNbRead,
							   unsigned char *pszErrBuffer,
							   unsigned long ulErrBuffSize
							  ) 
{
	int32 			iError;
	int32 			iNbSamples;
	int32 			iNbBytes;
	

	// Read function
	iError = DAQmxReadDigitalLines (ulTaskHandle, 
								  1, // Nb samples to read
								  10.0, //Timeout
								  DAQmx_Val_GroupByChannel, 
								  pucValues,
								  ulNbDLines,
								  &iNbSamples, // Nb sample readed
								  &iNbBytes,   // Nb bytes readed
								  0);

	if(iError && pszErrBuffer && ulErrBuffSize)
	{
		DAQmxGetErrorString (iError, pszErrBuffer, ulErrBuffSize);
	}
	
	return iError;
}



// READ ETOR after create logical channels
long __stdcall SCXICreateChanAndReadDLines (unsigned char *pszTaskName,
											unsigned long ulNbDLines, 
	                                   		unsigned char *pszDLines, 
									   		unsigned char *pucValues,
											unsigned long *pulNbRead,
									   		unsigned char *pszErrBuffer,
									   		unsigned long ulErrBuffSize
									   	   ) 
{
	int32 			iError;
	int32 			iNbSamples;
	int32 			iNbBytes;
	TaskHandle		hTask=0;
	

	iError = SCXICreateInChanDLines (pszTaskName,
									 pszDLines, 
									 pszErrBuffer,
									 ulErrBuffSize,
									 &hTask);

	
	if(!iError)
	{
		// Read function
		iError = DAQmxReadDigitalLines (hTask, 
									  1, // Nb samples to read
									  10.0, //Timeout
									  DAQmx_Val_GroupByChannel, 
									  pucValues,
									  ulNbDLines,
									  &iNbSamples, // Nb sample readed
									  &iNbBytes,   // Nb bytes readed
									  0);

		if(iError && pszErrBuffer && ulErrBuffSize)
		{
			DAQmxGetErrorString (iError, pszErrBuffer, ulErrBuffSize);
		}
		
		SCXIClearTask(hTask);
		hTask = 0;
	}
	
	return iError;
}


// WRITE ETOR
long __stdcall SCXIWriteDLines (unsigned long ulNbChannels, 
								unsigned char *pszChannelNames, 
								unsigned char *pucValues,
								unsigned char *pszErrBuffer,
								unsigned long ulErrBuffSize
							   ) 
{
	int32 			iError;
	int32 			iNbSamples;
	TaskHandle		hTask=0;
	

	iError = SCXICreateTask("WRITE_LINES_TASK",pszErrBuffer,ulErrBuffSize,&hTask);
	
	if(!iError)
	{
		// The Global Channels are created whith Measurement & Automation Explorer (MAX)
		// 	We added their to the task
		iError = DAQmxAddGlobalChansToTask (hTask, pszChannelNames);
		
		if(!iError)
		{
			// Start task
			iError = DAQmxStartTask(hTask);
			
			if(!iError)
			{
				// Write function
				iError = DAQmxWriteDigitalLines (hTask, 
							                    1, // Nb samples to write
												1, // auto start
												10.0, 
												DAQmx_Val_GroupByChannel, 
												pucValues, 
												&iNbSamples, 
												0);
			}
		}
		
		if(iError && pszErrBuffer && ulErrBuffSize)
		{
			DAQmxGetErrorString (iError, pszErrBuffer, ulErrBuffSize);
		}
		
		SCXIClearTask(hTask);
		hTask = 0;
	}
	
	return iError;
}



// WRITE ETOR  after create logical channels
long __stdcall SCXICreateChanAndWriteDLines (unsigned long ulNbDLines, 
											 unsigned char *pszDLines, 
											 unsigned char *pucValues,
											 unsigned char *pszErrBuffer,
											 unsigned long ulErrBuffSize
											)  
{
	int32 			iError;
	int32 			iNbSamples;
	TaskHandle		hTask=0;
	

	iError = SCXICreateTask("WRITE_LINES_TASK",pszErrBuffer,ulErrBuffSize,&hTask);
	
	if(!iError)
	{
		// Create logical Channels
		iError = DAQmxCreateDOChan (hTask, 
						   		    pszDLines, 
						   		  	"", 
						   		  	DAQmx_Val_ChanForAllLines);
		
		if(!iError)
		{
			// Start task
			iError = DAQmxStartTask(hTask);
			
			if(!iError)
			{
				// Write function
				iError = DAQmxWriteDigitalLines (hTask, 
							                    1, // Nb samples to write
												1, // auto start
												10.0, 
												DAQmx_Val_GroupByChannel, 
												pucValues, 
												&iNbSamples, 
												0);
			}
		}
		
		if(iError && pszErrBuffer && ulErrBuffSize)
		{
			DAQmxGetErrorString (iError, pszErrBuffer, ulErrBuffSize);
		}
		
		SCXIClearTask(hTask);
		hTask = 0;
	}
	
	return iError;
}





//////////////////////////////////////////////////////////////////////////////
//							ANA Exported Functions							//
//////////////////////////////////////////////////////////////////////////////

// Create logical ana In channels
long __stdcall SCXICreateInChanAna64 (unsigned char	*pszTaskName,
									  unsigned long ulTypeAnaIn,
									  double		dRate,       // In Hz (Use for RTD)
									  unsigned long ulNbSamplesToRead,
									  double		dGain,
									  double		dFilterFrequency,  // In Hz (Use for RTD)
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
								     ) 
{
	int32 			iError=0;
	int32			iLocation=0;
	int32			iTCType=0;
	int32			iCJC=0;
	int32			iRTDType;
	int32			iWireMode=0;
	
	iError = SCXICreateTask(pszTaskName,pszErrBuffer,ulErrBuffSize,pulTaskHandle);
	
	if(!iError)
	{
		// Create logical Channels swith the specified type
		switch (ulTypeAnaIn)
		{
			case SCXI_AI_VOLTAGE:
				iError = DAQmxCreateAIVoltageChan (*pulTaskHandle, 
					                               pszAnaIn,
												   "",
												   DAQmx_Val_Cfg_Default,
												   dMinValue,
												   dMaxValue,
												   DAQmx_Val_Volts, 
												   "");
				
				break;
				
			case SCXI_AI_CURRENT:
				iLocation = dParam1;
				switch(iLocation)
				{
					case SCXI_INTERNAL_SHUNT_RESISTOR:
						iLocation = DAQmx_Val_Internal;
						break;
					case SCXI_EXTERNAL_SHUNT_RESISTOR:
						iLocation = DAQmx_Val_External;
						break;
				}   
				
				iError = DAQmxCreateAICurrentChan (*pulTaskHandle, 
					                               pszAnaIn,
												   "",
												   DAQmx_Val_Cfg_Default,
												   dMinValue,
												   dMaxValue,
												   DAQmx_Val_Amps,
										  		   iLocation, // Normaly external
												   dParam2, // normaly 249.0 Ohm
												   "");

				break;
			
			case SCXI_AI_THERMO_CPL:
				iTCType = dParam1;
				switch(iTCType)
				{
					case SCXI_TC_J:
						iTCType = DAQmx_Val_J_Type_TC;
						break;
					case SCXI_TC_K:
						iTCType = DAQmx_Val_K_Type_TC;
						break;
					case SCXI_TC_N:
						iTCType = DAQmx_Val_N_Type_TC;
						break;
					case SCXI_TC_R:
						iTCType = DAQmx_Val_R_Type_TC;
						break;
					case SCXI_TC_S:
						iTCType = DAQmx_Val_S_Type_TC;
						break;
					case SCXI_TC_T:
						iTCType = DAQmx_Val_T_Type_TC;
						break;
					case SCXI_TC_B:
						iTCType = DAQmx_Val_B_Type_TC;
						break;
					case SCXI_TC_E:
						iTCType = DAQmx_Val_E_Type_TC;
						break;
				}
				
				iCJC = dParam2;
				switch(iCJC)
				{
					case SCXI_CJC_BUILT:
						iCJC = DAQmx_Val_BuiltIn;
						break;
					case SCXI_CJC_CONST:
						iCJC = DAQmx_Val_ConstVal;
						break;
					case SCXI_CJC_CHAN:
						iCJC = DAQmx_Val_Chan;
						break;
				}
				
				iError = DAQmxCreateAIThrmcplChan (*pulTaskHandle, 
					                               pszAnaIn,
												   "",
												   dMinValue,
												   dMaxValue,
												   DAQmx_Val_DegC, 
												   iTCType, //normaly type T
										  		   iCJC, // normaly DAQmx_Val_ConstVal
												   dParam3, // normaly 25.0 
												   pszParam); // Normaly ""
				break;
				
			case SCXI_AI_RTD:
				iRTDType = dParam1;
				switch(iRTDType)
				{
					case SCXI_PT3750:
						iRTDType = DAQmx_Val_Pt3750;
						break;
					case SCXI_PT3851:
						iRTDType = DAQmx_Val_Pt3851;
						break;
					case SCXI_PT3911:
						iRTDType = DAQmx_Val_Pt3911;
						break;
					case SCXI_PT3916:
						iRTDType = DAQmx_Val_Pt3916;
						break;
					case SCXI_PT3920:
						iRTDType = DAQmx_Val_Pt3920;
						break;
					case SCXI_PT3928:
						iRTDType = DAQmx_Val_Pt3928;
						break;
				}
				
				iWireMode = dParam2;
				switch(iWireMode)
				{
					case SCXI_2WIRE:
						iWireMode = DAQmx_Val_2Wire ;
						break;
					case SCXI_3WIRE:
						iWireMode = DAQmx_Val_3Wire ;
						break;
					case SCXI_4WIRE:
						iWireMode = DAQmx_Val_4Wire ;
						break;
				}
				
				iLocation = dParam3;
				switch(iLocation)
				{
					case SCXI_INTERNAL_EXCITATION:
						iLocation = DAQmx_Val_Internal;
						break;
					case SCXI_EXTERNAL_EXCITATION:
						iLocation = DAQmx_Val_External;
						break;
					case SCXI_NONE_EXCITATION:
						iLocation = DAQmx_Val_None;
						break;
				}   
				
				iError = DAQmxCreateAIRTDChan (*pulTaskHandle, 
				                               pszAnaIn,
											   "",
											   dMinValue,
											   dMaxValue,
											   DAQmx_Val_DegC, 
											   iRTDType, //??????
									  		   iWireMode, // normaly 4 wire mode
											   iLocation, // normaly internal 
											   dParam4,  // 0.450 mA
											   dParam5);  // 100 Ohm = 0°C
				
				break;
		}
		
		if(!iError)										   
		{
				
			if(ulTypeAnaIn == SCXI_AI_RTD)
			{
				
				if(!iError)
				{
					// Filtrage toujours actif
					iError = DAQmxSetChanAttribute(*pulTaskHandle, "", 
						                           DAQmx_AI_Lowpass_Enable, TRUE);
				}
				
				if(!iError)
				{
					// Valeur conseillée pour la fréquence de filtrage
					// Avec 1122 : 4KHz 
					// Avec 1121 : 4Hz
					iError = DAQmxSetChanAttribute(*pulTaskHandle, "", 
						                           DAQmx_AI_Lowpass_CutoffFreq, dFilterFrequency);
				}
				
				if(!iError)
				{
					// Valeur concseillée pour le gain
					// Avec 1122 : 0 (on ne change pas la valeur)
					// Avec 1121 : 50
					if(dGain!=0)
					{
						iError = DAQmxSetChanAttribute (*pulTaskHandle, "", DAQmx_AI_Gain, dGain);
					}
				}
	
				if(!iError)
				{
					iError = DAQmxSetChanAttribute (*pulTaskHandle, "", DAQmx_AI_Excit_VoltageOrCurrent, DAQmx_Val_Current);
				}
				
				if(!iError)
				{
					// Valeur concseillée pour la vitesse (en nombre d'échantillons par seconde)
					// Avec 1122 : 1 (un échantillon à la fois) si plusieurs voies
					//             10000 si une seule voie
					// Avec 1121 : 10000
					
					// Valeur concseillée pour le nombre d'échantillons à prendre à chaque lecture
					// Avec 1122 : sans objet si vitesse = 1 
					//             1000 si une seule voie
					// Avec 1121 : 500
					
					if(dRate>1)
					{
						iError = DAQmxCfgSampClkTiming (*pulTaskHandle, "", dRate, 
							DAQmx_Val_Rising, DAQmx_Val_FiniteSamps, ulNbSamplesToRead);
					}
				}
			}
			else 
			{
				// Set the Auto Zero Attribute at Once time
				iError = DAQmxSetChanAttribute(*pulTaskHandle,"", 
					                           DAQmx_AI_AutoZeroMode,DAQmx_Val_Once);
			}
			
			// Ajouté le 22/01/09 chez THERMODYN pour test (freq de coupure du filtre passe bas à 4 Hz pour les mesure
			// 4 - 20 mA)
			if(ulTypeAnaIn == SCXI_AI_CURRENT)
			{
				iError = DAQmxSetChanAttribute(*pulTaskHandle, "", 
					                           DAQmx_AI_Lowpass_CutoffFreq, 4.00);
			}
		}
		
		if(iError)
		{
			SCXIClearTask(*pulTaskHandle);
			*pulTaskHandle = 0;
			
			if(pszErrBuffer && ulErrBuffSize)
			{
				DAQmxGetErrorString (iError, pszErrBuffer, ulErrBuffSize);
			}
		}
	}
	
	
	return iError;
}





// READ ANA
long __stdcall SCXIReadAna64 (unsigned long ulTaskHandle,
							  unsigned long ulTypeAnaIn,
 						      unsigned long ulNbAnaIn,
							  unsigned long ulNbSamplesToRead, // Use for RTD
							  double 	   	*pdValues,
							  unsigned long *pulNbRead,
						      unsigned char *pszErrBuffer,
							  unsigned long ulErrBuffSize
							 ) 
{
	int32 			iError;
	int32 			iNbSamplesReaded;
	int32 			i;
	double 			adValues[SCXI_MAX_ANA_IN*SCXI_MAX_SAMPLES];

	
	if(ulTypeAnaIn == SCXI_AI_RTD && ulNbAnaIn <= SCXI_MAX_ANA_IN)
	{
		// Read ulNbSamplesToRead per channel
		
		iError = DAQmxReadAnalogF64 (ulTaskHandle, 
									 DAQmx_Val_Auto, // Nb samples to read
									 10.0, //Timeout (s)
									 DAQmx_Val_GroupByChannel, 
									 adValues, 
									 ulNbAnaIn*ulNbSamplesToRead, 
									 &iNbSamplesReaded, // Nb sample readed, 
									 0);
		if(!iError)
		{
			if(iNbSamplesReaded)
			{
				for (i=0; i<ulNbAnaIn; i++)
				{
					Mean (&adValues[i*iNbSamplesReaded], iNbSamplesReaded ,&pdValues[i]);
				}
				
				*pulNbRead = iNbSamplesReaded;
			}
			else
			{   for(i=0; i<ulNbAnaIn; i++)
				{
					pdValues[i] = 0;
					*pulNbRead = 0;
				}
			}
		}
	}
	else
	{
		// Just One Sample per channel
		
		iError = DAQmxReadAnalogF64 (ulTaskHandle, 
									 1, // Nb samples to read
									 10.0, //Timeout (s)
									 DAQmx_Val_GroupByChannel, 
									 pdValues, 
									 ulNbAnaIn, 
									 &iNbSamplesReaded, // Nb sample readed, 
									 0);
	
		*pulNbRead = iNbSamplesReaded;
	}
								 
	if(iError && pszErrBuffer && ulErrBuffSize)
	{
		DAQmxGetErrorString (iError, pszErrBuffer, ulErrBuffSize);
	}
	
	return iError;
}

// READ ANA after create logical channels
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
										   double		 dMinValue,
										   double		 dMaxValue,
										   double		 dParam1,
										   double		 dParam2,
										   double		 dParam3,
										   double		 dParam4,
										   double		 dParam5,
										   unsigned char *pszParam,
										   unsigned char *pszErrBuffer,
										   unsigned long ulErrBuffSize
										  ) 
{
	int32 			iError;
	//int32 			iNbSamples;
	TaskHandle		hTask=0;
	

	iError = SCXICreateInChanAna64 (pszTaskName,
									ulTypeAnaIn,
									dRate,
									ulNbSamplesToRead,
									dGain,
									dFilterFrequency,
									pszAnaIn, 
									dMinValue,
									dMaxValue,
									dParam1,
									dParam2,
									dParam3,
									dParam4,
									dParam5,
									pszParam,
									pszErrBuffer,
									ulErrBuffSize,
									&hTask
									); 


	if(!iError)
	{
		// Read function
		iError = SCXIReadAna64 (hTask,
	                            ulTypeAnaIn,
								ulNbAnaIn,
								ulNbSamplesToRead,
							    pdValues,
								pulNbRead,
								pszErrBuffer,
								ulErrBuffSize);
								
		SCXIClearTask(hTask);
		hTask = 0;
	}
	
	return iError;
}



// WRITE ANA
long __stdcall SCXIWriteAna64 (unsigned long ulNbChannels, 
	                           unsigned char *pszChannelNames, 
							   double 	   	 *pdValues,
							   unsigned char *pszErrBuffer,
							   unsigned long ulErrBuffSize
							  ) 
{
	int32 			iError;
	int32 			iNbSamples;
	TaskHandle		hTask=0;
	

	iError = SCXICreateTask("WRITE_CURRENT_TASK",pszErrBuffer,ulErrBuffSize,&hTask);
	
	if(!iError)
	{
		// The Global Channels are created whith Measurement & Automation Explorer (MAX)
		// 	We added their to the task
		iError = DAQmxAddGlobalChansToTask (hTask, pszChannelNames);

		if(!iError)
		{
			// Start task
			iError = DAQmxStartTask(hTask);
			
			if(!iError)
			{
				// Write function
				iError = DAQmxWriteAnalogF64 (hTask, 
											  1, 
											  1, 
											  10.0, 
											  DAQmx_Val_GroupByChannel, 
											  pdValues, 
											  &iNbSamples,
											  0);
			}
		}
		
		if(iError && pszErrBuffer && ulErrBuffSize)
		{
			DAQmxGetErrorString (iError, pszErrBuffer, ulErrBuffSize);
		}
		
		SCXIClearTask(hTask);
		hTask = 0;
	}
	
	return iError;
}



// WRITE ANA after create logical channels
long __stdcall SCXICreateChanAndWriteAna64 (unsigned long ulTypeAnaOut,
											unsigned long ulNbAnaOut, 
	                                   		unsigned char *pszAnaOut, 
											double 	   *pdValues,
											double		   dMinValue,
											double		   dMaxValue,
											unsigned char *pszErrBuffer,
											unsigned long ulErrBuffSize
										   )  
{
	int32 			iError;
	int32 			iNbSamples;
	TaskHandle		hTask=0;
	

	iError = SCXICreateTask("WRITE_CURRENT_TASK",pszErrBuffer,ulErrBuffSize,&hTask);
	
	if(!iError)
	{
		// Create logical Channels swith the specified type
		switch (ulTypeAnaOut)
		{
			case SCXI_AO_VOLTAGE:
				iError = DAQmxCreateAOVoltageChan (hTask, 
					                               pszAnaOut, 
												   "", 
												   dMinValue,
												   dMaxValue,
												   DAQmx_Val_Volts, 
												   "");
				break;
				
			case SCXI_AO_CURRENT:
				iError = DAQmxCreateAOCurrentChan (hTask, 
					                               pszAnaOut, 
												   "", 
												   dMinValue,
												   dMaxValue,
												   DAQmx_Val_Amps, 
												   "");
				break;
		}
		

		if(!iError)
		{
			// Start task
			iError = DAQmxStartTask(hTask);
			
			if(!iError)
			{
				// Write function
				iError = DAQmxWriteAnalogF64 (hTask, 
											  1, 
											  1, 
											  10.0, 
											  DAQmx_Val_GroupByChannel, 
											  pdValues, 
											  &iNbSamples,
											  0);
			}
		}
		
		if(iError && pszErrBuffer && ulErrBuffSize)
		{
			DAQmxGetErrorString (iError, pszErrBuffer, ulErrBuffSize);
		}
		
		SCXIClearTask(hTask);
		hTask = 0;
	}
	
	return iError;
}



//////////////////////////////////////////////////////////////////////////////
//							RAMP Functions									//
//////////////////////////////////////////////////////////////////////////////


// Calculate next point in a ramp :

// Setpoint (dSetpoint) and Current Point (dCurrentPoint) are in percent.
// Rate (dRate) is in percent by seconde
// The time in ms (pMsTime) is an IN/OUT argument:
//		IN  = the time of the last ceculated point
//		OUT = the time of the new ceculated point
// This time must be at 0 for the first point (beginning of the ramp)

double __stdcall SCXINextPointInRamp(double dSetpoint, 
	                                 double dRate, 
									 double dCurrentPoint, 
									 double *pMsTime)
{
	double 		  dNewPoint;
	double 		  dDeltaTime=0;
	double		  dDeltaOutput;
	
	if(*pMsTime == 0)
	{
		// Start the ramp
		*pMsTime = clock();
		dNewPoint = dCurrentPoint;
	}
	else
	{
		dDeltaTime = clock() - *pMsTime;
		
		dDeltaOutput = (dRate * dDeltaTime)*0.001;
		
	    if (dDeltaOutput > 0 && dCurrentPoint < dSetpoint) 
		{
	        /* Ramp Up */
	        dNewPoint = dCurrentPoint + dDeltaOutput;
	        if (dSetpoint < dNewPoint)
			{
	            dNewPoint = dSetpoint;
			}
	    } 
		else if (dDeltaOutput <= 0 && dCurrentPoint > dSetpoint)
		{
	        /* Ramp Down */
	        dNewPoint = dCurrentPoint + dDeltaOutput;
	        if (dNewPoint <= dSetpoint)
			{
	            dNewPoint = dSetpoint;
			}
	    }
		else 
		{
	        /* Ramp What? dRate inconsitent with last_output and dSetpoint */
	        dNewPoint = dCurrentPoint;
	    }
		*pMsTime = clock();
	}
	return dNewPoint;
}



//////////////////////////////////////////////////////////////////////////////
//							PID Functions									//
//////////////////////////////////////////////////////////////////////////////

// Initializes the global variables of the control loop.
// This function must be called before all other PID function.
// usNumPID : 0..4
// usMode : 0 = manual, 1=AUTO
// dPropBand : proportional band in percent (=100/G)
// dResetTime : Integral in secondes
// dRateTime : Derivation in secondes
// dSetpoint : Setpoint in percent
// dManset : Manual setting in percentage variation from output value
//           (used if manual mode
void __stdcall SCXIConfigPID (unsigned short usNumPID, 
							  unsigned short usMode, 
							  double		 dPropBand, 
							  double		 dResetTime, 
							  double		 dRateTime, 
							  double		 dSetpoint, 
							  double		 dManSet)
{
	pid_config((int)usNumPID,
		       (int)usMode, 
			   dPropBand, 
			   dResetTime / 60, // in minutes 
			   dRateTime / 60,  // in minutes
			   1, 				// REV_ACTING
			   dSetpoint,
			   10.0, 
			   dManSet);	
}



// Calcul a neaw value for the manipulated variable
double __stdcall SCXICyclePID (unsigned short	usNumPID, 
							   double			dProcessVariable)
{
	double dMV;

	dMV = pid_cycle((int)usNumPID, 
		            dProcessVariable, 
					-1); // Internal timer
	return(dMV);
}

// Change the Setpoint
void __stdcall SCXISetpointPID (unsigned short	usNumPID, 
							    double			dSetpoint)
{
	pid_setpoint((int)usNumPID, dSetpoint);
}

// Sets new PID tuning parameters
void __stdcall SCXITunePID (unsigned short	usNumPID,
							double			dPropBand, 
							double			dResetTime, 
							double			dRateTime)
{
	pid_tune((int)usNumPID, dPropBand, dResetTime, dRateTime);
}

// Change mode
void __stdcall SCXIModePID (unsigned short	usNumPID,
							unsigned short	usMode)
{
	pid_mode((int)usNumPID, (int)usMode);
}

// Set the manual output value
void __stdcall SCXIManualSetPID (unsigned short	usNumPID,
							     double 		dManualSet)
{
	pid_manualset((int)usNumPID, dManualSet);
}




