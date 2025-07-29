#include <utility.h>
/*****************************************************************************
    This sample program demonstrates the use of the PID Control Instrument
    Library using the National Instruments MIO-16 board to drive and sense
    a simple RC network.
    A graphical display of the process voltage and manipulated voltage is
    provided.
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
#include <dataacq.h>
#include <userint.h>
#include "piddaq.h"                 /* The .UIR include file */

#define FALSE               0
#define TRUE                1
#define OUR_LOOP            0       /* can be 0..4 */
#define REV_ACTING          1
#define KD                  10.0    /* Default value of Kd */
#define BOARD               2
#define INPUT_RANGE         10      /* Previously 20 */
#define OUTPUT_RANGE        10.0

static int panelHandle;                              /* panel id */

static double read_pv(void);     /* function to read process variable */
static void set_mv(double);      /* function to set manipulated variable */


/*===================================================================
    The following functions and global variables are used by the DAQ
    process:
====================================================================*/

int InitDAQ (void);
short board_code;

int i, panel, user_mode, useDAQBoard = 1;
double pband, treset, trate, setpt, manset;        /* PID parameters */
double process_variable, manipulated_variable;     /* PV, MV */
double plot_array[3];                              /* strip chart array */

/*==================================================================*/

void main (void)
{

    for (i=0; i<3; i++) plot_array[i] = 0;       /* initialize chart arrays */

    panelHandle = LoadPanel (0, "piddaq.uir", PIDDEMO);
    DisplayPanel (panelHandle);

    /****************************************************************
    Prior to using a PID loop, you must configure it.
    In this case, we will call pid_config to initialize PID loop zero
    from the default values of the controls in the panel.
    *****************************************************************/
    GetCtrlVal (panelHandle, PIDDEMO_MODE_SWITCH, &user_mode);
    GetCtrlVal (panelHandle, PIDDEMO_PROP_BAND_NUMERIC, &pband);
    GetCtrlVal (panelHandle, PIDDEMO_RESET_TIME_NUMERIC, &treset);
    GetCtrlVal (panelHandle, PIDDEMO_RATE_TIME_NUMERIC, &trate);
    GetCtrlVal (panelHandle, PIDDEMO_SETPOINT, &setpt);
    GetCtrlVal (panelHandle, PIDDEMO_MANUAL_OUTPUT, &manset);
    pid_config(OUR_LOOP,user_mode,pband,treset,trate,REV_ACTING,setpt,KD,manset);

    if (InitDAQ()==0) {
        SetCtrlAttribute (panelHandle, PIDDEMO_TIMER, ATTR_ENABLED, 1);
        RunUserInterface();
    }    

}

/*************************************************************
The PID algorithm must be called repeatedly in a loop.
The GUI main event loop serves nicely for this purpose.
In addition to calling the PID algorithm, we also check for
and act upon user inputs to the panel's controls.
**************************************************************/

int CVICALLBACK TimerCallback (int panel, int control, int event,
        void *callbackData, int eventData1, int eventData2)
{
    switch (event) {
        case EVENT_TIMER_TICK:
            /*******************************************************************
            Read the process variable, call pid_cycle, and set the
            manipulated variable. In this example, read_pv returns the value for
            the process variable (process_variable); similarly, set_mv sets the
            manipulated variable (manipulated_variable).
            ********************************************************************/
            process_variable = read_pv();
            manipulated_variable = pid_cycle(OUR_LOOP, process_variable,-1);
            set_mv(manipulated_variable);
            
            /****************************************************************
            Plot setpoint, process_variable, and output (valve pos) on
            strip chart;  update valve position, process_variable indicators
            *****************************************************************/
            plot_array[0] = manipulated_variable;
            plot_array[1] = process_variable;
            plot_array[2] = setpt;
            PlotStripChart(panelHandle, PIDDEMO_GRAPH, plot_array, 3, 0, 0, VAL_DOUBLE);
            SetCtrlVal(panelHandle, PIDDEMO_MAN_VAR, manipulated_variable);
            SetCtrlVal(panelHandle, PIDDEMO_PROC_VAR, process_variable);
            
            break;
    }
    return 0;
}

