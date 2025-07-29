/***E0***********************************************************************
 *                                                                          *
 * TECHNILOG															    *
 *                                                                          *
 ****E1**********************************************************************
 *                                                                          *
 *   Nom du Module                 : DEVIODB								*
 *   Nom du Sous Module            : 									    *
 *   Nom du fichier                : DevIODB.h								*
 *   Numero de version             : 0.01                                   *
 *   Date de derniere modification : 14/02/02                               *
 *                                                                          *
 ****E2**********************************************************************
 *                                                                          *
 *   Description :														    *
 *                                                                          *
 ****E3**********************************************************************
 * | Date         | Ver.Rev | Auteur | Origine                            | *
 * |--------------|---------|--------|------------------------------------| *
 * | 14/02/02     |   V.00  |	BG 	 | Creation                           | *
 * |              |         |        |                                    | *
 ****E4**********************************************************************/

#ifndef _DEVIODB_H
	#define _DEVIODB_H

#if !defined(_DEVIODB_)
	#ifdef _DEVIODB_DLL
		#define DEVIODB
	#else
		#define DEVIODB __declspec(dllimport) /* Fonctions importées */
	#endif
#else
    #define 	DEVIODB __declspec(dllexport) /* Fonctions exportées */
#endif

#include <devio.h>
#include <deviolangage.h>

// typedef des structures
typedef struct 
{
	BSTR pszNom ;
	BSTR pszFichier ;
	BSTR pszArguments ;
	long  lType;
	BOOL  bEcran;
	BOOL  bOpc;
	BOOL  bDDE;
	BOOL  bArchive;
	BOOL  bSNMP;
	long usEvt;
	long lHandle;
	BSTR pszDescription ;

}DEVIODBINTERFCANAL;

typedef struct 
{
	BSTR pszNom ;
	BSTR pszParameter ;
	long  lSpeed;
	long		usParity;
	long		usStopBit;
	long		usData;
	long	lInactivite;
	long	lTimeOut;
	// param avances
	BYTE					byRtsControl;
	// Indicates whether the CTS (clear-to-send) signal is monitored for output 
	// flow control. 
	// If this member is TRUE and CTS is turned off, output is suspended until 
	// CTS is sent again. 
	BOOL					bCtsFlowControl;
	// Indicates whether the DSR (data-set-ready) signal is monitored for output 
	// flow control.
	// If this member is TRUE and DSR is turned off, output is suspended until 
	// DSR is sent again.	
	BOOL					bDsrFlowControl;
	// DTR (data-terminal-ready) flow control. This member can be one of the 
	// following values
	// DTR_CONTROL_DISABLE Disables the DTR line when the device is opened 
	//						and leaves it disabled. 
	// DTR_CONTROL_ENABLE Enables the DTR line when the device is 
	//						opened and leaves it on. 
	// DTR_CONTROL_HANDSHAKE Enables DTR handshaking.  
	BYTE					byDtrFlowControl;
	// Indicates whether the communications driver is sensitive to the state 
	// of the DSR signal. If this member is TRUE, the driver ignores any bytes 
	// received, unless the DSR modem input line is high. 
	BOOL					bDsrSensitivity;
	// Not used
	BOOL					TXContinueOnXoff ;
	// Indicates whether XON/XOFF flow control is used during transmission. 
	// If this member is TRUE, transmission stops when the XoffChar character is 
	// received and starts again when the XonChar character is received. 
	BOOL					bOutXonXoff ;
	// Indicates whether XON/XOFF flow control is used during reception. 
	// If this member is TRUE, the XoffChar character is sent when the input buffer 
	// comes within XoffLim bytes of being full, and the XonChar character is sent 
	// when the input buffer comes within XonLim bytes of being empty. 
	BOOL					bInXonXoff ;
	// Not used
	BOOL					bErrorChar ;
	BOOL					bNull;
	// Minimum number of bytes allowed in the input buffer before flow control is 
	// activated to inhibit the sender.
	// Note that the sender may transmit characters after the flow control signal 
	// has been activated, so this value should never be zero. 
	// This assumes that either XON/XOFF, RTS, or DTR input flow control is 
	// specified in bInXonXoff, bRtsFlowControl, or bDtrFlowControl. 
	long					usXonLimit;
	// Maximum number of bytes allowed in the input buffer before flow control is 
	// activated to allow transmission by the sender. This assumes that either 
	// XON/XOFF, RTS, or DTR input flow control is specified in bInXonXoff,
	// bRtsFlowControl, or bDtrFlowControl.
	// The maximum number of bytes allowed is calculated by subtracting 
	// this value from the size, in bytes, of the input buffer. 
	long					usXoffLimit;
	// Value of the XON character for both transmission and reception
	BYTE					byXonChar;
	// Value of the XOFF character for both transmission and reception. 
	BYTE					byXoffChar;
	// not used : Value of the character used to replace bytes received with a parity error. 
	BYTE					byErrorChar ;
	//  not used :Value of the character used to signal the end of data. 
	BYTE					byEofChar ;
	// not used : Value of the character used to signal an event. 
	BYTE					byEvtChar ;

	BOOL  bOpc;
	BOOL  bDDE;
	BOOL  bArchive;
	BOOL  bSNMP;
	long usEvt;
	long lHandle;
	BSTR pszDescription ;

}DEVIODBPARAMCANAL;

