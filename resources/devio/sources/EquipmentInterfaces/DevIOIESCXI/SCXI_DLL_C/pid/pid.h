/* = PID Control Include File ============================================= */
#ifndef PID_FUNC
    #ifdef _NI_mswin16_
        #define PID_FUNC
    #else
        #define PID_FUNC __stdcall
    #endif
#endif

/* = GLOBAL FUNCTION DECLARATIONS ========================================== */
extern void   PID_FUNC pid_config (int loop, int mode, double propBand, double resetTime,
                  double rateTime, int reverseActing, double setpoint,
                  double derivGainLimKd, double manualSet);
extern void   PID_FUNC pid_setpoint (int loop, double setpoint);
extern void   PID_FUNC pid_tune (int loop, double propBand, double resetTime,double rateTime);
extern void   PID_FUNC pid_mode (int loop, int mode);
extern void   PID_FUNC pid_manualset (int loop, double manualSet);
extern double PID_FUNC pid_cycle(int loop, double processVariable,double cycleTime);
extern double PID_FUNC pid_e2_cycle (int loop, double processVariable, double linearity,
                  double cycleTime);
extern double PID_FUNC pid_ext_cycle (int loop, double processVariable,
                   double resetFeedback, double cycleTime);
extern void   PID_FUNC pid_ld_lg_tune (int loop, double gain, double lagTime,double leadTime);
extern double PID_FUNC pid_ld_lg_cycle (int loop, double input, double cycleTime);
extern double PID_FUNC pid_ramp(int loop, int run, double setpoint, double rate,
                  double cycle_time, int initialize, double initial_output);
