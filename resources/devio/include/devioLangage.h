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

#ifndef _LANGAGE_H
	#define _LANGAGE_H

#include "DevIO.h"

#if !defined(_LANGAGE_)
	#ifdef _LANGAGE_DLL
		#define LANGAGE
	#else
		#define LANGAGE __declspec(dllimport)
		// Foonction importées
	#endif
#else
	#define LANGAGE __declspec(dllexport)
	// Fonction exportées
#endif

//@@ F.D 21/05/02 : Ajout pour le compilateur
#if !defined(_COMPILE_)
	#ifdef _COMPILE_DLL
		#define COMPILE
	#else
		#define COMPILE __declspec(dllimport)
		// Foonction importées
	#endif
#else
	#define COMPILE __declspec(dllexport)
	// Fonction exportées
#endif

/****************************************************************************
 *                  Liste des Includes                                      *
/****************************************************************************/
#define STRUCT_ES //bool rechargement des structures E/S

/****************************************************************************
 *					Liste des Definitions									*
 ****************************************************************************/
enum _ErrCode{
 	OK	=0,							// 0 pas d'erreur
	ERR_ITP_NOK,					// erreur...
	ERR_ITP,					// ERREUR DANS LE PSEUDO CODE (formule
								// ou programme
	ERR_ITP_FCT,				// instruction inconnue
	ERR_ITP_DATA,				// donnée inconnue.
	ERR_ITP_STACK_PROG,			// pile programme déborde
	ERR_ITP_STACK_DATA,			// 50 pile des données déborde
	ERR_ITP_FCT_ILLEGALE,		// la fonction ne peut être appliquée
								// à la donnée courante.
	ERR_ITP_MATH,				// division par zéro, log illégal...

	ERR_ITP_INCONNU,				// L'entité mise en jeu est introuvable.
	ERR_ITP_FCT_INCONNUE,			// la fonction demandée n'existe pas.

	ERR_ITP_MAX				
	};

//*************************************************************************
// structure spécifiant les paramètres et fonctions propres à l'application
// qui intègre l'interpréteur


typedef time_t	 HORO,*PHORO;	// horodatage Time_T en secondes
typedef ULONG    ETAT,*PETAT;	// Etat d'une E/S ou Variable
 
#ifndef PDOUBLE
typedef double   DOUBLE,*PDOUBLE;   // valeur flottante
#endif

#define MAX_DATA_MESG				1024

typedef	struct _HORO_EQ{
	HORO		Horo;			// horodatage Time_T en secondes
	USHORT		usMs;			// milli secondes dans la seconde
	}HORO_EQ, *PHORO_EQ;

typedef struct _VALEUR{				// union sur les valeurs d'une entité
	DOUBLE	d;						// valeur de tout type TOR,ANA...
	DOUBLE  adTotalisation[DEVIO_MAX_HOURS];// pour chronos et compteurs
	USHORT  usLen;					// longueur des messages
	UCHAR	auchData[MAX_DATA_MESG+1];// données des messages
	ETAT	usEtat;
	HORO_EQ	ulHoro;
	USHORT	usTypeData;
	PCHAR	pvDataArray;
	}VALEUR, *PVALEUR;

// élément de la pile de données
#define MAX_CAR_SYMBOLE		50

typedef struct _ItpEltStack{
	USHORT						usType;		// type de l'élément empilé ITP_DATA_HANDLE, HORO, SYMBOLE
	_DEVIO_OBJECT_HANDLE		Handle;		// HANDLE d'une entité
	CHAR						pszSymbole[MAX_CAR_SYMBOLE+1];
	VALEUR						Valeur;		// valeur empilée.
	}ITPELTSTACK, *PITPELTSTACK;

typedef struct s_ItpCurveDot{
	DOUBLE dX ;
	DOUBLE dY ;
}_ITP_CURVE_DOT, *_PIPT_CURVE_DOT;

typedef struct s_ITP_CURVE_XY{
	USHORT				usNumberOfDots ;	// number of dots (X,Y)
	_ITP_CURVE_DOT		sDots[0];			// array of dots (X,Y) Y=FCT(X)
}_ITP_CURVE_XY, *_PITP_CURVE_XY;

typedef struct s_ITP_CURVE_Z{
	DOUBLE				dZ;
	_ITP_CURVE_XY		sCurve;
}_ITP_CURVE_Z, *_PITP_CURVE_Z;


typedef struct s_ITP_CURVE_XZY{
	USHORT usNumberOfCurves;
	_PITP_CURVE_Z	pCurveZ[0];
}_ITP_CURVE_XZY, *_PITP_CURVE_XZY;



