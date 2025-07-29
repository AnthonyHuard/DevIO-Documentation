/*****************************************************************************/
/*                                                                           */
/* Sujet    : Interpréteur pour le serveur OPC                               */
/*                                                                           */
/* Language : C			                                                     */
/*                                                                           */
/* Date     : Juin 2000                                                      */
/*                                                                           */
/*****************************************************************************/

#include <windows.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define _LANGAGE_
#include "DevioLangage.h"
#include "Itp_decl.h"		// Include interpréteur de programme

#include "servren.h"
#include "serv.h"

 // résultats d'élaboration: valeur/etat/horodatage, renseignés 
// au fil de l'eau de l'interprétation.
ITPRESULT ItpResultat;

// pour trace des codes analysés.
CHAR achItpBufTrace[MAX_ITP_TRACE];

// pile de données pour l'interprétation.
ITPELTSTACK	ItpStack[ITP_MAX_ELTS_STACK];	

// pointeur de pile courant
PITPELTSTACK pItpStack;

// pointeur sur le pseudo code ASCII, courant.
PITPPROG	pItpProgAscii;
// pointeur sur le début de pseudo_code	
PITPPROG 	achItpPseudoCode;
// longueur du pseudo code.
USHORT		usItpLenPseudoCode; 

USHORT		usItpBufferMsgIndexe;
//pseudo code ASCII de la formule d'élaboration.
CHAR achPseudoCode[ITP_LEN_PSEUDO_FORMULE];


ITPINIT sItpInit;	// structure d'environnement application

PFCTITPSTATEHORO pFctStateHoro;

VALEUR	CurrentValue;

// valeur min et max des codes des instructions programmes et formules
#define	ITP_MIN_CODE_INSTRUCTION	0
#define	ITP_MAX_CODE_INSTRUCTION	150

// fonctions associées aux codes instructions des pseudo codes.
#define	ITP_FINPROG		150	// instruction fin de programme

#define ITP_STOP_SI		91	// instruction STOP des SI.ALORS..SINON..	
#define ITP_STOP_TQ		93	// instruction STOP des FAIRE TANTQUE...	

#define ITP_STATE_OK	0	// pas d'état en erreur dans les opérandes

