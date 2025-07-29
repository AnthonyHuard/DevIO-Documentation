/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpDiv (16)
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

	La fonction:
	· Dépile les deux données de la pile de données.
	 	Ces données peuvent être des constantes ou des valeurs
	 	de variables BDTR.
 	· Exécute l'opération arithmétique division
 	    sur ces deux données.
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
			SI<OP2 est différent de zéro>
			ALORS{
				On effectue la division. le résultat est réel.
				OP1 = OP1 * OP2 
				On empile le résultat: ce dernier est banalisé.
				Type = ITP_DATA_VAL;
				Erreur = OK
			}SINON{
				Erreur = ERR_ITP_MATH
			}FINSI
		}FINSI
	}FINSI
 *                                                                          *
 ****F2**********************************************************************/

USHORT ItpDiv(VOID)
	{
	USHORT usErreur;
	ITPELTSTACK	Op1;	// opérande 1
	ITPELTSTACK	Op2;	// opérande 2
	ITPELTSTACK	Op3;	// opérande 3
	
	ItpTracer("Div ");		
	
	// on dépile les opérandes.
	usErreur = ItpPop(&Op1);

	if(!usErreur)
		{
		usErreur = ItpPop(&Op2);

		if(!usErreur)
			{
			if((Op1.usType == ITP_DATA_VAL) && (Op2.usType == ITP_DATA_VAL))
				{
				// on élabore le résultat qui est réel.
				if(Op1.Valeur.d != 0 )
					{
					Op3.Valeur.d = Op2.Valeur.d / Op1.Valeur.d ;
					// on empile le résultat: ce dernier est banalisé.
					ItpTracer("%e/%e=%e\n",Op2.Valeur.d,Op1.Valeur.d,Op3.Valeur.d);
					Op3.usType = ITP_DATA_VAL;
					strcpy(Op3.Valeur.auchData,"~VALEUR~");

					// ED le 26/05/2004 : tnir copte des états et horodatage.
					ItpStateHoro2Ope(Op2,Op1,&Op3);

					usErreur = ItpPush(&Op3);			
					}
				else
					{
					// division par zéro.
					ItpTracer("%e/%e par zéro",Op2.Valeur.d,Op1.Valeur.d);
					usErreur = ERR_ITP_MATH;
					
					Op3.Valeur.d = 0.0 ;

					// ED le 26/05/2004 : tnir copte des états et horodatage.
					ItpStateHoro2Ope(Op2,Op1,&Op3);
					Op3.Valeur.usEtat = ERR_ITP_NOK;
					usErreur = ItpPush(&Op3);			
					}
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