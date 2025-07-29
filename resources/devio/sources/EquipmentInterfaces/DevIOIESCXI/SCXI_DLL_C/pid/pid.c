#include <ansi_c.h>
#include <utility.h>
/* pid.c                                                            */
/* Instrument library for PID control                               */

#include "pid.h"

/*  ====================== Constants ==========================     */
#define AUTO_MODE   1
#define MANUAL_MODE 0
#define FWD_ACTING  0
#define REV_ACTING  1
#define NLOOPS      5
#define MIN_CYCLE   0.01
#define MAX_PBAND   1000.0

/*  =================== Global variables =========================  */
/*  the following global arrays store the state of each loop.       */
static int pid_ctrlmode[NLOOPS];
static double pid_setpt[NLOOPS];
static double pid_propband[NLOOPS];
static double pid_resettime[NLOOPS];
static double pid_ratetime[NLOOPS];
static int pid_reverseacting[NLOOPS];
static double pid_kD[NLOOPS];
static double pid_manual[NLOOPS];
static double pid_output[NLOOPS];
static double pid_error[NLOOPS];
static double pid_PV[NLOOPS];
static double pid_zeromanual[NLOOPS];
static double pid_bias[NLOOPS];
static double pid_lastcycle[NLOOPS];
static double ld_lg_gain[NLOOPS];
static double ld_lg_lag_time[NLOOPS];
static double ld_lg_lead_time[NLOOPS];
static double ld_lg_lastcycle[NLOOPS];
static double ld_lg_last_output[NLOOPS];
static double ld_lg_last_input[NLOOPS];
static double ld_lg_last_Y[NLOOPS];
static double ramp_last_output[NLOOPS];


/* ======================= Functions ============================= */

/*  config */
/*  set initial values of the controller's state */

void PID_FUNC pid_config (
int loop,
int ctrlmode,
double pband,
double treset,
double trate,
int rev,
double setpt,
double kD,
double manset)
{

    if (loop < 0 || loop >= NLOOPS)
        return;
    if (ctrlmode == 0)
        pid_ctrlmode[loop] = MANUAL_MODE;
    else
        pid_ctrlmode[loop] = AUTO_MODE;
    pid_setpt[loop] = setpt;
    if (pband <= 0.0)
        pid_propband[loop] = 0.0;
    else  if (pband > MAX_PBAND)
        pid_propband[loop] = MAX_PBAND;
    else
        pid_propband[loop] = pband;
    if (treset <= 0.0)
        pid_resettime[loop] = 0.0;
    else
        pid_resettime[loop] = treset;
    if (trate <= 0.0)
        pid_ratetime[loop] = 0.0;
    else
        pid_ratetime[loop] = trate;
    if (rev != 0)
        pid_reverseacting[loop] = REV_ACTING;
    else
        pid_reverseacting[loop] = FWD_ACTING;
    pid_kD[loop] = kD;
    pid_manual[loop] = manset;
    pid_output[loop] = 0.0;
    pid_error[loop] = 0.0;
    pid_PV[loop] = 0.0;
    pid_zeromanual[loop] =  -manset;
    pid_bias[loop] = 0.0;
    pid_lastcycle[loop] = Timer ();
}


/*  conventional cycle */
/*  Either the conventional, Error Squared, or External Reset Feedback      */
/*  cycle is the heart of the PID loop.  Called repeatedly (from the        */
/*  program's main event loop, for example):                                */
/*   -If in manual mode, returns the manual setting as output; sets the     */
/*    bias so that future transfers to AUTO mode will be "bumpless".        */
/*   -If in auto mode, executes the control algorithm and returns the       */
/*    resulting output setting.                                             */

