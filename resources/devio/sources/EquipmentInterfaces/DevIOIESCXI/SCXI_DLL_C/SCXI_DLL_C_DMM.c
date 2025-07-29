#include <utility.h>
#include <analysis.h>
#include <ansi_c.h>
#include <NIDAQmx.h>
#include <DAQmxIOctrl.h>
#include <pid.h>
#include <nidmm.h> 
#include "SCXI_DLL_C.h"   


extern long SCXIOhmToDegreeCelcius (double *pRT, double *pT);

//////////////////////////////////////////////////////////////////////////////
//							DMM & Switch Functions 							//
//////////////////////////////////////////////////////////////////////////////



//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
void niDMM_ErrorHandler(ViSession session, ViStatus status)   
{
   ViChar *buffer = VI_NULL;
   ViChar *pos = VI_NULL;
   ViStatus errorNumber = VI_SUCCESS;
   ViInt32 bufferSize = 0;
   bufferSize = niDMM_GetError(session, &errorNumber, 0, buffer);
   //  the additional 256 bytes are for the static text before the description.
   pos = buffer = malloc(bufferSize + 256);
   pos += sprintf(pos, "NI-DMM Error\n\nError:%d (0x%x)\n", status, status);
   niDMM_GetError(session, &errorNumber, bufferSize, pos);
   MessagePopup("Error!", buffer);
   free(buffer);
}
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@




long __stdcall SCXICloseDMM(unsigned long ulDMM_Session)
{
	return(niDMM_close (ulDMM_Session));
}

long __stdcall SCXIConfigDMM(unsigned char *pszDMM_ResourceName, 
							 unsigned long ulDMM_MeasurementType,
							 double		   dDMM_Range,
							 double		   dDMM_Resolution,
							 unsigned long ulDMM_SampleCount,
							 double        dDMM_SampleInterval,
							 unsigned long *pulDMM_Session)
{
	ViStatus 		DMM_Error; 
	ViSession 		DMM_Session = VI_NULL;
	ViInt32 		DMM_MeasurementType = 0;
	ViReal64		DMM_Range;
	ViReal64		DMM_Resolution;
	ViInt32 		DMM_SampleCount;
	ViReal64 		DMM_SampleInterval;
	
	
  	//Open a session to the DMM.
   	DMM_Error = niDMM_init(pszDMM_ResourceName,
                          VI_TRUE,
                          VI_TRUE,
                          &DMM_Session);
   
	if(DMM_Error < VI_SUCCESS)
	{
		//niDMM_ErrorHandler(DMM_Session, DMM_Error);
		DMM_Error = -100;
	}
		
	if(DMM_Error >= VI_SUCCESS)
	{
	   //Configure the function, range, and resolution of the measurement.
		
		// Type de mesure
		switch(ulDMM_MeasurementType)
		{
			case SCXI_DC_VOLTS_MEASUREMENT:
				DMM_MeasurementType = IVIDMM_VAL_DC_VOLTS;
				break;
			case SCXI_AC_VOLTS_MEASUREMENT:
				DMM_MeasurementType = IVIDMM_VAL_AC_VOLTS;
				break;
			case SCXI_DC_CURRENT_MEASUREMENT:
				DMM_MeasurementType = IVIDMM_VAL_DC_CURRENT;
				break;
			case SCXI_AC_CURRENT_MEASUREMENT:
				DMM_MeasurementType = IVIDMM_VAL_AC_CURRENT;
				break;
			case SCXI_2_WIRE_RESISTANCE_MEASUREMENT:
				DMM_MeasurementType = NIDMM_VAL_2_WIRE_RES;
				break;
			case SCXI_4_WIRE_RESISTANCE_MEASUREMENT:
				DMM_MeasurementType = NIDMM_VAL_4_WIRE_RES;
				break;
			case SCXI_DIODE_MEASUREMENT:
				DMM_MeasurementType = NIDMM_VAL_PERIOD;
				break;
			case SCXI_FREQUENCY_MEASUREMENT:
				DMM_MeasurementType = NIDMM_VAL_FREQ;
				break;
		}	
		
		
		DMM_Range = (ViReal64)dDMM_Range;
		DMM_Resolution = (ViReal64)dDMM_Resolution;
			
		DMM_Error = niDMM_ConfigureMeasurementAbsolute (DMM_Session, 
			                                           DMM_MeasurementType, 
													   DMM_Range,			 
													   DMM_Resolution);		
		if(DMM_Error < VI_SUCCESS)
		{
			DMM_Error = -110;
		}
		
	}
   	
	if(DMM_Error >= VI_SUCCESS)
	{
		//Configures offset comp.
		DMM_Error = niDMM_ConfigureOffsetCompOhms (DMM_Session, 
			                           NIDMM_VAL_OFFSET_COMP_OHMS_ON);
		if(DMM_Error < VI_SUCCESS)
		{
			DMM_Error = -120;
		}
	}

	if(DMM_Error >= VI_SUCCESS)
	{
		//Configures a multipoint acquisition.
		DMM_SampleCount = (ViInt32)ulDMM_SampleCount;
		DMM_SampleInterval = (ViReal64)dDMM_SampleInterval;
	    DMM_Error = niDMM_ConfigureMultiPoint(DMM_Session,
	                                         1,                  //triggerCount
	                                         DMM_SampleCount,	 
	                                         NIDMM_VAL_INTERVAL, //sampleTrigger
	                                         DMM_SampleInterval 
	                                         );
		if(DMM_Error < VI_SUCCESS)
		{
			DMM_Error = -130;
		}
	}
   	
	
	if(DMM_Error >= VI_SUCCESS)
	{
		//Configures the destination of the DMM output trigger (Measurement Complete). 
		//This should match the switch module input trigger.
		DMM_Error = niDMM_ConfigureMeasCompleteDest(DMM_Session,
                                                   NIDMM_VAL_EXTERNAL
                                                   );
		if(DMM_Error < VI_SUCCESS)
		{
			DMM_Error = -140;
		}
	}
   	

	
	*pulDMM_Session = (unsigned long)DMM_Session;
	
	return ((long)DMM_Error);
}	



