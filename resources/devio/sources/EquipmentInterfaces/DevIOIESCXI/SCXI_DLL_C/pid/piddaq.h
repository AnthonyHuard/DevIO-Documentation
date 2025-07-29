/**************************************************************************/
/* LabWindows/CVI User Interface Resource (UIR) Include File              */
/* Copyright (c) National Instruments 1996. All Rights Reserved.          */
/*                                                                        */
/* WARNING: Do not add to, delete from, or otherwise modify the contents  */
/*          of this include file.                                         */
/**************************************************************************/
/* define CVICALLBACK so example programs work under CVI 3.1*/
#if !defined(_NI_mswin32_) && !defined(_WIN32)
    #if (!defined(_CVI_)) || (defined(_CVI_) && ((_CVI_==1) || (_CVI_==301) || (_CVI_==310)))
        #ifndef CVICALLBACK
            #define CVICALLBACK
        #endif
    #endif    
#endif

     /* Panels and Controls: */

#define  PIDDEMO                         1
#define  PIDDEMO_PROP_BAND_NUMERIC       2       /* callback function: TuningParameterCallback */
#define  PIDDEMO_RESET_TIME_NUMERIC      3       /* callback function: TuningParameterCallback */
#define  PIDDEMO_RATE_TIME_NUMERIC       4       /* callback function: TuningParameterCallback */
#define  PIDDEMO_MANUAL_OUTPUT           5       /* callback function: ManualOutputCallback */
#define  PIDDEMO_MODE_SWITCH             6       /* callback function: ModeSwitchCallback */
#define  PIDDEMO_PROC_VAR                7
#define  PIDDEMO_MAN_VAR                 8
#define  PIDDEMO_SETPOINT                9       /* callback function: SetPointSlideCallback */
#define  PIDDEMO_QUIT                    10      /* callback function: QuitCallback */
#define  PIDDEMO_dummy17                 11
#define  PIDDEMO_dummy18                 12
#define  PIDDEMO_dummy19                 13
#define  PIDDEMO_PICTURE_2               14
#define  PIDDEMO_dummy5                  15
#define  PIDDEMO_dummy6                  16
#define  PIDDEMO_dummy7                  17
#define  PIDDEMO_dummy8                  18
#define  PIDDEMO_dummy11                 19
#define  PIDDEMO_dummy12                 20
#define  PIDDEMO_dummy13                 21
#define  PIDDEMO_dummy14                 22
#define  PIDDEMO_dummy15                 23
#define  PIDDEMO_dummy16                 24
#define  PIDDEMO_dummy20                 25
#define  PIDDEMO_dummy21                 26
#define  PIDDEMO_dummy22                 27
#define  PIDDEMO_dummy23                 28
#define  PIDDEMO_dummy24                 29
#define  PIDDEMO_dummy25                 30
#define  PIDDEMO_dummy3                  31
#define  PIDDEMO_dummy1                  32
#define  PIDDEMO_dummy9                  33
#define  PIDDEMO_dummy10                 34
#define  PIDDEMO_PICTURE                 35
#define  PIDDEMO_dummy4                  36
#define  PIDDEMO_dummy4a                 37
#define  PIDDEMO_dummy2b                 38
#define  PIDDEMO_dummy2                  39
#define  PIDDEMO_DECORATION              40
#define  PIDDEMO_GRAPH                   41
#define  PIDDEMO_TIMER                   42      /* callback function: TimerCallback */


     /* Menu Bars, Menus, and Menu Items: */

          /* (no menu bars in the resource file) */


     /* Callback Prototypes: */ 

int CVICALLBACK ManualOutputCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int CVICALLBACK ModeSwitchCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int CVICALLBACK QuitCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int CVICALLBACK SetPointSlideCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int CVICALLBACK TimerCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int CVICALLBACK TuningParameterCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);

