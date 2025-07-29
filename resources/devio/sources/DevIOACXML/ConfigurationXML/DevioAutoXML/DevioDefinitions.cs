using System;
using System.Runtime.InteropServices;

namespace DevioAutoXML
{

    enum CConst
    {
        MAX_PATH = 260,
    }

    enum DevioConst
    {
        LEN_OBJECT_NAME = 60,
        LEN_OBJECT_DESCRIPTION = 254,
        LEN_ARGUMENTS = 255,
        LEN_ADDRESS = 250,
        LEN_ADDRESS_EQUIPMENT = 100,
        LEN_PARAMETERS = 128,
        LEN_OBJECT_PARAMETERS = 200,
        LEN_CALL_ADDRESS = 60,
        LEN_USER = 64,
        LEN_PASSWORD = 128,

        MAX_CALL_INCOMING = 8,
        MAX_CALL_OUTGOING = 16,

        MAX_PATH = 260,


        DEVIO_UNSIGNIFIANT = 65535

    }

    enum e_DEVIO_Links
    {
        DEVIO_LNK_DIRECT,
        DEVIO_LNK_ETHERNET,
        DEVIO_LNK_ISDN,
        DEVIO_LNK_RTC,
        DEVIO_LNK_LS,
        DEVIO_LNK_NO_INTERFACE,
        DEVIO_MAX_LNK
    }

    enum e_DEVIO_IOCTRL
    {
        DEVIO_START,			// 0
        DEVIO_STOP,				// 1
        DEVIO_LOAD,				// 2
        DEVIO_UNLOAD,			// 3	
        DEVIO_STATUS,			// 4
        DEVIO_DEL,				// 5
        DEVIO_DIR,				// 6
        DEVIO_CHGDIR,			// 7
        DEVIO_CNX,				// 8
        DEVIO_DISCNX,			// 9	
        DEVIO_INITIALISATION,	// 10
        DEVIO_RUN,				// 11
        DEVIO_ABORT,			// 12
        DEVIO_CNX_UNSOLLICITED,	// 13
        DEVIO_DCNX_UNSOLLICITED,									// 14
        DEVIO_READ_ALL_HISTORICALS_DATA,							// 15
        DEVIO_READ_ALL_REALTIME_DATA,								// 16
        DEVIO_READ_ALL_REALTIME_AND_HISTORICAL_DATA,				// 17
        DEVIO_READ_ALL_HISTORICALS_INCOMING_CALL_DATA,				// 18
        DEVIO_READ_ALL_REALTIME_AND_HISTORICAL_INCOMING_CALL_DATA,	// 19

        DEVIO_READ_ALL_ALARMS_HISTORICALS,							// 20
        DEVIO_READ_ALL_REALTIME_AND_HISTORICAL_ALARMS,				// 21

        DEVIO_READ_ALL_NOT_ALARMS_HISTORICALS,						// 22
        DEVIO_READ_ALL_REALTIME_AND_NOT_HISTORICAL_ALARMS,			// 23

        DEVIO_CONNECT_READ_ALL_REALTIME_AND_HISTORICAL_DATA,		// 24

        DEVIO_MAX_IO_CONTROL
    }

    enum e_DEVIO_Status
    {
        DEVIO_OK,							// 0
        DEVIO_NO_OK,						// 1

        DEVIO_BUSY,							// 2
        DEVIO_WAIT_INIT,					// 3
        DEVIO_ERROR_LOAD,					// 4 

        DEVIO_NOT_SUPPORTED,				// 5

        DEVIO_SYSTEM_ERROR,					// 6
        DEVIO_ILLEGAL,						// 7
        DEVIO_TOO_SMALL,					// 8

        DEVIO_NO_DATA,						// 9
        DEVIO_NOT_FOUND,					// 10
        DEVIO_BAD_PARAMETERS,				// 11	
        DEVIO_BAD_OBJECT,					// 12
        DEVIO_BAD_CONFIG,					// 13

