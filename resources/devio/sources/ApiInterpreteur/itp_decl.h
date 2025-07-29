//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 01 69 18 73 00				                  |
//                      Fax:   01 69 07 85 53					              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000							  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//														                      |
//                                                                            |
//  Filename    : Langage.h													  |
//  Date        : 2000-2001                                                   |
//  Author      : Y.GERARD													  |
//                                                                            |
//  Description : Fichier de gestion de l'interpréteur						  | 
//                                                                            |
//-----------------------------------------------------------------------------

// taille d'une instruction (2 caractères)
#define ITP_LEN_INSTRUCTION_PSEUDO_CODE	 2
#define ITP_CODE_SEP					"|"
#define ITP_CODE_CAR_SEP				'|'
#define ITP_CODE_SEP_HEURE				":"
#define ITP_CODE_SEP_DATE				"/"
#define ITP_CODE_SEP_CONST				","
#define ITP_CODE_ESPACE					" "

#define INFO_8	8		// pour codage GRAY
#define INFO_16	16
#define INFO_32 32

#define LSB		1		// pour extraction d'un mot de 16 bits dans un mot de 32
#define MSB		2

// longueur max du pseudo code  ASCII de la formule.			
#define ITP_LEN_PSEUDO_FORMULE		4096
// longeur maxi du pseudo code d'un programme utilisateur.
#define ITP_LEN_PSEUDO_PROG			65535

// type de données empilables par l'interpréteur.
enum _enumItpData{
	ITP_DATA_HANDLE,			// Identifiant HANDLE d'un double
	ITP_DATA_HANDLE_MSG,		// Identifiant HANDLE d'un message
	ITP_DATA_VAL,				// valeur calculée double
	ITP_DATA_MSG,				// message
	ITP_DATA_HORO,				// temps écoulé en seconde
	ITP_DATA_SYMBOLE,			// symbole ASCII de donnée double
	ITP_DATA_SYMBOLE_MSG,		// symbole ASCII de donnée
	ITP_DATA_HANDLE_ARRAY,		// Identifiant HANDLE d'un array
	ITP_DATA_ARRAY,				// array
	};

// constantes empilables.
enum enumItpConstante{
	HSYS,	 // Heure système	secondes dans la journée	   
	DSYS,	 // Date système	secondes écoulées depuis le 1/1/70 ou 1/1/80 (TimeT),
	 	     // jusqu'au début du jour.
	JSYS	 // Jour système	Dimanche = 0 ..Lundi = 1 , ...
	};

typedef struct _Trace{
		VALEUR Fichier;	//nom du fichier
		VALEUR Message;	//message à afficher
		VALEUR Valeur;	//Valeur
	}  ITPTRACE,*PITPTRACE;


// résultats d'élaboration: valeur/etat/horodatage, renseignés 
// au fil de l'eau de l'interprétation.
typedef struct _ItpResult{
	HORO_EQ		HoroEq;	// horodatage EQUIPEMENT le plus récent des opérandes
	VALEUR		Valeur;	// Valeur élaborée
	ETAT		Etat;	// Etat résultant des états des opérandes.
	}ITPRESULT;

// pointeur de pseudo code.
typedef PCHAR PITPPROG ;

// résultats d'élaboration: valeur/etat/horodatage, renseignés 
// au fil de l'eau de l'interprétation.
extern ITPRESULT ItpResultat;

// pile de données pour l'interprétation.
#define ITP_MAX_ELTS_STACK	256
extern ITPELTSTACK	ItpStack[ITP_MAX_ELTS_STACK];	

// nombre de caractères pris au maximum pour la trace d'une instruction..
#define ITP_TRACE_SEUIL		50

// *********************************** SENSEURS ************************************
// Structure des variables élaborées
// Type de senseurs
enum{
	TYPE_LOGIQUE,
	TYPE_PHYSIQUE,
	TYPE_NUMERIQUE,
	TYPE_CHRONO,
	TYPE_CUMUL,
	TYPE_COMPTEUR
	};

typedef struct _Senseurs	// senseurs logiques et physiques
{
	_DEVIO_OBJECT_HANDLE	Handle;
	DOUBLE					dVal;
	DOUBLE					dValAnc;
}SENSEURS, *PSENSEURS;

enum enumItpTot{
	ITP_C_MN,					// minutes
	ITP_C_HR,					// heures
	ITP_C_JR,					// jour
	ITP_C_SM,					// semaine
	ITP_C_MO,					// mois
	ITP_C_AN,					// année
	ITP_C_GN,					// général
	ITP_C_MAX_TOT				
	};

