/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpAbaque.c (0)
 *                                                                          *

  	Les entrées abaques sont des entrées n'appartenant à aucun équipement.
	Elles sont élaborées à partir de deux valeurs d'entrées ou variables (X et Z)
	et d'un réseau de courbes 
    de caractéristiques (abaques), modélisées par des segments de droites.
    Les deux entrées sont respectivement associées à la valeur X en
    abscisse de l'abaque et au paramètre Z de la courbe théorique à 
    utiliser dans l'abaque. La valeur de l'entrée abaque étant alors
    Y = Fct(X, Z).

	L'abaque est définie par un ensemble de seize courbes maximum,
	modélisées chacune par un ensemble de couples de points.
	
	A chaque courbe est affecté un paramètre Z.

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

USHORT AbaqueEncadreX(_PITP_CURVE_Z pCourbe,DOUBLE dValX,
						 PDOUBLE pdX1,PDOUBLE pdY1,
						 PDOUBLE pdX2,PDOUBLE pdY2)		
{
USHORT usErreur;
SHORT sCmp;
USHORT usCmp;

	// cette fonction recherche les couples X1,Y1 et X2,Y2 tels que
	// X1 et X2 encadre dValX

	// on recherche X1,Y1
	usErreur = ERR_ITP_INCONNU;

	if(pCourbe->sCurve.usNumberOfDots > 0)
		{
		for(sCmp = (SHORT)pCourbe->sCurve.usNumberOfDots-1 ; sCmp >= 0 ; sCmp--)
			{
			// On recherche le couple inférieur
			//if(pCourbe->X[sCmp] <= dValX)
			if(pCourbe->sCurve.sDots[sCmp].dX <= dValX)
				{
				// ok on a..
				*pdX1 = pCourbe->sCurve.sDots[sCmp].dX;
				*pdY1 = pCourbe->sCurve.sDots[sCmp].dY;
				usErreur = OK;
				break;
				}
			}
		}

	if(!usErreur)
		{
		// on recherche X2,Y2
		usErreur = ERR_ITP_INCONNU;
		
		for(usCmp = 0 ; usCmp < pCourbe->sCurve.usNumberOfDots ; usCmp++)
			{
			// On recherche le couples supérieur
			if(pCourbe->sCurve.sDots[sCmp].dX >= dValX)
				{
				// ok, on a..
				*pdX2 = pCourbe->sCurve.sDots[sCmp].dX;
				*pdY2 = pCourbe->sCurve.sDots[sCmp].dY;
				usErreur = OK;
				break;
				}
			}

		}

return(usErreur);
}

USHORT	AbaqueZMin(_PITP_CURVE_XZY pAbaque, DOUBLE dValZ,PUSHORT pusIndiceZMin)
{
USHORT usErreur;
SHORT sCmp;

	usErreur = ERR_ITP_INCONNU ;

	if(pAbaque->usNumberOfCurves > 0)
		{
		// On recherche la courbe ZMin inférieure ou égale à dValZ
		//for(sCmp =  (pAbaque->usNbreCourbes-1) ; sCmp >= 0  ; sCmp--)
		for(sCmp =  (pAbaque->usNumberOfCurves-1) ; sCmp >= 0  ; sCmp--)
			{
			if(pAbaque->pCurveZ[sCmp]->dZ <= dValZ)
				{
				*pusIndiceZMin= sCmp;
				usErreur = OK;
				break;
				}
			}
		}

return(usErreur);
}


USHORT	AbaqueZMax(_PITP_CURVE_XZY pAbaque, DOUBLE dValZ,PUSHORT pusZMax)
{
USHORT usErreur;
USHORT usCmp;

	usErreur = ERR_ITP_INCONNU ;

	// On recherche la courbe ZMax supérieure ou égale à dValZ
	//for(usCmp = 0 ; usCmp < pAbaque->usNbreCourbes ; usCmp++)
	for(usCmp = 0 ; usCmp < pAbaque->usNumberOfCurves ; usCmp++)
		{
		if(pAbaque->pCurveZ[usCmp]->dZ >= dValZ)
			{
			*pusZMax = usCmp;
			usErreur = OK;
			break;
			}
		}

return(usErreur);
}


