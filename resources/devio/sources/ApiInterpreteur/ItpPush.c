/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpPush 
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
 *	Cette fonction est associée à l'instruction PUSH. Une donnée est
 *	empilée. Le pointeur de pile de données est incrémenté.
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - OK: donnée empilée
 *   - ERR_ITP_STACK_DATA: débordement de la pile des données.
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *                                                                          *
 *	-  pItpEltEmpile: (in) structure de l'élément à empilé.
 *																			*
 ****F1**********************************************************************
 * Pseudo code de la fonction                                              
 *
	
	SI<la pile est saturée>
	ALORS{
		 la pile est saturée: Erreur = ERR_ITP_STACK_DATA
	}SINON{
		On empile la donnée exraite ou calculée
		
		On incrémente le pointeur de données
		
		Erreur = OK;
	}FINSI
	
 *                                                                          *
 ****F2**********************************************************************/
USHORT ItpPush(PITPELTSTACK pItpEltEmpile)
	{
	USHORT usErreur;

	// on vérifie si la pile n'est pas saturée
	
	if(pItpStack == &ItpStack[ITP_MAX_ELTS_STACK])
		{
		ItpTracer("Push sature\n");
		// la pile est saturée
		usErreur = ERR_ITP_STACK_DATA;
		}	
	else
		{
		// on empile la donnée exraite ou calculée

	
		*pItpStack = *pItpEltEmpile;
		// on incrémente le pointeur de données
		pItpStack += 1 ;
		usErreur = OK;
		}
	
	return(usErreur);
	}