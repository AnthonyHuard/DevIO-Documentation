/*****************************************************************************
    This sample program demonstrates the use of the PID Control Instrument
    Library Lead-Lag function.  Input to Lead-Lag in this demo is either
    a sine or square wave.

    Note:   This program requires the PID Control instrument driver and
            a VGA video adapter running in 640x480 or better resolution.

*****************************************************************************/
/* define CVICALLBACK so example programs work under CVI 3.1*/
#if !defined(_NI_mswin32_) && !defined(_WIN32)
    #if (!defined(_CVI_)) || (defined(_CVI_) && ((_CVI_==1) || (_CVI_==301) || (_CVI_==310)))
        #ifndef CVICALLBACK
            #define CVICALLBACK
        #endif
    #endif    
#endif

#include <pid.h>
#include <ansi_c.h>
#include <utility.h>
#include <analysis.h>
#include <userint.h>
#include "ldlgdemo.h"                /* The .UIR include file */

/*==============================================================
    The following constants, static variables and functions are
    accessible throughout the program.
===============================================================*/
#define FALSE               0
#define TRUE                1
#define OUR_LOOP            0       /* can be 0..4 */

static int p;                       /* main panel handle */

static double gain, lead_time, lag_time;
static double cycle_time;
static double plot_array[2];                        /* strip chart array */
static double start_time, current_time;             /* general purpose variables */
static double wave_in, wave_out;
static int i, count;
static int update_output, running = 0;
static int panel, ctrl;
static int waveform_type = 1, curr_wave_x = 0;

/*==========================================================*/

int CVICALLBACK MainCallback (int panelOrMenuBarHandle, int controlOrMenuItemID,
                  int event, void *callbackData, int eventData1,
                  int eventData2);

double square_wave(
double x,
double wavelength)
{
     if ((x - (wavelength * floor(x / wavelength))) < (wavelength / 2))
        return 0.0;
     return 1.0;
}

void main (void)
{

    for (i=0; i<2; i++) plot_array[i] = 0;       /* initialize chart arrays */
    p = LoadPanel (0, "ldlgdemo.uir", ldlgdemo);
    DisplayPanel (p);
    GetCtrlVal(p, ldlgdemo_gain, &gain);
    GetCtrlVal(p, ldlgdemo_lag_time, &lag_time);
    GetCtrlVal(p, ldlgdemo_lead_time, &lead_time);
    pid_ld_lg_tune(OUR_LOOP, gain, lag_time, lead_time);
    GetCtrlVal(p, ldlgdemo_cycle_time, &cycle_time);

    start_time = Timer ();
    update_output = TRUE;

    InstallMainCallback (MainCallback, 0, 1);
    RunUserInterface();


}


/***************************************************************
The Lead-Lag algorithm must be called repeatedly.
The GUI MainCallback loop serves nicely for this purpose.
In addition to calling the Lead-Lag algorithm, we also check
for and act upon user inputs to the panel's controls.
****************************************************************/

int CVICALLBACK MainCallback (int panelHandle, int controlID,
                  int event, void *callbackData, int eventData1,
                  int eventData2)
{


    if (controlID != ldlgdemo_quit)
        {
        /* Check for and handle control events */
        if (event == EVENT_COMMIT)
        {
            switch (controlID)
            {
                /* tuning parameter change */
                case ldlgdemo_gain:
                case ldlgdemo_lag_time:
                case ldlgdemo_lead_time:

                    GetCtrlVal(p, ldlgdemo_gain, &gain);
                    GetCtrlVal(p, ldlgdemo_lag_time, &lag_time);
                    GetCtrlVal(p, ldlgdemo_lead_time, &lead_time);
                    pid_ld_lg_tune(OUR_LOOP, gain, lag_time, lead_time);
                    SetActiveCtrl (p, controlID);
                    break;
                case ldlgdemo_waveform:
                    GetCtrlVal(p, ldlgdemo_waveform, &waveform_type);
                    SetActiveCtrl (p, controlID);
                    break;
                case ldlgdemo_cycle_time:
                    GetCtrlVal(p, ldlgdemo_cycle_time, &cycle_time);
                    SetActiveCtrl (p, controlID);
                    break;
                case ldlgdemo_start_pause:
                    running = !running;
                    break;
                /* none of the above */
                default:
                    break;
            }
        }
        if (running) {
            if (update_output)  {
                /*********************************************************
                        Plot input and output on strip chart;
                **********************************************************/
                if (waveform_type == 0)
                    wave_in = (sin(curr_wave_x / 5.0) + 1) * 50;
                else
                    wave_in = square_wave(curr_wave_x, 36.0) * 100;
                wave_out = pid_ld_lg_cycle(OUR_LOOP, wave_in,cycle_time);
                plot_array[0] = wave_in;
                plot_array[1] = wave_out;
                PlotStripChart(p, ldlgdemo_strip, plot_array, 2, 0, 0, VAL_DOUBLE);
                curr_wave_x++;
            }

            current_time = Timer();
            if (current_time < start_time)
                current_time += 86400;      /* midnight rollover */
            if (current_time - start_time > cycle_time)   {
                start_time = Timer ();
                update_output = TRUE;
            } else
                update_output = FALSE;
        }
    }
    else if (event == EVENT_COMMIT)
    {
        QuitUserInterface(0);
    }
    return (0);
}
