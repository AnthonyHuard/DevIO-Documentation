/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpFin (79)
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
 *	Cette fonction correspond à l'instruction fin de programme. Elle ne
 *	fait que tracer l'instruction.
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - OK: toujours OK...
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *                                                                          *
 *	- Aucun	                                                                * 
 *																			*
 ****F1**********************************************************************
 * Pseudo code de la fonction                                              
 *
 *	Tracer l'instruction FIN d'interprétation.
 *                                                                          *
 ****F2**********************************************************************/

USHORT ItpFin(VOID)
	{
	ItpTracer("FIN\n\n");

	// cette fonction ne fait rien...
	return(OK);
	}