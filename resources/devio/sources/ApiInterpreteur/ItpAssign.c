/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpAssign (10)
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
#include "Itp_decl.h"// Include interpréteur de programme


/****************************************************************************
 *                                                                          *
 *   Description  : 				                                        *
 *
 * 	Cette fonction affecte la valeur de la varibale dont l'ID BDTR
 *	est empilé en première position avec la valeur (TYPE_DATA_CONST ou
 *	TYPE_DATA_VAL) trouvée en seconde position de la pile de données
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
	On dépile la variable connue par son ID BDTR (POP)
		
	SI<IDBTR dépilée>
	ALORS{
		On dépile la valeur (POP)

		SI<VALEUR dépilée>
		ALORS{
			on appelle la fonction qui met à jour la valeur dans la fiche
			de la variable, courante ou non.
			
		}FINSI
	}FINSI

 *                                                                          *
 ****F2**********************************************************************/
USHORT ItpAssign(VOID)
{
	USHORT usErreur;
	ITPELTSTACK ItpCible;
	ITPELTSTACK ItpValResult;


	// cette fonction affecte la valeur de la variable dont l'ID 
	// est empilé en première position avec la valeur
	// trouvée en seconde position de la pile de données

	ItpTracer("Assign\n");		

	// on dépile la variable 
	usErreur = ItpPop(&ItpCible);
	
	if(!usErreur)
	{
		// on dépile la valeur
		usErreur = ItpPop(&ItpValResult);

		if(!usErreur)
		{
			// la valeur est la  !!!

			// Si donnée de type HANDLE 
			if((ItpCible.usType == ITP_DATA_HANDLE_MSG) || 
			   (ItpCible.usType == ITP_DATA_HANDLE)) 
			{
				if(sItpInit.pItpFctSetValHandle)
				{
					usErreur = sItpInit.pItpFctSetValHandle(ItpCible.Handle, ItpValResult.Valeur);
				}
				else
				{
					usErreur = ERR_ITP_FCT;
				}
			}// Si donnée de type SYMBOLE
			else if((ItpCible.usType == ITP_DATA_SYMBOLE)||
				    (ItpCible.usType == ITP_DATA_SYMBOLE_MSG))
			{
				if(sItpInit.pItpFctSetValSymb)
				{
					usErreur = sItpInit.pItpFctSetValSymb(ItpCible.pszSymbole, ItpValResult.Valeur);
				}
				else
				{
					usErreur = ERR_ITP_FCT;
				}
			}
			else 
			{
				usErreur = ERR_ITP_FCT_ILLEGALE;
			}

			ItpRelease(&ItpValResult);
		}

		ItpRelease(&ItpCible);
	}

	return(usErreur);
}