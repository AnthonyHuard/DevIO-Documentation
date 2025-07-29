/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpPop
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
 * Cette fonction dépile une donnée de la pile de données. Le test de 
 * débordement de pile est réalisé.
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - OK: donnée empilée
 *   - ERR_ITP_STACK_DATA: débordement de la pile des données.
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *                                                                          *
 *	-  pItpEltEmpile: (out) structure de l'élément dépilé.
 *																			*
 ****F1**********************************************************************
 * Pseudo code de la fonction                                              
 *
	SI<la pile est vide>
	ALORS{
		Il n'y a pas d'élément en pile.
		Erreur = ERR_ITP_STACK_DATA;
	}SINON{	
		On dépile la donnée exraite ou calculée
		
		On décrémente le pointeur de données
		
		Erreur = OK;
	}FINSI
 *                                                                          *
 ****F2**********************************************************************/

USHORT ItpPop(PITPELTSTACK pItpEltDepile)
	{
	USHORT usErreur;

	if(pItpStack == &ItpStack[0])
		{
		ItpTracer("Pop sature ");
		// il n'y a pas d'élément en pile.
		usErreur = ERR_ITP_STACK_DATA;
		}	
	else
		{
		// on dépile la donnée exraite ou calculée
		*pItpEltDepile = *(pItpStack-1);
		// on décrémente le pointeur de données
		pItpStack -= 1 ;
		usErreur = OK;
		}

	return(usErreur);
	}