



#define FILE_LIST_IE		"ListIE.txt"
#define FILE_LIST_CHANNEL	"ListChannel.txt"


typedef enum e_TRACE_VIEW_TYPE
{
	TRACE_TYPE_SERVER,
	TRACE_TYPE_CNX,
	TRACE_TYPE_RD,
	TRACE_TYPE_IE,
	TRACE_TYPE_CHANNEL,
	TRACE_TYPE_MAX
};

typedef enum e_OFFSET_FILE_RD
{
	OFFSET_FILE_RD_MONTH = 0,
	OFFSET_FILE_RD_DAY = 2,
	OFFSET_FILE_RD_HOUR = 4,
	OFFSET_FILE_RD_MINUTE = 6,
	OFFSET_FILE_RD_SECOND = 8,
	OFFSET_FILE_RD = 8
};

#define OFFSET_FILE_CNX_MONTH 0
#define OFFSET_FILE_CNX_DAY 2

struct LINE_FORMAT_TRACE
{
	unsigned short	usPosition;
	char			chChar;
};

// Lignes serveur: "DD/MM HH:MM:SS mmm| "
#define OFFSET_LINE_SERVER_DAY		0
#define OFFSET_LINE_SERVER_MONTH	3
#define OFFSET_LINE_SERVER_HOUR		6
#define OFFSET_LINE_SERVER_MINUTE	9
#define OFFSET_LINE_SERVER_SECOND	12
#define OFFSET_LINE_SERVER_MILI		15
#define OFFSET_LINE_SERVER_TRACE	20
#define MAX_IDENTIFIED_CHAR_LINE_SERVER 7
LINE_FORMAT_TRACE sIentifiedCharLineSERVER[] = { { 2, '/' }, { 5, ' ' }, { 8, ':' }, { 11, ':' }, { 14, ' ' }, { 18, '|' }, { 19, ' ' } };

// Lignes CNX: "HH:MM:SS mmm<tab>"
#define OFFSET_LINE_CNX_HOUR	0
#define OFFSET_LINE_CNX_MINUTE	3
#define OFFSET_LINE_CNX_SECOND	6
#define OFFSET_LINE_CNX_MILI	9
#define OFFSET_LINE_CNX_TRACE	13
#define MAX_IDENTIFIED_CHAR_LINE_CNX 4
LINE_FORMAT_TRACE sIentifiedCharLineCNX[] = { { 2, ':' }, { 5, ':' }, { 8, ' ' }, { 12, '\t' } };

// Lignes RD: "DD/MM HH:MM:SS mmm | "
#define OFFSET_LINE_RD_DAY		0
#define OFFSET_LINE_RD_MONTH	3
#define OFFSET_LINE_RD_HOUR		6
#define OFFSET_LINE_RD_MINUTE	9
#define OFFSET_LINE_RD_SECOND	12
#define OFFSET_LINE_RD_MILI		15
#define OFFSET_LINE_RD_TRACE	21
#define MAX_IDENTIFIED_CHAR_LINE_RD 8
LINE_FORMAT_TRACE sIentifiedCharLineRD[] = { { 2, '/' }, { 5, ' ' }, { 8, ':' }, { 11, ':' }, { 14, ' ' }, { 18, ' ' }, { 19, '|' }, { 20, ' ' } };

// Lignes IE: "DD/MM HH:MM:SS mmm| "
#define OFFSET_LINE_IE_DAY		0
#define OFFSET_LINE_IE_MONTH	3
#define OFFSET_LINE_IE_HOUR		6
#define OFFSET_LINE_IE_MINUTE	9
#define OFFSET_LINE_IE_SECOND	12
#define OFFSET_LINE_IE_MILI		15
#define OFFSET_LINE_IE_TRACE	20
#define MAX_IDENTIFIED_CHAR_LINE_IE 7
LINE_FORMAT_TRACE sIentifiedCharLineIE[] = { { 2, '/' }, { 5, ' ' }, { 8, ':' }, { 11, ':' }, { 14, ' ' }, { 18, '|' }, { 19, ' ' } };

// Lignes canal: "DD/MM HH:MM:SS mmm|"
#define OFFSET_LINE_CHANNEL_DAY		0
#define OFFSET_LINE_CHANNEL_MONTH	3
#define OFFSET_LINE_CHANNEL_HOUR	6
#define OFFSET_LINE_CHANNEL_MINUTE	9
#define OFFSET_LINE_CHANNEL_SECOND	12
#define OFFSET_LINE_CHANNEL_MILI	15
#define OFFSET_LINE_CHANNEL_TRACE	19
#define MAX_IDENTIFIED_CHAR_LINE_CHANNEL 6
LINE_FORMAT_TRACE sIentifiedCharLineChannel[] = { { 2, '/' }, { 5, ' ' }, { 8, ':' }, { 11, ':' }, { 14, ' ' }, { 18, '|' } };


#define UNDEFINED_YEAR	1970
#define UNDEFINED_MONTH	1
#define UNDEFINED_DAY	1

typedef struct _TRACE_DATETIME
{
	long lYear;
	long lMonth;
	long lDay;
	long lHour;
	long lMinute;
	long lSecond;
} VB_TRACE_DATETIME, *PVB_TRACE_DATETIME;

typedef struct _VB_TRACE_VIEWER
{
	BSTR				bstrPathInput;
	BSTR				bstrPathOutput;
	BSTR				bstrFilePrefix;
	BSTR				bstrFileSuffix;
	BSTR				bstrFileExtension;
	BOOL				bOrder;
	long				lDuration;
	long				lTraceType;
	VB_TRACE_DATETIME	svbLocalTimeStart;
	VB_TRACE_DATETIME	svbLocalTimeStop;
} VB_TRACE_VIEWER, *PVB_TRACE_VIEWER;

typedef struct _DEVIO_TRACE_VIEWER
{
	char	achPathInput[MAX_PATH + 1];
	char	achPathOutput[MAX_PATH + 1];
	char	achFilePrefix[MAX_PATH + 1];
	char	achFileSuffix[MAX_PATH + 1];
	char	achFileExtension[MAX_PATH + 1];
	long	lLocalTimeStart;
	long	lLocalTimeStop;
	BOOL	bOrder;
	long	lTraceType;
} DEVIO_TRACE_VIEWER, *PDEVIO_TRACE_VIEWER;

