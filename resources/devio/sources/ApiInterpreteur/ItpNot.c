/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpNot (55)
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
	· Dépile une donnée de la pile de données.
 	· Exécute l'opération COMPLEMENT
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
			On effectue le COMPLEMENT
			OP1 = COMPLEMENT(OP1)

			On empile le résultat: OP1.
			
		}FINSI
	}FINSI

 *                                                                          *
 ****F2**********************************************************************/

USHORT ItpNot(VOID)
	{
	USHORT usErreur;
	ITPELTSTACK	Op1;	// opérande 1
	ITPELTSTACK	Op2;	// opérande 2
	
	ItpTracer("Not ");					
	// on dépile les opérandes.

	usErreur = ItpPop(&Op1);

	if(!usErreur)
		{
		if(Op1.usType == ITP_DATA_VAL)
				{
			// on réalise l'opération
			Op2.Valeur.d = !(Op1.Valeur.d);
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
			usErreur = ERR_ITP_FCT_ILLEGALE ;
			}

		ItpRelease(&Op1);
		}

	return(usErreur);
	}
