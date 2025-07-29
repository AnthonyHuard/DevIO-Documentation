/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpStop_Si (68)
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
 *	Fin du si
 *                                                                          *
 *   Valeurs de retour :                                                    *
 * 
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

USHORT ItpStop_Si(VOID)
{
	USHORT usErreur = OK;

	// si 1>2 alors VRAI sinon FAUX
	//{R}0|IFCODE(43)|64720031|64720036|64720041|
	//		CONSTPUSH(12)|1,0|
	//		CONSTPUSH(12)|1,0|
	//STOP(68)|
	//		PRSTR(60)|CONDITION VRAI|IMPRBUF(44)|AGT::JRN_2|
	//STOP(68)|
	//		PRSTR(60)|CONDITION FAUSSE|IMPRBUF(44)|AGT::JRN_2|
	//STOP(68)|FINPROG(79)|{F}

	
	//ItpTracer("ItpStop\n");					

	return(usErreur);
}