long __stdcall  SCXIConfigSW1127(unsigned char *pszSwitchDeviceName,
						 	 	 unsigned char *pszSwitchScanList,
						 	 	 unsigned long ulSwitchTopology,
						 	 	 unsigned long ulSwitchTrigerSourceSC,
						 	 	 unsigned long ulSwitchTrigerSourceMod,
						 	 	 unsigned long *pulTaskHandle)
{
	int32		iError;
	TaskHandle 	MyTaskHandle=0;
	char		szSwitchTopology[50]="";
	char		szSwitchTriggerSource[50];
	
	// Topology (1, 2 ou 4 fils)
	switch(ulSwitchTopology)
	{
		case SCXI_1WIRE:
			strcpy(szSwitchTopology, DAQmx_Val_Switch_Topology_1127_1_Wire_64x1_Mux);
			break;
		case SCXI_2WIRE:
			strcpy(szSwitchTopology, DAQmx_Val_Switch_Topology_1127_2_Wire_32x1_Mux);
			break;
		case SCXI_4WIRE:
			strcpy(szSwitchTopology, DAQmx_Val_Switch_Topology_1127_4_Wire_16x1_Mux);
			break;
		default:
			strcpy(szSwitchTopology, DAQmx_Val_Switch_Topology_1127_Independent);
			break;
	}	
	iError = DAQmxSwitchSetTopologyAndReset (pszSwitchDeviceName,
											 szSwitchTopology);
	
	if(iError < 0)
	{
		iError = -200;
	}
	
	if(iError>=0)
	{
		// Scan List
		iError = DAQmxSwitchCreateScanList (pszSwitchScanList, &MyTaskHandle);
		if(iError < 0)
		{
			iError = -210;
		}
	}

	if(iError>=0)
	{
		// Scan in continue
		iError = DAQmxSetSwitchScanAttribute (MyTaskHandle, 
											  DAQmx_SwitchScan_RepeatMode,
											  DAQmx_Val_Cont);
		if(iError < 0)
		{
			iError = -220;
		}
	}
	
	if(iError>=0)
	{
		// Trigger Type
		iError = DAQmxSetTrigAttribute (MyTaskHandle, 
										DAQmx_AdvTrig_Type, 
										DAQmx_Val_DigEdge);
		if(iError < 0)
		{
			iError = -230;
		}
	}
	
	if(iError>=0)
	{
		// Trigger Source
		sprintf(szSwitchTriggerSource, "/SC%ldMod%ld/RearTrigIn",  ulSwitchTrigerSourceSC, ulSwitchTrigerSourceMod);
		iError = DAQmxSetTrigAttribute (MyTaskHandle, 
										DAQmx_DigEdge_AdvTrig_Src, 
										szSwitchTriggerSource);
		if(iError < 0)
		{
			iError = -240;
		}
	}
	
	if(iError>=0)
	{
		// Routes Signal
		iError = DAQmxExportSignal (MyTaskHandle, 
			                        DAQmx_Val_AdvCmpltEvent, 
									"");
		if(iError < 0)
		{
			iError = -250;
		}
	}

	if(iError>=0)
	{
		// Start the task created whith scan list (DAQmxSwitchCreateScanList)
		iError = DAQmxStartTask (MyTaskHandle);
		if(iError < 0)
		{
			iError = -260;
		}
	}

	*pulTaskHandle = (unsigned long)MyTaskHandle;
	
	return ((long)iError);
}


			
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
										 unsigned long *pulTaskHandle)
{
	long 			lError=-1;
	unsigned long 	ulDMM_MeasurementType=0;
	
	// Le type de mesure doit être résistance 2 ou 4 fils
	if(ulSwitchTopology==SCXI_2WIRE || ulSwitchTopology==SCXI_4WIRE)
	{
		switch (ulSwitchTopology)
		{
			case  SCXI_2WIRE:
				ulDMM_MeasurementType = SCXI_2_WIRE_RESISTANCE_MEASUREMENT;
				break;
			case  SCXI_4WIRE:
				ulDMM_MeasurementType = SCXI_4_WIRE_RESISTANCE_MEASUREMENT;
				break;
		}
		
		lError = SCXIConfigDMM(pszDMM_ResourceName, 
							   ulDMM_MeasurementType, 
							   dDMM_Range,
							   dDMM_Resolution,
							   ulDMM_SampleCount,
							   dDMM_SampleInterval,
							   pulDMM_Session);
		if(lError>=0)
		{
			lError = SCXIConfigSW1127(pszSwitchDeviceName,
						              pszSwitchScanList,
						 			  ulSwitchTopology,
						 			  ulSwitchTrigerSourceSC,
						 			  ulSwitchTrigerSourceMod,
						 			  pulTaskHandle );
			
			if(lError>0)
			{
				// C'est un simple warning, on n'a pas d'erreur
				lError = 0;
			}
		}
		
	}
	
	return lError;
}


