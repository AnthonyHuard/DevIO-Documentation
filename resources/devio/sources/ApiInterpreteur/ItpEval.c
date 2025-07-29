/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpEval (31)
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

#include "servren.h"
#include "serv.h"

extern VALEUR	CurrentValue;

/****************************************************************************
 *                                                                          *
 *   Description  : 				                                        *
 *
 *	Cette fonction remplace les références d'une variable exprimée
 *	par son ID BDTR dans la pile de donnée, par sa valeur.
 *
 *	Les dates , états et horodatage des résultats sont mis à jour en
 *	fonction de la variable considérée.
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - OK: donnée empilée
 *   - ERR_ITP_STACK_DATA: débordement de la pile des données.
 *   - ERR_ITP_FCT_ILLEGALE: la donnée empilée n'est pas un ID BDTR.
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *                                                                          *
 *	- Aucun	                                                                * 
 *																			*
 ****F1**********************************************************************
 * Pseudo code de la fonction                                              
 *
 	On dépile la variable connue par son ID BDTR (POP)

	SI<donnée dépilée>
	ALORS{
		On extrait de la BDTR les attributs valeur, horodatage, etat
		de cette variable
	
		SI<la donnée est bien un identifiant BDTR>
		ALORS{
			C'est bien un élément de type ID BDTR. 
			On récupère ses attributs: VAL, IDBDTR, HORO_AGT HORO_EQ

			SI<attributs obtenus>
			ALORS{
				On met a jour les informations relatives au résultat
				final, en	fonction des attributs de cet opérande.

				On empile la valeur de cette variable. (PUSH)
			}FINSI
		}FINSI
			La donnée empilée n'est pas un ID BDTR....
			Erreur = ERR_ITP_FCT_ILLEGALE ;
	}FINSI
		
 *                                                                          *
 ****F2**********************************************************************/

USHORT ItpEvalHandle(VOID)
{
	USHORT 	usErreur;
	ITPELTSTACK ItpElt;

	ItpTracer("EvalHandle ");

	//@@ F.D 28/05/02 : ItpExtractPseudoHandle appelé déjà dans ItpHandlePush
	//@@ qui a forcément été appelé avant !!!
	//@@ usErreur = ItpExtractPseudoHandle(&ItpElt);

	//@@ if(!usErreur)
	{
		// on dépile la variable
		usErreur = ItpPop(&ItpElt);

		if(!usErreur)
		{
			if(ItpElt.usType == ITP_DATA_HANDLE_MSG || ItpElt.usType == ITP_DATA_HANDLE) 
			{
				if(sItpInit.pItpFctGetValHandle)
				{
					// La fonction permettant de retrouver une valeur à partir du handle existe

					if(ItpElt.Handle != DEVIO_NO_HANDLE)
					{
						BOOL bArray = FALSE;
						usErreur= sItpInit.pItpFctGetValHandle(ItpElt.Handle, &ItpElt.Valeur, &bArray);
						if (bArray)
							ItpElt.usType = ITP_DATA_HANDLE_ARRAY;
					}
					else
					{
						// Le handle est insignifiant, il faut prendre la valeur mémorisée
						// au départ
						memcpy(&(ItpElt.Valeur),&CurrentValue,sizeof(CurrentValue));
					}
				}
				else
				{
					usErreur = ERR_ITP_FCT;
				}


				if (!usErreur)
				{
					// on a les informations
					// On met a jour les informations résultats final, en
					// fonction des attributs de cet opérande.
					if(ItpElt.usType == ITP_DATA_HANDLE_MSG)
					{
							ItpElt.usType 	= ITP_DATA_MSG; // 
							ItpTracer(" Mes=<%s>\n",ItpElt.Valeur.auchData);
					}
					else
					{
						ItpElt.usType 	= ItpElt.usType == ITP_DATA_HANDLE ? ITP_DATA_VAL : ITP_DATA_ARRAY; // 

						//ItpTracer(" Val=%e Etat=%lx HoroAgt=%lx HoroEq=%lx\n",
						//				Valeur.d,Etat,HoroAgt,HoroEq.Horo);		
						ItpTracer(" Val=%e\n",ItpElt.Valeur.d);
					}
						
					// on empile la valeur de cette variable.
				
					usErreur = ItpPush(&ItpElt);
				}
				else
					ItpRelease(&ItpElt);
			}
			else
			{
				ItpRelease(&ItpElt);
				ItpTracer(" Handle?? \n\n");		
			}
		}
		else
		{
			// la donnée empilée n'est pas un ID BDTR....
			usErreur = ERR_ITP_FCT_ILLEGALE ;
		}
	}
return(usErreur);
}


USHORT ItpEvalSymb(VOID)
{
USHORT 	usErreur;
ITPELTSTACK ItpElt;

	ItpTracer("EvalSymb ");

	//@@ F.D 28/05/02 : ItpExtractPseudoSymb appelé déjà dans ItpSymbPush
	//@@ qui a forcément été appelé avant !!!
	//@@usErreur = ItpExtractPseudoSymb(&ItpElt);

	//@@ if(!usErreur)
	{
		// on dépile la variable
		usErreur = ItpPop(&ItpElt);

		if(!usErreur)
		{
			if((ItpElt.usType == ITP_DATA_SYMBOLE)||(ItpElt.usType == ITP_DATA_SYMBOLE_MSG))
			{
				if(sItpInit.pItpFctGetValSymb)
					usErreur= sItpInit.pItpFctGetValSymb(ItpElt.pszSymbole,&(ItpElt.Valeur));
				else
					usErreur = ERR_ITP_FCT;
				// on a les informations
				// On met a jour les informations résultats final, en
				// fonction des attributs de cet opérande.
				//ItpResultatElabore(Valeur,Etat,HoroAgt,HoroEq);
				
				if(ItpElt.usType == ITP_DATA_SYMBOLE_MSG)
				{
					ItpElt.usType 	= ITP_DATA_MSG; // 
					ItpTracer(" Mes=<%s>\n",ItpElt.Valeur.auchData);
				}
				else
				{
					//ItpTracer(" Val=%e Etat=%lx HoroAgt=%lx HoroEq=%lx\n",
					//				Valeur.d,Etat,HoroAgt,HoroEq.Horo);		
					// on empile la valeur de cette variable.
					ItpElt.usType 	= ITP_DATA_VAL; // 
					ItpTracer(" Val=%e\n",ItpElt.Valeur.d);
				}
				
				ItpPush(&ItpElt);
			}
			else
			{
				ItpRelease(&ItpElt);
				// la donnée empilée n'est pas un SYMBOL....
				usErreur = ERR_ITP_FCT_ILLEGALE ;
			}
		}
	}

return(usErreur);
}