        DEVIO_DISCONNECTION,				// 14	
        DEVIO_CONNECTION,					// 15
        DEVIO_MAX_ECHANGES,					// 16
        DEVIO_TIMEOUT_SESSION,				// 17	
        DEVIO_TIMEOUT_ACTIVITY,				// 18
        DEVIO_TIMEOUT_RESPONSE,				// 19
        DEVIO_TIMEOUT_BYTE,					// 20
        DEVIO_CHECKSUM_ERROR,				// 21

        DEVIO_NO_BD_REFRESH,				// 22
        DEVIO_INHIBITION,					// 23
        DEVIO_INHIBITION_ON,				// 24
        DEVIO_INHIBITION_OFF,				// 25

        DEVIO_ALREADY,						// 26

        DEVIO_FIRST_ERROR_CNX,				// 27
        DEVIO_ERROR_OPEN,					// 28
        DEVIO_HARDWARE_FAILURE,				// 29
        DEVIO_ACCES_DENIED,					// 30
        DEVIO_NOT_AVAILABLE,				// 31
        DEVIO_NOT_READY,					// 32
        DEVIO_LINE_BUSY,					// 33
        DEVIO_VOICE_ANSWER,					// 34
        DEVIO_NO_ANSWER,					// 35
        DEVIO_TEMPORIZE,					// 36
        DEVIO_NO_CARRIER,					// 37
        DEVIO_NO_DIAL_TONE,					// 38 
        DEVIO_AUTHENTICATION_FAILURE,		// 39
        DEVIO_LAST_ERROR_CNX,				// 40

        DEVIO_EQUIPMENT_DISCONNECTION,		// 41	
        DEVIO_EQUIPMENT_CONNECTION,			// 42
        DEVIO_PROCESS_EQUIPMENT_CONNECTION,	// 43

        DEVIO_JUNCTION,						// 44
        DEVIO_OVERRUN_ERROR,				// 45
        DEVIO_PARITY_ERROR,					// 46
        DEVIO_FRAMING_ERROR,				// 47


        // these status are not errors		
        DEVIO_DIAL_TONE,					// 48
        DEVIO_DIALING,						// 49
        DEVIO_RING_INDICATION,				// 50
        DEVIO_PROCEEDING,					// 51
        DEVIO_INCOMING_CALL,				// 52

        DEVIO_TASK_START,					// 53
        DEVIO_TASK_STOP,					// 54
        DEVIO_TASK_RUN,						// 55

        DEVIO_TASK_INHIBITION_ON,			// 56	
        DEVIO_TASK_INHIBITION_OFF,			// 57		
        DEVIO_TRIGGER_INHIBITION_ON,		// 58		
        DEVIO_TRIGGER_INHIBITION_OFF,		// 59

        DEVIO_GROUP_OBJECT_EXIST,			// 60

        DEVIO_OPERAND_INHIBITION,			// 61
        DEVIO_OPERAND_INHIBITION_ON,		// 62
        DEVIO_OPERAND_INHIBITION_OFF,		// 63

        DEVIO_DATA_ERROR,					// 64

        DEVIO_DISCOVERY_START,				// 65
        DEVIO_DISCOVERY_STOP,				// 66
        DEVIO_IMPORT_START,					// 67
        DEVIO_IMPORT_STOP,					// 68
        DEVIO_DB_UPDATE_START,				// 69
        DEVIO_DB_UPDATE_STOP,				// 70

        DEVIO_HISTORICAL_DATA_COMPLETE,		// 71
        DEVIO_HISTORICAL_DATA_UNCOMPLETE,   // 72
        DEVIO_REALTIME_DATA_COMPLETE,		// 73
        DEVIO_REALTIME_DATA_UNCOMPLETE,		// 74

        // This is an error
        DEVIO_DB_FULL,						// 75
        DEVIO_CONTROL_START,				// 76
        DEVIO_CONTROL_STOP,					// 77

        DEVIO_MAX_STATUS
    }

    enum e_TelyoDiscoveryErrors
    {
        TELYO_BAD_MODEL = 0xf001,
        TELYO_FILE_UNCOMPLETE,
        TELYO_FILE_XML_ERROR,
        TELYO_MAX_ERROR
    }