long SCXIWaitSwitchReady (unsigned long ulTaskHandle)
{
	int32 	iError, iCpt;
	bool32	bReady, bTimeOut;
	
	iError = DAQmxGetSwitchScanAttribute ((TaskHandle)ulTaskHandle, 
			                              DAQmx_SwitchScan_WaitingForAdv, 
										  &bReady);
	
	// wait until ready (max 1s)
	iCpt = 0;
	bTimeOut = FALSE;
	while(iError>=0 && bReady==FALSE && bTimeOut==FALSE)
	{
		// Sleep 10ms
		Delay (0.01);
		iCpt++;
		iError = DAQmxGetSwitchScanAttribute ((TaskHandle)ulTaskHandle, 
			                                  DAQmx_SwitchScan_WaitingForAdv, 
											  &bReady);
		if(iCpt==100 && !bReady)
		{
			bTimeOut = TRUE;
		}	
	}
	
	if(iError >= 0 && !bReady)
	{	
		// not ready
		iError = -1;
	}
		
	return ((long)iError);
}


long __stdcall	SCXIReadRTDMeasurement(unsigned long ulDMM_Session, 
									   unsigned long ulTaskHandle,
									   unsigned long ulNbRTDToRead,
									   double		 *pdRTDValues,
									   unsigned long *pudNbRTDReaded)
{
	ViStatus 		DMM_Error = -1;
	ViInt32 		i, ActualNumberOfPoints=0;
	ViReal64		*DMM_SamplesArray;
	double			dResistance;

	*pudNbRTDReaded = 0;
	
	DMM_SamplesArray = malloc(sizeof(ViReal64)*ulNbRTDToRead);
	
	if(DMM_SamplesArray)
	{
		// Wait ready
		if(SCXIWaitSwitchReady(ulTaskHandle)>=0)
		{
	
			//Initiate the DMM measurement.
			DMM_Error = niDMM_Initiate((ViSession)ulDMM_Session);

			if(DMM_Error >= VI_SUCCESS)
			{
				//Download data from the DMM.
				DMM_Error = niDMM_FetchMultiPoint((ViSession)ulDMM_Session,
		                                   	      NIDMM_VAL_TIME_LIMIT_AUTO,
		                                   	      (ViInt32)ulNbRTDToRead,
		                                   	      DMM_SamplesArray,
		                                   	      &ActualNumberOfPoints
		                                  	      );
		    }
	
			if(DMM_Error >= VI_SUCCESS)
			{
				for(i=0; i<ActualNumberOfPoints; i++)
				{
					dResistance = (double)DMM_SamplesArray[i];
					SCXIOhmToDegreeCelcius(&dResistance, &pdRTDValues[i] );
				}
				*pudNbRTDReaded = (unsigned long)ActualNumberOfPoints;
			}
		}
		free(DMM_SamplesArray);
	}
	
	return ((long)DMM_Error);
}

