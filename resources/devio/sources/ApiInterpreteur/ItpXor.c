/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpXor (78)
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
	La fonction:
	· Dépile les deux données de la pile de données.
	 	Ces données peuvent être des constantes ou des valeurs
	 	de variables BDTR.
 	· Exécute l'opération OU logique EXCLUSIF  sur ces deux données.
 	    La compatibilité des opérandes en regard de l'opération a
 	    été effectuée par le PRD ou la BAO en phase de configuration.
	· Empile le résultat de l'opération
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
	Dépiler le premier opérande OP1

	SI<opérande dépilé>
	ALORS{
		Dépiler le second opérande OP2
		
		SI<opérande dépilé>
		ALORS{
			On effectue le OU LOGIQUE EXCLUSIF.
			OP1 = OP1 OU_LOGIQUE_EXCLUSIF OP2 

			On empile le résultat: OP1.
			
		}FINSI
	}FINSI

 *                                                                          *
 ****F2**********************************************************************/

USHORT ItpXor(VOID)
	{
	USHORT usErreur;
	ITPELTSTACK	Op1;	// opérande 1
	ITPELTSTACK	Op2;	// opérande 2
	ITPELTSTACK	Op3;	// opérande 3
	
	ItpTracer("Xor ");					
	// on dépile les opérandes.

	usErreur = ItpPop(&Op1);

	if(!usErreur)
		{
		usErreur = ItpPop(&Op2);

		if(!usErreur)
			{
			if((Op1.usType == ITP_DATA_VAL) && (Op2.usType == ITP_DATA_VAL))
				{
				// on réalise l'opération
				Op3.Valeur.d = (DOUBLE)
							 ((LONG)(Op2.Valeur.d) ^ (LONG)(Op1.Valeur.d)) ;
				ItpTracer("(%e,%e)=%e\n",Op2.Valeur.d,Op1.Valeur.d,Op3.Valeur.d);

				// on empile le résultat: ce dernier est banalisé.
				Op3.usType = ITP_DATA_VAL;
				// ED le 26/05/2004 : tnir copte des états et horodatage.
				ItpStateHoro2Ope(Op2,Op1,&Op3);

				usErreur = ItpPush(&Op3);
				}
			else
				{
				usErreur = ERR_ITP_FCT_ILLEGALE ;
				}

			ItpRelease(&Op2);
			}

		ItpRelease(&Op1);
		}

	return(usErreur);
	}