typedef struct 
{
	BSTR pszNom ;
	BSTR pszAdresse;
	BSTR pszParameter ;
	long usType;
	BOOL  bOpc;
	BOOL  bDDE;
	BOOL  bArchive;
	BOOL  bSNMP;
	long usEvt;
	long lHandle;
	BSTR pszDescription ;

}DEVIODBCARTE;

typedef struct 
{
	BSTR pszNom ;
	BSTR pszArg ;
	BSTR pszParameter ;
	BSTR pszAdresse;
	long lNumCarte;
	long lNumParamCanal;
	long lNumInterfCanal;
	BOOL  bEcran;
	BOOL  bOpc;
	BOOL  bDDE;
	BOOL  bArchive;
	BOOL  bSNMP;
	long usEvt;
	long lHandle;
	BSTR pszDescription ;
	long TabIDEI[DEVIO_MAX_INCOMING_CALL_DESTINATION];
	BSTR pszParam1;
	BSTR pszParam2;
	BSTR pszParam3;
	BSTR pszParam4;
	BSTR pszParam5;
	BSTR pszParam6;
	BSTR pszParam7;
	BSTR pszParam8;

}DEVIODBCANAL;

typedef struct 
{
	BSTR pszNom ;
	BSTR pszFichier ;
	BSTR pszArguments ;
	BSTR pszAdresse ;
	long  usNbMaxService;
	long  usNbMaxTentative;
	long  lTimeOut;
	BOOL  bEcran;
	long  lNumCarte;
	BOOL  bOpc;
	BOOL  bDDE;
	BOOL  bArchive;
	BOOL  bSNMP;
	long usEvt;
	long lHandle;
	BSTR pszDescription ;

}DEVIODBINTERFEQ;

typedef struct 
{
	BSTR pszNom ;
	//BSTR pszAdresseTel ;
	BSTR pszAdresseTel[DEVIO_MAX_CHANNEL_EQ];
	BSTR pszAdresse ;
	BSTR pszParameter ;
	long  lNumInterfEq;
	long  lNumParamCanal[DEVIO_MAX_CHANNEL_EQ];
	long  lNumCanal[DEVIO_MAX_CHANNEL_EQ];
	long  usType;
	long  usNbMaxTentative;
	long  lTimeOut;
	BOOL  bEcran;
	BOOL  bOpc;
	BOOL  bDDE;
	BOOL  bArchive;
	BOOL  bSNMP;
	long usEvt;
	BOOL bConnectPhysique;
	long lHandle;
	BSTR pszDescription ;

}DEVIODBEQ;

typedef struct 
{
	BSTR pszNom ;
	BSTR pszAdresse ;
	BSTR pszParam ;
	long  lNumEq;
	long  lNumBloc;
	long  usIOType;
	BOOL  bElt1;
	long  lNbElts;
	long   usType;
	long  lNumDonnees;
	BOOL  bOpc;
	BOOL  bDDE;
	BOOL  bArchive;
	BOOL  bSNMP;
	long usEvt;
	long lPeriode;
	long lHandle;
	BSTR pszDescription;
	BOOL	bSuppElt;

}DEVIODBBLOC;


