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
#include "rampdemo.h"                /* The .UIR include file */

/*==============================================================
    The following constants, static variables and functions are
    accessible throughout the program.
===============================================================*/
#define FALSE               0
#define TRUE                1
#define OUR_LOOP            0       /* can be 0..4 */


static int p;                       /* main panel handle */

static double setpoint, rate, initial_output;
static double cycle_time;
static double plot_array[3];                        /* strip chart array */
static double start_time, current_time;             /* general purpose variables */
static double wave_in, wave_out;
static int i, count;
static int update_output, running = 0;
static int panel, ctrl;

int CVICALLBACK MainCallback (int panelOrMenuBarHandle, int controlOrMenuItemID,
                  int event, void *callbackData, int eventData1,
                  int eventData2);

void main (void)
{

    plot_array[0] = 0;       /* initialize chart arrays */
    p = LoadPanel (0, "rampdemo.uir", rampdemo);
    DisplayPanel (p);
    GetCtrlVal(p, rampdemo_setpoint, &setpoint);
    GetCtrlVal(p, rampdemo_rate, &rate);
    GetCtrlVal(p, rampdemo_init_output, &initial_output);
    GetCtrlVal(p, rampdemo_cycle_time, &cycle_time);

    start_time = Timer ();
    update_output = TRUE;

    /***************************************************************
    The Lead-Lag algorithm must be called repeatedly in a loop.
    The GUI main event loop serves nicely for this purpose.
    In addition to calling the Lead-Lag algorithm, we also check
    for and act upon user inputs to the panel's controls.
    ****************************************************************/
    ctrl = -1;
    i = 0;

    InstallMainCallback (MainCallback, 0, 1);
    RunUserInterface();


}

int CVICALLBACK MainCallback (int panelHandle, int ctrl,
                  int event, void *callbackData, int eventData1,
                  int eventData2)
{

    if (ctrl != rampdemo_quit)
    {
        /* Check for and handle control events */
        if (event == EVENT_COMMIT)
        {
            switch (ctrl)
            {
                /* tuning parameter change */
                case rampdemo_setpoint:
                case rampdemo_rate:
                case rampdemo_init_output:
                    GetCtrlVal(p, rampdemo_setpoint, &setpoint);
                    GetCtrlVal(p, rampdemo_rate, &rate);
                    GetCtrlVal(p, rampdemo_init_output, &initial_output);
                    break;
                case rampdemo_cycle_time:
                    GetCtrlVal(p, rampdemo_cycle_time, &cycle_time);
                    SetActiveCtrl (p, ctrl);
                    break;
                case rampdemo_start_pause:
                    running = !running;
                    if (running == 1) {
                        plot_array[0] = pid_ramp(OUR_LOOP, 1, setpoint, rate, cycle_time, 1, initial_output);
                        plot_array[1] = setpoint;
                        plot_array[2] = initial_output;
                        PlotStripChart(p, rampdemo_strip, plot_array, 3, 0, 0, VAL_DOUBLE);
                    }
                    break;
                /* none of the above */
                default:
                    break;
            }
        }
        if (running) {
            if (update_output)  {
                /*********************************************************
                        Plot output on strip chart;
                **********************************************************/
                plot_array[0] = pid_ramp(OUR_LOOP, 1, setpoint, rate, cycle_time, 0, initial_output);
                plot_array[1] = setpoint;
                plot_array[2] = initial_output;
                PlotStripChart(p, rampdemo_strip, plot_array, 3, 0, 0, VAL_DOUBLE);
                if (plot_array[0] == setpoint) {
                    running = 0;
                    SetCtrlVal(p, rampdemo_start_pause, 0);
                }
            }

            current_time = Timer();
            if (current_time < start_time)
                current_time += 86400;      /* midnight rollover */
            if (current_time - start_time > cycle_time)   {
                start_time = Timer ();
                update_output = TRUE;
            }
            else
                update_output = FALSE;
        }
    }
    else if (event == EVENT_COMMIT)
    {
        QuitUserInterface(0);
    }
    return (0);

}