double PID_FUNC pid_cycle (
int loop,
double PV,
double cycle_time)
{
    double P;
    double I;
    double D;
    double Kd;
    double SP;
    double m;
    double b;
    double y;
    double dt;
    double t;

    if (loop < 0 || loop >= NLOOPS)
        return 0.0;
    if (cycle_time > 0.0) {
        dt = cycle_time / 60.0;
    } else {
        /* Get time interval.  If zero, return current MV. */
        t = Timer ();
        dt = t - pid_lastcycle[loop];
        /*  in case t, lastcycle straddle midnight  */
        if (dt < 0.0)
            dt += 86400.0;
        /*  convert to minutes  */
        dt /= 60.0;
    }
    if (dt == 0.0)
        return pid_output[loop];
    pid_lastcycle[loop] = t;
    P = pid_propband[loop];
    if (pid_reverseacting[loop] == FWD_ACTING)
        P =  -P;
    I = pid_resettime[loop];
    if (I <= 0.0)
        I = 1.0e10;
    Kd = pid_kD[loop];
    D = pid_ratetime[loop];
    y = pid_error[loop];
    b = pid_bias[loop];
    SP = pid_setpt[loop];
    if (pid_ctrlmode[loop] == AUTO_MODE)  {
        /*  compute derivative filter  */
        y += dt * (PV - y) / (dt + D / Kd);
        /*  compute proportional component  */
        m = b + 100.0 / P * (SP - PV - Kd * (PV - y));
        /*  Limit output to between 0 and 100%  */
        if (m > 100.0)
            m = 100.0;
        else  if (m < 0.0)
            m = 0.0;
        /*  compute integral component  */
        b += dt * (m - b) / (dt + I);
    }
    else  {
        /*  manual mode; return manual setting as output, set bias  */
        m = pid_manual[loop] + pid_zeromanual[loop];
        /*  Limit output to between 0 and 100%  */
        if (m > 100.0)
            m = 100.0;
        else  if (m < 0.0)
            m = 0.0;
        y += dt * (PV - y) / (dt + D / Kd);
        b = m - 100.0 / P * (SP - PV - Kd * (PV - y));
        if (b > 100.0)
            b = 100.0;
        else  if (b < 0.0)
            b = 0.0;
    }
    /*  store new controller state  */
    pid_bias[loop] = b;
    pid_output[loop] = m;
    pid_error[loop] = y;
    pid_PV[loop] = PV;
    return m;
}


/*  Error Squared cycle */
/*  Either the conventional, Error Squared, or External Reset Feedback      */
/*  cycle is the heart of the PID loop.  Called repeatedly (from the        */
/*  program's main event loop, for example):                                */
/*   -If in manual mode, returns the manual setting as output; sets the     */
/*    bias so that future transfers to AUTO mode will be "bumpless".        */
/*   -If in auto mode, executes the control algorithm and returns the       */
/*    resulting output setting.                                             */

double PID_FUNC pid_e2_cycle (
int loop,
double PV,
double L,
double cycle_time)
{
    double P;
    double I;
    double D;
    double Kd;
    double SP;
    double m;
    double b;
    double y;
    double dt;
    double t;
    double e;

    if (loop < 0 || loop >= NLOOPS)
        return 0.0;
    if (cycle_time > 0.0) {
        dt = cycle_time / 60.0;
    } else {
        /* Get time interval.  If zero, return current MV. */
        t = Timer ();
        dt = t - pid_lastcycle[loop];
        if (dt < 0.0)
            dt += 86400.0;
        /*  in case t, lastcycle straddle midnight  */
        dt /= 60.0;
        /*  convert to minutes  */
    }
    if (dt == 0.0)
        return pid_output[loop];
    pid_lastcycle[loop] = t;
    P = pid_propband[loop];
    if (pid_reverseacting[loop] == FWD_ACTING)
        P =  -P;
    I = pid_resettime[loop];
    if (I <= 0.0)
        I = 1.0e10;
    Kd = pid_kD[loop];
    D = pid_ratetime[loop];
    y = pid_error[loop];
    b = pid_bias[loop];
    SP = pid_setpt[loop];
    if (pid_ctrlmode[loop] == AUTO_MODE)  {
        /*  compute derivative filter  */
        y += dt * (PV - y) / (dt + D / Kd);
        /*  compute proportional component  */
        e = SP - PV - Kd * (PV - y);
        m = b + 100.0 / P * e * (L + (1.0 - L) * fabs (e) / 100.0);
        /*  Limit output to between 0 and 100%  */
        if (m > 100.0)
            m = 100.0;
        else  if (m < 0.0)
            m = 0.0;
        /*  compute integral component  */
        b += dt * (m - b) / (dt + I);
    }
    else  {
        /*  manual mode; return manual setting as output, set bias  */
        m = pid_manual[loop] + pid_zeromanual[loop];
        /*  Limit output to between 0 and 100%  */
        if (m > 100.0)
            m = 100.0;
        else  if (m < 0.0)
            m = 0.0;
        y += dt * (PV - y) / (dt + D / Kd);
        b = m - 100.0 / P * (SP - PV - Kd * (PV - y));
        if (b > 100.0)
            b = 100.0;
        else  if (b < 0.0)
            b = 0.0;
    }
    /*  store new controller state  */
    pid_bias[loop] = b;
    pid_output[loop] = m;
    pid_error[loop] = y;
    pid_PV[loop] = PV;
    return m;
}


