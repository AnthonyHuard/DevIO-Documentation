/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpGetTime (89)								*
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

extern VALEUR	CurrentValue;


/****************************************************************************
 *                                                                          *
 *   Description  : 				                                        *
 *																			*
 *	 																		*
 *																			*
 ****F1**********************************************************************
 *																			*
 *                                                                          *
 ****F2**********************************************************************/
USHORT ItpGetTime(VOID)
{
	USHORT		usErreur;
	ITPELTSTACK	TimeT;	
	time_t		lTime;
	
	ItpTracer("GetTime ");					

	// Récup di timet
	time(&lTime);
	TimeT.Valeur.d = (DOUBLE)lTime;
	TimeT.Valeur.ulHoro.Horo = 0L;
	TimeT.Valeur.ulHoro.usMs = 0;

	ItpTracer("= %e\n",TimeT.Valeur.d);

	// on empile le résultat: ce dernier est banalisé.
	TimeT.usType = ITP_DATA_VAL;
	TimeT.Valeur.usEtat = OK;

	usErreur = ItpPush(&TimeT);			

	return(usErreur);
}

USHORT ItpTimestamp(VOID)				
{
	USHORT 	usErreur;
	ITPELTSTACK ItpElt;

	ItpTracer("Timestamp ");

	{
		// on dépile la variable
		usErreur = ItpPop(&ItpElt);

		if(!usErreur)
		{
			if(ItpElt.usType == ITP_DATA_HANDLE) 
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

					ItpElt.usType 	= ITP_DATA_VAL; // 
					ItpElt.Valeur.d = ItpElt.Valeur.ulHoro.Horo + (0.001 * ItpElt.Valeur.ulHoro.usMs);

					//ItpTracer(" Val=%e Etat=%lx HoroAgt=%lx HoroEq=%lx\n",
					//				Valeur.d,Etat,HoroAgt,HoroEq.Horo);		
					ItpTracer(" Val=%g\n",ItpElt.Valeur.d);
						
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