// définition des fonctions associées aux codes instruction
typedef USHORT (*ITPFCT)(VOID);
/*
#define MAX_CAR_INSTRUCTION 20
typedef struct _ItpFct{
	ITPFCT		pFctC
	//CHAR		chInstruction[MAX_CAR_INSTRUCTION+1]
	}SITPFCT,*PITPFCT;
*/
ITPFCT pItpFct[ITP_MAX_CODE_INSTRUCTION + 1] = {		// Instructions:
	ItpConstPush,				//  0	
	ItpHandlePush,				//  1
	ItpSymbPush,				//	2
	ItpEvalHandle,				//  3	
	ItpEvalSymb,				//  4	
	ItpAssign,					//  5	
   	ItpTracePush,				//  6	
	ItpSubscript,				//  7	
	ItpNulle,					//  	
	ItpNulle,					//  	
	
	ItpNot,						//  10	
	ItpNegate,					//  11					
	ItpNegate16,				//  12
	ItpAbs,						//  13
	ItpInteger,					//  14
	ItpNulle,					//  	
	ItpNulle,					//  	
	ItpNulle,					//  	
	ItpNulle,					//  	
	ItpNulle,					//  	
			
	ItpAcos,					//	20
	ItpAsin,					//  21
	ItpAtan,					//  22
	ItpCos,						//  23
	ItpSin,						//  24
	ItpTan,						//  25
	ItpNulle,					//  	
	ItpNulle,					//  	
	ItpNulle,					//  	
	ItpNulle,					//  	
	
	ItpAdd,						//	30
	ItpSub,						//  31
	ItpDiv,						//  32
	ItpMul,						//	33
	ItpNulle,					//  	
	ItpNulle,					//  	
	ItpNulle,					//  	
	ItpNulle,					//  	
	ItpNulle,					//  	
	ItpNulle,					//  	

	ItpExp,						//  40
	ItpPow,						//  41
	ItpRac,						//  42
	ItpLog,						//  43
	ItpLog10,					//  44
	ItpNulle,					//  	
	ItpNulle,					//  	
	ItpNulle,					//  	
	ItpNulle,					//  	
	ItpNulle,					//  	
	
	ItpAnd,						//  50
	ItpOr,						//  51
	ItpXor,						//  52
	ItpBit,						//  53	
	ItpNulle,					//  	
	ItpNulle,					//  	
	ItpNulle,					//  	
	ItpNulle,					//  	
	ItpNulle,					//  	
	ItpNulle,					//  	

	ItpBCD16,					//  60
	ItpBCD32,					//  61
	ItpPT10016,					//  62
	ItpPT10032,					//  63
	ItpGray16,					//  64
	ItpGray32,					//  65
	ItpNulle,					//  	
	ItpNulle,					//  	
	ItpNulle,					//  	
	ItpNulle,					//  	

	ItpEq,						//  70
	ItpGe,						//  71
	ItpGt,						//  72
	ItpLe,						//  73
	ItpLt,						//  74
	ItpNe,						//  75
	ItpMax,						//  76
	ItpMin,						//  77
	ItpNulle,					//  	
	ItpNulle,					//  	

	ItpHoroDate,				//  80
	ItpAnnee,					//  81
	ItpMois,					//  82
	ItpJour,					//  83
	ItpHeure,					//  84
	ItpMinute,					//  85
	ItpSeconde,					//  86
	ItpNulle,					//  	
	ItpTimestamp,				//  88	
	ItpGetTime,					//  89	

	ItpIfCode,					//  90
	ItpStop_Si,					//  91
	ItpTqCode,					//  	
	ItpStop_Tq,					//  	
	ItpNulle,					//  	
	ItpNulle,					//  	
	ItpNulle,					//  	
	ItpNulle,					//  	
	ItpNulle,					//  	
	ItpNulle,					//  99	
	
	ItpLire,					//  100
	ItpEcrire,					//  101
	ItpState,					//  102	
	ItpAdd_mes,					//  103	
	ItpClrTrace,				//  104	
	ItpNulle,					//  105	
	ItpAlgoState,				//  106 	
	ItpNulle,					//  	
	ItpNulle,					//  	
	ItpNulle,					//  109	

	ItpRAZ,						//  110   // Counters, Chronos
	ItpCCurrent,				//  111
	ItpCSecond,					//  	
	ItpCMinute,					//  	
	ItpCHour,					//  	
	ItpCDay,					//  	
	ItpCWeek,					//  	
	ItpCMonth,					//  	
	ItpCYear,					//  	
	ItpCInfinite,				//  119	

	ItpStrPush,					//  120	
	ItpMatch,					//  121
	ItpLeft,					//  
	ItpRight,					//  	
	ItpStrEqual,				//  	
	ItpStrNotEqual,				//  	
	ItpEvalStrHandle,			//  	
	ItpNulle,					//  	
	ItpNulle,					//  	
	ItpNulle,					//  129	

	ItpNulle,					//  130
	ItpNulle,					//  131
	ItpNulle,					//  	
	ItpNulle,					//  	
	ItpNulle,					//  	
	ItpNulle,					//  	
	ItpNulle,					//  	
	ItpNulle,					//  	
	ItpNulle,					//  	
	ItpNulle,					//  139	

	ItpNulle,					//  140
	ItpNulle,					//  141
	ItpNulle,					//  	
	ItpNulle,					//  	
	ItpNulle,					//  	
	ItpNulle,					//  	
	ItpNulle,					//  	
	ItpNulle,					//  	
	ItpNulle,					//  	
	ItpNulle,					//  149	

	ItpFin,						//  150	
};

HANDLE	G_hExpressionMutex;

/****************************************************************************
 *                    Code des fonctions                                    *
 ****************************************************************************/
LANGAGE USHORT	ItpInitialisation(ITPINIT  ItpAppliInit)
{
	USHORT usErreur = OK;

	// mémoriser les points d'entrée de l'application.
	sItpInit = ItpAppliInit ;

	// Fonction permettant de faire suivre l'état et l'horodatage
	pFctStateHoro = NULL;

	// SM 04/10/04
	// Création d'un sémaphore de protection d'appel à la fonction ItpExpression
	G_hExpressionMutex = CreateMutex( NULL, FALSE, "SEM_EXPRESSION" );

	return( usErreur );
}


LANGAGE USHORT	ItpSetFctStateHoro (PFCTITPSTATEHORO pFct)
{
	USHORT usErreur = OK;

	// Fonction permettant de faire suivre l'état et l'horodatage
	pFctStateHoro = pFct;

	return( usErreur );
}

 
 /***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpInstruction								*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : 				                                        *
 *
	 L'interprétation des programmes est déclénchée sur apparition ou
	 disparition des exceptions. Le psedo code est interprété.
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *	 - OK: 						interprétation réalisée
 *   - ERR_ITP_STACK_PROG, 		débordement de pile programme
 *	 - ERR_ITP_FCT,		   		instruction inconnue
 *	 - ERR_ITP_DATA,		   	donnée inconnue.
 *	 - ERR_ITP_STACK_PROG,	   	pile programme déborde
 *	 - ERR_ITP_STACK_DATA,	   	pile des données déborde
 *	 - ERR_ITP_FCT_ILLEGALE,   	la fonction ne peut être appliquée
 *
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *                                                                          *
 *	- achPseudoCode (in): pointeur sur le pseudo code ASCII de la formule

 ****F1**********************************************************************
 * Pseudo code de la fonction                                              
 *
    Lire l'heure AGT
    	
	Par défaut, les horodatages AGT et Equipement sont initialisé à l'heure
	AGT courante.			HORO_EQ = HORO_AGT = Heure courante

	Par défaut pas d'états positionnés.	 ETAT = 0 	
	
	Le pointeur de pile est initialisé au début de la pile de données
	
	Le pointeur de porgramme est initialisé sur la première instruction
	
	On mémorise l'adresse de début du pseudo-code pour contrôle de
	dépassement du pointeur de programme.
	
	FAIRE{
		On extrait le code instruction, on le convertit en binaire.
		Le pointeur de programme est incrémenté.

		SI<l'instruction est extraite>
		ALORS{
			L'instruction est connue. On déclenche la fonction associée.
			Cette fonction retourne une éventuelle erreur.
		}FINSI

	}TANQUE<l'instruction n'est pas ITP_FINPROG)> ET 
			<il n'y a pas d'erreur d'intreprétation>
			
	Retourner:		
		
		Heure AGT élaborée
		Heure EQ élaborée	
		Etat élaboré
		Valeur	

	Tracer les erreurs éventuelles.
 *                                                                          *
 ****F2**********************************************************************/

