/*****************************************************************************
    This sample program demonstrates the use of the PID Control Instrument
    Library using a simple plant simulation and a graphical display of plant
    and control loop parameters.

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
#include "piddemo.h"                /* The .UIR include file */

/*==============================================================
    The following constants, static variables and functions are
    accessible throughout the program.
===============================================================*/
#define FALSE               0
#define TRUE                1
#define OUR_LOOP            0       /* can be 0..4 */
#define REV_ACTING          1
#define KD                  10.0    /* Default value of Kd */

static int p;                       /* main panel handle */

double read_pv (void);     /* stub function to read the process variable */
void set_mv (double);      /* stub function to set the manipulated variable */

/*===============================================================
The following functions, constants and static variables are used
only by the simulated "plant".  They are not needed in a "real"
PID control application.
================================================================*/
#define VP_SR_SIZE 10          /* max lag (deadtime) */
static double vp_now;          /* current valve position */
static double level_now;       /* current level */
static double vp[VP_SR_SIZE];  /* valve pos "shift register" for deadtime */
static double last_lag;        /* last time lag computation was performed */

static double pband, treset, trate, setpt, manset;  /* PID parameters */
static int user_mode, deadtime;
static double gain, load, noise, lag, deadband;     /* plant parameters */
static double level, valve_pos;                     /* PV, MV */
static double plot_array[3];                        /* strip chart array */
static double start_time, current_time;             /* general purpose variables */
static int i, panel, ctrl, update_output;



void InitPlant (void);
void UpdatePlant (double, double, int, double, double);

int CVICALLBACK MainCallback (int panelOrMenuBarHandle, int controlOrMenuItemID,
                  int event, void *callbackData, int eventData1,
                  int eventData2);

/*==========================================================*/

void main (void)
{

    for (i=0; i<3; i++) plot_array[i] = 0;       /* initialize chart arrays */
    p = LoadPanel (0, "piddemo.uir", piddemo);
    DisplayPanel (p);

    /* Initialize the simulated "plant" */
    InitPlant();

    /*******************************************************************
    Prior to using a PID loop, you must configure it.
    In this case, we will call pid_config to initialize PID loop zero
    from the default values of the controls on the panel.
    ********************************************************************/
    GetCtrlVal(p, piddemo_mode, &user_mode);
    GetCtrlVal(p, piddemo_prop_band, &pband);
    GetCtrlVal(p, piddemo_reset_time, &treset);
    GetCtrlVal(p, piddemo_rate_time, &trate);
    GetCtrlVal(p, piddemo_setpt, &setpt);
    GetCtrlVal(p, piddemo_manual_out, &manset);
    pid_config(OUR_LOOP,user_mode,pband,treset,trate,REV_ACTING,setpt,KD,manset);
    start_time = Timer ();
    update_output = TRUE;

    ctrl = -1;

    InstallMainCallback (MainCallback, 0, 1);
    RunUserInterface();

}

/***************************************************************
The PID algorithm must be called repeatedly in a loop.
The GUI main event loop serves nicely for this purpose.
In addition to calling the PID algorithm, we also check for
and act upon user inputs to the panel's controls.
****************************************************************/