typedef struct
{
	long	lObjectType;
	long	lObjectNumber;
} DEVIODBBLOCELEMENT;

typedef struct 
{
	BSTR pszNom ;
	BSTR pszAdresse ;
	BSTR pszParam ;
	long  lNumEq;
	long  lNumBloc;
	long  usIOType;
	long   usType;
	BOOL  bOpc;
	BOOL  bDDE;
	BOOL  bArchive;
	BOOL  bSNMP;
	long usEvt;
	double dDelta;
	short shDemFroid;
	double dValDem;
	BOOL bRoutage;
	long lPeriode;
	long usNbElt;
	long lHandle;
	BSTR pszDescription ;

}DEVIODBDONNEES;

typedef struct 
{
	BSTR pszNom ;
	BSTR pcEquationBin ;
	BOOL  bOpc;
	BOOL  bDDE;
	BOOL  bArchive;
	BOOL  bSNMP;
	long usEvt;
	short shDemFroid;
	double dValDem;
	long lHandle;
	BSTR pszDescription ;
	long  lNumEq;

}DEVIODBVARLOG;

typedef struct 
{
	BSTR pszNom ;
	BSTR pcEquationBin ;
	BOOL bOpc;
	BOOL bDDE;
	BOOL bArchive;
	BOOL bSNMP;
	long usEvt;
	short shDemFroid;
	double dValDem;
	long lHandle;
	BSTR pszDescription ;
	long lNumEq;

	int usSourceType;
	long usSourceID;
	long ulSourceHandle;
	short shOnStateAlarm;
	BOOL bPulseFront;
	BOOL bPulseBack;
	short shAcknowledgement; 
	short shEndIntervention;
	short shSignInferior;
	double dValueInferior;
	long ulHandleInferior;
	short shSignSuperior;
	double dValueSuperior;
	long ulHandleSuperior;
	int usLogicalOperator;
	int usMaskType;
	long usMaskID;
	long ulMaskHandle;
	long ulDelayAlarmActivation;
	long ulDelayAlarmDeactivation;
	BSTR achAlarmMessageActive;
	BSTR achAlarmMessageUnactive;
} DEVIODBVARALARM;

typedef struct 
{
	BSTR pszNom ;
	BSTR pcEquationBin ;
	BOOL  bOpc;
	BOOL  bDDE;
	BOOL  bArchive;
	BOOL  bSNMP;
	long usEvt;
	double dDelta;
	short shDemFroid;
	double dValDem;
	long lHandle;
	BSTR pszDescription ;
	long  lNumEq;

}DEVIODBVARPHY;

typedef struct 
{
	BSTR pszNom ;
	BSTR pcEquationBin ;
	BOOL  bOpc;
	BOOL  bDDE;
	BOOL  bArchive;
	BOOL  bSNMP;
	long usEvt;
	double adDelta[DEVIO_MAX_HOURS];
	short shDemFroid;
	double adValDem[DEVIO_MAX_HOURS];
	long lHandle;
	BSTR pszDescription ;
	long  lNumEq;

}DEVIODBVARCPT;

typedef struct 
{
	BSTR pszNom ;
	BSTR pcEquationStartBin ;
	BSTR pcEquationStopBin;
	BOOL  bOpc;
	BOOL  bDDE;
	BOOL  bArchive;
	BOOL  bSNMP;
	long usEvt;
	double adDelta[DEVIO_MAX_HOURS];
	short shDemFroid;
	double adValDem[DEVIO_MAX_HOURS];
	long lHandle;
	BSTR pszDescription ;
	long  lNumEq;

}DEVIODBVARCHRONO;

typedef struct 
{
	BSTR pszNom ;
	BOOL  bOpc;
	BOOL  bDDE;
	BOOL  bArchive;
	BOOL  bSNMP;
	int usEvt;
	short shDemFroid;
	double dValDem;
	long lHandle;
	BSTR pszDescription ;

}DEVIODBSCRIPT;

typedef struct 
{
	BSTR pszNom ;
	BOOL  bOpc;
	BOOL  bDDE;
	BOOL  bArchive;
	BOOL  bSNMP;
	long usEvt;
	short shDemFroid;
	double dValDem;
	long lHandle;
	BSTR pszDescription ;
	long lNumEq;
}DEVIODBUF;