LANGAGE USHORT ItpInstruction(PCHAR achPseudoCode	)
	{
	USHORT usErreur;
	USHORT usCodeInstruction;

	// on vide la trace
	strcpy(achItpBufTrace,"");
	
	// le pointeur de pile est initialisé au début de la pile de données
	pItpStack = &ItpStack[0];
	// le pointeur de porgramme est initialisé sur la première instruction
	pItpProgAscii = (PITPPROG)achPseudoCode ;
	// on mémorise l'adresse de début du pseudo-code pour contrôle de
	// dépassement du pointeur de programme.
	achItpPseudoCode = achPseudoCode;
	usItpLenPseudoCode = ITP_LEN_PSEUDO_PROG;
	// on se place au début du buffer tampon des messages
	usItpBufferMsgIndexe = 0;

	do	
	{
		// on extrait le code instruction, converti en binaire.
		// le pointeur de programme est incrémenté.
		usErreur = ItpCodeInstruction(&usCodeInstruction);		

		if(!usErreur)
		{
			// l'instruction est connue. On déclenche la fonction associée.
			// cette fonction retourne une éventuelle erreur.
			//usErreur = pItpFct.pFctC[usCodeInstruction]();
			usErreur = pItpFct[usCodeInstruction]();
		}

	}while((usCodeInstruction != ITP_FINPROG) && (!usErreur));

	return(usErreur);
}



 /***F0**********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpExpression									*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : 				                                        *
 *
	 L'interprétation des formules est déclénchée sur apparition ou
	 disparition des exceptions. Le psedo code est interprété.
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *	 - OK: 						interprétation réalisée
 *   - ERR_ITP_STACK_PROG, 		débordement de pile programme
 *	 - ERR_ITP_FCT,		   		instruction inconnue
 *	 - ERR_ITP_DATA,		   	donnée inconnue.
 *	 - ERR_ITP_STACK_PROG,	   	pile programme déborde
 *	 - ERR_ITP_STACK_DATA,	   	pile des données déborde
 *	 - ERR_ITP_FCT_ILLEGALE,   	la fonction ne peut être appliquée
 *
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *                                                                          *
 *  - dval (in/out): valeur réelle soumise l'interpréteur en entrée
 * 					 valeur transformée après calcul en sortie
 *	- achPseudoCode (in): pointeur sur le pseudo code ASCII de la formule

 ****F1**********************************************************************/

