/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpBit (53)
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
 *																			*
 *	 Extration d'un bit														*
 *																			*
 ****F1**********************************************************************
 *																			*
 *                                                                          *
 ****F2**********************************************************************/
USHORT ItpBit(VOID)
{
	USHORT		usErreur;
	ITPELTSTACK	Op1;	// opérande 1
	ITPELTSTACK	Op2;	// opérande 2
	ITPELTSTACK	Op3;	// opérande 3
	
	ItpTracer("Bit ");					

	// on dépile les opérandes.
	usErreur = ItpPop(&Op1);

	if(!usErreur)
	{
		usErreur = ItpPop(&Op2);

		if(!usErreur)
		{
			if((Op1.usType == ITP_DATA_VAL) && (Op2.usType == ITP_DATA_VAL))
			{
				// on réalise l'extration du bit de rang Op1 de Op2
				Op3.Valeur.d = (LONG)(Op2.Valeur.d) & (0x00000001 << (LONG)(Op1.Valeur.d));
				Op3.Valeur.d = (LONG)Op3.Valeur.d >> (LONG)(Op1.Valeur.d);
				ItpTracer("(%e,%e)=%e\n",Op2.Valeur.d,Op1.Valeur.d,Op3.Valeur.d);
				// ED le 26/05/2004 : tnir copte des états et horodatage.
				ItpStateHoro2Ope(Op2,Op1,&Op3);

				// on empile le résultat: ce dernier est banalisé.
				Op3.usType = ITP_DATA_VAL;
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