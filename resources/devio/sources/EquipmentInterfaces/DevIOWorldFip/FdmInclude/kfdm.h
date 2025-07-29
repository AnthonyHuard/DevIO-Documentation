#define _MAX_AE_LE_RANK 47
#define _MAX_MSG_CONTEXT_RANK 39


#define IOCTL_AE_LE_CREATE \
	CTL_CODE (FILE_DEVICE_UNKNOWN , 0x020, METHOD_BUFFERED ,\
         FILE_ANY_ACCESS )

#define IOCTL_AE_LE_START \
	CTL_CODE (FILE_DEVICE_UNKNOWN , 0x021, METHOD_BUFFERED ,\
         FILE_ANY_ACCESS )

#define IOCTL_AE_LE_STOP \
	CTL_CODE (FILE_DEVICE_UNKNOWN , 0x022, METHOD_BUFFERED ,\
         FILE_ANY_ACCESS )

#define IOCTL_AE_LE_DELETE \
	CTL_CODE (FILE_DEVICE_UNKNOWN , 0x023, METHOD_BUFFERED ,\
         FILE_ANY_ACCESS )

#define IOCTL_MPS_VAR_CREATE \
	CTL_CODE (FILE_DEVICE_UNKNOWN , 0x024, METHOD_BUFFERED ,\
         FILE_ANY_ACCESS )


#define IOCTL_BA_START \
	CTL_CODE (FILE_DEVICE_UNKNOWN , 0x026, METHOD_BUFFERED ,\
         FILE_ANY_ACCESS )

#define IOCTL_BA_STOP \
	CTL_CODE (FILE_DEVICE_UNKNOWN , 0x027, METHOD_BUFFERED ,\
         FILE_ANY_ACCESS )

#define IOCTL_BA_DELETE \
	CTL_CODE (FILE_DEVICE_UNKNOWN , 0x028, METHOD_BUFFERED ,\
         FILE_ANY_ACCESS )


#define IOCTL_BA_COMMUTE \
	CTL_CODE (FILE_DEVICE_UNKNOWN , 0x029, METHOD_BUFFERED ,\
         FILE_ANY_ACCESS )


#define IOCTL_CHANNEL_CREATE \
	CTL_CODE (FILE_DEVICE_UNKNOWN , 0x030, METHOD_BUFFERED ,\
         FILE_ANY_ACCESS )


#define IOCTL_CHANNEL_DELETE \
	CTL_CODE (FILE_DEVICE_UNKNOWN , 0x031, METHOD_BUFFERED ,\
         FILE_ANY_ACCESS )

#define IOCTL_MESSAGING_DELETE \
	CTL_CODE (FILE_DEVICE_UNKNOWN , 0x032, METHOD_BUFFERED ,\
         FILE_ANY_ACCESS )

#define IOCTL_SET_IMAGE \
	CTL_CODE (FILE_DEVICE_UNKNOWN , 0x033, METHOD_BUFFERED ,\
         FILE_ANY_ACCESS )

#define IOCTL_GET_IMAGE \
	CTL_CODE (FILE_DEVICE_UNKNOWN , 0x034, METHOD_BUFFERED ,\
         FILE_ANY_ACCESS )


#define IOCTL_GET_AE_LE_STATE \
	CTL_CODE (FILE_DEVICE_UNKNOWN , 0x035, METHOD_BUFFERED ,\
         FILE_ANY_ACCESS )


#define IOCTL_BA_SET_PRIORITY \
	CTL_CODE (FILE_DEVICE_UNKNOWN , 0x036, METHOD_BUFFERED ,\
         FILE_ANY_ACCESS )

#define IOCTL_BA_SET_PARAMETRES \
	CTL_CODE (FILE_DEVICE_UNKNOWN , 0x037, METHOD_BUFFERED ,\
         FILE_ANY_ACCESS )


#define IOCTL_TIME_SET_PRIO \
	CTL_CODE (FILE_DEVICE_UNKNOWN , 0x038, METHOD_BUFFERED ,\
         FILE_ANY_ACCESS )

#define IOCTL_TIME_SET_CANDIDAT \
	CTL_CODE (FILE_DEVICE_UNKNOWN , 0x039, METHOD_BUFFERED ,\
         FILE_ANY_ACCESS )


#define IOCTL_TIME_GET_ELU \
	CTL_CODE (FILE_DEVICE_UNKNOWN , 0x03A, METHOD_BUFFERED ,\
         FILE_ANY_ACCESS )


#define IOCTL_INITIALIZE_NETWORK \
	CTL_CODE (FILE_DEVICE_UNKNOWN , 0x03B, METHOD_BUFFERED ,\
         FILE_ANY_ACCESS )

#define IOCTL_STOP_NETWORK \
	CTL_CODE (FILE_DEVICE_UNKNOWN , 0x03C, METHOD_BUFFERED ,\
         FILE_ANY_ACCESS )

