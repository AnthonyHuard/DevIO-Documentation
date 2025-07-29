/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpSymbPush (71)
 *                                                                          *
 ****************************************************************************/
#include <windows.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <stdlib.h>
#include <stdio.h>

#define _LANGAGE_
#include "DevioLangage.h"
#include "Itp_decl.h"		// Include interpréteur de programme

/****************************************************************************
 *                                                                          *
 *   Description  : 				                                        *
 *
 * 	On extrait un HANDLE du pseudo code. La structure IptEltStack
 *	est initialisée avec l'ID BDTR correspondant. Le pointeur de 
 *  programme est incrémenté.
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - OK: donnée empilée
 *   - ERR_ITP_STACK_DATA: débordement de la pile des données.
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *                                                                          *
 *	- Aucun	                                                                * 
 *																			*
 ****F1**********************************************************************
 * Pseudo code de la fonction                                              
 *
 	On extrait un HANDLE du pseudo code.
	
	SI<le HANDLE est extrait>
	ALORS{
		On empile la donnée. (PUSH)
		Le pointeur de donnée est incrémenté
	}FINSI
 *   
 *                                                                          *
 ****F2**********************************************************************/

USHORT ItpSymbPush(VOID)
{
	USHORT usErreur;
	ITPELTSTACK	ItpElt;
	
	// On extrait un HANDLE du pseudo code. La structure IptEltStack
	// est initialisée avec l'ID BDTR correspondant
	// Le pointeur de programme est incrémenté.
	
	ItpTracer("SymbPush ");

	usErreur = ItpExtractPseudoSymb(&ItpElt);
	
	if(!usErreur)
		{
		// on empile la donnée. Le pointeur de donnée est incrémenté
		usErreur = ItpPush(&ItpElt);	
		}	
	
	return(usErreur);
}

USHORT ItpHandlePush(VOID)
{
	USHORT usErreur;
	ITPELTSTACK	ItpElt;
	
	// On extrait un HANDLE du pseudo code. La structure IptEltStack
	// est initialisée avec l'ID BDTR correspondant
	// Le pointeur de programme est incrémenté.
	
	ItpTracer("HandlePush ");

	usErreur = ItpExtractPseudoHandle(&ItpElt);
	
	if(!usErreur)
		{
		// on empile la donnée. Le pointeur de donnée est incrémenté
		usErreur = ItpPush(&ItpElt);	
		}	
	
	return(usErreur);
}