/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpRAZ (110)									*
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

USHORT ItpRAZ(VOID)
{
	USHORT usErreur;
	ITPELTSTACK	Cmpt;	// opérande 
		
	// on dépile la valeur du compteur ou chrono.
	usErreur = ItpPop(&Cmpt);

	if(!usErreur)
	{
		if(Cmpt.usType == ITP_DATA_VAL) 
		{
			// on remet tous les champs à 0 SAUF LE DERNIER (INFINITE)
			Cmpt.Valeur.adTotalisation[DEVIO_COURANT] = 0;
			Cmpt.Valeur.adTotalisation[DEVIO_SECOND] = 0;
			Cmpt.Valeur.adTotalisation[DEVIO_MINUTE] = 0;
			Cmpt.Valeur.adTotalisation[DEVIO_HOUR] = 0;
			Cmpt.Valeur.adTotalisation[DEVIO_DAY] = 0;
			Cmpt.Valeur.adTotalisation[DEVIO_WEEK] = 0;
			Cmpt.Valeur.adTotalisation[DEVIO_MONTH] = 0;
			Cmpt.Valeur.adTotalisation[DEVIO_YEAR] = 0;

			// 
			if(sItpInit.pItpFctSetValHandle)
			{
				usErreur = sItpInit.pItpFctSetValHandle(Cmpt.Handle,
					                                    Cmpt.Valeur);
			}
			else
			{
				usErreur = ERR_ITP_FCT;
			}

		}
		else
		{
			usErreur = ERR_ITP_FCT_ILLEGALE ;
		}

		ItpRelease(&Cmpt);
	}

	return(usErreur);
}


