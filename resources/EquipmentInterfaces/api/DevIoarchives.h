/****************************************************************************
*					liste des defines									*
*****************************************************************************/
#define DEVIO_ARCHIVE_RESOLUTION_TIMER 100

// taille du nom de la racine disque (C:\)
#define LG_NOM_RACINE_DISQUE     3

#define NB_SECONDE_PAR_HEURE 3600

#define DEVIO_DEFAULT_ARCHIVE_LIFE			      5	 // jours
#define DEVIO_DEFAULT_ARCHIVE_CACHE_SIZE          4096 // octets
#define DEVIO_DEFAULT_PERIODE_ARCHIVE_CACHE2FILE  60   // secondes
#define DEVIO_DEFAULT_ARCHIVE_PATH                "\\"
#define DEVIO_DEFAULT_ARCHIVE_MN				  1    // minutes	

/****************************************************************************
*					liste des structures									*
*****************************************************************************/
//structure utilisé pour la liste chainé
typedef struct _DevioArchiveCache DEVIO_ARCHIVE_CACHE, *PDEVIO_ARCHIVE_CACHE ;

struct _DevioArchiveCache{
	struct _DevioArchiveCache *pNextCache;
	ULONG ulHoro;
	HFILE hfFichier;
	USHORT usIndiceEcriture;
	CHAR achDATA[1];
};


#define DEVIO_LEN_ARCHIVE_MEMBER_ASCII 50 
#define DEVIO_LEN_ARCHIVE_VALUE_ASCII 512


// structure permettant de récuperrer les valeurs de la requètes
typedef struct arch
{
	CHAR aucName[DEVIO_LEN_OBJECT_LONG_NAME+1];
	CHAR aucDescription[DEVIO_LEN_ARCHIVE_VALUE_ASCII+1];
	CHAR achHandle[DEVIO_LEN_ARCHIVE_MEMBER_ASCII+1];
	CHAR achObjectTypeTxt[DEVIO_LEN_ARCHIVE_MEMBER_ASCII+1];
	CHAR achObjectType[DEVIO_LEN_ARCHIVE_MEMBER_ASCII+1];
	CHAR achValueTxt[DEVIO_LEN_ARCHIVE_VALUE_ASCII+1];
	CHAR achNbValue[DEVIO_LEN_ARCHIVE_MEMBER_ASCII+1];
	CHAR achValue[DEVIO_LEN_ARCHIVE_VALUE_ASCII+1];
	CHAR achStateTxt[DEVIO_LEN_ARCHIVE_MEMBER_ASCII+1];
	CHAR achState[DEVIO_LEN_ARCHIVE_MEMBER_ASCII+1];
	CHAR achTimeT[DEVIO_LEN_ARCHIVE_MEMBER_ASCII+1];
	CHAR achMinutes[DEVIO_LEN_ARCHIVE_MEMBER_ASCII+1];
	CHAR achSeconds[DEVIO_LEN_ARCHIVE_MEMBER_ASCII+1];
	CHAR achMilliSeconds[DEVIO_LEN_ARCHIVE_MEMBER_ASCII+1];
	CHAR achTypeRecord[DEVIO_LEN_ARCHIVE_MEMBER_ASCII+1];
}DEVIO_ARCHIVE_RECORD,*PDEVIO_ARCHIVE_RECORD; 