typedef struct 
{
	BSTR pszNom ;
	BOOL  bOpc;
	BOOL  bDDE;
	BOOL  bArchive;
	BOOL  bSNMP;
	long usEvt;
	short shDemFroid;
	double dValDem;
	long lHandle;
	BSTR pszDescription ;
	long lTpsAmont;
	long lTpsAval;
	long lIdTrigger;
	long usTypeTrigger;
}DEVIODBCONTEXT;

typedef struct 
{
	BSTR pszNom ;
	BSTR pszFichierSource ;
	BSTR pszFichierEq;
	BSTR pszAdresse ;
	BSTR pszParam ;
	long  lNumEq;
	long  lNumBloc;
	long  usIOType;
	long lPeriode;
	BOOL  bOpc;
	BOOL  bDDE;
	BOOL  bArchive;
	BOOL  bSNMP;
	long usEvt;
	BOOL bRoutage;
	long lHandle;
	BSTR pszDescription ;

}DEVIODBFICHIER;

typedef struct 
{
	BSTR pszNom ;
	BSTR pszAdrJour ;
	BSTR pszAdrMois ;
	BSTR pszAdrAnnee ;
	BSTR pszAdrHeure ;
	BSTR pszAdrMinute ;
	BSTR pszAdrSeconde;
	BSTR pszAdrNumJour;
	BSTR pszAdrNumSemaine ;
	BSTR pszParam ;
	long  lNumEq;
	long  lNumBloc;
	long  usIOType;
	long lPeriode;
	BOOL  bOpc;
	BOOL  bDDE;
	BOOL  bArchive;
	BOOL  bSNMP;
	long usEvt;
	BOOL bRoutage;
	long lHandle;
	BSTR pszDescription ;

}DEVIODBDATATION;

typedef struct 
{
	BSTR pszNom ;
	BSTR pszDossier;
	BSTR pszAdresse ;
	BSTR pszParam ;
	long  lNumEq;
	long  lNumBloc;
	long  usIOType;
	long lPeriode;
	BOOL  bOpc;
	BOOL  bDDE;
	BOOL  bArchive;
	BOOL  bSNMP;
	long usEvt;
	long lHandle;
	BSTR pszDescription ;

}DEVIODBHISTO;

typedef struct 
{
	BSTR pszNom ;
	BSTR pszFichier;
	BSTR pszArg;
	BSTR pszChExe;
	long  usType;
	BOOL bSynchrone;
	BOOL bPeriode;
	long  lAnneeDeb;
	long  lAnneeFin;
	long  lMoisDeb;
	long  lMoisFin;
	long  lJourDeb;
	long  lJourFin;
	long  lHeureDeb;
	long  lHeureFin;
	long  lMinuteDeb;
	long  lMinuteFin;
	long  lSecondeDeb;
	long  lSecondeFin;
	long  lJourSemDeb;
	long  lJourSemFin;
	BOOL  bOpc;
	BOOL  bDDE;
	BOOL  bArchive;
	BOOL  bSNMP;
	long usEvt;
	long lHandle;
	BSTR pszDescription ;
	long lIDEntiteAcq;
	long usTypeEntiteAcq;
	long ucTimeZone;
}DEVIODBTACHE;

typedef struct 
{
	long lSource;
	int  usTypeSource;
	long lDesti;
	int  usTypeDesti;

}DEVIODBLINK;

typedef struct 
{
	long lSource;
	int	 usTypeSource;
	long lDesti;
	int  usTypeDesti;
	int	 usMaxRetry;
	long lInterval;
	
}DEVIODBCONNECTION;

typedef struct 
{
	long lHisto;
	int  usTypeDonnee;
	long lDonnee;
	BSTR pszAdrBloc;
	BSTR pszAdrDonnee;

}DEVIODBLINKHISTO;

typedef struct 
{
	BSTR pszNom ;
	long	usNumType;
	BOOL  bElt1;
	long  lNbElts;
	double dValX;
	double dValY;
	BOOL  bOpc;
	BOOL  bDDE;
	BOOL  bArchive;
	BOOL  bSNMP;
	int usEvt;
	long lPeriode;
	long lHandle;
	BSTR pszDescription ;

}DEVIODBINTERPOLATION;

