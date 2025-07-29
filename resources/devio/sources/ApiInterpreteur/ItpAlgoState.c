/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpState (106)								*                                                                          *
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
USHORT ItpAlgoState(VOID)
{
	USHORT usErreur;
	ITPELTSTACK	Op2;	// opérande 1 : Nom de l'algo 
	ITPELTSTACK	Op1;	// opérande 2 : Handle de l'info sur laquelle l'algo est appliqué
	ITPELTSTACK	Res;	// résultat de l'algo
	ITPELTSTACK ItpElt;
	
	// on dépile les opérandes.
	ItpTracer("AlgoState ");		

	usErreur = ItpPop(&Op1);

	if(!usErreur)
	{
		usErreur = ItpPop(&Op2);

		if(!usErreur)
		{
			if((Op1.usType == ITP_DATA_VAL) && (Op2.usType == ITP_DATA_MSG))
			{
				// Si la fct permettant de récupérer l'état de l'algo existe
				if(sItpInit.pItpGetAlgoState)
				{
					// Appel de la fonction permettant de récupérer le résultat de l'algo appliqué
					// à une donnée  : 
					// sItpInit.pItpGetAlgoState(Nom algo, handle de l'info, pointeur sur résultat)
					usErreur= sItpInit.pItpGetAlgoState(Op2.Valeur.auchData, 
						                                (_DEVIO_OBJECT_HANDLE)Op1.Valeur.d, 
														&Res.Valeur);
					if(!usErreur)
					{
						// Récupération de l'info sur laquelle est appliqué l'algo pour obtenir son état
						// et ainsi positionner l'état du résultat
						if(sItpInit.pItpFctGetValHandle)
						{
							BOOL bArray = FALSE;
							usErreur= sItpInit.pItpFctGetValHandle((_DEVIO_OBJECT_HANDLE)Op1.Valeur.d,
																	&ItpElt.Valeur, &bArray);
							if (!usErreur)
							{
								Res.Valeur.usEtat = ItpElt.Valeur.usEtat;
							}
						}
						else
						{
							usErreur = ERR_ITP_FCT;
						}
					}

				}
				else
				{
					usErreur = ERR_ITP_FCT;
				}

				if(!usErreur)
				{
					// le résultat est de typevaleur
					Res.usType = ITP_DATA_VAL;

					// on empile le réultat
					usErreur = ItpPush(&Res);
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