typedef struct _Totalisateurs{ // senseurs totalisateurs cumul, chronomètre et compteurs
	_DEVIO_OBJECT_HANDLE	Handle;
	DOUBLE					dVal;
	DOUBLE					dValAnc;
	DOUBLE					dTotalisateur[ITP_C_MAX_TOT];
	}TOTALISATEURS,*PTOTALISATEURS;

// Tables pour les VARIABLES élaborées
#define ITP_MAX_VARIABLES		65535

extern LANGAGE SENSEURS			ItpTableLog[ITP_MAX_VARIABLES];
extern LANGAGE SENSEURS			ItpTablePhy[ITP_MAX_VARIABLES];
extern LANGAGE TOTALISATEURS	ItpTableChr[ITP_MAX_VARIABLES];
extern LANGAGE TOTALISATEURS	ItpTableCum[ITP_MAX_VARIABLES];
extern LANGAGE TOTALISATEURS	ItpTableComp[ITP_MAX_VARIABLES];


// pointeur de pile courant
extern PITPELTSTACK	pItpStack;

// pointeur sur le pseudo code d'un programme.
extern PITPPROG	pItpProg;	
// pointeur sur le pseudo code ASCII, courant.
extern PITPPROG	pItpProgAscii;

// élément utilisé au fil de l'eau de l'interprétation
extern ITPELTSTACK	ItpEltStack;

extern ULONG HdlTrc ;

// pour trace des codes pseudocode analysés....
#define MAX_ITP_TRACE		4096
extern CHAR	achItpBufTrace[MAX_ITP_TRACE];

extern VOID ItpTracer(PSZ pszFormat,...);
extern VOID ItpEffaceTrace(PCHAR);
// instruction internes.
extern USHORT ItpPush(PITPELTSTACK);
extern USHORT ItpPop(PITPELTSTACK);
extern VOID ItpStateHoro2Ope(ITPELTSTACK,ITPELTSTACK,PITPELTSTACK);
extern VOID ItpRelease(PITPELTSTACK);

// fonctions associées aux instructions pseudo code.
extern	USHORT ItpNulle(VOID);
extern	USHORT ItpDebut(VOID);
extern	USHORT ItpFin(VOID);
extern	USHORT ItpConstPush(VOID);
extern	USHORT ItpSymbPush(VOID);
extern	USHORT ItpHandlePush(VOID);
extern	USHORT ItpVarPush(VOID);
extern	USHORT ItpEvalHandle(VOID);
extern	USHORT ItpEvalSymb(VOID);
extern	USHORT ItpAdd(VOID);
extern	USHORT ItpSub(VOID);
extern	USHORT ItpMul(VOID);
extern	USHORT ItpDiv(VOID);
extern	USHORT ItpPow(VOID);
extern	USHORT ItpMax(VOID);
extern	USHORT ItpMin(VOID);
extern	USHORT ItpNegate(VOID);
extern	USHORT ItpSin(VOID);
extern	USHORT ItpCos(VOID);
extern	USHORT ItpAtan(VOID);
extern	USHORT ItpAcos(VOID);
extern	USHORT ItpAsin(VOID);
extern	USHORT ItpTan(VOID);
extern	USHORT ItpLog(VOID);
extern	USHORT ItpLog10(VOID);
extern	USHORT ItpExp(VOID);
extern	USHORT ItpRac(VOID);
extern	USHORT ItpAbs(VOID);
extern	USHORT ItpGray16(VOID);
extern	USHORT ItpGray32(VOID);
extern	USHORT ItpBCD16(VOID);
extern	USHORT ItpBCD32(VOID);
extern	USHORT ItpPT10016(VOID);
extern	USHORT ItpPT10032(VOID);
extern	USHORT ItpExtract_bit(VOID);
extern	USHORT ItpExtract_mot(VOID);

extern	USHORT ItpAnd(VOID);
extern	USHORT ItpOr(VOID);
extern	USHORT ItpXor(VOID);
extern	USHORT ItpBit(VOID);
extern	USHORT ItpNot(VOID);
extern	USHORT ItpLe(VOID);
extern	USHORT ItpLt(VOID);
extern	USHORT ItpGe(VOID);
extern	USHORT ItpGt(VOID);
extern	USHORT ItpEq(VOID);
extern	USHORT ItpNe(VOID);
extern	USHORT ItpAssign(VOID);