typedef struct 
{
	BSTR pszNom ;
	long	usNumType;
	BOOL  bElt1;
	long  lNbElts;
	long  lNumObjet;
	BSTR pszNomObjet;
	double dCoeff;
	BOOL  bOpc;
	BOOL  bDDE;
	BOOL  bArchive;
	BOOL  bSNMP;
	int usEvt;
	long lPeriode;
	long lHandle;
	BSTR pszDescription ;

}DEVIODBABAQUE;

typedef struct 
{
	long lHandle;
	BSTR pszNom ;
	long  usType;
	long  lNumType;
	
	BSTR pszEquipment;
	BSTR pszBlock;
}DEVIODBDICO;

typedef struct 
{
	long	lNumType;
	int		usType;
	BSTR	pszMnemo;
	BSTR	pszDesc;
	BSTR	pszAddress;
	BOOL    bAdrBase;

}DEVIODBSNMP;

typedef struct 
{
	BSTR pszPathExe ;

}DEVIODBDEMARRET;

typedef struct 
{
	BSTR pszDescription ;

}DEVIODBDESCRIPTION;

// @@ voir avec Eric pour mettre cet def dans devio.h
/*#pragma pack(1)
struct s_DEVIO_DICO {
	// Handle
	_DEVIO_OBJECT_HANDLE hHandle;

	// Nom 
	UCHAR	aucName[DEVIO_LEN_OBJECT_NAME+1];

	// Type
	USHORT	usType;

	// Numero dans le type
	USHORT  usNumber;
};
#pragma pack()*/


enum	DEVIO_RetourDB
	{
	DEVIO_RETOUR_OK,			// Retour OK
	DEVIO_RETOUR_ERROPENFLE,	// Erreur d'ouverture de fichier
	DEVIO_RETOUR_ERRDELETEFILE,  // Erreur de suppression de fichiers
	DEVIO_RETOUR_ERRMEM,		// Erreur d'alloc mem
	DEVIO_MAX_RETOUR
	};


#define DEVIO_DB_FILE_DICTIONNARY_XML		"Dictionnary.xml"
#define DEVIO_DB_FILE_DICTIONNARY_TXT		"Dictionnary.txt"
#define DEVIO_DB_FILE_BLOCK_SINGLE			"BlocSingle"
#define DEVIO_EXT_DVO						".dvo"

#define MAX_LNG_DESCRIPTION 255

#define BACK_SLASH '\\'

#define CAR_SEPARATEUR_NOMLONG_FICHIER '!'

#define CHAINE_VIDE ""

#define MEMDEVIOSTUDIO	"DEVSTUD"

// Util pour fic SNMP
#define CH_VAR	"VAR"
#define CH_STRING "STRING"
#define CH_UNSIGNED "UNSIGNED"
#define CH_BIT		"BIT"

#define CH_OBJECT_OID "OBJECT_OID"
#define CH_OBJECT_TYPE "OBJECT_TYPE"
#define CH_OBJECT_VAL "OBJECT_VAL"
#define CH_OBJECT_DESC "OBJECT_DESC"

#define CH_ASN_BITS "ASN_BITS"
#define CH_ASN_INTEGER "ASN_INTEGER"
#define CH_ASN_OCTETSTRING "ASN_OCTETSTRING"
#define CH_ASN_UNSIGNED32 "ASN_UNSIGNED32"

#define CH_MIB_OID "MIB_OID"

#define CH_EGAL "="
#define CH_CROCHET_OUV "["
#define CH_CROCHET_FERM "]"
#define CH_GUILLEMET "\""

#define DEVIO_MAX_FILE_LOAD	100000	// nombre de caractères lus dans les fichiers par FREAD


typedef struct
	{
	USHORT		   usTmp;
	}CONFDEVIOSTUDIO, *PCONFDEVIOSTUDIO;


// chemin complet de la base 
CHAR G_achPathDB[MAX_PATH];

_PDEVIO_ID G_psTabDonnees;
ULONG	G_ulNbDonnees;

_PDEVIO_ID G_psTabLienDonnees;
ULONG	G_ulNbLienDonnees;
ULONG   G_ulNbLienDonneesAlloue;