/*  External Reset Feedback cycle */
/*  Either the conventional, Error Squared, or External Reset Feedback      */
/*  cycle is the heart of the PID loop.  Called repeatedly (from the        */
/*  program's main event loop, for example):                                */
/*    -If in manual mode, returns the manual setting as output; sets the    */
/*     bias so that future transfers to AUTO mode will be "bumpless".       */
/*    -If in auto mode, executes the control algorithm and returns the      */
/*     resulting output setting.                                            */

double PID_FUNC pid_ext_cycle (
int loop,
double PV,
double f,
double cycle_time)
{
    double P;
    double I;
    double D;
    double Kd;
    double SP;
    double m;
    double b;
    double y;
    double dt;
    double t;

    if (loop < 0 || loop >= NLOOPS)
        return 0.0;
    if (cycle_time > 0.0) {
        dt = cycle_time / 60.0;
    } else {
        /* Get time interval.  If zero, return current MV. */
        t = Timer ();
        dt = t - pid_lastcycle[loop];
        if (dt < 0.0)
            dt += 86400.0;
        /*  in case t, lastcycle straddle midnight  */
        dt /= 60.0;
        /*  convert to minutes  */
    }
    if (dt == 0.0)
        return pid_output[loop];
    pid_lastcycle[loop] = t;
    P = pid_propband[loop];
    if (pid_reverseacting[loop] == FWD_ACTING)
        P =  -P;
    I = pid_resettime[loop];
    if (I <= 0.0)
        I = 1.0e10;
    Kd = pid_kD[loop];
    D = pid_ratetime[loop];
    y = pid_error[loop];
    b = pid_bias[loop];
    SP = pid_setpt[loop];
    if (pid_ctrlmode[loop] == AUTO_MODE)  {
        /*  compute derivative filter  */
        y += dt * (PV - y) / (dt + D / Kd);
        /*  compute proportional component  */
        m = b + 100.0 / P * (SP - PV - Kd * (PV - y));
        /*  Limit output to between 0 and 100%  */
        if (m > 100.0)
            m = 100.0;
        else  if (m < 0.0)
            m = 0.0;
        /*  compute integral component  */
        b += dt * (f - b) / (dt + I);
    }
    else  {
        /*  manual mode; return manual setting as output, set bias  */
        m = pid_manual[loop] + pid_zeromanual[loop];
        /*  Limit output to between 0 and 100%  */
        if (m > 100.0)
            m = 100.0;
        else  if (m < 0.0)
            m = 0.0;
        y += dt * (PV - y) / (dt + D / Kd);
        b = m - 100.0 / P * (SP - PV - Kd * (PV - y));
        if (b > 100.0)
            b = 100.0;
        else  if (b < 0.0)
            b = 0.0;
    }
    /*  store new controller state  */
    pid_bias[loop] = b;
    pid_output[loop] = m;
    pid_error[loop] = y;
    pid_PV[loop] = PV;
    return m;
}


/*  manualset */
/*  set the controller's manual setting to a new value */

void PID_FUNC pid_manualset (
int loop,
double manset)
{

    if (loop < 0 || loop >= NLOOPS)
        return;
    pid_manual[loop] = manset;
}


/*  mode */
/*  Set the controller's mode to the specified value. */
/*  If the mode has changed from AUTO to MANUAL, handle the shift to */
/*  manual mode in a "bumpless" manner */

void PID_FUNC pid_mode (
int loop,
int ctrlmode)
{
    int oldmode;

    if (loop < 0 || loop >= NLOOPS)
        return;
    oldmode = pid_ctrlmode[loop];
    if (ctrlmode == 0)  {
        ctrlmode = MANUAL_MODE;
        if (oldmode != MANUAL_MODE)
            pid_zeromanual[loop] =  -pid_manual[loop] + pid_output[loop];
    }
    else
        ctrlmode = AUTO_MODE;
    pid_ctrlmode[loop] = ctrlmode;
}


