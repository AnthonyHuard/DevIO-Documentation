/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpDating (105)								*                                                                          *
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
 *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *                                                                          *
 *																			*
 ****F1**********************************************************************
 * Pseudo code de la fonction                                              
 *
 *
 *                                                                          *
 ****F2**********************************************************************/

USHORT ItpDating(VOID)
{
	USHORT usErreur;
	ITPELTSTACK	Var;	// opérande 
		
	// on dépile la variable.
	usErreur = ItpPop(&Var);

	if(!usErreur)
	{
		if((Var.usType == ITP_DATA_VAL) || (Var.usType == ITP_DATA_MSG))
		{
			// on extrait l'état de la variable
			Var.Valeur.d = (DOUBLE)Var.Valeur.ulHoro.Horo;

			// on empile le résultat
			usErreur = ItpPush(&Var);			
		}
		else
		{
			ItpRelease(&Var);
			usErreur = ERR_ITP_FCT_ILLEGALE ;
		}
	}

	return(usErreur);
}