USHORT AbaqueCalcule(USHORT usZmin,USHORT usZmax,
						DOUBLE dZMin, DOUBLE dZMax,
						DOUBLE dZ,
						DOUBLE dX1C1, DOUBLE dY1C1,
						DOUBLE dX2C1, DOUBLE dY2C1,
						DOUBLE dX1C2, DOUBLE dY1C2,
						DOUBLE dX2C2, DOUBLE dY2C2,
						DOUBLE dValX, PDOUBLE pdValY)
{
USHORT usErreur;
DOUBLE dY1,dY2;

	usErreur = OK;
	// on calcule l'abscisse (la valeur) de l'entrée

	if((usZmin == usZmax) && (dX1C1 == dX2C1))
		{
		// si ZMin = ZMax, et X1C1 = X2c1 on utilise la courbe ZMin pour 
		// laquelle dVal correspond à un point modélisant. 
		*pdValY = dY1C1;
		}
	else if(((usZmin == usZmax) && (dX1C1 != dX2C1)))
		{
		// si ZMin = ZMax, et X1C1 = X2c1 on utilise la courbe ZMin et on 
		// réalise une interpolation
		*pdValY = dY1C1 + ((dValX - dX1C1) *
				(dY2C1 - dY1C1) / (dX2C1 - dX1C1));
		}
	else // usZMin != usZMax
		{
		// On utilise deux courbes on calcule les ordonnées Yc1 et Yc2 
		// associés à dValX pour chaque courbe, par interpolation linéaire.
		
		if(dX1C1 == dX2C1)
			{
			// pour éviter la division par zéro de l'interpolation
			// ci-dessous
			dY1 = dY1C1;
			}
		else
			{
			dY1 = dY1C1 + ((dValX - dX1C1) *
							(dY2C1 - dY1C1) / (dX2C1-dX1C1));
			}

		if(dX1C2 == dX2C2)
			{
			// pour éviter la division par zéro
			// de l'interpolation ci-dessous
			dY2 = dY1C2;
			}
		else
			{
			dY2 = dY1C2 + ((dValX - dX1C2) *
				(dY2C2 - dY1C2) / (dX2C2-dX1C2));
			}
		
		*pdValY = dY2 - ((dY2 - dY1)*(dZMax-dZ)/(dZMax-dZMin));

		}

return(usErreur);
}

USHORT Abaque(_PITP_CURVE_XZY pAbaque, DOUBLE dValX, DOUBLE dValZ,PDOUBLE pdVal)
{
USHORT  usErreur;
USHORT 	usZMin;		// indice de la courbe minimale
USHORT 	usZMax;		// indice de la courbe maximale.
DOUBLE  dX1C1,dY1C1;// points courbe indice Zmin, X1C1 < dValX
DOUBLE  dX2C1,dY2C1;// points courbe indice Zmin, X1C1 > dValX
DOUBLE  dX1C2,dY1C2;// points courbe indice Zmax, X1C2 < dValX
DOUBLE  dX2C2,dY2C2;// points courbe indice Zmax, X1C2 > dValX

	// On recherche la courbe ZMin inférieure ou égale à dValZ
	usErreur = AbaqueZMin(pAbaque,dValZ,&usZMin);
			
	if(!usErreur)
		{
		// On recherche la courbe ZMax inférieure ou égale à dValZ
		usErreur = AbaqueZMax(pAbaque,dValZ,&usZMax);

		if(!usErreur)
			{
			// on recherche le couple (X1c1,Y1c1) tel que X1c1 est inférieur
			// ou égal à dValX.
			// on recherche le couple (X2c1,Y2c1) tel que
			// X2c1 est supérieur ou égal à dValX.
			usErreur = AbaqueEncadreX(pAbaque->pCurveZ[usZMin],
										//&pAbaque->Courbe[usZMin],
										dValX,
										&dX1C1,&dY1C1,&dX2C1,&dY2C1);		
			if(!usErreur)
				{
				// on recherche le couple (X1c2,Y1c2) tel que 
				// X1c2 est inférieur  ou égal à dValX.
				// on recherche le couple (X2c2,Y2c2) tel que
				// X2c2 est supérieur ou égal à dValX.

				usErreur = AbaqueEncadreX(
									pAbaque->pCurveZ[usZMax],
									//&pAbaque->Courbe[usZMax],
									dValX,
									&dX1C2,&dY1C2,&dX2C2,&dY2C2);		
				if(!usErreur)						
					{
					// on élabore la valeur de l'entrée abaque en
					// fonction des données précédentes.
					usErreur = AbaqueCalcule(
									usZMin, usZMax,
									//pAbaque->Courbe[usZMin].dCoeffZ,
									pAbaque->pCurveZ[usZMin]->dZ,
									//pAbaque->Courbe[usZMax].dCoeffZ,
									pAbaque->pCurveZ[usZMax]->dZ,
									dValZ,
									dX1C1, dY1C1,
									dX2C1, dY2C1,
									dX1C2, dY1C2,
									dX2C2, dY2C2,
									dValX,pdVal);
					}
				}
			}
		}

return(usErreur);
}