// Définition d'une fonction "callback " pour les communication de valeurs
// d'entrées / sorties issues de l'application
typedef USHORT    (*PFCTITPGETVALHANDLE) (_DEVIO_OBJECT_HANDLE hDevioHandle, PVALEUR pValeur, PBOOL pbArray);
typedef USHORT    (*PFCTITPGETVALSYMB)	 (PSZ pszSymbole, PVALEUR pValeur);    
typedef USHORT    (*PFCTITPSETVALHANDLE) (_DEVIO_OBJECT_HANDLE hDevioHandle, VALEUR Valeur);
typedef USHORT    (*PFCTITPSETVALSYMB)	 (PSZ pszSymbole, VALEUR Valeur);  
typedef PVOID	  (*PFCTITPGETOBJECT)	 (_DEVIO_OBJECT_HANDLE hDevioHandle);    
typedef USHORT    (*PFCTITPFREEOBJECT)	 (_DEVIO_OBJECT_HANDLE hDevioHandle,PVOID pObject);    
typedef USHORT	  (*PFCTITPGETALGOSTATE) (PSZ pszAlgoName, _DEVIO_OBJECT_HANDLE hDevioHandle, PVALEUR pValeur);

//@@ F.D 21/05/02 : Pour le compilateur
typedef USHORT    (*PFCTCMPGETIDSYMB)	 (PSZ pszSymbole, _PDEVIO_ID pId);    
typedef USHORT    (*PFCTCMPDECLAREVAR)	 (_PDEVIO_ID pId);    

typedef	VOID	  (*PFCTITPSTATEHORO)	 (ITPELTSTACK Op1,ITPELTSTACK Op2,PITPELTSTACK pOp3);

// Initialisation du compilateur : on indique les fonctions utiles
// pour déclarer une nouvelle variable, pour récupérer l'ID (contenant le HANDLE) 
// d'une variable à partir de son nom (SYMBOLE).
typedef struct _CmpInit{
	PFCTCMPGETIDSYMB	pCmpFctGetIdSymb;
	PFCTCMPDECLAREVAR	pCmpFctDeclareVar; 
	}CMPINIT,*PCMPINIT;

// Initialisation de l'interpréteur : on indique les fonctions utiles
// à l'acquisition des valeurs des E/S, accessibles par HANDLE ou SYMBOLE.
// et à l'affectation des valeurs des E/S, accessibles par HANDLE ou SYMBOLE.
typedef struct _ItpInit{
	PFCTITPGETVALHANDLE	pItpFctGetValHandle;
	PFCTITPGETVALSYMB	pItpFctGetValSymb;
	PFCTITPSETVALHANDLE	pItpFctSetValHandle;
	PFCTITPSETVALSYMB	pItpFctSetValSymb;
	PFCTITPGETOBJECT	pItpGetObject;
	PFCTITPFREEOBJECT	pItpFreeObject;
	PFCTITPGETALGOSTATE	pItpGetAlgoState;
	}ITPINIT,*PITPINIT;



// Fonction qui compile un programme 
// structure d'init + repertoire et nom d'un programme en paramètre
extern COMPILE USHORT	CmpProgram(CMPINIT , PCHAR);
// Fonction qui compile une instruction
extern COMPILE USHORT	CmpInstruction(CMPINIT, PCHAR, PCHAR*, 
									   PCHAR*, PCHAR);

// Fonction d'initialisation de l'interpréteur
extern LANGAGE USHORT	ItpInitialisation(ITPINIT);
// Fonction qui calcule une équation
extern LANGAGE USHORT	ItpExpression(PVALEUR,PCHAR);
// Fonction qui tous les handles utilisés
extern LANGAGE BOOL		ItpFindHandle(_PDEVIO_OBJECT_HANDLE pHandle, PCHAR achPseudoCode, PCHAR* ppContinuation);
// Fonction qui teste si un handle est utilisé
extern LANGAGE USHORT	ItpHasHandle(_DEVIO_OBJECT_HANDLE handle, PCHAR achPseudoCode);
//Fonction qui lance l'interprétation du programme chargé (par ItpLoadPseudo)
extern LANGAGE USHORT	ItpProgram(VOID);
//Fonction qui lance l'interprétation d'une Instruction
extern LANGAGE USHORT	ItpInstruction(PCHAR achPseudoCode	);

// place un sémaphore sur l'interpréteur
extern LANGAGE USHORT	ItpStart(PCHAR);
//active l'interpréteur
extern LANGAGE USHORT	ItpEveil(VOID);
// chargement en mémoire du pseudo-code
extern LANGAGE USHORT	ItpLoadPseudo(PCHAR);
// arret de l'interpréteur
extern LANGAGE VOID		ItpStop(VOID);

// Fonction qui permet de préciser la fonction à utiliser pour faire 
// suivre les états et les horodatages (entre 2 opérandes)
extern LANGAGE USHORT	ItpSetFctStateHoro (PFCTITPSTATEHORO);

#endif // _LANGAGE_H