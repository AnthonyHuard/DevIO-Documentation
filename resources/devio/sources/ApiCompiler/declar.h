#ifndef _DECLARE_H
	#define _DECLARE_H

#include <conio.h>

#define _COMPILE_
#include "DevIOLangage.h"

#if (_MSC_VER >= 1600)
#define fileno _fileno
#define strdup _strdup
#endif

extern INT yyerror(PCHAR);
extern INT yylex(VOID);

#define VARMAX	2000//nombre de variables maximales
#define NBRE_INS_MAX 4096
#define FIN printf("Appuyer sur une touche...\n");getch();

CHAR pcAutorisation[20];//variable permettant l'enregistrement d'une variable
USHORT	 usTypeDeclare;

INT		ERREUR;//ERREUR=1-> erreur, ERREUR=0->pas erreur

#define NOM_FIC_PROG_TEMP "DEVIOCOMP.PGM"

extern CHAR achPSEUDOCODE[MAX_PATH];	//nom du fichier contenant le pseudo-code
extern CHAR achCODE[MAX_PATH];	//nom du fichier contenant le code

extern CMPINIT StructInit;


#define	MAX_BUFF_PSEUDO		3096
extern CHAR	szBufferPseudoCode[MAX_BUFF_PSEUDO];
#define	MAX_BUFF_ERREUR		3096
extern CHAR    szBufferErreur[MAX_BUFF_ERREUR];


INT iNumligne; //numero de la ligne du fichier lu
INT iNbreErreur;	//nombre d'erreur constatée

#ifndef OK
#define OK 0
#endif

#ifndef NOK
#define NOK 1
#endif

INT iVarLog;		//Nombre de variable logique
INT iVarPhys;		//Nombre de variable physique
INT iVarNum;		//Nombre de variable numerique
INT iVarChrono;		//Nombre de variable chono
INT iVarCumul;		//Nombre de variable cumul
INT iVarComp;		//Nombre de variable compteur
INT iVarMes;		//Nombre de variable message

#define Type_PROGRAMME 0
#ifndef Type_LOGIQUE
#define Type_LOGIQUE	1
#define Type_PHYSIQUE	2
#define Type_NUMERIQUE	3
#define Type_CHRONO		4
#define Type_CUMUL		5	
#define Type_COMPTEUR	6
#define Type_MESSAGE	7
#endif

typedef USHORT TYPE;


#define SEPARATEUR_INSTRUCTIONS	";"

// Quelques mot clef du langage
#define MC_IF		"IF"
#define MC_THEN		"THEN"
#define MC_ELSE		"ELSE"
#define MC_ENDIF	"ENDIF"
#define MC_WHILE	"WHILE"
#define MC_DO		"DO"
#define MC_ENDWHILE	"ENDWHILE"

extern DOUBLE Extrait_Nombre_Hexa		(PCHAR);
extern DOUBLE CplExtrait_Nombre_Hexa	(PCHAR);
extern VOID	  CplExtract_Mot			(VOID);

extern VOID CplDeclareVar	(_DEVIO_ID);
extern VOID CplAssignVar	(_DEVIO_ID);
extern VOID CplEvalVar		(_DEVIO_ID);

extern VOID CplConstNombre	(DOUBLE);

extern VOID CplAdd(VOID);
extern VOID CplSub(VOID);
extern VOID CplMul(VOID);
extern VOID CplDiv(VOID);
extern VOID CplRacine();
extern VOID CplCos();
extern VOID CplSin();
extern VOID CplTan();
extern VOID CplAcos();
extern VOID CplAsin();
extern VOID CplAtan();
extern VOID CplLog();
extern VOID CplLog10();
extern VOID CplExp();
extern VOID CplAbs();
extern VOID CplPuis();

extern VOID CplAddMes(VOID);

extern VOID CplMoins();
extern VOID CplMax();
extern VOID CplMin();

extern VOID CplEq(VOID);
extern VOID CplGe(VOID);
extern VOID CplGt(VOID);
extern VOID CplLe(VOID);
extern VOID CplLt(VOID);
extern VOID CplNe(VOID);

extern VOID CplET(VOID);
extern VOID CplOU(VOID);
extern VOID CplComplement(VOID);

extern VOID CplConstLog	(USHORT);
extern VOID CplAnd		(VOID);
extern VOID CplOr		(VOID);
extern VOID CplXor		(VOID);
extern VOID CplNot		(VOID);

extern VOID CplFin(VOID);

extern VOID CplTrace(PSZ pszFormat,...);
extern VOID CplClrTrace(VOID);
extern VOID CplErreur(PSZ pszFormat,...);
extern PCHAR CplExtrait_message(PCHAR);
extern VOID CplMessage(PCHAR);
extern VOID CplEcrire_Message(VOID);

extern USHORT Modif(VOID);
extern USHORT Decalage(PCHAR);
extern USHORT Changer_Code(PCHAR);
extern USHORT InsertionNbreLigne(VOID);

extern VOID CplLSB();
extern VOID CplMSB();

extern VOID CplGettime(VOID);
extern VOID CplAnnee(VOID);
extern VOID CplMois(VOID);
extern VOID CplJour(VOID);
extern VOID CplHeure(VOID);
extern VOID CplMinute(VOID);
extern VOID CplSeconde(VOID);
extern VOID CplAttendre(VOID);
extern VOID CplHorodate(VOID);
extern VOID CplJourJ(VOID);

extern VOID CplGRAY16(VOID);
extern VOID CplBCD16(VOID);
extern VOID CplPT10016(VOID);

extern VOID CplGRAY32(VOID);
extern VOID CplBCD32(VOID);
extern VOID CplPT10032(VOID);
extern VOID CplSIGNED16(VOID);

extern VOID CplExtract_Bit(VOID);

extern VOID CplVar_ES	(_DEVIO_ID);
extern VOID CplLire		(VOID);
extern VOID CplEcrire	(VOID);
extern VOID CplState	(VOID);
extern VOID CplDating	(VOID);
extern VOID CplAlgoState(VOID);


extern VOID CplRaz				();
extern VOID CplCCurrent			();
extern VOID CplCSecond			();
extern VOID CplCMinute			();
extern VOID CplCHour			();
extern VOID CplCDay				();
extern VOID CplCWeek			();
extern VOID CplCMonth			();
extern VOID CplCYear			();
extern VOID CplCInfinite		();


#endif // _DECLARE_H
