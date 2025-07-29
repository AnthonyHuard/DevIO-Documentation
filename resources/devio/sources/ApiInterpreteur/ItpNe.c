/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpNe (54)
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
 	· Exécute l'opération de différence d'égalité sur ces deux données.
 	    La compatibilité des opérandes en regard de l'opération a
 	    été effectuée par le PRD ou la BAO en phase de configuration.
	· Empile le résultat logique VRAI ou FAUX, reflet de la comparaison.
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
			OP1 = OP1 DIFFERENT de OP2

			On empile le résultat: OP1.
			
		}FINSI
	}FINSI

 *                                                                          *
 ****F2**********************************************************************/

USHORT ItpNe(VOID)
	{
	USHORT usErreur;
	ITPELTSTACK	Op1;	// opérande 1
	ITPELTSTACK	Op2;	// opérande 2
	ITPELTSTACK	Op3;	// opérande 3
	
	ItpTracer("Different ");					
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
							 (Op1.Valeur.d) != (Op2.Valeur.d) ? TRUE: FALSE ;
				ItpTracer("(%e,%e)=%e\n",Op2.Valeur.d,Op1.Valeur.d,Op3.Valeur.d);

				// on empile le résultat: ce dernier est banalisé.
				Op3.usType = ITP_DATA_VAL ;
				// ED le 26/05/2004 : tnir copte des états et horodatage.
				ItpStateHoro2Ope(Op2,Op1,&Op3);

				usErreur = ItpPush(&Op3);
				}
			else if ((Op1.usType == ITP_DATA_MSG) && (Op2.usType == ITP_DATA_MSG))
				{
				Op3.Valeur.d = (DOUBLE)abs(strcmp(Op1.Valeur.auchData,Op2.Valeur.auchData));
				ItpTracer("(<%s>,<%s>)=%e\n",Op2.Valeur.auchData,Op1.Valeur.auchData,
													Op3.Valeur.d);					
				Op3.usType = ITP_DATA_VAL ;
				// ED le 26/05/2004 : tnir copte des états et horodatage.
				ItpStateHoro2Ope(Op2,Op1,&Op3);
				usErreur = ItpPush(&Op3);
				}
			else
				{
				usErreur = ERR_ITP_FCT_ILLEGALE ;
				}

			ItpRelease(&Op1);
			}

		ItpRelease(&Op1);
		}

	return(usErreur);
	}