// proto des fct
USHORT DevIODBInitConfiguration(LPSTR pszRepConf);
BOOL DevIODBDebutProg(DEVIODBDEMARRET *stDem);
BOOL DevIODBFinProg();

USHORT DevIODBCreateTabMemDonnees(DEVIODBDICO *stDico, BOOL bPremier);
void DevIODBDeleteTabMemDonnees();
USHORT DevIODBCreateTabFicDonnees(DEVIODBDICO *stDico, BOOL bPremier, LPSTR pszFic);
USHORT DevIODBModifTabFicDonnees(LPSTR pszOldMnemo, LPSTR pszNewMnemo, int iTypeDonnees,LPSTR pszFic);
USHORT DevIODBModifTabFicEqDonnees(LPSTR pszOldMnemo, LPSTR pszNewMnemo, LPSTR pszFic);
USHORT DevIODBVerifFormule(LPSTR pszFormule);

USHORT FindID (PSZ pszSymbole, _PDEVIO_ID psId);
void DevIoRecupExe (PCHAR pchCheminComplet, PCHAR pchExecutable);
ULONG DevIODBAbonnees(BOOL bOPC, BOOL bDDE, BOOL bArchive, BOOL bSNMP);
USHORT CreateEqLink(PCHAR pchNomVar);

USHORT DevIODBCreateVarFicPseudo(LPSTR pszNomVar,LPSTR pszEquation1,LPSTR pszEquation2,LPSTR pszCheminFic,BOOL bDeuxEquations);

USHORT DevIODBGetVersion(int * piVersion);
USHORT DevIODBGetRevision(int * piRevision );
USHORT DevIODBGetIDAPI(LPSTR pszID, LPSTR pszPack);

// prototypes des fct export en C
extern DEVIODB  USHORT DevIODBCCreateTabMemDonnees(DEVIODBDICO *stDico, BOOL bPremier);
extern DEVIODB  USHORT DevIODBCCreateScriptPseudo(LPSTR pszNomFicScript);
extern DEVIODB  USHORT DevIODBCCreateScript(DEVIODBSCRIPT *stScript);
extern DEVIODB  USHORT DevIODBCCreateInterpolation(DEVIODBINTERPOLATION *stInterpolation);
extern DEVIODB  USHORT DevIODBCCreateAbaque(DEVIODBABAQUE *stAbaque);

long DevIODBTRCreateInterfCanal(long lIndice,long lNbEnreg,DEVIODBINTERFCANAL *stInterfCanal, BOOL bRun);
long DevIODBTRCreateParamCanal(long lIndice,long lNbEnreg,DEVIODBPARAMCANAL *stParamCanal, BOOL bRun);
long DevIODBTRCreateCarte(long lIndice,long lNbEnreg, DEVIODBCARTE *stCarte, BOOL bRun);
long DevIODBTRCreateCanal(long lIndice,long lNbEnreg,DEVIODBCANAL *stCanal, BOOL bRun);
long DevIODBTRCreateInterfEq(long lIndice, long lNbEnreg,DEVIODBINTERFEQ *stInterfEq, BOOL bRun);
long DevIODBTRCreateEq(long lIndice, long lNbEnreg,DEVIODBEQ *stEq, BOOL bRun);
long DevIODBTRUpdateBloc(long lIndice, DEVIODBBLOC *stBloc);
long DevIODBTRUpdateBlocSingle (long lIndice, DEVIODBBLOC *stBloc, long lNbElt, DEVIODBBLOCELEMENT *stElement);
long DevIODBTRCreateDonnees(long lIndice, long lNbEnreg,DEVIODBDONNEES *stDonnees, BOOL bRun);
long DevIODBTRCreateVarLog(long lIndice, long lNbEnreg,DEVIODBVARLOG *stVarLog);
long DevIODBTRCreateVarPhy(long lIndice, long lNbEnreg,DEVIODBVARPHY *stVarPhy);
long DevIODBTRCreateVarCpt(long lIndice, long lNbEnreg,DEVIODBVARCPT *stVarCpt);
long DevIODBTRCreateVarChrono(long lIndice, long lNbEnreg, DEVIODBVARCHRONO *stVarChrono);
long DevIODBTRCreateFichier(long lIndice, long lNbEnreg,  DEVIODBFICHIER *stFichier, BOOL bRun);
long DevIODBTRCreateDatation(long lIndice, long lNbEnreg, DEVIODBDATATION *stDatation, BOOL bRun);
long DevIODBTRCreateHisto(long lIndice, long lNbEnreg, DEVIODBHISTO *stHisto, BOOL bRun);
long DevIODBTRCreateRoutage(long lIndice,DEVIODBLINK *stRoutage);
long DevIODBTRCreateInhibe(long lIndice,DEVIODBLINK *stInhibe);
long DevIODBTRCreateDico(long lIndice, long lNbEnreg, DEVIODBDICO *stDico);
long DevIODBTRCreateTabMemDonnees();
long DevIODBTRCreateTaches(long lIndice,long lNbEnreg,DEVIODBTACHE *stTaches);
long DevIODBTRCreateUF(long lIndice,long lNbEnreg,DEVIODBUF *stUF);
long DevIODBTRCreateLnkUF(long lIndice,DEVIODBLINK *stLnkUF);
long DevIODBTRCreateContext(long lIndice,long lNbEnreg,DEVIODBCONTEXT *stContext);
long DevIODBTRCreateLnkContext(long lIndice,DEVIODBLINK *stLnkContext);
long DevIODBTRCreateLnkTask(long lIndice, DEVIODBLINK *stLnkTask);
long DevIODBTRCreateFicSnmp(long lIndice,DEVIODBSNMP *stSnmp);