    [StructLayout(LayoutKind.Sequential, Pack = 1)]
    public unsafe struct s_DEVIO_TIME
    {
        public UInt64 ulTimeT;
        public UInt16 usMs;
    }

    [StructLayout(LayoutKind.Sequential, Pack = 1)]
    public unsafe struct s_DEVIO_OBJECT_HEADER
    {
        public fixed Byte aucName[(int)DevioConst.LEN_OBJECT_NAME + 1];
        public uint hHandle;
        public ulong ulClients;
        public ulong ulClientsEx;
        public ulong ulArchiveClients;
        public ushort usEvenFamilly;
        public ulong pExtension;
        public ulong psFctCallBack;
        public UInt16 usStatus;
        public s_DEVIO_TIME sTime;
        public ulong psOutputLink;
    }

    [StructLayout(LayoutKind.Sequential, Pack = 1)]
    public unsafe struct s_DEVIO_EQUIPMENT
    {
        public s_DEVIO_OBJECT_HEADER sHeader;
        public int usEquipmentInterfaceNumber;
        ushort usLinkType;
        public uint ulTimeOut;
        public ushort usMaxRetry;
        public fixed byte aucAddress[(int)DevioConst.LEN_ADDRESS_EQUIPMENT + 1];
        public fixed byte aucParameters[(int)DevioConst.LEN_PARAMETERS + 1];
        fixed byte aucUser[(int)DevioConst.LEN_USER + 1];
        fixed byte aucPassword[(int)DevioConst.LEN_PASSWORD + 1];
        public fixed byte aucCallAddress0[(int)DevioConst.LEN_CALL_ADDRESS + 1];
        public fixed byte aucCallAddress1[(int)DevioConst.LEN_CALL_ADDRESS + 1];
        public fixed byte aucCallAddress2[(int)DevioConst.LEN_CALL_ADDRESS + 1];
        public fixed byte aucCallAddress3[(int)DevioConst.LEN_CALL_ADDRESS + 1];
        public fixed byte aucCallAddress4[(int)DevioConst.LEN_CALL_ADDRESS + 1];
        public fixed byte aucCallAddress5[(int)DevioConst.LEN_CALL_ADDRESS + 1];
        public fixed byte aucCallAddress6[(int)DevioConst.LEN_CALL_ADDRESS + 1];
        public fixed byte aucCallAddress7[(int)DevioConst.LEN_CALL_ADDRESS + 1];
        public fixed byte aucCallAddress8[(int)DevioConst.LEN_CALL_ADDRESS + 1];
        public fixed byte aucCallAddress9[(int)DevioConst.LEN_CALL_ADDRESS + 1];
        public fixed byte aucCallAddress10[(int)DevioConst.LEN_CALL_ADDRESS + 1];
        public fixed byte aucCallAddress11[(int)DevioConst.LEN_CALL_ADDRESS + 1];
        public fixed byte aucCallAddress12[(int)DevioConst.LEN_CALL_ADDRESS + 1];
        public fixed byte aucCallAddress13[(int)DevioConst.LEN_CALL_ADDRESS + 1];
        public fixed byte aucCallAddress14[(int)DevioConst.LEN_CALL_ADDRESS + 1];
        public fixed byte aucCallAddress15[(int)DevioConst.LEN_CALL_ADDRESS + 1];
        public fixed int ausChannelParametersNumber[(int)DevioConst.MAX_CALL_OUTGOING];
        public fixed int ausChannelNumber[(int)DevioConst.MAX_CALL_OUTGOING];
        public int usChannelNumberInUse;
        ushort usEquipmentChannelOffset;
        ushort usStateConnection;
        ushort usNumberOfHistoricalsInProcessSinceLastIOCTRL;
        ushort usNumberOfHistoricalsCompleteSinceLastIOCTRL;
        ushort usNumberOfHistoricalsUnCompleteSinceLastIOCTRL;
        ushort usNumberOfRealTimeDataReadInProcessSinceLastIOCTRL;
        ushort usNumberOfRealTimeDataReadCompleteSinceLastIOCTRL;
        ushort usNumberOfRealTimeDataReadUnCompleteSinceLastIOCTRL;
        uint ulInternalFlags;
        fixed byte aucHistoContext[(int)DevioConst.LEN_PARAMETERS + 1];
        s_DEVIO_TIME sHistoStartTime;
        s_DEVIO_TIME sHistoEndTime;
        ushort usNbMaxServices;
        ushort usNbCurrentServices;
    }