LANGAGE USHORT ItpExpression(PVALEUR pVal,PCHAR achPseudoCode	)
{
USHORT usErreur;
ITPELTSTACK ItpEltEmpile;
USHORT usCodeInstruction;
CHAR   achPseudoCodeSeulementFin[10];

	// SM 04/10/04 Prise du sémaphore de protection
	WaitForSingleObject( G_hExpressionMutex, INFINITE );

	// correspond à une expression qui ne demande de rien faire "instruction fin" immédiate, sans
	// autre instruction
	sprintf(achPseudoCodeSeulementFin,"%u\n",ITP_FINPROG);

	if(_stricmp(achPseudoCode,achPseudoCodeSeulementFin) != 0)
	{
		// il y a une expression a calculer

		// on vide la trace
		strcpy(achItpBufTrace,"");
		

		// le pointeur de pile est initialisé au début de la pile de données
		pItpStack = &ItpStack[0];
		// le pointeur de porgramme est initialisé sur la première instruction
		pItpProgAscii = (PITPPROG)achPseudoCode ;
		// on mémorise l'adresse de début du pseudo-code pour contrôle de
		// dépassement du pointeur de programme.
		achItpPseudoCode = achPseudoCode;
		usItpLenPseudoCode = ITP_LEN_PSEUDO_PROG;
		// on se place au début du buffer tampon des messages
		usItpBufferMsgIndexe = 0;

		// On mémorise la valeur de départ
		memcpy(&CurrentValue, pVal, sizeof(VALEUR));

		//@@ F.D 28/05/02 : Il ne faut pas empiler, l'empilement du résultat 
		//@@ est fait dans la fonction qui réalise le calcul 
		/*@@
		// on empile la valeur qui est l'entrée du calcul
		ItpEltEmpile.Valeur.d = pVal->d ;
		ItpEltEmpile.usType = ITP_DATA_VAL ;
		ItpEltEmpile.Handle = 0 ;

		ItpPush(&ItpEltEmpile);
		@@*/

		do	
		{
			// on extrait le code instruction, converti en binaire.
			// le pointeur de programme est incrémenté.
			usErreur = ItpCodeInstruction(&usCodeInstruction);		

			if(!usErreur)
			{
				// l'instruction est connue. On déclenche la fonction associée.
				// cette fonction retourne une éventuelle erreur.
				//usErreur = pItpFct.pFctC[usCodeInstruction]();
				usErreur = pItpFct[usCodeInstruction]();
			}

		}while((usCodeInstruction != ITP_FINPROG) && (!usErreur));

		if(!usErreur)
		{
			// on dépile le résultat du calcul
			usErreur = ItpPop(&ItpEltEmpile) ;
			if (!usErreur)
			{
				if(ItpEltEmpile.usType == ITP_DATA_VAL)
				{
					// on affecte en sortie
					memcpy(pVal, &ItpEltEmpile.Valeur, sizeof(ItpEltEmpile.Valeur));
				}
				ItpRelease(&ItpEltEmpile) ;
			}
		}
	}
	else
	{
		// il y a aucune expression a calculer !!! ne rien faire
		usErreur = OK ;
	}

	pVal->usEtat = usErreur;

	// SM 04/10/04 Libération du sémaphore de protection
	ReleaseMutex( G_hExpressionMutex );

return(usErreur);
}

LANGAGE USHORT ItpHasHandle(_DEVIO_OBJECT_HANDLE handle, PCHAR achPseudoCode)
{
USHORT usErreur = DEVIO_NOT_FOUND;
PCHAR pItpProgAscii = achPseudoCode;
USHORT usCodeInstruction;
ULONG ulHandle;

	while (pItpProgAscii != 0 && *pItpProgAscii != '\0')
	{
		usCodeInstruction = atoi(pItpProgAscii);

		switch (usCodeInstruction)
		{
		case 1: // Push handle
			pItpProgAscii = strstr(pItpProgAscii, ITP_CODE_SEP);
			if (pItpProgAscii == 0)
				break;
			pItpProgAscii += strlen(ITP_CODE_SEP) ;	// on passe le caractère de séparation.

			ulHandle = atol(pItpProgAscii);
			pItpProgAscii = strstr(pItpProgAscii, ITP_CODE_SEP);
			if (pItpProgAscii == 0)
				break;
			pItpProgAscii += strlen(ITP_CODE_SEP) ;	// on passe le caractère de séparation.
			break;

		case 0: // Push const
		case 2: // Push Symbol
			pItpProgAscii = strstr(pItpProgAscii, ITP_CODE_SEP);
			if (pItpProgAscii == 0)
				break;
			pItpProgAscii += strlen(ITP_CODE_SEP) ;	// on passe le caractère de séparation.
			pItpProgAscii = strstr(pItpProgAscii, ITP_CODE_SEP);
			if (pItpProgAscii == 0)
				break;
			pItpProgAscii += strlen(ITP_CODE_SEP) ;	// on passe le caractère de séparation.
			break;

		default:
			pItpProgAscii = strstr(pItpProgAscii, ITP_CODE_SEP);
			if (pItpProgAscii == 0)
				break;
			pItpProgAscii += strlen(ITP_CODE_SEP) ;	// on passe le caractère de séparation.
			break;
		}

		if (handle == ulHandle || DEVIO_NO_HANDLE == ulHandle)
		{
			usErreur = DEVIO_OK;
			break;
		}
	}

return(usErreur);
}