/*====================================================================
    The two routines below read the PV and set the MV.
        PV = process variable; the thing you are controlling.
        MV = manipulated variable; the thing you change to control PV.

    REMEMBER - the PID Control instrument driver expects PV and MV
        in % of full scale; you should convert from electrical or
        engineering units to %fs in read_pv and set_mv, in a real
        application.
=====================================================================*/
static double read_pv (void)
{
    double voltage;
    int gain;
    
    if (useDAQBoard) {
        /* Read the process voltage: */
        gain = 1;
        AI_VRead (BOARD, 1, gain, &voltage);

        /* convert from voltage to %fs. */
    }    
    else {
        voltage = 0;
    }
    return ((voltage + INPUT_RANGE/2) / INPUT_RANGE * 100);
}

static void set_mv (double mv_val)
{
    double voltage;

    if (useDAQBoard) {
        /* Convert from %fs to voltage. */
        voltage = ((mv_val - 50.0) / 50.0 * OUTPUT_RANGE);
        if (voltage > OUTPUT_RANGE/2048) voltage = OUTPUT_RANGE/2048;
        if (voltage < -10.0) voltage = -10.0;

        /* Set the process voltage. */
        AO_VWrite (BOARD, 0, voltage);
    }
    else {
    }
}

/*======================================================================
    The routine below initializes the DAQ board. It assumes bipolar I/O.
    INPUT_RANGE and OUTPUT_RANGE are specified constants.
=======================================================================*/
int InitDAQ (void)
{
    int status;
    int prevBreakState;

    prevBreakState = GetBreakOnLibraryErrors();
    DisableBreakOnLibraryErrors();
    status = Init_DA_Brds (BOARD, &board_code);
    if (prevBreakState)
    	EnableBreakOnLibraryErrors();
    if (status != 0)  {
        MessagePopup ("", "Error initializing DAQ board!");
    }
    else {
        status = AI_Configure (BOARD, -1, 0, INPUT_RANGE, 0, 0);
        status = AO_Configure (BOARD, 0, 0, 0, OUTPUT_RANGE, 0);
    }    
    
    return status;
}

/*======================================================================
    UIR Callbacks
=======================================================================*/
int CVICALLBACK SetPointSlideCallback (int panel, int control, int event,
        void *callbackData, int eventData1, int eventData2)
{
    switch (event) {
        case EVENT_COMMIT:
            GetCtrlVal(panelHandle, PIDDEMO_SETPOINT, &setpt);
            pid_setpoint(OUR_LOOP, setpt);

            break;
    }
    return 0;
}

int CVICALLBACK TuningParameterCallback (int panel, int control, int event,
        void *callbackData, int eventData1, int eventData2)
{
    switch (event) {
        case EVENT_COMMIT:
            GetCtrlVal (panelHandle, PIDDEMO_PROP_BAND_NUMERIC, &pband);
            GetCtrlVal (panelHandle, PIDDEMO_RESET_TIME_NUMERIC, &treset);
            GetCtrlVal (panelHandle, PIDDEMO_RATE_TIME_NUMERIC, &trate);
            pid_tune(OUR_LOOP, pband, treset, trate);

            break;
    }
    return 0;
}

int CVICALLBACK ManualOutputCallback (int panel, int control, int event,
        void *callbackData, int eventData1, int eventData2)
{
    switch (event) {
        case EVENT_COMMIT:
            GetCtrlVal(panelHandle, PIDDEMO_MANUAL_OUTPUT, &manset);
            pid_manualset(OUR_LOOP, manset);

            break;
    }
    return 0;
}

int CVICALLBACK ModeSwitchCallback (int panel, int control, int event,
        void *callbackData, int eventData1, int eventData2)
{
    switch (event) {
        case EVENT_COMMIT:
            GetCtrlVal (panelHandle, PIDDEMO_MODE_SWITCH, &user_mode);
            if (user_mode == 0) {
                SetInputMode (panelHandle, PIDDEMO_MANUAL_OUTPUT, 1);
                SetCtrlVal (panelHandle, PIDDEMO_MANUAL_OUTPUT, 0.0);
                pid_manualset(OUR_LOOP, 0.0);
            }
            else
                SetInputMode (panelHandle, PIDDEMO_MANUAL_OUTPUT, 0);
            pid_mode(OUR_LOOP, user_mode);
            
            break;
    }
    return 0;
}

int CVICALLBACK QuitCallback (int panel, int control, int event,
        void *callbackData, int eventData1, int eventData2)
{
    switch (event) {
        case EVENT_COMMIT:
            QuitUserInterface(0);
            break;
    }
    return 0;
}