    [StructLayout(LayoutKind.Sequential, Pack = 1)]
    public unsafe struct s_DEVIO_EQUIPMENT_INTERFACE
    {
        public s_DEVIO_OBJECT_HEADER sHeader;
        public fixed byte aucDirFile[(int)DevioConst.MAX_PATH + 1];
        public int bScreen;
        ulong hWntHandle;   // 32 => 64
        int usBoardNumber;
        public fixed byte aucArguments[(int)DevioConst.LEN_ARGUMENTS + 1];
        public ushort usNbMaxServices;
        ushort usNbCurrentServices;
        ulong pPeriodicAcces;   // 32 => 64
        fixed byte aucSlaves[(int)DevioConst.LEN_PARAMETERS + 1];
        public uint ulTimeOut;
        public ushort usMaxRetry;
    }

    [StructLayout(LayoutKind.Sequential, Pack = 1)]
    public unsafe struct s_DEVIO_CHANNEL
    {
        public s_DEVIO_OBJECT_HEADER sHeader;
        public int usChannelInterfaceNumber;
        public ulong hWntHandle;
        public int bScreen;
        public fixed Byte aucArguments[(int)DevioConst.LEN_ARGUMENTS + 1];
        public int usBoardNumber;
        public int usChannelParametersNumber;
        public fixed Byte aucParameters[(int)DevioConst.LEN_PARAMETERS + 1];
        public fixed Byte aucAddress[(int)DevioConst.LEN_ADDRESS + 1];
        public fixed Byte aucCallAddress[(int)DevioConst.LEN_CALL_ADDRESS + 1];
        public fixed int ausEquipmentInterfaceNumber[(int)DevioConst.MAX_CALL_INCOMING];
        //public fixed Byte	aucEquipmentInterfaceParameters[DEVIO_MAX_INCOMING_CALL_DESTINATION][(int)DevioConst.DEVIO_LEN_PARAMETERS+1]; 
        public fixed Byte aucEquipmentInterfaceParameters1[(int)DevioConst.LEN_PARAMETERS + 1];
        public fixed Byte aucEquipmentInterfaceParameters2[(int)DevioConst.LEN_PARAMETERS + 1];
        public fixed Byte aucEquipmentInterfaceParameters3[(int)DevioConst.LEN_PARAMETERS + 1];
        public fixed Byte aucEquipmentInterfaceParameters4[(int)DevioConst.LEN_PARAMETERS + 1];
        public fixed Byte aucEquipmentInterfaceParameters5[(int)DevioConst.LEN_PARAMETERS + 1];
        public fixed Byte aucEquipmentInterfaceParameters6[(int)DevioConst.LEN_PARAMETERS + 1];
        public fixed Byte aucEquipmentInterfaceParameters7[(int)DevioConst.LEN_PARAMETERS + 1];
        public fixed Byte aucEquipmentInterfaceParameters8[(int)DevioConst.LEN_PARAMETERS + 1];
    }

    [StructLayout(LayoutKind.Sequential, Pack = 1)]
    public unsafe struct s_DEVIO_CHANNEL_INTERFACE
    {
        public s_DEVIO_OBJECT_HEADER sHeader;
        public fixed Byte aucDirFile[(int)CConst.MAX_PATH + 1];
        public ulong hWntHandle;
        public fixed Byte aucArguments[(int)DevioConst.LEN_ARGUMENTS + 1];
        public UInt16 usType;
        public int bScreen;
    }
}
