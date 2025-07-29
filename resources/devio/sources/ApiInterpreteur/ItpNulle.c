/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpNulle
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
 * 	Cette fonction ne fait rien
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - ERR_ITP_FCT_ILLEGALE
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *                                                                          *
 *	- Aucun	                                                                * 
 *																			*
 ****F1**********************************************************************
 * Pseudo code de la fonction												*
 *																			*					
 *	Aucun																	*		
 *                                                                          *
 ****F2**********************************************************************/

USHORT ItpNulle(VOID)
{
	return(ERR_ITP_FCT_ILLEGALE);
}