/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpLog10 (49)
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
 *	Cette fonction remplace la dernière valeur empilée par son logarithme
 *  décimal.
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - OK: pas d'erreur mathématique.
 *	 - ERR_ITP_MATH: erreur mathématique.	
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *                                                                          *
 *	- Aucun	                                                                * 
 *																			*
 ****F1**********************************************************************
 * Pseudo code de la fonction                                              
 *
	On dépile une donnée Op1

	SI<donnée dépilée>
	ALORS{
		On réalise l'opération
		Op1 = log10(Op1);

		Type = ITP_DATA_VAL;
		On empile le résultat PUSH(Op1)
	}FINSI
 *                                                                          *
 ****F2**********************************************************************/
USHORT ItpLog10(VOID)
	{
	USHORT usErreur;
	ITPELTSTACK	Op1;	// opérande 1
	ITPELTSTACK	Op2;	// opérande 2	
	
	ItpTracer("Log10 ");				
	// on dépile les opérandes.
	usErreur = ItpPop(&Op1);

	if(!usErreur)
		{
		if(Op1.usType == ITP_DATA_VAL) 
			{
			if(Op1.Valeur.d > 0)
				{
				// on réalise l'opération
				Op2.Valeur.d = log10(Op1.Valeur.d);				
				ItpTracer("(%e)=%e\n",Op1.Valeur.d,Op2.Valeur.d);

				// on empile le résultat: ce dernier est banalisé.
				Op2.usType = ITP_DATA_VAL;
				// ED le 28/05/2004 : tenir compte des états des opérandes
				Op2.Valeur.usEtat = Op1.Valeur.usEtat;
				Op2.Valeur.ulHoro = Op1.Valeur.ulHoro;

				usErreur = ItpPush(&Op2);			
				}
			else
				{
				usErreur = ERR_ITP_MATH ;
				}
			}
		else
			{
			usErreur = ERR_ITP_FCT_ILLEGALE ;
			}

		ItpRelease(&Op1);
		}

	return(usErreur);
	}