extern	USHORT ItpAdd_mes(VOID);

extern	USHORT ItpGetTime(VOID);
extern	USHORT ItpTimestamp(VOID);
extern	USHORT ItpAnnee(VOID);
extern	USHORT ItpMois(VOID);
extern	USHORT ItpJour(VOID);
extern  USHORT ItpJour_Litteral(VOID);			

extern	USHORT ItpHeure(VOID);
extern	USHORT ItpMinute(VOID);
extern	USHORT ItpSeconde(VOID);
extern  USHORT ItpSetTime(VOID);
extern  USHORT ItpHoroDate(VOID);

extern USHORT ItpRAZ(VOID);
extern USHORT ItpCCurrent(VOID);				
extern USHORT ItpCSecond(VOID);
extern USHORT ItpCMinute(VOID);
extern USHORT ItpCHour(VOID);
extern USHORT ItpCDay(VOID);
extern USHORT ItpCWeek(VOID);
extern USHORT ItpCMonth(VOID);
extern USHORT ItpCYear(VOID);
extern USHORT ItpCInfinite(VOID);

extern USHORT ItpNegate16(VOID);				

extern	USHORT ItpLire(VOID);
extern	USHORT ItpEcrire(VOID);
extern  USHORT ItpTracePush(VOID);
extern  USHORT ItpSubscript(VOID);
extern	USHORT ItpClrTrace(VOID);

extern	USHORT ItpAttribut(VOID);
		
//extern	USHORT ItpHSys(VOID);
//extern	USHORT ItpDSys(VOID);
//extern	USHORT ItpJSys(VOID);
//extern	USHORT ItpHDSys(VOID);

extern	USHORT ItpState(VOID)  ;
extern	USHORT ItpEtatAnc(VOID);
extern	USHORT ItpEtSam(VOID) ;
extern	USHORT ItpAlgoState(VOID);

extern	USHORT ItpStrPush(VOID);
extern	USHORT ItpMatch(VOID);
extern	USHORT ItpLeft(VOID);
extern	USHORT ItpRight(VOID);
extern	USHORT ItpStrEqual(VOID);
extern	USHORT ItpStrNotEqual(VOID);
extern	USHORT ItpEvalStrHandle(VOID);



extern	USHORT ItpIfCode(VOID);
extern	USHORT ItpTqCode(VOID);

extern	USHORT ItpInteger(VOID);
extern	USHORT ItpStop_Si(VOID);
extern	USHORT ItpStop_Tq(VOID);

extern	USHORT ItpValAnc(VOID);
extern	USHORT ItpValeur(VOID);

extern	USHORT ItpBCD(USHORT usTypeInfo,DOUBLE dValElec,
						PDOUBLE pdValDecode);
extern	USHORT ItpGray(USHORT usTypeInfo,DOUBLE dValElec,
						PDOUBLE pdValDecode);
extern	USHORT ItpPT100(USHORT usTypeInfo, USHORT usPT100,
						 DOUBLE dValElec,PDOUBLE pdValDecode);



//extern	PSZ ItpExtractPseudoTexte(VOID);
extern	USHORT ItpExtractPseudoConst(ITPELTSTACK *pItpElt);
extern	USHORT ItpExtractPseudoSymb(ITPELTSTACK *pItpElt);
extern	USHORT ItpExtractPseudoHandle(ITPELTSTACK *pItpElt);
extern  USHORT ItpExtractInfoVar(_DEVIO_OBJECT_HANDLE,USHORT,PVALEUR);
extern  USHORT ItpExtractInfoES(_DEVIO_OBJECT_HANDLE,USHORT,PDOUBLE);
extern	USHORT ItpExtractInfoEtat(_DEVIO_OBJECT_HANDLE,USHORT,PDOUBLE);

extern	USHORT ItpResultatElabore(VALEUR Valeur,ETAT Etat,
									HORO_EQ HoroAgt,HORO_EQ HoroEq);
extern	USHORT ItpCodeInstruction(PUSHORT pusCodeInstruction);
extern  USHORT ItpExtractTrace(PITPTRACE);


extern  USHORT ItpAttendre(VOID);

extern USHORT ItpArrondi(PDOUBLE pdVal);

extern USHORT Recherche_RC(PCHAR);

#define FIN printf("Appuyer sur une touche...\n");getch();

extern CHAR achPSEUDOCODE[MAX_PATH];	//nom du fichier contenant le code


extern ITPINIT sItpInit;	// structure d'environnement application