#define IOCTL_GET_SUBSCR_NR \
	CTL_CODE (FILE_DEVICE_UNKNOWN , 0x03D, METHOD_BUFFERED ,\
         FILE_ANY_ACCESS )

#define IOCTL_INITIALIZE_GT \
	CTL_CODE (FILE_DEVICE_UNKNOWN , 0x03E, METHOD_BUFFERED ,\
         FILE_ANY_ACCESS )

#define IOCTL_STOP_GT \
	CTL_CODE (FILE_DEVICE_UNKNOWN , 0x03F, METHOD_BUFFERED ,\
         FILE_ANY_ACCESS )

#define IOCTL_VALID_MEDIUM \
	CTL_CODE (FILE_DEVICE_UNKNOWN , 0x040, METHOD_BUFFERED ,\
         FILE_ANY_ACCESS )

/**********************************************************************/

typedef struct {
	int		AE_LE_Rang	;
	int     	Position    ;
    	int     	Communication ;
	int     	Scope		;
    	int		With_Time_Var ;
    	int     	Refreshment ;
    	int     	Indication  ;
    	int     	Priority    ;
    	int     	RQa         ;
    	int     	MSGa		;
    	Ushort		ID ;
    	Ushort		Var_Length ;
    	Ulong		Refreshment_Period ;
    	Ulong		Promptness_Period ;
	int		Rank;			/* AELE Rank */
} VAR_DEF ;

typedef struct {
	int		AE_LE_Rang;
	int		AE_LE_Dim ;
} AE_LE_DEF;


typedef struct {
	int					 Last_Error;
	FDM_MPS_READ_STATUS	 Status;
	FDM_MPS_VAR_DATA     Datas;
} K_VAR_DATA ;

typedef struct {
	int					 Last_Error;
	FDM_PRESENCE_VAR	 Result;
} K_FDM_PRESENCE_VAR ;


typedef struct {
	int			  Last_Error;
	BA_INF_STATUS BA_Infos;
} K_BA_INF_STATUS ;

typedef struct {
	int				Last_Error;
	FDM_PRESENT_LIST Result;
} K_FDM_PRESENT_LIST ;

typedef struct {
	int				Last_Error;
	FDM_REPORT_VAR  Result;
} K_FDM_REPORT_VAR	;

typedef struct {
	int				Last_Error;
	FDM_IDENT_VAR  Result;
} K_KFDM_IDENT_VAR ;


typedef struct {
	int					Last_Error;
	FDM_SYNCHRO_BA_VAR	Result;
} K_FDM_SYNCHRO_BA_VAR;

typedef struct {
	int					Last_Error;
	int					Nbr_Of_Purged_Mssage ;
	FDM_MSG_RECEIVED	ref_buffer ;
	FDM_MSG_R_DESC		data_buffer;
} K_FDM_MSG_RECEIVED;

#define  WriteLocCodeOp		0
#define  ReadLocCodeOp		1
#define  SynchroWaitCodeOp	2
#define  WriteUnivCodeOp	3
#define  ReadUnivCodeOp		4
#define  WriteBA			5
#define  ReadBaStatus		6
#define  ReadPresence		7
#define  ReadListPresent    8
#define  ReadReport			9
#define  ReadIdentification 10
#define  ReadSynchroBA		11
#define  WriteInitDLLtoSend	12
#define  WriteInitDLLtoRece	13
#define  WriteInitDLLfull	14
#define  WriteMessage		15
#define  ReadMessage		16
#define  ReadPhysique		17

typedef struct {
	FDM_MSG_TO_SEND MsgToSend ;
	void *			Irp;
	FDM_MSG_T_DESC	Block;
	Uchar			Message[256];
} K_FDM_MSG_TO_SEND	;

typedef struct {
	int			Last_Error;
	enum  IMAGE_NR		Value;
} K_FDM_IMAGE_NR ;


typedef struct {
	int			Last_Error;
	enum  _FDM_AE_LE_STATE	Value;
} K_FDM_AE_LE_STATE ;


typedef struct {
		enum _BA_SET_MODE	BA_Mode;
		Uchar			MAX_Subscriber;
		Uchar			MAX_Priority 	;
}K_FDM_BA_PARAMETERS;

typedef struct {
      enum   	_FULLFIP_Mode_List Mode;
      Ushort 	TSlot ;

	  Ushort	TIMER_CNT_REGISTER ;
      Ushort	MODE_REGISTER ;

      Uchar 	K_PHYADR ;
      char 		MySegment ;

      Uchar 	NumberOfThisBusArbitrator ;
      Uchar 	GreatestNumberOfBusArbitrator  ;

	  Uchar		Ident[126];
} K_INIT;


typedef struct {
	USHORT BoardType;
	ULONG  Mode;
} FIP_PCI_CONFIG[3] ;