BOOL ConvertStringVB_2_C(BSTR BstrChaineVB, PCHAR pszChaineC);

long DevIODBTRCreateDescription(long lIndice, long lNbEnreg,DEVIODBDESCRIPTION *stDescription);

// prototypes des fct export en C
extern DEVIODB  long DevIODBCTRInitConfiguration(LPSTR pszRepConf);
extern DEVIODB  BOOL DevIODBCTRDebutProg(DEVIODBDEMARRET *stDem);
extern DEVIODB  BOOL DevIODBCTRFinProg();
extern DEVIODB  long DevIODBCTRCreateInterfCanal(long lIndice,long lNbEnreg,DEVIODBINTERFCANAL *stInterfCanal);
extern DEVIODB  long DevIODBCTRCreateParamCanal(long lIndice,long lNbEnreg,DEVIODBPARAMCANAL *stParamCanal);
extern DEVIODB  long DevIODBCTRCreateCarte(long lIndice,long lNbEnreg, DEVIODBCARTE *stCarte);
extern DEVIODB  long DevIODBCTRCreateCanal(long lIndice,long lNbEnreg,DEVIODBCANAL *stCanal);
extern DEVIODB  long DevIODBCTRCreateInterfEq(long lIndice, long lNbEnreg,DEVIODBINTERFEQ *stInterfEq);
extern DEVIODB  long DevIODBCTRCreateEq(long lIndice, long lNbEnreg,DEVIODBEQ *stEq);
extern DEVIODB  long DevIODBCTRUpdateBloc(long lIndice, DEVIODBBLOC *stBloc);
extern DEVIODB	long DevIODBCTRUpdateBlocSingle (long lIndice, DEVIODBBLOC *stBloc, long lNbElt, DEVIODBBLOCELEMENT *stElement);
extern DEVIODB  long DevIODBCTRCreateDonnees(long lIndice, long lNbEnreg,DEVIODBDONNEES *stDonnees);
extern DEVIODB  long DevIODBCTRCreateVarLog(long lIndice, long lNbEnreg,DEVIODBVARLOG *stVarLog);
extern DEVIODB  long DevIODBCTRCreateVarAlarm( long lIndice, long lNbEnreg, DEVIODBVARALARM *sVB );
extern DEVIODB  long DevIODBCTRCreateVarPhy(long lIndice, long lNbEnreg,DEVIODBVARPHY *stVarPhy);
extern DEVIODB  long DevIODBCTRCreateVarCpt(long lIndice, long lNbEnreg,DEVIODBVARCPT *stVarCpt);
extern DEVIODB  long DevIODBCTRCreateVarChrono(long lIndice, long lNbEnreg, DEVIODBVARCHRONO *stVarChrono);
extern DEVIODB  long DevIODBCTRCreateFichier(long lIndice, long lNbEnreg,  DEVIODBFICHIER *stFichier);
extern DEVIODB  long DevIODBCTRCreateDatation(long lIndice, long lNbEnreg, DEVIODBDATATION *stDatation);
extern DEVIODB  long DevIODBCTRCreateHisto(long lIndice, long lNbEnreg, DEVIODBHISTO *stHisto);
extern DEVIODB  long DevIODBCTRCreateRoutage(long lIndice,DEVIODBLINK *stRoutage);
extern DEVIODB  long DevIODBCTRCreateInhibe(long lIndice,DEVIODBLINK *stInhibe);
extern DEVIODB  long DevIODBCTRCreateDico(long lIndice, long lNbEnreg, DEVIODBDICO *stDico);
extern DEVIODB  long DevIODBCTRCreateTabMemDonnees();
extern DEVIODB  void DevIODBCTRDeleteTabMemDonnees();
extern DEVIODB  long DevIODBCTRCreateTabFicDonnees(DEVIODBDICO *stDico, BOOL bPremier, LPSTR pszFic);
extern DEVIODB  long DevIODBCTRModifTabFicDonnees(LPSTR pszOldMnemo, LPSTR pszNewMnemo, int iTypeDonnees,LPSTR pszFic);
extern DEVIODB  long DevIODBCTRModifTabFicEqDonnees(LPSTR pszOldMnemo, LPSTR pszNewMnemo,LPSTR pszFic);
extern DEVIODB  long DevIODBCTRVerifFormule(LPSTR pszFormule);
extern DEVIODB  long DevIODBCTRCreateVarFicPseudo(LPSTR pszNomVar,LPSTR pszEquation1,LPSTR pszEquation2,LPSTR pszCheminFic,BOOL bDeuxEquations);
extern DEVIODB  long DevIODBCTRCreateScriptPseudo(LPSTR pszNomFicScript);

