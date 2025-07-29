

enum e_PulseType {
	PulseType_NONE = 0,
    PulseType_UP,
    PulseType_DOWN,
    PulseType_UP_DOWN
};

enum e_CycleType {
    STATE_WITHOUT_ACK = 1,
    STATE_WITH_ACK_WITHOUT_END,
    STATE_WITH_ACK_WITH_END,
    PULSE_WITHOUT_END,
    PULSE_WITH_END
};

enum e_ComparisonOperator {
    EQUAL_TO = 1,
    NOT_EQUAL_TO,
    GREATER_THAN,
    GREATER_THAN_OR_EQUAL_TO,
    LESS_THAN,
    LESS_THAN_OR_EQUAL_TO
};

#pragma pack(1)

typedef struct DevioAlarmInstance
{
    USHORT num;
    USHORT state;
    _DEVIO_TIME activationTime;
    _DEVIO_TIME lastStateChangeTime;
    DOUBLE sourceValue;
    _DEVIO_TIME sourceTime;
} DEVIO_ALARM_INSTANCE, *PDEVIO_ALARM_INSTANCE;

typedef struct DevioAlarm
{
    USHORT number; // Id
    CHAR name[DEVIO_LEN_OBJECT_NAME + 1];
    CHAR description[DEVIO_LEN_OBJECT_DESCRIPTION + 1];
    CHAR equipment[DEVIO_LEN_OBJECT_NAME + 1];
    ULONG sourceHandle;
    ULONG maskHandle;
    USHORT cycleType;
    USHORT pulseType; // Enum
    ULONG activationDelay;
    ULONG deactivationDelay;
    CHAR activeStateText[MAX_PATH + 1];
    CHAR inactiveStateText[MAX_PATH + 1];
    DOUBLE threshold1;
    USHORT operator1;
    DOUBLE threshold2;
    USHORT operator2;
    USHORT linkOperator;
    BOOL value;
    USHORT numberOfInstances;
    PDEVIO_ALARM_INSTANCE instances;
} DEVIO_ALARM, *PDEVIO_ALARM;

#pragma pack()

extern DEVIO_API USHORT DevIOGetAlarmsList( PUSHORT pusNbAlarms, PDEVIO_ALARM *ppsList );
extern DEVIO_API USHORT DevIOFreeAlarmsList( USHORT usNbAlarms, PDEVIO_ALARM psList );
extern DEVIO_API USHORT DevIOSetAlarm( USHORT usNumAlarm, DEVIO_ALARM_INSTANCE alarmInstance );
extern DEVIO_API USHORT DevIODeleteAlarmInstance( USHORT usNumAlarm, USHORT usNumInstance );
