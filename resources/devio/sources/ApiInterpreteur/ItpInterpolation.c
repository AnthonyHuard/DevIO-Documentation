/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpInterpolation.c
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


USHORT Linearise(_PITP_CURVE_XY pCourbe, DOUBLE dVal, 
						PDOUBLE pdValLineaire)
	{
	USHORT 	usErreur;
	USHORT usCmp;
	BOOL bFini;

	usErreur = OK ;
		
	// la structure courbe est remplie. Elle contient l'ensemble des
	// couples de points d'interpolation.
	
	*pdValLineaire = dVal ; // par défaut on ne linéarise pas.
	
	if(!usErreur)
		{
		// on recherche l'intervale dans lequel se situe le point X=dVal

		if((dVal < pCourbe->sDots[0].dX) || 
			(dVal > pCourbe->sDots[pCourbe->usNumberOfDots-1].dX))
			{
			// le point est en dehors des couples d'interpolation...
			usErreur = ERR_ITP_MATH ;
			}
		else
			{
			usCmp = 0 ;		// on va parcourir l'ensemble des intervales
			bFini = FALSE ;	// de points.

			do	{
				if(dVal == pCourbe->sDots[usCmp].dX)
					{
					// on a le point directement par l'un des couples.
					*pdValLineaire = pCourbe->sDots[usCmp].dY;
					bFini = TRUE ;
					}
				else if((dVal > pCourbe->sDots[usCmp].dX) &&	 
						(dVal < pCourbe->sDots[usCmp+1].dX))
					{
					// on a trouvé l'intervale (X1,Y1)(X2,Y2). on calcule Y
					// en fonction de l'intervamle et de X.
					// Y = Y1 + (X - X1) * (Y2 - Y1) / (X2 - X1)
					
					*pdValLineaire = pCourbe->sDots[usCmp].dY 		  +	// Y1+
									(dVal - pCourbe->sDots[usCmp].dX)* // (X-X1)*
									(pCourbe->sDots[usCmp+1].dY	  - // (Y2 -																	
									 pCourbe->sDots[usCmp].dY)       / //  Y1)/
									(pCourbe->sDots[usCmp+1].dX	  - // (X2 -																	
									 pCourbe->sDots[usCmp].dX);        // X1)
					bFini = TRUE;
					}
				
				usCmp += 1 ;				
		 		
		 		}while((!bFini)&&(usCmp < pCourbe->usNumberOfDots)); 
			}
		}

	return(usErreur);
	}

USHORT ItpLinearise(VOID)
	{
	USHORT usErreur;
	ITPELTSTACK	Op1;	// opérande 1
	ITPELTSTACK	Op2;	// opérande 2
	ITPELTSTACK	Op3;	// résultat
	_PITP_CURVE_XY pCourbe;	// courbe, modélisée par ses couples de points,
							// issue de l'application cf ItpHandleGetObject(..)
							// pItpGetObject()

	// on dépile les opérandes.
	ItpTracer("Linearise ");		

	usErreur = ItpPop(&Op1);

	if(!usErreur)
		{
		usErreur = ItpPop(&Op2);

		if(!usErreur)
			{
			// en premier la valeur X et en second le "HANDLE = Indexe" de la courbe
			// Y =Fct(X) avec Fct connu par ses couples de points, accessibles par le 
			// "handle" empilé....
			if((Op1.usType == ITP_DATA_VAL) && (Op2.usType == ITP_DATA_HANDLE))
				{
				pCourbe = sItpInit.pItpGetObject(Op2.Handle); 	
				
				if(pCourbe)
				{
					// on calcule Ope3=Fct(Ope1) le résultat est réel.
					usErreur = Linearise(pCourbe,Op1.Valeur.d,&Op3.Valeur.d) ;
					
					ItpTracer("Fct%u(%e)=%e\n",Op3.Valeur.d,Op1.Valeur.d);

					// on empile le résultat: ce dernier est banalisé.
					Op3.usType = ITP_DATA_VAL;

					// ED le 26/05/2004 : tnir copte des états et horodatage.
					Op3.Valeur.usEtat = Op1.Valeur.usEtat;
					Op3.Valeur.ulHoro = Op1.Valeur.ulHoro;

					sItpInit.pItpFreeObject(Op2.Handle,pCourbe);
				}
				else
				{
					Op3.Valeur.d = Op1.Valeur.d;
					usErreur = ERR_ITP_INCONNU ;
				}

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