extern DEVIODB  long DevIODBCTRGetVersion(int * piVersion);
extern DEVIODB  long DevIODBCTRGetRevision(int * piRevision );
extern DEVIODB  long DevIODBCTRGetIDAPI(LPSTR pszID, LPSTR pszPack);
extern DEVIODB  long DevIODBCTRCreateTaches(long lIndice,long lNbEnreg,DEVIODBTACHE *stTaches);
extern DEVIODB  long DevIODBCTRCreateScript(DEVIODBSCRIPT *stScript);
extern DEVIODB  long DevIODBCTRCreateUF(long lIndice,long lNbEnreg,DEVIODBUF *stUF);
extern DEVIODB  long DevIODBCTRCreateLnkUF(long lIndice,DEVIODBLINK *stLnkUF);
extern DEVIODB  long DevIODBCTRCreateContext(long lIndice,long lNbEnreg,DEVIODBCONTEXT *stContext);
extern DEVIODB  long DevIODBCTRCreateLnkContext(long lIndice, DEVIODBLINK *stLnkContext);
extern DEVIODB  long DevIODBCTRCreateLnkTask(long lIndice, DEVIODBLINK *stLnkTask);
extern DEVIODB  long DevIODBCTRCreateInterpolation(DEVIODBINTERPOLATION *stInterpolation);
extern DEVIODB  long DevIODBCTRCreateAbaque(DEVIODBABAQUE *stAbaque);
extern DEVIODB  long DevIODBCTRCreateFicSnmp(long lIndice,DEVIODBSNMP *stSnmp);
extern DEVIODB  long DevIODBCTRCreateDescription(long lIndice, long lNbEnreg, DEVIODBDESCRIPTION *stDescription);

extern DEVIODB  long DevIODBCTRCreateLnkHisto( long lNumber, DEVIODBLINKHISTO *sLinkVB );
extern DEVIODB  long DevIODBCTRCreateConnection( long lNumber, DEVIODBCONNECTION *sLinkVB );
extern DEVIODB  long DevIODBCTRCreateAcquisition( long lNumber, DEVIODBLINK *sLinkVB );

extern DEVIODB long DevioDBCRecoveryIndexes();


#endif // _DEVIODB_H