USHORT ItpAbaque(VOID)
	{
	USHORT usErreur;
	ITPELTSTACK	Op1;	// opérande 1 = X
	ITPELTSTACK	Op2;	// opérande 2  = Z
	ITPELTSTACK	Op3;	// opérande 3  = HANDLE Abaque
	ITPELTSTACK	Op4;	// opérande 4  = résultat
	_PITP_CURVE_XZY pAbaque;	// courbe, modélisée par ses couples de points,
							// issue de l'application cf ItpHandleGetObject(..)
							// pItpGetObject()

	// on dépile les opérandes.
	ItpTracer("Abaque ");		

	usErreur = ItpPop(&Op1);

	if(!usErreur)
		{
		usErreur = ItpPop(&Op2);

		if(!usErreur)
			{
			usErreur = ItpPop(&Op3);

			if(!usErreur)
				{
				// en premier la valeur X et en second le "HANDLE = Indexe" de la courbe
				// Y =Fct(X) avec Fct connu par ses couples de points, accessibles par le 
				// "handle" empilé....
				if((Op1.usType == ITP_DATA_VAL) && (Op2.usType == ITP_DATA_VAL) && 
					(Op3.usType == ITP_DATA_HANDLE))
					{
					pAbaque = sItpInit.pItpGetObject(Op3.Handle); 	
					
					if(pAbaque)
					{
						// on calcule Ope3=Fct(Ope1) le résultat est réel.
						usErreur = Abaque(pAbaque,Op1.Valeur.d,Op2.Valeur.d,
											&Op4.Valeur.d) ;
						
						ItpTracer("Abaq%u(%e,%e)=%e\n",Op1.Valeur.d,Op2.Valeur.d,Op4.Valeur.d);

						// on empile le résultat: ce dernier est banalisé.
						Op4.usType = ITP_DATA_VAL;

						// ED le 26/05/2004 : tenir copte des états et horodatage.
						ItpStateHoro2Ope(Op1,Op2,&Op4);

						sItpInit.pItpFreeObject(Op3.Handle,pAbaque);
					}
					else
					{
						Op4.Valeur.d = Op1.Valeur.d;
						usErreur = ERR_ITP_INCONNU ;
					}

					usErreur = ItpPush(&Op4);			
					}
				else
					{
					usErreur = ERR_ITP_FCT_ILLEGALE ;
					}

				ItpRelease(&Op3);
				}
			else
				{
				usErreur = ERR_ITP_FCT_ILLEGALE ;
				}

			ItpRelease(&Op2);
			}
		else
			{
			usErreur = ERR_ITP_FCT_ILLEGALE ;
			}

		ItpRelease(&Op1);
		}

	return(usErreur);
	}