/*  setpoint */
/*  set the controller's setpoint to a new value */

void PID_FUNC pid_setpoint (
int loop,
double setpt)
{

    if (loop < 0 || loop >= NLOOPS)
        return;
    pid_setpt[loop] = setpt;
}


/* tune */
/* set the controller's tuning parameters */
/* (e.g. gain, reset, rate, cycle time) */

void PID_FUNC pid_tune (
int loop,
double pband,
double treset,
double trate)
{

    if (loop < 0 || loop >= NLOOPS)
        return;
    if (pband <= 0.0)
        pid_propband[loop] = 0.0;
    else  if (pband > MAX_PBAND)
        pid_propband[loop] = MAX_PBAND;
    else
        pid_propband[loop] = pband;
    if (treset <= 0.0)
        pid_resettime[loop] = 0.0;
    else
        pid_resettime[loop] = treset;
    if (trate <= 0.0)
        pid_ratetime[loop] = 0.0;
    else
        pid_ratetime[loop] = trate;
}

/* tune */
/* set the Lead-Lag tuning parameters */
/* (e.g. gain, lag_time, lead_time) */
void PID_FUNC pid_ld_lg_tune (
int loop,
double gain,
double lag_time,
double lead_time)
{
    if (loop < 0 || loop >= NLOOPS)
        return;
    ld_lg_gain[loop] = gain;
    ld_lg_lag_time[loop] = lag_time  < 0.0 ? 0.0 : lag_time;
    ld_lg_lead_time[loop] = lead_time  < 0.0 ? 0.0 : lead_time;
}

/* lead-lag cycle */
/* Calculates the dynamic compensator in feedforward control schemes       */
/* Called repeatedly (from the program's main event loop, for example      */
double PID_FUNC pid_ld_lg_cycle (
int loop,
double input,
double cycle_time)
{
    double dt;
    double Kc;
    double Lg;
    double Ld;
    double x;
    double y;
    double x1;
    double A,Z,Y;
    double t;

    if (loop < 0 || loop >= NLOOPS)
        return 0.0;
    if (cycle_time > 0.0) {
        dt = cycle_time / 60.0;
    } else {
        /* Get time interval.  If zero, return current Output. */
        t = Timer ();
        dt = t - ld_lg_lastcycle[loop];
        /*  in case t, lastcycle straddle midnight  */
        if (dt < 0.0)
            dt += 86400.0;
        /*  convert to minutes  */
        dt /= 60.0;
    }
    if (dt == 0.0)
        return ld_lg_last_output[loop];
    Kc = ld_lg_gain[loop];
    Ld = ld_lg_lead_time[loop];
    Lg = ld_lg_lag_time[loop];
    x1 = ld_lg_last_input[loop];
    x = input;
    y = ld_lg_last_Y[loop];
    Y = (Kc*dt*x+Kc*(x-x1)*Ld+y*Lg)/(dt+Lg);
    A = Y > 200 ? 200 : Y;
    Z = A < -100 ? -100 : A;

    ld_lg_lastcycle[loop] = t;
    ld_lg_last_input[loop] = x;
    ld_lg_last_output[loop] = Z;
    ld_lg_last_Y[loop] = Y;
    return Z;
}
double PID_FUNC pid_ramp(
int loop,
int run,
double setpoint,
double rate,
double cycle_time,
int initialize,
double initial_output)
{
    double delta_per_cycle;
    double last_output, output;

    if (loop < 0 || loop >= NLOOPS)
        return 0.0;
    if (initialize) {
        ramp_last_output[loop] = initial_output;
        return initial_output;
    }
    last_output = ramp_last_output[loop];
    if (!run)
        return last_output;
    delta_per_cycle = rate * cycle_time * 0.01666667;
    if (delta_per_cycle > 0 && last_output < setpoint) {
        /* Ramp Up */
        output = last_output + delta_per_cycle;
        if (setpoint < output)
            output = setpoint;
    } else if (delta_per_cycle <= 0 && last_output > setpoint){
        /* Ramp Down */
        output = last_output + delta_per_cycle;
        if (output <= setpoint)
            output = setpoint;
    } else {
        /* Ramp What? rate inconsitent with last_output and setpoint */
        output = last_output;
    }
    ramp_last_output[loop] = output;
    return output;
}

