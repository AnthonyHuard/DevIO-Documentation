/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpInteger 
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
 *	Dépile la valeur et la transforme en entier
 *	Rempile cette dernière valeur
 *                                                                          *
 *   Valeurs de retour :                                                    *
 * 
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *                                                                          *
 *	- Aucun	                                                                * 
 *																			*
 ****F1**********************************************************************
 * Pseudo code de la fonction                                              
 *
 *                                                                          *
 ****F2**********************************************************************/

USHORT ItpInteger(VOID)
	{
	USHORT usErreur;
	ITPELTSTACK	Op1;	// opérande 1
	ITPELTSTACK	Op2;	// opérande 2
		
	ItpTracer("Integer ");				
	// on dépile les opérandes.
	usErreur = ItpPop(&Op1);

	if(!usErreur)
		{
		if(Op1.usType == ITP_DATA_VAL) 
			{
			// on réalise l'opération
			Op2.Valeur.d = (DOUBLE)((INT)(Op1.Valeur.d));
			// ED le 28/05/2004 : tenir compte des états des opérandes
			Op2.Valeur.usEtat = Op1.Valeur.usEtat;
			Op2.Valeur.ulHoro = Op1.Valeur.ulHoro;


			ItpTracer("%e=%e",Op1.Valeur.d ,Op2.Valeur.d );

			// on empile le résultat: ce dernier est banalisé.
			Op2.usType = ITP_DATA_VAL;
			usErreur = ItpPush(&Op2);			
			}
		else
			{
			usErreur = ERR_ITP_FCT_ILLEGALE ;
			}

		ItpRelease(&Op1);
		}

	return(usErreur);
	}