LANGAGE BOOL ItpFindHandle(_PDEVIO_OBJECT_HANDLE pHandle, PCHAR achPseudoCode, PCHAR* ppContinuation)
{
PCHAR pItpProgAscii = *ppContinuation == 0 ? achPseudoCode : *ppContinuation;
USHORT usCodeInstruction;

	while (pItpProgAscii != 0 && *pItpProgAscii != '\0')
	{
		usCodeInstruction = atoi(pItpProgAscii);

		switch (usCodeInstruction)
		{
		case 1: // Push handle
			pItpProgAscii = strstr(pItpProgAscii, ITP_CODE_SEP);
			if (pItpProgAscii == 0)
				return FALSE;
			pItpProgAscii += strlen(ITP_CODE_SEP) ;	// on passe le caractère de séparation.

			*pHandle = atol(pItpProgAscii);
			pItpProgAscii = strstr(pItpProgAscii, ITP_CODE_SEP);
			if (pItpProgAscii == 0)
				*ppContinuation += strlen(pItpProgAscii);
			else
			{
				pItpProgAscii += strlen(ITP_CODE_SEP) ;	// on passe le caractère de séparation.
				*ppContinuation = pItpProgAscii;
			}
			return TRUE;

		case 0: // Push const
		case 2: // Push Symbol
			pItpProgAscii = strstr(pItpProgAscii, ITP_CODE_SEP);
			if (pItpProgAscii == 0)
				return FALSE;
			pItpProgAscii += strlen(ITP_CODE_SEP) ;	// on passe le caractère de séparation.
			// pas de break, on continue par default:
		default:
			pItpProgAscii = strstr(pItpProgAscii, ITP_CODE_SEP);
			if (pItpProgAscii == 0)
				return FALSE;
			pItpProgAscii += strlen(ITP_CODE_SEP) ;	// on passe le caractère de séparation.
			break;
		}
	}

	return FALSE;
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpCodeInstruction
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : 				                                        *
 *
 *	 Cette fonction extrait le code instruction du pseudo code, situé au
 *	pointeur de programme courant. L'instruction est convertie en code
 *	décimale, pour indexation dans la table des pointeurs sur les fonctions
 *  associées aux instructions.
 *
 * La fonction vérifie que le code instruction est bien dans l'intervale
 * des codes tolérés.
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - OK: instruction dépilée
 *   - ERR_ITP_STACK_PROG: débordement de pile programme
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *                                                                          *
 *	- pusCodeInstruction: (out)	Code instruction dépilé. En décimal.
 *																			*
 ****F1**********************************************************************
 * Pseudo code de la fonction                                              
 *
	On extrait et on décode l'instruction ASCII, du pseudo code:
	
	SI<le CODE est dans l'intervale des instructions>
	ALORS{
		On incrément le pinteur de programme d'une instruction
			
		SI<le pointeur de programme déborde>
		ALORS{
			On déborde la pile porgramme....
			Erreur = ERR_ITP_STACK_PROG;
		}SINON{
			Erreur = OK;
		}FINSI
	}SINON{
		L'instruction est illégale.
		Erreur = ERR_ITP_FCT;
	}FINSI

 *
 *                                                                          *
 ****F2**********************************************************************/

USHORT  ItpCodeInstruction(PUSHORT pusCodeInstruction)
	{
	USHORT usErreur;

	// la valeur de l'instruction est pointée par le pointeur de programme
	*pusCodeInstruction = atoi(pItpProgAscii);

	// on décode l'instruction ASCII

	if((*pusCodeInstruction >= ITP_MIN_CODE_INSTRUCTION) &&
		(*pusCodeInstruction <= ITP_MAX_CODE_INSTRUCTION) )
		{
		// le pointeur de programme est initialisé sur le code suivant.
		pItpProgAscii = strstr(pItpProgAscii,ITP_CODE_SEP);
		pItpProgAscii += strlen(ITP_CODE_SEP) ;	// on passe le caractère de séparation.
	
		if(pItpProgAscii >= &achItpPseudoCode[usItpLenPseudoCode])
			{
			// on déborde la pile porgramme....
			usErreur = ERR_ITP_STACK_PROG;
			}
		else
			{
			usErreur = OK;
			}
		}
	else
		{
		// l'instruction est illégale.
		usErreur = ERR_ITP_FCT;
		}

	return(usErreur);
	}


/***F0***********************************************************************
 *                                                                          *
 *   Groupe  Fonction           : SI	ALORS	SINON
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : 				                                        *
 *
	 L'interprétation des sections délimitées par les STOP_SI est déclencher
	 par le SI ALORS SINON FINSI
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *	 - OK: 						interprétation réalisée
 *   - ERR_ITP_STACK_PROG, 		débordement de pile programme
 *	 - ERR_ITP_FCT,		   		instruction inconnue
 *	 - ERR_ITP_DATA,		   	donnée inconnue.
 *	 - ERR_ITP_STACK_PROG,	   	pile programme déborde
 *	 - ERR_ITP_STACK_DATA,	   	pile des données déborde
 *	 - ERR_ITP_FCT_ILLEGALE,   	la fonction ne peut être appliquée
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *                                                                          *
 *	- pusCodeInstruction: (out)	Code instruction dépilé. En décimal.
 *																			*
 ****F1**********************************************************************
 * Pseudo code de la fonction                                              
 *
 *
 *                                                                          *
 ****F2**********************************************************************/
USHORT ItpSectionStopSi(VOID)
	{
	USHORT usErreur;
	USHORT usCodeInstruction;
	
	// on exécute les instructions de condition
	do	{
		// on extrait le code instruction, 
		// converti en binaire.
		// le pointeur de programme est incrémenté.
		usErreur = ItpCodeInstruction(&usCodeInstruction);		

		if(!usErreur)
			{
			// l'instruction est connue.
			// On déclenche la fonction associée.
			// cette fonction retourne une éventuelle erreur.
			usErreur = pItpFct[usCodeInstruction]();
			}

		}while((usCodeInstruction != ITP_STOP_SI)
				&&(usCodeInstruction != ITP_FINPROG) && (!usErreur));

	ItpTracer("FINSI\n");

	return(usErreur);
	}

///////////////////////////////////////////////////////////////////
USHORT ItpIfCode(VOID)
{
	USHORT usErreur;
	USHORT usOffsetAlors;
	USHORT usOffsetSinon;
	USHORT usOffsetFinSi;
	ITPELTSTACK	ItpElt;
	PITPPROG	pItpProg;
	USHORT		usCmpCode;
	USHORT		usEtatCondition;
	
	// si 1>2 alors VRAI sinon FAUX
	//IFCODE(43)|X|Y|Z|
	//		CONSTPUSH(12)|1,0|
	//		CONSTPUSH(12)|1,0|
	//STOP(68)|
	//		CONDITION VRAI|INSTRUCTION|
	//STOP(68)|
	//		CONDITION FAUSSE|INSTRUCTION|
	//STOP(68)|INSTRUCTION...
	// X : offeset du alors
	// Y : offset du sinon
	// Z : offset du finsi

  	ItpTracer("SI\n");

	// on mémorise le pointeur de programme courant.
	pItpProg = pItpProgAscii;

	usOffsetAlors = atoi(pItpProgAscii);

	// on décode l'instruction ASCII
	// le pointeur de programme est initialisé sur le code suivant.
	pItpProgAscii = strstr(pItpProgAscii,ITP_CODE_SEP);
	pItpProgAscii += strlen(ITP_CODE_SEP) ;	// on passe le caractère de séparation.

	usOffsetSinon = atoi(pItpProgAscii);

	// on décode l'instruction ASCII
	// le pointeur de programme est initialisé sur le code suivant.
	pItpProgAscii = strstr(pItpProgAscii,ITP_CODE_SEP);
	pItpProgAscii += strlen(ITP_CODE_SEP) ;	// on passe le caractère de séparation.

	usOffsetFinSi = atoi(pItpProgAscii);

	// on décode l'instruction ASCII
	// le pointeur de programme est initialisé sur le code suivant.
	pItpProgAscii = strstr(pItpProgAscii,ITP_CODE_SEP);
	pItpProgAscii += strlen(ITP_CODE_SEP) ;	// on passe le caractère de séparation.

	// on interprès la section des instructions de condition, terminée
	// par STOP.
	usErreur = ItpSectionStopSi();		

	if(!usErreur)
	{
		// on a trouvé le STOP qui suit la condition
		// on dépile le résultat VRAI / FAUX de la 
		//condition
		usErreur = ItpPop(&ItpElt);

		if(!usErreur)
		{
			// mémoriser l'état pour le répercuter dans la variable élaborée;
			usEtatCondition = (USHORT)ItpElt.Valeur.usEtat ;

			// On oriente le traitement
			if(ItpElt.Valeur.d == (DOUBLE)TRUE)
			{
				// la condition est  vrai, on interprete
				// le ALORS
				ItpTracer("ALORS\n");
				// on interprès la section 
				// terminée par STOP.
				usErreur = ItpSectionStopSi();		
			
				if(!usErreur)
				{
					// on incrémente le pointeur de programme
					for(usCmpCode=0;usCmpCode<usOffsetFinSi-1;usCmpCode++)
					{
						// le pointeur de programme est 
						// initialisé sur le code suivant.
						pItpProg = strstr(pItpProg,ITP_CODE_SEP);
						if(pItpProg)
						{
							// on passe le caractère de séparation.
							pItpProg += strlen(ITP_CODE_SEP) ;
						}
						else
						{
							break;
						}
					}
					if(pItpProg != NULL)
					{
						// on recale le pointeur de programme 
						pItpProgAscii = pItpProg;
						if(pItpProgAscii >= &achItpPseudoCode[usItpLenPseudoCode-1])
						{
							// on déborde la pile porgramme....
							usErreur = ERR_ITP_STACK_PROG;
						}
						else
						{
							usErreur = OK;
						}
					}
					else
					{
						// on déborde la pile porgramme....
						usErreur = ERR_ITP_STACK_PROG;
					}
				}
			}
			else
			{
				// la condition est fausse.. on interprète
				// le sinon.
				ItpTracer("SINON\n");

				// on se place sur la section du SINON

				// on incrémente le pointeur de programme
				for(usCmpCode=0;usCmpCode<usOffsetSinon-1;usCmpCode++)
				{
					// le pointeur de programme est 
					// initialisé sur le code suivant.
					pItpProg = strstr(pItpProg,ITP_CODE_SEP);
					if(pItpProg)
					{
						// on passe le caractère de séparation.
						pItpProg += strlen(ITP_CODE_SEP) ;
					}
					else
					{
						break;
					}
				}
				
				if(pItpProg != NULL)
				{
					// on recale le pointeur de programme 
					pItpProgAscii = pItpProg;

					if(pItpProgAscii >= &achItpPseudoCode[usItpLenPseudoCode-1])
					{
						// on déborde la pile porgramme....
						usErreur = ERR_ITP_STACK_PROG;
					}
					else
					{
						usErreur = OK;
						// on interprès la section 
						// terminée par STOP.
						usErreur = ItpSectionStopSi();		
					}
				}
				else
				{
					// on déborde la pile porgramme....
					usErreur = ERR_ITP_STACK_PROG;
				}
			}
		ItpRelease(&ItpElt);
		}
	}

	if(usEtatCondition != OK)
	{
		// la condition est en état invalide => répercuter dans le résulat
		
		// dépiler le résultat
		usErreur = ItpPop(&ItpElt);
		// affecter l'état
		ItpElt.Valeur.usEtat = usEtatCondition ; 
		// empiler le résultat
		usErreur = ItpPush(&ItpElt);
	}

	return(usErreur);
	}

/***F0***********************************************************************
 *                                                                          *
 *  Groupe  Fonction           : TANTQUE....FAIRE....
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : 				                                        *
 *
	 L'interprétation des sections délimitées par les STOP_TANTQUE est déclencher
	 par le TANTQUE FAIRE
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *	 - OK: 						interprétation réalisée
 *   - ERR_ITP_STACK_PROG, 		débordement de pile programme
 *	 - ERR_ITP_FCT,		   		instruction inconnue
 *	 - ERR_ITP_DATA,		   	donnée inconnue.
 *	 - ERR_ITP_STACK_PROG,	   	pile programme déborde
 *	 - ERR_ITP_STACK_DATA,	   	pile des données déborde
 *	 - ERR_ITP_FCT_ILLEGALE,   	la fonction ne peut être appliquée
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *                                                                          *
 *	- pusCodeInstruction: (out)	Code instruction dépilé. En décimal.
 *																			*
 ****F1**********************************************************************
 * Pseudo code de la fonction                                              
 *
 *
 *                                                                          *
 ****F2**********************************************************************/

USHORT ItpSectionStopTq(VOID)
{
	USHORT usErreur;
	USHORT usCodeInstruction;
	
	// on exécute les instructions de condition
	do
	{
		// on extrait le code instruction, 
		// converti en binaire.
		// le pointeur de programme est incrémenté.
		usErreur = ItpCodeInstruction(&usCodeInstruction);		

		if(!usErreur)
		{
			// l'instruction est connue.
			// On déclenche la fonction associée.
			// cette fonction retourne une éventuelle erreur.
			usErreur = pItpFct[usCodeInstruction]();
		}
	}while((usCodeInstruction != ITP_STOP_TQ)
				&&(usCodeInstruction != ITP_FINPROG) && (!usErreur));

	ItpTracer("FINTANTQUE\n");

	return(usErreur);
}


///////////////////////////////////////////////////////////////////
USHORT ItpTqCode(VOID)
{
	USHORT usErreur;
	
	USHORT usOffsetFaire;
	USHORT usOffsetFinTq;
	
	ITPELTSTACK	ItpElt;
	PITPPROG	pItpProg;
	USHORT		usCmpCode;
	USHORT		usEtatCondition;

	// TANTQUE VRAI FAIRE ....FINTANTQUE
	// TQCODE(65)|X|Y|
	//		CONSTPUSH
	//		CONSTPUSH
	// STOP_TQ(65)|
	//		CONDITION VRAI|INSTRUSTION|
	// STOP_TQ(65)|
	//		CONDITION FAUSSE|INSTRUCTION|...
	
	// X : offset du faire
	// Y : offset du fintantque

  	ItpTracer("TANTQUE\n");

	// on mémorise le pointeur de programme courant.
	pItpProg = pItpProgAscii;

	usOffsetFaire = atoi(pItpProgAscii);

	// on décode l'instruction ASCII
	// Fin du "tantque"
	// le pointeur de programme est initialisé sur le code suivant.
	pItpProgAscii = strstr(pItpProgAscii,ITP_CODE_SEP);
	pItpProgAscii += strlen(ITP_CODE_SEP) ;	// on passe le caractère de séparation.

	usOffsetFinTq = atoi(pItpProgAscii);

	// on décode l'instruction ASCII
	// le pointeur de programme est initialisé sur le code suivant.
	pItpProgAscii = strstr(pItpProgAscii,ITP_CODE_SEP);
	pItpProgAscii += strlen(ITP_CODE_SEP) ;	// on passe le caractère de séparation.

	// on interprès la section des instructions de condition, terminée
	// par STOP.
	usErreur = ItpSectionStopTq();		

	if(!usErreur)
	{
		// on a trouvé le STOP qui suit la condition
		// on dépile le résultat VRAI / FAUX de la condition
		usErreur = ItpPop(&ItpElt);

		if(!usErreur)
		{
			// mémoriser l'état pour le répercuter dans la variable élaborée;
			usEtatCondition = (USHORT)ItpElt.Valeur.usEtat ;

			// On oriente le traitement
			if(ItpElt.Valeur.d == (DOUBLE)TRUE)
			{
				// la condition est  vrai, on interprete le FAIRE
				//ItpTracer(" Faire  ");
				ItpTracer("FAIRE\n");
				// on interprète la section 
				// terminée par STOP.
				usErreur = ItpSectionStopTq();		
				
				if(!usErreur)
				{
					//ItpTracer(" Tant que  ");
					//On recale le pointeur du programme au début 
					pItpProgAscii=achItpPseudoCode;
				}
			}//a faire tant que la condition est vraie
			else
			{
				//la condition est fausse
				//on saute le faire
				
				// on incrémente le pointeur de programme
				for(usCmpCode=0;usCmpCode<usOffsetFinTq-1;usCmpCode++)
				{
					// le pointeur de programme est 
					// initialisé sur le code suivant.
					pItpProg = strstr(pItpProg,ITP_CODE_SEP);
					if(pItpProg)
					{
						// on passe le caractère de séparation.
						pItpProg += strlen(ITP_CODE_SEP) ;
					}
					else
					{
						break;
					}
				}
	
				if(pItpProg != NULL)
				{
					//ItpTracer("FinTantque ");	
					ItpTracer("FINTANTQUE\n");
					pItpProgAscii = pItpProg;
					
					if(pItpProgAscii >= &achItpPseudoCode[usItpLenPseudoCode-1])
					{
						// on déborde la pile porgramme....
						usErreur = ERR_ITP_STACK_PROG;
					}
					else
					{
						usErreur = OK;
					}
				}
				else
				{
					// on déborde la pile porgramme....
					usErreur = ERR_ITP_STACK_PROG;
				}
			}

			ItpRelease(&ItpElt);
		}
	}


	if(usEtatCondition != OK)
	{
		// la condition est en état invalide => répercuter dans le résulat
		
		// dépiler le résultat
		usErreur = ItpPop(&ItpElt);
		// affecter l'état
		ItpElt.Valeur.usEtat = usEtatCondition ; 
		// empiler le résultat
		usErreur = ItpPush(&ItpElt);
	}


	return(usErreur);
}



/***F0***********************************************************************
 *                                                                          *
 *  Groupe  Fonction           : Mise à jour de l'état et de l'horodatage en*
 *								 fonction des opérandes						*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : 				                                        *
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *                                                                          *
 *	- Opérende 1 en pile
 *  - Opérande 2 en pile
 *  - adresse opérande 3 en pile
 *																			*
 ****F1**********************************************************************
 * Pseudo code de la fonction                                              
 *
 *
 *                                                                          *
 ****F2**********************************************************************/
VOID ItpStateHoro2Ope(ITPELTSTACK Op1,ITPELTSTACK Op2,PITPELTSTACK pOp3)
{

	// états des opérandes répercuter dans le résultat

	// Si une fonction spécifique a été précisée on l'appelle
	if(pFctStateHoro)
	{
		pFctStateHoro(Op1, Op2, pOp3);
	}
	else
	{
		if(Op1.Valeur.usEtat)
		{
			pOp3->Valeur.usEtat = Op1.Valeur.usEtat ;
		}
		else if(Op2.Valeur.usEtat)
		{
			pOp3->Valeur.usEtat = Op2.Valeur.usEtat ;
		}
		else
		{
			pOp3->Valeur.usEtat = ITP_STATE_OK;
		}
	}

	// horodatage le plus récent des opérandes
	pOp3->Valeur.ulHoro = Op1.Valeur.ulHoro.Horo > Op2.Valeur.ulHoro.Horo ? Op1.Valeur.ulHoro : Op1.Valeur.ulHoro.Horo == Op2.Valeur.ulHoro.Horo && Op1.Valeur.ulHoro.usMs > Op2.Valeur.ulHoro.usMs ? Op1.Valeur.ulHoro : Op2.Valeur.ulHoro;
}

VOID ItpRelease(PITPELTSTACK pOp)
{
	if (pOp->usType == ITP_DATA_ARRAY)
	{
		pOp->usType = ITP_DATA_VAL;
		MemFree(pOp->Valeur.pvDataArray);
		pOp->Valeur.pvDataArray = 0;
	}
}
