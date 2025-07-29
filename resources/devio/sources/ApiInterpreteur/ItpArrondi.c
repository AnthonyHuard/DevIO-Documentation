/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpArrondi 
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
 *   Description  : 
 *		Cette fonction permet d'arrondir une valeur à 0 si < 10-15
		Utilisé avant chaque affectation dans une variable
 *
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - OK
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *                                                                          *
 *	- Aucun	                                                                * 
 *																			*
 ****F1**********************************************************************
 * Pseudo code de la fonction                                              
 *
 *                                                                          *
 ****F2**********************************************************************/
USHORT ItpArrondi(PDOUBLE pdVal)
{
	if(fabs(*pdVal)<1e-15)
		*pdVal=0;
	return(OK);
}