/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpCCurrent (111)								*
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

USHORT ItpCCurrent(VOID)
{
	USHORT usErreur;
	ITPELTSTACK	Cmpt;	// opérande 
		
	// on dépile la valeur du compteur ou chrono.
	usErreur = ItpPop(&Cmpt);

	if(!usErreur)
	{
		if(Cmpt.usType == ITP_DATA_VAL) 
		{
			// on extrait la valeur courante
			Cmpt.Valeur.d = Cmpt.Valeur.adTotalisation[DEVIO_COURANT];

			// on empile le résultat: ce dernier est banalisé.
			usErreur = ItpPush(&Cmpt);			
		}
		else
		{
			ItpRelease(&Cmpt);
			usErreur = ERR_ITP_FCT_ILLEGALE ;
		}
	}

	return(usErreur);
}