int CVICALLBACK MainCallback (int panelHandle, int ctrl,
                  int event, void *callbackData, int eventData1,
                  int eventData2)
{

    if (ctrl != piddemo_quit)
    {
        /* Check for and handle control events */
        switch (ctrl)
        {
            /* setpoint change */
            case piddemo_setpt:
                GetCtrlVal(p, piddemo_setpt, &setpt);
                pid_setpoint(OUR_LOOP, setpt);
                break;

            /* tuning parameter change */
            case piddemo_prop_band:
            case piddemo_reset_time:
            case piddemo_rate_time:
                GetCtrlVal(p, piddemo_prop_band, &pband);
                GetCtrlVal(p, piddemo_reset_time, &treset);
                GetCtrlVal(p, piddemo_rate_time, &trate);
                pid_tune(OUR_LOOP, pband, treset, trate);
                break;

            /* mode change -- manual=>auto or auto=>manual */
            case piddemo_mode:
                GetCtrlVal(p, piddemo_mode, &user_mode);
                if (user_mode == 0)  {
                    SetInputMode (p, piddemo_manual_out, 1);
                    SetCtrlVal (p, piddemo_manual_out, 0.0);
                    pid_manualset(OUR_LOOP, 0.0);
                }
                else
                    SetInputMode (p, piddemo_manual_out, 0);
                pid_mode(OUR_LOOP, user_mode);
                break;

            /* manual setting change */
            case piddemo_manual_out:
                GetCtrlVal(p, piddemo_manual_out, &manset);
                pid_manualset(OUR_LOOP, manset);
                break;

            /* none of the above */
            default:
                break;
        }
        /**************************************************************
        Get plant parameters and update the plant.
        This step is for the simulation only; an actual loop would,
        of course, have a physical process that takes the place of the
        simulated plant.
        ***************************************************************/
        GetCtrlVal(p, piddemo_proc_gain, &gain);
        GetCtrlVal(p, piddemo_proc_load, &load);
        GetCtrlVal(p, piddemo_proc_deadtime, &deadtime);
        GetCtrlVal(p, piddemo_proc_noise, &noise);
        GetCtrlVal(p, piddemo_proc_lag, &lag);
        GetCtrlVal(p, piddemo_proc_deadband, &deadband);
        UpdatePlant(gain,load,deadtime,noise,lag);

        /*****************************************************************
        Read the process variable, call pid_cycle, and set the
        manipulated variable. In this simulation, read_pv simply
        returns the simulation's value for the process variable;
        similarly, set_mv simply sets the simulation's manipulated value
        variable.  In a real PID control situation, these two routines
        would make appropriate hardware driver calls to get the PV and
        set the MV.
        ******************************************************************/
        level = read_pv();
        valve_pos = pid_cycle(OUR_LOOP, level,-1);
        set_mv(valve_pos);

        /**************************************************************
        Plot setpoint, level, and output (valve pos) on strip chart;
        update valve position, level indicators
        ***************************************************************/
        if (update_output)  {
            plot_array[0] = valve_pos;
            plot_array[1] = level;
            plot_array[2] = setpt;
            PlotStripChart(p, piddemo_PV_MV, plot_array, 3, 0, 0, VAL_DOUBLE);
            SetCtrlVal(p, piddemo_valve_pos, valve_pos);
            SetCtrlVal(p, piddemo_level, level);

            /* Update setpoint, level, and output (valve pos) on tank; */
            SetCtrlVal(p,piddemo_tank,level);
        }

        /*****************************************************************
        Delay output for 1 second.  This is important for the simulation,
        but you may or may not need to delay the loop in a real control
        case.
        ******************************************************************/
        current_time = Timer();
        if (current_time < start_time)
            current_time += 86400;      /* midnight rollover */
        if (current_time - start_time > 1.0)   {
            start_time = Timer ();
            update_output = TRUE;
        }
        else
            update_output = FALSE;
    }
    else if (event == EVENT_COMMIT)
    {
        QuitUserInterface(0);
    }
    return (0);
}

/*====================================================================
    The two routines below read the PV and set the MV.
        PV = process variable; the thing you are controlling.
        MV = manipulated variable; the thing you change to control PV.

    For the simulation, they essentially return the values
    of PV and MV in the simulated plant's global state.
    For a real control application, they would be reimplemented to
    read or set some hardware device via its driver calls.

    REMEMBER - the PID Control instrument driver expects PV and MV
        in % of full scale; you should convert from electrical or
        engineering units to %fs in read_pv and set_mv, in a real
        application.
=====================================================================*/

double read_pv (void)
{
    /**********************************************
    convert from eng. or elect. units to %fs;
    in the simulation, the conversion is 1 to 1.
    ***********************************************/
    return level_now;
}

void set_mv (mv_val)
double mv_val;
{
    /***********************************************************
    Convert from %fs to eng or electrical units.
    In the simulation, the valve position units are 0-100%,
    so no conversion is necessary.
    However, we only want to change vp_now if the new value is
    different from the current value by more than the global
    variable "deadband".
    ************************************************************/
    if (fabs(mv_val-vp_now) >= deadband)
        vp_now = mv_val;
}

/*========================================================================
    The routines below implement the "plant", which is just a simple
    process simulation that has a gain, deadtime, process time constant,
    etc.

    InitPlant sets the plant's global variables to their initial values.
    UpdatePlant performs a plant I/O "cycle".
=========================================================================*/

void InitPlant (void)
{
    int i;

    for (i=0; i<VP_SR_SIZE; i++)
        vp[i] = 0;
    vp_now = 0;
    level_now = 0;
    last_lag = Timer();
}


void UpdatePlant (gain,load,deadtime,noise,lag)
double gain;
double load;
int deadtime;
double noise;
double lag;
{
    int i;
    double up;      /* level before lag compensation */
    double t, dt;   /* for computing lag time effect */

    /* shift the valve-pos array and put the newest value at the front */
    for (i=VP_SR_SIZE-1; i>=1; i--)
        vp[i] = vp[i-1];
    vp[0] = vp_now;

    /*************************************************************
    get valve position delayed by deadtime; multiply by process
    gain to convert from %open to PSI; subtract process load and
    add in a random amount of noise
    **************************************************************/
    if (deadtime < 0)
        deadtime = 0;
    else if (deadtime >= VP_SR_SIZE)
        deadtime = VP_SR_SIZE - 1;
    up = vp[deadtime]*gain - load + (rand()/32768-0.5)*noise;

    /**************************************************
    Simulate a process time constant by imposing a
    (pseudo) exponential lag on the change in level
    ***************************************************/
    t = Timer();
    dt= t - last_lag;
    last_lag = t;
    if (dt<0)
        dt = dt + 86400;    /* in case we crossed midnite */
    dt = dt/60.0;           /* convert to minutes */
    level_now = up + (up - level_now)*(-lag)/(dt+lag);

    /* limit level to between 0 and 100 */
    if (level_now < 0)
        level_now = 0;
    else if (level_now > 100)
        level_now = 100;
}
